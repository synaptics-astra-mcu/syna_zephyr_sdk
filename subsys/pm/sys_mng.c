/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/**
 * @file    sys_mng.c
 *
 * @brief    System manager framework implementation
 */

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include "pm_device.h"
#include "sys_mng.h"
#include "sm_type.h"
#include "stdbool.h"
#include "sm_ipc.h"
#include "pm_core.h"
#include "pm_domain.h"
#include "seclib.h"

LOG_MODULE_REGISTER(sm_pm, CONFIG_LOG_DEFAULT_LEVEL); //SM_PM_LOG_LEVEL);

/*****************************************************************************
*                             Variable definitions
******************************************************************************/

#define SYS_MNG_IPC_CMD_QUEUE_LEN 8
/* Bounded retries for CA55/ACPU release during resume before rolling back. */
#define SYS_MNG_CA55_RELEASE_MAX_RETRIES 3U
K_THREAD_STACK_DEFINE(s_stack_sys_mng, SYS_MNG_STACK_SIZE);
static struct k_thread s_sys_mng_thread_data;
static k_tid_t s_sys_mng_tid = NULL;
static int32_t g_resume_trigger_time = 0;
K_MSGQ_DEFINE(s_sys_mng_ipc_cmd_queue, sizeof(uint32_t), SYS_MNG_IPC_CMD_QUEUE_LEN, 4);

/******************************************************************************
*                             Function definitions
******************************************************************************/

/**
 * \brief Validate a system management command value.
 *
 * \param value Command value to check.
 *
 * \return true if the value is a supported SM command, false otherwise.
 */
static bool is_valid_sm_command(uint32_t value)
{
    return (value == SM_SYSTEM_RESET ||
            value == SM_SYSTEM_OFF ||
            value == SM_SYSTEM_SUSPEND_POWEROFF ||
            value == SM_SYSTEM_SUSPEND_WFI ||
            value == SM_SYSTEM_WARMUP);
}

/**
 * \brief Process a received system management IPC command.
 *
 * Validates the command, dispatches the requested power action and, where
 * applicable, drives the matching resume sequence after verifying the stored
 * PM state.
 *
 * \param cmd_value Raw system management command value.
 *
 * \return IPC_OK on success, IPC_ERROR_PARAMETER for invalid commands or
 *         PM-state mismatches (cast to int32_t).
 */
int32_t sys_mng_process_ipc_command(uint32_t cmd_value)
{
    int rc = 0;

    if (!is_valid_sm_command(cmd_value)) {
        LOG_INF("[IPC_MNG] Invalid command 0x%08X ignored", cmd_value);
        return (int32_t)-1;
    }

    switch (cmd_value) {
        case SM_SYSTEM_RESET:
            LOG_INF("[IPC_MNG] Action: System Reset Requested");
            break;
        case SM_SYSTEM_OFF:
            LOG_INF("[IPC_MNG] Action: System Power Off Requested");
            rc = pm_core_suspend(PM_SLEEP_STATE_OFF);
            if (rc != PM_STATUS_OK) {
                break;
            }
            if (pm_domain_get_sleep_mode() != 0) {
                if (pm_core_get_state() != PM_SLEEP_STATE_OFF) {
                    LOG_ERR("[IPC_MNG] Power Off flow: stored PM state %d does not match "
                              "expected OFF; skipping resume",
                              (int)pm_core_get_state());
                    rc = -1;
                    break;
                }
                sys_mng_resume_from_standby();
            }
            break;
        case SM_SYSTEM_SUSPEND_POWEROFF:
            LOG_INF("[IPC_MNG] Action: System Suspend Poweroff Requested");
            pm_core_suspend(PM_SLEEP_STATE_SUSPEND);
            if (pm_domain_get_sleep_mode() != 0) {
                if (pm_core_get_state() != PM_SLEEP_STATE_SUSPEND) {
                    LOG_ERR("[IPC_MNG] Suspend flow: stored PM state %d does not match "
                              "expected SUSPEND; skipping resume",
                              (int)pm_core_get_state());
                    rc = -1;
                    break;
                }
                sys_mng_resume_from_suspend();
            }
            break;
        case SM_SYSTEM_SUSPEND_WFI:
            LOG_INF("[IPC_MNG] Action: System Suspend WFI (SL1620 mode)");
            break;
        case SM_SYSTEM_WARMUP:
            LOG_INF("[IPC_MNG] Action: System Warmup Requested");
            break;
        default:
            LOG_INF("[IPC_MNG] Warning: Unknown command received");
            break;
    }

    return (int32_t)rc;
}

/**
 * \brief Enqueue a system management command from ISR context.
 *
 * Validates the command and forwards it to the sys_mng task queue for
 * processing in vTask_SysMng().
 *
 * \param cmd_value                 Command value to enqueue.
 * \param pxHigherPriorityTaskWoken Set to pdTRUE if a higher priority task was
 *                                  woken by the queue send.
 *
 * \return pdTRUE if the command was queued, pdFALSE otherwise.
 */
int sys_mng_enqueue_req(uint32_t cmd_value)
{
    if (!is_valid_sm_command(cmd_value)) {
        return -1;
    }

    return k_msgq_put(&s_sys_mng_ipc_cmd_queue, &cmd_value, K_NO_WAIT);
}

