/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/**
* \file    pm_domain.c
*
* \brief   This file contains APIs and local functions for domain power management.
*
*/


/*******************************************************************************
*                              Include files
*******************************************************************************/

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include "pm_domain.h"
#include "pm_core_internal.h"
#include "pm_runtime.h"
#include "pm_device.h"
#ifdef CONFIG_DDR
#include "dhl_lib.h"
#endif
#include <stdio.h>
#include <string.h>
#include "seclib/seclib.h"
#include "pm_wakeup.h"
#include "soc.h"
#include "asoc.h"
#include "pm.h"

LOG_MODULE_DECLARE(sm_pm, CONFIG_SM_PM_LOG_LEVEL);

/*******************************************************************************
*                              Macro Definitions
*******************************************************************************/

/* MCU low-power sequencer implementation (moved from mcu_lp.c). */

#define PM_VALID_DOMAIN(id)   ((uint32_t)(id) < (uint32_t)PD_INSTANCE_COUNT)
#define PM_CORE_MAX_WAKEUP_SRCS  ((uint32_t)PM_WAKEUP_COUNT)

/*******************************************************************************
*                              Type Definitions
*******************************************************************************/

typedef enum {
    MCU_PLL_OFF = 0,
    MCU_PLL_LOW,
    MCU_PLL_HIGH,
} mcu_pll_mode_t;

typedef enum {
    MCU_LP_MSG_ADD_WAKEUP_SRC,
    MCU_LP_MSG_CLEAR_WAKEUP_SRC,
    MCU_LP_MSG_SET_POWER_MODE,
    MCU_LP_MSG_ENTER_SLEEP,
} mcu_domain_msg_type_e;

typedef struct {
    mcu_domain_msg_type_e type;
    union {
        struct {
            pm_wakeup_event_e src;
            bool              polarity;
        } wakeup;
        struct {
            power_state_e pstate;
        } mode;
        struct {
            uint32_t timeout_ticks;
        } sleep;
    };
} mcu_domain_msg_t;

static mcu_domain_wakeup_cb_t s_wakeup_cb = NULL;

/* User configuration on mcu deepsleep mode */
#ifndef CONFIG_MCU_SLEEP_MODE
#define CONFIG_MCU_SLEEP_MODE 0
#endif
static int32_t mcu_domain_deepsleep_mode = CONFIG_MCU_SLEEP_MODE;
static bool s_sleep_in_progress = false;

/*******************************************************************************
*                         Local Function Prototypes
*******************************************************************************/

// FIXME static void pm_domain_aon_timer_callback(uint32_t timer_id, timer_event event);
static int32_t pm_domain_start_aon_timer(uint32_t timeout_ticks, int32_t *timer_id);
static void pm_domain_mcu_pll_force_set(mcu_pll_mode_t mode);
static int32_t pm_domain_mcu_pre_dsleep(pd_instance_en pd_id);
static int32_t pm_domain_mcu_post_dsleep(pd_instance_en pd_id);
static int32_t pm_domain_get_power_state(pd_instance_en pd_id, pm_domain_power_state_t *state);
/* static bool pm_domain_request_clear_wakeup_source(pm_wakeup_event_e src, bool from_isr); */
static int32_t pm_domain_asoc_enter(asoc_domain_state_t target);
static int32_t pm_domain_asoc_exit(asoc_domain_state_t from);
static int32_t pm_domain_board_enter(board_pm_state_t target);
static int32_t pm_domain_board_exit(board_pm_state_t from);
static pm_status_t pm_domain_mcu_enter(mcu_pm_state_t mcu_state);
static bool pm_domain_request_add_wakeup_source(pm_wakeup_event_e src,
                                                bool polarity, bool from_isr);
static bool pm_domain_request_set_power_mode(power_state_e pstate, bool from_isr);
static bool pm_domain_mcu_suspend(uint32_t timeout_ticks, bool from_isr);

/*******************************************************************************
*                            Function Definitions
*******************************************************************************/

/******************************************************************************
 * STATIC INTERNAL IMPLEMENTATION
 ******************************************************************************/

