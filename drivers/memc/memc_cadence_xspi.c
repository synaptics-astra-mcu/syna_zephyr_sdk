/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */
#define DT_DRV_COMPAT cdns_xspi_memc

#include <errno.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <zephyr/cache.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/clock_control.h>
#include <zephyr/drivers/gpio.h>
#if defined(CONFIG_PINCTRL)
#include <zephyr/drivers/pinctrl.h>
#endif
#if defined(CONFIG_RESET)
#include <zephyr/drivers/reset.h>
#endif
#include <zephyr/logging/log.h>
#include <zephyr/sys/barrier.h>

LOG_MODULE_REGISTER(memc_cad_xspi, CONFIG_MEMC_LOG_LEVEL);

#define XSPI_CTRL_CMD_REG0            0x000
#define XSPI_CTRL_CMD_REG1            0x004
#define XSPI_CTRL_CMD_REG2            0x008
#define XSPI_CTRL_CMD_REG3            0x00c
#define XSPI_CTRL_CMD_REG4            0x010
#define XSPI_CTRL_CMD_STATUS          0x044
#define XSPI_CTRL_CTRL_STATUS         0x100
#define XSPI_CTRL_INTR_STATUS         0x110
#define XSPI_CTRL_INTR_ENABLE         0x114
#define XSPI_CTRL_CTRL_CONFIG         0x230
#define XSPI_CTRL_DMA_SETTINGS        0x23c
#define XSPI_CTRL_SDMA_SIZE           0x240
#define XSPI_CTRL_SDMA_TRD_INFO       0x244
#define XSPI_CTRL_XIP_MODE_CFG        0x388
#define XSPI_CTRL_GLOBAL_SEQ_CFG      0x390
#define XSPI_CTRL_GLOBAL_SEQ_CFG_1    0x394
#define XSPI_CTRL_DIRECT_ACCESS_CFG   0x398
#define XSPI_CTRL_DIRECT_ACCESS_RMP   0x39c
#define XSPI_CTRL_DIRECT_ACCESS_RMP_1 0x3a0
#define XSPI_CTRL_PROG_SEQ_CFG_0      0x420
#define XSPI_CTRL_PROG_SEQ_CFG_1      0x424
#define XSPI_CTRL_PROG_SEQ_CFG_2      0x428
#define XSPI_CTRL_READ_SEQ_CFG_0      0x430
#define XSPI_CTRL_READ_SEQ_CFG_1      0x434
#define XSPI_CTRL_READ_SEQ_CFG_2      0x438
#define XSPI_CTRL_WE_SEQ_CFG_0        0x440
#define XSPI_CTRL_STAT_SEQ_CFG_0      0x450
#define XSPI_CTRL_STAT_SEQ_CFG_1      0x454
#define XSPI_CTRL_STAT_SEQ_CFG_2      0x458
#define XSPI_CTRL_STAT_SEQ_CFG_3      0x45c
#define XSPI_CTRL_STAT_SEQ_CFG_4      0x460
#define XSPI_CTRL_STAT_SEQ_CFG_5      0x464
#define XSPI_CTRL_STAT_SEQ_CFG_7      0x46c
#define XSPI_CTRL_STAT_SEQ_CFG_8      0x470
#define XSPI_CTRL_STAT_SEQ_CFG_9      0x474
#define XSPI_CTRL_STAT_SEQ_CFG_10     0x478
#define XSPI_CTRL_VERSION             0xf00
#define XSPI_CTRL_FEATURES_REG        0xf04

#define XSPI_CTRL_WP_SETTINGS        0x1000
#define XSPI_PHY_DLL_CTRL_REG        0x1034
#define XSPI_PHY_DQ_TIMING_REG       0x2000
#define XSPI_PHY_DQS_TIMING_REG      0x2004
#define XSPI_PHY_GATE_LPBK_CTRL_REG  0x2008
#define XSPI_PHY_DLL_MASTER_CTRL_REG 0x200c
#define XSPI_PHY_DLL_SLAVE_CTRL_REG  0x2010
#define XSPI_PHY_IE_TIMING_REG       0x2014
#define XSPI_PHY_DLL_OBS_REG_0       0x201c
#define XSPI_PHY_CTRL_REG            0x2080

