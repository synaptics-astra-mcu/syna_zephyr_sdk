/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#define DT_DRV_COMPAT syna_mbox_sl261x

#include <stdint.h>
#include <string.h>
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/irq.h>
#include <zephyr/drivers/mbox.h>
#include <zephyr/sys/barrier.h>

#include <zephyr/logging/log.h>
LOG_MODULE_REGISTER(mbox_syna_sl261x, CONFIG_MBOX_LOG_LEVEL);

#define SYNA_MBOX_MAX_CHANNELS	4

#define IPC_INT_STATUS		0x00
#define IPC_INT_MASK		0x04
#define IPC_MASK_INT		0x08
#define IPC_LOCK_INT_ENABLE	0x0c
#define IPC_LOCK_STATUS		0x10
#define IPC_LOCK_SET		0x14
#define IPC_LOCK_CLR		0x18
#define IPC_MBX_INT_ENABLE	0x1c
#define IPC_MBX0		0x20
#define IPC_MBX1		0x24
#define IPC_MBX2		0x28
#define IPC_MBX3		0x2c

#define IPC_MBX_SIZE		4

struct syna_mbox_config {
	void (*irq_config_func)(const struct device *dev);
};

struct syna_mbox_data {
	mbox_callback_t cb[SYNA_MBOX_MAX_CHANNELS];
	void *user_data[SYNA_MBOX_MAX_CHANNELS];
	uintptr_t base;
	uint32_t channels;
	uint32_t offset;
};

static void syna_mbox_isr(const struct device *dev, int channel)
{
	struct syna_mbox_data *dev_data = (struct syna_mbox_data *)dev->data;
	struct mbox_msg msg;
	uint32_t data = sys_read32(dev_data->base + dev_data->offset + IPC_MBX0 + (channel * 4));

	/* Clear the trigger interrupt */
	sys_write32(1U << channel, dev_data->base + dev_data->offset + IPC_INT_STATUS);

	if (dev_data->cb[channel]) {
		msg.data = &data;
		msg.size = IPC_MBX_SIZE;

		dev_data->cb[channel](dev, channel, dev_data->user_data[channel],
				      &msg);
	}
}

static int syna_mbox_send(const struct device *dev, mbox_channel_id_t channel,
			  const struct mbox_msg *msg)
{
	struct syna_mbox_data *dev_data = (struct syna_mbox_data *)dev->data;
	uint32_t data = 1;

	if (channel >= dev_data->channels) {
		LOG_ERR("Invalid channel");
		return -EINVAL;
	}

	if (msg != NULL && msg->data != NULL) {
		if (msg->size != IPC_MBX_SIZE) {
			LOG_ERR("Message size %u invalid", msg->size);
			return -EMSGSIZE;
		}

		memcpy(&data, msg->data, sizeof(data));
	}

	/* Copy data into other core's mailbox register */
	if (dev_data->offset != 0) {
		sys_write32(data, dev_data->base + IPC_MBX0 + (channel * 4));
	} else {
		sys_write32(data, dev_data->base + 0x30 + IPC_MBX0 + (channel * 4));
	}

	return 0;
}

static int syna_mbox_register_callback(const struct device *dev, mbox_channel_id_t channel,
					mbox_callback_t cb, void *user_data)
{
	struct syna_mbox_data *dev_data = (struct syna_mbox_data *)dev->data;
	uint32_t key;

	if (channel >= dev_data->channels) {
		LOG_ERR("Invalid channel");
		return -EINVAL;
	}

	if (!cb) {
		LOG_ERR("Must provide callback");
		return -EINVAL;
	}

	key = irq_lock();

	dev_data->cb[channel] = cb;
	dev_data->user_data[channel] = user_data;

	irq_unlock(key);

	return 0;
}

static int syna_mbox_mtu_get(const struct device *dev)
{
	return IPC_MBX_SIZE;
}

static uint32_t syna_mbox_max_channels_get(const struct device *dev)
{
	struct syna_mbox_data *data = (struct syna_mbox_data *)dev->data;

	return data->channels;
}