/**
* \brief Convert PM Core MCU state to PCSM power state.
*
* \param mcu_state
* PM Core MCU state.
*
* \return Corresponding PCSM power state.
*/
/* FIXME static power_state_e pm_domain_mcu_state_to_pcsm(mcu_pm_state_t mcu_state)
{
    switch (mcu_state) {
    case MCU_PM_DS_MRET:     return SM_PM_STATE_MEM_RET;
    case MCU_PM_DS_FRET:     return SM_PM_STATE_FULL_RET;
    case MCU_PM_DS_STANDBY:  return SM_PM_STATE_STANDBY;
    default:                 return SM_PM_STATE_FULL_RET;
    }
} */

/**
* \brief Transition ASOC domain into a lower-power state.
*
* DOMAIN_PM_SUSPEND  - DDR self-refresh; CA55 held in reset.
* DOMAIN_PM_POWEROFF - DDR full power-down + CA55 isolation.
*
* \param target  Requested ASOC low-power state.
*
* \return 0 on success, -1 on failure.
*/
static int32_t pm_domain_asoc_enter(asoc_domain_state_t target)
{
    if (target != DOMAIN_PM_ACTIVE &&
        (pm_core_get_current_state() == SOC_PM_MCU_ACTIVE_ASOC_SUSPEND ||
         pm_core_get_current_state() == SOC_PM_MCU_ACTIVE_ASOC_OFF)) {
        LOG_DBG("domain_pm: suspend - target state %d", (int)target);
        pm_wakeup_enable(PM_WAKEUP_GPIO);
        pm_wakeup_enable(PM_WAKEUP_UART);
        pm_wakeup_enable(PM_WAKEUP_TIMER);
    }

    switch (target) {
    case DOMAIN_PM_SUSPEND:
        LOG_DBG("domain_pm: suspend - DDR self-refresh");

        if (sys_ddr_suspend() != 0) {
            LOG_ERR("domain_pm: DDR self-refresh failed");
            return -1;
        }
        break;

    case DOMAIN_PM_POWEROFF:
        LOG_DBG("domain_pm: suspend - DDR power-down + CA55 off");

        sys_ddr_power_down();
        asoc_chip_ctrl_poweroff();
        break;

    default:
        LOG_ERR("asoc_domain_suspend: unexpected target %d", (int)target);
        return -1;
    }

    LOG_DBG("domain_pm: suspend complete (state=%d)", (int)target);
    return 0;
}

/**
* \brief Bring ASOC back to active from a lower-power state.
*
* DOMAIN_PM_SUSPEND  - warm DDR init, restore clocks, release CA55.
* DOMAIN_PM_POWEROFF - power on CA55, cold DDR init, restore clocks.
*
* \param from  Previous ASOC low-power state.
*
* \return 0 on success, -1 on failure.
*/
static int32_t pm_domain_asoc_exit(asoc_domain_state_t from)
{
    if (from != DOMAIN_PM_ACTIVE &&
        (pm_core_get_current_state() == SOC_PM_MCU_ACTIVE_ASOC_SUSPEND ||
         pm_core_get_current_state() == SOC_PM_MCU_ACTIVE_ASOC_OFF)) {
        LOG_DBG("domain_pm: resume - from state %d", (int)from);
        pm_wakeup_disable(PM_WAKEUP_GPIO);
        pm_wakeup_disable(PM_WAKEUP_UART);
        pm_wakeup_disable(PM_WAKEUP_TIMER);
    }
    else {
        LOG_DBG("domain_pm: resume - from active state");
    }

    switch (from) {
    case DOMAIN_PM_SUSPEND:
        LOG_DBG("domain_pm: resume from self-refresh");
        if(pm_core_get_asoc_powered_on()) {
            acpu_power_off(true);
            k_busy_wait(1);
            acpu_power_off(false);
        }
        setup_soc();
        asoc_init_clock();
        set_secure_attributes();

#if defined(CONFIG_DDR)
        {
            ddr_config_t ddr_config = {};
            DDR_INIT_CONFIG(&ddr_config, CONFIG_DDR_TYPE, true); /* warm init */
            if (sys_ddr_init(&ddr_config) != 0) {
                LOG_ERR("domain_pm: DDR warm init failed");
                return -1;
            }
        }
#endif
        LOG_DBG("domain_pm: asoc chip ctrl power on");
        asoc_chip_ctrl_poweron(); /* PLL restore from RAM */
        break;

    case DOMAIN_PM_POWEROFF:
        LOG_DBG("domain_pm: resume from power-off (cold boot)");
        if(pm_core_get_asoc_powered_on()) {
            acpu_power_off(true);
            k_busy_wait(1);
            acpu_power_off(false);
        }
        setup_soc();
        set_secure_attributes();
        asoc_init_clock();

#if defined(CONFIG_DDR)
        {
            ddr_config_t ddr_config = {};
            DDR_INIT_CONFIG(&ddr_config, CONFIG_DDR_TYPE, false); /* cold init */
            if (sys_ddr_init(&ddr_config) != 0) {
                LOG_ERR("domain_pm: DDR cold init failed");
                return -1;
            }
        }
#endif
        break;

    default:
        LOG_WRN("asoc_domain_resume: unexpected state %d", (int)from);
        return -1;
    }
    // FIXME pm_domain_resume_devices(DEV_PM_DOMAIN_ASOC, from);
    LOG_DBG("domain_pm: resume complete (from=%d)", (int)from);
    return 0;
}

