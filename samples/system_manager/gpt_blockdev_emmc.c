/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdint.h>
#include "gpt_parser.h"
#include <zephyr/sd/sdio.h>
#include <zephyr/sd/mmc.h>
#include <zephyr/drivers/disk.h>
#include <zephyr/logging/log.h>

#define DDR_REGION_MCU2SOC(x) (x)

LOG_MODULE_DECLARE(system_manager, CONFIG_LOG_DEFAULT_LEVEL);

static struct sd_card card;
static const struct device *emmc0 = DEVICE_DT_GET(DT_NODELABEL(emmc0));
static uint32_t sector_count = 0, sector_size;

/**
 * @brief Read bytes from eMMC at a byte address.
 */
static int gpt_emmc_read(uint64_t addr, uint32_t size, uint8_t *buf)
{
	int ret;

	if (sector_size == 0)
		sector_size = 512;

	if (!buf || size == 0U) {
		return 0;
	}
	ret = mmc_read_blocks(&card, DDR_REGION_MCU2SOC(buf), addr / sector_size,
			      (size + sector_size - 1) / sector_size);

	return ret;
}

/**
 * @brief Write bytes to eMMC at a byte address.
 */
static int gpt_emmc_write(uint64_t addr, uint32_t size, uint8_t *buf)
{
	int ret;

	if (!buf || size == 0U) {
		return 0;
	}
	ret = mmc_write_blocks(&card, DDR_REGION_MCU2SOC(buf), addr / sector_size,
			       (size + sector_size - 1) / sector_size);

	return ret;
}

/**
 * @brief Get eMMC device capacity in bytes.
 */
static int gpt_emmc_get_capacity(uint64_t *bytes)
{
	if (!bytes) {
		return -1;
	}

	*bytes = (uint64_t)sector_count * (uint64_t)sector_size;
	//*bytes = emmc_get_capacity_bytes(EMMC_INSTANCE_0);

	return 0;
}

static const gpt_blockdev_ops_t gpt_emmc_ops = {
    .read = gpt_emmc_read,
    .write = gpt_emmc_write,
    .get_capacity = gpt_emmc_get_capacity,
};

/**
 * @brief Get the eMMC-backed GPT block device operations.
 */
const gpt_blockdev_ops_t *gpt_get_emmc_ops(void)
{
	int ret;

	if (device_is_ready(emmc0) && !sector_count) {
		ret = sd_is_card_present(emmc0);
		if (ret != 1) {
			LOG_ERR("SD card not present in slot");
			return 0;
		}

		card.bus_width = 8;
		ret = sd_init(emmc0, &card);
		if (ret != 0) {
			LOG_ERR("Card initialization failed");
			return 0;
		}

		if (card.type != CARD_MMC) {
			LOG_ERR("Card type is not MMC: %d", card.type);
		}

		ret = mmc_ioctl(&card, DISK_IOCTL_GET_SECTOR_COUNT, &sector_count);
		ret |= mmc_ioctl(&card, DISK_IOCTL_GET_SECTOR_SIZE, &sector_size);
		if (ret != 0) {
			LOG_ERR("Card initialization failed");
			return NULL;
		}

		return &gpt_emmc_ops;
	}

	return (device_is_ready(emmc0) && sector_count != 0U) ? &gpt_emmc_ops : NULL;
}
