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
#include <soc.h>
#include <asoc.h>
#include <pm.h>

#define PPU_PWPR 0x00
#define PPU_PWPR_DEF_PWR_POLICY_LSB 0
#define PPU_PWPR_DEF_PWR_POLICY_NBITS 4
#define PPU_PWPR_DEF_PWR_DYN_EN_LSB 8
#define PPU_PWPR_DEF_PWR_DYN_EN_NBITS 1

#define PCSM_PWR_CTRL (MCU_GBL_SEC_S_BASE_ADDRESS + 0x500)
#define PCSM_PWR_WAKE (MCU_GBL_SEC_S_BASE_ADDRESS + 0x504)

#define PCSM_CTRL_SLEEP_DIS_Msk  BIT(1)
#define PCSM_CTRL_DSLEEP_DIS_Msk BIT(2)
#define MCU_GBL_CFG_SEC_PWR_CTRL_WAKE_MASK__EVENT_MASK_POS 0
#define MCU_GBL_CFG_SEC_PWR_CTRL_WAKE_MASK__EVENT_POL_POS 16

#define CPU_WRP_PLL_REG_CTRLA_OFFSET               0x00002000UL
#define CPU_WRP_CPU_REG_CPUCLKDIVSEL__DSU_POS      8

/* Configure peripheral and clock registers using a table-driven approach */
typedef struct {
    uint32_t addr;
    uint32_t val;
    uint32_t restore_val;
} reg_write_t;

/**
 * \brief SoC power-control register table.
 *
 * \details This table contains a sequence of register addresses and values
 * used to transition the SoC into a low-power / power-off configuration
 * and to restore it back to the previous state.
 */
static reg_write_t soc_pwr_cfg[] = {
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_npu_pwr_ctrl), 0x2},   /* ##LPDISPLAY## 2. NPU OFF: D7E10158=3 D7E10158=2 */
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_gfx3D_pwr_ctrl), 0x2},   /* ##LPDISPLAY## 2. NPU OFF: D7E10158=3 D7E10158=2 */
    // {0xD7E30084, 0x0},   /* ##LPDISPLAY## 4. CPU1 OFF, isolated */
    // {0xD7E30080, 0x0},   /* ##LPDISPLAY## 5. CPU0 OFF, isolated */
    {SOCREG_REGION(ASOC_ACPU_REG + CPU_WRP_PLL_REG_CTRLA_OFFSET), 0x1},   /* ##LPDISPLAY## 6. CPU PLL OFF */
    {SOCREG_REGION(ASOC_MCTRLSS_REG + CPU_WRP_CPU_REG_CPUCLKDIVSEL__DSU_POS), 0x1},   /* ##LPDISPLAY## 6. CPU PLL OFF */
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_sysPll_1), 0x1},   /* ##LPDISPLAY## 8. SYSPLL1 OFF */
    {0xD7E10224, 0x1},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_clkEnable), 0x400}, /* ##LPDISPLAY## 9. PERIF Clocks OFF */
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_apbCoreClk), 0x228}, /* ##LPDISPLAY## 10. Gbl_apbCoreClk_ctrl */
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_topStickyResetN), 0x003}, /* ##LPDISPLAY## 12. GPU - NPU */
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_gpuClk), 0x128},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_npuClk), 0x128},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_cpufastRefClk), 0x0a8}, /* ##LPDISPLAY## 14. CPU PLL */
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_avio_dphyrxtxescClk), 0x128}, /* ##LPDISPLAY## 15. Gbl_avio_dphyrxtxescClk_ctrl */
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + BA_Gbl_perifResetStatus_usb0SyncReset), 0x0fc}, /* ##LPDISPLAY## 16. usbSyncReset */
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_aioSysClk), 0x128}, /* ##LPDISPLAY## 17. Gbl_aioSysClk_ctrl */
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_cpufastRefClk), 0x0A8},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_memfastRefClk), 0x0A8},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_perifSysClk), 0x128},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_apbCoreClk), 0x228},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_sd0Clk), 0x228},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_atbClk), 0x068},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_emmcClk), 0x128},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_sd0Clk), 0x228},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_sd1Clk), 0x228},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_gethRgmiiClk), 0x128},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_gethRgmii1Clk), 0x128},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_ge0_ptp_refClk), 0x088},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_ge1_ptp_refClk), 0x088},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_gpuClk), 0x128},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_npuClk), 0x128},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_aioSysClk), 0x128},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_avio_lcdc2ScanClk), 0x128},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_avio_ipiClk), 0x128},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_avio_pClk), 0x228},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_avio_dphyrxtxescClk), 0x228},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_avioFpllClk), 0x128},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_avio_rx_scanbyteClk), 0x128},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_avio_rx_scantestClk), 0x228},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_usb2TestClk), 0x2A8},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_usb2TestClk480mGroup0), 0x2A8},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_usb2TestClk480mGroup1), 0x2A8},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_usb2TestClk480mGroup2), 0x2A8},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_usb2TestClk100mGroup0), 0x2A8},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_usb2TestClk100mGroup1), 0x2A8},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_usb2TestClk100mGroup2), 0x2A8},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_usb2TestClk100mGroup3), 0x2A8},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_perifTestClk125mGroup0), 0x2A8},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_perifTestClk200mGroup0), 0x2A8},
    {SOCREG_REGION(ASOC_CHIP_CTRL_REG + RA_Gbl_perifTestClk200mGroup1), 0x2A8},
};