#define XSPI_PHY_DLL_CTRL_INIT        0x1000707U
#define XSPI_PHY_DQ_TIMING_INIT       0x101U
#define XSPI_PHY_DQS_TIMING_INIT      0x700404U
#define XSPI_PHY_GATE_LPBK_CTRL_INIT  0x200030U
#define XSPI_PHY_DLL_MASTER_CTRL_INIT 0x14008eU
#define XSPI_PHY_DLL_SLAVE_CTRL_INIT  0x3322U
#define XSPI_PHY_IE_TIMING_INIT       0x100000U
#define XSPI_PHY_CTRL_INIT            0x0U

#define XSPI_CTRL_CMD_COMPLETE    BIT(15)
#define XSPI_SDMA_TRD_INFO_DIR    BIT(8)

/* CTRL regs values */
#define XSPI_CTRL_SDMA_ERR_EN     BIT(22)
#define XSPI_CTRL_SDMA_TRIGG_EN   BIT(21)
#define XSPI_CTRL_STIG_DONE_EN    BIT(23)
#define XSPI_CTRL_INTR_EN         BIT(31)
#define XSPI_CTRL_WORK_MODE_SHIFT 5
#define XSPI_CTRL_STATUS_BUSY     BIT(7)
#define XSPI_CTRL_STATUS_GCMD_BUSY BIT(3)
#define XSPI_CTRL_PAGE_SIZE_256   0x8f
#define XSPI_CTRL_INTR_MASK       (XSPI_CTRL_INTR_EN | XSPI_CTRL_STIG_DONE_EN | \
				   XSPI_CTRL_SDMA_ERR_EN | XSPI_CTRL_SDMA_TRIGG_EN)

/* helpers */
#define XSPI_CTRL_RMP_ADDR_EN        BIT(12)
#define XSPI_DIRECT_ACCESS_CS1       BIT(0)

#define XSPI_CTRL_READ_SEQ_CFG_0_CMD_VAL_POS      0
#define XSPI_CTRL_READ_SEQ_CFG_0_CMD_IOS_POS      8
#define XSPI_CTRL_READ_SEQ_CFG_0_CMD_EDGE_POS     11
#define XSPI_CTRL_READ_SEQ_CFG_0_ADDR_CNT_POS     12
#define XSPI_CTRL_READ_SEQ_CFG_0_ADDR_IOS_POS     16
#define XSPI_CTRL_READ_SEQ_CFG_0_ADDR_EDGE_POS    19
#define XSPI_CTRL_READ_SEQ_CFG_0_DATA_IOS_POS     20
#define XSPI_CTRL_READ_SEQ_CFG_0_DATA_EDGE_POS    23
#define XSPI_CTRL_READ_SEQ_CFG_0_DUMMY_CNT_POS    24

#define XSPI_CTRL_READ_SEQ_CFG_1_CMD_EXT_EN_POS   0
#define XSPI_CTRL_READ_SEQ_CFG_1_CMD_EXT_VAL_POS  8
#define XSPI_CTRL_READ_SEQ_CFG_1_MB_DUMMY_CNT_POS 24
#define XSPI_CTRL_READ_SEQ_CFG_1_MB_EN_POS        31

#define XSPI_CTRL_PROG_SEQ_CFG_0_CMD_VAL_POS     0
#define XSPI_CTRL_PROG_SEQ_CFG_0_CMD_IOS_POS     8
#define XSPI_CTRL_PROG_SEQ_CFG_0_CMD_EDGE_POS    11
#define XSPI_CTRL_PROG_SEQ_CFG_0_ADDR_CNT_POS    12
#define XSPI_CTRL_PROG_SEQ_CFG_0_ADDR_IOS_POS    16
#define XSPI_CTRL_PROG_SEQ_CFG_0_ADDR_EDGE_POS   19
#define XSPI_CTRL_PROG_SEQ_CFG_0_DATA_IOS_POS    20
#define XSPI_CTRL_PROG_SEQ_CFG_0_DATA_EDGE_POS   23
#define XSPI_CTRL_PROG_SEQ_CFG_0_DUMMY_CNT_POS   24

#define XSPI_CTRL_STAT_SEQ_CFG_2_PROG_FAIL_CMD_VAL_POS 24
#define XSPI_CTRL_STAT_SEQ_CFG_5_DEV_RDY_EN_MASK 0x1

#define XSPI_CTRL_WE_SEQ_CFG_0_CMD_VAL_POS     0
#define XSPI_CTRL_WE_SEQ_CFG_0_CMD_IOS_POS     8
#define XSPI_CTRL_WE_SEQ_CFG_0_CMD_EXT_EN_POS  15
#define XSPI_CTRL_WE_SEQ_CFG_0_CMD_EXT_VAL_POS 16
#define XSPI_CTRL_WE_SEQ_CFG_0_EN_POS          24

