/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <errno.h>
#include <stdint.h>

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include <zephyr/sys/sys_io.h>

#include "host_api.h"
#include "fw_update.h"
#include "fw_update_internal.h"
#include "nvm.h"
#include "service_fw_update.h"

#define AON_MEM_BASE           0x50352000UL
#define APBL_VER_MAGIC_OFFSET  0x44U
#define APBL_VER_NUMBER_OFFSET 0x48U
#define APBL_VER_MAGIC_VAL     0x4150424CUL /* ASCII 'APBL' */

LOG_MODULE_REGISTER(host_api_system, LOG_LEVEL_INF);

static volatile uint32_t host_api_validation_reg = 0x13572468U;

static int32_t fw_update_post_verify(void)
{
	int32_t rc;
	uint32_t global_state = 0U;

	LOG_INF("Starting FW update post-verify");
	rc = fw_update_get_state(&global_state);
	if (rc != FW_UPDATE_RC_OK) {
		LOG_ERR("Failed to get FW update state: %d", rc);
		return rc;
	}

	uint32_t apbl_magic = sys_read32(AON_MEM_BASE + APBL_VER_MAGIC_OFFSET);
	uint32_t apbl_ver = sys_read32(AON_MEM_BASE + APBL_VER_NUMBER_OFFSET);

	if (apbl_magic == APBL_VER_MAGIC_VAL) {
		LOG_INF("APBL version: 0x%04x", apbl_ver);
	} else {
		LOG_WRN("APBL version magic mismatch (0x%08x), ver=0x%08x", apbl_magic, apbl_ver);
	}

	st_nvm_fw nvm = { 0 };
	if (nvm_get_data(&nvm) == NVM_RC_OK) {
		st_nvm_fw_update_component *sdk = &nvm.data.sw_update.components[FW_UPDATE_IMG_TYPE_SDK];
		uint32_t slot_idx = sdk->primary_slot;
		uint32_t slot_addr = sdk->slots[slot_idx].slot_address;
		LOG_INF("SDK active boot slot: %u @ 0x%08x", slot_idx, slot_addr);
	}

	if (global_state != FW_UPDATE_STATE_TRIAL) {
		return FW_UPDATE_RC_OK;
	}

	/* POST tests: NVM CRC verification + app-level verify (weak) */
	rc = fw_update_post();
	if (rc != FW_UPDATE_RC_OK) {
		LOG_ERR("fw_update_post failed: %d (slots reverted)", rc);
		return rc;
	}

	rc = fw_update_accept();
	if (rc != FW_UPDATE_RC_OK) {
		LOG_ERR("fw_update_accept failed: %d", rc);
		return rc;
	}

	LOG_INF("FW update accepted");

	for (uint32_t i = 0U; i < FW_UPDATE_IMG_TYPE_LAST; i++) {
		rc = fw_update_clean(i);
		if (rc != FW_UPDATE_RC_OK) {
			LOG_WRN("fw_update_clean(%u) failed: %d", i, rc);
		}
	}
	LOG_INF("Completed FW update post-verify");
	return FW_UPDATE_RC_OK;
}

void host_api_loaded_apps_report(void)
{
	LOG_INF("zephyr_host_api_system");
}

int main(void)
{
	int ret = 0;

	LOG_INF("Host API system sample start");

	for (int elapsed = 0; elapsed < 5000; elapsed += 10) {
		if (host_api_is_ready()) {
			ret = 0;
			break;
		}

		ret = -ETIMEDOUT;
		k_msleep(10);
	}

	if (ret != 0) {
		LOG_ERR("Host API did not become ready: %d", ret);
		return ret;
	}

#if defined(CONFIG_SERVICE_FW_UPDATE_ENABLED)
	for (int elapsed = 0; elapsed < 5000; elapsed += 10) {
		if (service_fw_update_is_ready()) {
			ret = 0;
			break;
		}

		ret = -ETIMEDOUT;
		k_msleep(10);
	}

	if (ret != 0) {
		LOG_ERR("FW update service did not become ready: %d", ret);
		return ret;
	}
#endif

	fw_update_post_verify();


	LOG_INF("Host API is ready; open the Host API port on host and send Host API commands");
	LOG_INF("Validation register @ 0x%08lx = 0x%08lx",
		(unsigned long)(uintptr_t)&host_api_validation_reg,
		(unsigned long)host_api_validation_reg);

	while (true) {
	LOG_INF("Host API system sample start");
		k_sleep(K_FOREVER);
	}
}
