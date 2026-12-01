/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/kernel.h>
#include <zephyr/shell/shell.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/logging/log.h>
#include <zephyr/pm/device.h>
#if CONFIG_ASOC
#include <asoc.h>
#endif
#include "image_parser.h"
#include "gpt_parser.h"

LOG_MODULE_DECLARE(system_manager, CONFIG_LOG_DEFAULT_LEVEL);

void p_boot_from_emmc_handler(void);
int32_t sd_boot_flow();
int32_t xspi_boot_flow(boot_src_t boot_src);

static int cmd_boot_sd(const struct shell *sh, size_t argc, char *argv[])
{
	shell_print(sh, "Booting U-Boot...\n");

	sd_boot_flow();

	return 0;
}

static int cmd_boot_emmc(const struct shell *sh, size_t argc, char *argv[])
{
	shell_print(sh, "Booting U-Boot...\n");

	p_boot_from_emmc_handler();

	return 0;
}

static int cmd_boot_xspi(const struct shell *sh, size_t argc, char *argv[])
{
	shell_print(sh, "Booting U-Boot...\n");

	xspi_boot_flow(BOOT_SRC_SPI_NOR);

	return 0;
}

static int cmd_boot_any(const struct shell *sh, size_t argc, char *argv[])
{
	shell_print(sh, "Booting U-Boot...\n");
	int ret;
	int boot_src;

	boot_src = shell_strtol(argv[1], 10, &ret);
	if (ret < 0) {
		return ret;
	}

	if (boot_src < 0) {
		/* Check boot source */
		boot_src = read_boot_src();
	}
	shell_print(sh, "Boot source %d\n", boot_src);

	if (boot_src == BOOT_SRC_SPI_NOR || boot_src == BOOT_SRC_SPI_NAND) {
		if (!(boot_src == BOOT_SRC_SPI_NAND)) {
			ret = sd_boot_flow();
			if (ret == 0) {
				return ret;
			}
			LOG_INF("SD boot flow failed (rc=%d), falling back to XSPI boot flow", ret);
		}
		ret = xspi_boot_flow(boot_src);
	} else if (boot_src == BOOT_SRC_EMMC) {
		p_boot_from_emmc_handler();
	}

	return 0;
}

extern uint8_t __preload_buf_start[];

static int cmd_init_abmode(const struct shell *sh, size_t argc, char *argv[])
{
	int ret = get_partition_info(__preload_buf_start);

	if (ret != 0) {
		return ret;
	}

	return image_parser_init_abmode_from_misc(IMAGE_PARSER_BOOT_SLOT_A);
}

#define HELP_NONE "[none]"

SHELL_STATIC_SUBCMD_SET_CREATE(
	syna_cmds,
	SHELL_CMD_ARG(boot_xspi, NULL, HELP_NONE, cmd_boot_xspi, 1, 0),
	SHELL_CMD_ARG(boot_sd, NULL, HELP_NONE, cmd_boot_sd, 1, 0),
	SHELL_CMD_ARG(boot_emmc, NULL, HELP_NONE, cmd_boot_emmc, 1, 0),
	SHELL_CMD_ARG(boot, NULL, HELP_NONE, cmd_boot_any, 2, 0),
	SHELL_CMD_ARG(init_abmode, NULL, HELP_NONE, cmd_init_abmode, 1, 0),
	SHELL_SUBCMD_SET_END);

static int cmd_default_handler(const struct shell *sh, size_t argc, char **argv)
{
	shell_error(sh, "%s unknown parameter: %s", argv[0], argv[1]);

	return -EINVAL;
}

SHELL_CMD_REGISTER(syna, &syna_cmds, "syna cmds", cmd_default_handler);
