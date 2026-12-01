/*
 * Copyright (c) 2026 Synaptics Incorporated.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/**
 * @file asoc.c
 * @brief ACPU initialization and setup, including clock, reset, power, and memory mapping.
 *
 */

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <soc.h>
#include <asoc.h>
#include <pm.h>
#ifdef CONFIG_DDR
#include "dhl_lib.h"
#endif
#ifdef CONFIG_SECLIB
#include "seclib.h"
#include "mpc_sie200_drv.h"
#endif

LOG_MODULE_REGISTER(asoc, CONFIG_LOG_DEFAULT_LEVEL);

#define RA_SOC_PERIF_PPC0_CTRL0              0x1700
#define RA_SOC_PERIF_PPC0_CTRL2              0x1708

#define RA_PERIF_TW_PORT_CTRL                0x0004

#define RA_mcu_gbl_cfg_sec_asoc_pwr_ctrl     0x0058
#define RA_mcu_gbl_cfg_sec_asoc_pwr_strs     0x005C

#define ASOC_PWR_ctrl_asoc2mcu_iso_en        0x00000002
#define ASOC_PWR_strs_asoc_clkrst_rdy        0x00000002
#define ASOC_PWR_ctrl_asoc1_cpu_sticky_rst   0x00000020
#define ASOC_PWR_ctrl_asoc_sticky_rst        0x00000004
#define ASOC_PWR_ctrl_mcu2asoc_iso_en        0x00000001
#define ASOC_PWR_ctrl_asoc1_sticky_rst       0x00000010
#define ASOC_PWR_ctrl_asoc_cpu_sticky_rst    0x00000008

#define INTF_REGION_VALID                0x0000
#define INTF_REGION_START                0x0004
#define INTF_REGION_END                  0x0008
#define INTF_REGION_OFFSET               0x000C

#define USB2_CONFIG_STICKY_RESET0_ADDRESS  SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_perifStickyResetN)
#define USB2_CONFIG_SYNC_RESET0_ADDRESS    SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_perifReset)
#define USB2_CONFIG_STICKY_RESET_PHY0      BIT(0)
#define USB2_CONFIG_STICKY_RESET_CORE0     BIT(1)
#define USB2_CONFIG_STICKY_RESET_MAHB0     BIT(2)
#define USB2_CONFIG_STICKY_RESET_PHY1      BIT(3)
#define USB2_CONFIG_STICKY_RESET_CORE1     BIT(4)
#define USB2_CONFIG_STICKY_RESET_MAHB1     BIT(5)
#define USB2_CONFIG_SYNC_RESET0            BIT(4)
#define USB2_CONFIG_SYNC_RESET1            BIT(8)

#define USB2_CONFIG_CORE_CLOCK0_ADDRESS    SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_clkEnable)
#define USB2_CONFIG_SRAM_POWER0_ADDRESS    SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_SRAM_PWR_USB2)
#define USB2_CONFIG_SRAM_POWER1_ADDRESS    SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_SRAM_PWR_USB2_1)
#define USB2_CONFIG_CORE_CLOCK0            BIT(0)
#define USB2_CONFIG_CORE_CLOCK1            BIT(6)
#define USB2_CONFIG_PHY_REF_CLOCK0         BIT(8)
#define USB2_CONFIG_PHY_REF_CLOCK1         BIT(9)

#define USB_PHY_CTRL_REG                   0x04
#define USB_PHY_DPDM_PD_LSB                27
#define USB_PHY_DPDM_PD_WIDTH              2
#define USB_PHY_IDDIG_LSB                  29

#define MCS_SEC_REG_PPC_AP_0_OFFSET    0x04UL
#define MCS_SEC_REG_PPC_NS_0_OFFSET    0x08UL
#define MCS_SEC_REG_PPC_AP_1_OFFSET    0x0CUL
#define MCS_SEC_REG_PPC_NS_1_OFFSET    0x10UL
#define MCS_SEC_REG_PPC_AP_2_OFFSET    0x14UL
#define MCS_SEC_REG_PPC_NS_2_OFFSET    0x18UL
#define MCS_SEC_REG_PPC_INT_EN_OFFSET  0x1CUL
#define MCS_SEC_REG_PPC_INT_CLR_OFFSET 0x20UL

#define PPC_INT_EN_REG        (MCU_SECCTRL_S_BASE_ADDRESS + MCS_SEC_REG_PPC_INT_EN_OFFSET)
#define PPC_INT_CLR_REG       (MCU_SECCTRL_S_BASE_ADDRESS + MCS_SEC_REG_PPC_INT_CLR_OFFSET)
#define PPC_INT_STAT_REG      (MCU_SECCTRL_S_BASE_ADDRESS + MCS_SEC_REG_PPC_INT_STAT_OFFSET)

#define PPC_INT_EN_V          (*(volatile unsigned int*)(PPC_INT_EN_REG))
#define PPC_INT_CLR_V         (*(volatile unsigned int*)(PPC_INT_CLR_REG))
#define PPC_INT_STAT_V        (*(volatile unsigned int*)(PPC_INT_STAT_REG))

#define SOC_PROTOR_SECUREEMMC_SEAXI_OFFSET 0x1224

