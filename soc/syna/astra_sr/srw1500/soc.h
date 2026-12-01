/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef _SOC_H_
#define _SOC_H_

#define __SAUREGION_PRESENT 1U

#include <cmsis_core_m_defaults.h>

#include <zephyr/pm/pm.h>

enum srw1500_wake_up_src {
	SRW1500_WAKE0_SRC_SDIO_CMD = 0,
	SRW1500_WAKE1_SRC_GPIO5,
	SRW1500_WAKE2_SRC_GPIO0,
	SRW1500_WAKE3_SRC_BT_UART_TXD,
	SRW1500_WAKE4_SRC_BT_DEV_WAKE,
	SRW1500_WAKE_SRC_WDT_SLOW,
	SRW1500_WAKE_SRC_WDT_SLOW_RST,
	SRW1500_WAKE_SRC_SLOW_CLK_TIMER,
	SRW1500_WAKE_SRC_CSYS_PWRUP,
	SRW1500_WAKE_SRC_WLAN,
	SRW1500_WAKE_SRC_BT
};


#define SRW1500_WAKE0_SDIO_CMD        BIT(SRW1500_WAKE0_SRC_SDIO_CMD)
#define SRW1500_WAKE1_GPIO5           BIT(SRW1500_WAKE1_SRC_GPIO5)
#define SRW1500_WAKE2_GPIO0           BIT(SRW1500_WAKE2_SRC_GPIO0)
#define SRW1500_WAKE3_BT_UART_TXD     BIT(SRW1500_WAKE3_SRC_BT_UART_TXD)
#define SRW1500_WAKE4_BT_DEV_WAKE     BIT(SRW1500_WAKE4_SRC_BT_DEV_WAKE)
#define SRW1500_WAKE_WDT_SLOW         BIT(SRW1500_WAKE_SRC_WDT_SLOW)
#define SRW1500_WAKE_WDT_SLOW_RST     BIT(SRW1500_WAKE_SRC_WDT_SLOW_RST)
#define SRW1500_WAKE_SLOW_CLK_TIMER   BIT(SRW1500_WAKE_SRC_SLOW_CLK_TIMER)
#define SRW1500_WAKE_CSYS_PWRUP       BIT(SRW1500_WAKE_SRC_CSYS_PWRUP)
#define SRW1500_WAKE_WLAN             BIT(SRW1500_WAKE_SRC_WLAN)
#define SRW1500_WAKE_BT               BIT(SRW1500_WAKE_SRC_BT)

enum srw1500_sleep_blocker {
	SRW1500_SLEEP_BLOCKER_MHD = 0,
	SRW1500_SLEEP_BLOCKER_BTSS,
	SRW1500_SLEEP_BLOCKER_APP,
	SRW1500_SLEEP_BLOCKER_COUNT,
};

struct wakeup_config {
	/** Bitwise OR of SRW1500_WAKE_* bits for the wake sources to enable. */
	uint16_t event_mask;
	/** GPIO polarity for selected GPIO wake sources: set a bit for active high,
	 * clear it for active low. Preserve unrelated bits when changing polarity.
	 */
	uint16_t polarity_mask;
};

/**
 * @brief Allow or block a module from entering power management.
 *
 * Passing @p allow as false blocks PM entry until the module allows it again.
 *
 * @param module Module whose sleep permission is being changed.
 * @param allow True to allow sleep; false to block it.
 */
void srw1500_set_sleep_ctrl(enum srw1500_sleep_blocker module, bool allow);

/**
 * @brief Set the CPU power state requested by the SRW1500 PM policy.
 *
 * The selected state applies to future idle periods.
 *
 * @param state CPU power state to request.
 * @return 0 on success, or a negative error code.
 */
int srw1500_set_pm_state(enum pm_state state);

/**
 * @brief Configure wake sources and their GPIO polarity.
 *
 * @param config Wake event and polarity masks to apply.
 * @return 0 on success, or a negative error code.
 */
int srw1500_configure_wakeup_src(
	const struct wakeup_config *config);
/**
 * @brief Read the current wake-source configuration.
 *
 * Also reads the slow-clock peripheral configuration.
 *
 * @param config Receives the current wake event and polarity masks.
 * @return 0 on success, or a negative error code.
 */
int srw1500_get_configured_wakeup_src(
	struct wakeup_config *config);

/**
 * @brief Get the wake source that caused the most recent wake-up.
 *
 * @return The identified SRW1500 wake source.
 */
enum srw1500_wake_up_src srw1500_get_wakeup_src(void);

/**
 * @brief Set the MCU software status.
 *
 * @param sw_up True to set the software status as up; false to clear it.
 */
void srw1500_mcu_sw_status_set(bool sw_up);

#endif /* _SOC_H_ */
