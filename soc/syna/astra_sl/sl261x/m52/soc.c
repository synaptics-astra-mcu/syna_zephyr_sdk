/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/**
 * @file
 * @brief System/hardware module for the Synaptics SR22x SoC
 *
 * This module provides routines to initialize and support board-level hardware
 * for the Synaptics SR22x SoC.
 */

#include <zephyr/arch/cpu.h>
#include <zephyr/cache.h>
#include <zephyr/linker/linker-defs.h>
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/init.h>
#include <zephyr/irq_nextlevel.h>
#include <soc.h>
#include <asoc.h>

#define PLL_MCU_MAIN_CTRL	0x0004
#define DIV_CH_BIT		0x1
#define DIV_CTRL_BIT		0x2
#define DIV_CH_EN		0x2

#define SEC_clk_mcu_main_ctrl	0x4
#define SEC_clk_mcu_ahb_ctrl	0x8

#define clk_ser_uart1_ctrl	0x0004
#define clk_ser_uart2_ctrl	0x0008
#define clk_ser_uart3_ctrl	0x000C
#define clk_deb_gpio_ctrl	0x0010
#define clk_ser_i2cm0_ctrl	0x0014
#define clk_ser_i2cm1_ctrl	0x0018
#define clk_ser_spim_ctrl	0x001C
#define clk_ser_spis_ctrl	0x0020
#define clk_ser_i3c_ctrl	0x0024
#define clk_ser_xspi_ctrl	0x0028
#define clk_hs_pvt_ctrl		0x002C
#define clk_core_adc_ctrl	0x0030
#define clk_per_pwm_ctrl	0x0034
#define clk_ser_can0_ctrl	0x0038
#define clk_ser_can1_ctrl	0x003C
#define clk_ser_pdm_ctrl	0x0040

#define MCU_GBL_CFG_SEC_BOOT_STRAP_OFFSET		0x00C
#define MCU_GBL_RST_SYNC_STICKY_RST0_OFFSET		0x400
#define MCU_GBL_RST_SYNC_STICKY_RST1_OFFSET		0x404
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0_OFFSET	0x418
#define MCU_GBL_I3C_SRAM_PWR_CTRL_OFFSET		0xA04
#define MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL_OFFSET	0xA0C
#define MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL_OFFSET		0xA34
#define MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL_OFFSET	0xA88

#if defined(CONFIG_MULTI_LEVEL_INTERRUPTS)
#define DW_ICTL_DEV0 DEVICE_DT_GET(DT_NODELABEL(ictl0))
#define DW_ICTL_DEV1 DEVICE_DT_GET(DT_NODELABEL(ictl1))
#define DW_ICTL_DEV2 DEVICE_DT_GET(DT_NODELABEL(ictl2))

void z_soc_irq_enable(unsigned int irq)
{
	if (irq_get_level(irq) == 2) {
		uint32_t next_irq = irq_from_level_2(irq);

		switch (irq_parent_level_2(irq)) {
		case DT_IRQN(DT_NODELABEL(ictl0)):
			irq_enable_next_level(DW_ICTL_DEV0, next_irq);
			break;
		case DT_IRQN(DT_NODELABEL(ictl1)):
			irq_enable_next_level(DW_ICTL_DEV1, next_irq);
			break;
		case DT_IRQN(DT_NODELABEL(ictl2)):
			irq_enable_next_level(DW_ICTL_DEV2, next_irq);
			break;
		default:
			return;
		}
	} else {
		arm_irq_enable(irq);
	}
}

void z_soc_irq_disable(unsigned int irq)
{
	if (irq_get_level(irq) == 2) {
		uint32_t next_irq = irq_from_level_2(irq);

		switch (irq_parent_level_2(irq)) {
		case DT_IRQN(DT_NODELABEL(ictl0)):
			irq_disable_next_level(DW_ICTL_DEV0, next_irq);
			break;
		case DT_IRQN(DT_NODELABEL(ictl1)):
			irq_disable_next_level(DW_ICTL_DEV1, next_irq);
			break;
		case DT_IRQN(DT_NODELABEL(ictl2)):
			irq_disable_next_level(DW_ICTL_DEV2, next_irq);
			break;
		default:
			return;
		}
	} else {
		arm_irq_disable(irq);
	}
}

int z_soc_irq_is_enabled(unsigned int irq)
{
	if (irq_get_level(irq) == 2) {
		uint32_t next_irq = irq_from_level_2(irq);

		switch (irq_parent_level_2(irq)) {
		case DT_IRQN(DT_NODELABEL(ictl0)):
			return irq_line_is_enabled_next_level(DW_ICTL_DEV0, next_irq);
		case DT_IRQN(DT_NODELABEL(ictl1)):
			return irq_line_is_enabled_next_level(DW_ICTL_DEV1, next_irq);
		case DT_IRQN(DT_NODELABEL(ictl2)):
			return irq_line_is_enabled_next_level(DW_ICTL_DEV2, next_irq);
		default:
			return false;
		}
	}

	return arm_irq_is_enabled(irq);
}

