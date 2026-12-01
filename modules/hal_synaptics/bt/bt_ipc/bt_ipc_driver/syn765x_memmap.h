/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef _MEMMAP_REGISTERS_H_
#define _MEMMAP_REGISTERS_H_


#include "nexus_syn765x_memmap.h"

#ifdef __cplusplus
extern "C" {
#endif

/*******************************
 * NSC Memory block
 *******************************/

#define MEMMAP_ITCM_NSC_BASE_ADDRESS                                                START_MCU_ITCM_NSC
#define MEMMAP_ITCM_NSC_END_ADDRESS                                                 END_MCU_ITCM_NSC

#define MEMMAP_ROM_NSC_BASE_ADDRESS                                                 START_MCU_ROM_NSC
#define MEMMAP_ROM_NSC_END_ADDRESS                                                  END_MCU_ROM_NSC

#define MEMMAP_RAM_NSC_BASE_ADDRESS                                                 START_MCU_RAM_NSC
#define MEMMAP_RAM_NSC_END_ADDRESS                                                  END_MCU_RAM_NSC

#define MEMMAP_XSPI_XIP_NSC_BASE_ADDRESS                                            START_MCU_XSPIMEM_NSC
#define MEMMAP_XSPI_XIP_NSC_END_ADDRESS                                             END_MCU_XSPIMEM_NSC

/*******************************
 * SC Memory block
 *******************************/

#define MEMMAP_ITCM_SC_BASE_ADDRESS                                                 START_MCU_ITCM_SC
#define MEMMAP_ITCM_SC_END_ADDRESS                                                  END_MCU_ITCM_SC

#define MEMMAP_ROM_SC_BASE_ADDRESS                                                  START_MCU_ROM_SC
#define MEMMAP_ROM_SC_END_ADDRESS                                                   END_MCU_ROM_SC

#define MEMMAP_RAM_SC_BASE_ADDRESS                                                  START_MCU_RAM_SC
#define MEMMAP_RAM_SC_END_ADDRESS                                                   END_MCU_RAM_SC

#define MEMMAP_XSPI_XIP_SC_BASE_ADDRESS                                             START_MCU_XSPIMEM_SC
#define MEMMAP_XSPI_XIP_SC_END_ADDRESS                                              END_MCU_XSPIMEM_SC

// #define MEMMAP_ITCM_NS_BASE_ADDRESS                                                 START_MCU_ITCM_NSC
// #define MEMMAP_ITCM_NS_END_ADDRESS                                                  END_MCU_ITCM_NSC

/*******************************
 * NS Memory block
 *******************************/

#define MEMMAP_DTCM_NS_BASE_ADDRESS                                                 START_MCU_DTCM_NS
#define MEMMAP_DTCM_NS_END_ADDRESS                                                  END_MCU_DTCM_NS

#define MEMMAP_RAM_NS_BASE_ADDRESS                                                  START_MCU_RAM_NS
#define MEMMAP_RAM_NS_END_ADDRESS                                                   END_MCU_RAM_NS

#define MEMMAP_XSPI_XIP_NS_BASE_ADDRESS                                             START_MCU_XSPIMEM_NS
#define MEMMAP_XSPI_XIP_NS_END_ADDRESS                                              END_MCU_XSPIMEM_NS

// #define MEMMAP_ITCM_BASE_ADDRESS                                                    START_MCU_ITCM_SC
// #define MEMMAP_ITCM_END_ADDRESS                                                     END_MCU_ITCM_SC

/*******************************
 * S Memory block
 *******************************/

#define MEMMAP_DTCM_BASE_ADDRESS                                                    START_MCU_DTCM_S
#define MEMMAP_DTCM_END_ADDRESS                                                     END_MCU_DTCM_S

#define MEMMAP_RAM_BASE_ADDRESS                                                     START_MCU_RAM_S
#define MEMMAP_RAM_END_ADDRESS                                                      END_MCU_RAM_S

#define MEMMAP_XSPI_XIP_BASE_ADDRESS                                                START_MCU_XSPIMEM_S
#define MEMMAP_XSPI_XIP_END_ADDRESS                                                 END_MCU_XSPIMEM_S

/*********************************/

#define MEMMAP_SDMA_NS_BASE_ADDRESS                                                 START_MCU_SDMA_NS
#define MEMMAP_SDMA_NS_END_ADDRESS                                                  END_MCU_SDMA_NS

#define MEMMAP_PDMA_NS_BASE_ADDRESS                                                 START_MCU_PDMA_NS
#define MEMMAP_PDMA_NS_END_ADDRESS                                                  END_MCU_PDMA_NS

#define MEMMAP_SPROT_OTP_NS_BASE_ADDRESS                                            START_MCU_SPROT_OTP_NS
#define MEMMAP_SPROT_OTP_NS_END_ADDRESS                                             END_MCU_SPROT_OTP_NS

#define MEMMAP_SPROT_MBOX_NS_BASE_ADDRESS                                           START_MCU_SPROT_MBOX_NS
#define MEMMAP_SPROT_MBOX_NS_END_ADDRESS                                            END_MCU_SPROT_MBOX_NS

#define MEMMAP_OTF_CRYPTO_NS_BASE_ADDRESS                                           START_MCU_OTF_CRYPTO_NS
#define MEMMAP_OTF_CRYPTO_NS_END_ADDRESS                                            END_MCU_OTF_CRYPTO_NS 

#define MEMMAP_OTF_CACHE_NS_BASE_ADDRESS                                            START_MCU_OTF_CACHE_NS
#define MEMMAP_OTF_CACHE_NS_END_ADDRESS                                             END_MCU_OTF_CACHE_NS

#define MEMMAP_APP_CRYPTO_NS_BASE_ADDRESS                                           START_MCU_APP_CRYPTO_NS
#define MEMMAP_APP_CRYPTO_NS_END_ADDRESS                                            END_MCU_APP_CRYPTO_NS

#define MEMMAP_APP_CRYPTO_RKEK_NS_BASE_ADDRESS                                      START_MCU_APP_CRYPTO_RKEK_NS
#define MEMMAP_APP_CRYPTO_RKEK_NS_END_ADDRESS                                       END_MCU_APP_CRYPTO_RKEK_NS

#define MEMMAP_TRNG_NS_BASE_ADDRESS                                                 START_MCU_TRNG_NS
#define MEMMAP_TRNG_NS_END_ADDRESS                                                  END_MCU_TRNG_NS

#define MEMMAP_MAIN_GPV_NS_BASE_ADDRESS                                             START_MCU_MAIN_GPV_NS
#define MEMMAP_MAIN_GPV_NS_END_ADDRESS                                              END_MCU_MAIN_GPV_NS

#define MEMMAP_BMC_NS_BASE_ADDRESS                                                  START_MCU_BMC_NS
#define MEMMAP_BMC_NS_END_ADDRESS                                                   END_MCU_BMC_NS

#define MEMMAP_TIMER0_NS_BASE_ADDRESS                                               START_MCU_TIMER0_NS
#define MEMMAP_TIMER0_NS_END_ADDRESS                                                END_MCU_TIMER0_NS

#define MEMMAP_TIMER1_NS_BASE_ADDRESS                                               START_MCU_TIMER1_NS
#define MEMMAP_TIMER1_NS_END_ADDRESS                                                END_MCU_TIMER1_NS

#define MEMMAP_TIMER2_NS_BASE_ADDRESS                                               START_MCU_TIMER2_NS
#define MEMMAP_TIMER2_NS_END_ADDRESS                                                END_MCU_TIMER2_NS

#define MEMMAP_TIMER3_NS_BASE_ADDRESS                                               START_MCU_TIMER3_NS
#define MEMMAP_TIMER3_NS_END_ADDRESS                                                END_MCU_TIMER3_NS

#define MEMMAP_TIMER4_NS_BASE_ADDRESS                                               START_MCU_TIMER4_NS
#define MEMMAP_TIMER4_NS_END_ADDRESS                                                END_MCU_TIMER4_NS

#define MEMMAP_WD0_NS_BASE_ADDRESS                                                  START_MCU_WD0_NS
#define MEMMAP_WD0_NS_END_ADDRESS                                                   END_MCU_WD0_NS

#define MEMMAP_WD1_NS_BASE_ADDRESS                                                  START_MCU_WD1_NS
#define MEMMAP_WD1_NS_END_ADDRESS                                                   END_MCU_WD1_NS

#define MEMMAP_WD2_NS_BASE_ADDRESS                                                  START_MCU_WD2_NS
#define MEMMAP_WD2_NS_END_ADDRESS                                                   END_MCU_WD2_NS

#define MEMMAP_WD0_NS_CTRL_BASE_ADDRESS                                             START_MCU_WD0_CTRL_NS
#define MEMMAP_WD0_NS_CTRL_END_ADDRESS                                              END_MCU_WD0_CTRL_NS

#define MEMMAP_WD0_NS_REF_BASE_ADDRESS                                              START_MCU_WD0_REF_NS
#define MEMMAP_WD0_NS_REF_END_ADDRESS                                               END_MCU_WD0_REF_NS

#define MEMMAP_WD1_NS_CTRL_BASE_ADDRESS                                             START_MCU_WD1_CTRL_NS
#define MEMMAP_WD1_NS_CTRL_END_ADDRESS                                              END_MCU_WD1_CTRL_NS

#define MEMMAP_WD1_NS_REF_BASE_ADDRESS                                              START_MCU_WD1_REF_NS
#define MEMMAP_WD1_NS_REF_END_ADDRESS                                               END_MCU_WD1_REF_NS

#define MEMMAP_WD2_NS_CTRL_BASE_ADDRESS                                             START_MCU_WD2_CTRL_NS
#define MEMMAP_WD2_NS_CTRL_END_ADDRESS                                              END_MCU_WD2_CTRL_NS

#define MEMMAP_WD2_NS_REF_BASE_ADDRESS                                              START_MCU_WD2_REF_NS
#define MEMMAP_WD2_NS_REF_END_ADDRESS                                               END_MCU_WD2_REF_NS

#define MEMMAP_SYSCOUNT_CTRL_NS_BASE_ADDRESS                                        START_MCU_SYSCOUNT_CTRL_NS
#define MEMMAP_SYSCOUNT_CTRL_NS_END_ADDRESS                                         END_MCU_SYSCOUNT_CTRL_NS

#define MEMMAP_SYSCOUNT_FRM_NS_BASE_ADDRESS                                         START_MCU_SYSCOUNT_FRM_NS
#define MEMMAP_SYSCOUNT_FRM_NS_END_ADDRESS                                          END_MCU_SYSCOUNT_FRM_NS

#define MEMMAP_TIMER_SLOWCLK_NS_BASE_ADDRESS                                        START_MCU_TIMER_SLOWCLK_NS
#define MEMMAP_TIMER_SLOWCLK_NS_END_ADDRESS                                         END_MCU_TIMER_SLOWCLK_NS

#define MEMMAP_WATCHDOG_SLOWCLK_NS_BASE_ADDRESS                                     START_MCU_WD_SLOWCLK_NS
#define MEMMAP_WATCHDOG_SLOWCLK_NS_END_ADDRESS                                      END_MCU_WD_SLOWCLK_NS

#define MEMMAP_LCS_NS_BASE_ADDRESS                                                  START_MCU_LCS_NS
#define MEMMAP_LCS_NS_END_ADDRESS                                                   END_MCU_LCS_NS

#define MEMMAP_FC_NS_BASE_ADDRESS                                                   START_MCU_FC_NS
#define MEMMAP_FC_NS_END_ADDRESS                                                    END_MCU_FC_NS

#define MEMMAP_PPU_NS_BASE_ADDRESS                                                  START_MCU_PPU_NS
#define MEMMAP_PPU_NS_END_ADDRESS                                                   END_MCU_PPU_NS

#define MEMMAP_SECCTRL_NS_BASE_ADDRESS                                              START_MCU_SECCTRL_NS
#define MEMMAP_SECCTRL_NS_END_ADDRESS                                               END_MCU_SECCTRL_NS

#define MEMMAP_SYSCTRL_NS_BASE_ADDRESS                                              START_MCU_SYSCTRL_NS
#define MEMMAP_SYSCTRL_NS_END_ADDRESS                                               END_MCU_SYSCTRL_NS

#define MEMMAP_GLOBAL_SEC_NS_BASE_ADDRESS                                           START_MCU_GBL_SEC_NS
#define MEMMAP_GLOBAL_SEC_NS_END_ADDRESS                                            END_MCU_GBL_SEC_NS

#define MEMMAP_GLOBAL_NS_BASE_ADDRESS                                               START_MCU_GBL_NS
#define MEMMAP_GLOBAL_NS_END_ADDRESS                                                END_MCU_GBL_NS

#define MEMMAP_DSENSE_NS_BASE_ADDRESS                                               START_MCU_DSENSE_NS
#define MEMMAP_DSENSE_NS_END_ADDRESS                                                END_MCU_DSENSE_NS

#define MEMMAP_UART0_NS_BASE_ADDRESS                                                START_MCU_UART0_NS
#define MEMMAP_UART0_NS_END_ADDRESS                                                 END_MCU_UART0_NS

#define MEMMAP_UART1_NS_BASE_ADDRESS                                                START_MCU_UART1_NS
#define MEMMAP_UART1_NS_END_ADDRESS                                                 END_MCU_UART1_NS

#define MEMMAP_UART2_NS_BASE_ADDRESS                                                START_MCU_UART2_NS
#define MEMMAP_UART2_NS_END_ADDRESS                                                 END_MCU_UART2_NS

#define MEMMAP_SPIM_NS_BASE_ADDRESS                                                 START_MCU_SPI_NS
#define MEMMAP_SPIM_NS_END_ADDRESS                                                  END_MCU_SPI_NS

#define MEMMAP_I2C0_NS_BASE_ADDRESS                                                 START_MCU_I2C0_NS
#define MEMMAP_I2C0_NS_END_ADDRESS                                                  END_MCU_I2C0_NS

#define MEMMAP_GPIO0_NS_BASE_ADDRESS                                                START_MCU_GPIO0_NS
#define MEMMAP_GPIO0_NS_END_ADDRESS                                                 END_MCU_GPIO0_NS

#define MEMMAP_GPIO1_NS_BASE_ADDRESS                                                START_MCU_GPIO1_NS
#define MEMMAP_GPIO1_NS_END_ADDRESS                                                 END_MCU_GPIO1_NS

#define MEMMAP_GPIO2_NS_BASE_ADDRESS                                                START_MCU_GPIO2_NS
#define MEMMAP_GPIO2_NS_END_ADDRESS                                                 END_MCU_GPIO2_NS

#define MEMMAP_GPIO3_NS_BASE_ADDRESS                                                START_MCU_GPIO3_NS
#define MEMMAP_GPIO3_NS_END_ADDRESS                                                 END_MCU_GPIO3_NS

#define MEMMAP_PDM_NS_BASE_ADDRESS                                                  START_MCU_PDM_NS
#define MEMMAP_PDM_NS_END_ADDRESS                                                   END_MCU_PDM_NS

#define MEMMAP_TCPWM_NS_BASE_ADDRESS                                                START_MCU_TCPWM_NS
#define MEMMAP_TCPWM_NS_END_ADDRESS                                                 END_MCU_TCPWM_NS

#define MEMMAP_XSPI_PHY_NS_BASE_ADDRESS                                             START_MCU_XSPI_PHY_NS
#define MEMMAP_XSPI_PHY_NS_END_ADDRESS                                              END_MCU_XSPI_PHY_NS

#define MEMMAP_XSPI_CTRL_NS_BASE_ADDRESS                                            START_MCU_XSPI_CTRL_NS
#define MEMMAP_XSPI_CTRL_NS_END_ADDRESS                                             END_MCU_XSPI_CTRL_NS

#define MEMMAP_AHBEXP_NS_BASE_ADDRESS                                               START_MCU_AHBEXP_NS
#define MEMMAP_AHBEXP_NS_END_ADDRESS                                                END_MCU_AHBEXP_NS

#define MEMMAP_SDMA_BASE_ADDRESS                                                    START_MCU_SDMA_S
#define MEMMAP_SDMA_END_ADDRESS                                                     END_MCU_SDMA_S

#define MEMMAP_PDMA_BASE_ADDRESS                                                    START_MCU_PDMA_S
#define MEMMAP_PDMA_END_ADDRESS                                                     END_MCU_PDMA_S

#define MEMMAP_SPROT_OTP_BASE_ADDRESS                                               START_MCU_SPROT_OTP_S
#define MEMMAP_SPROT_OTP_END_ADDRESS                                                END_MCU_SPROT_OTP_S

#define MEMMAP_SPROT_MBOX_BASE_ADDRESS                                              START_MCU_SPROT_MBOX_S
#define MEMMAP_SPROT_MBOX_END_ADDRESS                                               END_MCU_SPROT_MBOX_S

#define MEMMAP_OTF_CRYPTO_BASE_ADDRESS                                              START_MCU_OTF_CRYPTO_S
#define MEMMAP_OTF_CRYPTO_END_ADDRESS                                               END_MCU_OTF_CRYPTO_S

#define MEMMAP_OTF_CACHE_BASE_ADDRESS                                               START_MCU_OTF_CACHE_S
#define MEMMAP_OTF_CACHE_END_ADDRESS                                                END_MCU_OTF_CACHE_S

#define MEMMAP_APP_CRYPTO_BASE_ADDRESS                                              START_MCU_APP_CRYPTO_S
#define MEMMAP_APP_CRYPTO_END_ADDRESS                                               END_MCU_APP_CRYPTO_S

#define MEMMAP_APP_CRYPTO_RKEK_BASE_ADDRESS                                         START_MCU_APP_CRYPTO_RKEK_S
#define MEMMAP_APP_CRYPTO_RKEK_END_ADDRESS                                          END_MCU_APP_CRYPTO_RKEK_S

#define MEMMAP_TRNG_BASE_ADDRESS                                                    START_MCU_TRNG_S
#define MEMMAP_TRNG_END_ADDRESS                                                     END_MCU_TRNG_S

#define MEMMAP_MAIN_GPV_BASE_ADDRESS                                                START_MCU_MAIN_GPV_S
#define MEMMAP_MAIN_GPV_END_ADDRESS                                                 END_MCU_MAIN_GPV_S

#define MEMMAP_BMC_BASE_ADDRESS                                                     START_MCU_BMC_S
#define MEMMAP_BMC_END_ADDRESS                                                      END_MCU_BMC_S

#define MEMMAP_TIMER0_BASE_ADDRESS                                                  START_MCU_TIMER0_S
#define MEMMAP_TIMER0_END_ADDRESS                                                   END_MCU_TIMER0_S

#define MEMMAP_TIMER1_BASE_ADDRESS                                                  START_MCU_TIMER1_S
#define MEMMAP_TIMER1_END_ADDRESS                                                   END_MCU_TIMER1_S

#define MEMMAP_TIMER2_BASE_ADDRESS                                                  START_MCU_TIMER2_S
#define MEMMAP_TIMER2_END_ADDRESS                                                   END_MCU_TIMER2_S

#define MEMMAP_TIMER3_BASE_ADDRESS                                                  START_MCU_TIMER3_S
#define MEMMAP_TIMER3_END_ADDRESS                                                   END_MCU_TIMER3_S

#define MEMMAP_TIMER4_BASE_ADDRESS                                                  START_MCU_TIMER4_S
#define MEMMAP_TIMER4_END_ADDRESS                                                   END_MCU_TIMER4_S

#define MEMMAP_WD0_BASE_ADDRESS                                                     START_MCU_WD0_S
#define MEMMAP_WD0_END_ADDRESS                                                      END_MCU_WD0_S

#define MEMMAP_WD1_BASE_ADDRESS                                                     START_MCU_WD1_S
#define MEMMAP_WD1_END_ADDRESS                                                      END_MCU_WD1_S

#define MEMMAP_WD2_BASE_ADDRESS                                                     START_MCU_WD2_S
#define MEMMAP_WD2_END_ADDRESS                                                      END_MCU_WD2_S

#define MEMMAP_WD0_CTRL_BASE_ADDRESS                                                START_MCU_WD0_CTRL_S
#define MEMMAP_WD0_CTRL_END_ADDRESS                                                 END_MCU_WD0_CTRL_S

#define MEMMAP_WD0_REF_BASE_ADDRESS                                                 START_MCU_WD0_REF_S
#define MEMMAP_WD0_REF_END_ADDRESS                                                  END_MCU_WD0_REF_S

#define MEMMAP_WD1_CTRL_BASE_ADDRESS                                                START_MCU_WD1_CTRL_S
#define MEMMAP_WD1_CTRL_END_ADDRESS                                                 END_MCU_WD1_CTRL_S

#define MEMMAP_WD1_REF_BASE_ADDRESS                                                 START_MCU_WD1_REF_S
#define MEMMAP_WD1_REF_END_ADDRESS                                                  END_MCU_WD1_REF_S

#define MEMMAP_WD2_CTRL_BASE_ADDRESS                                                START_MCU_WD2_CTRL_S
#define MEMMAP_WD2_CTRL_END_ADDRESS                                                 END_MCU_WD2_CTRL_S

#define MEMMAP_WD2_REF_BASE_ADDRESS                                                 START_MCU_WD2_REF_S
#define MEMMAP_WD2_REF_END_ADDRESS                                                  END_MCU_WD2_REF_S

#define MEMMAP_SYSCOUNT_CTRL_BASE_ADDRESS                                           START_MCU_SYSCOUNT_CTRL_S
#define MEMMAP_SYSCOUNT_CTRL_END_ADDRESS                                            END_MCU_SYSCOUNT_CTRL_S

#define MEMMAP_SYSCOUNT_FRM_BASE_ADDRESS                                            START_MCU_SYSCOUNT_FRM_S
#define MEMMAP_SYSCOUNT_FRM_END_ADDRESS                                             END_MCU_SYSCOUNT_FRM_S

#define MEMMAP_TIMER_SLOWCLK_BASE_ADDRESS                                           START_MCU_TIMER_SLOWCLK_S
#define MEMMAP_TIMER_SLOWCLK_END_ADDRESS                                            END_MCU_TIMER_SLOWCLK_S

#define MEMMAP_WATCHDOG_SLOWCLK_BASE_ADDRESS                                        START_MCU_WD_SLOWCLK_S
#define MEMMAP_WATCHDOG_SLOWCLK_END_ADDRESS                                         END_MCU_WD_SLOWCLK_S

#define MEMMAP_LCS_BASE_ADDRESS                                                     START_MCU_LCS_S
#define MEMMAP_LCS_END_ADDRESS                                                      END_MCU_LCS_S

#define MEMMAP_FC_BASE_ADDRESS                                                      START_MCU_FC_S
#define MEMMAP_FC_END_ADDRESS                                                       END_MCU_FC_S

#define MEMMAP_PPU_BASE_ADDRESS                                                     START_MCU_PPU_S
#define MEMMAP_PPU_END_ADDRESS                                                      END_MCU_PPU_S

#define MEMMAP_SECCTRL_BASE_ADDRESS                                                 START_MCU_SECCTRL_S
#define MEMMAP_SECCTRL_END_ADDRESS                                                  END_MCU_SECCTRL_S

#define MEMMAP_SYSCTRL_BASE_ADDRESS                                                 START_MCU_SYSCTRL_S
#define MEMMAP_SYSCTRL_END_ADDRESS                                                  END_MCU_SYSCTRL_S

#define MEMMAP_GLOBAL_SEC_BASE_ADDRESS                                              START_MCU_GBL_SEC_S
#define MEMMAP_GLOBAL_SEC_END_ADDRESS                                               END_MCU_GBL_SEC_S

#define MEMMAP_GLOBAL_BASE_ADDRESS                                                  START_MCU_GBL_S
#define MEMMAP_GLOBAL_END_ADDRESS                                                   END_MCU_GBL_S

#define MEMMAP_DSENSE_BASE_ADDRESS                                                  START_MCU_DSENSE_S
#define MEMMAP_DSENSE_END_ADDRESS                                                   END_MCU_DSENSE_S

#define MEMMAP_UART0_BASE_ADDRESS                                                   START_MCU_UART0_S
#define MEMMAP_UART0_END_ADDRESS                                                    END_MCU_UART0_S

#define MEMMAP_UART1_BASE_ADDRESS                                                   START_MCU_UART1_S
#define MEMMAP_UART1_END_ADDRESS                                                    END_MCU_UART1_S

#define MEMMAP_UART2_BASE_ADDRESS                                                   START_MCU_UART2_S
#define MEMMAP_UART2_END_ADDRESS                                                    END_MCU_UART2_S

#define MEMMAP_SPIM_BASE_ADDRESS                                                    START_MCU_SPI_S
#define MEMMAP_SPIM_END_ADDRESS                                                     END_MCU_SPI_S

#define MEMMAP_I2C0_BASE_ADDRESS                                                    START_MCU_I2C0_S
#define MEMMAP_I2C0_END_ADDRESS                                                     END_MCU_I2C0_S

#define MEMMAP_GPIO0_BASE_ADDRESS                                                   START_MCU_GPIO0_S
#define MEMMAP_GPIO0_END_ADDRESS                                                    END_MCU_GPIO0_S

#define MEMMAP_GPIO1_BASE_ADDRESS                                                   START_MCU_GPIO1_S
#define MEMMAP_GPIO1_END_ADDRESS                                                    END_MCU_GPIO1_S

#define MEMMAP_GPIO2_BASE_ADDRESS                                                   START_MCU_GPIO2_S
#define MEMMAP_GPIO2_END_ADDRESS                                                    END_MCU_GPIO2_S

#define MEMMAP_GPIO3_BASE_ADDRESS                                                   START_MCU_GPIO3_S
#define MEMMAP_GPIO3_END_ADDRESS                                                    END_MCU_GPIO3_S

#define MEMMAP_PDM_BASE_ADDRESS                                                     START_MCU_PDM_S
#define MEMMAP_PDM_END_ADDRESS                                                      END_MCU_PDM_S

#define MEMMAP_TCPWM_BASE_ADDRESS                                                   START_MCU_TCPWM_S
#define MEMMAP_TCPWM_END_ADDRESS                                                    END_MCU_TCPWM_NS

#define MEMMAP_XSPI_PHY_BASE_ADDRESS                                                START_MCU_XSPI_PHY_S
#define MEMMAP_XSPI_PHY_END_ADDRESS                                                 END_MCU_XSPI_PHY_S

#define MEMMAP_XSPI_CTRL_BASE_ADDRESS                                               START_MCU_XSPI_CTRL_S
#define MEMMAP_XSPI_CTRL_END_ADDRESS                                                END_MCU_XSPI_CTRL_S

#define MEMMAP_ROM_MPC_BASE_ADDRESS                                                 START_MCU_MPC_ROM_S
#define MEMMAP_ROM_MPC_END_ADDRESS                                                  END_MCU_MPC_ROM_S

#define MEMMAP_XSPI_MPC_BASE_ADDRESS                                                START_MCU_MPC_XSPI_S
#define MEMMAP_XSPI_MPC_END_ADDRESS                                                 END_MCU_MPC_XSPI_S

#define MEMMAP_AHBEXP_BASE_ADDRESS                                                  START_MCU_AHBEXP_S
#define MEMMAP_AHBEXP_END_ADDRESS                                                   END_MCU_AHBEXP_S

#define MEMMAP_SOC0_NS_BASE_ADDRESS                                                 START_MCU_SOC0_NS
#define MEMMAP_SOC0_NS_END_ADDRESS                                                  END_MCU_SOC0_NS

#define MEMMAP_SOC1_NS_BASE_ADDRESS                                                 START_MCU_SOC1_NS
#define MEMMAP_SOC1_NS_END_ADDRESS                                                  END_MCU_SOC1_NS

#define MEMMAP_SOC0_BASE_ADDRESS                                                    START_MCU_SOC0_S
#define MEMMAP_SOC0_END_ADDRESS                                                     END_MCU_SOC0_S

#define MEMMAP_SOC1_BASE_ADDRESS                                                    START_MCU_SOC1_S
#define MEMMAP_SOC1_END_ADDRESS                                                     END_MCU_SOC1_S

#define MEMMAP_GSC_NS_BASE_ADDRESS                                                  0x49000000
#define MEMMAP_GSC_NS_END_ADDRESS                                                   0x49000FFF

#define MEMMAP_GSC_BASE_ADDRESS                                                     0x59000000
#define MEMMAP_GSC_END_ADDRESS                                                      0x59000FFF

#define MEMMAP_GGC_NS_BASE_ADDRESS                                                  0x49001000
#define MEMMAP_GGC_NS_END_ADDRESS                                                   0x49001FFF

#define MEMMAP_GGC_BASE_ADDRESS                                                     0x59001000
#define MEMMAP_GGC_END_ADDRESS                                                      0x59001FFF

#define MEMMAP_SPIS_NS_BASE_ADDRESS                                                 0x49004000
#define MEMMAP_SPIS_NS_END_ADDRESS                                                  0x49004FFF

#define MEMMAP_SPIS_BASE_ADDRESS                                                    0x59004000
#define MEMMAP_SPIS_END_ADDRESS                                                     0x59004FFF

#define MEMMAP_I2S_NS_BASE_ADDRESS                                                  0x49005000
#define MEMMAP_I2S_NS_END_ADDRESS                                                   0x49005FFF

#define MEMMAP_I2S_BASE_ADDRESS                                                     0x59005000
#define MEMMAP_I2S_END_ADDRESS                                                      0x59005FFF

#define MEMMAP_AUX_NS_BASE_ADDRESS                                                  0x49006000
#define MEMMAP_AUX_NS_END_ADDRESS                                                   0x49006FFF

#define MEMMAP_AUX_BASE_ADDRESS                                                     0x59006000
#define MEMMAP_AUX_END_ADDRESS                                                      0x59006FFF

#define MEMMAP_I2CS_BASE_ADDRESS                                                    0x59009000
#define MEMMAP_I2CS_END_ADDRESS                                                     0x59009FFF

#define MEMMAP_I2CS_NS_BASE_ADDRESS                                                 0x49009000
#define MEMMAP_I2CS_NS_END_ADDRESS                                                  0x49009FFF

#define MEMMAP_USB_CTRL_NS_BASE_ADDRESS                                             0x49010000
#define MEMMAP_USB_CTRL_NS_END_ADDRESS                                              0x4901AFFF

#define MEMMAP_USB_CTRL_BASE_ADDRESS                                                0x59010000
#define MEMMAP_USB_CTRL_END_ADDRESS                                                 0x5901AFFF

#define MEMMAP_USB_CFG_NS_BASE_ADDRESS                                              0x4901B000
#define MEMMAP_USB_CFG_NS_END_ADDRESS                                               0x4901BFFF

#define MEMMAP_USB_CFG_BASE_ADDRESS                                                 0x5901B000
#define MEMMAP_USB_CFG_END_ADDRESS                                                  0x5901BFFF

#define MEMMAP_USB_PHY_NS_BASE_ADDRESS                                              0x4901C000
#define MEMMAP_USB_PHY_NS_END_ADDRESS                                               0x4901CFFF

#define MEMMAP_USB_PHY_BASE_ADDRESS                                                 0x5901C000
#define MEMMAP_USB_PHY_END_ADDRESS                                                  0x5901CFFF

#define MEMMAP_NPU_NS_BASE_ADDRESS                                                  0x4901D000
#define MEMMAP_NPU_NS_END_ADDRESS                                                   0x4901DFFF

#define MEMMAP_NPU_BASE_ADDRESS                                                     0x5901D000
#define MEMMAP_NPU_END_ADDRESS                                                      0x5901DFFF

#define MEMMAP_GCI_NS_BASE_ADDRESS                                                  0x49031000
#define MEMMAP_GCI_NS_END_ADDRESS                                                   0x49031FFF

#define MEMMAP_GCI_BASE_ADDRESS                                                     0x59031000
#define MEMMAP_GCI_END_ADDRESS                                                      0x59031FFF

#define MEMMAP_ITGU_BASE_ADDRESS                                                    0xE001E500 //As per "arm_china_cortex-m52_processor_technical_reference_manual_102776_0003_07_en.pdf"
#define MEMMAP_DTGU_BASE_ADDRESS                                                    0xE001E600 //As per "arm_china_cortex-m52_processor_technical_reference_manual_102776_0003_07_en.pdf"

#ifdef __cplusplus
}
#endif

#endif // _MEMMAP_REGISTERS_H_
