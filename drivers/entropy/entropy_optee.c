/*
 * Copyright (c) 2026 Synaptics Incorporated
 * SPDX-License-Identifier: Apache-2.0
 */

#define DT_DRV_COMPAT linaro_optee_rng

#include <errno.h>
#include <string.h>
#include <zephyr/device.h>
#include <zephyr/drivers/entropy.h>
#include <zephyr/drivers/tee.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(entropy_optee, CONFIG_ENTROPY_LOG_LEVEL);

#define RNG_PTA_GET_ENTROPY 0U
#define RNG_BUFFER_SIZE 256U

struct entropy_optee_config {
	const struct device *tee;
};

struct entropy_optee_data {
	struct k_mutex lock;
	struct tee_shm *buffer;
	uint32_t session;
};

static int entropy_optee_read(const struct device *dev, uint8_t *output, uint16_t length)
{
	const struct entropy_optee_config *config = dev->config;
	struct entropy_optee_data *data = dev->data;
	int rc;

	if (k_is_in_isr()) {
		return -EWOULDBLOCK;
	}

	rc = k_mutex_lock(&data->lock, K_FOREVER);
	if (rc != 0) {
		return rc;
	}

	while (length > 0) {
		uint16_t chunk = MIN(length, RNG_BUFFER_SIZE);
		struct tee_invoke_func_arg invoke = {
			.func = RNG_PTA_GET_ENTROPY,
			.session = data->session,
		};
		struct tee_param params[4] = {
			{
				.attr = TEE_PARAM_ATTR_TYPE_MEMREF_INOUT,
				.b = chunk,
				.c = (uintptr_t)data->buffer,
			},
		};

		rc = tee_invoke_func(config->tee, &invoke, ARRAY_SIZE(params), params);
		if (rc != 0 || invoke.ret != TEEC_SUCCESS || params[0].b == 0 ||
		    params[0].b > chunk) {
			LOG_ERR("OP-TEE RNG request failed (%d, 0x%08x)", rc, invoke.ret);
			rc = rc != 0 ? rc : -EIO;
			break;
		}

		memcpy(output, data->buffer->addr, params[0].b);
		output += params[0].b;
		length -= params[0].b;
	}
	memset(data->buffer->addr, 0, RNG_BUFFER_SIZE);
	k_mutex_unlock(&data->lock);
	return rc;
}

static int entropy_optee_init(const struct device *dev)
{
	const struct entropy_optee_config *config = dev->config;
	struct entropy_optee_data *data = dev->data;
	struct tee_open_session_arg args = {
		.uuid = {0xab, 0x7a, 0x61, 0x7c, 0xb8, 0xe7, 0x4d, 0x8f,
			 0x83, 0x01, 0xd0, 0x9b, 0x61, 0x03, 0x6b, 0x64},
		.clnt_login = TEEC_LOGIN_PUBLIC,
	};
	/* OP-TEE's Zephyr driver requires a pointer even for an empty parameter list. */
	struct tee_param unused = {0};
	uint8_t probe;
	int rc;

	if (!device_is_ready(config->tee)) {
		return -ENODEV;
	}

	k_mutex_init(&data->lock);
	rc = tee_open_session(config->tee, &args, 0, &unused, &data->session);
	if (rc != 0 || args.ret != TEEC_SUCCESS) {
		LOG_ERR("Could not open OP-TEE RNG session (%d, 0x%08x)", rc, args.ret);
		return rc != 0 ? rc : -EIO;
	}

	rc = tee_shm_alloc(config->tee, RNG_BUFFER_SIZE, 0, &data->buffer);
	if (rc == 0) {
		rc = entropy_optee_read(dev, &probe, sizeof(probe));
		if (rc == 0) {
			return 0;
		}
		tee_shm_free(config->tee, data->buffer);
	}
	tee_close_session(config->tee, data->session);
	return rc;
}

static DEVICE_API(entropy, entropy_optee_api) = {
	.get_entropy = entropy_optee_read,
};

BUILD_ASSERT(CONFIG_ENTROPY_OPTEE_INIT_PRIORITY > CONFIG_KERNEL_INIT_PRIORITY_DEVICE,
	     "OP-TEE RNG must initialize after its TEE driver");

#define ENTROPY_OPTEE_DEFINE(inst)							      \
	static struct entropy_optee_data entropy_optee_data_##inst;			      \
	static const struct entropy_optee_config entropy_optee_config_##inst = {		      \
		.tee = DEVICE_DT_GET(DT_INST_PHANDLE(inst, tee)),				      \
	};										      \
	DEVICE_DT_INST_DEFINE(inst, entropy_optee_init, NULL, &entropy_optee_data_##inst,       \
			      &entropy_optee_config_##inst, POST_KERNEL,			      \
			      CONFIG_ENTROPY_OPTEE_INIT_PRIORITY, &entropy_optee_api);

DT_INST_FOREACH_STATUS_OKAY(ENTROPY_OPTEE_DEFINE)