/*******************************************************************************
*                               Function Definitions
*******************************************************************************/
/**
 * \brief Store current SoC register values used for power control.
 *
 * \details Iterates the `soc_pwr_cfg[]` table and reads the current value
 * of each register address via `hw_reg_read()`, saving the result into the
 * corresponding `restore_val` field. These saved values can later be
 * restored to bring the SoC back to its prior state.
 */
void asoc_chip_ctrl_store(void)
{
	unsigned int i;

	for (i = 0U; i < sizeof(soc_pwr_cfg)/sizeof(soc_pwr_cfg[0]); ++i) {
		soc_pwr_cfg[i].restore_val = sys_read32(soc_pwr_cfg[i].addr);
	}
}

/**
 * \brief Restore SoC power-control registers from saved values.
 *
 * \details Writes the previously stored `restore_val` for each entry in
 * the `soc_pwr_cfg[]` table back to its register address using
 * `hw_reg_write()`. This function is intended to re-enable or restore
 * register state after a low-power sequence when `asoc_chip_ctrl_store()`
 * was called earlier.
 */
void asoc_chip_ctrl_poweron(void)
{
	unsigned int i;

	for (i = 0U; i < sizeof(soc_pwr_cfg)/sizeof(soc_pwr_cfg[0]); ++i) {
		sys_write32(soc_pwr_cfg[i].restore_val, soc_pwr_cfg[i].addr);
	}
}

/**
 * \brief Apply SoC power-off register configuration.
 *
 * \details Writes the low-power `val` for each entry in `soc_pwr_cfg[]`
 * to the corresponding register address using `hw_reg_write()`. These
 * register writes implement the SoC-level configuration required to
 * transition the chip into a reduced-power or powered-off state.
 */
void asoc_chip_ctrl_poweroff(void)
{
	unsigned int i;

	for (i = 0U; i < sizeof(soc_pwr_cfg)/sizeof(soc_pwr_cfg[0]); ++i) {
		sys_write32(soc_pwr_cfg[i].val, soc_pwr_cfg[i].addr);
	}
}

static inline void busy_loop(void)
{
	for (int i = 0; i < 10000; i++)
		;
}

