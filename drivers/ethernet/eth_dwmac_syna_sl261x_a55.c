/*
 * Copyright (c) 2026 Synaptics Incorporated
 * SPDX-License-Identifier: Apache-2.0
 */

#define DT_DRV_COMPAT syna_dwmac_sl261x_a55

#include <zephyr/device.h>
#include <zephyr/drivers/clock_control.h>
#include <zephyr/sys/device_mmio.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/pinctrl.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/sys_io.h>

#define MDIO_MUX_SELECT BIT(4)
#define PHY_INTERFACE_MASK GENMASK(4, 1)
#define PHY_INTERFACE_RGMII FIELD_PREP(PHY_INTERFACE_MASK, 1)
#define PHY_RESET_ASSERT_US 20000
#define PHY_RESET_RELEASE_US 100000

/*
 * The DWMAC MMU core registers instance zero. When one MAC is enabled,
 * that instance is the selected devicetree node regardless of the hardware
 * MAC number.
 */
#define KLAMATH_DWMAC_NODE DT_COMPAT_GET_ANY_STATUS_OKAY(DT_DRV_COMPAT)

BUILD_ASSERT(DT_NUM_INST_STATUS_OKAY(DT_DRV_COMPAT) == 1,
	     "Klamath A55 requires exactly one enabled Synaptics DWMAC node");
BUILD_ASSERT(DT_NUM_INST_STATUS_OKAY(snps_designware_ethernet) == 1,
	     "The DWMAC MMU driver requires exactly one enabled DesignWare Ethernet node");
BUILD_ASSERT(DT_SAME_NODE(KLAMATH_DWMAC_NODE, DT_INST(0, snps_designware_ethernet)),
	     "Klamath A55 glue and DWMAC MMU driver must use the same devicetree node");

PINCTRL_DT_DEFINE(KLAMATH_DWMAC_NODE);

static void update_control(uintptr_t addr, uint32_t mask, uint32_t value)
{
	mm_reg_t mapped;

	device_map(&mapped, addr, sizeof(uint32_t), K_MEM_CACHE_NONE);
	sys_write32((sys_read32(mapped) & ~mask) | value, mapped);
	/* The direct mapping also serves the SoC clock and reset drivers. */
	if (!IS_ENABLED(CONFIG_KERNEL_DIRECT_MAP)) {
		device_unmap(mapped, sizeof(uint32_t));
	}
}

int dwmac_bus_init(const struct device *dev)
{
	const struct device *core_clock =
		DEVICE_DT_GET(DT_CLOCKS_CTLR_BY_IDX(KLAMATH_DWMAC_NODE, 0));
	const struct device *bus_clock =
		DEVICE_DT_GET(DT_CLOCKS_CTLR_BY_IDX(KLAMATH_DWMAC_NODE, 1));
	const struct gpio_dt_spec phy_reset =
		GPIO_DT_SPEC_GET(KLAMATH_DWMAC_NODE, phy_reset_gpios);
	int ret;

	ARG_UNUSED(dev);

	if (!device_is_ready(core_clock) || !device_is_ready(bus_clock) ||
	    !gpio_is_ready_dt(&phy_reset)) {
		return -ENODEV;
	}

	ret = clock_control_on(core_clock, (clock_control_subsys_t)(uintptr_t)
					   DT_CLOCKS_CELL_BY_IDX(KLAMATH_DWMAC_NODE, 0, clkid));
	if (ret < 0) {
		return ret;
	}
	ret = clock_control_on(bus_clock, (clock_control_subsys_t)(uintptr_t)
					  DT_CLOCKS_CELL_BY_IDX(KLAMATH_DWMAC_NODE, 1, clkid));
	if (ret < 0) {
		return ret;
	}
	ret = pinctrl_apply_state(PINCTRL_DT_DEV_CONFIG_GET(KLAMATH_DWMAC_NODE), PINCTRL_STATE_DEFAULT);
	if (ret < 0) {
		return ret;
	}

	update_control(DT_REG_ADDR_BY_NAME(KLAMATH_DWMAC_NODE, mdio_mux), MDIO_MUX_SELECT,
		       FIELD_PREP(MDIO_MUX_SELECT, DT_PROP(KLAMATH_DWMAC_NODE, syna_mdio_mux_select)));
	update_control(DT_REG_ADDR_BY_NAME(KLAMATH_DWMAC_NODE, rgmii_control),
		       PHY_INTERFACE_MASK, PHY_INTERFACE_RGMII);

	ret = gpio_pin_configure_dt(&phy_reset, GPIO_OUTPUT_ACTIVE);
	if (ret < 0) {
		return ret;
	}

	k_busy_wait(PHY_RESET_ASSERT_US);
	ret = gpio_pin_set_dt(&phy_reset, 0);
	if (ret < 0) {
		return ret;
	}

	/* The PHY supplies the RGMII receive clock needed by the MAC reset. */
	k_busy_wait(PHY_RESET_RELEASE_US);

	return 0;
}