#define XSPI_CTRL_STAT_SEQ_CFG_0_ADDR_CNT_POS    8
#define XSPI_CTRL_STAT_SEQ_CFG_0_ADDR_IOS_POS    10
#define XSPI_CTRL_STAT_SEQ_CFG_0_DATA_IOS_POS    20
#define XSPI_CTRL_STAT_SEQ_CFG_0_CMD_IOS_POS     0
#define XSPI_CTRL_STAT_SEQ_CFG_0_CMD_EXT_EN_POS  5

#define XSPI_CTRL_STAT_SEQ_CFG_1_PROG_FAIL_ADDR_EN_POS    22
#define XSPI_CTRL_STAT_SEQ_CFG_1_PROG_FAIL_DUMMY_CNT_POS  16
#define XSPI_CTRL_STAT_SEQ_CFG_3_PROG_FAIL_CMD_EXT_VAL_POS 24

#define XSPI_PHY_DLL_OBS_LOCKED BIT(0)
#define XSPI_PHY_DLL_RST_N      BIT(24)
#define XSPI_PHY_DLL_LOCK_TIMEOUT_MS 500
#define XSPI_POLL_TIMEOUT_COUNT 100000U
#define XSPI_POLL_DELAY_NOPS    10U

#define MEMC_DATA(dev) ((struct cadence_xspi_memc_priv *)(dev)->data)
#define MEMC_CFG(dev) ((const struct cadence_xspi_memc_config *)(dev)->config)

#define A47_WRITE         0
#define A47_READ          1
#define A46_MEM           0 /* memory space */
#define A46_REG           1 /* register space */
#define A45_BURST_WRAPPED 0
#define A45_BURST_LINEAR  1

typedef enum {
	IO1 = 0,
	IO2 = 1,
	IO4 = 2,
	IO8 = 3
} e_xspic_io_lines;

typedef enum {
	DIRECT = 0,
	STIG = 1
} e_xspic_work_mode;

struct xspic_cmd_cfg {
	uint8_t stig_cmd;
	uint8_t ext_cmd;
	uint8_t ext_cmd_en;
	uint8_t cmd_mode;
	uint8_t cmd_edge;
	uint8_t addr_bytes;
	uint8_t addr_mode;
	uint8_t addr_edge;
	uint8_t data_mode;
	uint8_t data_edge;
	uint8_t dummy_count;
	uint8_t swap;
	uint8_t mode_bytes;
	uint8_t mode[2];
	uint8_t cs;
	uint8_t instr_link;
	uint8_t hbus_en;
	uint8_t data_per_addr;
};

struct cadence_xspi_phy_config {
	uint32_t dll_ctrl;
	uint32_t dq_timing;
	uint32_t dqs_timing;
	uint32_t gate_lpbk_ctrl;
	uint32_t dll_master_ctrl;
	uint32_t dll_slave_ctrl;
};

struct cad_xspi_params {
	uintptr_t reg_base;
	uintptr_t xip_base;
	uint8_t stig_chip_select;
	uint8_t latency_cycles;
};

struct cadence_xspi_memc_priv {
	DEVICE_MMIO_NAMED_RAM(reg_base);
	DEVICE_MMIO_NAMED_RAM(xip_base);
	struct cad_xspi_params params;
};

struct cadence_xspi_memc_config {
	DEVICE_MMIO_NAMED_ROM(xspi_reg);
	DEVICE_MMIO_NAMED_ROM(xspi_xip);
#if defined(CONFIG_PINCTRL)
	const struct pinctrl_dev_config *pcfg;
#endif
	uint8_t stig_chip_select;
	uint8_t latency_cycles;
	struct cadence_xspi_phy_config phy_config;
	struct gpio_dt_spec reset_gpio;
#if defined(CONFIG_CLOCK_CONTROL)
	const struct device *clk_dev;
	const clock_control_subsys_t clk_id;
	const uint32_t assigned_clock_rate;
#endif /* CONFIG_CLOCK_CONTROL */
#if defined(CONFIG_RESET)
	const struct reset_dt_spec reset;
#endif /* CONFIG_RESET */
};

#define DEV_DATA(dev) ((struct cadence_xspi_memc_priv *)((dev)->data))
#define DEV_CFG(dev)  ((const struct cadence_xspi_memc_config *)((dev)->config))

