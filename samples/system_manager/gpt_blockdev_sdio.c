/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "gpt_parser.h"

#include <zephyr/sd/sdio.h>
#include <zephyr/sd/sdmmc.h>
#include <zephyr/drivers/disk.h>
#include <zephyr/logging/log.h>

LOG_MODULE_DECLARE(system_manager, CONFIG_LOG_DEFAULT_LEVEL);

static struct sd_card card;
static uint32_t sector_count = 0, sector_size;
static const struct device *sd0 = DEVICE_DT_GET(DT_NODELABEL(sdhci2));

#define GPT_SDIO_MAX_BLOCKS_PER_CMD  (0xFFFFU) /* SDIO_CMD23_BLOCKS_NUM_MASK */
#define GPT_SDIO_TIMEOUT             (0xEU)    /* SDIO_MAX_TIMEOUT from sdio.c */

/**
 * @brief Check whether a pointer is 4-byte aligned.
 */
static bool gpt_is_aligned_4(const void *p)
{
    return ((((uintptr_t)p) & 0x3U) == 0U);
}

/**
 * @brief Read bytes from SDIO at a byte address.
 */
static int gpt_sdio_read_bytes(uint64_t start, uint32_t size, uint8_t *dest)
{
    uint8_t scratch[SDIO_BLK_SIZE] __attribute__((aligned(4)));
    int ret;

    if (!dest || size == 0U) {
        return 0;
    }

    uint64_t block = start / SDIO_BLK_SIZE;
    uint32_t offset = (uint32_t)(start % SDIO_BLK_SIZE);

    while (size > 0U) {
        if ((offset != 0U) || !gpt_is_aligned_4(dest)) {
            ret = sdmmc_read_blocks(&card, scratch, block, 1);
            if (ret < 0) {
                return -1;
            }

            uint32_t copy_len = SDIO_BLK_SIZE - offset;
            if (copy_len > size) {
                copy_len = size;
            }
            memcpy(dest, &scratch[offset], copy_len);

            dest += copy_len;
            size -= copy_len;
            block += 1U;
            offset = 0U;
            continue;
        }

        if (size < SDIO_BLK_SIZE) {
            ret = sdmmc_read_blocks(&card, scratch, block, 1);
            if (ret < 0) {
                return -1;
            }
            memcpy(dest, scratch, size);
            return 0;
        }

        uint32_t blocks = size / SDIO_BLK_SIZE;
        if (blocks > GPT_SDIO_MAX_BLOCKS_PER_CMD) {
            blocks = GPT_SDIO_MAX_BLOCKS_PER_CMD;
        }

        ret = sdmmc_read_blocks(&card, dest, block, blocks); // SDIO_AUTO_CMD_12
        if (ret < 0) {
            return -1;
        }

        uint32_t bytes = blocks * SDIO_BLK_SIZE;
        dest += bytes;
        size -= bytes;
        block += blocks;
    }

    return 0;
}

/**
 * @brief Write bytes to SDIO at a byte address.
 */
static int gpt_sdio_write_bytes(uint64_t addr, uint32_t size, uint8_t *buf)
{
    //const sdio_instance_en inst = (sdio_instance_en)gpt_get_sdio_instance();
    uint8_t scratch[SDIO_BLK_SIZE] __attribute__((aligned(4)));
    int ret;
    /*sdio_write_read_config_t cfg = {
        .data = (uint32_t *)scratch,
        .address = 0,
        .numberOfBlocks = 0,
        .autoCommand = SDIO_AUTO_CMD_NONE,
        .dataTimeout = GPT_SDIO_TIMEOUT,
        .enReliableWrite = false,
        .enableDma = false,
    };*/

    if (!buf || size == 0U) {
        return 0;
    }

    uint64_t block = addr / SDIO_BLK_SIZE;
    uint32_t offset = (uint32_t)(addr % SDIO_BLK_SIZE);

    while (size > 0U) {
        /* If the write isn't a full aligned block write, do RMW on a scratch block. */
        if ((offset != 0U) || (size < SDIO_BLK_SIZE) || !gpt_is_aligned_4(buf)) {
            ret = sdmmc_read_blocks(&card, scratch, block, 1);
            if (ret < 0) {
                return -1;
            }

            uint32_t copy_len = SDIO_BLK_SIZE - offset;
            if (copy_len > size) {
                copy_len = size;
            }
            memcpy(&scratch[offset], buf, copy_len);

            ret = sdmmc_write_blocks(&card, scratch, block, 1);
            if (ret < 0) {
                return -1;
            }

            buf += copy_len;
            size -= copy_len;
            block += 1U;
            offset = 0U;
            continue;
        }

        /* Full-block aligned writes can go directly via the user buffer. */
        uint32_t blocks = size / SDIO_BLK_SIZE;
        if (blocks > GPT_SDIO_MAX_BLOCKS_PER_CMD) {
            blocks = GPT_SDIO_MAX_BLOCKS_PER_CMD;
        }
        ret = sdmmc_write_blocks(&card, buf, block, blocks); // SDIO_AUTO_CMD_12
        if (ret < 0) {
            return -1;
        }

        uint32_t bytes = blocks * SDIO_BLK_SIZE;
        buf += bytes;
        size -= bytes;
        block += blocks;
    }

    return 0;
}

/**
 * @brief Get SDIO device capacity in bytes.
 */
static int gpt_sdio_get_capacity(uint64_t *bytes)
{
    if (!bytes) {
        return -1;
    }

    *bytes = (uint64_t)sector_count * (uint64_t)sector_size;

    return 0;
}

static const gpt_blockdev_ops_t gpt_sdio_ops = {
    .read = gpt_sdio_read_bytes,
    .write = gpt_sdio_write_bytes,
    .get_capacity = gpt_sdio_get_capacity,
};

/**
 * @brief Get the SDIO-backed GPT block device operations.
 */
const gpt_blockdev_ops_t *gpt_get_sdio_ops(void)
{
	int ret;
	if (device_is_ready(sd0) && !sector_count) {
		ret = sd_is_card_present(sd0);
		if (ret != 1) {
			LOG_ERR("SD card not present in slot");
			return 0;
		}

		card.bus_width = 4;
		ret = sd_init(sd0, &card);
		if (ret != 0) {
			LOG_ERR("Card initialization failed");
			return 0;
		}

		if (card.type != CARD_SDMMC) {
			LOG_ERR("Card type is not MMC: %d", card.type);
		}

		ret = sdmmc_ioctl(&card, DISK_IOCTL_GET_SECTOR_COUNT, &sector_count);
		ret |= sdmmc_ioctl(&card, DISK_IOCTL_GET_SECTOR_SIZE, &sector_size);
		if (ret != 0) {
			LOG_ERR("Card initialization failed");
			return NULL;
		}

		return &gpt_sdio_ops;
	}

	return (device_is_ready(sd0) && sector_count != 0U) ? &gpt_sdio_ops : NULL;
}