/**
 * \brief Record the RTOS tick at which a wakeup/resume was triggered.
 *
 * The stored timestamp is later used to compute the resume elapsed time.
 */
void sys_mng_record_wakeup_time(void)
{
    g_resume_trigger_time = (int32_t)k_uptime_get_32();
}

/**
 * \brief Get the time elapsed since the last recorded wakeup trigger.
 *
 * \return Elapsed resume time in milliseconds.
 */
int32_t sys_mng_get_resume_elapsed_ms()
{
    int32_t resume_time = 0;
    resume_time = (int32_t)k_uptime_get_32() - g_resume_trigger_time;
    return resume_time; /*portTICK_PERIOD_MS*/
}

/**
 * \brief Shared resume helper: restore SM IPC after a PM resume.
 *        Uses the dedicated, idempotent IPC reinitialization API so both
 *        resume paths reinitialize IPC identically and safely.
 *
 * \return true on success, false if IPC could not be restored.
 */
static bool sys_mng_restore_ipc(void)
{
    int ipc_status = SmIpcReinit();
    if (ipc_status != 0) {
        LOG_ERR("sys_mng: IPC restore failed (%d)", ipc_status);
        return false;
    }
    return true;
}

/**
 * \brief Performs warm bootup sequence (NormalStandby / LowPowerStandby → Active).
 *        Uses pm_core_resume() with the state that was active before standby.
 */
void sys_mng_resume_from_standby(void)
{
    LOG_DBG("warm bootup entry...");

    /* Resume from whichever standby state we were in */
    pm_sleep_state_t prev = pm_core_get_state();
    if (prev != PM_SLEEP_STATE_STANDBY && prev != PM_SLEEP_STATE_OFF) {
        LOG_ERR("warm_bootup: unexpected previous state %d, expected STANDBY or OFF",
                  (int)prev);
        return;
    }

    /* Resume from whichever standby state we were in */
    if (pm_core_resume(prev) != 0) {
        LOG_ERR("warm_bootup: pm_core_resume(%d) failed", (int)prev);
        return;
    }

    if (!sys_mng_restore_ipc()) {
        LOG_ERR("warm_bootup: IPC restore failed");
        return;
    }

    // FIXME handle_cold_boot();
}

/**
 * \brief Resumes the system from Linux suspend (S2RAM).
 *        Delegates full sequencing to pm_core_resume(SOC_PM_SUSPEND).
 */
void sys_mng_resume_from_suspend(void)
{
    LOG_DBG("resume from suspend entry...");
    int32_t rc;

    pm_sleep_state_t prev = pm_core_get_state();
    if (pm_core_resume(prev) != 0) {
        LOG_ERR("resume_from_suspend: pm_core_resume failed");
        return;
    }

    /* CA55 release can intermittently fail; retry a bounded number of times. */
    rc = -1;
    for (uint32_t attempt = 0; attempt < SYS_MNG_CA55_RELEASE_MAX_RETRIES; attempt++) {
        rc = sec_lib_hold_release_acpu();
        if (rc == 0) {
            break;
        }
        LOG_WRN("resume_from_suspend: CA55 release attempt %u/%u failed (%d)",
                    (unsigned)(attempt + 1U),
                    (unsigned)SYS_MNG_CA55_RELEASE_MAX_RETRIES, rc);
    }

    if (rc != 0) {
        LOG_ERR("domain_pm: CA55 release failed (%d)", rc);
        return; //return rc;
    }

    SmIpcInit();
    if (!sys_mng_restore_ipc()) {
        LOG_ERR("resume_from_suspend: IPC restore failed");
        return;
    }

    LOG_INF("Resume Time %dms", sys_mng_get_resume_elapsed_ms());
}

/**
 * \brief System manager task function.
 * \param pvParameters Task parameters (unused).
 */
void vTask_SysMng(void *pvParameters, void *b, void *c)
{
    uint32_t cmd_value;

    asoc_chip_ctrl_store();
    if (0) { // FIXME handle_cold_boot()) {
        LOG_ERR("Failed to handle cold boot...");
        while (1);
    }

    while(1) {
        k_msgq_get(&s_sys_mng_ipc_cmd_queue, &cmd_value, K_FOREVER); //) {
        int rc = sys_mng_process_ipc_command(cmd_value);
        if (rc != 0) {
            LOG_INF("[sys_mng] ERROR: process command failed: %d", rc);
        }
        /*} else {
            k_msleep(1000); // 10
        }*/
    }
}

/**
 * @brief    create system manager task
 *
 * Also registers sys_mng-specific callbacks into the standalone power
 * layer modules so they can operate correctly when the full sys_mng
 * framework is in use.
 */
void __attribute__((used)) sys_mng_task(void)
{

    if (pm_core_init() != PM_STATUS_OK) {
        LOG_ERR("sys_mng_task: pm_core_init failed");
    }

    if (s_sys_mng_tid != NULL) {
        return;
    }

    s_sys_mng_tid = k_thread_create(&s_sys_mng_thread_data,
                                    s_stack_sys_mng,
                                    K_THREAD_STACK_SIZEOF(s_stack_sys_mng),
                                    vTask_SysMng,
                                    NULL, NULL, NULL,
                                    SYS_MNG_TASK_PRIORITY,
                                    0,
                                    K_NO_WAIT);
    if (s_sys_mng_tid != NULL) {
        k_thread_name_set(s_sys_mng_tid, "SysMng");
    }
}