static void xspic_encode_stig_read(const struct xspic_cmd_cfg *cmd, uint32_t *cmd_reg,
				   uint32_t *glue_reg, uint32_t addr, uint32_t data_b)
{
	cmd_reg[0] = 0;
	cmd_reg[1] = 0x1U |
		     ((addr & 0xffU) << 24) |
		     ((uint32_t)cmd->mode[0] << 8) |
		     ((uint32_t)cmd->mode[1] << 16);
	cmd_reg[2] = addr >> 8;
	cmd_reg[3] = ((uint32_t)cmd->stig_cmd << 16) |
		     ((uint32_t)cmd->ext_cmd << 8) |
		     ((uint32_t)cmd->mode_bytes << 24) |
		     (((uint32_t)cmd->addr_bytes & 0x7U) << 28);
	cmd_reg[4] = ((uint32_t)cmd->addr_mode & 0xfU) |
		     (((uint32_t)cmd->addr_edge & 0x1U) << 3) |
		     ((uint32_t)cmd->ext_cmd_en << 4) |
		     (((uint32_t)cmd->cmd_mode & 0xfU) << 8) |
		     (((uint32_t)cmd->cmd_edge & 0x1U) << 11) |
		     (((uint32_t)cmd->cs & 0x7U) << 12) |
		     (((uint32_t)cmd->instr_link & 0x1U) << 28) |
		     (((uint32_t)cmd->hbus_en & 0x1U) << 31);

	glue_reg[0] = 0;
	glue_reg[1] = 0x7fU | (((data_b > 2U) ? 0U : 1U) << 24);
	glue_reg[2] = (data_b & 0xffffU) << 16;
	glue_reg[3] = (data_b >> 16) | ((uint32_t)cmd->dummy_count << 20) |
		      (cmd->data_per_addr << 28);
	glue_reg[4] = ((uint32_t)cmd->data_mode << 8) |
		      ((uint32_t)cmd->data_edge << 11) |
		      (((uint32_t)cmd->cs & 0x7U) << 12) |
		      ((uint32_t)cmd->swap << 16);
}

static void xspic_encode_stig_write(const struct xspic_cmd_cfg *cmd, uint32_t *cmd_reg,
				    uint32_t *glue_reg, uint32_t addr, uint32_t data_b,
				    uint8_t data0, uint8_t data1)
{
	cmd_reg[0] = 0;
	cmd_reg[1] = ((addr & 0xffU) << 24) |
		     ((uint32_t)data0 << 8) |
		     ((uint32_t)data1 << 16);
	cmd_reg[2] = addr >> 8;
	cmd_reg[3] = ((uint32_t)cmd->stig_cmd << 16) |
		     ((uint32_t)cmd->ext_cmd << 8) |
		     (((data_b > 2U) ? 0U : (data_b & 0x3U)) << 24) |
		     (((uint32_t)cmd->addr_bytes & 0x7U) << 28);
	cmd_reg[4] = ((uint32_t)cmd->addr_mode & 0xfU) |
		     (((uint32_t)cmd->addr_edge & 0x1U) << 3) |
		     ((uint32_t)cmd->ext_cmd_en << 4) |
		     (((uint32_t)cmd->cmd_mode & 0xfU) << 8) |
		     (((uint32_t)cmd->cmd_edge & 0x1U) << 11) |
		     (((uint32_t)cmd->cs & 0x7U) << 12) |
		     (((uint32_t)cmd->instr_link & 0x1U) << 28) |
		     (((uint32_t)cmd->hbus_en & 0x1U) << 31);

	if ((glue_reg != NULL) && (data_b > 2U)) {
		glue_reg[0] = 0;
		glue_reg[1] = 0x7fU;
		glue_reg[2] = (data_b & 0xffffU) << 16;
		glue_reg[3] = (data_b >> 16) | ((uint32_t)cmd->dummy_count << 20) |
			      (cmd->data_per_addr << 28);
		glue_reg[4] = (1U << 4) | /* direction write */
			      ((uint32_t)cmd->data_mode << 8) |
			      ((uint32_t)cmd->data_edge << 11) |
			      (((uint32_t)cmd->cs & 0x7U) << 12) |
			      ((uint32_t)cmd->swap << 16);
	}
}

static void xspic_nop_delay(uint32_t n)
{
	while (n-- > 0U) {
		__asm volatile ("nop");
	}
}

