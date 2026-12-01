/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#define DT_DRV_COMPAT syna_btss_ipc

#include <errno.h>
#include <stdint.h>
#include <string.h>

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/init.h>
#include <zephyr/ipc/ipc_service_backend.h>
#include <zephyr/irq.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/util.h>

#include "pal_ipc.h"
#include "pal_mcu2btss.h"

LOG_MODULE_REGISTER(syna_btss_ipc, CONFIG_IPC_SERVICE_LOG_LEVEL);

#define SYNA_HCI_ENDPOINT_NAME "syna_bt_hci"
#define SYNA_BTSS_CHANNEL_HCI PAL_IPC_TYPE_HCI

struct syna_btss_endpoint {
	const struct ipc_ept_cfg *cfg;
	uint16_t channel;
	uint32_t in_flight;
	struct k_sem idle;
	bool registered;
	bool deregistering;
};

struct syna_btss_rx_item {
	void *fifo_reserved;
	uint16_t len;
	uint16_t channel;
	uint8_t data[PAL_IPC_MAX_MSG_PLD_LEN];
};

struct syna_btss_data {
	struct syna_btss_endpoint
		endpoints[CONFIG_IPC_SERVICE_BACKEND_SYNA_BTSS_MAX_ENDPOINTS];
	/* Protect endpoint state and in-flight RX/TX references. */
	struct k_spinlock endpoint_lock;
	struct k_thread rx_thread;
	k_thread_stack_t *rx_stack;
	size_t rx_stack_size;
	/* Protected by syna_btss_lifecycle_lock. */
	bool opened;
	bool opening;
	bool closing;
};

struct syna_btss_config {
	void (*irq_config)(const struct device *dev);
	unsigned int irq_num;
};

K_MEM_SLAB_DEFINE(syna_btss_rx_slab, sizeof(struct syna_btss_rx_item),
		  CONFIG_IPC_SERVICE_BACKEND_SYNA_BTSS_RX_BLOCKS, 4);
K_FIFO_DEFINE(syna_btss_rx_fifo);
K_MUTEX_DEFINE(syna_btss_lifecycle_lock);

/* FIFO control item used to let the RX thread exit after draining the queue. */
static struct syna_btss_rx_item rx_thread_stop_item;

/* The PAL callback has no context parameter and the hardware exposes one ring. */
static const struct device *active_instance;

static int channel_from_name(const char *name)
{
	if ((name != NULL) && (strcmp(name, SYNA_HCI_ENDPOINT_NAME) == 0)) {
		return SYNA_BTSS_CHANNEL_HCI;
	}

	return -ENOENT;
}

static struct syna_btss_endpoint *endpoint_acquire(struct syna_btss_data *data,
						 uint16_t channel)
{
	struct syna_btss_endpoint *ept = NULL;
	k_spinlock_key_t key;

	key = k_spin_lock(&data->endpoint_lock);
	for (size_t i = 0; i < ARRAY_SIZE(data->endpoints); i++) {
		if (data->endpoints[i].registered && data->endpoints[i].channel == channel) {
			ept = &data->endpoints[i];
			ept->in_flight++;
			break;
		}
	}
	k_spin_unlock(&data->endpoint_lock, key);

	return ept;
}

static void endpoint_release(struct syna_btss_data *data,
			     struct syna_btss_endpoint *ept)
{
	k_spinlock_key_t key;
	bool idle;

	key = k_spin_lock(&data->endpoint_lock);
	__ASSERT(ept->in_flight > 0U, "endpoint in-flight count underflow");
	ept->in_flight--;
	idle = ept->deregistering && (ept->in_flight == 0U);
	k_spin_unlock(&data->endpoint_lock, key);

	if (idle) {
		/* A notification, not a reference count; the waiter rechecks in_flight. */
		k_sem_give(&ept->idle);
	}
}

/* Called by pal_ble2mcu_intr_Handler() in interrupt context. */
static void syna_btss_hci_rx(const uint8_t *buf, uint16_t len)
{
	struct syna_btss_rx_item *item;

	if ((active_instance == NULL) || (buf == NULL) || (len == 0U) ||
	    (len > PAL_IPC_MAX_MSG_PLD_LEN)) {
		LOG_ERR("Invalid BTSS RX message length %u", len);
		return;
	}

	if (k_mem_slab_alloc(&syna_btss_rx_slab, (void **)&item,
			     K_NO_WAIT) != 0) {
		LOG_ERR("BTSS IPC RX queue full, dropping %u bytes", len);
		return;
	}

	item->channel = SYNA_BTSS_CHANNEL_HCI;
	item->len = len;
	memcpy(item->data, buf, len);
	k_fifo_put(&syna_btss_rx_fifo, item);
}