#ifdef CONFIG_SECLIB
#define MAX_MAILBOX_DATA_LEN    8
#define MAX_MAILBOX_PARAM_NUM   (MAX_MAILBOX_DATA_LEN - 1)

typedef union {
    unsigned int cmd_val;
    struct {
        unsigned int cmd_id         :8;
        unsigned int cmd_catgory    :8;
        unsigned int ns             :8;
        unsigned int sender_id      :8;
    };
} cmd_t;

typedef struct mailbox_command {
    cmd_t command;
    unsigned int param[MAX_MAILBOX_PARAM_NUM];
    int param_num;
} mailbox_command_t;

typedef struct mailbox_rsp {
    unsigned int cmd_ret;
    unsigned int cmd_status[7];
} mailbox_rsp_t;

void mailbox_host_tx_init(unsigned int ns);
void mailbox_host_set_tx_mode(unsigned int mode);
int mbox_lock(void);
int mailbox_h2s_send_command(mailbox_command_t cmd);
void mbox_unlock(void);

static psa_status_t seclib_send_command(mailbox_command_t cmd, mailbox_rsp_t *rsp)
{
    psa_status_t status = PSA_ERROR_COMMUNICATION_FAILURE;

    mailbox_host_tx_init(cmd.command.ns);
    mailbox_host_set_tx_mode(0);

    if (mbox_lock()) {
        LOG_INF("fail to lock mailbox");
        goto exit;
    }

    if (mailbox_h2s_send_command(cmd)) {
        LOG_INF("fail to send command 0x%x", cmd.command.cmd_val);
        goto unlock;
    }

    status = PSA_SUCCESS;
    LOG_DBG("send command successfully");

unlock:
    mbox_unlock();

exit:
    return status;
}

#define SP_PI_ENTER_WFI   0x01000101

/**
 * @brief Send WFI command to secure processor via mailbox.
 * @return 0 on success, negative error code on failure.
 */
int32_t seclib_enter_wfi_sm(void)
{
    mailbox_command_t cmd = {0, };
    mailbox_rsp_t rsp;

    cmd.command.cmd_val = SP_PI_ENTER_WFI;
    LOG_DBG("seclib_enter_wfi_sm");
    return (int32_t)seclib_send_command(cmd, &rsp);
}

extern psa_status_t seclib_security_separation_done(void);

int32_t jtag_open(void)
{
    return seclib_security_separation_done();
}
#endif

#ifdef CONFIG_ARM_TRUSTZONE_M
typedef enum {
    SEC_SECURE = 0,
    SEC_NONSECURE = 1
} sec_state_t;

/**
 * @brief SAU memory region configuration structure definition
 */
typedef struct {
    unsigned int base_addr;
    unsigned int end_addr;
    int enable;
    int nsc;
} sau_mem_cfg_t;

/**
 * @brief Peripheral PPC device configuration structure definition
 */
struct ppc_dev_cfg_t {
    uint32_t const sec_ctrl_base;  /*!< SPCTRL base address */
    uint32_t const priv_ctrl_base; /*!< NSPCTRL base address */
};

/**
 * @brief Peripheral PPC configuration structure definition
 */
typedef struct {
    const char *name;
    struct ppc_dev_cfg_t  *dev;
    uint32_t  ppc_bit;
    uint32_t  ns_en;  /* enable non secure */
    uint32_t  priv_only;  /* enable privilege only */
} ppc_perip_cfg;

static struct ppc_dev_cfg_t mcu_ppc0_cfg = {
    .sec_ctrl_base = MCU_SECCTRL_S_BASE_ADDRESS + MCS_SEC_REG_PPC_NS_0_OFFSET,
    .priv_ctrl_base = MCU_SECCTRL_S_BASE_ADDRESS + MCS_SEC_REG_PPC_AP_0_OFFSET,
};

static struct ppc_dev_cfg_t mcu_ppc1_cfg = {
    .sec_ctrl_base = MCU_SECCTRL_S_BASE_ADDRESS + MCS_SEC_REG_PPC_NS_1_OFFSET,
    .priv_ctrl_base = MCU_SECCTRL_S_BASE_ADDRESS + MCS_SEC_REG_PPC_AP_1_OFFSET,
};

static struct ppc_dev_cfg_t mcu_ppc2_cfg = {
    .sec_ctrl_base = MCU_SECCTRL_S_BASE_ADDRESS + MCS_SEC_REG_PPC_NS_2_OFFSET,
    .priv_ctrl_base = MCU_SECCTRL_S_BASE_ADDRESS + MCS_SEC_REG_PPC_AP_2_OFFSET,
};

#define XSPI_XIP_BASE_ADDRESS                0x28000000
#define XSPI_XIP_END_ADDRESS                 0x2fffffff
#define MEMMAP_MCU_SDMA_NS_BASE_ADDRESS      0x40000000
#define MEMMAP_MCU_MAIN_GPV_NS_END_ADDRESS   0x4002FFFF
#define MEMMAP_MCU_TIMER0_NS_BASE_ADDRESS    0x48000000
#define MEMMAP_MCU_CAN1_NS_END_ADDRESS       0x48061FFF