static int xspic_stig_wait_for_instr_end(struct cad_xspi_params *cad_params)
{
	uint32_t timeout = XSPI_POLL_TIMEOUT_COUNT;

	while (timeout-- > 0U) {
		if ((sys_read32(cad_params->reg_base + XSPI_CTRL_CMD_STATUS) &
		    XSPI_CTRL_CMD_COMPLETE) != 0U) {
			return 0;
		}
		xspic_nop_delay(XSPI_POLL_DELAY_NOPS);
	}

	return -ETIMEDOUT;
}

static void xspic_trigger_command(struct cad_xspi_params *cad_params, uint32_t *cmd)
{
	sys_write32(cmd[4], cad_params->reg_base + XSPI_CTRL_CMD_REG4);
	sys_write32(cmd[3], cad_params->reg_base + XSPI_CTRL_CMD_REG3);
	sys_write32(cmd[2], cad_params->reg_base + XSPI_CTRL_CMD_REG2);
	sys_write32(cmd[1], cad_params->reg_base + XSPI_CTRL_CMD_REG1);
	barrier_dsync_fence_full();
	sys_write32(cmd[0], cad_params->reg_base + XSPI_CTRL_CMD_REG0);
}

static int xspic_wait_for_idle(struct cad_xspi_params *cad_params)
{
	uint32_t timeout = XSPI_POLL_TIMEOUT_COUNT;

	while (timeout-- > 0U) {
		if ((sys_read32(cad_params->reg_base + XSPI_CTRL_CTRL_STATUS) &
		     XSPI_CTRL_STATUS_BUSY) == 0U) {
			return 0;
		}
		xspic_nop_delay(XSPI_POLL_DELAY_NOPS);
	}

	return -ETIMEDOUT;
}

static uint32_t xspic_set_ctrl_work_mode(struct cad_xspi_params *cad_params,
					 e_xspic_work_mode new_mode)
{
	uint32_t mode;

	mode = (sys_read32(cad_params->reg_base + XSPI_CTRL_CTRL_CONFIG) >>
		XSPI_CTRL_WORK_MODE_SHIFT) & 0x1;
	if (mode != (uint32_t)new_mode) {
		sys_write32((uint32_t)new_mode << XSPI_CTRL_WORK_MODE_SHIFT,
			    cad_params->reg_base + XSPI_CTRL_CTRL_CONFIG);
	}

	return mode;
}

static void xspic_enter_reset_dll(uintptr_t base)
{
	uint32_t regval;

	regval = sys_read32(base + XSPI_PHY_DLL_CTRL_REG);
	regval &= ~XSPI_PHY_DLL_RST_N;
	sys_write32(regval, base + XSPI_PHY_DLL_CTRL_REG);
}

static int xspic_exit_reset_dll(uintptr_t base)
{
	uint32_t regval;

	regval = sys_read32(base + XSPI_PHY_DLL_CTRL_REG);
	regval |= XSPI_PHY_DLL_RST_N;
	sys_write32(regval, base + XSPI_PHY_DLL_CTRL_REG);

	uint32_t timeout_nop = XSPI_POLL_TIMEOUT_COUNT;

	regval = sys_read32(base + XSPI_PHY_DLL_OBS_REG_0);
	while (!(regval & XSPI_PHY_DLL_OBS_LOCKED) && timeout_nop > 0U) {
		xspic_nop_delay(1);
		regval = sys_read32(base + XSPI_PHY_DLL_OBS_REG_0);
		timeout_nop--;
	}

	if (!(regval & XSPI_PHY_DLL_OBS_LOCKED)) {
		LOG_ERR("Timeout while waiting for XSPI PHY DLL to lock");
		return -ETIMEDOUT;
	}

	return 0;
}

static int xspic_phy_init(uintptr_t base, const struct cadence_xspi_phy_config *phy_config)
{
	int ret = 0;
	uint32_t val = 0;

	xspic_enter_reset_dll(base);

	sys_write32(phy_config->dq_timing, base + XSPI_PHY_DQ_TIMING_REG);
	sys_write32(phy_config->dqs_timing, base + XSPI_PHY_DQS_TIMING_REG);
	sys_write32(phy_config->gate_lpbk_ctrl, base + XSPI_PHY_GATE_LPBK_CTRL_REG);
	sys_write32(phy_config->dll_master_ctrl, base + XSPI_PHY_DLL_MASTER_CTRL_REG);
	sys_write32(phy_config->dll_slave_ctrl, base + XSPI_PHY_DLL_SLAVE_CTRL_REG);
	sys_write32(XSPI_PHY_CTRL_INIT, base + XSPI_PHY_CTRL_REG);
	val = sys_read32(base + XSPI_PHY_DLL_CTRL_REG);
	sys_write32(val | phy_config->dll_ctrl, base + XSPI_PHY_DLL_CTRL_REG);

	ret = xspic_exit_reset_dll(base);
	return ret;
}