static void syna_btss_rx_thread(void *p1, void *p2, void *p3)
{
	const struct device *dev = p1;
	struct syna_btss_data *data = dev->data;

	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	while (true) {
		struct syna_btss_rx_item *item;
		struct syna_btss_endpoint *ept;

		item = k_fifo_get(&syna_btss_rx_fifo, K_FOREVER);
		if (item == &rx_thread_stop_item) {
			break;
		}
		LOG_HEXDUMP_DBG((void*)item->data, item->len, "HCI_RX:");
		ept = endpoint_acquire(data, item->channel);
		if (ept != NULL) {
			ept->cfg->cb.received(item->data, item->len, ept->cfg->priv);
			endpoint_release(data, ept);
		} else {
			LOG_WRN("No endpoint for BTSS IPC channel %u", item->channel);
		}

		k_mem_slab_free(&syna_btss_rx_slab, item);
	}
}

static void syna_btss_irq(const void *arg)
{
	ARG_UNUSED(arg);
	PalMcuBTSS_BTSSBoot_Ble2mcu_Intr_hander();
}

static void rx_queue_purge(void)
{
	struct syna_btss_rx_item *item;

	while ((item = k_fifo_get(&syna_btss_rx_fifo, K_NO_WAIT)) != NULL) {
		if (item != &rx_thread_stop_item) {
			k_mem_slab_free(&syna_btss_rx_slab, item);
		}
	}
}

static int syna_btss_open(const struct device *instance)
{
	const struct syna_btss_config *config = instance->config;
	struct syna_btss_data *data = instance->data;

	k_mutex_lock(&syna_btss_lifecycle_lock, K_FOREVER);
	if (data->opening || data->closing) {
		k_mutex_unlock(&syna_btss_lifecycle_lock);
		return -EBUSY;
	}
	if (data->opened) {
		k_mutex_unlock(&syna_btss_lifecycle_lock);
		return -EALREADY;
	}
	if ((active_instance != NULL) && (active_instance != instance)) {
		k_mutex_unlock(&syna_btss_lifecycle_lock);
		return -EBUSY;
	}

	active_instance = instance;
	data->opening = true;
	k_mutex_unlock(&syna_btss_lifecycle_lock);

	/* The firmware setup powers, maps, downloads, and waits for BTSS readiness. */
	PalMcu2BtssTurnOn();

	if (!PalMcu2BtssFwDlShmCfg()) {
		PalMcu2BtssTurnOff();
		k_mutex_lock(&syna_btss_lifecycle_lock, K_FOREVER);
		active_instance = NULL;
		data->opening = false;
		k_mutex_unlock(&syna_btss_lifecycle_lock);
		return -EIO;
	}

	PalIpcRegisterBTHandler(syna_btss_hci_rx);
	k_thread_create(&data->rx_thread, data->rx_stack, data->rx_stack_size,
			syna_btss_rx_thread, (void *)instance, NULL, NULL,
			K_PRIO_COOP(CONFIG_IPC_SERVICE_BACKEND_SYNA_BTSS_RX_PRIORITY),
			0, K_NO_WAIT);
	irq_enable(config->irq_num);

	k_mutex_lock(&syna_btss_lifecycle_lock, K_FOREVER);
	data->opened = true;
	data->opening = false;
	k_mutex_unlock(&syna_btss_lifecycle_lock);

	LOG_INF("Synaptics BTSS IPC service opened");
	return 0;
}

