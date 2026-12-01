/*
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Copyright (c) 2026 Synaptics Incorporated
 */
#include <errno.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <cmsis_compiler.h>
#include "con_boot_srw1500_regs.h"
#include "con_boot.h"
#include "con_boot_platform.h"
#include "con_boot_time.h"
#include "con_boot_trace.h"
#include "con_boot_windows.h"
#include "con_boot_transfer.h"
#include "con_boot_console.h"

#define ARR_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#define BT_ACCESS_STATUS_ADDR CON_BOOT_BT_ACCESS_STATUS_ADDR
#define BT_DOWNLOAD_STATUS_ADDR (BT_ACCESS_STATUS_ADDR + 0x4U)
#define BT_CONSOLE_MAILBOX_ADDR (BT_ACCESS_STATUS_ADDR + 0x8U)
#define BT_ENABLE_BIT (1U << 1)
#define BT_BOOT_VALID (1U << 0)
#define BT_RESET_BIT (1U << 5)
#define BT_BOOT_WAKE_REQ_MASK (0xFFU << 6) /* BT boot also requires WLAN awake */
#define BT_RESET_DELAY 20000U
#define ACCESS_GRANTED 0xAAAAAAAAU
#define DOWNLOAD_COMPLETE 0xFFFFFFFFU
#define ACCESS_TIMEOUT_MS 20000U
#define ACCESS_POLL_INTERVAL_MS 60U

// fw resource specific
#define BT_IMAGE_PREFIX_SIZE 20U
#define BT_META_HEADER_SIZE 16U
#define BT_META_SECTION_SIZE 8U
#define BT_BOOT_MAX_FILES 16U
#define BT_BOOT_TIMEOUT_MS 30000U

static const con_boot_window mcu2css[] = {
	{ 4U, CON_BOOT_BT_MCU2CSS_WINDOW4_ADDR, CON_BOOT_BT_MCU2CSS_WINDOW4_SIZE, CON_BOOT_BT_MCU_RAM_BASE },
};

static const con_boot_window css2mcu[] = {
	{ 4U, CON_BOOT_BT_CSS2MCU_WINDOW4_ADDR, CON_BOOT_BT_CSS2MCU_WINDOW_SIZE, CON_BOOT_MCU_SYSCTRL_ADDR },
	{ 5U, CON_BOOT_BT_CSS2MCU_WINDOW5_ADDR, CON_BOOT_BT_CSS2MCU_WINDOW_SIZE, CON_BOOT_MCU_SPROT_MBOX_ADDR },
};

static const con_boot_window_config windows = {
	mcu2css, ARR_SIZE(mcu2css),
	css2mcu, ARR_SIZE(css2mcu)
};

static bool bt_initialized;
static bool bt_cold_boot = true;
static bool bt_download_complete;

static void power_off(void)
{
	uint32_t css_ctl;

	CON_BOOT_TRACE("BT power off begin: clear CSS_CTL enable bit");

	CON_BOOT_ATOMIC_BLOCK({
		con_boot_bus_read32(CON_BOOT_GGC_BASE + GGC_CSS_CTL_OFFSET, &css_ctl);
		con_boot_bus_write32(CON_BOOT_GGC_BASE + GGC_CSS_CTL_OFFSET, css_ctl & ~BT_ENABLE_BIT);
	});

	CON_BOOT_TRACE("BT power off complete: CSS_CTL=0x%08x", css_ctl & ~BT_ENABLE_BIT);
}

static void assert_reset(void)
{
	uint32_t pwr_ctrl;

	CON_BOOT_TRACE("BT reset sequence begin");

	con_boot_bus_read32(CON_BOOT_GBL_SEC_BASE + GBL_SEC_PWR_CTRL_OFFSET, &pwr_ctrl);
	con_boot_bus_write32(CON_BOOT_GBL_SEC_BASE + GBL_SEC_PWR_CTRL_OFFSET, pwr_ctrl | BT_RESET_BIT);

	for (uint32_t i = 0U; i < BT_RESET_DELAY; ++i)
		__NOP();

	con_boot_bus_read32(CON_BOOT_GBL_SEC_BASE + GBL_SEC_PWR_CTRL_OFFSET, &pwr_ctrl);
	con_boot_bus_write32(CON_BOOT_GBL_SEC_BASE + GBL_SEC_PWR_CTRL_OFFSET, pwr_ctrl & ~BT_RESET_BIT);

	CON_BOOT_TRACE("BT reset sequence complete PWR_CTRL=0x%08x", pwr_ctrl & ~BT_RESET_BIT);
}

static void set_wake_request(void)
{
	uint32_t pwr_ctrl;

	CON_BOOT_TRACE("BT wake request begin: set PWR_CTRL wake field");

	CON_BOOT_ATOMIC_BLOCK({
		con_boot_bus_read32(CON_BOOT_GBL_SEC_BASE + GBL_SEC_PWR_CTRL_OFFSET, &pwr_ctrl);

		pwr_ctrl |= BT_BOOT_WAKE_REQ_MASK;
		con_boot_bus_write32(CON_BOOT_GBL_SEC_BASE + GBL_SEC_PWR_CTRL_OFFSET, pwr_ctrl);
	});

	CON_BOOT_TRACE("BT wake request complete: PWR_CTRL=0x%08x", pwr_ctrl);
}