/**
 * @brief Configure Non-secure SAU Regions
 *
*/
static sau_mem_cfg_t sau_region_cfgs[] = {
    /* SAU0 0x40000000 - 0x4002FFFF */
    {MEMMAP_MCU_SDMA_NS_BASE_ADDRESS, MEMMAP_MCU_MAIN_GPV_NS_END_ADDRESS, true, 0 /*nsc*/ },
    /* SAU1 0x48000000 - 0x48061FFF */
    {MEMMAP_MCU_TIMER0_NS_BASE_ADDRESS, MEMMAP_MCU_CAN1_NS_END_ADDRESS, true, 0 /*nsc*/ },
    /* SAU2 0x28000000 - 0x2FFFFFFF */
    {XSPI_XIP_BASE_ADDRESS, XSPI_XIP_END_ADDRESS, true, 0 /*nsc*/ },
};

static ppc_perip_cfg perif_cfgs[] = {
/*      name                    dev         ppc_bit ns_en
*/
/* 0*/  {"MCU_WD0",             &mcu_ppc0_cfg,  0,  SEC_NONSECURE, 0},
/* 1*/  {"MCU_WD1",             &mcu_ppc0_cfg,  1,  SEC_NONSECURE, 0},
/* 2*/  {"MCU_WD2",             &mcu_ppc0_cfg,  2,  SEC_NONSECURE, 0},
/* 3*/  {"MCU_TIMER0",          &mcu_ppc0_cfg,  3,  SEC_NONSECURE, 0},
/* 4*/  {"MCU_TIMER1",          &mcu_ppc0_cfg,  4,  SEC_NONSECURE, 0},
/* 5*/  {"MCU_TIMER2",          &mcu_ppc0_cfg,  5,  SEC_NONSECURE, 0},
/* 6*/  {"MCU_TIMER3",          &mcu_ppc0_cfg,  6,  SEC_NONSECURE, 0},
/* 7*/  {"MCU_TIMER4",          &mcu_ppc0_cfg,  7,  SEC_NONSECURE, 0},
/* 8*/  {"MCU_SECCTRL",         &mcu_ppc0_cfg,  8,  SEC_SECURE, 0},
/* 9*/  {"MCU_SYSCTRL",         &mcu_ppc0_cfg,  9,  SEC_SECURE, 0},
/*10*/  {"MCU_FC",              &mcu_ppc0_cfg,  10, SEC_SECURE, 0},
/*11*/  {"MCU_LCS",             &mcu_ppc0_cfg,  11, SEC_SECURE, 0},
/*12*/  {"MCU_PPU",             &mcu_ppc0_cfg,  12, SEC_SECURE, 0},

/*13*/  {"MCU_SPI_S",           &mcu_ppc0_cfg,  14, SEC_NONSECURE, 0},

/*14*/  {"MCU_I2C0",            &mcu_ppc0_cfg,  16, SEC_NONSECURE, 0},
/*15*/  {"MCU_I2C1",            &mcu_ppc0_cfg,  17, SEC_NONSECURE, 0},
/*16*/  {"MCU_SPI",             &mcu_ppc0_cfg,  18, SEC_NONSECURE, 0},
/*17*/  {"MCU_UART0",           &mcu_ppc0_cfg,  19, SEC_NONSECURE, 0},
/*18*/  {"MCU_UART1",           &mcu_ppc0_cfg,  20, SEC_NONSECURE, 0},
/*19*/  {"MCU_UART2",           &mcu_ppc0_cfg,  21, SEC_NONSECURE, 0},
/*20*/  {"MCU_UART3",           &mcu_ppc0_cfg,  22, SEC_NONSECURE, 0},
/*21*/  {"MCU_I3C",             &mcu_ppc0_cfg,  23, SEC_NONSECURE, 0},
/*22*/  {"MCU_GPIO0",           &mcu_ppc0_cfg,  24, SEC_NONSECURE, 0},
/*23*/  {"MCU_GPIO1",           &mcu_ppc0_cfg,  25, SEC_NONSECURE, 0},
/*24*/  {"MCU_GPIO2",           &mcu_ppc0_cfg,  26, SEC_NONSECURE, 0},
/*25*/  {"MCU_GPIO3",           &mcu_ppc0_cfg,  27, SEC_NONSECURE, 0},
/*26*/  {"MCU_PDM",             &mcu_ppc0_cfg,  28, SEC_SECURE, 0},
/*27*/  {"MCU_SPWM",            &mcu_ppc0_cfg,  29, SEC_NONSECURE, 0},
/*28*/  {"MCU_ADC",             &mcu_ppc0_cfg,  30, SEC_NONSECURE, 0},
/*29*/  {"MCU_XSPI_CTRL",       &mcu_ppc0_cfg,  31, SEC_NONSECURE, 0},
/*30*/  {"MCU_XSPI_PHY",        &mcu_ppc0_cfg,  31, SEC_NONSECURE, 0},

/*31*/  {"MCU_SDMA",            &mcu_ppc1_cfg,  0,  SEC_SECURE, 0},
/*32*/  {"MCU_PDMA",            &mcu_ppc1_cfg,  1,  SEC_SECURE, 0},
/*33*/  {"MCU_OTF_CACHE",       &mcu_ppc1_cfg,  2,  SEC_SECURE, 0},
/*34*/  {"MCU_APP_CRYPTO",      &mcu_ppc1_cfg,  3,  SEC_SECURE, 0},
/*35*/  {"MCU_APP_CRYPTO_RKEK", &mcu_ppc1_cfg,  3,  SEC_SECURE, 0},
/*36*/  {"MCU_TRNG",            &mcu_ppc1_cfg,  4,  SEC_SECURE, 0},
/*37*/  {"MCU_PVT",             &mcu_ppc1_cfg,  5,  SEC_NONSECURE, 0},
/*38*/  {"MCU_DSENSE",          &mcu_ppc1_cfg,  6,  SEC_SECURE, 0},
/*39*/  {"MCU_CAN0",            &mcu_ppc1_cfg,  7,  SEC_NONSECURE, 0},
/*40*/  {"MCU_CAN1",            &mcu_ppc1_cfg,  8,  SEC_NONSECURE, 0},

/*41*/  {"MCU_SYSCOUNT_CTRL",   &mcu_ppc1_cfg,  16,  SEC_SECURE, 0},
/*42*/  {"MCU_SYSCOUNT_FRM",    &mcu_ppc1_cfg,  17,  SEC_SECURE, 0},
/*43*/  {"MCU_TIMER_SLOWCLK",   &mcu_ppc1_cfg,  18,  SEC_SECURE, 0},
/*44*/  {"MCU_WD_SLOWCLK",      &mcu_ppc1_cfg,  19,  SEC_SECURE, 0},
/*45*/  {"MCU_GBL_SEC",         &mcu_ppc1_cfg,  20,  SEC_SECURE, 0},
/*46*/  {"MCU_GBL",             &mcu_ppc1_cfg,  21,  SEC_NONSECURE, 0},

/*47*/  {"MCU_MAIN_GPV",        &mcu_ppc2_cfg,  0,  SEC_SECURE, 0},
/*48*/  {"MCU_OTF_CRYPTO",      &mcu_ppc2_cfg,  1,  SEC_SECURE, 0},
/*49*/  {"MCU_SPROT_OTP",       &mcu_ppc2_cfg,  2,  SEC_SECURE, 0},
/*50*/  {"MCU_SPROT_MBOX",      &mcu_ppc2_cfg,  3,  SEC_SECURE, 0},
};
#endif