void board_soc_poweron(void);
void board_soc_poweroff(void);
void board_sdram_poweron(void);
void board_sdram_poweroff(void);
void board_sdram_refresh(void);

/**
* \brief Transition board power rails into a lower-power state.
*
* BOARD_PM_DDR_RETAIN - keep VDDM, cut VTT only.
* BOARD_PM_SUSPEND    - DDR self-refresh: cut VTT, gate VCORE.
* BOARD_PM_POWEROFF   - full rail removal: VDDM + VTT + VCORE off.
*
* \param target  Requested board low-power state.
*
* \return 0 on success, -1 on unsupported target.
*/
static int32_t pm_domain_board_enter(board_pm_state_t target)
{
    switch (target) {
    case BOARD_PM_DDR_RETAIN:
        LOG_DBG("board_pm: suspend - DDR retain (VTT off, VDDM kept)");
        board_sdram_refresh();
        break;

    case BOARD_PM_SUSPEND:
        LOG_DBG("board_pm: suspend - DDR self-refresh (VTT off, VCORE gated)");
        board_sdram_refresh();
        board_soc_poweroff();
        acpu_power_off(true);
        break;

    case BOARD_PM_POWEROFF:
        LOG_DBG("board_pm: suspend - full poweroff (VDDM + VTT + VCORE off)");
        board_sdram_poweroff();
        board_soc_poweroff();
        acpu_power_off(true);
        break;

    default:
        LOG_ERR("pm_domain_board_enter: unexpected target %d", (int)target);
        return -1;
    }

    LOG_DBG("board_pm: suspend complete (state=%d)", (int)target);
    return 0;
}

/**
* \brief Bring board power rails back to active from a lower-power state.
*
* BOARD_PM_DDR_RETAIN - restore VTT.
* BOARD_PM_SUSPEND    - restore VCORE then DDR rails.
* BOARD_PM_POWEROFF   - restore all rails.
*
* \param from  Previous board low-power state.
*
* \return 0 on success, -1 on unsupported state.
*/
static int32_t pm_domain_board_exit(board_pm_state_t from)
{
    switch (from) {
    case BOARD_PM_DDR_RETAIN:
        LOG_DBG("board_pm: resume from DDR retain (restore VTT)");
        board_sdram_poweron();
        break;

    case BOARD_PM_SUSPEND:
        LOG_DBG("board_pm: resume from self-refresh (VCORE + DDR rails on)");
        board_soc_poweron();
        acpu_power_off(false);
        board_sdram_poweron();
        break;

    case BOARD_PM_POWEROFF:
        LOG_DBG("board_pm: resume from poweroff (all rails on)");
        board_soc_poweron();
        acpu_power_off(false);
        board_sdram_poweron();
        break;

    default:
        LOG_ERR("pm_domain_board_exit: unexpected state %d", (int)from);
        return -1;
    }

    LOG_DBG("board_pm: resume complete (from=%d)", (int)from);
    return 0;
}