static uint32_t memc_cadence_hyperram_read_reg(struct cad_xspi_params *cad_params,
					       uint32_t offset, uint8_t *buf)
{
	uint32_t cmd_reg[5] = { 0 };
	uint32_t glue_reg[5] = { 0 };
	struct xspic_cmd_cfg rd_cmd = { 0 };
	uint32_t reg_val;
	int ret;

	rd_cmd.stig_cmd = A47_READ << 7 | A46_REG << 6 | A45_BURST_WRAPPED << 5; //LINEAR << 5;
	rd_cmd.cs = cad_params->stig_chip_select;
	rd_cmd.cmd_mode = IO8;
	rd_cmd.cmd_edge = 1;
	rd_cmd.addr_mode = IO8;
	rd_cmd.addr_edge = 1;
	rd_cmd.data_mode = IO8;
	rd_cmd.data_edge = 1;
	rd_cmd.dummy_count = cad_params->latency_cycles;
	rd_cmd.hbus_en = 1;
	rd_cmd.data_per_addr = 1;

	xspic_encode_stig_read(&rd_cmd, cmd_reg, glue_reg, offset, 2);

	reg_val = sys_read32(cad_params->reg_base + XSPI_PHY_DLL_CTRL_REG);
	reg_val |= BIT(20); /* dqs_last_data_drop_en */
	sys_write32(reg_val, cad_params->reg_base + XSPI_PHY_DLL_CTRL_REG);

	(void)xspic_set_ctrl_work_mode(cad_params, STIG);

	ret = xspic_wait_for_idle(cad_params);
	if (ret < 0) {
		goto out;
	}

	xspic_trigger_command(cad_params, cmd_reg);
	xspic_trigger_command(cad_params, glue_reg);

	ret = xspic_stig_wait_for_instr_end(cad_params);
	if (ret < 0) {
		goto out;
	}

	reg_val = sys_read32(cad_params->reg_base + XSPI_CTRL_CMD_STATUS);
	buf[0] = reg_val >> 24;
	buf[1] = reg_val >> 16;

out:
	reg_val = sys_read32(cad_params->reg_base + XSPI_PHY_DLL_CTRL_REG);
	reg_val &= ~BIT(20); /* dqs_last_data_drop_en */
	sys_write32(reg_val, cad_params->reg_base + XSPI_PHY_DLL_CTRL_REG);

	return ret;
}

static void memc_cadence_hyperram_direct_cfg(uintptr_t base, int cs, int dummy_count)
{
	uint32_t reg_val;

	/* seq_type: 2 - PROFILE 2 - HR (HyperRAM) */
	sys_write32(0x01000044, base + XSPI_CTRL_GLOBAL_SEQ_CFG);

	reg_val = sys_read32(base + XSPI_CTRL_DIRECT_ACCESS_CFG);
	reg_val |= (1 << 4); /* rwds_cap_en = 0 for STIG mode, = 1 for DIRECT mode. */
	sys_write32(reg_val, base + XSPI_CTRL_DIRECT_ACCESS_CFG);

	sys_write32((dummy_count - 1) << 8, base + XSPI_CTRL_PROG_SEQ_CFG_2);
	sys_write32((dummy_count - 1) << 8, base + XSPI_CTRL_READ_SEQ_CFG_2);

	sys_write32(0x00000000, base + XSPI_CTRL_WP_SETTINGS);
}

