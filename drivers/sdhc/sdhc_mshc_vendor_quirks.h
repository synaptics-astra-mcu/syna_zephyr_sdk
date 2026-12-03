/*
 * Copyright (c) 2026 Synaptics, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef ZEPHYR_DRIVERS_SDHC_MSHC_VENDOR_QUIRKS_H
#define ZEPHYR_DRIVERS_SDHC_MSHC_VENDOR_QUIRKS_H

#include "sdhc_mshc.h"

#include <stdint.h>
#include <zephyr/device.h>

#if DT_HAS_COMPAT_STATUS_OKAY(syna_sl261x_emmc)

#include <zephyr/sys/sys_io.h>
#include <zephyr/kernel.h>

#define PHY_RESET	0x300
#define PHY_RXSEL	0x304
#define PHY_WEAKPULL	0x308
#define PHY_TXSLEW	0x30C
#define PHY_COMMDL_CNFG	0x31C
#define PHY_SMPLDL_CNFG	0x320
#define PHY_AT_CTRL	0x540

static int syna_sl261x_enable_clk(const struct device *dev)
{
	return 0;
}

static void syna_sl261x_phy_config(uintptr_t base, uint32_t pad_sp, uint32_t pad_sn)
{
	uint32_t value;
	int tmout = 1000;

	/* config PHY_CNFG, general configuration */
	value = sys_read32(base + PHY_RESET);
	value &= ~(0xff << 16);
	value |= (pad_sn << 20) | (pad_sp << 16);
	sys_write32(value, base + PHY_RESET);

	/* config PHY RXSEL */
	/* config PHY WEAKPULL_EN */
	/* config PHY TXSLEW_CTRL_P: TX_SLEW_P_0 (0) */
	/* config PHY TXSLEW_CTRL_N: TX_SLEW_N_3 (3) */
	value  = (1 << 16) | (1 << 0); /* SCHMITT1P8, SCHMITT1P8 */
	value |= (1 << 19) | (1 << 3); /* WPE_PULLUP, WPE_PULLUP */
	value |= (3 << 25) | (3 << 9); /* TX_SLEW_N_3, TX_SLEW_N_3 */
	sys_write32(value, base + PHY_RXSEL);

	value  = (1 << 16); /* SCHMITT1P8, RXSELOFF */
	value |= (2 << 19); /* WPE_PULLDOWN, WPE_PULLDOWN */
	value |= (3 << 25) | (3 << 9); /* TX_SLEW_N_3, TX_SLEW_N_3 */
	sys_write32(value, base + PHY_WEAKPULL);

	value  = (1 << 0); /* SCHMITT1P8 */
	value |= (1 << 3); /* WPE_PULLUP */
	value |= (3 << 9); /* TX_SLEW_N_3 */
	sys_write32(value, base + PHY_TXSLEW);

	/* wait for PHY powergood */
	value = sys_read32(base + PHY_RESET);
	while (((value & BIT(1)) == 0x0) && tmout--) {
		value = sys_read32(base + PHY_RESET);
		k_busy_wait(10);
	}

	/* De-assert PHY reset */
	value = sys_read32(base + PHY_RESET);
	value |= BIT(0);
	sys_write32(value, base + PHY_RESET);
}

static int syna_sl261x_phy_init(const struct device *dev)
{
#if DT_NODE_HAS_STATUS_OKAY(DT_NODELABEL(emmc0))
	syna_sl261x_phy_config(DT_REG_ADDR(DT_NODELABEL(emmc0)), 10, 10);
#endif
#if DT_NODE_HAS_STATUS_OKAY(DT_NODELABEL(sdhci1))
	syna_sl261x_phy_config(DT_REG_ADDR(DT_NODELABEL(sdhci1)), 12, 12);
#endif

	return 0;
}

#define QUIRK_SYNA_SL261X_EMMC_DEFINE(n)					\
	const struct dwc_mshc_vendor_quirks dwc_mshc_vendor_quirks_##n = {	\
		.pre_enable = syna_sl261x_enable_clk,				\
		.post_enable = syna_sl261x_phy_init,				\
	};

DT_INST_FOREACH_STATUS_OKAY(QUIRK_SYNA_SL261X_EMMC_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(syna_sl261x_emmc) */

#if DT_HAS_COMPAT_STATUS_OKAY(syna_sl261x_a55_sd)

#include <zephyr/sys/device_mmio.h>

static int klamath_sd_select_slot(uintptr_t address)
{
	mm_reg_t mux;

	device_map(&mux, address, sizeof(uint32_t), K_MEM_CACHE_NONE);
	/* Bits 5:4 select the removable SD slot when set to 3. */
	sys_write32(sys_read32(mux) | GENMASK(5, 4), mux);

	/* Clock and reset drivers use the same page under direct mapping. */
	if (!IS_ENABLED(CONFIG_KERNEL_DIRECT_MAP)) {
		device_unmap(mux, sizeof(uint32_t));
	}

	return 0;
}

#define KLAMATH_SD_QUIRK_DEFINE(n) \
	IF_ENABLED(DT_INST_NODE_HAS_COMPAT(n, syna_sl261x_a55_sd), ( \
		static int klamath_sd_select_slot_##n(const struct device *dev) \
		{ \
			ARG_UNUSED(dev); \
			return klamath_sd_select_slot(DT_INST_REG_ADDR_BY_NAME(n, slot_mux)); \
		} \
		static const struct dwc_mshc_vendor_quirks klamath_sd_quirks_##n = { \
			.pre_enable = klamath_sd_select_slot_##n, \
		}; \
	))

DT_INST_FOREACH_STATUS_OKAY(KLAMATH_SD_QUIRK_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(syna_sl261x_a55_sd) */

/* Add next vendor quirks definition above this line */

#endif /* ZEPHYR_DRIVERS_SDHC_MSHC_VENDOR_QUIRKS_H */
