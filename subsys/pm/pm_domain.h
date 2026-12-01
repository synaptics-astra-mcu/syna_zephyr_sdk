/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/**
* \file    pm_domain.h
*
* \brief   ASOC (CA55) and MCU-domain power management API declarations.
*
*/

#ifndef __DOMAIN_PM_H__
#define __DOMAIN_PM_H__

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                              Include files
*******************************************************************************/

#include <stdint.h>
#include <stdbool.h>
#include "pm_device.h"
#include "sm_common.h"
#include "pm_runtime.h"
#include "pm_core.h"

/*******************************************************************************
*                               API Groups
*******************************************************************************/

/**
 * @defgroup DOMAIN_PM ASOC Power Management
 * @brief Power management for the CA55 application processor complex and DDR.
 * @{
 */

/**
 * @defgroup MCU_DOMAIN MCU Domain Low-Power Sequencer
 * @brief Deep-sleep sequencer and peripheral PM registry
 *        for the CM52 MCU domain.
 * @{
 */

/**
* \brief Return the MCU domain identifier used by low-power services.
*
* \return Domain identifier.
*/
int32_t pm_domain_domain_self(void);

/**
* \brief Return the configured MCU sleep mode.
*
* \return One of the MCU sleep mode values configured at build/runtime.
*/
int32_t pm_domain_get_sleep_mode(void);

/**
 * @brief ASOC (CA55) power states.
 *
 * Used as the @p target / @p from argument for the unified
 * pm_domain_asoc_enter() / pm_domain_asoc_exit() interface.
 */
typedef enum {
    DOMAIN_PM_ACTIVE   = 0, /**< CA55 running, DDR active                           */
    DOMAIN_PM_SUSPEND,      /**< CA55 held in reset, DDR controller in self-refresh  */
    DOMAIN_PM_POWEROFF,     /**< CA55 isolated, DDR fully powered down               */
} asoc_domain_state_t;

/**
 * @brief Board power states.
 *
 * Used as the @p target / @p from argument for the unified
 * pm_domain_board_enter() / pm_domain_board_exit() interface.
 */
typedef enum {
    BOARD_PM_ACTIVE     = 0, /**< All rails on, full power                          */
    BOARD_PM_DDR_RETAIN,     /**< VCORE on, DDR VDDM/VTT on, GPIO wakeup armed      */
    BOARD_PM_SUSPEND,        /**< VCORE off, DDR rails off (DDR in self-refresh)     */
    BOARD_PM_POWEROFF,       /**< VCORE off, DDR rails off (DDR fully removed)       */
} board_pm_state_t;

/**
* \brief Enter PM domain sequencing for ASOC+board.
*
* \param name    Human-readable PM state name for logging.
* \param board   Board PM target state.
* \param domain  ASOC domain PM target state.
* \param mcu     MCU PM target state value.
*
* \return PM_STATUS_OK on success, error code otherwise.
*/
pm_status_t pm_domain_enter(const char *name,
                            board_pm_state_t board,
                            asoc_domain_state_t domain,
                            int32_t mcu);

/**
* \brief Exit PM domain sequencing for board+ASOC.
*
* \param name    Human-readable PM state name for logging.
* \param board   Board PM source state.
* \param domain  ASOC domain PM source state.
*
* \return PM_STATUS_OK on success, error code otherwise.
*/
pm_status_t pm_domain_exit(const char *name,
                           board_pm_state_t board,
                           asoc_domain_state_t domain);

/**
* \brief Re-initialize board buses after MCU wakeup (for example IO-expander I2C).
*/
void board_pm_post_wakeup(void);

/**
* \brief Dump PM registry and domain state information.
*/
void pm_domain_dump_mcu_status(void);

typedef void (*mcu_domain_wakeup_cb_t)(uint32_t wakeup_flags);

/**
* \brief Register callback invoked after wake from deep sleep.
*
* \param cb  Callback function, NULL to clear.
*/
void pm_domain_register_wakeup_cb(mcu_domain_wakeup_cb_t cb);

typedef int32_t (*mcu_domain_aon_gpio_fn_t)(void);

/**
* \brief Register board-specific AON GPIO wakeup arm/disarm callbacks.
*
* \param enable_fn   Callback used to arm AON GPIO wakeups.
* \param disable_fn  Callback used to disarm AON GPIO wakeups.
*/
void pm_domain_register_aon_gpio_wakeup_fns(mcu_domain_aon_gpio_fn_t enable_fn,
                                              mcu_domain_aon_gpio_fn_t disable_fn);

/**
* \brief Initialize PM runtime registry and domain transition settings.
*
* \param pd_id  Power-domain identifier.
* \param enable_dynamic_transition  Dynamic transition enable flag.
*/
void pm_domain_init(pd_instance_en pd_id, bool enable_dynamic_transition);;

/** @} */ /* end of MCU_DOMAIN group */

/** @} */ /* end of DOMAIN_PM group */

#ifdef __cplusplus
}
#endif

#endif /* __DOMAIN_PM_H__ */