/**
* \brief Enter MCU low-power state after PM domains are prepared.
*
* \param mcu_state
* Target MCU PM state.
*
* \return PM_STATUS_OK on success, error code otherwise.
*/
static pm_status_t pm_domain_mcu_enter(mcu_pm_state_t mcu_state)
{
    /* Validate at least one wakeup source is registered */
    uint32_t wakeup_count = 0U;
    uint32_t timer_ticks  = 0U;

    /* deep sleep requires Domain+Board to be non-ACTIVE; auto-enter via dynamic state if needed */
    if (mcu_state != MCU_PM_ACTIVE_SLEEP) {
        const pm_core_map_entry_t *cur = pm_core_get_entry(s_current_state);
        if (cur && cur->domain == DOMAIN_PM_ACTIVE && cur->board == BOARD_PM_ACTIVE) {
            LOG_DBG("%s: Domain+Board still ACTIVE -  entering SOC_PM_DYNAMIC first", __func__);
            const pm_core_map_entry_t *dyn = pm_core_get_entry(SOC_PM_DYNAMIC);
            pm_status_t ret;
            if (dyn == NULL) {
                LOG_ERR("%s: dynamic state map missing", __func__);
                return PM_STATUS_ERROR;
            }

            s_current_state = SOC_PM_DYNAMIC;
            ret = pm_domain_enter(dyn->name, dyn->board, dyn->domain, MCU_PM_ACTIVE);
            if (ret != 0) {
                LOG_ERR("%s: Domain+Board entry failed (%d)", __func__, ret);
                return (pm_status_t)ret;
            }
        }

        cur = pm_core_get_entry(s_current_state);
        if (cur && cur->domain == DOMAIN_PM_ACTIVE && cur->board == BOARD_PM_ACTIVE) {
            LOG_ERR("%s: Domain+Board still ACTIVE after entry - "
                    "refusing MCU deep sleep", __func__);
            return PM_STATUS_ERROR;
        }
    }

    LOG_DBG("%s: mcu_state=%d", __func__, (int)mcu_state);

    for (uint32_t i = 0U; i < PM_CORE_MAX_WAKEUP_SRCS; i++) {
        if (s_wakeup_table[i].valid) {
            wakeup_count++;
            if (s_wakeup_table[i].cfg.src == PM_WAKEUP_SLOWCLK_TIMER)
                timer_ticks = s_wakeup_table[i].cfg.timeout_ticks;
        }
    }
    if (wakeup_count == 0U) {
        LOG_ERR("%s: no wakeup source configured", __func__);
        return PM_STATUS_ERROR;
    }

    pm_core_map_entry_t *cur = pm_core_get_current_entry_mutable();
    if (cur != NULL) {
        cur->mcu = mcu_state;
    }

    if (mcu_state == MCU_PM_ACTIVE_SLEEP) {
        for (uint32_t i = 0U; i < PM_CORE_MAX_WAKEUP_SRCS; i++) {
            if (s_wakeup_table[i].valid)
                pm_domain_request_add_wakeup_source(s_wakeup_table[i].cfg.src,
                                                  s_wakeup_table[i].cfg.polarity,
                                                  false);
        }
        pm_domain_request_set_power_mode(SM_PM_STATE_ON, false);
        pm_domain_mcu_suspend(0, false);
        return PM_STATUS_OK;
    }

    /* FIXME power_state_e pcsm_state = pm_domain_mcu_state_to_pcsm(mcu_state);
    for (uint32_t i = 0U; i < PM_CORE_MAX_WAKEUP_SRCS; i++) {
        if (s_wakeup_table[i].valid)
            pm_domain_request_add_wakeup_source(s_wakeup_table[i].cfg.src,
                                              s_wakeup_table[i].cfg.polarity,
                                              false);
    }
    int32_t first_err = pm_runtime_suspend_devices(pm_domain_domain_self());
    if (first_err != PM_OK)
        return first_err;
    
    pm_domain_request_set_power_mode(pcsm_state, false); */
    pm_domain_mcu_suspend(0, false);
    return PM_STATUS_OK;
}

/**
* \brief AON timer callback for one-shot wakeup timer.
*
* \param timer_id  Timer instance ID.
* \param event     Timer event type.
*/
/* FIXME static void pm_domain_aon_timer_callback(uint32_t timer_id, timer_event event)
{
    (void)timer_id;
    (void)event;
} */

/**
* \brief Start one-shot AON timer in slow-clock ticks.
*
* \param timeout_ticks  Timeout in slow-clock ticks.
* \param timer_id       Output timer ID from timer subsystem.
*
* \return Timer subsystem return code.
*/
static int32_t pm_domain_start_aon_timer(uint32_t timeout_ticks, int32_t *timer_id)
{
    int32_t rc = 0;

    /* FIXME if ((rc = timer_init()) != 0) {
        ("mcu_lp: timer_init failed (%d)", rc);
        return rc;
    }

    rc = timer_start_ticks_slowclk(timeout_ticks, pm_domain_aon_timer_callback,
                                    &timer_id, TIMER_MODE_ONE_SHOT);
    if (rc != TIMER_NO_ERROR) {
        ("mcu_lp: timer_start failed (%d)", rc);
    } */
    return rc;
}