struct sysmgr_mapping {
    bool is_mcu2soc;
    uint32_t slot;
    uint32_t base;
    uint32_t src_start;
    uint32_t src_end;
    uint32_t dst_start;
    const char *description;
};

struct sysmgr_mapping sysmgr_map_1[] = {
    /* At first map ASOC reg region before mapping SOC to MCU */
    {true, 0, 0x5802004C, 0xD0000000, 0xE0000000-1, 0xF0000000, "ASOC REG"},
    {true, 1, 0x5802004C, 0xB0000000, 0xC0000000-1, 0x00000000, "ASOC DDR"},
};

struct sysmgr_mapping sysmgr_map_2[] = {
    {false, 0, 0xD7E2012C, 0xE0000000, 0xE0100000-1, 0x10000000, "ITCM"},
    {false, 1, 0xD7E2012C, 0xE1000000, 0xE1100000-1, 0x30000000, "DTCM"},
    {false, 2, 0xD7E2012C, 0xE2000000, 0xE3000000-1, 0x38000000, "XSPI"},
    {false, 3, 0xD7E2012C, 0xE3000000, 0xE3100000-1, 0x50000000, "MCU Peripheral0"},
    {false, 4, 0xD7E2012C, 0xE4000000, 0xE4100000-1, 0x58000000, "MCU Peripheral1"},
};

// minimum 1MB
static int map_region(uint32_t base, uint32_t slot, uint32_t src_start, uint32_t src_end, uint32_t dst_start)
{
    if (slot >= 8) {
        LOG_ERR("Invalid slot number %d", slot);
        return -1;
    }

    if (src_end  <= src_start) {
        LOG_ERR("Invalid, start:0x%08x >= end:0x%08x", src_start, src_end);
        return -1;
    }

    src_start >>= 20;
    src_end   >>= 20;
    dst_start >>= 20;

    base += slot * 0x10;

    sys_write32(src_start, base + INTF_REGION_START);
    sys_write32(src_end, base + INTF_REGION_END);
    sys_write32((0x1000 + dst_start - src_start) & 0xfff, base + INTF_REGION_OFFSET);
    sys_write32(1, base + INTF_REGION_VALID);
    return 0;
}

void acpu_power_off(bool off)
{
	uint32_t reg_val;

	reg_val = sys_read32(MCU_GBL_SEC_S_BASE_ADDRESS + RA_mcu_gbl_cfg_sec_asoc_pwr_ctrl);
	if (off) {
		reg_val |= ASOC_PWR_ctrl_mcu2asoc_iso_en;
		reg_val |= ASOC_PWR_ctrl_asoc2mcu_iso_en;
		reg_val |= ASOC_PWR_ctrl_asoc_cpu_sticky_rst;
		reg_val |= ASOC_PWR_ctrl_asoc1_cpu_sticky_rst;
		reg_val |= ASOC_PWR_ctrl_asoc_sticky_rst;
		reg_val |= ASOC_PWR_ctrl_asoc1_sticky_rst;
	} else {
		reg_val &= ~ASOC_PWR_ctrl_mcu2asoc_iso_en;
		reg_val &= ~ASOC_PWR_ctrl_asoc2mcu_iso_en;
		reg_val &= ~ASOC_PWR_ctrl_asoc_cpu_sticky_rst;
		reg_val &= ~ASOC_PWR_ctrl_asoc1_cpu_sticky_rst;
		reg_val &= ~ASOC_PWR_ctrl_asoc_sticky_rst;
		reg_val &= ~ASOC_PWR_ctrl_asoc1_sticky_rst;
	}
	sys_write32(reg_val, MCU_GBL_SEC_S_BASE_ADDRESS + RA_mcu_gbl_cfg_sec_asoc_pwr_ctrl);
}

