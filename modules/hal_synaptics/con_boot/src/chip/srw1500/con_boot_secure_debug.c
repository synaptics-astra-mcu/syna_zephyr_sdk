/*
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Copyright (c) 2026 Synaptics Incorporated
 */
#include <errno.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "con_boot.h"
#include "con_boot_srw1500_regs.h"
#include "con_boot_time.h"
#include "con_boot_trace.h"

#if defined(CON_BOOT_PLATFORM_FREERTOS) && \
	(defined(CONFIG_CON_BOOT_SECURE_DEBUG_WLAN) || defined(CONFIG_CON_BOOT_SECURE_DEBUG_BT))
#include "hal_uart.h"
void syna_notify_shell(void);
#endif

#define SECURE_DEBUG_CHALLENGE_READY 0x44424752U
#define SECURE_DEBUG_RESPONSE_READY 0x44424753U
#define SECURE_DEBUG_POLL_INTERVAL_MS 200U
#define SECURE_DEBUG_BT_POLL_INTERVAL_MS 1U
#define SECURE_DEBUG_RESPONSE_SIZE (sizeof(((bl_shared_regn_t *)0)->debug_response))
#define SECURE_DEBUG_RESPONSE_CHAR_COUNT (SECURE_DEBUG_RESPONSE_SIZE * 2U)

#if defined(CONFIG_CON_BOOT_SECURE_DEBUG_WLAN)
#define WLAN_SECURE_DEBUG_TIMEOUT_MS 100000U
#define WLAN_SECURE_DEBUG_SHARED_ADDR \
	(CON_BOOT_WLAN_MCU2CSS_WINDOW0_ADDR + CON_BOOT_WLAN_SHARED_MEM_BASE)

int32_t con_boot_wlan_secure_debug_process(void)
{
	static const char hex_digits[] = "0123456789abcdef";
	uint8_t challenge[sizeof(((bl_shared_regn_t *)0)->debug_challenge)];
	char challenge_hex[sizeof(challenge) * 2U + 1U];
	uint8_t response[SECURE_DEBUG_RESPONSE_SIZE];
	char response_hex[SECURE_DEBUG_RESPONSE_CHAR_COUNT + 1U];
	char response_input[SECURE_DEBUG_RESPONSE_CHAR_COUNT];
	const uint32_t shared_region_addr = WLAN_SECURE_DEBUG_SHARED_ADDR;
	const uint32_t status_addr = shared_region_addr + (uint32_t)offsetof(bl_shared_regn_t, debug_status);
	const uint32_t challenge_addr = shared_region_addr + (uint32_t)offsetof(bl_shared_regn_t, debug_challenge);
	const uint32_t response_addr = shared_region_addr + (uint32_t)offsetof(bl_shared_regn_t, debug_response);
	uint32_t debug_status = 0U;
	uint32_t chars_read = 0U;
	uint32_t start_ms = con_boot_time_ms();
	bool uart_claimed = false;
	int32_t ret;

	CON_BOOT_TRACE("WLAN secure debug start shared_region=0x%08x", shared_region_addr);

	for (;;) {
		con_boot_delay_ms(SECURE_DEBUG_POLL_INTERVAL_MS);
		ret = con_boot_bus_read32(status_addr, &debug_status);
		if (ret != 0) {
			CON_BOOT_TRACE("WLAN secure debug status read failed ret=%d", ret);
			return ret;
		}

		if (debug_status == SECURE_DEBUG_CHALLENGE_READY)
			break;

		if ((uint32_t)(con_boot_time_ms() - start_ms) >= WLAN_SECURE_DEBUG_TIMEOUT_MS) {
			CON_BOOT_TRACE("Timed out waiting for WLAN secure debug challenge");
			return -ETIMEDOUT;
		}
	}

	ret = con_boot_bus_read(challenge_addr, challenge, sizeof(challenge));
	if (ret != 0) {
		CON_BOOT_TRACE("WLAN secure debug challenge read failed ret=%d", ret);
		return ret;
	}

	for (uint32_t i = 0U; i < sizeof(challenge); ++i) {
		challenge_hex[i * 2U] = hex_digits[challenge[i] >> 4];
		challenge_hex[i * 2U + 1U] = hex_digits[challenge[i] & 0x0FU];
	}
	challenge_hex[sizeof(challenge_hex) - 1U] = '\0';
	CON_BOOT_TRACE("WLAN secure debug challenge (32 bytes): %s", challenge_hex);
	CON_BOOT_TRACE("Waiting for 128 hex-character WLAN debug response on UART");

	(void)hal_uart_cmd(HAL_UART_INSTANCE_0, HAL_UART_CMD_ABORT_RX);
	uart_claimed = true;
	while (chars_read < sizeof(response_input)) {
		uint8_t ch = 0U;
		if (hal_uart_read(HAL_UART_INSTANCE_0, &ch, 1U, HAL_XFER_METHOD_BLOCK) != HAL_STATUS_OK)
			continue;

		if (ch == ' ' || ch == '\r' || ch == '\n' || ch == '\t')
			continue;

		if (!((ch >= '0' && ch <= '9') || (ch >= 'a' && ch <= 'f') ||
		      (ch >= 'A' && ch <= 'F')))
			continue;

		response_input[chars_read++] = (char)ch;
	}

	for (uint32_t i = 0U; i < sizeof(response); ++i) {
		const char high_char = response_input[i * 2U];
		const char low_char = response_input[i * 2U + 1U];
		const uint8_t high = (uint8_t)((high_char >= '0' && high_char <= '9') ? high_char - '0' :
			(high_char >= 'a' && high_char <= 'f') ? high_char - 'a' + 10 : high_char - 'A' + 10);
		const uint8_t low = (uint8_t)((low_char >= '0' && low_char <= '9') ? low_char - '0' :
			(low_char >= 'a' && low_char <= 'f') ? low_char - 'a' + 10 : low_char - 'A' + 10);

		response[i] = (uint8_t)((high << 4) | low);
		response_hex[i * 2U] = hex_digits[response[i] >> 4];
		response_hex[i * 2U + 1U] = hex_digits[response[i] & 0x0FU];
	}
	response_hex[sizeof(response_hex) - 1U] = '\0';
	CON_BOOT_TRACE("WLAN secure debug response (64 bytes): %s", response_hex);

	for (uint32_t i = 0U; i < sizeof(response) / sizeof(uint32_t); ++i) {
		const uint32_t offset = i * sizeof(uint32_t);
		const uint32_t word = (uint32_t)response[offset] |
			((uint32_t)response[offset + 1U] << 8) |
			((uint32_t)response[offset + 2U] << 16) |
			((uint32_t)response[offset + 3U] << 24);

		ret = con_boot_bus_write32(response_addr + i * sizeof(uint32_t), word);
		if (ret != 0) {
			CON_BOOT_TRACE("WLAN secure debug response write failed word=%u ret=%d", (unsigned)i, ret);
			goto done;
		}
	}

	ret = con_boot_bus_write32(status_addr, SECURE_DEBUG_RESPONSE_READY);
	if (ret != 0)
		CON_BOOT_TRACE("WLAN secure debug response status write failed ret=%d", ret);
	else
		CON_BOOT_TRACE("WLAN secure debug response submitted to bootloader");

done:
	if (uart_claimed) {
		(void)hal_uart_cmd(HAL_UART_INSTANCE_0, HAL_UART_CMD_ABORT_RX);
		syna_notify_shell();
	}
	return ret;
}
#else
int32_t con_boot_wlan_secure_debug_process(void)
{
	return -ENOTSUP;
}
#endif /* CONFIG_CON_BOOT_SECURE_DEBUG_WLAN */