/**
* \brief Force MCU PLL operating mode during sleep transitions.
*
* \param mode  Requested PLL mode.
*/
static void pm_domain_mcu_pll_force_set(mcu_pll_mode_t mode)
{
    /* FIXME switch (mode) {
    case MCU_PLL_LOW:
    case MCU_PLL_OFF:
        clk_soc_init_tree(CLK_PLL_CFG_BYPASS);
        break;
    case MCU_PLL_HIGH:
        clk_soc_init_tree(CLK_PLL_CFG_MID_PLUS);
        break;
    default:
        ("mcu_lp: invalid PLL mode %d", mode);
        return;
    }
    SystemCoreClockUpdate();
    __DSB();
    __ISB();
    LOG_DBG("mcu_lp: PLL mode %d, clk=%lu Hz", mode, SystemCoreClock); */
}

/**
* \brief Execute pre-deep-sleep checks and driver suspend sequence.
*
* \param pd_id  Power-domain ID.
*
* \return PM_OK on success, PM_ERR_* on failure.
*/
static int32_t pm_domain_mcu_pre_dsleep(pd_instance_en pd_id)
{
    pm_domain_power_state_t hw = {0};
    int32_t ret = pm_domain_get_power_state(pd_id, &hw);
    if (ret == PM_OK) {
        if (hw.curr != SM_PM_STATE_ON) {
            LOG_WRN("mcu_lp: pre_dsleep domain %d HW state is %s, expected ON",
                    pd_id, pm_hw_state_str(hw.curr));
            return ret;
        }
/*        if (is_power_domain_stable((pcsm_instance_en)pd_id) != 1) {
            LOG_WRN("mcu_lp: pre_dsleep domain %d not stable", pd_id);
            return PM_ERR_OP_FAILED;
        }*/
    }

    // FIXME arch_pre_dsleep();
    return PM_OK;
}

/**
* \brief Execute post-deep-sleep checks and driver resume sequence.
*
* \param pd_id  Power-domain ID.
*
* \return PM_OK on success, PM_ERR_* on failure.
*/
static int32_t pm_domain_mcu_post_dsleep(pd_instance_en pd_id)
{
    // FIXME arch_post_dsleep();

    /* Always attempt device resume after deep sleep wakeup. */
    int32_t first_err = pm_runtime_resume_devices(pd_id);

    pm_domain_power_state_t hw = {0};
    int32_t ret = pm_domain_get_power_state(pd_id, &hw);
    if (ret == PM_OK) {
        if (hw.curr != SM_PM_STATE_ON) {
            LOG_WRN("mcu_lp: post_dsleep domain %d HW state is %s after wakeup",
                    pd_id, pm_hw_state_str(hw.curr));
            if (first_err == PM_OK)
                first_err = PM_ERR_OP_FAILED;
        }
/* FIXME        if (is_power_domain_stable((pcsm_instance_en)pd_id) != 1) {
            LOG_WRN("mcu_lp: post_dsleep domain %d not stable", pd_id);
            if (first_err == PM_OK)
                first_err = PM_ERR_OP_FAILED;
        }*/
    }

    return first_err;
}

#if 0
/**
* \brief Queue request to clear a wakeup source.
*
* \param src       Wakeup event source.
* \param from_isr  true when called from ISR context.
*
* \return true on success
*/
static bool pm_domain_request_clear_wakeup_source(pm_wakeup_event_e src, bool from_isr)
{
    LOG_DBG("mcu_lp: disarm wakeup src=%d", (int)src);
    NVIC_ClearPendingIRQ(src);
    NVIC_DisableIRQ(src);
    FIXME pcsm_clear_wakeup_mask(pm_domain_domain_self(), 1U << src);
    return true;
}
#endif

