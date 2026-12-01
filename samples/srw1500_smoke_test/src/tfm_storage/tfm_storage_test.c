/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <errno.h>
#include <string.h>

#include <lfs.h>
#include <psa/client.h>
#include <psa/error.h>
#include <psa_manifest/sid.h>
#include <zephyr/kernel.h>
#include <zephyr/shell/shell.h>
#include <zephyr/sys/util.h>

#include "tfm_app_flash_protocol.h"
#include "tfm_storage_test.h"

static lfs_t test_lfs;
static uint8_t read_cache[TFM_APP_FLASH_PROGRAM_SIZE] __aligned(4);
static uint8_t program_cache[TFM_APP_FLASH_PROGRAM_SIZE] __aligned(4);
static uint32_t lookahead_cache[8];

static psa_status_t app_flash_call(const struct tfm_app_flash_request *request,
				  const void *input, void *output)
{
	psa_invec in_vec[2] = {
		{ .base = request, .len = sizeof(*request) },
	};
	psa_outvec out_vec[1];
	size_t in_count = 1;
	size_t out_count = 0;

	if (request->operation == TFM_APP_FLASH_OP_PROGRAM) {
		in_vec[1].base = input;
		in_vec[1].len = request->length;
		in_count = 2;
	} else if (request->operation == TFM_APP_FLASH_OP_READ) {
		out_vec[0].base = output;
		out_vec[0].len = request->length;
		out_count = 1;
	}

	return psa_call(TFM_APP_FLASH_SERVICE_HANDLE, (int32_t)request->operation,
			in_vec, in_count, out_vec, out_count);
}

static int lfs_psa_read(const struct lfs_config *config, lfs_block_t block,
			lfs_off_t offset, void *buffer, lfs_size_t size)
{
	uint8_t *dst = buffer;

	ARG_UNUSED(config);
	while (size != 0u) {
		uint32_t length = MIN(size, TFM_APP_FLASH_MAX_XFER);
		struct tfm_app_flash_request request = {
			.operation = TFM_APP_FLASH_OP_READ,
			.block = block,
			.offset = offset,
			.length = length,
		};
		psa_status_t status = app_flash_call(&request, NULL, dst);

		if (status != PSA_SUCCESS) {
			return LFS_ERR_IO;
		}
		dst += length;
		offset += length;
		size -= length;
	}
	return LFS_ERR_OK;
}

static int lfs_psa_program(const struct lfs_config *config, lfs_block_t block,
			   lfs_off_t offset, const void *buffer, lfs_size_t size)
{
	const uint8_t *src = buffer;

	ARG_UNUSED(config);
	if ((offset % TFM_APP_FLASH_PROGRAM_SIZE) != 0u ||
	    (size % TFM_APP_FLASH_PROGRAM_SIZE) != 0u) {
		return LFS_ERR_INVAL;
	}
	while (size != 0u) {
		uint32_t length = MIN(size, TFM_APP_FLASH_MAX_XFER);
		struct tfm_app_flash_request request = {
			.operation = TFM_APP_FLASH_OP_PROGRAM,
			.block = block,
			.offset = offset,
			.length = length,
		};

		if (app_flash_call(&request, src, NULL) != PSA_SUCCESS) {
			return LFS_ERR_IO;
		}
		src += length;
		offset += length;
		size -= length;
	}
	return LFS_ERR_OK;
}

static int lfs_psa_erase(const struct lfs_config *config, lfs_block_t block)
{
	struct tfm_app_flash_request request = {
		.operation = TFM_APP_FLASH_OP_ERASE,
		.block = block,
		.offset = 0u,
		.length = TFM_APP_FLASH_BLOCK_SIZE,
	};

	ARG_UNUSED(config);
	return app_flash_call(&request, NULL, NULL) == PSA_SUCCESS ?
		LFS_ERR_OK : LFS_ERR_IO;
}

static int lfs_psa_sync(const struct lfs_config *config)
{
	struct tfm_app_flash_request request = {
		.operation = TFM_APP_FLASH_OP_SYNC,
	};

	ARG_UNUSED(config);
	return app_flash_call(&request, NULL, NULL) == PSA_SUCCESS ?
		LFS_ERR_OK : LFS_ERR_IO;
}

int tfm_storage_test(const struct shell *shell, size_t argc, char **argv)
{
	static const char expected[] = "SRW1500 LittleFS via TF-M PSA";
	char actual[sizeof(expected)] = { 0 };
	struct lfs_config config = {
		.read = lfs_psa_read,
		.prog = lfs_psa_program,
		.erase = lfs_psa_erase,
		.sync = lfs_psa_sync,
		.read_size = TFM_APP_FLASH_PROGRAM_SIZE,
		.prog_size = TFM_APP_FLASH_PROGRAM_SIZE,
		.block_size = TFM_APP_FLASH_BLOCK_SIZE,
		.block_count = TFM_APP_FLASH_BLOCK_COUNT,
		.block_cycles = 512,
		.cache_size = TFM_APP_FLASH_PROGRAM_SIZE,
		.lookahead_size = sizeof(lookahead_cache),
		.read_buffer = read_cache,
		.prog_buffer = program_cache,
		.lookahead_buffer = (void *)lookahead_cache,
	};
	lfs_file_t file;
	int ret;

	ARG_UNUSED(argc);
	ARG_UNUSED(argv);

	ret = lfs_mount(&test_lfs, &config);
	if (ret < 0) {
		ret = lfs_format(&test_lfs, &config);
		if (ret < 0) {
			shell_error(shell, "TF-M filesystem format failed: %d", ret);
			return -EIO;
		}
		ret = lfs_mount(&test_lfs, &config);
		if (ret < 0) {
			shell_error(shell, "TF-M filesystem mount failed: %d", ret);
			return -EIO;
		}
	}

	ret = lfs_file_open(&test_lfs, &file, "storage-smoke.txt",
			    LFS_O_CREAT | LFS_O_TRUNC | LFS_O_RDWR);
	if (ret < 0) {
		shell_error(shell, "TF-M filesystem open failed: %d", ret);
		goto out_unmount;
	}

	ret = lfs_file_write(&test_lfs, &file, expected, sizeof(expected));
	if (ret != sizeof(expected)) {
		shell_error(shell, "TF-M filesystem write failed: %d", ret);
		ret = ret < 0 ? ret : LFS_ERR_IO;
		goto out_close;
	}

	ret = lfs_file_rewind(&test_lfs, &file);
	if (ret < 0) {
		shell_error(shell, "TF-M filesystem seek failed: %d", ret);
		goto out_close;
	}
	ret = lfs_file_read(&test_lfs, &file, actual, sizeof(actual));
	if (ret != sizeof(expected) || memcmp(actual, expected, sizeof(expected)) != 0) {
		shell_error(shell, "TF-M filesystem read/compare failed: %d", ret);
		ret = -EIO;
		goto out_close;
	}

	ret = 0;
	shell_print(shell, "NS LittleFS read/write through TF-M PSA passed");

out_close:
	(void)lfs_file_close(&test_lfs, &file);
out_unmount:
	(void)lfs_unmount(&test_lfs);
	return ret < 0 ? -EIO : ret;
}