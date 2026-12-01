/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/**
 * \file		pm_device.h
 *
 *
 * \brief		Enumeration of pin names and mux functionalities for each pin
 *
 * \details		This enum defines the ball numbers to be used when handling pins functions and configurations
 */

#ifndef PM_DEVICE_H
#define PM_DEVICE_H

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*                              Include files
*******************************************************************************/

#include <stdbool.h>
#include <stdint.h>

/*******************************************************************************
*                          Function Prototypes
*******************************************************************************/

/**
* \addtogroup group_pinmux_platform_function
* \{
* \brief Platform Specific functions
*/

/*******************************************************************************
*                  Function Name: asoc_chip_ctrl_store
******************************************************************************
*
* Store current SoC register values used for power control.
*
*******************************************************************************/
void asoc_chip_ctrl_store(void);

/*******************************************************************************
*                  Function Name: asoc_chip_ctrl_poweron
******************************************************************************
*
* Restore SoC power-control registers from saved values.
*
*******************************************************************************/
void asoc_chip_ctrl_poweron(void);

/*******************************************************************************
*                  Function Name: asoc_chip_ctrl_poweroff
******************************************************************************
*
* Apply SoC power-off register configuration.
*
*******************************************************************************/
void asoc_chip_ctrl_poweroff(void);

#define PM_SELF_DOMAIN_ID    PD_INSTANCE_0

/** \brief Instance identifiers of power manager framework */
typedef enum {
	PD_INSTANCE_0 = 0,
	PD_INSTANCE_COUNT,
} pd_instance_en;

/**
 * \brief Power state selection enumeration
 */
typedef enum {
    SM_PM_STATE_ON = 0x8,
    SM_PM_STATE_FULL_RET = 0x5,
    SM_PM_STATE_MEM_RET = 0x2,
    SM_PM_STATE_STANDBY = 0x0,
    SM_PM_STATE_COUNT = 0x9,
} power_state_e;

/**
 * \brief Physical power supply rail a peripheral device is connected to.
 *
 * SL2610 topology:
 *   DEV_PM_DOMAIN_SM   – Low power domain  (PPU0 / PD_INSTANCE_0)
 */
typedef enum {
    DEV_PM_DOMAIN_SM    = 0,  /**< Low-power rail (PD_INSTANCE_0) */
    DEV_PM_DOMAIN_ASOC  = 1,  /**< High-power rail  */
    DEV_PM_DOMAIN_AON,      /**< Always-on rail – never power-gated    */
    DEV_PM_DOMAIN_COUNT
} dev_pm_domain_t;

/**
 * \brief Decoded PCSM hardware power-state snapshot for a domain.
 *
 * Returned by pm_get_power_state().  Both fields are decoded from the
 * pcsm_reg_state_sts::pcsm_curr_st / pcsm_prev_st bit-fields and expressed
 * as power_state_e values.
 */
typedef struct {
    power_state_e curr;  /**< Current hardware power state of the domain  */
    power_state_e prev;  /**< Previous hardware power state of the domain */
} pm_domain_power_state_t;


/**
 * \brief Return a human-readable string for a dev_pm_domain_t value.
 */
static inline const char *pm_pwr_domain_str(dev_pm_domain_t domain)
{
    switch (domain) {
    case DEV_PM_DOMAIN_SM:  return "SM";
    case DEV_PM_DOMAIN_AON: return "AON";
    default:                 return "?";
    }
}

/**
 * \brief Return a human-readable string for a power_state_e hardware value.
 */
static inline const char *pm_hw_state_str(power_state_e state)
{
    switch (state) {
    case SM_PM_STATE_ON:       return "ON";
    case SM_PM_STATE_FULL_RET: return "FULL_RET";
    case SM_PM_STATE_MEM_RET:  return "MEM_RET";
    case SM_PM_STATE_STANDBY:  return "STANDBY";
    default:                return "?";
    }
}

/**
 * \brief   Bitfield overlay for CHIP_RST_CAUSE_STS register.
 */
typedef struct {
    uint32_t pad_rst_sts     : 1; /**< [0] PAD reset caused chip reset            */
    uint32_t por_rst_sts     : 1; /**< [1] POR reset caused reset                 */
    uint32_t srst_sts        : 1; /**< [2] Chip Software Reset                    */
    uint32_t fault_rst_sts   : 1; /**< [3] MCU reset from Fault Manager           */
    uint32_t memret_rst_sts  : 1; /**< [4] Reset due to memory retention transition */
    uint32_t fullret_rst_sts : 1; /**< [5] Reset due to full retention transition */
    uint32_t standby_rst_sts : 1; /**< [6] Reset due to standby transition        */
    uint32_t reserved        :25;
} chip_rst_cause_sts_t;

/*
 * PCSM wakeup event enumeration.
 * Lists all possible wakeup sources for PCSM.
 */
typedef enum {
    PM_WAKEUP_GPIO0 = 0,        /**< GPIO0 wake source bit */
    PM_WAKEUP_GPIO1,            /**< GPIO1 wake source bit */
    PM_WAKEUP_GPIO2,            /**< GPIO2 wake source bit */
    PM_WAKEUP_GPIO3,            /**< GPIO3 wake source bit */
    PM_WAKEUP_GPIO4,            /**< GPIO4 wake source bit */
    PM_WAKEUP_SLOWCLK_WDOG,     /**< Slow clock watchdog wake source bit */
    PM_WAKEUP_SLOWCLK_WDOG_RST, /**< Slow clock watchdog reset wake source bit */
    PM_WAKEUP_SLOWCLK_TIMER,    /**< Slow clock timer wake source bit */
    PM_WAKEUP_CSYS_PWRUP,       /**< CSYS power-up wake source bit */
    PM_WAKEUP_COUNT             /**< Number of wakeup sources */
} pm_wakeup_event_e;

/**
 * @brief One entry in the PCSM GPIO wakeup map.
 *
 * Ties a pm_wakeup_event_e index to the physical GPIO port, absolute pin
 * number, and the port-relative pin mask used by the GPIO driver.
 */
typedef struct {
    uint8_t  port;      /**< GPIO port identifier (gpio_instance_en)     */
    uint8_t  pin;       /**< Absolute GPIO pin number (e.g. GPIO7)        */
    uint32_t pin_mask;  /**< Port-relative pin mask (e.g. GPIO_7 = 0x80) */
} pm_wakeup_gpio_entry_t;

int32_t pm_soc_drv_hook(pd_instance_en pd_id, power_state_e pwr_policy);
int32_t mcu_domain_soc_domain_self(void);
int32_t clear_rst_cause_flags(pd_instance_en id);
uint32_t read_rst_cause_flags(pd_instance_en id);
const char* rst_cause_str(uint32_t rst_val);

/******************************************************************************/

#endif     /* PM_DEVICE_H */