/**
* \brief Get previous and current hardware power state for a domain.
*
* \param pd_id   Power-domain ID.
* \param state   Output structure for previous/current state.
*
* \return PM_OK on success, PM_ERR_* on failure.
*/
static int32_t pm_domain_get_power_state(pd_instance_en pd_id, pm_domain_power_state_t *state)
{
    /* FIXME uint32_t raw = 0U;
    struct pcsm_reg_state_sts sts;

    if ((state == NULL) || !PM_VALID_DOMAIN(pd_id) ||
        (int)pd_id >= (int)PCSM_INSTANCE_COUNT) {
        return PM_ERR_INVALID_ARGS;
    }

    int32_t rc = get_power_state(pd_id, &raw);
    if (rc != 0)
        return rc;

    sts = *(struct pcsm_reg_state_sts *)&raw;
    state->curr = (power_state_e)sts.pcsm_curr_st;
    state->prev = (power_state_e)sts.pcsm_prev_st; */
    return PM_OK;
}

int pcsm_set_wakeup(uint32_t mask, uint32_t pol);

/**
* \brief Queue request to arm a wakeup source.
*
* \param src       Wakeup event source.
* \param polarity  Wakeup polarity for source.
* \param from_isr  true when called from ISR context.
*
* \return true on success
*/
static bool pm_domain_request_add_wakeup_source(pm_wakeup_event_e src,
                                                bool polarity, bool from_isr)
{
    LOG_DBG("mcu_lp: arm wakeup src=%d pol=%d", (int)src, (int)polarity);

    pcsm_set_wakeup(1U << src, (uint32_t)polarity << src);
    NVIC_ClearPendingIRQ(src);
    NVIC_EnableIRQ(src);
    return true;
}

/**
* \brief Queue request to set target power mode.
*
* \param pstate    Target power state.
* \param from_isr  true when called from ISR context.
*
* \return true on success
*/
// FIXME static power_state_e updated_pstate;

static bool pm_domain_request_set_power_mode(power_state_e pstate, bool from_isr)
{
    LOG_DBG("mcu_lp: set power mode %s", pm_hw_state_str(pstate));
    if (pcsm_ctrl_config_ds_mode(pstate) != 0) {
        LOG_ERR("mcu_lp: pcsm_ctrl_config_ds_mode failed pstate=%d", (int)pstate);
    }
    ppu_set_power_mode(pstate);
    // FIXME updated_pstate = pstate;
    return true;
}

void seclib_enter_wfi_sm(void);

/**
* \brief Queue request to enter deep sleep.
*
* \param timeout_ticks  Optional timer wakeup timeout in ticks.
* \param from_isr       true when called from ISR context.
*
* \return true on success, false if s_sleep_in_progress is true.
*/
static bool pm_domain_mcu_suspend(uint32_t timeout_ticks, bool from_isr)
{
    int32_t timer_id = -1;
    //int32_t post_rc;
    //uint32_t wake_flags = 0U;
    if (s_sleep_in_progress) {
        LOG_WRN("mcu_lp: sleep already in progress — dropping");
        return false;
    }
    s_sleep_in_progress = true;

    /*SynaPRTO enter WFI */
    seclib_enter_wfi_sm();
    /* suspend drivers */
    // FIXME pm_soc_drv_hook(pm_domain_domain_self(), updated_pstate);

    LOG_DBG("mcu_lp: entering deep sleep, timeout_ticks=%u", timeout_ticks);

    /* Arm AON GPIO wakeup pins just before entering deep sleep. */
    pm_wakeup_enable_aon_gpio_wakeup();

    if (timeout_ticks > 0U) {
        pm_domain_start_aon_timer(timeout_ticks, &timer_id);
    }

    pm_domain_mcu_pll_force_set(MCU_PLL_OFF);
    pm_domain_mcu_pre_dsleep(pm_domain_domain_self());
#if 0
    mcu_pll_ctrl(0);

    __DSB();
    __ISB();

    /* >>>>>>>>>> Cortex-M DEEP SLEEP <<<<<<<<<<<<<< */
    __asm volatile ("wfi");
    /* >>>>>>>>>> Cortex-M WOKE UP  <<<<<<<<<<<<<< */

    if (timeout_ticks > 0U && timer_id >= 0) {
        // FIXME timer_stop(timer_id);
        timer_id = -1;
    }
    /* AON GPIO wakeup pins function re-initialisation. */
    // FIXME pm_wakeup_disable_aon_gpio_wakeup();

    mcu_pll_ctrl(1);

    __DSB();
    __ISB();
    #endif

    pm_domain_mcu_post_dsleep(pm_domain_domain_self());

    pm_domain_mcu_pll_force_set(MCU_PLL_HIGH);

    {
        uint32_t flags = 0; // FIXME read_rst_cause_flags(pm_domain_domain_self());
        if (s_wakeup_cb != NULL) {
            s_wakeup_cb(flags);
        }
    }

    s_sleep_in_progress = false;
    return true;
}


