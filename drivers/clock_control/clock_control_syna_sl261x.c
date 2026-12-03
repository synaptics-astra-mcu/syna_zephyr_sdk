/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/kernel.h>
#include <zephyr/drivers/clock_control.h>
#include <zephyr/dt-bindings/clock/syna_sl261x_clock.h>
#include <zephyr/sys/sys_io.h>
#include <zephyr/sys/device_mmio.h>
#include <zephyr/sys/util.h>

#define DT_DRV_COMPAT syna_sl261x_clock

#define SERIAL_ENABLE BIT(0)
#define XSPI_SERIAL_DIVIDER GENMASK(5, 2)

#define GET_CLK_ID(id)		((id) & 0xFF)
#define GET_SER_ID(id)		(((id) >> SER_ID) & 0xFF)
#define GET_CTRL_REG(id)	(((id) >> CTRL_REG) & 0xFF)

struct clock_control_syna_config {
	DEVICE_MMIO_ROM;
	uint8_t xspi_divider;
};

struct clock_control_syna_data {
	DEVICE_MMIO_RAM;
	struct k_spinlock lock;
};

static inline uint32_t syna_clk_read(mm_reg_t base, mm_reg_t addr)
{
	return sys_read32(base + addr);
}

static inline void syna_clk_write(mm_reg_t base, uint32_t data,
				  mm_reg_t addr)
{
	sys_write32(data, base + addr);
}

static int syna_clk_enable(const struct device *dev, uint32_t id, bool enable)
{
	const struct clock_control_syna_config *config = dev->config;
	struct clock_control_syna_data *data = dev->data;
	const mm_reg_t base = DEVICE_MMIO_GET(dev);
	uint32_t offset = CLK_ENABLE1;
	uint32_t clk_id = GET_CLK_ID(id);
	uint32_t ctrl = GET_CTRL_REG(id);
	uint32_t value;
	uint32_t bit_mask;

	k_spinlock_key_t key = k_spin_lock(&data->lock);

	if (ctrl) {
		value = syna_clk_read(base, ctrl);
		if (id == SYNA_XSPI_CLK && enable) {
			value &= ~(XSPI_SERIAL_DIVIDER | SERIAL_ENABLE);
			value |= FIELD_PREP(XSPI_SERIAL_DIVIDER, config->xspi_divider - 1);
			syna_clk_write(base, value, ctrl);
		}
		syna_clk_write(base, value | SERIAL_ENABLE, ctrl);
	}

	if (clk_id != NO_CLK_ID) {
		while (clk_id >= 32U) {
			offset += 4;
			clk_id -= 32U;
		}

		value = syna_clk_read(base, offset);
		bit_mask = 1U << clk_id;
		if (enable != 0) {
			value |= bit_mask;
		} else {
			value &= ~(bit_mask);
		}
		syna_clk_write(base, value, offset);
	}

	clk_id = GET_SER_ID(id);
	if (clk_id != NO_CLK_ID) {
		offset = CLK_ENABLE1;
		while (clk_id >= 32U) {
			offset += 4;
			clk_id -= 32U;
		}

		value = syna_clk_read(base, offset);
		bit_mask = 1U << clk_id;
		if (enable != 0) {
			value |= bit_mask;
		} else {
			value &= ~(bit_mask);
		}
		syna_clk_write(base, value, offset);
	}

	k_spin_unlock(&data->lock, key);
	return 0;
}

static inline int api_on(const struct device *dev, clock_control_subsys_t clkcfg)
{
	uint32_t clock_id = (uint32_t)(uintptr_t)clkcfg;

	return syna_clk_enable(dev, clock_id, true);
}

static inline int api_off(const struct device *dev, clock_control_subsys_t clkcfg)
{
	uint32_t clock_id = (uint32_t)(uintptr_t)clkcfg;

	return syna_clk_enable(dev, clock_id, false);
}

static const struct clock_control_driver_api syna_clkctrl_api = {
	.on = api_on,
	.off = api_off,
};

static int syna_clkctrl_init(const struct device *dev)
{
	DEVICE_MMIO_MAP(dev, K_MEM_CACHE_NONE);
	return 0;
}

#define SL261X_CLOCK_DEFINE(inst)                                                           \
	BUILD_ASSERT(IN_RANGE(DT_INST_PROP(inst, xspi_clock_divider), 1, 16));             \
	static const struct clock_control_syna_config syna_config_##inst = {                 \
		DEVICE_MMIO_ROM_INIT(DT_DRV_INST(inst)),                                     \
		.xspi_divider = DT_INST_PROP(inst, xspi_clock_divider),                     \
	};                                                                                 \
	static struct clock_control_syna_data syna_data_##inst;                              \
	DEVICE_DT_INST_DEFINE(inst, syna_clkctrl_init, NULL, &syna_data_##inst,                \
			      &syna_config_##inst, PRE_KERNEL_1,                            \
			      CONFIG_CLOCK_CONTROL_INIT_PRIORITY, &syna_clkctrl_api);

DT_INST_FOREACH_STATUS_OKAY(SL261X_CLOCK_DEFINE)