static void power_on(void)
{
	uint32_t css_ctl;

	CON_BOOT_TRACE("BT power on begin: set CSS_CTL enable bit");

	CON_BOOT_ATOMIC_BLOCK({
		con_boot_bus_read32(CON_BOOT_GGC_BASE + GGC_CSS_CTL_OFFSET, &css_ctl);
		con_boot_bus_write32(CON_BOOT_GGC_BASE + GGC_CSS_CTL_OFFSET, css_ctl | BT_ENABLE_BIT);
	});

	CON_BOOT_TRACE("BT power on complete: CSS_CTL=0x%08x", css_ctl | BT_ENABLE_BIT);
}

/*
 * Determine whether WLAN is still held in reset during cold boot.
 *
 * The PMS architecture specifies that secondary subsystems are held in
 * reset after cold boot until the initial M52/PIE initialization completes.
 * A reset-active state is represented by one or more bits set in
 * GLOBAL_SEC.PWR_CTRL.
 *
 * WLAN reset_core() clears WLAN_RESET_BITS as part of WLAN initialization.
 * Therefore, during the sequential initial boot flow:
 *
 *   - Any WLAN reset bit set means WLAN has not been initialized yet.
 *   - All WLAN reset bits clear means WLAN initialization has already
 *     progressed past the reset-release stage.
 *
 * BT uses this hardware state during its first initialization to decide
 * whether BT must perform assert_reset(). After a successful download,
 * bt_cold_boot is false and the power-off/reset/power-on sequence is skipped.
 * Wake requests and window mappings are restored on every initialization.
 *
 * This avoids maintaining separate software state for WLAN initialization.
 * The initial WLAN/BT boot calls are required to be sequential.
 */
static bool wlan_is_in_reset(void)
{
	uint32_t pwr_ctrl;
	con_boot_bus_read32(CON_BOOT_GBL_SEC_BASE + GBL_SEC_PWR_CTRL_OFFSET, &pwr_ctrl);

	return (pwr_ctrl & WLAN_RESET_BITS) != 0U;
}

static int32_t bt_map_destination(uint32_t address, size_t size, uint32_t *mapped)
{
	if (address < CON_BOOT_BT_MCU_RAM_BASE ||
	    address - CON_BOOT_BT_MCU_RAM_BASE >= CON_BOOT_BT_MCU2CSS_WINDOW4_SIZE ||
	    size > CON_BOOT_BT_MCU2CSS_WINDOW4_SIZE - (address - CON_BOOT_BT_MCU_RAM_BASE))
		return -EINVAL;
	*mapped = CON_BOOT_BT_MCU2CSS_WINDOW4_ADDR + address - CON_BOOT_BT_MCU_RAM_BASE;
	return 0;
}

int32_t con_boot_bt_init(void)
{
	CON_BOOT_TRACE_TIME_START(init_start_ms);

	bt_initialized = false;
	bt_download_complete = false;

	CON_BOOT_TRACE("BT init start");

	if (bt_cold_boot) {

		power_off();

		if (wlan_is_in_reset())
			assert_reset();
		else
			CON_BOOT_TRACE("BT reset skipped because WLAN is active");
	}

	set_wake_request();

	CON_BOOT_TRACE("BT GSC window setup begin");

	if (con_boot_configure_windows(&windows) != 0) {
		CON_BOOT_TRACE("BT window configuration failed");
		return -EIO;
	}

	CON_BOOT_TRACE("BT window configuration complete");

	if (bt_cold_boot)
		power_on();

	const uint32_t start_ms = con_boot_time_ms();

	CON_BOOT_TRACE("BT ACCESS_GRANTED polling begin timeout_ms=%u", (unsigned)ACCESS_TIMEOUT_MS);
	do {
		// Delay to avoid TZC access before its configuration completes
		con_boot_delay_ms(ACCESS_POLL_INTERVAL_MS);

		uint32_t grant = 0U;
		int32_t ret = con_boot_bus_read32(BT_ACCESS_STATUS_ADDR, &grant);

		if ((ret == 0) && (grant == ACCESS_GRANTED)) {
			bt_initialized = true;

			CON_BOOT_TRACE("BT init complete ACCESS_GRANTED after %u ms; total time=%u ms",
			               (unsigned)(con_boot_time_ms() - start_ms),
			               (unsigned)CON_BOOT_TRACE_TIME_ELAPSED(init_start_ms));
			return 0;
		}
	} while ((uint32_t)(con_boot_time_ms() - start_ms) < ACCESS_TIMEOUT_MS);

	CON_BOOT_TRACE("BT ACCESS_GRANTED polling timed out");

	return -ETIMEDOUT;
}