#if defined(CONFIG_CON_BOOT_SECURE_DEBUG_BT)
#define BT_SECURE_DEBUG_TIMEOUT_MS 10000U
#define BT_SECURE_DEBUG_SHARED_ADDR CON_BOOT_BT_ACCESS_STATUS_ADDR

int32_t con_boot_bt_secure_debug_process(void)
{
	static const char hex_digits[] = "0123456789abcdef";
	uint8_t response[SECURE_DEBUG_RESPONSE_SIZE];
	char challenge_hex[sizeof(((bl_shared_regn_t *)0)->debug_challenge) * 2U + 1U];
	char response_hex[SECURE_DEBUG_RESPONSE_CHAR_COUNT + 1U];
	char response_input[SECURE_DEBUG_RESPONSE_CHAR_COUNT];
	const uint32_t shared_region_addr = BT_SECURE_DEBUG_SHARED_ADDR;
	const uint32_t status_addr = shared_region_addr + (uint32_t)offsetof(bl_shared_regn_t, debug_status);
	const uint32_t challenge_addr = shared_region_addr + (uint32_t)offsetof(bl_shared_regn_t, debug_challenge);
	const uint32_t response_addr = shared_region_addr + (uint32_t)offsetof(bl_shared_regn_t, debug_response);
	uint32_t debug_status = 0U;
	uint32_t chars_read = 0U;
	uint32_t start_ms = con_boot_time_ms();
	bool uart_claimed = false;
	int32_t ret;

	CON_BOOT_TRACE("BT secure debug start shared_region=0x%08x", shared_region_addr);

	for (;;) {
		con_boot_delay_ms(SECURE_DEBUG_BT_POLL_INTERVAL_MS);
		ret = con_boot_bus_read32(status_addr, &debug_status);
		if (ret != 0) {
			CON_BOOT_TRACE("BT secure debug status read failed ret=%d", ret);
			return ret;
		}

		if (debug_status == SECURE_DEBUG_CHALLENGE_READY)
			break;

		if ((uint32_t)(con_boot_time_ms() - start_ms) >= BT_SECURE_DEBUG_TIMEOUT_MS) {
			CON_BOOT_TRACE("Timed out waiting for BT secure debug challenge");
			return -ETIMEDOUT;
		}
	}

	for (uint32_t i = 0U; i < sizeof(((bl_shared_regn_t *)0)->debug_challenge) / sizeof(uint32_t); ++i) {
		uint32_t word = 0U;
		ret = con_boot_bus_read32(challenge_addr + i * sizeof(uint32_t), &word);
		if (ret != 0) {
			CON_BOOT_TRACE("BT secure debug challenge read failed word=%u ret=%d", (unsigned)i, ret);
			return ret;
		}

		const uint32_t swapped = ((word & 0x000000FFU) << 24) |
			((word & 0x0000FF00U) << 8) | ((word & 0x00FF0000U) >> 8) |
			((word & 0xFF000000U) >> 24);
		for (uint32_t nibble = 0U; nibble < 8U; ++nibble)
			challenge_hex[i * 8U + nibble] = hex_digits[(swapped >> (28U - nibble * 4U)) & 0x0FU];
	}
	challenge_hex[sizeof(challenge_hex) - 1U] = '\0';
	CON_BOOT_TRACE("BT secure debug challenge (32 bytes): %s", challenge_hex);

	CON_BOOT_TRACE("Waiting for 128 hex-character BT debug response on UART");
	(void)hal_uart_cmd(HAL_UART_INSTANCE_0, HAL_UART_CMD_ABORT_RX);
	uart_claimed = true;
	while (chars_read < sizeof(response_input)) {
		uint8_t ch = 0U;
		if (hal_uart_read(HAL_UART_INSTANCE_0, &ch, 1U, HAL_XFER_METHOD_BLOCK) != HAL_STATUS_OK)
			continue;

		if (ch == ' ' || ch == '\r' || ch == '\n' || ch == '\t')
			continue;

		if (!((ch >= '0' && ch <= '9') || (ch >= 'a' && ch <= 'f') ||
		      (ch >= 'A' && ch <= 'F')))
			continue;

		response_input[chars_read++] = (char)ch;
	}

	for (uint32_t i = 0U; i < sizeof(response); ++i) {
		const char high_char = response_input[i * 2U];
		const char low_char = response_input[i * 2U + 1U];
		const uint8_t high = (uint8_t)((high_char >= '0' && high_char <= '9') ? high_char - '0' :
			(high_char >= 'a' && high_char <= 'f') ? high_char - 'a' + 10 : high_char - 'A' + 10);
		const uint8_t low = (uint8_t)((low_char >= '0' && low_char <= '9') ? low_char - '0' :
			(low_char >= 'a' && low_char <= 'f') ? low_char - 'a' + 10 : low_char - 'A' + 10);

		response[i] = (uint8_t)((high << 4) | low);
		response_hex[i * 2U] = hex_digits[response[i] >> 4];
		response_hex[i * 2U + 1U] = hex_digits[response[i] & 0x0FU];
	}
	response_hex[sizeof(response_hex) - 1U] = '\0';

	CON_BOOT_TRACE("BT secure debug response (64 bytes): %s", response_hex);

	for (uint32_t i = 0U; i < sizeof(response) / sizeof(uint32_t); ++i) {
		const uint32_t offset = i * sizeof(uint32_t);
		const uint32_t word = (uint32_t)response[offset] |
			((uint32_t)response[offset + 1U] << 8) |
			((uint32_t)response[offset + 2U] << 16) |
			((uint32_t)response[offset + 3U] << 24);

		ret = con_boot_bus_write32(response_addr + i * sizeof(uint32_t), word);
		if (ret != 0) {
			CON_BOOT_TRACE("BT secure debug response write failed word=%u ret=%d", (unsigned)i, ret);
			goto done;
		}
	}

	ret = con_boot_bus_write32(status_addr, SECURE_DEBUG_RESPONSE_READY);
	if (ret != 0)
		CON_BOOT_TRACE("BT secure debug response status write failed ret=%d", ret);
	else
		CON_BOOT_TRACE("BT secure debug response submitted to bootloader");

done:
	if (uart_claimed) {
		(void)hal_uart_cmd(HAL_UART_INSTANCE_0, HAL_UART_CMD_ABORT_RX);
		syna_notify_shell();
	}
	return ret;
}
#else
int32_t con_boot_bt_secure_debug_process(void)
{
	return -ENOTSUP;
}
#endif /* CONFIG_CON_BOOT_SECURE_DEBUG_BT */