static int syna_btss_close(const struct device *instance)
{
	const struct syna_btss_config *config = instance->config;
	struct syna_btss_data *data = instance->data;
	k_spinlock_key_t key;
	int ret;

	k_mutex_lock(&syna_btss_lifecycle_lock, K_FOREVER);
	if (data->opening || data->closing) {
		k_mutex_unlock(&syna_btss_lifecycle_lock);
		return -EBUSY;
	}
	if (!data->opened) {
		k_mutex_unlock(&syna_btss_lifecycle_lock);
		return -EALREADY;
	}

	key = k_spin_lock(&data->endpoint_lock);
	for (size_t i = 0; i < ARRAY_SIZE(data->endpoints); i++) {
		if (data->endpoints[i].registered || data->endpoints[i].deregistering) {
			k_spin_unlock(&data->endpoint_lock, key);
			k_mutex_unlock(&syna_btss_lifecycle_lock);
			return -EBUSY;
		}
	}
	k_spin_unlock(&data->endpoint_lock, key);
	data->closing = true;
	k_mutex_unlock(&syna_btss_lifecycle_lock);

	irq_disable(config->irq_num);
	PalIpcUnregisterBTHandler();
	k_fifo_put(&syna_btss_rx_fifo, &rx_thread_stop_item);
	ret = k_thread_join(&data->rx_thread, K_FOREVER);
	if (ret != 0) {
		LOG_ERR("Failed to join BTSS RX thread: %d", ret);
		return ret;
	}
	rx_queue_purge();
	PalMcu2BtssTurnOff();

	k_mutex_lock(&syna_btss_lifecycle_lock, K_FOREVER);
	active_instance = NULL;
	data->opened = false;
	data->closing = false;
	k_mutex_unlock(&syna_btss_lifecycle_lock);

	return 0;
}

static int syna_btss_register_endpoint(const struct device *instance,
					void **token,
					const struct ipc_ept_cfg *cfg)
{
	struct syna_btss_data *data = instance->data;
	struct syna_btss_endpoint *free_ept = NULL;
	k_spinlock_key_t key;
	int channel;

	if ((token == NULL) || (cfg == NULL) || (cfg->cb.received == NULL)) {
		return -EINVAL;
	}
	channel = channel_from_name(cfg->name);
	if (channel < 0) {
		LOG_ERR("Unsupported BTSS IPC endpoint '%s'",
			cfg->name != NULL ? cfg->name : "");
		return channel;
	}

	k_mutex_lock(&syna_btss_lifecycle_lock, K_FOREVER);
	if (!data->opened || data->opening || data->closing) {
		k_mutex_unlock(&syna_btss_lifecycle_lock);
		return -EBUSY;
	}
	key = k_spin_lock(&data->endpoint_lock);
	for (size_t i = 0; i < ARRAY_SIZE(data->endpoints); i++) {
		if ((data->endpoints[i].registered ||
		     data->endpoints[i].deregistering) &&
		    (data->endpoints[i].channel == channel)) {
			k_spin_unlock(&data->endpoint_lock, key);
			k_mutex_unlock(&syna_btss_lifecycle_lock);
			return -EALREADY;
		}
		if (!data->endpoints[i].registered &&
		    !data->endpoints[i].deregistering && (free_ept == NULL)) {
			free_ept = &data->endpoints[i];
		}
	}

	if (free_ept == NULL) {
		k_spin_unlock(&data->endpoint_lock, key);
		k_mutex_unlock(&syna_btss_lifecycle_lock);
		return -ENOMEM;
	}

	free_ept->cfg = cfg;
	free_ept->channel = (uint16_t)channel;
	free_ept->in_flight = 0U;
	free_ept->registered = true;
	*token = free_ept;
	k_spin_unlock(&data->endpoint_lock, key);
	k_mutex_unlock(&syna_btss_lifecycle_lock);

	LOG_INF("Registered BTSS IPC endpoint '%s' on channel %d",
		cfg->name, channel);

	if (cfg->cb.bound != NULL) {
		cfg->cb.bound(cfg->priv);
	}
	return 0;
}

static int syna_btss_deregister_endpoint(const struct device *instance,
					  void *token)
{
	struct syna_btss_data *data = instance->data;
	struct syna_btss_endpoint *ept = token;
	k_spinlock_key_t key;
	bool found = false;
	bool idle;

	if (ept == NULL) {
		return -ENOENT;
	}
	/* A received callback cannot wait for its own reference to be released. */
	if (k_current_get() == &data->rx_thread) {
		return -EDEADLK;
	}

	k_mutex_lock(&syna_btss_lifecycle_lock, K_FOREVER);
	if (!data->opened || data->closing) {
		k_mutex_unlock(&syna_btss_lifecycle_lock);
		return -EBUSY;
	}
	key = k_spin_lock(&data->endpoint_lock);
	for (size_t i = 0; i < ARRAY_SIZE(data->endpoints); i++) {
		if ((ept == &data->endpoints[i]) && ept->registered) {
			found = true;
			break;
		}
	}
	if (!found) {
		k_spin_unlock(&data->endpoint_lock, key);
		k_mutex_unlock(&syna_btss_lifecycle_lock);
		return -ENOENT;
	}

	ept->registered = false;
	ept->deregistering = true;
	k_spin_unlock(&data->endpoint_lock, key);
	/* Callbacks must be able to call backend APIs while we wait. */
	k_mutex_unlock(&syna_btss_lifecycle_lock);

	while (true) {
		key = k_spin_lock(&data->endpoint_lock);
		idle = (ept->in_flight == 0U);
		k_spin_unlock(&data->endpoint_lock, key);
		if (idle) {
			break;
		}
		k_sem_take(&ept->idle, K_FOREVER);
	}

	key = k_spin_lock(&data->endpoint_lock);
	ept->cfg = NULL;
	ept->channel = 0U;
	ept->deregistering = false;
	k_spin_unlock(&data->endpoint_lock, key);

	return 0;
}

