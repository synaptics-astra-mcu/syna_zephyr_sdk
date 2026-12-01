/*
 * Copyright (c) 2026 Synaptics Incorporated.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef __ASOC_H__
#define __ASOC_H__

#ifdef __cplusplus
extern "C" {
#endif

#define ASOC_CHIP_CTRL_REG                     0xF7E10000
#define ASOC_SOC_REG                           0xF7E20000
#define ASOC_ACPU_REG                          0xF7E30000
#define ASOC_MCTRLSS_REG                       0xF7E50000

#define RA_Gbl_chipCntl                        0x0040
#define RA_Gbl_SRAM_PWR_USB2                   0x0118
#define RA_Gbl_SRAM_PWR_USB2_1                 0x011c
#define RA_Gbl_gfx3D_pwr_ctrl                  0x0150
#define RA_Gbl_npu_pwr_ctrl                    0x0158
#define RA_Gbl_sysPll_0                        0x0200
#define RA_Gbl_sysPll_1                        0x0220
#define RA_Gbl_perifReset                      0x0350
#define BA_Gbl_perifResetStatus_usb0SyncReset  0x035C
#define RA_Gbl_perifStickyResetN               0x0360
#define RA_Gbl_topStickyResetN                 0x0378
#define RA_Gbl_ClkSwitch                       0x0400
#define RA_Gbl_clkEnable                       0x0420
#define RA_Gbl_cpufastRefClk                   0x0440
#define RA_Gbl_memfastRefClk                   0x0444
#define RA_Gbl_cfgClk                          0x0448
#define RA_Gbl_perifSysClk                     0x0450
#define RA_Gbl_apbCoreClk                      0x0454
#define RA_Gbl_atbClk                          0x045C
#define RA_Gbl_hpcClk                          0x0460
#define RA_Gbl_emmcClk                         0x0464
#define RA_Gbl_sd0Clk                          0x0468
#define RA_Gbl_sd1Clk                          0x046C
#define RA_Gbl_gethRgmiiClk                    0x0470
#define RA_Gbl_gethRgmii1Clk                   0x0474
#define RA_Gbl_ge0_ptp_refClk                  0x0478
#define RA_Gbl_ge1_ptp_refClk                  0x047C
#define RA_Gbl_usb2TestClk                     0x0480
#define RA_Gbl_usb2TestClk480mGroup0           0x0484
#define RA_Gbl_usb2TestClk480mGroup1           0x0488
#define RA_Gbl_usb2TestClk480mGroup2           0x048C
#define RA_Gbl_usb2TestClk100mGroup0           0x0490
#define RA_Gbl_usb2TestClk100mGroup1           0x0494
#define RA_Gbl_usb2TestClk100mGroup2           0x0498
#define RA_Gbl_usb2TestClk100mGroup3           0x049C
#define RA_Gbl_perifTestClk125mGroup0          0x04A0
#define RA_Gbl_perifTestClk200mGroup0          0x04A4
#define RA_Gbl_perifTestClk200mGroup1          0x04A8
#define RA_Gbl_gpuClk                          0x04AC
#define RA_Gbl_npuClk                          0x04B0
#define RA_Gbl_avioSysClk                      0x04B4
#define RA_Gbl_aioSysClk                       0x04B8
#define RA_Gbl_avio_lcdc2ScanClk               0x04BC
#define RA_Gbl_avio_ipiClk                     0x04C0
#define RA_Gbl_avio_pClk                       0x04C4
#define RA_Gbl_avio_dphyrxtxescClk             0x04C8
#define RA_Gbl_avioFpllClk                     0x04CC
#define RA_Gbl_avio_rx_scanbyteClk             0x04D0
#define RA_Gbl_avio_rx_scantestClk             0x04D4
#define RA_Gbl_PERIF                           0x0a00

void setup_soc(void);
int asoc_setup(void);
void acpu_power_off(bool off);
void release_asoc(uint32_t initvtor);
void set_secure_attributes(void);

#ifdef __cplusplus
}
#endif

#endif /* __ASOC_H__ */