void asoc_init_clock(void)
{
	sys_write32(0X00000008, SOCREG_REGION(0XF7E10400));
	sys_write32(0X00000012, SOCREG_REGION(0XF7E32000));
	sys_write32(0X00000013, SOCREG_REGION(0XF7E32000));
	sys_write32(0X00000000, SOCREG_REGION(0XF7E32008));
	sys_write32(0X00000032, SOCREG_REGION(0XF7E3200C));
	sys_write32(0X00000000, SOCREG_REGION(0XF7E32010));
	sys_write32(0X00000000, SOCREG_REGION(0XF7E32004));
	sys_write32(0X0000001B, SOCREG_REGION(0XF7E32000));
	sys_write32(0X00000001, SOCREG_REGION(0XF7E32014));
	sys_write32(0X00000002, SOCREG_REGION(0XF7E32018));
	busy_loop();
	sys_write32(0X0000001A, SOCREG_REGION(0XF7E32000));
	busy_loop();
	sys_write32(0X00000018, SOCREG_REGION(0XF7E32000));
	busy_loop();
	sys_write32(0X00000000, SOCREG_REGION(0XF7E10400));

	sys_write32(0X00000001, SOCREG_REGION(0XF7E10400));
	sys_write32(0X00000012, SOCREG_REGION(0XF7E10200));
	sys_write32(0X00000013, SOCREG_REGION(0XF7E10200));
	sys_write32(0X00000000, SOCREG_REGION(0XF7E10208));
	sys_write32(0X00000029, SOCREG_REGION(0XF7E1020C));
	sys_write32(0X00000000, SOCREG_REGION(0XF7E10210));
	sys_write32(0X00000000, SOCREG_REGION(0XF7E10204));
	sys_write32(0X0000001B, SOCREG_REGION(0XF7E10200));
	sys_write32(0X00000002, SOCREG_REGION(0XF7E10214));
	sys_write32(0X00000006, SOCREG_REGION(0XF7E10218));
	busy_loop();
	sys_write32(0X0000001A, SOCREG_REGION(0XF7E10200));
	busy_loop();
	sys_write32(0X00000018, SOCREG_REGION(0XF7E10200));
	busy_loop();
	sys_write32(0X00000000, SOCREG_REGION(0XF7E10400));

	sys_write32(0X00000002, SOCREG_REGION(0XF7E10400));
	sys_write32(0X00000012, SOCREG_REGION(0XF7E10220));
	sys_write32(0X00000013, SOCREG_REGION(0XF7E10220));
	sys_write32(0X00000000, SOCREG_REGION(0XF7E10228));
	sys_write32(0X00000027, SOCREG_REGION(0XF7E1022C));
	sys_write32(0X00000000, SOCREG_REGION(0XF7E10230));
	sys_write32(0X00000000, SOCREG_REGION(0XF7E10224));
	sys_write32(0X0000001B, SOCREG_REGION(0XF7E10220));
	sys_write32(0X00000001, SOCREG_REGION(0XF7E10234));
	sys_write32(0X00000004, SOCREG_REGION(0XF7E10238));
	busy_loop();
	sys_write32(0X0000001A, SOCREG_REGION(0XF7E10220));
	busy_loop();
	sys_write32(0X00000018, SOCREG_REGION(0XF7E10220));
	busy_loop();
	sys_write32(0X00000000, SOCREG_REGION(0XF7E10400));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E10440));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E10440));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E10440));
	sys_write32(0X000002B9, SOCREG_REGION(0XF7E10440));
	sys_write32(0X00000299, SOCREG_REGION(0XF7E10440));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E10444));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E10444));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E10444));
	sys_write32(0X000002B9, SOCREG_REGION(0XF7E10444));
	sys_write32(0X000000B9, SOCREG_REGION(0XF7E10444));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E10448));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E10448));
	sys_write32(0X000002A3, SOCREG_REGION(0XF7E10448));
	sys_write32(0X000002B3, SOCREG_REGION(0XF7E10448));
	sys_write32(0X000001B3, SOCREG_REGION(0XF7E10448));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E1044C));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E1044C));
	sys_write32(0X000002A3, SOCREG_REGION(0XF7E1044C));
	sys_write32(0X000002B3, SOCREG_REGION(0XF7E1044C));
	sys_write32(0X000000B3, SOCREG_REGION(0XF7E1044C));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E10450));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E10450));
	sys_write32(0X000002A3, SOCREG_REGION(0XF7E10450));
	sys_write32(0X000002B3, SOCREG_REGION(0XF7E10450));
	sys_write32(0X000002F3, SOCREG_REGION(0XF7E10450));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E10454));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E10454));
	sys_write32(0X000002A3, SOCREG_REGION(0XF7E10454));
	sys_write32(0X000002B3, SOCREG_REGION(0XF7E10454));
	sys_write32(0X000001B3, SOCREG_REGION(0XF7E10454));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E10458));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E10458));
	sys_write32(0X000002A3, SOCREG_REGION(0XF7E10458));
	sys_write32(0X000002B3, SOCREG_REGION(0XF7E10458));
	sys_write32(0X000001B3, SOCREG_REGION(0XF7E10458));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E1045C));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E1045C));
	sys_write32(0X000002A3, SOCREG_REGION(0XF7E1045C));
	sys_write32(0X000002B3, SOCREG_REGION(0XF7E1045C));
	sys_write32(0X000001B3, SOCREG_REGION(0XF7E1045C));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E10460));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E10460));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E10460));
	sys_write32(0X000002B9, SOCREG_REGION(0XF7E10460));
	sys_write32(0X000000B9, SOCREG_REGION(0XF7E10460));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E10464));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E10464));
	sys_write32(0X000002A3, SOCREG_REGION(0XF7E10464));
	sys_write32(0X000002B3, SOCREG_REGION(0XF7E10464));
	sys_write32(0X000002F3, SOCREG_REGION(0XF7E10464));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E10468));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E10468));
	sys_write32(0X000002A3, SOCREG_REGION(0XF7E10468));
	sys_write32(0X000002B3, SOCREG_REGION(0XF7E10468));
	sys_write32(0X000002F3, SOCREG_REGION(0XF7E10468));
	sys_write32(0X00000272, SOCREG_REGION(0XF7E1046C));
	sys_write32(0X00000273, SOCREG_REGION(0XF7E1046C));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E10470));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E10470));
	sys_write32(0X000002A7, SOCREG_REGION(0XF7E10470));
	sys_write32(0X000002B7, SOCREG_REGION(0XF7E10470));
	sys_write32(0X00000137, SOCREG_REGION(0XF7E10470));
	sys_write32(0X00000136, SOCREG_REGION(0XF7E10474));
	sys_write32(0X00000137, SOCREG_REGION(0XF7E10474));
	sys_write32(0X00000136, SOCREG_REGION(0XF7E10478));
	sys_write32(0X00000137, SOCREG_REGION(0XF7E10478));
	sys_write32(0X00000136, SOCREG_REGION(0XF7E1047C));
	sys_write32(0X00000137, SOCREG_REGION(0XF7E1047C));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E104AC));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E104AC));
	sys_write32(0X000002A1, SOCREG_REGION(0XF7E104AC));
	sys_write32(0X000002A1, SOCREG_REGION(0XF7E104AC));
	sys_write32(0X00000280, SOCREG_REGION(0XF7E104AC)); /* GPU clock disable during resume*/
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E104B0));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E104B0));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E104B0));
	sys_write32(0X000002B9, SOCREG_REGION(0XF7E104B0));
	sys_write32(0X00000299, SOCREG_REGION(0XF7E104B0));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E104B4));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E104B4));
	sys_write32(0X000002A3, SOCREG_REGION(0XF7E104B4));
	sys_write32(0X000002B3, SOCREG_REGION(0XF7E104B4));
	sys_write32(0X000002F3, SOCREG_REGION(0XF7E104B4));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E104B8));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E104B8));
	sys_write32(0X000002A3, SOCREG_REGION(0XF7E104B8));
	sys_write32(0X000002B3, SOCREG_REGION(0XF7E104B8));
	sys_write32(0X000000B3, SOCREG_REGION(0XF7E104B8));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E104BC));
	sys_write32(0X000002A9, SOCREG_REGION(0XF7E104BC));
	sys_write32(0X000002A3, SOCREG_REGION(0XF7E104BC));
	sys_write32(0X000002B3, SOCREG_REGION(0XF7E104BC));
	sys_write32(0X00000133, SOCREG_REGION(0XF7E104BC));
	sys_write32(0X000000B8, SOCREG_REGION(0XF7E104C0));
	sys_write32(0X000000B9, SOCREG_REGION(0XF7E104C0));
	sys_write32(0X000001B2, SOCREG_REGION(0XF7E104C4));
	sys_write32(0X000001B3, SOCREG_REGION(0XF7E104C4));
	sys_write32(0X00000172, SOCREG_REGION(0XF7E104C8));
	sys_write32(0X00000173, SOCREG_REGION(0XF7E104C8));
	sys_write32(0X000000B8, SOCREG_REGION(0XF7E104CC));
	sys_write32(0X000000B9, SOCREG_REGION(0XF7E104CC));
	sys_write32(0X00000172, SOCREG_REGION(0XF7E104D0));
	sys_write32(0X00000173, SOCREG_REGION(0XF7E104D0));
	sys_write32(0X000001B2, SOCREG_REGION(0XF7E104D4));
	sys_write32(0X000001B3, SOCREG_REGION(0XF7E104D4));
	sys_write32(0X00000028, SOCREG_REGION(0XF7E104E0));
	sys_write32(0X00000014, SOCREG_REGION(0XF7E104E4));
	sys_write32(0X00000028, SOCREG_REGION(0XF7E104E8));
	sys_write32(0X00000014, SOCREG_REGION(0XF7E104EC));
}