static int syna_btss_send(const struct device *instance, void *token,
			  const void *buf, size_t len)
{
	struct syna_btss_data *data = instance->data;
	struct syna_btss_endpoint *ept = token;
	k_spinlock_key_t key;
	uint16_t channel = 0U;
	bool found = false;
	int ret;

	if (ept == NULL) {
		return -ENOENT;
	}
	if ((buf == NULL) || (len == 0U)) {
		return -EINVAL;
	}
	if (len > PAL_IPC_MAX_MSG_PLD_LEN) {
		return -EMSGSIZE;
	}

	key = k_spin_lock(&data->endpoint_lock);
	for (size_t i = 0; i < ARRAY_SIZE(data->endpoints); i++) {
		if ((ept == &data->endpoints[i]) && ept->registered) {
			channel = ept->channel;
			ept->in_flight++;
			found = true;
			break;
		}
	}
	k_spin_unlock(&data->endpoint_lock, key);
	if (!found) {
		return -ENOENT;
	}
	LOG_HEXDUMP_DBG(buf, len, "HCI_TX:");

	ret = PalIpcWriteData((PalIpcType_t)channel, buf, (uint16_t)len);
	endpoint_release(data, ept);
	return ret;
}

static const struct ipc_service_backend syna_btss_backend_api = {
	.open_instance = syna_btss_open,
	.close_instance = syna_btss_close,
	.register_endpoint = syna_btss_register_endpoint,
	.deregister_endpoint = syna_btss_deregister_endpoint,
	.send = syna_btss_send,
};

static int syna_btss_init(const struct device *instance)
{
	const struct syna_btss_config *config = instance->config;
	struct syna_btss_data *data = instance->data;

	for (size_t i = 0; i < ARRAY_SIZE(data->endpoints); i++) {
		k_sem_init(&data->endpoints[i].idle, 0, 1);
	}
	config->irq_config(instance);
	irq_disable(config->irq_num);
	return 0;
}

#define SYNA_BTSS_INIT(inst)                                                   \
	static void syna_btss_irq_config_##inst(const struct device *dev)       \
	{                                                                       \
		ARG_UNUSED(dev);                                                 \
		IRQ_CONNECT(DT_INST_IRQN(inst), DT_INST_PROP(inst, irq_priority), \
			    syna_btss_irq, DEVICE_DT_INST_GET(inst), 0);             \
	}                                                                       \
	K_KERNEL_STACK_DEFINE(syna_btss_rx_stack_##inst,                         \
			      CONFIG_IPC_SERVICE_BACKEND_SYNA_BTSS_RX_STACK_SIZE); \
	static struct syna_btss_data syna_btss_data_##inst = {                  \
		.rx_stack = syna_btss_rx_stack_##inst,                             \
		.rx_stack_size = K_KERNEL_STACK_SIZEOF(syna_btss_rx_stack_##inst), \
	};                                                                      \
	static const struct syna_btss_config syna_btss_config_##inst = {         \
		.irq_config = syna_btss_irq_config_##inst,                         \
		.irq_num = DT_INST_IRQN(inst),                                    \
	};                                                                      \
	DEVICE_DT_INST_DEFINE(inst, syna_btss_init, NULL,                       \
			      &syna_btss_data_##inst, &syna_btss_config_##inst,    \
			      POST_KERNEL,                                       \
			      CONFIG_IPC_SERVICE_REG_BACKEND_PRIORITY,             \
			      &syna_btss_backend_api)

DT_INST_FOREACH_STATUS_OKAY(SYNA_BTSS_INIT)
