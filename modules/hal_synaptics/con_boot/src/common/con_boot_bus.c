/*
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Copyright (c) 2026 Synaptics Incorporated
 */
/* Common word-oriented bus transfers. */
#include "con_boot.h"
#include "con_boot_platform.h"
#include <errno.h>
#include <stdint.h>
#include <string.h>

#define BUS_WORD_SIZE sizeof(uint32_t)

int32_t con_boot_bus_read(uint32_t address, void *data, size_t size)
{
	uint8_t *dst = data;
	uint32_t offset = address & 3U;

	if (data == NULL || size == 0U ||
	    (uint64_t)size > (uint64_t)UINT32_MAX + 1ULL - address) {
		return -EINVAL;
	}

	/* Use aligned platform word reads, including partial head/tail words. */
	if (offset != 0U) {
		uint32_t value = con_boot_platform_read32(address & ~3U);
		size_t count = BUS_WORD_SIZE - offset;

		if (count > size) {
			count = size;
		}
		memcpy(dst, (const uint8_t *)&value + offset, count);
		dst += count;
		size -= count;
		if (size == 0U) {
			return 0;
		}
		address += (uint32_t)count;
	}

	while (size >= BUS_WORD_SIZE) {
		uint32_t value = con_boot_platform_read32(address);

		memcpy(dst, &value, BUS_WORD_SIZE);
		dst += BUS_WORD_SIZE;
		address += BUS_WORD_SIZE;
		size -= BUS_WORD_SIZE;
	}
	if (size != 0U) {
		uint32_t value = con_boot_platform_read32(address);

		memcpy(dst, &value, size);
	}
	return 0;
}

int32_t con_boot_bus_write(uint32_t address, const void *data, size_t size)
{
	const uint8_t *src = data;
	uint32_t offset = address & 3U;

	if (data == NULL || size == 0U ||
	    (uint64_t)size > (uint64_t)UINT32_MAX + 1ULL - address) {
		return -EINVAL;
	}

	/* Preserve bytes outside the requested range in partial head/tail words. */
	if (offset != 0U) {
		uint32_t aligned_address = address & ~3U;
		uint32_t value = con_boot_platform_read32(aligned_address);
		size_t count = BUS_WORD_SIZE - offset;

		if (count > size) {
			count = size;
		}
		memcpy((uint8_t *)&value + offset, src, count);
		con_boot_platform_write32(aligned_address, value);
		src += count;
		size -= count;
		if (size == 0U) {
			return 0;
		}
		address += (uint32_t)count;
	}

	while (size >= BUS_WORD_SIZE) {
		uint32_t value;

		memcpy(&value, src, BUS_WORD_SIZE);
		con_boot_platform_write32(address, value);
		src += BUS_WORD_SIZE;
		address += BUS_WORD_SIZE;
		size -= BUS_WORD_SIZE;
	}
	if (size != 0U) {
		uint32_t value = con_boot_platform_read32(address);

		memcpy(&value, src, size);
		con_boot_platform_write32(address, value);
	}
	return 0;
}

int32_t con_boot_bus_read32(uint32_t address, uint32_t *value)
{
	if (value == NULL || (address & 3U) != 0U) {
		return -EINVAL;
	}
	*value = con_boot_platform_read32(address);
	return 0;
}

int32_t con_boot_bus_write32(uint32_t address, uint32_t value)
{
	if ((address & 3U) != 0U) {
		return -EINVAL;
	}
	con_boot_platform_write32(address, value);
	return 0;
}