void setup_soc(void)
{
    uint32_t reg_val;
    int timeout_us = 100000;    //100ms, Empirical

    // release ASOC ISO and sticky reset
    reg_val = sys_read32(MCU_GBL_SEC_S_BASE_ADDRESS + RA_mcu_gbl_cfg_sec_asoc_pwr_ctrl);
    reg_val &= ~ASOC_PWR_ctrl_asoc_sticky_rst;
    reg_val &= ~ASOC_PWR_ctrl_asoc1_sticky_rst;
    reg_val &= ~ASOC_PWR_ctrl_mcu2asoc_iso_en;
    reg_val &= ~ASOC_PWR_ctrl_asoc2mcu_iso_en;
    sys_write32(reg_val, MCU_GBL_SEC_S_BASE_ADDRESS + RA_mcu_gbl_cfg_sec_asoc_pwr_ctrl);

    // Wait for mcu_gbl_cfg_asoc_pwr_strs[asoc_clkrst_rdy]
    while((sys_read32(MCU_GBL_SEC_S_BASE_ADDRESS + RA_mcu_gbl_cfg_sec_asoc_pwr_strs) & ASOC_PWR_strs_asoc_clkrst_rdy) == 0) {
        timeout_us -= 10;
    }

    // release ASOC  ACPU sticky reset
    reg_val &= ~ASOC_PWR_ctrl_asoc_cpu_sticky_rst;
    reg_val &= ~ASOC_PWR_ctrl_asoc1_cpu_sticky_rst;
    sys_write32(reg_val, MCU_GBL_SEC_S_BASE_ADDRESS + RA_mcu_gbl_cfg_sec_asoc_pwr_ctrl);

    for (int i = 0; i < ARRAY_SIZE(sysmgr_map_1); i++) {
        const struct sysmgr_mapping *p = &sysmgr_map_1[i];
        map_region(p->base, p->slot, p->src_start, p->src_end, p->dst_start);
    }

    // set PPC for SoC APB as secure access
    sys_write32(0x1, SOCREG_REGION(ASOC_SOC_REG + RA_SOC_PERIF_PPC0_CTRL0)); // bus fault
    sys_write32(0, SOCREG_REGION(ASOC_SOC_REG + RA_SOC_PERIF_PPC0_CTRL2)); // secure only

    // ATB clk 600/3 = 200Mhz
    sys_write32(0x69, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_atbClk));
    for (int i = 0; i < ARRAY_SIZE(sysmgr_map_2); i++) {
        const struct sysmgr_mapping *p = &sysmgr_map_2[i];
        map_region(p->base, p->slot, p->src_start, p->src_end, p->dst_start);
    }

    // Enable all clocks
    sys_write32(0xFFFFFFFF, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_clkEnable));
    sys_write32(2, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_topStickyResetN)); /* NPU */
}

void release_asoc(uint32_t initvtor)
{
    LOG_DBG("Release ASOC...");
    sys_write32(0x1, 0xd7e31000);
    sys_write32(0x7fe, 0xd7e3000c);
    sys_write32(0x01800001, 0xd7e30018);
    sys_write32(initvtor, 0xd7e30800);
    sys_write32(initvtor, 0xd7e30808);
    sys_write32(0x7ff, 0xd7e3000c);
    sys_write32(0x12, 0x5803001c); /*change uart owner */
}

#if defined(CONFIG_DDR)
void soc_ddr_init(void)
{
	ddr_config_t ddr_config = {};

	DDR_INIT_CONFIG(&ddr_config, CONFIG_DDR_TYPE, false);
	(void)sys_ddr_init(&ddr_config);
}
#endif

static inline void busy_loop(void)
{
	for (int i = 0; i < 1000; i++)
		__asm volatile ("nop");
}

#if DT_NODE_HAS_STATUS(DT_NODELABEL(sdhci1), okay) || DT_NODE_HAS_STATUS(DT_NODELABEL(sdhci2), okay)
static void enable_sd(void)
{
	uint32_t value;
	uint32_t mask = 0;

#if DT_NODE_HAS_STATUS(DT_NODELABEL(sdhci1), okay)
	sys_write32(0X000002F3, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_sd0Clk));
	mask |= BIT(2);
#endif
#if DT_NODE_HAS_STATUS(DT_NODELABEL(sdhci2), okay)
	sys_write32(0X00000273, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_sd1Clk));
	mask |= BIT(7);
#endif

	value = sys_read32(SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_perifReset));
	value |= mask;
	sys_write32(value, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_perifReset));
	busy_loop();
	value &= ~mask;
	sys_write32(value, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_perifReset));