void z_soc_irq_priority_set(unsigned int irq, unsigned int prio, uint32_t flags)
{
	if (irq_get_level(irq) == 2) {
		uint32_t next_irq = irq_from_level_2(irq);

		switch (irq_parent_level_2(irq)) {
		case DT_IRQN(DT_NODELABEL(ictl0)):
			irq_set_priority_next_level(DW_ICTL_DEV0, next_irq, prio, flags);
			break;
		case DT_IRQN(DT_NODELABEL(ictl1)):
			irq_set_priority_next_level(DW_ICTL_DEV1, next_irq, prio, flags);
			break;
		case DT_IRQN(DT_NODELABEL(ictl2)):
			irq_set_priority_next_level(DW_ICTL_DEV2, next_irq, prio, flags);
			break;
		default:
			return;
		}
	} else {
		arm_irq_priority_set(irq, prio, flags);
	}
}
#endif

/**
 * @brief Check the boot source configuration
 *
 * @details Reads the boot strap register to determine the configured boot source.
 *          The boot source determines whether the system should boot from flash,
 *          eMMC, or other configured sources.
 *
 * @return Boot source value from the boot strap register
 * @retval 0x0 Boot from USB-CDC
 * @retval 0x1 Boot from SPI_NOR
 * @retval 0x2 Boot from eMMC
 * @retval 0x3 Boot from SPI_NAND
 * @retval Other values for different boot sources
 */
boot_src_t read_boot_src(void)
{
	/* boot source mask */
	uint32_t boot_src;

	boot_src = sys_read32(MCU_GBL_SEC_S_BASE_ADDRESS + MCU_GBL_CFG_SEC_BOOT_STRAP_OFFSET) & 0x3;

	switch (boot_src) {
	case 0x1:
		return BOOT_SRC_SPI_NOR;
	case 0x2:
		return BOOT_SRC_EMMC;
	case 0x3:
		return BOOT_SRC_SPI_NAND;
	default:
		return BOOT_SRC_USB_CDC;
	}
}

static void release_all_resets(void)
{
	/* Reset programming*/
	sys_write32(0xFFFFFFFF, MCU_GBL_SEC_S_BASE_ADDRESS + MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0_OFFSET); /*sticky_rst0*/
	sys_write32(0xFFFFFFFF, MCU_GBL_S_BASE_ADDRESS + MCU_GBL_RST_SYNC_STICKY_RST0_OFFSET);      /*sticky_rst0*/
	sys_write32(0xFFFFFFFF, MCU_GBL_S_BASE_ADDRESS + MCU_GBL_RST_SYNC_STICKY_RST1_OFFSET);      /*sticky_rst1*/

	/* Enable ROM power */
	sys_write32(0, MCU_GBL_SEC_S_BASE_ADDRESS + MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL_OFFSET);
}

static int mcu_configure_pll(bool io_pll, uint32_t div)
{
	uint32_t sec_pll_base = MCU_GBL_SEC_S_BASE_ADDRESS + (io_pll ? 0x304 : 0x300);

	/* MCPU PLL from MCUPLLF (400MHz) */
	SET_VALUE_MASK(sec_pll_base, 0 << 0x7, 0x80);

	/* set pll_ref_sel to 1 to switch to XTAL.*/
	if(!io_pll)
		SET_VALUE_MASK(sec_pll_base, 1 << 8, 0x100);

	SET_VALUE_MASK(sec_pll_base, 0 << 4 , 0x10);
	/* change IPLL default divider from 2 to 1 to get 400Mhz. */
	SET_VALUE_MASK(sec_pll_base, div & 0xF, 0xF);
	/* update pll divider */
	SET_VALUE_MASK(sec_pll_base, 1 << 4 , 0x10);
	SET_VALUE_MASK(sec_pll_base, 0 << 4 , 0x10);

	/* disable pll bypass */
	SET_VALUE_MASK(sec_pll_base, 1 << 0x7, 0x80);
	return 0;
}

int update_pll_setting(void)
{
	uint32_t sec_clk_base = MCU_GBL_SEC_S_BASE_ADDRESS + 0x600;

	/* change main_clk divider to 2 */
	SET_VALUE_MASK(sec_clk_base + PLL_MCU_MAIN_CTRL, 0 << DIV_CH_BIT, DIV_CH_EN);
	SET_VALUE_MASK(sec_clk_base + PLL_MCU_MAIN_CTRL, (2-1)<<DIV_CTRL_BIT, 0xFF << DIV_CTRL_BIT);
	SET_VALUE_MASK(sec_clk_base + PLL_MCU_MAIN_CTRL, 1 << DIV_CH_BIT, DIV_CH_EN);
	for(volatile int i = 0; i < 1000; i++);
	SET_VALUE_MASK(sec_clk_base + PLL_MCU_MAIN_CTRL, 0 << DIV_CH_BIT, DIV_CH_EN);

	mcu_configure_pll(false, 0); /* MCU PLL */
	mcu_configure_pll(true, 1); /* IO PLL */

	return 0;
}

