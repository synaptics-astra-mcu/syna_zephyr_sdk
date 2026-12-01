/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
*/

#include <zephyr/kernel.h>
#include <zephyr/shell/shell.h>
#if CONFIG_ASOC
#include <asoc.h>
#endif
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/pm/device.h>
#include <zephyr/shell/shell.h>


#include <zephyr/shell/shell.h>
#if defined(CONFIG_SHELL_BACKEND_SERIAL)
#include <zephyr/shell/shell_uart.h>
#endif
#include <zephyr/logging/log.h>
#include <zephyr/pm/device.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/uart.h>

static const struct device *get_console_uart(void)
{
#if DT_NODE_HAS_STATUS(DT_CHOSEN(zephyr_console), okay)
    return DEVICE_DT_GET(DT_CHOSEN(zephyr_console));
#else
    return NULL;
#endif
}

void amp_stop_shell_and_uart(void)
{
    /* 1) Stop shell so it won't read or print anymore */
#if defined(CONFIG_SHELL) && defined(CONFIG_SHELL_BACKEND_SERIAL)
    const struct shell *sh = NULL;
    /* This getter exists in many Zephyr releases. If it's missing in yours,
       you can skip this block or store the shell* at init time and reuse it. */
    extern const struct shell *shell_backend_uart_get_ptr(void);
    sh = shell_backend_uart_get_ptr();
    if (sh) {
        shell_stop(sh);          /* portable replacement for shell_suspend() */
    }
#endif

    const struct device *uart = get_console_uart();
    if (!uart || !device_is_ready(uart)) {
        return; /* Nothing else to do */
    }

    /* 3) Quiesce RX/TX depending on driver API */
#if defined(CONFIG_UART_ASYNC_API)
    /* Stop DMA/IRQ RX immediately for async drivers */
    (void)uart_rx_disable(uart);
#elif defined(CONFIG_UART_INTERRUPT_DRIVEN)
    /* For interrupt-driven API, disable RX/TX IRQs explicitly */
    uart_irq_rx_disable(uart);
    uart_irq_tx_disable(uart);
#endif


}

static int cmd_boota55(const struct shell *sh, size_t argc, char *argv[])
{

#if CONFIG_ASOC
    shell_print(sh, "Booting A55...\n");
    amp_stop_shell_and_uart();
    k_sleep(K_MSEC(1000)); /* Give some time for the shell to stop and UART to quiesce */
    release_asoc(0xE2300000);
#else
    shell_print(sh, "ASOC not enabled, cannot boot A55");
#endif

	return 0;
}

#include <zephyr/cache.h>
#include <zephyr/drivers/flash.h>
#include <stdlib.h>

static const struct device *mp_nvm_flash = DEVICE_DT_GET(DT_NODELABEL(xspi));

#define XSPI_XIP_BASE ((uintptr_t)DT_REG_ADDR_BY_NAME(DT_NODELABEL(xspi), xspi_xip))
#define NVM_STRESS_SCRATCH_OFF  0x0004C000U
#define NVM_STRESS_BURST_LEN    4096U        /* one erased sector == 16 PPs */
#define NVM_STRESS_PP_SIZE      256U         /* NOR page-program size */
#define NVM_STRESS_PATTERN_BASE 0xC0DE0000U
#define NVM_STRESS_MAX_ITERS    200000U

static uint8_t write_buf[NVM_STRESS_BURST_LEN] __aligned(4);
static uint8_t read_buf[NVM_STRESS_BURST_LEN] __aligned(4);