int32_t con_boot_bt_download(const con_boot_file_info *files, size_t file_count, uint32_t timeout_ms)
{
	CON_BOOT_TRACE_TIME_START(download_start_ms);

	if (timeout_ms == 0U)
		return -EINVAL;

	if (!bt_initialized)
		return -EACCES;

	if (bt_download_complete)
		return -EALREADY;

	CON_BOOT_TRACE("BT payload transfer start files=%u timeout_ms=%u", (unsigned)file_count, timeout_ms);

	int32_t ret = con_boot_transfer_files(files, file_count, timeout_ms);
	if (ret != 0) {
		CON_BOOT_TRACE("BT payload transfer failed: %d", ret);
		return ret;
	}

	ret = con_boot_bus_write32(BT_DOWNLOAD_STATUS_ADDR, DOWNLOAD_COMPLETE);
	if (ret != 0) {
		CON_BOOT_TRACE("BT download-complete write failed: %d", ret);
		return ret;
	}

	uint32_t status;
	ret = con_boot_bus_read32(BT_DOWNLOAD_STATUS_ADDR, &status);
	if (ret != 0) {
		CON_BOOT_TRACE("BT download-complete readback failed: %d", ret);
		return ret;
	}
	if (status != DOWNLOAD_COMPLETE) {
		CON_BOOT_TRACE("BT download-complete readback mismatch: 0x%08x", (unsigned)status);
		return -EIO;
	}

	bt_download_complete = true;

#if defined(CONFIG_CON_BOOT_SECURE_DEBUG_BT)
	ret = con_boot_bt_secure_debug_process();
	if (ret != 0) {
		CON_BOOT_TRACE("BT secure debug handshake failed ret=%d", ret);
		return ret;
	}
#endif

	ret = bl_console_read_and_handoff(BT_CONSOLE_MAILBOX_ADDR, &mcu2css[0]);
	if (ret != 0) {
		CON_BOOT_TRACE("BT console handoff failed: %d", ret);
		return ret;
	}
	CON_BOOT_TRACE("BT console handoff complete");
	CON_BOOT_TRACE("BT download complete total time=%u ms",
	               (unsigned)CON_BOOT_TRACE_TIME_ELAPSED(download_start_ms));

	if (bt_cold_boot)
		bt_cold_boot = false;

	return 0;
}

int32_t con_boot_bt_fixed_flash_download(void)
{
	const uint32_t base = CON_BOOT_BT_FLASH_BASE;
	const size_t extent = CON_BOOT_BT_FLASH_SIZE;
	uint32_t header[BT_META_HEADER_SIZE / sizeof(uint32_t)];
	con_boot_file_info files[BT_BOOT_MAX_FILES];
	size_t count = 0U;

	if (extent == 0U)
		return -ENOTSUP;

	if (extent < BT_IMAGE_PREFIX_SIZE + sizeof(header) ||
	    extent > UINT32_MAX + 1ULL - base)
		return -EINVAL;

	int32_t ret = con_boot_flash_read(base + BT_IMAGE_PREFIX_SIZE, header, sizeof(header));
	if (ret != 0)
		return ret;

	const uint32_t meta_size = header[0];
	uint32_t mapped;
	if (meta_size < BT_META_HEADER_SIZE || meta_size > extent - BT_IMAGE_PREFIX_SIZE ||
	    (meta_size - BT_META_HEADER_SIZE) % BT_META_SECTION_SIZE != 0U ||
	    bt_map_destination(header[1], meta_size, &mapped) != 0) {

		return -EINVAL;
	}

	const size_t sections = (meta_size - BT_META_HEADER_SIZE) / BT_META_SECTION_SIZE;
	if (sections > BT_BOOT_MAX_FILES - 2U) /* Metadata pointer and metadata. */
		return -EINVAL;

	files[count++] = (con_boot_file_info) {
		.source = &header[1],
		.source_size = sizeof(header[1]),
		.source_type = CON_BOOT_SOURCE_BUFFER,
		.dest_addr = CON_BOOT_BT_META_POINTER_ADDR
	};
	files[count++] = (con_boot_file_info) {
		.source = (const void *)(uintptr_t)(base + BT_IMAGE_PREFIX_SIZE),
		.source_size = meta_size,
		.source_type = CON_BOOT_SOURCE_FLASH,
		.dest_addr = mapped
	};

	size_t offset = BT_IMAGE_PREFIX_SIZE + meta_size;
	for (size_t i = 0U; i < sections; ++i) {
		uint32_t section[BT_META_SECTION_SIZE / sizeof(uint32_t)];
		ret = con_boot_flash_read(base + BT_IMAGE_PREFIX_SIZE + BT_META_HEADER_SIZE +
		                         (uint32_t)i * BT_META_SECTION_SIZE, section, sizeof(section));
		if (ret != 0)
			return ret;

		if (section[0] == 0U || section[0] > extent - offset ||
		    bt_map_destination(section[1], section[0], &mapped) != 0)
			return -EINVAL;

		files[count++] = (con_boot_file_info) {
			.source = (const void *)(uintptr_t)(base + (uint32_t)offset),
			.source_size = section[0],
			.source_type = CON_BOOT_SOURCE_FLASH,
			.dest_addr = mapped
		};
		offset += section[0];
	}
	return con_boot_bt_download(files, count, BT_BOOT_TIMEOUT_MS);
}
