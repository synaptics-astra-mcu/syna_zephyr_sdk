/*
 * Copyright (c) 2026 Synaptics Incorporated
 * SPDX-License-Identifier: Apache-2.0
 */

#include <errno.h>
#include <stdlib.h>
#include <string.h>

#include <zephyr/devicetree.h>
#include <zephyr/shell/shell.h>
#include <zephyr/sys/sys_io.h>
#include <zephyr/sys/util.h>

#include <soc.h>
#include "soc_regs.h"

#define SRW1500_GGC_CSS_CTL_OFFSET 0x064u
#define SRW1500_GGC_BT_REG_EN      BIT(1)

static int parse_uint32_argument(const struct shell *sh, const char *argument_text, uint32_t *parsed_value)
{
	char *end;
	unsigned long parsed;

	errno = 0;
	parsed = strtoul(argument_text, &end, 0);
	if (errno != 0 || end == argument_text || *end != 0 || parsed > UINT32_MAX) {
		shell_error(sh, "Invalid number: %s", argument_text);
		return -EINVAL;
	}
	*parsed_value = (uint32_t)parsed;
	return 0;
}

static int cmd_bt_state(const struct shell *sh, size_t argc, char **argv)
{
	uintptr_t control_register = SRW1500_GGC_BASE + SRW1500_GGC_CSS_CTL_OFFSET;
	uint32_t bt_enabled;

	if (argc == 1) {
		shell_print(sh, "BT is %s", (sys_read32(control_register) & SRW1500_GGC_BT_REG_EN) ?
			    "ON" : "OFF");
		return 0;
	}
	if (argc != 2 || parse_uint32_argument(sh, argv[1], &bt_enabled) != 0) {
		shell_error(sh, "Usage: pm bt_state [0|1]");
		return -EINVAL;
	}
	if (bt_enabled != 0U) {
		sys_set_bits(control_register, SRW1500_GGC_BT_REG_EN);
	} else {
		sys_clear_bits(control_register, SRW1500_GGC_BT_REG_EN);
	}
	return 0;
}


static int cmd_pm_wake_sources(const struct shell *sh, size_t argc, char **argv)
{
	uint32_t wlan_enabled, bt_enabled, gpio_mask, gpio_polarity_mask;
	struct wakeup_config config;
	int status;

	if (argc == 1) {
		status = srw1500_get_configured_wakeup_src(&config);
		if (status != 0) {
			shell_error(sh, "Wake-source query failed: %d", status);
			return status;
		}
		shell_print(sh,
			   "Wake mask=0x%03x polarity=0x%02x",
			   config.event_mask, config.polarity_mask);
		return 0;
	}
	if (argc != 5 || parse_uint32_argument(sh, argv[1], &wlan_enabled) != 0 ||
	    parse_uint32_argument(sh, argv[2], &bt_enabled) != 0 ||
	    parse_uint32_argument(sh, argv[3], &gpio_mask) != 0 ||
	    parse_uint32_argument(sh, argv[4], &gpio_polarity_mask) != 0) {
		shell_error(sh,
			    "Usage: pm wake_sources <wlan 0|1> <bt 0|1> "
			    "<gpio-mask> <gpio-polarity-mask>");
		return -EINVAL;
	}
	if (wlan_enabled > 1U || bt_enabled > 1U) {
		shell_error(sh, "Boolean wake settings must be 0 or 1");
		return -EINVAL;
	}

	config.event_mask = (uint16_t)(gpio_mask & 0x1fU);
	if (wlan_enabled != 0U) {
		config.event_mask |= SRW1500_WAKE_WLAN;
	}
	if (bt_enabled != 0U) {
		config.event_mask |= SRW1500_WAKE_BT;
	}
	config.polarity_mask = gpio_mask != 0U ?
		(uint16_t)(gpio_polarity_mask & 0x1fU) : 0U;
	status = srw1500_configure_wakeup_src(&config);
	if (status != 0) {
		shell_error(sh, "Wake-source configuration failed: %d", status);
		return status;
	}
	shell_print(sh,
		   "Wake config set: mask=0x%03x polarity=0x%02x",
		   config.event_mask, config.polarity_mask);
	return 0;
}


static int cmd_pm_sleep_control(const struct shell *sh, size_t argc, char **argv)
{
	uint32_t blocker_id, sleep_allowed;

	if (argc != 3 || parse_uint32_argument(sh, argv[1], &blocker_id) != 0 ||
	    parse_uint32_argument(sh, argv[2], &sleep_allowed) != 0) {
		shell_error(sh, "Usage: pm sleep_control <blocker 0..2> <allow 0|1>");
		return -EINVAL;
	}
	if (blocker_id >= SRW1500_SLEEP_BLOCKER_COUNT) {
		shell_error(sh, "Blocker must be 0 (MHD), 1 (BTSS), or 2 (APP)");
		return -EINVAL;
	}
	srw1500_set_sleep_ctrl((enum srw1500_sleep_blocker)blocker_id, sleep_allowed != 0U);
	shell_print(sh, "Sleep %s for blocker %u", sleep_allowed != 0U ? "allowed" : "blocked", blocker_id);
	return 0;
}

static int cmd_pm_state(const struct shell *sh, size_t argc, char **argv)
{
	enum pm_state state;
	const char *state_name;
	int ret;

	if (argc != 2) {
		shell_error(sh, "Usage: pm state <retention|memory|standby>");
		return -EINVAL;
	}

	if (strcmp(argv[1], "retention") == 0) {
		state = PM_STATE_SUSPEND_TO_IDLE;
		state_name = "logic retention";
	} else if (strcmp(argv[1], "memory") == 0) {
		state = PM_STATE_SUSPEND_TO_RAM;
		state_name = "memory retention";
	} else if (strcmp(argv[1], "standby") == 0) {
		state = PM_STATE_STANDBY;
		state_name = "standby";
	} else {
		shell_error(sh, "Unknown state. Use retention, memory, or standby.");
		return -EINVAL;
	}

	ret = srw1500_set_pm_state(state);
	if (ret != 0) {
		shell_error(sh, "State is not available in cpu-power-states: %d", ret);
		return ret;
	}

	shell_print(sh, "Requested PM state: %s", state_name);
	return 0;
}


SHELL_STATIC_SUBCMD_SET_CREATE(pm_commands,
	SHELL_CMD_ARG(bt_state, NULL, "Get or set BT state (0=off, 1=on)",
		       cmd_bt_state, 1, 1),
	SHELL_CMD_ARG(wake_sources, NULL,
		       "Show/configure wake: <wlan> <bt> <gpio-mask> <polarity> <timer-ms> <wdt-warning> <wdt-expiry> <wdt-ms> <wdt-reset>",
		       cmd_pm_wake_sources, 1, 9),
	SHELL_CMD_ARG(sleep_control, NULL,
		       "Allow/block sleep: <blocker 0=MHD, 1=BTSS, 2=APP> <allow 0|1>",
		       cmd_pm_sleep_control, 3, 0),
	SHELL_CMD_ARG(state, NULL, "Select idle state: retention, memory, or standby",
		       cmd_pm_state, 2, 0),
	SHELL_SUBCMD_SET_END
);

SHELL_CMD_REGISTER(pm, &pm_commands, "srw1500 pm commands", NULL);