static int cmd_dfu_nvmstress(const struct shell *p_shell, size_t argc, char **argv)
{
	if (argc < 2) {
		shell_error(p_shell, "usage: dfu nvmstress <iters> [off]");
		return -EINVAL;
	}

	uint32_t iters = (uint32_t)strtoul(argv[1], NULL, 0);
	uint32_t off   = (argc >= 3) ? (uint32_t)strtoul(argv[2], NULL, 0) : NVM_STRESS_SCRATCH_OFF;
	uint32_t xip_addr = (uint32_t)(XSPI_XIP_BASE + off);

	if ((iters == 0U) || (iters > NVM_STRESS_MAX_ITERS)) {
		shell_error(p_shell, "iters must be 1..%u", NVM_STRESS_MAX_ITERS);
		return -EINVAL;
	}

	if (!device_is_ready(mp_nvm_flash)) {
		shell_error(p_shell, "xspi not ready");
		return -ENODEV;
	}

	uint8_t *p_write = write_buf;
	uint8_t *p_read  = read_buf;
	uint32_t *p_lwrite = (uint32_t *)p_write;

	for (uint32_t j = 0; j < (NVM_STRESS_BURST_LEN / 4U); j++) {
		p_lwrite[j] = NVM_STRESS_PATTERN_BASE + j;
	}

	uint32_t corrupt_count  = 0;
	uint32_t io_err_count   = 0;
	int first_bad_iter = -1;
	int first_bad_off  = -1;

	shell_print(p_shell, "nvmstress: %u iters @ 0x%08x (scratch), %u B burst (16 PP)",
		    (unsigned)iters, (unsigned)off, (unsigned)NVM_STRESS_BURST_LEN);

	for (uint32_t it = 0; it < iters; it++) {
		int ret = flash_erase(mp_nvm_flash, off, NVM_STRESS_BURST_LEN);

		if (ret < 0) {
			io_err_count++;
			continue;
		}

		ret = flash_write(mp_nvm_flash, off, p_write, NVM_STRESS_BURST_LEN);
		if (ret < 0) {
			io_err_count++;
			continue;
		}

		sys_cache_data_invd_range((void *)xip_addr, NVM_STRESS_BURST_LEN);
		ret = flash_read(mp_nvm_flash, off, p_read, NVM_STRESS_BURST_LEN);
		if (ret < 0) {
			io_err_count++;
			continue;
		}

		if (memcmp(p_read, p_write, NVM_STRESS_BURST_LEN) != 0) {
			corrupt_count++;
			if (first_bad_iter < 0) {
				uint32_t bad = 0;

				while ((bad < NVM_STRESS_BURST_LEN) &&
				       (p_read[bad] == p_write[bad])) {
					bad++;
				}

				first_bad_iter = (int)it;
				first_bad_off  = (int)bad;

				shell_print(p_shell,
					    "  CORRUPT @ iter %u  first_bad_off=%u (PP #%u)",
					    (unsigned)it, (unsigned)bad,
					    (unsigned)(bad / NVM_STRESS_PP_SIZE));

				uint32_t dump_at = bad & ~0x0FU;

				shell_print(p_shell, "  wrote @0x%03x:", (unsigned)dump_at);
				shell_hexdump(p_shell, &p_write[dump_at], 32);
				shell_print(p_shell, "  read  @0x%03x:", (unsigned)dump_at);
				shell_hexdump(p_shell, &p_read[dump_at], 32);
			}
		}

		/* Keep the shell/log backends and SPI IPC thread alive on long runs. */
		if ((it & 0x1FU) == 0U) {
			k_yield();
		}
	}

	shell_print(p_shell,
		    "nvmstress DONE: %u/%u corrupt, %u io-err, first_bad_iter=%d first_bad_off=%d",
		    (unsigned)corrupt_count, (unsigned)iters, (unsigned)io_err_count,
		    first_bad_iter, first_bad_off);

	return 0;
}

#define HELP_NONE "[none]"

SHELL_STATIC_SUBCMD_SET_CREATE(
	syna_cmds,
	SHELL_CMD_ARG(boot_a55, NULL, HELP_NONE, cmd_boota55, 1, 0),
	SHELL_CMD(nvmstress, NULL, NULL, cmd_dfu_nvmstress),
	SHELL_SUBCMD_SET_END);

static int cmd_default_handler(const struct shell *sh, size_t argc, char **argv)
{
	shell_error(sh, "%s unknown parameter: %s", argv[0], argv[1]);

	return -EINVAL;
}

SHELL_CMD_REGISTER(syna, &syna_cmds, "syna cmds", cmd_default_handler);