int ppu_set_power_mode(uint32_t /*power_state_e*/ mode)
{
	uint32_t val;

	val = sys_read32(MCU_PPU_S_BASE_ADDRESS + PPU_PWPR);
	val &= ~0xf;
	val |= mode;
	sys_write32(val, MCU_PPU_S_BASE_ADDRESS + PPU_PWPR);

	return 0;
}

int ppu_set_dynamic_transition(bool enable)
{
	uint32_t val;

	val = sys_read32(MCU_PPU_S_BASE_ADDRESS + PPU_PWPR);
	if (enable) {
		val |= 1 << PPU_PWPR_DEF_PWR_DYN_EN_LSB;
	} else {
		val &= ~(1 << PPU_PWPR_DEF_PWR_DYN_EN_LSB);
	}
	sys_write32(val, MCU_PPU_S_BASE_ADDRESS + PPU_PWPR);

	return 0;
}

int pcsm_set_wakeup(uint32_t mask, uint32_t pol)
{
	/* Set wakeup mask and polarity */
	uint32_t val;

	val = sys_read32(PCSM_PWR_WAKE);
	val |= mask | (pol << MCU_GBL_CFG_SEC_PWR_CTRL_WAKE_MASK__EVENT_POL_POS);
	sys_write32(val, PCSM_PWR_WAKE);

	return 0;
}