static int syna_mbox_set_enabled(const struct device *dev, mbox_channel_id_t channel, bool enable)
{
	struct syna_mbox_data *data = (struct syna_mbox_data *)dev->data;
	uint32_t val;

	if (channel >= data->channels) {
		return -EINVAL;
	}

	val = sys_read32(data->base + data->offset + IPC_INT_MASK);
	if (enable) {
		if ((val & (1 << channel))) {
			return -EALREADY;
		}
		val |= 1 << channel;
	} else {
		val &= ~(1 << channel);
	}
	sys_write32(val, data->base + data->offset + IPC_INT_MASK);

	val = sys_read32(data->base + data->offset + IPC_MBX_INT_ENABLE);
	if (enable) {
		if ((val & (1 << channel))) {
			return -EALREADY;
		}
		val |= 1 << channel;
	} else {
		val &= ~(1 << channel);
	}
	sys_write32(val, data->base + data->offset + IPC_MBX_INT_ENABLE);

	return 0;
}

static int syna_mbox_init(const struct device *dev)
{
	struct syna_mbox_data *data = (struct syna_mbox_data *)dev->data;
	struct syna_mbox_config *cfg = (struct syna_mbox_config *)dev->config;

	if (data->channels > SYNA_MBOX_MAX_CHANNELS) {
		return -EINVAL;
	}

	sys_write32(0xFFFFFFFF, data->base + data->offset + IPC_INT_STATUS);
	sys_write32(0, data->base + data->offset + IPC_MBX_INT_ENABLE);

	cfg->irq_config_func(dev);

	return 0;
}

static DEVICE_API(mbox, syna_mbox_driver_api) = {
	.send = syna_mbox_send,
	.register_callback = syna_mbox_register_callback,
	.mtu_get = syna_mbox_mtu_get,
	.max_channels_get = syna_mbox_max_channels_get,
	.set_enabled = syna_mbox_set_enabled,
};

#define SYNA_MBOX_IRQ_DEFINE(n, inst)                                                             \
	static void syna_mbox_##inst##_##n##_isr(const struct device *dev)                        \
	{                                                                                         \
		syna_mbox_isr(dev, n);                                                            \
	}
#define SYNA_MBOX_IRQ_CONNECT(n, inst)                                                            \
	IRQ_CONNECT(DT_INST_IRQ_BY_IDX(inst, n, irq), DT_INST_IRQ_BY_IDX(inst, n, priority),      \
	            syna_mbox_##inst##_##n##_isr, DEVICE_DT_INST_GET(inst), 0);                   \
	irq_enable(DT_INST_IRQ_BY_IDX(inst, n, irq));

#define SYNA_MBOX_INIT(inst)                                                                      \
	LISTIFY(DT_NUM_IRQS(DT_DRV_INST(inst)), SYNA_MBOX_IRQ_DEFINE, (), inst)                   \
	static void syna_mbox_##inst##_irq_config_func(const struct device *dev)                  \
	{                                                                                         \
		LISTIFY(DT_NUM_IRQS(DT_DRV_INST(inst)), SYNA_MBOX_IRQ_CONNECT, (), inst);         \
	}                                                                                         \
	static struct syna_mbox_config syna_mbox_device_cfg_##inst = {                            \
		.irq_config_func = syna_mbox_##inst##_irq_config_func,                            \
	};                                                                                        \
	static struct syna_mbox_data syna_mbox_device_data_##inst = {                             \
		.base = DT_INST_REG_ADDR_BY_IDX(inst, 0),                                         \
		.channels = DT_NUM_IRQS(DT_DRV_INST(inst)),                                       \
		.offset = DT_INST_PROP_OR(inst, offset, 0), \
	};                                                                                        \
	DEVICE_DT_INST_DEFINE(inst, &syna_mbox_init, NULL, &syna_mbox_device_data_##inst,         \
			      &syna_mbox_device_cfg_##inst, PRE_KERNEL_2,                         \
			      CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &syna_mbox_driver_api);

DT_INST_FOREACH_STATUS_OKAY(SYNA_MBOX_INIT)