#if DT_NODE_HAS_STATUS(DT_NODELABEL(sdhci2), okay)
	value = sys_read32(SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_chipCntl));
	value |= 0x30;
	sys_write32(value, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_chipCntl));
#endif
}
#endif

#if DT_NODE_HAS_STATUS(DT_NODELABEL(mac0), okay) || DT_NODE_HAS_STATUS(DT_NODELABEL(mac1), okay)
static void enable_ethernet(void)
{
	uint32_t value;

	/* Set SYSPLL1 to 1GHz */
	sys_write32(0x002, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_ClkSwitch)); /* bypass */
	sys_write32(0x012, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_sysPll_1));
	sys_write32(0x013, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_sysPll_1));
	sys_write32(0x000, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_sysPll_1 + 0x08));
	sys_write32(0x027, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_sysPll_1 + 0x0c));
	sys_write32(0x000, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_sysPll_1 + 0x10));
	sys_write32(0x000, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_sysPll_1 + 0x04));
	sys_write32(0x01b, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_sysPll_1));
	sys_write32(0x001, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_sysPll_1 + 0x14));
	sys_write32(0x004, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_sysPll_1 + 0x18));
	busy_loop();
	sys_write32(0x01a, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_sysPll_1));
	busy_loop();
	sys_write32(0x018, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_sysPll_1));
	busy_loop();
	sys_write32(0x000, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_ClkSwitch));

#if DT_NODE_HAS_STATUS(DT_NODELABEL(mac0), okay)
	/* GE0 at 250 MHz */
	sys_write32(0x136, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_gethRgmiiClk));
	sys_write32(0x137, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_gethRgmiiClk));
#endif
#if DT_NODE_HAS_STATUS(DT_NODELABEL(mac1), okay)
	/* GE1 at 250 MHz */
	sys_write32(0x136, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_gethRgmii1Clk));
	sys_write32(0x137, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_gethRgmii1Clk));
#endif

	/* MDIO-MUX */
	value = sys_read32(SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_PERIF +
					 RA_PERIF_TW_PORT_CTRL));
	value |= BIT(4);
	sys_write32(value, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_PERIF +
					 RA_PERIF_TW_PORT_CTRL));
}
#endif /* mac0 || mac1 */

#if DT_NODE_HAS_STATUS(DT_NODELABEL(usb0), okay) || DT_NODE_HAS_STATUS(DT_NODELABEL(usb1), okay)
static void enable_usb_device_mode(uint32_t phy_base)
{
	uint32_t val;

	/* Enable device mode */
	val  = sys_read32(phy_base + USB_PHY_CTRL_REG);
	val &= ~(3 << USB_PHY_DPDM_PD_LSB); /* DP/DM pulldown disabled */
	val |= BIT(USB_PHY_IDDIG_LSB); /* IDDIG = 1 */
	sys_write32(val, phy_base + USB_PHY_CTRL_REG);
}