/******************************************************************************
 * PUBLIC APIs
 ******************************************************************************/

pm_status_t pm_domain_enter(const char *name, board_pm_state_t board, asoc_domain_state_t domain,
                            int32_t mcu)
{
    LOG_DBG("soc_pm: enter %s", (name != NULL) ? name : "UNKNOWN");
    LOG_DBG("domain: %d", (int)domain);
    LOG_DBG("board: %d", (int)board);
    LOG_DBG("mcu: %d", (int)mcu);

    if ((domain == DOMAIN_PM_ACTIVE) && (board == BOARD_PM_ACTIVE) && (mcu == (int32_t)MCU_PM_ACTIVE)) {
        return PM_STATUS_OK;
    }

    if (domain != DOMAIN_PM_ACTIVE) {
        if (pm_domain_asoc_enter(domain) != 0) {
            LOG_ERR("soc_pm: Domain suspend (state=%d) failed", (int)domain);
            return PM_STATUS_ERROR;
        }
    }

    if (board != BOARD_PM_ACTIVE) {
        if (pm_domain_board_enter(board) != 0) {
            LOG_ERR("soc_pm: Board suspend (state=%d) failed", (int)board);
            return PM_STATUS_ERROR;
        }
    }

    if (mcu != (int32_t)MCU_PM_ACTIVE) {
        if (pm_domain_mcu_enter((mcu_pm_state_t)mcu) != PM_STATUS_OK) {
            LOG_ERR("soc_pm: MCU enter (state=%d) failed", (int)mcu);
            return PM_STATUS_ERROR;
        }
    }

    return PM_STATUS_OK;
}

pm_status_t pm_domain_exit(const char *name, board_pm_state_t board, asoc_domain_state_t domain)
{
    LOG_DBG("soc_pm: resume from %s", (name != NULL) ? name : "UNKNOWN");

    if (board != BOARD_PM_ACTIVE) {
        if (pm_domain_board_exit(board) != 0) {
            LOG_ERR("soc_pm: Board resume (from=%d) failed", (int)board);
            return PM_STATUS_ERROR;
        }
    }

    if (domain != DOMAIN_PM_ACTIVE) {
        if (pm_domain_asoc_exit(domain) != 0) {
            LOG_ERR("soc_pm: Domain resume (from=%d) failed", (int)domain);
            return PM_STATUS_ERROR;
        }
    }

    LOG_DBG("soc_pm: resume complete");
    return PM_STATUS_OK;
}

// FIXME
int32_t mcu_domain_soc_domain_self(void)
{
	return PM_SELF_DOMAIN_ID;
}

#define GLOBAL_SEC_S_BASE_ADDRESS 0x58024000
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS_OFFSET 0x50

int32_t clear_rst_cause_flags(pd_instance_en id)
{
	uint32_t rst_cause_reg = 0U;

	if (id == PD_INSTANCE_0)
		rst_cause_reg = GLOBAL_SEC_S_BASE_ADDRESS + MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS_OFFSET;
	else
		return -1; /* invalid id */

	sys_write32(0x7F, rst_cause_reg); /* Clear all reset cause flags (bits [6:0]) */

	return 0;
}

uint32_t read_rst_cause_flags(pd_instance_en id)
{
    uint32_t rst_cause_val = 0U;

    if (id == PD_INSTANCE_0) {
        rst_cause_val = sys_read32(GLOBAL_SEC_S_BASE_ADDRESS + MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS_OFFSET);
        /* clear rst_cause_val */
        sys_write32(rst_cause_val, GLOBAL_SEC_S_BASE_ADDRESS + MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS_OFFSET);
    } else {
        return 0; /* invalid id */
    }

    return rst_cause_val;
}

const char* rst_cause_str(uint32_t rst_val)
{
    chip_rst_cause_sts_t sts = *(chip_rst_cause_sts_t *)&rst_val;

    if (sts.pad_rst_sts)
        return "PAD reset";
    if (sts.por_rst_sts)
        return "POR reset";
    if (sts.srst_sts)
        return "SW reset";
    if (sts.fault_rst_sts)
        return "FM reset";
    if (sts.memret_rst_sts)
        return "DS-MRET reset";
    if (sts.fullret_rst_sts)
        return "DS-FRET reset";
    if (sts.standby_rst_sts)
        return "DS-STD reset";

    return NULL;
}