static int cadence_xspi_memc_init(const struct device *dev)
{
	struct cadence_xspi_memc_priv *priv = MEMC_DATA(dev);
	const struct cadence_xspi_memc_config *cfg = MEMC_CFG(dev);
	int ret;
	uint8_t buf[2] = { 0 };

	priv->params.stig_chip_select = cfg->stig_chip_select;
	priv->params.latency_cycles = cfg->latency_cycles;

	DEVICE_MMIO_NAMED_MAP(dev, xspi_reg, K_MEM_CACHE_NONE);
	DEVICE_MMIO_NAMED_MAP(dev, xspi_xip, K_MEM_CACHE_NONE);

	priv->params.reg_base = DEVICE_MMIO_NAMED_GET(dev, xspi_reg);
	priv->params.xip_base = DEVICE_MMIO_NAMED_GET(dev, xspi_xip);
	priv->params.stig_chip_select = cfg->stig_chip_select;

#if defined(CONFIG_PINCTRL)
	ret = pinctrl_apply_state(cfg->pcfg, PINCTRL_STATE_DEFAULT);
	if (ret < 0) {
		LOG_ERR("XSPI pinctrl setup failed (%d)", ret);
		return ret;
	}
#endif

#if defined(CONFIG_CLOCK_CONTROL)
	if (cfg->clk_dev) {
		ret = clock_control_on(cfg->clk_dev, cfg->clk_id);
		if (ret < 0) {
			LOG_ERR("Failed to enable clock (%d)", ret);
			return ret;
		}

		if (cfg->assigned_clock_rate > 0U) {
			ret = clock_control_set_rate(cfg->clk_dev, cfg->clk_id,
					(clock_control_subsys_rate_t)cfg->assigned_clock_rate);
			if (ret < 0) {
				LOG_ERR("Failed to set clock rate (%d)", ret);
				return ret;
			}
		}
	}
#endif

#if defined(CONFIG_RESET)
	if (cfg->reset.dev != NULL) {
		ret = reset_line_deassert_dt(&cfg->reset);
		if (ret < 0) {
			LOG_ERR("Failed to de-assert reset");
			return ret;
		}
	}
#endif

#if DT_ANY_INST_HAS_PROP_STATUS_OKAY(reset_gpios)
	if (cfg->reset_gpio.port != NULL) {
		if (!gpio_is_ready_dt(&cfg->reset_gpio)) {
			LOG_ERR("Reset GPIO device not ready");
			return -ENODEV;
		}

		ret = gpio_pin_configure_dt(&cfg->reset_gpio, GPIO_OUTPUT_ACTIVE);
		if (ret < 0) {
			LOG_ERR("Unable to configure reset GPIO: %d", ret);
			return ret;
		}
	}
#endif

	ret = xspic_phy_init(priv->params.reg_base, &cfg->phy_config);
	if (ret < 0) {
		LOG_ERR("Failed to initialize PHY (%d)", ret);
		return ret;
	}

	sys_write32(priv->params.xip_base, priv->params.reg_base + XSPI_CTRL_DIRECT_ACCESS_RMP);
	sys_write32(XSPI_CTRL_RMP_ADDR_EN |
		    (priv->params.stig_chip_select == 1U ? XSPI_DIRECT_ACCESS_CS1 : 0U),
		    priv->params.reg_base + XSPI_CTRL_DIRECT_ACCESS_CFG);

	/* Default values */
	sys_write32(0x0, priv->params.reg_base + XSPI_CTRL_GLOBAL_SEQ_CFG_1);
	sys_write32(0x0, priv->params.reg_base + XSPI_CTRL_PROG_SEQ_CFG_1);
	sys_write32(0x0, priv->params.reg_base + XSPI_CTRL_STAT_SEQ_CFG_1);
	sys_write32(0x0, priv->params.reg_base + XSPI_CTRL_STAT_SEQ_CFG_3);
	sys_write32(0x0, priv->params.reg_base + XSPI_CTRL_STAT_SEQ_CFG_7);
	sys_write32(0x0, priv->params.reg_base + XSPI_CTRL_STAT_SEQ_CFG_8);

	ret = memc_cadence_hyperram_read_reg(&priv->params, 0, buf);
	if (ret == 0) {
		LOG_DBG("Hyperram register 0: 0x%x", buf[0] << 8 | buf[1]);
	}

	memc_cadence_hyperram_direct_cfg(priv->params.reg_base,
					 priv->params.stig_chip_select,
					 priv->params.latency_cycles);

	/* Switch to DIRECT mode */
	(void)xspic_set_ctrl_work_mode(&priv->params, DIRECT);

	return xspic_wait_for_idle(&priv->params);
}

#if defined(CONFIG_PINCTRL)
#define CADENCE_XSPI_PINCTRL_DEFINE(inst) PINCTRL_DT_DEFINE(DT_DRV_INST(inst))
#define CADENCE_XSPI_PINCTRL_CONFIG(inst)                                                         \
	IF_ENABLED(DT_NODE_HAS_PROP(DT_DRV_INST(inst), pinctrl_0),                                \
		(.pcfg = PINCTRL_DT_DEV_CONFIG_GET(DT_DRV_INST(inst)),))
#else
#define CADENCE_XSPI_PINCTRL_DEFINE(inst)
#define CADENCE_XSPI_PINCTRL_CONFIG(inst)
#endif