static void enable_usb(void)
{
	uint32_t val;

	/* Clock enable */
	val = sys_read32(USB2_CONFIG_CORE_CLOCK0_ADDRESS);
#if DT_NODE_HAS_STATUS(DT_NODELABEL(usb0), okay)
	val |= USB2_CONFIG_CORE_CLOCK0;
	val |= USB2_CONFIG_PHY_REF_CLOCK0;
#endif
#if DT_NODE_HAS_STATUS(DT_NODELABEL(usb1), okay)
	val |= USB2_CONFIG_CORE_CLOCK1;
	val |= USB2_CONFIG_PHY_REF_CLOCK1;
#endif
	sys_write32(val, USB2_CONFIG_CORE_CLOCK0_ADDRESS);

#if DT_NODE_HAS_STATUS(DT_NODELABEL(usb0), okay)
	sys_write32(0, USB2_CONFIG_SRAM_POWER0_ADDRESS); /* SRAM_ON */
#endif
#if DT_NODE_HAS_STATUS(DT_NODELABEL(usb1), okay)
	sys_write32(0, USB2_CONFIG_SRAM_POWER1_ADDRESS); /* SRAM_ON */
#endif

	/* PHY reset */
	/* Assert PHY sticky reset */
	val = sys_read32(USB2_CONFIG_STICKY_RESET0_ADDRESS);
#if DT_NODE_HAS_STATUS(DT_NODELABEL(usb0), okay)
	val &= ~USB2_CONFIG_STICKY_RESET_PHY0;
#endif
#if DT_NODE_HAS_STATUS(DT_NODELABEL(usb1), okay)
	val &= ~USB2_CONFIG_STICKY_RESET_PHY1;
#endif
	sys_write32(val, USB2_CONFIG_STICKY_RESET0_ADDRESS);

	busy_loop();

	/* Deassert PHY sticky reset */
#if DT_NODE_HAS_STATUS(DT_NODELABEL(usb0), okay)
	val |= USB2_CONFIG_STICKY_RESET_PHY0;
#endif
#if DT_NODE_HAS_STATUS(DT_NODELABEL(usb1), okay)
	val |= USB2_CONFIG_STICKY_RESET_PHY1;
#endif
	sys_write32(val, USB2_CONFIG_STICKY_RESET0_ADDRESS);

	/* Assert sync reset */
	val = sys_read32(USB2_CONFIG_SYNC_RESET0_ADDRESS);
#if DT_NODE_HAS_STATUS(DT_NODELABEL(usb0), okay)
	val |= USB2_CONFIG_SYNC_RESET0;
#endif
#if DT_NODE_HAS_STATUS(DT_NODELABEL(usb1), okay)
	val |= USB2_CONFIG_SYNC_RESET1;
#endif
	sys_write32(val, USB2_CONFIG_SYNC_RESET0_ADDRESS);

	/* Assert sticky resets */
	val = sys_read32(USB2_CONFIG_STICKY_RESET0_ADDRESS);
#if DT_NODE_HAS_STATUS(DT_NODELABEL(usb0), okay)
	val &= ~USB2_CONFIG_STICKY_RESET_CORE0;
	val &= ~USB2_CONFIG_STICKY_RESET_MAHB0;
#endif
#if DT_NODE_HAS_STATUS(DT_NODELABEL(usb1), okay)
	val &= ~USB2_CONFIG_STICKY_RESET_CORE1;
	val &= ~USB2_CONFIG_STICKY_RESET_MAHB1;
#endif
	sys_write32(val, USB2_CONFIG_STICKY_RESET0_ADDRESS);

	busy_loop();

	/* Release sync reset */
	val = sys_read32(USB2_CONFIG_SYNC_RESET0_ADDRESS);
#if DT_NODE_HAS_STATUS(DT_NODELABEL(usb0), okay)
	val &= ~USB2_CONFIG_SYNC_RESET0;
#endif
#if DT_NODE_HAS_STATUS(DT_NODELABEL(usb1), okay)
	val &= ~USB2_CONFIG_SYNC_RESET1;
#endif
	sys_write32(val, USB2_CONFIG_SYNC_RESET0_ADDRESS);

	/* Release sticky resets */
	val = sys_read32(USB2_CONFIG_STICKY_RESET0_ADDRESS);
#if DT_NODE_HAS_STATUS(DT_NODELABEL(usb0), okay)
	val |= USB2_CONFIG_STICKY_RESET_CORE0;
	val |= USB2_CONFIG_STICKY_RESET_MAHB0;
#endif
#if DT_NODE_HAS_STATUS(DT_NODELABEL(usb1), okay)
	val |= USB2_CONFIG_STICKY_RESET_CORE1;
	val |= USB2_CONFIG_STICKY_RESET_MAHB1;
#endif
	sys_write32(val, USB2_CONFIG_STICKY_RESET0_ADDRESS);

#if DT_NODE_HAS_STATUS(DT_NODELABEL(usb0), okay)
	enable_usb_device_mode(DT_REG_ADDR(DT_NODELABEL(usb0)) + 0x11000);
#endif
#if DT_NODE_HAS_STATUS(DT_NODELABEL(usb1), okay)
	enable_usb_device_mode(DT_REG_ADDR(DT_NODELABEL(usb1)) + 0x11000);
#endif
}
#endif

#if DT_NODE_HAS_STATUS(DT_NODELABEL(emmc0), okay)
static void reset_emmc(void)
{
	uint32_t value;

	sys_write32(0x00000010, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_sysPll_0) + 0x00); // MCU_PLL_CFG_CTRLA_OFFSET
	sys_write32(0x00000001, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_sysPll_0) + 0x08); // MCU_PLL_CFG_CTRLC_OFFSET
	sys_write32(0x0000001f, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_sysPll_0) + 0x0c); // MCU_PLL_CFG_CTRLD_OFFSET
	sys_write32(0x00000000, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_sysPll_0) + 0x10); // MCU_PLL_CFG_CTRLE_OFFSET
	sys_write32(0x00000001, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_sysPll_0) + 0x14); // MCU_PLL_CFG_CTRLF_OFFSET
	sys_write32(0x00000003, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_sysPll_0) + 0x18); // MCU_PLL_CFG_CTRLG_OFFSET
	sys_write32(0x00000229, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_cfgClk));
	sys_write32(0x00000129, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_emmcClk));

	value = sys_read32(SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_perifReset));
	value |= BIT(5);
	sys_write32(value, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_perifReset));
	busy_loop();
	value &= ~BIT(5);
	sys_write32(value, SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_perifReset));
}
#endif

#ifdef CONFIG_ARM_TRUSTZONE_M
#define MCS_SEC_REG_MSC_CFG_NS 0x3C

/**
 * @brief Initialize PPC for a peripheral
 *
 * @param target   Peripheral target index
 * @param ns_en    Non-secure enable flag
 * @param priv_only Privilege only flag
 * @return int     0 on success, -1 on failure
 */
static int ppc_init(uint32_t target, uint32_t ns_en, uint32_t priv_only)
{
	ppc_perip_cfg *p;
	uint32_t bit_mask;
	struct ppc_dev_cfg_t *dev;
	uint32_t value;

	if (target >= ARRAY_SIZE(perif_cfgs)) {
		return -1;
	}
	p = &perif_cfgs[target];
	bit_mask = 1 << p->ppc_bit;
	dev = p->dev;

	value = sys_read32(dev->sec_ctrl_base);
	if (ns_en)
		value |= bit_mask;
	else
		value &= ~bit_mask;
	sys_write32(value, dev->sec_ctrl_base);

	value = sys_read32(dev->priv_ctrl_base);
	if (priv_only)
		value &= ~bit_mask;
	else
		value |= bit_mask;
	sys_write32(value, dev->priv_ctrl_base);

	return 0;
}