/**
* \brief Get MCU domain identifier used by PM logic.
*
* \return MCU domain identifier.
*/
int32_t pm_domain_domain_self(void)
{
    return mcu_domain_soc_domain_self();
}

/**
* \brief Get configured MCU deep-sleep mode.
*
* \return Configured sleep mode value.
*/
int32_t pm_domain_get_sleep_mode(void)
{
    return mcu_domain_deepsleep_mode;
}

/**
* \brief Register wakeup callback invoked after deep sleep exit.
*
* \param cb  Wakeup callback function, or NULL to clear.
*/
void pm_domain_register_wakeup_cb(mcu_domain_wakeup_cb_t cb)
{
    s_wakeup_cb = cb;
}
#if 0
/**
* \brief GPIO wakeup callback used by ISR path.
*
* \param port  GPIO port.
* \param pin   GPIO pin.
* \param type  Platform wakeup source type.
*/
void pm_domain_gpio_wakeup_callback(uint32_t port, uint32_t pin,
                                  mv_sm_wakeup_source_t type)
{
    pm_wakeup_event_e src;
    const uint32_t gpio_map_len =
        (uint32_t)(sizeof(pm_wakeup_gpio_map) / sizeof(pm_wakeup_gpio_map[0]));

    /* Record the source so the LP task can read it after WFI returns. */
    s_aon_gpio_wakeup_source = type;
    LOG_INF("pm_domain_gpio_wakeup_callback: port=%u pin=%u type=%d", port, pin, (int)type);

    /* Look up the pm_wakeup_event_e that matches this port + pin. */
    for (src = (pm_wakeup_event_e)0U; (uint32_t)src < gpio_map_len; src++) {
        if ((uint32_t)pm_wakeup_gpio_map[src].port == port &&
            (uint32_t)pm_wakeup_gpio_map[src].pin  == pin) {
            /* Disarm this wakeup source from ISR context. */
            LOG_INF("pm_domain_gpio_wakeup_callback: mapped to src=%d", (int)src);
            pm_domain_request_clear_wakeup_source(src, true);
            return;
        }
    }

    LOG_WRN("pm_domain_gpio_wakeup_callback: no pm_wakeup_event_e found for port=%u pin=%u",
            port, pin);
}
#endif
/**
* \brief Initialize PM runtime registry and domain transition settings.
*
* \param pd_id                      Power-domain ID.
* \param enable_dynamic_transition  Dynamic transition enable flag.
*/
void pm_domain_init(pd_instance_en pd_id, bool enable_dynamic_transition)
{
    pm_runtime_init(pd_id);
    clear_rst_cause_flags(pd_id);
    ppu_set_dynamic_transition(enable_dynamic_transition);
}

/**
* \brief Dump MCU-domain PM registry entries and domain state.
*/
void pm_domain_dump_mcu_status(void)
{
    pd_instance_en pd_id = pm_domain_domain_self();
    uint32_t count = pm_runtime_device_count(pd_id);

    pm_domain_power_state_t hw = {0};
    if (pm_domain_get_power_state(pd_id, &hw) == PM_OK) {
        LOG_INF("mcu_lp domain: prev=%-8s curr=%s",
                pm_hw_state_str(hw.prev), pm_hw_state_str(hw.curr));
    }

    if (count == 0U) {
        LOG_INF("mcu_lp: no devices registered");
        return;
    }

    LOG_INF(" %-4s  %-31s  %-10s  %-5s", "Slot", "Module (id)", "State", "Busy");
    for (uint32_t i = 0U; i < count; i++) {
        pm_dev_entry_t *e = pm_runtime_device_entry(pd_id, i);
        if (e == NULL || e->ctx == NULL) {
            continue;
        }
        const char *st;
        switch (e->ctx->state) {
        case DEV_OFF:       st = "OFF";       break;
        case DEV_SUSPENDED: st = "SUSPENDED"; break;
        case DEV_IDLE:      st = "IDLE";      break;
        case DEV_ACTIVE:    st = "ACTIVE";    break;
        case DEV_OVERRUN:   st = "OVERRUN";   break;
        default:            st = "UNKNOWN";   break;
        }
        LOG_INF(" %-4u  %-31s  %-10s  %s", (unsigned)i, e->name, st, e->ctx->busy ? "yes" : "no");
    }
}