#if defined(CONFIG_CLOCK_CONTROL)
#define CADENCE_XSPI_CLOCK_CONFIG(inst)                                                           \
	IF_ENABLED(DT_NODE_HAS_PROP(DT_DRV_INST(inst), clocks),                                   \
		(.clk_dev = DEVICE_DT_GET(DT_CLOCKS_CTLR(DT_DRV_INST(inst))),                     \
		 .clk_id = (clock_control_subsys_t)DT_CLOCKS_CELL(DT_DRV_INST(inst), clkid),      \
		 .assigned_clock_rate = DT_PROP_OR(DT_DRV_INST(inst), assigned_clock_rates, 0),))
#else
#define CADENCE_XSPI_CLOCK_CONFIG(inst)
#endif

#if defined(CONFIG_RESET)
#define CADENCE_XSPI_RESET_CONFIG(inst)                                                           \
	IF_ENABLED(DT_NODE_HAS_PROP(DT_DRV_INST(inst), resets),                                   \
		(.reset = RESET_DT_SPEC_GET(DT_DRV_INST(inst)),))
#else
#define CADENCE_XSPI_RESET_CONFIG(inst)
#endif

#define CADENCE_XSPI_RESET_GPIO_CONFIG(inst)                                                      \
	IF_ENABLED(DT_NODE_HAS_PROP(DT_DRV_INST(inst), reset_gpios),                              \
		(.reset_gpio = GPIO_DT_SPEC_GET_OR(DT_DRV_INST(inst), reset_gpios, {0}),))

#define CADENCE_XSPI_PHY_CONFIG(inst)                                                             \
	.phy_config = {                                                                           \
		.dll_ctrl = DT_PROP_OR(DT_DRV_INST(inst), phy_dll_ctrl, XSPI_PHY_DLL_CTRL_INIT),  \
		.dq_timing = DT_PROP_OR(DT_DRV_INST(inst), phy_dq_timing, XSPI_PHY_DQ_TIMING_INIT),       \
		.dqs_timing = DT_PROP_OR(DT_DRV_INST(inst), phy_dqs_timing, XSPI_PHY_DQS_TIMING_INIT),     \
		.gate_lpbk_ctrl = DT_PROP_OR(DT_DRV_INST(inst), phy_gate_lpbk_ctrl, XSPI_PHY_GATE_LPBK_CTRL_INIT), \
		.dll_master_ctrl = DT_PROP_OR(DT_DRV_INST(inst), phy_dll_master_ctrl, XSPI_PHY_DLL_MASTER_CTRL_INIT), \
		.dll_slave_ctrl = DT_PROP_OR(DT_DRV_INST(inst), phy_dll_slave_ctrl, XSPI_PHY_DLL_SLAVE_CTRL_INIT), \
	},
#define CREATE_CADENCE_XSPI_MEMC_DEVICE(inst)                                                     \
	CADENCE_XSPI_PINCTRL_DEFINE(inst);                                                        \
	static struct cadence_xspi_memc_priv cadence_xspi_memc_priv_##inst = { 0 };               \
	static const struct cadence_xspi_memc_config cadence_xspi_memc_config_##inst = {          \
		DEVICE_MMIO_NAMED_ROM_INIT_BY_NAME(xspi_reg, DT_DRV_INST(inst)),                  \
		DEVICE_MMIO_NAMED_ROM_INIT_BY_NAME(xspi_xip, DT_DRV_INST(inst)),                  \
		CADENCE_XSPI_PINCTRL_CONFIG(inst)                                                 \
		.stig_chip_select = DT_INST_PROP_OR(inst, stig_chip_select, 0),                   \
		.latency_cycles = DT_INST_PROP_OR(inst, latency_cycles, 14),                      \
		CADENCE_XSPI_PHY_CONFIG(inst)                                                     \
		CADENCE_XSPI_RESET_GPIO_CONFIG(inst)                                              \
		CADENCE_XSPI_CLOCK_CONFIG(inst)                                                   \
		CADENCE_XSPI_RESET_CONFIG(inst)                                                   \
	};                                                                                        \
	DEVICE_DT_INST_DEFINE(inst, cadence_xspi_memc_init, NULL, &cadence_xspi_memc_priv_##inst, \
			      &cadence_xspi_memc_config_##inst, POST_KERNEL,                      \
			      CONFIG_MEMC_CAD_XSPI_INIT_PRIORITY, NULL);

DT_INST_FOREACH_STATUS_OKAY(CREATE_CADENCE_XSPI_MEMC_DEVICE)