#define SAU_NUM 8

/**
 * @brief Initialize SAU
 *
 * @details This function initializes the Security Attribution Unit (SAU)
 *          by disabling all regions and enabling the SAU.
 */
void sau_init(void)
{
	int i;

	for (i = 0; i < SAU_NUM; i++) {
		SAU->RNR = i;
		SAU->RLAR = 0;
	}
	SAU->CTRL = 1;
}

/**
 * @brief Configure a SAU region
 *
 * @param region    SAU region number
 * @param base_addr Base address of the region
 * @param end_addr  End address of the region
 * @param enable    Enable or disable the region (1 to enable, 0 to disable)
 * @param nsc       Non-secure callable attribute (1 for NSC, 0 for non-NSC)
 * @return int      0 on success, -1 on failure
 */
int sau_cfg(int region, unsigned int base_addr, unsigned int end_addr, int enable, int nsc)
{
	if (region >= SAU_NUM)
		return -1;

	SAU->RNR = region;
	SAU->RLAR = 0;

	SAU->RBAR = base_addr & SAU_RBAR_BADDR_Msk;
	SAU->RLAR = ((end_addr-1)&(SAU_RLAR_LADDR_Msk)) | (nsc<<SAU_RLAR_NSC_Pos) | enable;

	return 0;
}

void set_secure_attributes(void)
{
	uint32_t i = 0;
	ppc_perip_cfg *p;
	sau_mem_cfg_t *s;
	//int32_t status = 0;

	sys_write32(0, MCU_SECCTRL_S_BASE_ADDRESS + MCS_SEC_REG_PPC_AP_0_OFFSET);
	sys_write32(0, MCU_SECCTRL_S_BASE_ADDRESS + MCS_SEC_REG_PPC_AP_1_OFFSET);
	sys_write32(0, MCU_SECCTRL_S_BASE_ADDRESS + MCS_SEC_REG_PPC_AP_2_OFFSET);
	sys_write32(0, MCU_SECCTRL_S_BASE_ADDRESS + MCS_SEC_REG_PPC_NS_0_OFFSET);
	sys_write32(0, MCU_SECCTRL_S_BASE_ADDRESS + MCS_SEC_REG_PPC_NS_1_OFFSET);
	sys_write32(0, MCU_SECCTRL_S_BASE_ADDRESS + MCS_SEC_REG_PPC_NS_2_OFFSET);
	sys_write32(0xffffffff, MCU_SECCTRL_S_BASE_ADDRESS + MCS_SEC_REG_PPC_INT_EN_OFFSET);
	sys_write32(0xffffffff, MCU_SECCTRL_S_BASE_ADDRESS + MCS_SEC_REG_PPC_INT_CLR_OFFSET);
	sys_write32(0, MCU_SECCTRL_S_BASE_ADDRESS + MCS_SEC_REG_PPC_INT_CLR_OFFSET);

	/* sys_write32(0xffffffff, 0x50004000); */ // enable secure PDMA channels

	for (i = 0; i < ARRAY_SIZE(perif_cfgs); i++) {
		p = &perif_cfgs[i];
		ppc_init(i, p->ns_en, p->priv_only);
	}
	for (i = 0; i < ARRAY_SIZE(sau_region_cfgs); i++) {
		s = &sau_region_cfgs[i];
		sau_cfg(i, s->base_addr, s->end_addr, s->enable, s->nsc);
	}

	/* set all MSC (master security controller) from non-secure to secure mode */
	sys_write32(0, MCU_SECCTRL_S_BASE_ADDRESS + MCS_SEC_REG_MSC_CFG_NS);
	__DSB();
	__ISB();

	asoc_init_clock();

#ifdef CONFIG_SECLIB
	int ret = sec_lib_mcu_security_init();
	ret = mpc_sie_set_region(MPC_ID_XSPI, XSPI_XIP_BASE_ADDRESS, XSPI_XIP_END_ADDRESS+1, SEC_NONSECURE);
	if (ret) {
		LOG_ERR("XSPI MPC SIE set region failed status: %d", ret);
	}
	(void)jtag_open();
#endif
}
#endif

int asoc_setup(void)
{
    setup_soc();
#ifdef CONFIG_ARM_TRUSTZONE_M
    sau_init();
    set_secure_attributes();
#endif
#if DT_NODE_HAS_STATUS(DT_NODELABEL(mac0), okay) || DT_NODE_HAS_STATUS(DT_NODELABEL(mac1), okay)
    enable_ethernet();
#endif
#if DT_NODE_HAS_STATUS(DT_NODELABEL(sdhci1), okay) || DT_NODE_HAS_STATUS(DT_NODELABEL(sdhci2), okay)
    enable_sd();
#endif
#if DT_NODE_HAS_STATUS(DT_NODELABEL(emmc0), okay)
    reset_emmc();
#endif
#if defined(CONFIG_DDR)
    soc_ddr_init();
#endif
#if DT_NODE_HAS_STATUS(DT_NODELABEL(usb0), okay) || DT_NODE_HAS_STATUS(DT_NODELABEL(usb1), okay)
    enable_usb();
#endif

    return 0;
}