int pcsm_get_wakeup_mask(uint32_t *mask)
{
	if (!mask)
		return -EINVAL;

	*mask = sys_read32(PCSM_PWR_WAKE);

	return 0;
}

int pcsm_clear_wakeup_mask(uint32_t mask)
{
	/* Clear specified wakeup mask bits */
	uint32_t val;

	val = sys_read32(PCSM_PWR_WAKE);
	val &= ~mask & ~(mask << MCU_GBL_CFG_SEC_PWR_CTRL_WAKE_MASK__EVENT_POL_POS);
	sys_write32(val, PCSM_PWR_WAKE);

	return 0;
}

/**
 * \brief Configure PCSM CTRL register for a target DS power mode.
 *
 * Sets or clears SLEEP_DIS and DSLEEP_DIS based on the requested
 * deep-sleep target state:
 *
 *   PM_STATE_ON       -> SLEEP_DIS=1, DSLEEP_DIS=1  (no sleep transitions)
 *   PM_STATE_MEM_RET  -> SLEEP_DIS=0, DSLEEP_DIS=0  (sleep + deep-sleep)
 *   PM_STATE_FULL_RET -> SLEEP_DIS=0, DSLEEP_DIS=0  (sleep + deep-sleep)
 *   PM_STATE_STANDBY  -> SLEEP_DIS=0, DSLEEP_DIS=0  (sleep + deep-sleep)
 *
 * \param[in] id PCSM instance id.
 * \param[in] ds_mode Target DS power mode (::power_state_e).
 *
 * \return 0 on success, negative error code on failure.
 */

#define PM_STATE_ON 0
#define PM_STATE_MEM_RET 1
#define PM_STATE_FULL_RET 2
#define PM_STATE_STANDBY 3
int32_t pcsm_ctrl_config_ds_mode(uint32_t /*power_state_e*/ ds_mode)
{
	uint32_t sleep_dis, dsleep_dis;

	switch (ds_mode) {
	case PM_STATE_ON:
		/* No sleep transitions allowed */
		sleep_dis  = 1U;
		dsleep_dis = 1U;
		break;

	case PM_STATE_MEM_RET:
	case PM_STATE_FULL_RET:
	case PM_STATE_STANDBY:
		/* Allow both sleep and deep-sleep */
		sleep_dis  = 0U;
		dsleep_dis = 0U;
		break;

	default:
		return -EINVAL;
	}

	uint32_t ctrl = sys_read32(PCSM_PWR_CTRL);
	if (sleep_dis)
		ctrl |=  PCSM_CTRL_SLEEP_DIS_Msk;
	else
		ctrl &= ~PCSM_CTRL_SLEEP_DIS_Msk;

	if (dsleep_dis)
		ctrl |=  PCSM_CTRL_DSLEEP_DIS_Msk;
	else
		ctrl &= ~PCSM_CTRL_DSLEEP_DIS_Msk;

	sys_write32(ctrl, PCSM_PWR_CTRL);

	return 0;
}