static void power_on_all_sram(void)
{
	uint32_t addr;

	/* Enable all PWR_CTRL under Global */
	for (addr = (MCU_GBL_SEC_S_BASE_ADDRESS + MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL_OFFSET);
		addr <= (MCU_GBL_SEC_S_BASE_ADDRESS + MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL_OFFSET); addr += 4) {
		sys_write32(0, addr);
	}

	sys_write32(0, MCU_GBL_S_BASE_ADDRESS + MCU_GBL_I3C_SRAM_PWR_CTRL_OFFSET);
}

static void enable_other_clocks(void)
{
	uint32_t gbl_clk_base = MCU_GBL_S_BASE_ADDRESS + 0x600;
	uint32_t sec_clk_base = MCU_GBL_SEC_S_BASE_ADDRESS + 0x600;

	SET_VALUE_MASK(sec_clk_base + SEC_clk_mcu_main_ctrl, 0x1, 0x1);
	SET_VALUE_MASK(sec_clk_base + SEC_clk_mcu_ahb_ctrl,  0x1, 0x1);
	SET_VALUE_MASK(gbl_clk_base + clk_ser_uart1_ctrl,    0x1, 0x1);
	SET_VALUE_MASK(gbl_clk_base + clk_ser_uart2_ctrl,    0x1, 0x1);
	SET_VALUE_MASK(gbl_clk_base + clk_ser_uart3_ctrl,    0x1, 0x1);
	SET_VALUE_MASK(gbl_clk_base + clk_deb_gpio_ctrl,     0x1, 0x1);
	SET_VALUE_MASK(gbl_clk_base + clk_ser_i2cm0_ctrl,    0x1, 0x1);
	SET_VALUE_MASK(gbl_clk_base + clk_ser_i2cm1_ctrl,    0x1, 0x1);
	SET_VALUE_MASK(gbl_clk_base + clk_ser_spim_ctrl,     0x1, 0x1);
	SET_VALUE_MASK(gbl_clk_base + clk_ser_spis_ctrl,     0x1, 0x1);
	SET_VALUE_MASK(gbl_clk_base + clk_ser_i3c_ctrl,      0x1, 0x1);
	SET_VALUE_MASK(gbl_clk_base + clk_ser_xspi_ctrl,     0x1, 0x1);
	SET_VALUE_MASK(gbl_clk_base + clk_hs_pvt_ctrl,       0x1, 0x1);
	SET_VALUE_MASK(gbl_clk_base + clk_core_adc_ctrl,     0x1, 0x1);
	SET_VALUE_MASK(gbl_clk_base + clk_per_pwm_ctrl,      0x1, 0x1);
	SET_VALUE_MASK(gbl_clk_base + clk_ser_can0_ctrl,     0x1, 0x1);
	SET_VALUE_MASK(gbl_clk_base + clk_ser_can1_ctrl,     0x1, 0x1);
	SET_VALUE_MASK(gbl_clk_base + clk_ser_pdm_ctrl,      0x1, 0x1);

	/* CLK gate */
	sys_write32(0xFFFFFFFF, sec_clk_base);
	sys_write32(0xFFFFFFFF, gbl_clk_base);

	/* Enable LPRCOSC */
	SET_VALUE_MASK(MCU_GBL_SEC_S_BASE_ADDRESS + 0x030C, 0x1, 0x1);
}

/**
 * @brief Perform basic hardware initialization at boot.
 *
 * Enable clocks not managed by corresponding device drivers.
 */
void soc_early_init_hook(void)
{
	/* Enable caches */
	sys_cache_instr_enable();
	sys_cache_data_enable();

	/* Enable Loop and branch info cache */
	SCB->CCR |= SCB_CCR_LOB_Msk;
	__DSB();
	__ISB();

	/* Setup various clocks and wakeup sources */
	update_pll_setting();
	release_all_resets();
	power_on_all_sram();
	enable_other_clocks();

#if defined(CONFIG_ASOC)
	/* A55 setup */
	asoc_setup();
#endif
	sys_write32(0xFFFFFFFF, MCU_GBL_NS_BASE_ADDRESS + 0x8);
	sys_write32(0xFFFFFFFF, MCU_GBL_NS_BASE_ADDRESS + 0xc);
}

void soc_late_init_hook(void)
{
	irq_disable(DT_IRQN(DT_NODELABEL(i2c0)));
	irq_disable(DT_IRQN(DT_NODELABEL(i2c1)));
	release_asoc(0xE2300000);
}
