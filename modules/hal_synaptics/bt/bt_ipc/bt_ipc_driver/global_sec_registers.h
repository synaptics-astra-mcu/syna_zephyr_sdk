/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef _GLOBAL_SEC_REGISTERS_H_
#define _GLOBAL_SEC_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

//#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       1P0

#define GLOBAL_SEC_S_BASE_ADDRESS                                                       MEMMAP_GLOBAL_SEC_BASE_ADDRESS
#define GLOBAL_SEC_S_END_ADDRESS                                                        MEMMAP_GLOBAL_SEC_END_ADDRESS

#define GLOBAL_SEC_NS_BASE_ADDRESS                                                      MEMMAP_GLOBAL_SEC_NS_BASE_ADDRESS
#define GLOBAL_SEC_NS_END_ADDRESS                                                       MEMMAP_GLOBAL_SEC_NS_END_ADDRESS

#define GLOBAL_SEC_BASE_ADDRESS                                                         GLOBAL_SEC_S_BASE_ADDRESS
#define GLOBAL_SEC_END_ADDRESS                                                          GLOBAL_SEC_S_END_ADDRESS


/* Register cfg_sec_product_id */
#define MCU_GBL_CFG_SEC_PRODUCT_ID_OFFSET                                                           	0x00000000
#define MCU_GBL_CFG_SEC_PRODUCT_ID_SIZE                                                             	0x32

/* Field ID definition */
#define MCU_GBL_CFG_SEC_PRODUCT_ID__ID_POS                                                          	0
#define MCU_GBL_CFG_SEC_PRODUCT_ID__ID_WIDTH                                                        	32
#define MCU_GBL_CFG_SEC_PRODUCT_ID__ID_MASK                                                         	(0xffffffff << MCU_GBL_CFG_SEC_PRODUCT_ID__ID_POS)
#define MCU_GBL_CFG_SEC_PRODUCT_ID__ID_SET(x)                                                       	(((x) & 0xffffffff) << MCU_GBL_CFG_SEC_PRODUCT_ID__ID_POS)
#define MCU_GBL_CFG_SEC_PRODUCT_ID__ID_CLEAR                                                        	(~MCU_GBL_CFG_SEC_PRODUCT_ID__ID_MASK)

/* Register cfg_sec_rev_id */
#define MCU_GBL_CFG_SEC_REV_ID_OFFSET                                                               	0x00000004
#define MCU_GBL_CFG_SEC_REV_ID_SIZE                                                                 	0x32

/* Field ID definition */
#define MCU_GBL_CFG_SEC_REV_ID__ID_POS                                                              	0
#define MCU_GBL_CFG_SEC_REV_ID__ID_WIDTH                                                            	8
#define MCU_GBL_CFG_SEC_REV_ID__ID_MASK                                                             	(0xff << MCU_GBL_CFG_SEC_REV_ID__ID_POS)
#define MCU_GBL_CFG_SEC_REV_ID__ID_SET(x)                                                           	(((x) & 0xff) << MCU_GBL_CFG_SEC_REV_ID__ID_POS)
#define MCU_GBL_CFG_SEC_REV_ID__ID_CLEAR                                                            	(~MCU_GBL_CFG_SEC_REV_ID__ID_MASK)

/* Register cfg_sec_boot_strap */
#define MCU_GBL_CFG_SEC_BOOT_STRAP_OFFSET                                                           	0x0000000C
#define MCU_GBL_CFG_SEC_BOOT_STRAP_SIZE                                                             	0x32

/* Field BOOT_SRC0 definition */
#define MCU_GBL_CFG_SEC_BOOT_STRAP__BOOT_SRC0_POS                                                   	0
#define MCU_GBL_CFG_SEC_BOOT_STRAP__BOOT_SRC0_WIDTH                                                 	1
#define MCU_GBL_CFG_SEC_BOOT_STRAP__BOOT_SRC0_MASK                                                  	(0x1 << MCU_GBL_CFG_SEC_BOOT_STRAP__BOOT_SRC0_POS)
#define MCU_GBL_CFG_SEC_BOOT_STRAP__BOOT_SRC0_SET(x)                                                	(((x) & 0x1) << MCU_GBL_CFG_SEC_BOOT_STRAP__BOOT_SRC0_POS)
#define MCU_GBL_CFG_SEC_BOOT_STRAP__BOOT_SRC0_CLEAR                                                 	(~MCU_GBL_CFG_SEC_BOOT_STRAP__BOOT_SRC0_MASK)

/* Field BOOT_SRC1 definition */
#define MCU_GBL_CFG_SEC_BOOT_STRAP__BOOT_SRC1_POS                                                   	1
#define MCU_GBL_CFG_SEC_BOOT_STRAP__BOOT_SRC1_WIDTH                                                 	1
#define MCU_GBL_CFG_SEC_BOOT_STRAP__BOOT_SRC1_MASK                                                  	(0x1 << MCU_GBL_CFG_SEC_BOOT_STRAP__BOOT_SRC1_POS)
#define MCU_GBL_CFG_SEC_BOOT_STRAP__BOOT_SRC1_SET(x)                                                	(((x) & 0x1) << MCU_GBL_CFG_SEC_BOOT_STRAP__BOOT_SRC1_POS)
#define MCU_GBL_CFG_SEC_BOOT_STRAP__BOOT_SRC1_CLEAR                                                 	(~MCU_GBL_CFG_SEC_BOOT_STRAP__BOOT_SRC1_MASK)

/* Field PLL_BYPASS definition */
#define MCU_GBL_CFG_SEC_BOOT_STRAP__PLL_BYPASS_POS                                                  	2
#define MCU_GBL_CFG_SEC_BOOT_STRAP__PLL_BYPASS_WIDTH                                                	1
#define MCU_GBL_CFG_SEC_BOOT_STRAP__PLL_BYPASS_MASK                                                 	(0x1 << MCU_GBL_CFG_SEC_BOOT_STRAP__PLL_BYPASS_POS)
#define MCU_GBL_CFG_SEC_BOOT_STRAP__PLL_BYPASS_SET(x)                                               	(((x) & 0x1) << MCU_GBL_CFG_SEC_BOOT_STRAP__PLL_BYPASS_POS)
#define MCU_GBL_CFG_SEC_BOOT_STRAP__PLL_BYPASS_CLEAR                                                	(~MCU_GBL_CFG_SEC_BOOT_STRAP__PLL_BYPASS_MASK)

/* Field DFT_JTAG_SEL definition */
#define MCU_GBL_CFG_SEC_BOOT_STRAP__DFT_JTAG_SEL_POS                                                	3
#define MCU_GBL_CFG_SEC_BOOT_STRAP__DFT_JTAG_SEL_WIDTH                                              	1
#define MCU_GBL_CFG_SEC_BOOT_STRAP__DFT_JTAG_SEL_MASK                                               	(0x1 << MCU_GBL_CFG_SEC_BOOT_STRAP__DFT_JTAG_SEL_POS)
#define MCU_GBL_CFG_SEC_BOOT_STRAP__DFT_JTAG_SEL_SET(x)                                             	(((x) & 0x1) << MCU_GBL_CFG_SEC_BOOT_STRAP__DFT_JTAG_SEL_POS)
#define MCU_GBL_CFG_SEC_BOOT_STRAP__DFT_JTAG_SEL_CLEAR                                              	(~MCU_GBL_CFG_SEC_BOOT_STRAP__DFT_JTAG_SEL_MASK)

/* Register cfg_sec_boot_strap_en */
#define MCU_GBL_CFG_SEC_BOOT_STRAP_EN_OFFSET                                                        	0x00000010
#define MCU_GBL_CFG_SEC_BOOT_STRAP_EN_SIZE                                                          	0x32

/* Field BOOT_SRC0 definition */
#define MCU_GBL_CFG_SEC_BOOT_STRAP_EN__BOOT_SRC0_POS                                                	0
#define MCU_GBL_CFG_SEC_BOOT_STRAP_EN__BOOT_SRC0_WIDTH                                              	1
#define MCU_GBL_CFG_SEC_BOOT_STRAP_EN__BOOT_SRC0_MASK                                               	(0x1 << MCU_GBL_CFG_SEC_BOOT_STRAP_EN__BOOT_SRC0_POS)
#define MCU_GBL_CFG_SEC_BOOT_STRAP_EN__BOOT_SRC0_SET(x)                                             	(((x) & 0x1) << MCU_GBL_CFG_SEC_BOOT_STRAP_EN__BOOT_SRC0_POS)
#define MCU_GBL_CFG_SEC_BOOT_STRAP_EN__BOOT_SRC0_CLEAR                                              	(~MCU_GBL_CFG_SEC_BOOT_STRAP_EN__BOOT_SRC0_MASK)

/* Field BOOT_SRC1 definition */
#define MCU_GBL_CFG_SEC_BOOT_STRAP_EN__BOOT_SRC1_POS                                                	1
#define MCU_GBL_CFG_SEC_BOOT_STRAP_EN__BOOT_SRC1_WIDTH                                              	1
#define MCU_GBL_CFG_SEC_BOOT_STRAP_EN__BOOT_SRC1_MASK                                               	(0x1 << MCU_GBL_CFG_SEC_BOOT_STRAP_EN__BOOT_SRC1_POS)
#define MCU_GBL_CFG_SEC_BOOT_STRAP_EN__BOOT_SRC1_SET(x)                                             	(((x) & 0x1) << MCU_GBL_CFG_SEC_BOOT_STRAP_EN__BOOT_SRC1_POS)
#define MCU_GBL_CFG_SEC_BOOT_STRAP_EN__BOOT_SRC1_CLEAR                                              	(~MCU_GBL_CFG_SEC_BOOT_STRAP_EN__BOOT_SRC1_MASK)

/* Field PLL_BYPASS definition */
#define MCU_GBL_CFG_SEC_BOOT_STRAP_EN__PLL_BYPASS_POS                                               	2
#define MCU_GBL_CFG_SEC_BOOT_STRAP_EN__PLL_BYPASS_WIDTH                                             	1
#define MCU_GBL_CFG_SEC_BOOT_STRAP_EN__PLL_BYPASS_MASK                                              	(0x1 << MCU_GBL_CFG_SEC_BOOT_STRAP_EN__PLL_BYPASS_POS)
#define MCU_GBL_CFG_SEC_BOOT_STRAP_EN__PLL_BYPASS_SET(x)                                            	(((x) & 0x1) << MCU_GBL_CFG_SEC_BOOT_STRAP_EN__PLL_BYPASS_POS)
#define MCU_GBL_CFG_SEC_BOOT_STRAP_EN__PLL_BYPASS_CLEAR                                             	(~MCU_GBL_CFG_SEC_BOOT_STRAP_EN__PLL_BYPASS_MASK)

/* Field DFT_JTAG_SEL definition */
#define MCU_GBL_CFG_SEC_BOOT_STRAP_EN__DFT_JTAG_SEL_POS                                             	3
#define MCU_GBL_CFG_SEC_BOOT_STRAP_EN__DFT_JTAG_SEL_WIDTH                                           	1
#define MCU_GBL_CFG_SEC_BOOT_STRAP_EN__DFT_JTAG_SEL_MASK                                            	(0x1 << MCU_GBL_CFG_SEC_BOOT_STRAP_EN__DFT_JTAG_SEL_POS)
#define MCU_GBL_CFG_SEC_BOOT_STRAP_EN__DFT_JTAG_SEL_SET(x)                                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_BOOT_STRAP_EN__DFT_JTAG_SEL_POS)
#define MCU_GBL_CFG_SEC_BOOT_STRAP_EN__DFT_JTAG_SEL_CLEAR                                           	(~MCU_GBL_CFG_SEC_BOOT_STRAP_EN__DFT_JTAG_SEL_MASK)

/* Register cfg_sec_boot_strap_ov_val */
#define MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL_OFFSET                                                    	0x00000014
#define MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL_SIZE                                                      	0x32

/* Field BOOT_SRC0 definition */
#define MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__BOOT_SRC0_POS                                            	0
#define MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__BOOT_SRC0_WIDTH                                          	1
#define MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__BOOT_SRC0_MASK                                           	(0x1 << MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__BOOT_SRC0_POS)
#define MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__BOOT_SRC0_SET(x)                                         	(((x) & 0x1) << MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__BOOT_SRC0_POS)
#define MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__BOOT_SRC0_CLEAR                                          	(~MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__BOOT_SRC0_MASK)

/* Field BOOT_SRC1 definition */
#define MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__BOOT_SRC1_POS                                            	1
#define MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__BOOT_SRC1_WIDTH                                          	1
#define MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__BOOT_SRC1_MASK                                           	(0x1 << MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__BOOT_SRC1_POS)
#define MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__BOOT_SRC1_SET(x)                                         	(((x) & 0x1) << MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__BOOT_SRC1_POS)
#define MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__BOOT_SRC1_CLEAR                                          	(~MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__BOOT_SRC1_MASK)

/* Field PLL_BYPASS definition */
#define MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__PLL_BYPASS_POS                                           	2
#define MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__PLL_BYPASS_WIDTH                                         	1
#define MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__PLL_BYPASS_MASK                                          	(0x1 << MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__PLL_BYPASS_POS)
#define MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__PLL_BYPASS_SET(x)                                        	(((x) & 0x1) << MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__PLL_BYPASS_POS)
#define MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__PLL_BYPASS_CLEAR                                         	(~MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__PLL_BYPASS_MASK)

/* Field DFT_JTAG_SEL definition */
#define MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__DFT_JTAG_SEL_POS                                         	3
#define MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__DFT_JTAG_SEL_WIDTH                                       	1
#define MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__DFT_JTAG_SEL_MASK                                        	(0x1 << MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__DFT_JTAG_SEL_POS)
#define MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__DFT_JTAG_SEL_SET(x)                                      	(((x) & 0x1) << MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__DFT_JTAG_SEL_POS)
#define MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__DFT_JTAG_SEL_CLEAR                                       	(~MCU_GBL_CFG_SEC_BOOT_STRAP_OV_VAL__DFT_JTAG_SEL_MASK)

/* Register cfg_sec_mcu_cntl */
#define MCU_GBL_CFG_SEC_MCU_CNTL_OFFSET                                                             	0x00000040
#define MCU_GBL_CFG_SEC_MCU_CNTL_SIZE                                                               	0x32

/* Field DBG_SEL definition */
#define MCU_GBL_CFG_SEC_MCU_CNTL__DBG_SEL_POS                                                       	0
#define MCU_GBL_CFG_SEC_MCU_CNTL__DBG_SEL_WIDTH                                                     	5
#define MCU_GBL_CFG_SEC_MCU_CNTL__DBG_SEL_MASK                                                      	(0x1f << MCU_GBL_CFG_SEC_MCU_CNTL__DBG_SEL_POS)
#define MCU_GBL_CFG_SEC_MCU_CNTL__DBG_SEL_SET(x)                                                    	(((x) & 0x1f) << MCU_GBL_CFG_SEC_MCU_CNTL__DBG_SEL_POS)
#define MCU_GBL_CFG_SEC_MCU_CNTL__DBG_SEL_CLEAR                                                     	(~MCU_GBL_CFG_SEC_MCU_CNTL__DBG_SEL_MASK)

/* Field DBG_CLK_SEL definition */
#define MCU_GBL_CFG_SEC_MCU_CNTL__DBG_CLK_SEL_POS                                                   	5
#define MCU_GBL_CFG_SEC_MCU_CNTL__DBG_CLK_SEL_WIDTH                                                 	5
#define MCU_GBL_CFG_SEC_MCU_CNTL__DBG_CLK_SEL_MASK                                                  	(0x1f << MCU_GBL_CFG_SEC_MCU_CNTL__DBG_CLK_SEL_POS)
#define MCU_GBL_CFG_SEC_MCU_CNTL__DBG_CLK_SEL_SET(x)                                                	(((x) & 0x1f) << MCU_GBL_CFG_SEC_MCU_CNTL__DBG_CLK_SEL_POS)
#define MCU_GBL_CFG_SEC_MCU_CNTL__DBG_CLK_SEL_CLEAR                                                 	(~MCU_GBL_CFG_SEC_MCU_CNTL__DBG_CLK_SEL_MASK)

/* Register cfg_sec_mcu_status */
#define MCU_GBL_CFG_SEC_MCU_STATUS_OFFSET                                                           	0x00000044
#define MCU_GBL_CFG_SEC_MCU_STATUS_SIZE                                                             	0x32

/* Field PLL_GEN_LOCK definition */
#define MCU_GBL_CFG_SEC_MCU_STATUS__PLL_GEN_LOCK_POS                                                	0
#define MCU_GBL_CFG_SEC_MCU_STATUS__PLL_GEN_LOCK_WIDTH                                              	1
#define MCU_GBL_CFG_SEC_MCU_STATUS__PLL_GEN_LOCK_MASK                                               	(0x1 << MCU_GBL_CFG_SEC_MCU_STATUS__PLL_GEN_LOCK_POS)
#define MCU_GBL_CFG_SEC_MCU_STATUS__PLL_GEN_LOCK_SET(x)                                             	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_STATUS__PLL_GEN_LOCK_POS)
#define MCU_GBL_CFG_SEC_MCU_STATUS__PLL_GEN_LOCK_CLEAR                                              	(~MCU_GBL_CFG_SEC_MCU_STATUS__PLL_GEN_LOCK_MASK)

/* Field XTAL_FREQ definition */
#define MCU_GBL_CFG_SEC_MCU_STATUS__XTAL_FREQ_POS                                                   	1
#define MCU_GBL_CFG_SEC_MCU_STATUS__XTAL_FREQ_WIDTH                                                 	4
#define MCU_GBL_CFG_SEC_MCU_STATUS__XTAL_FREQ_MASK                                                  	(0xf << MCU_GBL_CFG_SEC_MCU_STATUS__XTAL_FREQ_POS)
#define MCU_GBL_CFG_SEC_MCU_STATUS__XTAL_FREQ_SET(x)                                                	(((x) & 0xf) << MCU_GBL_CFG_SEC_MCU_STATUS__XTAL_FREQ_POS)
#define MCU_GBL_CFG_SEC_MCU_STATUS__XTAL_FREQ_CLEAR                                                 	(~MCU_GBL_CFG_SEC_MCU_STATUS__XTAL_FREQ_MASK)

/* Field CLK_VALID definition */
#define MCU_GBL_CFG_SEC_MCU_STATUS__CLK_VALID_POS                                                   	5
#define MCU_GBL_CFG_SEC_MCU_STATUS__CLK_VALID_WIDTH                                                 	4
#define MCU_GBL_CFG_SEC_MCU_STATUS__CLK_VALID_MASK                                                  	(0xf << MCU_GBL_CFG_SEC_MCU_STATUS__CLK_VALID_POS)
#define MCU_GBL_CFG_SEC_MCU_STATUS__CLK_VALID_SET(x)                                                	(((x) & 0xf) << MCU_GBL_CFG_SEC_MCU_STATUS__CLK_VALID_POS)
#define MCU_GBL_CFG_SEC_MCU_STATUS__CLK_VALID_CLEAR                                                 	(~MCU_GBL_CFG_SEC_MCU_STATUS__CLK_VALID_MASK)

/* Register cfg_sec_POR_STATUS */
#define MCU_GBL_CFG_SEC_POR_STATUS_OFFSET                                                           	0x00000048
#define MCU_GBL_CFG_SEC_POR_STATUS_SIZE                                                             	0x32

/* Field POR_VDDIO definition */
#define MCU_GBL_CFG_SEC_POR_STATUS__POR_VDDIO_POS                                                   	0
#define MCU_GBL_CFG_SEC_POR_STATUS__POR_VDDIO_WIDTH                                                 	1
#define MCU_GBL_CFG_SEC_POR_STATUS__POR_VDDIO_MASK                                                  	(0x1 << MCU_GBL_CFG_SEC_POR_STATUS__POR_VDDIO_POS)
#define MCU_GBL_CFG_SEC_POR_STATUS__POR_VDDIO_SET(x)                                                	(((x) & 0x1) << MCU_GBL_CFG_SEC_POR_STATUS__POR_VDDIO_POS)
#define MCU_GBL_CFG_SEC_POR_STATUS__POR_VDDIO_CLEAR                                                 	(~MCU_GBL_CFG_SEC_POR_STATUS__POR_VDDIO_MASK)

/* Field POR_VDDIO3P3 definition */
#define MCU_GBL_CFG_SEC_POR_STATUS__POR_VDDIO3P3_POS                                                	1
#define MCU_GBL_CFG_SEC_POR_STATUS__POR_VDDIO3P3_WIDTH                                              	1
#define MCU_GBL_CFG_SEC_POR_STATUS__POR_VDDIO3P3_MASK                                               	(0x1 << MCU_GBL_CFG_SEC_POR_STATUS__POR_VDDIO3P3_POS)
#define MCU_GBL_CFG_SEC_POR_STATUS__POR_VDDIO3P3_SET(x)                                             	(((x) & 0x1) << MCU_GBL_CFG_SEC_POR_STATUS__POR_VDDIO3P3_POS)
#define MCU_GBL_CFG_SEC_POR_STATUS__POR_VDDIO3P3_CLEAR                                              	(~MCU_GBL_CFG_SEC_POR_STATUS__POR_VDDIO3P3_MASK)

/* Field POR_VDD_CORE definition */
#define MCU_GBL_CFG_SEC_POR_STATUS__POR_VDD_CORE_POS                                                	2
#define MCU_GBL_CFG_SEC_POR_STATUS__POR_VDD_CORE_WIDTH                                              	1
#define MCU_GBL_CFG_SEC_POR_STATUS__POR_VDD_CORE_MASK                                               	(0x1 << MCU_GBL_CFG_SEC_POR_STATUS__POR_VDD_CORE_POS)
#define MCU_GBL_CFG_SEC_POR_STATUS__POR_VDD_CORE_SET(x)                                             	(((x) & 0x1) << MCU_GBL_CFG_SEC_POR_STATUS__POR_VDD_CORE_POS)
#define MCU_GBL_CFG_SEC_POR_STATUS__POR_VDD_CORE_CLEAR                                              	(~MCU_GBL_CFG_SEC_POR_STATUS__POR_VDD_CORE_MASK)

/* Register cfg_sec_POR_CTL */
#define MCU_GBL_CFG_SEC_POR_CTL_OFFSET                                                              	0x0000004C
#define MCU_GBL_CFG_SEC_POR_CTL_SIZE                                                                	0x32

/* Field MCU_VDD1P8V_BYPASS definition */
#define MCU_GBL_CFG_SEC_POR_CTL__MCU_VDD1P8V_BYPASS_POS                                             	0
#define MCU_GBL_CFG_SEC_POR_CTL__MCU_VDD1P8V_BYPASS_WIDTH                                           	1
#define MCU_GBL_CFG_SEC_POR_CTL__MCU_VDD1P8V_BYPASS_MASK                                            	(0x1 << MCU_GBL_CFG_SEC_POR_CTL__MCU_VDD1P8V_BYPASS_POS)
#define MCU_GBL_CFG_SEC_POR_CTL__MCU_VDD1P8V_BYPASS_SET(x)                                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_POR_CTL__MCU_VDD1P8V_BYPASS_POS)
#define MCU_GBL_CFG_SEC_POR_CTL__MCU_VDD1P8V_BYPASS_CLEAR                                           	(~MCU_GBL_CFG_SEC_POR_CTL__MCU_VDD1P8V_BYPASS_MASK)

/* Field POR_MCU_IO_1P8V_PD definition */
#define MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_1P8V_PD_POS                                             	1
#define MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_1P8V_PD_WIDTH                                           	1
#define MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_1P8V_PD_MASK                                            	(0x1 << MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_1P8V_PD_POS)
#define MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_1P8V_PD_SET(x)                                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_1P8V_PD_POS)
#define MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_1P8V_PD_CLEAR                                           	(~MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_1P8V_PD_MASK)

/* Field POR_MCU_IO_1P8V_VTH definition */
#define MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_1P8V_VTH_POS                                            	2
#define MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_1P8V_VTH_WIDTH                                          	2
#define MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_1P8V_VTH_MASK                                           	(0x3 << MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_1P8V_VTH_POS)
#define MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_1P8V_VTH_SET(x)                                         	(((x) & 0x3) << MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_1P8V_VTH_POS)
#define MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_1P8V_VTH_CLEAR                                          	(~MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_1P8V_VTH_MASK)

/* Field MCU_VDD3P3V_BYPASS definition */
#define MCU_GBL_CFG_SEC_POR_CTL__MCU_VDD3P3V_BYPASS_POS                                             	4
#define MCU_GBL_CFG_SEC_POR_CTL__MCU_VDD3P3V_BYPASS_WIDTH                                           	1
#define MCU_GBL_CFG_SEC_POR_CTL__MCU_VDD3P3V_BYPASS_MASK                                            	(0x1 << MCU_GBL_CFG_SEC_POR_CTL__MCU_VDD3P3V_BYPASS_POS)
#define MCU_GBL_CFG_SEC_POR_CTL__MCU_VDD3P3V_BYPASS_SET(x)                                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_POR_CTL__MCU_VDD3P3V_BYPASS_POS)
#define MCU_GBL_CFG_SEC_POR_CTL__MCU_VDD3P3V_BYPASS_CLEAR                                           	(~MCU_GBL_CFG_SEC_POR_CTL__MCU_VDD3P3V_BYPASS_MASK)

/* Field POR_MCU_IO_3P3V_PD definition */
#define MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_3P3V_PD_POS                                             	5
#define MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_3P3V_PD_WIDTH                                           	1
#define MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_3P3V_PD_MASK                                            	(0x1 << MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_3P3V_PD_POS)
#define MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_3P3V_PD_SET(x)                                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_3P3V_PD_POS)
#define MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_3P3V_PD_CLEAR                                           	(~MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_3P3V_PD_MASK)

/* Field POR_MCU_IO_3P3V_VTH definition */
#define MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_3P3V_VTH_POS                                            	6
#define MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_3P3V_VTH_WIDTH                                          	2
#define MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_3P3V_VTH_MASK                                           	(0x3 << MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_3P3V_VTH_POS)
#define MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_3P3V_VTH_SET(x)                                         	(((x) & 0x3) << MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_3P3V_VTH_POS)
#define MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_3P3V_VTH_CLEAR                                          	(~MCU_GBL_CFG_SEC_POR_CTL__POR_MCU_IO_3P3V_VTH_MASK)

/* Field MCU_VDD_CORE_BYPASS definition */
#define MCU_GBL_CFG_SEC_POR_CTL__MCU_VDD_CORE_BYPASS_POS                                            	8
#define MCU_GBL_CFG_SEC_POR_CTL__MCU_VDD_CORE_BYPASS_WIDTH                                          	1
#define MCU_GBL_CFG_SEC_POR_CTL__MCU_VDD_CORE_BYPASS_MASK                                           	(0x1 << MCU_GBL_CFG_SEC_POR_CTL__MCU_VDD_CORE_BYPASS_POS)
#define MCU_GBL_CFG_SEC_POR_CTL__MCU_VDD_CORE_BYPASS_SET(x)                                         	(((x) & 0x1) << MCU_GBL_CFG_SEC_POR_CTL__MCU_VDD_CORE_BYPASS_POS)
#define MCU_GBL_CFG_SEC_POR_CTL__MCU_VDD_CORE_BYPASS_CLEAR                                          	(~MCU_GBL_CFG_SEC_POR_CTL__MCU_VDD_CORE_BYPASS_MASK)

/* Register cfg_sec_CHIP_RST_CAUSE_STS */
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS_OFFSET                                                   	0x00000050
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS_SIZE                                                     	0x32

/* Field PAD_RST_STS definition */
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__PAD_RST_STS_POS                                         	0
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__PAD_RST_STS_WIDTH                                       	1
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__PAD_RST_STS_MASK                                        	(0x1 << MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__PAD_RST_STS_POS)
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__PAD_RST_STS_SET(x)                                      	(((x) & 0x1) << MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__PAD_RST_STS_POS)
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__PAD_RST_STS_CLEAR                                       	(~MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__PAD_RST_STS_MASK)

/* Field POR_RST_STS definition */
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__POR_RST_STS_POS                                         	1
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__POR_RST_STS_WIDTH                                       	1
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__POR_RST_STS_MASK                                        	(0x1 << MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__POR_RST_STS_POS)
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__POR_RST_STS_SET(x)                                      	(((x) & 0x1) << MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__POR_RST_STS_POS)
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__POR_RST_STS_CLEAR                                       	(~MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__POR_RST_STS_MASK)

/* Field SRST_STS definition */
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__SRST_STS_POS                                            	2
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__SRST_STS_WIDTH                                          	1
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__SRST_STS_MASK                                           	(0x1 << MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__SRST_STS_POS)
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__SRST_STS_SET(x)                                         	(((x) & 0x1) << MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__SRST_STS_POS)
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__SRST_STS_CLEAR                                          	(~MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__SRST_STS_MASK)

/* Field FAULT_RST_STS definition */
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__FAULT_RST_STS_POS                                       	3
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__FAULT_RST_STS_WIDTH                                     	1
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__FAULT_RST_STS_MASK                                      	(0x1 << MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__FAULT_RST_STS_POS)
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__FAULT_RST_STS_SET(x)                                    	(((x) & 0x1) << MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__FAULT_RST_STS_POS)
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__FAULT_RST_STS_CLEAR                                     	(~MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__FAULT_RST_STS_MASK)

/* Field MEMRET_RST_STS definition */
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__MEMRET_RST_STS_POS                                      	4
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__MEMRET_RST_STS_WIDTH                                    	1
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__MEMRET_RST_STS_MASK                                     	(0x1 << MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__MEMRET_RST_STS_POS)
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__MEMRET_RST_STS_SET(x)                                   	(((x) & 0x1) << MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__MEMRET_RST_STS_POS)
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__MEMRET_RST_STS_CLEAR                                    	(~MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__MEMRET_RST_STS_MASK)

/* Field FULLRET_RST_STS definition */
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__FULLRET_RST_STS_POS                                     	5
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__FULLRET_RST_STS_WIDTH                                   	1
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__FULLRET_RST_STS_MASK                                    	(0x1 << MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__FULLRET_RST_STS_POS)
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__FULLRET_RST_STS_SET(x)                                  	(((x) & 0x1) << MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__FULLRET_RST_STS_POS)
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__FULLRET_RST_STS_CLEAR                                   	(~MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__FULLRET_RST_STS_MASK)

/* Field STANDBY_RST_STS definition */
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__STANDBY_RST_STS_POS                                     	6
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__STANDBY_RST_STS_WIDTH                                   	1
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__STANDBY_RST_STS_MASK                                    	(0x1 << MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__STANDBY_RST_STS_POS)
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__STANDBY_RST_STS_SET(x)                                  	(((x) & 0x1) << MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__STANDBY_RST_STS_POS)
#define MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__STANDBY_RST_STS_CLEAR                                   	(~MCU_GBL_CFG_SEC_CHIP_RST_CAUSE_STS__STANDBY_RST_STS_MASK)

/* Register cfg_sec_mcu_otppwr_ctrl */
#define MCU_GBL_CFG_SEC_MCU_OTPPWR_CTRL_OFFSET                                                      	0x00000054
#define MCU_GBL_CFG_SEC_MCU_OTPPWR_CTRL_SIZE                                                        	0x32

/* Field VDD18_PWRSW_EN definition */
#define MCU_GBL_CFG_SEC_MCU_OTPPWR_CTRL__VDD18_PWRSW_EN_POS                                         	0
#define MCU_GBL_CFG_SEC_MCU_OTPPWR_CTRL__VDD18_PWRSW_EN_WIDTH                                       	1
#define MCU_GBL_CFG_SEC_MCU_OTPPWR_CTRL__VDD18_PWRSW_EN_MASK                                        	(0x1 << MCU_GBL_CFG_SEC_MCU_OTPPWR_CTRL__VDD18_PWRSW_EN_POS)
#define MCU_GBL_CFG_SEC_MCU_OTPPWR_CTRL__VDD18_PWRSW_EN_SET(x)                                      	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTPPWR_CTRL__VDD18_PWRSW_EN_POS)
#define MCU_GBL_CFG_SEC_MCU_OTPPWR_CTRL__VDD18_PWRSW_EN_CLEAR                                       	(~MCU_GBL_CFG_SEC_MCU_OTPPWR_CTRL__VDD18_PWRSW_EN_MASK)

/* Register cfg_sec_asoc_pwr_ctrl */
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL_OFFSET                                                        	0x00000058
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL_SIZE                                                          	0x32

/* Field MCU2ASOC_ISO_EN definition */
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__MCU2ASOC_ISO_EN_POS                                          	0
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__MCU2ASOC_ISO_EN_WIDTH                                        	1
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__MCU2ASOC_ISO_EN_MASK                                         	(0x1 << MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__MCU2ASOC_ISO_EN_POS)
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__MCU2ASOC_ISO_EN_SET(x)                                       	(((x) & 0x1) << MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__MCU2ASOC_ISO_EN_POS)
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__MCU2ASOC_ISO_EN_CLEAR                                        	(~MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__MCU2ASOC_ISO_EN_MASK)

/* Field ASOC2MCU_ISO_EN definition */
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC2MCU_ISO_EN_POS                                          	1
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC2MCU_ISO_EN_WIDTH                                        	1
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC2MCU_ISO_EN_MASK                                         	(0x1 << MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC2MCU_ISO_EN_POS)
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC2MCU_ISO_EN_SET(x)                                       	(((x) & 0x1) << MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC2MCU_ISO_EN_POS)
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC2MCU_ISO_EN_CLEAR                                        	(~MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC2MCU_ISO_EN_MASK)

/* Field ASOC_STICKY_RST definition */
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC_STICKY_RST_POS                                          	2
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC_STICKY_RST_WIDTH                                        	1
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC_STICKY_RST_MASK                                         	(0x1 << MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC_STICKY_RST_POS)
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC_STICKY_RST_SET(x)                                       	(((x) & 0x1) << MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC_STICKY_RST_POS)
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC_STICKY_RST_CLEAR                                        	(~MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC_STICKY_RST_MASK)

/* Field ASOC_CPU_STICKY_RST definition */
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC_CPU_STICKY_RST_POS                                      	3
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC_CPU_STICKY_RST_WIDTH                                    	1
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC_CPU_STICKY_RST_MASK                                     	(0x1 << MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC_CPU_STICKY_RST_POS)
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC_CPU_STICKY_RST_SET(x)                                   	(((x) & 0x1) << MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC_CPU_STICKY_RST_POS)
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC_CPU_STICKY_RST_CLEAR                                    	(~MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC_CPU_STICKY_RST_MASK)

/* Field ASOC1_STICKY_RST definition */
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC1_STICKY_RST_POS                                         	4
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC1_STICKY_RST_WIDTH                                       	1
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC1_STICKY_RST_MASK                                        	(0x1 << MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC1_STICKY_RST_POS)
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC1_STICKY_RST_SET(x)                                      	(((x) & 0x1) << MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC1_STICKY_RST_POS)
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC1_STICKY_RST_CLEAR                                       	(~MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC1_STICKY_RST_MASK)

/* Field ASOC1_CPU_STICKY_RST definition */
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC1_CPU_STICKY_RST_POS                                     	5
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC1_CPU_STICKY_RST_WIDTH                                   	1
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC1_CPU_STICKY_RST_MASK                                    	(0x1 << MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC1_CPU_STICKY_RST_POS)
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC1_CPU_STICKY_RST_SET(x)                                  	(((x) & 0x1) << MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC1_CPU_STICKY_RST_POS)
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC1_CPU_STICKY_RST_CLEAR                                   	(~MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC1_CPU_STICKY_RST_MASK)

/* Field SOC_SW_WAKE_REQ definition */
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__SOC_SW_WAKE_REQ_POS                                          	6
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__SOC_SW_WAKE_REQ_WIDTH                                        	8
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__SOC_SW_WAKE_REQ_MASK                                         	(0xff << MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__SOC_SW_WAKE_REQ_POS)
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__SOC_SW_WAKE_REQ_SET(x)                                       	(((x) & 0xff) << MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__SOC_SW_WAKE_REQ_POS)
#define MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__SOC_SW_WAKE_REQ_CLEAR                                        	(~MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__SOC_SW_WAKE_REQ_MASK)

/* Register cfg_sec_asoc_pwr_strs */
#define MCU_GBL_CFG_SEC_ASOC_PWR_STRS_OFFSET                                                        	0x0000005C
#define MCU_GBL_CFG_SEC_ASOC_PWR_STRS_SIZE                                                          	0x32

/* Field ASOC_PWR_OK definition */
#define MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC_PWR_OK_POS                                              	0
#define MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC_PWR_OK_WIDTH                                            	1
#define MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC_PWR_OK_MASK                                             	(0x1 << MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC_PWR_OK_POS)
#define MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC_PWR_OK_SET(x)                                           	(((x) & 0x1) << MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC_PWR_OK_POS)
#define MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC_PWR_OK_CLEAR                                            	(~MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC_PWR_OK_MASK)

/* Field ASOC_CLKRST_RDY definition */
#define MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC_CLKRST_RDY_POS                                          	1
#define MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC_CLKRST_RDY_WIDTH                                        	1
#define MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC_CLKRST_RDY_MASK                                         	(0x1 << MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC_CLKRST_RDY_POS)
#define MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC_CLKRST_RDY_SET(x)                                       	(((x) & 0x1) << MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC_CLKRST_RDY_POS)
#define MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC_CLKRST_RDY_CLEAR                                        	(~MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC_CLKRST_RDY_MASK)

/* Field ASOC1_CLKRST_RDY definition */
#define MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC1_CLKRST_RDY_POS                                         	2
#define MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC1_CLKRST_RDY_WIDTH                                       	1
#define MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC1_CLKRST_RDY_MASK                                        	(0x1 << MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC1_CLKRST_RDY_POS)
#define MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC1_CLKRST_RDY_SET(x)                                      	(((x) & 0x1) << MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC1_CLKRST_RDY_POS)
#define MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC1_CLKRST_RDY_CLEAR                                       	(~MCU_GBL_CFG_SEC_ASOC_PWR_STRS__ASOC1_CLKRST_RDY_MASK)

/* Field SOC_WAKE_ACK definition */
#define MCU_GBL_CFG_SEC_ASOC_PWR_STRS__SOC_WAKE_ACK_POS                                             	3
#define MCU_GBL_CFG_SEC_ASOC_PWR_STRS__SOC_WAKE_ACK_WIDTH                                           	8
#define MCU_GBL_CFG_SEC_ASOC_PWR_STRS__SOC_WAKE_ACK_MASK                                            	(0xff << MCU_GBL_CFG_SEC_ASOC_PWR_STRS__SOC_WAKE_ACK_POS)
#define MCU_GBL_CFG_SEC_ASOC_PWR_STRS__SOC_WAKE_ACK_SET(x)                                          	(((x) & 0xff) << MCU_GBL_CFG_SEC_ASOC_PWR_STRS__SOC_WAKE_ACK_POS)
#define MCU_GBL_CFG_SEC_ASOC_PWR_STRS__SOC_WAKE_ACK_CLEAR                                           	(~MCU_GBL_CFG_SEC_ASOC_PWR_STRS__SOC_WAKE_ACK_MASK)

/* Register cfg_sec_mcu_io_retctrl */
#define MCU_GBL_CFG_SEC_MCU_IO_RETCTRL_OFFSET                                                       	0x00000060
#define MCU_GBL_CFG_SEC_MCU_IO_RETCTRL_SIZE                                                         	0x32

/* Field IO_RTE_CTRL definition */
#define MCU_GBL_CFG_SEC_MCU_IO_RETCTRL__IO_RTE_CTRL_POS                                             	0
#define MCU_GBL_CFG_SEC_MCU_IO_RETCTRL__IO_RTE_CTRL_WIDTH                                           	1
#define MCU_GBL_CFG_SEC_MCU_IO_RETCTRL__IO_RTE_CTRL_MASK                                            	(0x1 << MCU_GBL_CFG_SEC_MCU_IO_RETCTRL__IO_RTE_CTRL_POS)
#define MCU_GBL_CFG_SEC_MCU_IO_RETCTRL__IO_RTE_CTRL_SET(x)                                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_IO_RETCTRL__IO_RTE_CTRL_POS)
#define MCU_GBL_CFG_SEC_MCU_IO_RETCTRL__IO_RTE_CTRL_CLEAR                                           	(~MCU_GBL_CFG_SEC_MCU_IO_RETCTRL__IO_RTE_CTRL_MASK)

/* Register cfg_sec_sw_generic0 */
#define MCU_GBL_CFG_SEC_SW_GENERIC0_OFFSET                                                          	0x00000080
#define MCU_GBL_CFG_SEC_SW_GENERIC0_SIZE                                                            	0x32

/* Field SWREG0 definition */
#define MCU_GBL_CFG_SEC_SW_GENERIC0__SWREG0_POS                                                     	0
#define MCU_GBL_CFG_SEC_SW_GENERIC0__SWREG0_WIDTH                                                   	32
#define MCU_GBL_CFG_SEC_SW_GENERIC0__SWREG0_MASK                                                    	(0xffffffff << MCU_GBL_CFG_SEC_SW_GENERIC0__SWREG0_POS)
#define MCU_GBL_CFG_SEC_SW_GENERIC0__SWREG0_SET(x)                                                  	(((x) & 0xffffffff) << MCU_GBL_CFG_SEC_SW_GENERIC0__SWREG0_POS)
#define MCU_GBL_CFG_SEC_SW_GENERIC0__SWREG0_CLEAR                                                   	(~MCU_GBL_CFG_SEC_SW_GENERIC0__SWREG0_MASK)

/* Register cfg_sec_sw_generic1 */
#define MCU_GBL_CFG_SEC_SW_GENERIC1_OFFSET                                                          	0x00000084
#define MCU_GBL_CFG_SEC_SW_GENERIC1_SIZE                                                            	0x32

/* Field SWREG1 definition */
#define MCU_GBL_CFG_SEC_SW_GENERIC1__SWREG1_POS                                                     	0
#define MCU_GBL_CFG_SEC_SW_GENERIC1__SWREG1_WIDTH                                                   	32
#define MCU_GBL_CFG_SEC_SW_GENERIC1__SWREG1_MASK                                                    	(0xffffffff << MCU_GBL_CFG_SEC_SW_GENERIC1__SWREG1_POS)
#define MCU_GBL_CFG_SEC_SW_GENERIC1__SWREG1_SET(x)                                                  	(((x) & 0xffffffff) << MCU_GBL_CFG_SEC_SW_GENERIC1__SWREG1_POS)
#define MCU_GBL_CFG_SEC_SW_GENERIC1__SWREG1_CLEAR                                                   	(~MCU_GBL_CFG_SEC_SW_GENERIC1__SWREG1_MASK)

/* Register cfg_sec_sw_generic2 */
#define MCU_GBL_CFG_SEC_SW_GENERIC2_OFFSET                                                          	0x00000088
#define MCU_GBL_CFG_SEC_SW_GENERIC2_SIZE                                                            	0x32

/* Field SWREG2 definition */
#define MCU_GBL_CFG_SEC_SW_GENERIC2__SWREG2_POS                                                     	0
#define MCU_GBL_CFG_SEC_SW_GENERIC2__SWREG2_WIDTH                                                   	32
#define MCU_GBL_CFG_SEC_SW_GENERIC2__SWREG2_MASK                                                    	(0xffffffff << MCU_GBL_CFG_SEC_SW_GENERIC2__SWREG2_POS)
#define MCU_GBL_CFG_SEC_SW_GENERIC2__SWREG2_SET(x)                                                  	(((x) & 0xffffffff) << MCU_GBL_CFG_SEC_SW_GENERIC2__SWREG2_POS)
#define MCU_GBL_CFG_SEC_SW_GENERIC2__SWREG2_CLEAR                                                   	(~MCU_GBL_CFG_SEC_SW_GENERIC2__SWREG2_MASK)

/* Register cfg_sec_sw_generic3 */
#define MCU_GBL_CFG_SEC_SW_GENERIC3_OFFSET                                                          	0x0000008C
#define MCU_GBL_CFG_SEC_SW_GENERIC3_SIZE                                                            	0x32

/* Field SWREG3 definition */
#define MCU_GBL_CFG_SEC_SW_GENERIC3__SWREG3_POS                                                     	0
#define MCU_GBL_CFG_SEC_SW_GENERIC3__SWREG3_WIDTH                                                   	32
#define MCU_GBL_CFG_SEC_SW_GENERIC3__SWREG3_MASK                                                    	(0xffffffff << MCU_GBL_CFG_SEC_SW_GENERIC3__SWREG3_POS)
#define MCU_GBL_CFG_SEC_SW_GENERIC3__SWREG3_SET(x)                                                  	(((x) & 0xffffffff) << MCU_GBL_CFG_SEC_SW_GENERIC3__SWREG3_POS)
#define MCU_GBL_CFG_SEC_SW_GENERIC3__SWREG3_CLEAR                                                   	(~MCU_GBL_CFG_SEC_SW_GENERIC3__SWREG3_MASK)

/* Register cfg_sec_FPGAR */
#define MCU_GBL_CFG_SEC_FPGAR_OFFSET                                                                	0x000000F0
#define MCU_GBL_CFG_SEC_FPGAR_SIZE                                                                  	0x32

/* Field FPGAR definition */
#define MCU_GBL_CFG_SEC_FPGAR__FPGAR_POS                                                            	0
#define MCU_GBL_CFG_SEC_FPGAR__FPGAR_WIDTH                                                          	32
#define MCU_GBL_CFG_SEC_FPGAR__FPGAR_MASK                                                           	(0xffffffff << MCU_GBL_CFG_SEC_FPGAR__FPGAR_POS)
#define MCU_GBL_CFG_SEC_FPGAR__FPGAR_SET(x)                                                         	(((x) & 0xffffffff) << MCU_GBL_CFG_SEC_FPGAR__FPGAR_POS)
#define MCU_GBL_CFG_SEC_FPGAR__FPGAR_CLEAR                                                          	(~MCU_GBL_CFG_SEC_FPGAR__FPGAR_MASK)

/* Register cfg_sec_FPGARW */
#define MCU_GBL_CFG_SEC_FPGARW_OFFSET                                                               	0x000000F4
#define MCU_GBL_CFG_SEC_FPGARW_SIZE                                                                 	0x32

/* Field FPGARW definition */
#define MCU_GBL_CFG_SEC_FPGARW__FPGARW_POS                                                          	0
#define MCU_GBL_CFG_SEC_FPGARW__FPGARW_WIDTH                                                        	32
#define MCU_GBL_CFG_SEC_FPGARW__FPGARW_MASK                                                         	(0xffffffff << MCU_GBL_CFG_SEC_FPGARW__FPGARW_POS)
#define MCU_GBL_CFG_SEC_FPGARW__FPGARW_SET(x)                                                       	(((x) & 0xffffffff) << MCU_GBL_CFG_SEC_FPGARW__FPGARW_POS)
#define MCU_GBL_CFG_SEC_FPGARW__FPGARW_CLEAR                                                        	(~MCU_GBL_CFG_SEC_FPGARW__FPGARW_MASK)

/* Register cfg_sec_mcu_gbl_int_en */
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_EN_OFFSET                                                       	0x000000F8
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_EN_SIZE                                                         	0x32

/* Field AUDIO_MUTE definition */
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__AUDIO_MUTE_POS                                              	0
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__AUDIO_MUTE_WIDTH                                            	2
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__AUDIO_MUTE_MASK                                             	(0x3 << MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__AUDIO_MUTE_POS)
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__AUDIO_MUTE_SET(x)                                           	(((x) & 0x3) << MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__AUDIO_MUTE_POS)
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__AUDIO_MUTE_CLEAR                                            	(~MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__AUDIO_MUTE_MASK)

/* Field CANFD0_TRIG_EVENT definition */
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__CANFD0_TRIG_EVENT_POS                                       	2
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__CANFD0_TRIG_EVENT_WIDTH                                     	1
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__CANFD0_TRIG_EVENT_MASK                                      	(0x1 << MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__CANFD0_TRIG_EVENT_POS)
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__CANFD0_TRIG_EVENT_SET(x)                                    	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__CANFD0_TRIG_EVENT_POS)
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__CANFD0_TRIG_EVENT_CLEAR                                     	(~MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__CANFD0_TRIG_EVENT_MASK)

/* Field CANFD1_TRIG_EVENT definition */
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__CANFD1_TRIG_EVENT_POS                                       	3
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__CANFD1_TRIG_EVENT_WIDTH                                     	1
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__CANFD1_TRIG_EVENT_MASK                                      	(0x1 << MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__CANFD1_TRIG_EVENT_POS)
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__CANFD1_TRIG_EVENT_SET(x)                                    	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__CANFD1_TRIG_EVENT_POS)
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__CANFD1_TRIG_EVENT_CLEAR                                     	(~MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__CANFD1_TRIG_EVENT_MASK)

/* Field ADC_TRIG_EVENT definition */
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__ADC_TRIG_EVENT_POS                                          	4
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__ADC_TRIG_EVENT_WIDTH                                        	1
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__ADC_TRIG_EVENT_MASK                                         	(0x1 << MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__ADC_TRIG_EVENT_POS)
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__ADC_TRIG_EVENT_SET(x)                                       	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__ADC_TRIG_EVENT_POS)
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__ADC_TRIG_EVENT_CLEAR                                        	(~MCU_GBL_CFG_SEC_MCU_GBL_INT_EN__ADC_TRIG_EVENT_MASK)

/* Register cfg_sec_mcu_gbl_int_sts */
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_STS_OFFSET                                                      	0x000000FC
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_STS_SIZE                                                        	0x32

/* Field AUDIO_MUTE definition */
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__AUDIO_MUTE_POS                                             	0
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__AUDIO_MUTE_WIDTH                                           	2
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__AUDIO_MUTE_MASK                                            	(0x3 << MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__AUDIO_MUTE_POS)
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__AUDIO_MUTE_SET(x)                                          	(((x) & 0x3) << MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__AUDIO_MUTE_POS)
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__AUDIO_MUTE_CLEAR                                           	(~MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__AUDIO_MUTE_MASK)

/* Field CANFD0_TRIG_EVENT definition */
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__CANFD0_TRIG_EVENT_POS                                      	2
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__CANFD0_TRIG_EVENT_WIDTH                                    	1
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__CANFD0_TRIG_EVENT_MASK                                     	(0x1 << MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__CANFD0_TRIG_EVENT_POS)
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__CANFD0_TRIG_EVENT_SET(x)                                   	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__CANFD0_TRIG_EVENT_POS)
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__CANFD0_TRIG_EVENT_CLEAR                                    	(~MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__CANFD0_TRIG_EVENT_MASK)

/* Field CANFD1_TRIG_EVENT definition */
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__CANFD1_TRIG_EVENT_POS                                      	3
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__CANFD1_TRIG_EVENT_WIDTH                                    	1
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__CANFD1_TRIG_EVENT_MASK                                     	(0x1 << MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__CANFD1_TRIG_EVENT_POS)
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__CANFD1_TRIG_EVENT_SET(x)                                   	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__CANFD1_TRIG_EVENT_POS)
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__CANFD1_TRIG_EVENT_CLEAR                                    	(~MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__CANFD1_TRIG_EVENT_MASK)

/* Field ADC_TRIG_EVENT definition */
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__ADC_TRIG_EVENT_POS                                         	4
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__ADC_TRIG_EVENT_WIDTH                                       	1
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__ADC_TRIG_EVENT_MASK                                        	(0x1 << MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__ADC_TRIG_EVENT_POS)
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__ADC_TRIG_EVENT_SET(x)                                      	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__ADC_TRIG_EVENT_POS)
#define MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__ADC_TRIG_EVENT_CLEAR                                       	(~MCU_GBL_CFG_SEC_MCU_GBL_INT_STS__ADC_TRIG_EVENT_MASK)

/* Register cfg_sec_mem */
#define MCU_GBL_CFG_SEC_MEM_OFFSET                                                                  	0x00000200
#define MCU_GBL_CFG_SEC_MEM_SIZE                                                                    	0x32

/* Field MEMORY definition */
#define MCU_GBL_CFG_SEC_MEM__MEMORY_POS                                                             	0
#define MCU_GBL_CFG_SEC_MEM__MEMORY_WIDTH                                                           	32
#define MCU_GBL_CFG_SEC_MEM__MEMORY_MASK                                                            	(0xffffffff << MCU_GBL_CFG_SEC_MEM__MEMORY_POS)
#define MCU_GBL_CFG_SEC_MEM__MEMORY_SET(x)                                                          	(((x) & 0xffffffff) << MCU_GBL_CFG_SEC_MEM__MEMORY_POS)
#define MCU_GBL_CFG_SEC_MEM__MEMORY_CLEAR                                                           	(~MCU_GBL_CFG_SEC_MEM__MEMORY_MASK)

/* Register cfg_sec_mcu_pll_ctrl */
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL_OFFSET                                                         	0x00000300
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL_SIZE                                                           	0x32

/* Field PLL_OUT_DIV definition */
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_DIV_POS                                               	0
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_DIV_WIDTH                                             	4
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_DIV_MASK                                              	(0xf << MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_DIV_POS)
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_DIV_SET(x)                                            	(((x) & 0xf) << MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_DIV_POS)
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_DIV_CLEAR                                             	(~MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_DIV_MASK)

/* Field PLL_OUT_DIV_UPDATE definition */
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_DIV_UPDATE_POS                                        	4
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_DIV_UPDATE_WIDTH                                      	1
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_DIV_UPDATE_MASK                                       	(0x1 << MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_DIV_UPDATE_POS)
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_DIV_UPDATE_SET(x)                                     	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_DIV_UPDATE_POS)
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_DIV_UPDATE_CLEAR                                      	(~MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_DIV_UPDATE_MASK)

/* Field PLL_OUT_DIV_EN definition */
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_DIV_EN_POS                                            	5
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_DIV_EN_WIDTH                                          	1
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_DIV_EN_MASK                                           	(0x1 << MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_DIV_EN_POS)
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_DIV_EN_SET(x)                                         	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_DIV_EN_POS)
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_DIV_EN_CLEAR                                          	(~MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_DIV_EN_MASK)

/* Field PLL_OUT_SEL definition */
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_SEL_POS                                               	6
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_SEL_WIDTH                                             	1
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_SEL_MASK                                              	(0x1 << MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_SEL_POS)
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_SEL_SET(x)                                            	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_SEL_POS)
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_SEL_CLEAR                                             	(~MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_OUT_SEL_MASK)

/* Field PLL_BYP_MUX_SEL definition */
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_BYP_MUX_SEL_POS                                           	7
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_BYP_MUX_SEL_WIDTH                                         	1
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_BYP_MUX_SEL_MASK                                          	(0x1 << MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_BYP_MUX_SEL_POS)
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_BYP_MUX_SEL_SET(x)                                        	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_BYP_MUX_SEL_POS)
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_BYP_MUX_SEL_CLEAR                                         	(~MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_BYP_MUX_SEL_MASK)

/* Field PLL_REF_SEL definition */
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_REF_SEL_POS                                               	8
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_REF_SEL_WIDTH                                             	1
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_REF_SEL_MASK                                              	(0x1 << MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_REF_SEL_POS)
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_REF_SEL_SET(x)                                            	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_REF_SEL_POS)
#define MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_REF_SEL_CLEAR                                             	(~MCU_GBL_CFG_SEC_MCU_PLL_CTRL__PLL_REF_SEL_MASK)

/* Register cfg_sec_mcu_io_pll_ctrl */
#define MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL_OFFSET                                                      	0x00000304
#define MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL_SIZE                                                        	0x32

/* Field PLL_OUT_DIV definition */
#define MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_DIV_POS                                            	0
#define MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_DIV_WIDTH                                          	4
#define MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_DIV_MASK                                           	(0xf << MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_DIV_POS)
#define MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_DIV_SET(x)                                         	(((x) & 0xf) << MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_DIV_POS)
#define MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_DIV_CLEAR                                          	(~MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_DIV_MASK)

/* Field PLL_OUT_DIV_UPDATE definition */
#define MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_DIV_UPDATE_POS                                     	4
#define MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_DIV_UPDATE_WIDTH                                   	1
#define MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_DIV_UPDATE_MASK                                    	(0x1 << MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_DIV_UPDATE_POS)
#define MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_DIV_UPDATE_SET(x)                                  	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_DIV_UPDATE_POS)
#define MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_DIV_UPDATE_CLEAR                                   	(~MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_DIV_UPDATE_MASK)

/* Field PLL_OUT_DIV_EN definition */
#define MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_DIV_EN_POS                                         	5
#define MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_DIV_EN_WIDTH                                       	1
#define MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_DIV_EN_MASK                                        	(0x1 << MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_DIV_EN_POS)
#define MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_DIV_EN_SET(x)                                      	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_DIV_EN_POS)
#define MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_DIV_EN_CLEAR                                       	(~MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_DIV_EN_MASK)

/* Field PLL_OUT_SEL definition */
#define MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_SEL_POS                                            	6
#define MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_SEL_WIDTH                                          	1
#define MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_SEL_MASK                                           	(0x1 << MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_SEL_POS)
#define MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_SEL_SET(x)                                         	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_SEL_POS)
#define MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_SEL_CLEAR                                          	(~MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_OUT_SEL_MASK)

/* Field PLL_BYP_MUX_SEL definition */
#define MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_BYP_MUX_SEL_POS                                        	7
#define MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_BYP_MUX_SEL_WIDTH                                      	1
#define MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_BYP_MUX_SEL_MASK                                       	(0x1 << MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_BYP_MUX_SEL_POS)
#define MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_BYP_MUX_SEL_SET(x)                                     	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_BYP_MUX_SEL_POS)
#define MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_BYP_MUX_SEL_CLEAR                                      	(~MCU_GBL_CFG_SEC_MCU_IO_PLL_CTRL__PLL_BYP_MUX_SEL_MASK)

/* Register cfg_sec_mcu_hfrcosc_ctrl */
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL_OFFSET                                                     	0x00000308
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL_SIZE                                                       	0x32

/* Field HFRC_EN definition */
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_EN_POS                                               	0
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_EN_WIDTH                                             	1
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_EN_MASK                                              	(0x1 << MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_EN_POS)
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_EN_SET(x)                                            	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_EN_POS)
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_EN_CLEAR                                             	(~MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_EN_MASK)

/* Field HFRC_MODE definition */
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_MODE_POS                                             	1
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_MODE_WIDTH                                           	1
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_MODE_MASK                                            	(0x1 << MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_MODE_POS)
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_MODE_SET(x)                                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_MODE_POS)
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_MODE_CLEAR                                           	(~MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_MODE_MASK)

/* Field HFRC_TRIM definition */
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_TRIM_POS                                             	2
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_TRIM_WIDTH                                           	8
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_TRIM_MASK                                            	(0xff << MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_TRIM_POS)
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_TRIM_SET(x)                                          	(((x) & 0xff) << MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_TRIM_POS)
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_TRIM_CLEAR                                           	(~MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_TRIM_MASK)

/* Field HFRC_CTRL definition */
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_CTRL_POS                                             	10
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_CTRL_WIDTH                                           	8
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_CTRL_MASK                                            	(0xff << MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_CTRL_POS)
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_CTRL_SET(x)                                          	(((x) & 0xff) << MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_CTRL_POS)
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_CTRL_CLEAR                                           	(~MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_CTRL_MASK)

/* Field RCBIAS_CTRL definition */
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__RCBIAS_CTRL_POS                                           	18
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__RCBIAS_CTRL_WIDTH                                         	8
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__RCBIAS_CTRL_MASK                                          	(0xff << MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__RCBIAS_CTRL_POS)
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__RCBIAS_CTRL_SET(x)                                        	(((x) & 0xff) << MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__RCBIAS_CTRL_POS)
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__RCBIAS_CTRL_CLEAR                                         	(~MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__RCBIAS_CTRL_MASK)

/* Field HFRC_TRIM_CHNG definition */
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_TRIM_CHNG_POS                                        	26
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_TRIM_CHNG_WIDTH                                      	1
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_TRIM_CHNG_MASK                                       	(0x1 << MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_TRIM_CHNG_POS)
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_TRIM_CHNG_SET(x)                                     	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_TRIM_CHNG_POS)
#define MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_TRIM_CHNG_CLEAR                                      	(~MCU_GBL_CFG_SEC_MCU_HFRCOSC_CTRL__HFRC_TRIM_CHNG_MASK)

/* Register cfg_sec_mcu_lfrcosc_ctrl */
#define MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL_OFFSET                                                     	0x0000030C
#define MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL_SIZE                                                       	0x32

/* Field LFRC_EN definition */
#define MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_EN_POS                                               	0
#define MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_EN_WIDTH                                             	1
#define MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_EN_MASK                                              	(0x1 << MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_EN_POS)
#define MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_EN_SET(x)                                            	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_EN_POS)
#define MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_EN_CLEAR                                             	(~MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_EN_MASK)

/* Field LFRC_TRIM definition */
#define MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_TRIM_POS                                             	1
#define MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_TRIM_WIDTH                                           	8
#define MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_TRIM_MASK                                            	(0xff << MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_TRIM_POS)
#define MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_TRIM_SET(x)                                          	(((x) & 0xff) << MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_TRIM_POS)
#define MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_TRIM_CLEAR                                           	(~MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_TRIM_MASK)

/* Field LFRC_CTRL definition */
#define MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_CTRL_POS                                             	9
#define MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_CTRL_WIDTH                                           	8
#define MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_CTRL_MASK                                            	(0xff << MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_CTRL_POS)
#define MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_CTRL_SET(x)                                          	(((x) & 0xff) << MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_CTRL_POS)
#define MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_CTRL_CLEAR                                           	(~MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_CTRL_MASK)

/* Field LFRC_TRIM_CHNG definition */
#define MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_TRIM_CHNG_POS                                        	17
#define MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_TRIM_CHNG_WIDTH                                      	1
#define MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_TRIM_CHNG_MASK                                       	(0x1 << MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_TRIM_CHNG_POS)
#define MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_TRIM_CHNG_SET(x)                                     	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_TRIM_CHNG_POS)
#define MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_TRIM_CHNG_CLEAR                                      	(~MCU_GBL_CFG_SEC_MCU_LFRCOSC_CTRL__LFRC_TRIM_CHNG_MASK)

/* Register cfg_sec_mcu_lfclk_ctrl */
#define MCU_GBL_CFG_SEC_MCU_LFCLK_CTRL_OFFSET                                                       	0x00000310
#define MCU_GBL_CFG_SEC_MCU_LFCLK_CTRL_SIZE                                                         	0x32

/* Field SLOW_CLK_SEL definition */
#define MCU_GBL_CFG_SEC_MCU_LFCLK_CTRL__SLOW_CLK_SEL_POS                                            	0
#define MCU_GBL_CFG_SEC_MCU_LFCLK_CTRL__SLOW_CLK_SEL_WIDTH                                          	1
#define MCU_GBL_CFG_SEC_MCU_LFCLK_CTRL__SLOW_CLK_SEL_MASK                                           	(0x1 << MCU_GBL_CFG_SEC_MCU_LFCLK_CTRL__SLOW_CLK_SEL_POS)
#define MCU_GBL_CFG_SEC_MCU_LFCLK_CTRL__SLOW_CLK_SEL_SET(x)                                         	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_LFCLK_CTRL__SLOW_CLK_SEL_POS)
#define MCU_GBL_CFG_SEC_MCU_LFCLK_CTRL__SLOW_CLK_SEL_CLEAR                                          	(~MCU_GBL_CFG_SEC_MCU_LFCLK_CTRL__SLOW_CLK_SEL_MASK)

/* Register cfg_sec_mcu_rcosc_sts */
#define MCU_GBL_CFG_SEC_MCU_RCOSC_STS_OFFSET                                                        	0x00000314
#define MCU_GBL_CFG_SEC_MCU_RCOSC_STS_SIZE                                                          	0x32

/* Field HFRC_CLK_VALID definition */
#define MCU_GBL_CFG_SEC_MCU_RCOSC_STS__HFRC_CLK_VALID_POS                                           	0
#define MCU_GBL_CFG_SEC_MCU_RCOSC_STS__HFRC_CLK_VALID_WIDTH                                         	1
#define MCU_GBL_CFG_SEC_MCU_RCOSC_STS__HFRC_CLK_VALID_MASK                                          	(0x1 << MCU_GBL_CFG_SEC_MCU_RCOSC_STS__HFRC_CLK_VALID_POS)
#define MCU_GBL_CFG_SEC_MCU_RCOSC_STS__HFRC_CLK_VALID_SET(x)                                        	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_RCOSC_STS__HFRC_CLK_VALID_POS)
#define MCU_GBL_CFG_SEC_MCU_RCOSC_STS__HFRC_CLK_VALID_CLEAR                                         	(~MCU_GBL_CFG_SEC_MCU_RCOSC_STS__HFRC_CLK_VALID_MASK)

/* Field LFRC_CLK_VALID definition */
#define MCU_GBL_CFG_SEC_MCU_RCOSC_STS__LFRC_CLK_VALID_POS                                           	1
#define MCU_GBL_CFG_SEC_MCU_RCOSC_STS__LFRC_CLK_VALID_WIDTH                                         	1
#define MCU_GBL_CFG_SEC_MCU_RCOSC_STS__LFRC_CLK_VALID_MASK                                          	(0x1 << MCU_GBL_CFG_SEC_MCU_RCOSC_STS__LFRC_CLK_VALID_POS)
#define MCU_GBL_CFG_SEC_MCU_RCOSC_STS__LFRC_CLK_VALID_SET(x)                                        	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_RCOSC_STS__LFRC_CLK_VALID_POS)
#define MCU_GBL_CFG_SEC_MCU_RCOSC_STS__LFRC_CLK_VALID_CLEAR                                         	(~MCU_GBL_CFG_SEC_MCU_RCOSC_STS__LFRC_CLK_VALID_MASK)

/* Field HFRCOSC_FAILSAFE_ACTIVE definition */
#define MCU_GBL_CFG_SEC_MCU_RCOSC_STS__HFRCOSC_FAILSAFE_ACTIVE_POS                                  	2
#define MCU_GBL_CFG_SEC_MCU_RCOSC_STS__HFRCOSC_FAILSAFE_ACTIVE_WIDTH                                	1
#define MCU_GBL_CFG_SEC_MCU_RCOSC_STS__HFRCOSC_FAILSAFE_ACTIVE_MASK                                 	(0x1 << MCU_GBL_CFG_SEC_MCU_RCOSC_STS__HFRCOSC_FAILSAFE_ACTIVE_POS)
#define MCU_GBL_CFG_SEC_MCU_RCOSC_STS__HFRCOSC_FAILSAFE_ACTIVE_SET(x)                               	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_RCOSC_STS__HFRCOSC_FAILSAFE_ACTIVE_POS)
#define MCU_GBL_CFG_SEC_MCU_RCOSC_STS__HFRCOSC_FAILSAFE_ACTIVE_CLEAR                                	(~MCU_GBL_CFG_SEC_MCU_RCOSC_STS__HFRCOSC_FAILSAFE_ACTIVE_MASK)

/* Register cfg_sec_mcu_clkout_ctrl */
#define MCU_GBL_CFG_SEC_MCU_CLKOUT_CTRL_OFFSET                                                      	0x00000318
#define MCU_GBL_CFG_SEC_MCU_CLKOUT_CTRL_SIZE                                                        	0x32

/* Field CLKOUT_SEL definition */
#define MCU_GBL_CFG_SEC_MCU_CLKOUT_CTRL__CLKOUT_SEL_POS                                             	0
#define MCU_GBL_CFG_SEC_MCU_CLKOUT_CTRL__CLKOUT_SEL_WIDTH                                           	3
#define MCU_GBL_CFG_SEC_MCU_CLKOUT_CTRL__CLKOUT_SEL_MASK                                            	(0x7 << MCU_GBL_CFG_SEC_MCU_CLKOUT_CTRL__CLKOUT_SEL_POS)
#define MCU_GBL_CFG_SEC_MCU_CLKOUT_CTRL__CLKOUT_SEL_SET(x)                                          	(((x) & 0x7) << MCU_GBL_CFG_SEC_MCU_CLKOUT_CTRL__CLKOUT_SEL_POS)
#define MCU_GBL_CFG_SEC_MCU_CLKOUT_CTRL__CLKOUT_SEL_CLEAR                                           	(~MCU_GBL_CFG_SEC_MCU_CLKOUT_CTRL__CLKOUT_SEL_MASK)

/* Field HFXTAL_CLK_REQ definition */
#define MCU_GBL_CFG_SEC_MCU_CLKOUT_CTRL__HFXTAL_CLK_REQ_POS                                         	3
#define MCU_GBL_CFG_SEC_MCU_CLKOUT_CTRL__HFXTAL_CLK_REQ_WIDTH                                       	1
#define MCU_GBL_CFG_SEC_MCU_CLKOUT_CTRL__HFXTAL_CLK_REQ_MASK                                        	(0x1 << MCU_GBL_CFG_SEC_MCU_CLKOUT_CTRL__HFXTAL_CLK_REQ_POS)
#define MCU_GBL_CFG_SEC_MCU_CLKOUT_CTRL__HFXTAL_CLK_REQ_SET(x)                                      	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_CLKOUT_CTRL__HFXTAL_CLK_REQ_POS)
#define MCU_GBL_CFG_SEC_MCU_CLKOUT_CTRL__HFXTAL_CLK_REQ_CLEAR                                       	(~MCU_GBL_CFG_SEC_MCU_CLKOUT_CTRL__HFXTAL_CLK_REQ_MASK)

/* Field LPXTAL_CLK_REQ definition */
#define MCU_GBL_CFG_SEC_MCU_CLKOUT_CTRL__LPXTAL_CLK_REQ_POS                                         	4
#define MCU_GBL_CFG_SEC_MCU_CLKOUT_CTRL__LPXTAL_CLK_REQ_WIDTH                                       	1
#define MCU_GBL_CFG_SEC_MCU_CLKOUT_CTRL__LPXTAL_CLK_REQ_MASK                                        	(0x1 << MCU_GBL_CFG_SEC_MCU_CLKOUT_CTRL__LPXTAL_CLK_REQ_POS)
#define MCU_GBL_CFG_SEC_MCU_CLKOUT_CTRL__LPXTAL_CLK_REQ_SET(x)                                      	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_CLKOUT_CTRL__LPXTAL_CLK_REQ_POS)
#define MCU_GBL_CFG_SEC_MCU_CLKOUT_CTRL__LPXTAL_CLK_REQ_CLEAR                                       	(~MCU_GBL_CFG_SEC_MCU_CLKOUT_CTRL__LPXTAL_CLK_REQ_MASK)

/* Register cfg_sec_reset_trigger */
#define MCU_GBL_CFG_SEC_RESET_TRIGGER_OFFSET                                                        	0x00000400
#define MCU_GBL_CFG_SEC_RESET_TRIGGER_SIZE                                                          	0x32

/* Field CHIPRESET definition */
#define MCU_GBL_CFG_SEC_RESET_TRIGGER__CHIPRESET_POS                                                	0
#define MCU_GBL_CFG_SEC_RESET_TRIGGER__CHIPRESET_WIDTH                                              	1
#define MCU_GBL_CFG_SEC_RESET_TRIGGER__CHIPRESET_MASK                                               	(0x1 << MCU_GBL_CFG_SEC_RESET_TRIGGER__CHIPRESET_POS)
#define MCU_GBL_CFG_SEC_RESET_TRIGGER__CHIPRESET_SET(x)                                             	(((x) & 0x1) << MCU_GBL_CFG_SEC_RESET_TRIGGER__CHIPRESET_POS)
#define MCU_GBL_CFG_SEC_RESET_TRIGGER__CHIPRESET_CLEAR                                              	(~MCU_GBL_CFG_SEC_RESET_TRIGGER__CHIPRESET_MASK)

/* Register cfg_sec_reset_status */
#define MCU_GBL_CFG_SEC_RESET_STATUS_OFFSET                                                         	0x00000404
#define MCU_GBL_CFG_SEC_RESET_STATUS_SIZE                                                           	0x32

/* Field CHIPRESETSTATUS definition */
#define MCU_GBL_CFG_SEC_RESET_STATUS__CHIPRESETSTATUS_POS                                           	0
#define MCU_GBL_CFG_SEC_RESET_STATUS__CHIPRESETSTATUS_WIDTH                                         	1
#define MCU_GBL_CFG_SEC_RESET_STATUS__CHIPRESETSTATUS_MASK                                          	(0x1 << MCU_GBL_CFG_SEC_RESET_STATUS__CHIPRESETSTATUS_POS)
#define MCU_GBL_CFG_SEC_RESET_STATUS__CHIPRESETSTATUS_SET(x)                                        	(((x) & 0x1) << MCU_GBL_CFG_SEC_RESET_STATUS__CHIPRESETSTATUS_POS)
#define MCU_GBL_CFG_SEC_RESET_STATUS__CHIPRESETSTATUS_CLEAR                                         	(~MCU_GBL_CFG_SEC_RESET_STATUS__CHIPRESETSTATUS_MASK)

/* Register cfg_sec_chip_rst_tracker1 */
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER1_OFFSET                                                    	0x00000408
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER1_SIZE                                                      	0x32

/* Field VALUE definition */
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER1__VALUE_POS                                                	0
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER1__VALUE_WIDTH                                              	32
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER1__VALUE_MASK                                               	(0xffffffff << MCU_GBL_CFG_SEC_CHIP_RST_TRACKER1__VALUE_POS)
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER1__VALUE_SET(x)                                             	(((x) & 0xffffffff) << MCU_GBL_CFG_SEC_CHIP_RST_TRACKER1__VALUE_POS)
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER1__VALUE_CLEAR                                              	(~MCU_GBL_CFG_SEC_CHIP_RST_TRACKER1__VALUE_MASK)

/* Register cfg_sec_chip_rst_tracker2 */
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER2_OFFSET                                                    	0x0000040C
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER2_SIZE                                                      	0x32

/* Field VALUE definition */
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER2__VALUE_POS                                                	0
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER2__VALUE_WIDTH                                              	32
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER2__VALUE_MASK                                               	(0xffffffff << MCU_GBL_CFG_SEC_CHIP_RST_TRACKER2__VALUE_POS)
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER2__VALUE_SET(x)                                             	(((x) & 0xffffffff) << MCU_GBL_CFG_SEC_CHIP_RST_TRACKER2__VALUE_POS)
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER2__VALUE_CLEAR                                              	(~MCU_GBL_CFG_SEC_CHIP_RST_TRACKER2__VALUE_MASK)

/* Register cfg_sec_chip_rst_tracker3 */
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER3_OFFSET                                                    	0x00000410
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER3_SIZE                                                      	0x32

/* Field VALUE definition */
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER3__VALUE_POS                                                	0
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER3__VALUE_WIDTH                                              	32
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER3__VALUE_MASK                                               	(0xffffffff << MCU_GBL_CFG_SEC_CHIP_RST_TRACKER3__VALUE_POS)
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER3__VALUE_SET(x)                                             	(((x) & 0xffffffff) << MCU_GBL_CFG_SEC_CHIP_RST_TRACKER3__VALUE_POS)
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER3__VALUE_CLEAR                                              	(~MCU_GBL_CFG_SEC_CHIP_RST_TRACKER3__VALUE_MASK)

/* Register cfg_sec_chip_rst_tracker4 */
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER4_OFFSET                                                    	0x00000414
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER4_SIZE                                                      	0x32

/* Field VALUE definition */
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER4__VALUE_POS                                                	0
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER4__VALUE_WIDTH                                              	32
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER4__VALUE_MASK                                               	(0xffffffff << MCU_GBL_CFG_SEC_CHIP_RST_TRACKER4__VALUE_POS)
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER4__VALUE_SET(x)                                             	(((x) & 0xffffffff) << MCU_GBL_CFG_SEC_CHIP_RST_TRACKER4__VALUE_POS)
#define MCU_GBL_CFG_SEC_CHIP_RST_TRACKER4__VALUE_CLEAR                                              	(~MCU_GBL_CFG_SEC_CHIP_RST_TRACKER4__VALUE_MASK)

/* Register cfg_sec_rst_sync_sticky_rst0 */
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0_OFFSET                                                 	0x00000418
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0_SIZE                                                   	0x32

/* Field APP_CRYPTO_STICKY_RSTN definition */
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__APP_CRYPTO_STICKY_RSTN_POS                            	0
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__APP_CRYPTO_STICKY_RSTN_WIDTH                          	1
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__APP_CRYPTO_STICKY_RSTN_MASK                           	(0x1 << MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__APP_CRYPTO_STICKY_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__APP_CRYPTO_STICKY_RSTN_SET(x)                         	(((x) & 0x1) << MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__APP_CRYPTO_STICKY_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__APP_CRYPTO_STICKY_RSTN_CLEAR                          	(~MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__APP_CRYPTO_STICKY_RSTN_MASK)

/* Field CALIB_STICKY_RSTN definition */
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__CALIB_STICKY_RSTN_POS                                 	1
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__CALIB_STICKY_RSTN_WIDTH                               	1
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__CALIB_STICKY_RSTN_MASK                                	(0x1 << MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__CALIB_STICKY_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__CALIB_STICKY_RSTN_SET(x)                              	(((x) & 0x1) << MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__CALIB_STICKY_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__CALIB_STICKY_RSTN_CLEAR                               	(~MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__CALIB_STICKY_RSTN_MASK)

/* Field M52_POR_STICKY_RSTN definition */
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__M52_POR_STICKY_RSTN_POS                               	2
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__M52_POR_STICKY_RSTN_WIDTH                             	1
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__M52_POR_STICKY_RSTN_MASK                              	(0x1 << MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__M52_POR_STICKY_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__M52_POR_STICKY_RSTN_SET(x)                            	(((x) & 0x1) << MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__M52_POR_STICKY_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__M52_POR_STICKY_RSTN_CLEAR                             	(~MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__M52_POR_STICKY_RSTN_MASK)

/* Field M52_STICKY_RSTN definition */
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__M52_STICKY_RSTN_POS                                   	3
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__M52_STICKY_RSTN_WIDTH                                 	1
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__M52_STICKY_RSTN_MASK                                  	(0x1 << MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__M52_STICKY_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__M52_STICKY_RSTN_SET(x)                                	(((x) & 0x1) << MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__M52_STICKY_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__M52_STICKY_RSTN_CLEAR                                 	(~MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__M52_STICKY_RSTN_MASK)

/* Field MCU_TRNG_STICKY_RSTN definition */
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__MCU_TRNG_STICKY_RSTN_POS                              	4
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__MCU_TRNG_STICKY_RSTN_WIDTH                            	1
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__MCU_TRNG_STICKY_RSTN_MASK                             	(0x1 << MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__MCU_TRNG_STICKY_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__MCU_TRNG_STICKY_RSTN_SET(x)                           	(((x) & 0x1) << MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__MCU_TRNG_STICKY_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__MCU_TRNG_STICKY_RSTN_CLEAR                            	(~MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__MCU_TRNG_STICKY_RSTN_MASK)

/* Field OTF_CRYPTO_STICKY_PRSTN definition */
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__OTF_CRYPTO_STICKY_PRSTN_POS                           	5
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__OTF_CRYPTO_STICKY_PRSTN_WIDTH                         	1
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__OTF_CRYPTO_STICKY_PRSTN_MASK                          	(0x1 << MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__OTF_CRYPTO_STICKY_PRSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__OTF_CRYPTO_STICKY_PRSTN_SET(x)                        	(((x) & 0x1) << MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__OTF_CRYPTO_STICKY_PRSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__OTF_CRYPTO_STICKY_PRSTN_CLEAR                         	(~MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__OTF_CRYPTO_STICKY_PRSTN_MASK)

/* Field PERIF_DMA_STICKY_SRSTN definition */
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__PERIF_DMA_STICKY_SRSTN_POS                            	6
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__PERIF_DMA_STICKY_SRSTN_WIDTH                          	1
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__PERIF_DMA_STICKY_SRSTN_MASK                           	(0x1 << MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__PERIF_DMA_STICKY_SRSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__PERIF_DMA_STICKY_SRSTN_SET(x)                         	(((x) & 0x1) << MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__PERIF_DMA_STICKY_SRSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__PERIF_DMA_STICKY_SRSTN_CLEAR                          	(~MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__PERIF_DMA_STICKY_SRSTN_MASK)

/* Field PLL_STICKY_RSTN definition */
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__PLL_STICKY_RSTN_POS                                   	7
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__PLL_STICKY_RSTN_WIDTH                                 	1
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__PLL_STICKY_RSTN_MASK                                  	(0x1 << MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__PLL_STICKY_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__PLL_STICKY_RSTN_SET(x)                                	(((x) & 0x1) << MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__PLL_STICKY_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__PLL_STICKY_RSTN_CLEAR                                 	(~MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__PLL_STICKY_RSTN_MASK)

/* Field POW_STICKY_RSTN definition */
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__POW_STICKY_RSTN_POS                                   	8
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__POW_STICKY_RSTN_WIDTH                                 	1
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__POW_STICKY_RSTN_MASK                                  	(0x1 << MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__POW_STICKY_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__POW_STICKY_RSTN_SET(x)                                	(((x) & 0x1) << MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__POW_STICKY_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__POW_STICKY_RSTN_CLEAR                                 	(~MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__POW_STICKY_RSTN_MASK)

/* Field SYS_DMA_STICKY_SRSTN definition */
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__SYS_DMA_STICKY_SRSTN_POS                              	9
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__SYS_DMA_STICKY_SRSTN_WIDTH                            	1
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__SYS_DMA_STICKY_SRSTN_MASK                             	(0x1 << MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__SYS_DMA_STICKY_SRSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__SYS_DMA_STICKY_SRSTN_SET(x)                           	(((x) & 0x1) << MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__SYS_DMA_STICKY_SRSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__SYS_DMA_STICKY_SRSTN_CLEAR                            	(~MCU_GBL_CFG_SEC_RST_SYNC_STICKY_RST0__SYS_DMA_STICKY_SRSTN_MASK)

/* Register cfg_sec_rst_sync_sync_rst */
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_OFFSET                                                    	0x0000041C
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_SIZE                                                      	0x32

/* Field MCU_AHB_SYNC_RSTN definition */
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_AHB_SYNC_RSTN_POS                                    	0
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_AHB_SYNC_RSTN_WIDTH                                  	1
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_AHB_SYNC_RSTN_MASK                                   	(0x1 << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_AHB_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_AHB_SYNC_RSTN_SET(x)                                 	(((x) & 0x1) << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_AHB_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_AHB_SYNC_RSTN_CLEAR                                  	(~MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_AHB_SYNC_RSTN_MASK)

/* Field MCU_APB_SYNC_RSTN definition */
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_APB_SYNC_RSTN_POS                                    	1
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_APB_SYNC_RSTN_WIDTH                                  	1
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_APB_SYNC_RSTN_MASK                                   	(0x1 << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_APB_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_APB_SYNC_RSTN_SET(x)                                 	(((x) & 0x1) << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_APB_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_APB_SYNC_RSTN_CLEAR                                  	(~MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_APB_SYNC_RSTN_MASK)

/* Field MCU_AXI_SYNC_RSTN definition */
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_AXI_SYNC_RSTN_POS                                    	2
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_AXI_SYNC_RSTN_WIDTH                                  	1
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_AXI_SYNC_RSTN_MASK                                   	(0x1 << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_AXI_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_AXI_SYNC_RSTN_SET(x)                                 	(((x) & 0x1) << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_AXI_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_AXI_SYNC_RSTN_CLEAR                                  	(~MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_AXI_SYNC_RSTN_MASK)

/* Field MCU_CNT_SYNC_RSTN definition */
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_CNT_SYNC_RSTN_POS                                    	3
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_CNT_SYNC_RSTN_WIDTH                                  	1
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_CNT_SYNC_RSTN_MASK                                   	(0x1 << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_CNT_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_CNT_SYNC_RSTN_SET(x)                                 	(((x) & 0x1) << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_CNT_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_CNT_SYNC_RSTN_CLEAR                                  	(~MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_CNT_SYNC_RSTN_MASK)

/* Field MCU_EWIC_SYNC_RSTN definition */
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_EWIC_SYNC_RSTN_POS                                   	4
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_EWIC_SYNC_RSTN_WIDTH                                 	1
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_EWIC_SYNC_RSTN_MASK                                  	(0x1 << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_EWIC_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_EWIC_SYNC_RSTN_SET(x)                                	(((x) & 0x1) << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_EWIC_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_EWIC_SYNC_RSTN_CLEAR                                 	(~MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__MCU_EWIC_SYNC_RSTN_MASK)

/* Field PERIF_DMA_SYNC_RSTN definition */
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__PERIF_DMA_SYNC_RSTN_POS                                  	5
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__PERIF_DMA_SYNC_RSTN_WIDTH                                	1
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__PERIF_DMA_SYNC_RSTN_MASK                                 	(0x1 << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__PERIF_DMA_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__PERIF_DMA_SYNC_RSTN_SET(x)                               	(((x) & 0x1) << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__PERIF_DMA_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__PERIF_DMA_SYNC_RSTN_CLEAR                                	(~MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__PERIF_DMA_SYNC_RSTN_MASK)

/* Field SYS_DMA_SYNC_RSTN definition */
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__SYS_DMA_SYNC_RSTN_POS                                    	6
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__SYS_DMA_SYNC_RSTN_WIDTH                                  	1
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__SYS_DMA_SYNC_RSTN_MASK                                   	(0x1 << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__SYS_DMA_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__SYS_DMA_SYNC_RSTN_SET(x)                                 	(((x) & 0x1) << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__SYS_DMA_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__SYS_DMA_SYNC_RSTN_CLEAR                                  	(~MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST__SYS_DMA_SYNC_RSTN_MASK)

/* Register cfg_sec_rst_sync_sync_rst_sts */
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS_OFFSET                                                	0x00000420
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS_SIZE                                                  	0x32

/* Field MCU_AHB_SYNC_RSTN definition */
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_AHB_SYNC_RSTN_POS                                	0
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_AHB_SYNC_RSTN_WIDTH                              	1
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_AHB_SYNC_RSTN_MASK                               	(0x1 << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_AHB_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_AHB_SYNC_RSTN_SET(x)                             	(((x) & 0x1) << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_AHB_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_AHB_SYNC_RSTN_CLEAR                              	(~MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_AHB_SYNC_RSTN_MASK)

/* Field MCU_APB_SYNC_RSTN definition */
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_APB_SYNC_RSTN_POS                                	1
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_APB_SYNC_RSTN_WIDTH                              	1
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_APB_SYNC_RSTN_MASK                               	(0x1 << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_APB_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_APB_SYNC_RSTN_SET(x)                             	(((x) & 0x1) << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_APB_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_APB_SYNC_RSTN_CLEAR                              	(~MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_APB_SYNC_RSTN_MASK)

/* Field MCU_AXI_SYNC_RSTN definition */
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_AXI_SYNC_RSTN_POS                                	2
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_AXI_SYNC_RSTN_WIDTH                              	1
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_AXI_SYNC_RSTN_MASK                               	(0x1 << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_AXI_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_AXI_SYNC_RSTN_SET(x)                             	(((x) & 0x1) << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_AXI_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_AXI_SYNC_RSTN_CLEAR                              	(~MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_AXI_SYNC_RSTN_MASK)

/* Field MCU_CNT_SYNC_RSTN definition */
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_CNT_SYNC_RSTN_POS                                	3
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_CNT_SYNC_RSTN_WIDTH                              	1
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_CNT_SYNC_RSTN_MASK                               	(0x1 << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_CNT_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_CNT_SYNC_RSTN_SET(x)                             	(((x) & 0x1) << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_CNT_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_CNT_SYNC_RSTN_CLEAR                              	(~MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_CNT_SYNC_RSTN_MASK)

/* Field MCU_EWIC_SYNC_RSTN definition */
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_EWIC_SYNC_RSTN_POS                               	4
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_EWIC_SYNC_RSTN_WIDTH                             	1
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_EWIC_SYNC_RSTN_MASK                              	(0x1 << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_EWIC_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_EWIC_SYNC_RSTN_SET(x)                            	(((x) & 0x1) << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_EWIC_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_EWIC_SYNC_RSTN_CLEAR                             	(~MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__MCU_EWIC_SYNC_RSTN_MASK)

/* Field PERIF_DMA_SYNC_RSTN definition */
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__PERIF_DMA_SYNC_RSTN_POS                              	5
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__PERIF_DMA_SYNC_RSTN_WIDTH                            	1
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__PERIF_DMA_SYNC_RSTN_MASK                             	(0x1 << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__PERIF_DMA_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__PERIF_DMA_SYNC_RSTN_SET(x)                           	(((x) & 0x1) << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__PERIF_DMA_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__PERIF_DMA_SYNC_RSTN_CLEAR                            	(~MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__PERIF_DMA_SYNC_RSTN_MASK)

/* Field SYS_DMA_SYNC_RSTN definition */
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__SYS_DMA_SYNC_RSTN_POS                                	6
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__SYS_DMA_SYNC_RSTN_WIDTH                              	1
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__SYS_DMA_SYNC_RSTN_MASK                               	(0x1 << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__SYS_DMA_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__SYS_DMA_SYNC_RSTN_SET(x)                             	(((x) & 0x1) << MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__SYS_DMA_SYNC_RSTN_POS)
#define MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__SYS_DMA_SYNC_RSTN_CLEAR                              	(~MCU_GBL_CFG_SEC_RST_SYNC_SYNC_RST_STS__SYS_DMA_SYNC_RSTN_MASK)

/* Register cfg_sec_pwr_ctrl_CTRL */
#define MCU_GBL_CFG_SEC_PWR_CTRL_CTRL_OFFSET                                                        	0x00000500
#define MCU_GBL_CFG_SEC_PWR_CTRL_CTRL_SIZE                                                          	0x32

/* Field PWR_CTRL_DIS definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__PWR_CTRL_DIS_POS                                             	0
#define MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__PWR_CTRL_DIS_WIDTH                                           	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__PWR_CTRL_DIS_MASK                                            	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__PWR_CTRL_DIS_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__PWR_CTRL_DIS_SET(x)                                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__PWR_CTRL_DIS_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__PWR_CTRL_DIS_CLEAR                                           	(~MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__PWR_CTRL_DIS_MASK)

/* Field SLEEP_DIS definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__SLEEP_DIS_POS                                                	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__SLEEP_DIS_WIDTH                                              	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__SLEEP_DIS_MASK                                               	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__SLEEP_DIS_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__SLEEP_DIS_SET(x)                                             	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__SLEEP_DIS_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__SLEEP_DIS_CLEAR                                              	(~MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__SLEEP_DIS_MASK)

/* Field DSLEEP_DIS definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__DSLEEP_DIS_POS                                               	2
#define MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__DSLEEP_DIS_WIDTH                                             	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__DSLEEP_DIS_MASK                                              	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__DSLEEP_DIS_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__DSLEEP_DIS_SET(x)                                            	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__DSLEEP_DIS_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__DSLEEP_DIS_CLEAR                                             	(~MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__DSLEEP_DIS_MASK)

/* Field PPU_PCH_FORCE definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__PPU_PCH_FORCE_POS                                            	3
#define MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__PPU_PCH_FORCE_WIDTH                                          	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__PPU_PCH_FORCE_MASK                                           	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__PPU_PCH_FORCE_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__PPU_PCH_FORCE_SET(x)                                         	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__PPU_PCH_FORCE_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__PPU_PCH_FORCE_CLEAR                                          	(~MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__PPU_PCH_FORCE_MASK)

/* Field FUTURE_USE definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__FUTURE_USE_POS                                               	4
#define MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__FUTURE_USE_WIDTH                                             	12
#define MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__FUTURE_USE_MASK                                              	(0xfff << MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__FUTURE_USE_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__FUTURE_USE_SET(x)                                            	(((x) & 0xfff) << MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__FUTURE_USE_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__FUTURE_USE_CLEAR                                             	(~MCU_GBL_CFG_SEC_PWR_CTRL_CTRL__FUTURE_USE_MASK)

/* Register cfg_sec_pwr_ctrl_WAKE_MASK */
#define MCU_GBL_CFG_SEC_PWR_CTRL_WAKE_MASK_OFFSET                                                   	0x00000504
#define MCU_GBL_CFG_SEC_PWR_CTRL_WAKE_MASK_SIZE                                                     	0x32

/* Field EVENT_MASK definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_WAKE_MASK__EVENT_MASK_POS                                          	0
#define MCU_GBL_CFG_SEC_PWR_CTRL_WAKE_MASK__EVENT_MASK_WIDTH                                        	16
#define MCU_GBL_CFG_SEC_PWR_CTRL_WAKE_MASK__EVENT_MASK_MASK                                         	(0xffff << MCU_GBL_CFG_SEC_PWR_CTRL_WAKE_MASK__EVENT_MASK_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_WAKE_MASK__EVENT_MASK_SET(x)                                       	(((x) & 0xffff) << MCU_GBL_CFG_SEC_PWR_CTRL_WAKE_MASK__EVENT_MASK_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_WAKE_MASK__EVENT_MASK_CLEAR                                        	(~MCU_GBL_CFG_SEC_PWR_CTRL_WAKE_MASK__EVENT_MASK_MASK)

/* Field EVENT_POL definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_WAKE_MASK__EVENT_POL_POS                                           	16
#define MCU_GBL_CFG_SEC_PWR_CTRL_WAKE_MASK__EVENT_POL_WIDTH                                         	16
#define MCU_GBL_CFG_SEC_PWR_CTRL_WAKE_MASK__EVENT_POL_MASK                                          	(0xffff << MCU_GBL_CFG_SEC_PWR_CTRL_WAKE_MASK__EVENT_POL_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_WAKE_MASK__EVENT_POL_SET(x)                                        	(((x) & 0xffff) << MCU_GBL_CFG_SEC_PWR_CTRL_WAKE_MASK__EVENT_POL_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_WAKE_MASK__EVENT_POL_CLEAR                                         	(~MCU_GBL_CFG_SEC_PWR_CTRL_WAKE_MASK__EVENT_POL_MASK)

/* Register cfg_sec_pwr_ctrl_PCSM_SIG_OV_CTRL */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL_OFFSET                                            	0x00000508
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL_SIZE                                              	0x32

/* Field LRET_PWRSW definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__LRET_PWRSW_POS                                   	0
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__LRET_PWRSW_WIDTH                                 	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__LRET_PWRSW_MASK                                  	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__LRET_PWRSW_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__LRET_PWRSW_SET(x)                                	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__LRET_PWRSW_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__LRET_PWRSW_CLEAR                                 	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__LRET_PWRSW_MASK)

/* Field MRET_PWRSW definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__MRET_PWRSW_POS                                   	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__MRET_PWRSW_WIDTH                                 	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__MRET_PWRSW_MASK                                  	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__MRET_PWRSW_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__MRET_PWRSW_SET(x)                                	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__MRET_PWRSW_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__MRET_PWRSW_CLEAR                                 	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__MRET_PWRSW_MASK)

/* Field SW_PWRSW definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__SW_PWRSW_POS                                     	2
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__SW_PWRSW_WIDTH                                   	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__SW_PWRSW_MASK                                    	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__SW_PWRSW_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__SW_PWRSW_SET(x)                                  	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__SW_PWRSW_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__SW_PWRSW_CLEAR                                   	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__SW_PWRSW_MASK)

/* Field RAM_RET definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RAM_RET_POS                                      	3
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RAM_RET_WIDTH                                    	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RAM_RET_MASK                                     	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RAM_RET_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RAM_RET_SET(x)                                   	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RAM_RET_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RAM_RET_CLEAR                                    	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RAM_RET_MASK)

/* Field RAM_OFF definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RAM_OFF_POS                                      	4
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RAM_OFF_WIDTH                                    	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RAM_OFF_MASK                                     	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RAM_OFF_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RAM_OFF_SET(x)                                   	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RAM_OFF_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RAM_OFF_CLEAR                                    	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RAM_OFF_MASK)

/* Field RETFF_SAVE definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_SAVE_POS                                   	5
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_SAVE_WIDTH                                 	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_SAVE_MASK                                  	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_SAVE_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_SAVE_SET(x)                                	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_SAVE_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_SAVE_CLEAR                                 	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_SAVE_MASK)

/* Field RETFF_RESTORE definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_RESTORE_POS                                	6
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_RESTORE_WIDTH                              	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_RESTORE_MASK                               	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_RESTORE_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_RESTORE_SET(x)                             	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_RESTORE_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_RESTORE_CLEAR                              	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_RESTORE_MASK)

/* Field RETFF_CLK_DISABLE definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_CLK_DISABLE_POS                            	7
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_CLK_DISABLE_WIDTH                          	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_CLK_DISABLE_MASK                           	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_CLK_DISABLE_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_CLK_DISABLE_SET(x)                         	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_CLK_DISABLE_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_CLK_DISABLE_CLEAR                          	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_CLK_DISABLE_MASK)

/* Field MRET_RSTN definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__MRET_RSTN_POS                                    	8
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__MRET_RSTN_WIDTH                                  	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__MRET_RSTN_MASK                                   	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__MRET_RSTN_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__MRET_RSTN_SET(x)                                 	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__MRET_RSTN_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__MRET_RSTN_CLEAR                                  	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__MRET_RSTN_MASK)

/* Field FRET_RSTN definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__FRET_RSTN_POS                                    	9
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__FRET_RSTN_WIDTH                                  	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__FRET_RSTN_MASK                                   	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__FRET_RSTN_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__FRET_RSTN_SET(x)                                 	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__FRET_RSTN_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__FRET_RSTN_CLEAR                                  	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__FRET_RSTN_MASK)

/* Field AON_ISO_EN definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__AON_ISO_EN_POS                                   	10
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__AON_ISO_EN_WIDTH                                 	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__AON_ISO_EN_MASK                                  	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__AON_ISO_EN_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__AON_ISO_EN_SET(x)                                	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__AON_ISO_EN_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__AON_ISO_EN_CLEAR                                 	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__AON_ISO_EN_MASK)

/* Field AON_HFRCOSC_PD definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__AON_HFRCOSC_PD_POS                               	11
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__AON_HFRCOSC_PD_WIDTH                             	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__AON_HFRCOSC_PD_MASK                              	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__AON_HFRCOSC_PD_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__AON_HFRCOSC_PD_SET(x)                            	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__AON_HFRCOSC_PD_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__AON_HFRCOSC_PD_CLEAR                             	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__AON_HFRCOSC_PD_MASK)

/* Field RETFF_RET_N definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_RET_N_POS                                  	12
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_RET_N_WIDTH                                	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_RET_N_MASK                                 	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_RET_N_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_RET_N_SET(x)                               	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_RET_N_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_RET_N_CLEAR                                	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_CTRL__RETFF_RET_N_MASK)

/* Register cfg_sec_pwr_ctrl_PCSM_SIG_OV_VAL */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL_OFFSET                                             	0x0000050C
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL_SIZE                                               	0x32

/* Field LRET_PWRSW definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__LRET_PWRSW_POS                                    	0
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__LRET_PWRSW_WIDTH                                  	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__LRET_PWRSW_MASK                                   	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__LRET_PWRSW_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__LRET_PWRSW_SET(x)                                 	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__LRET_PWRSW_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__LRET_PWRSW_CLEAR                                  	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__LRET_PWRSW_MASK)

/* Field MRET_PWRSW definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__MRET_PWRSW_POS                                    	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__MRET_PWRSW_WIDTH                                  	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__MRET_PWRSW_MASK                                   	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__MRET_PWRSW_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__MRET_PWRSW_SET(x)                                 	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__MRET_PWRSW_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__MRET_PWRSW_CLEAR                                  	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__MRET_PWRSW_MASK)

/* Field SW_PWRSW definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__SW_PWRSW_POS                                      	2
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__SW_PWRSW_WIDTH                                    	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__SW_PWRSW_MASK                                     	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__SW_PWRSW_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__SW_PWRSW_SET(x)                                   	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__SW_PWRSW_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__SW_PWRSW_CLEAR                                    	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__SW_PWRSW_MASK)

/* Field RAM_RET definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RAM_RET_POS                                       	3
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RAM_RET_WIDTH                                     	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RAM_RET_MASK                                      	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RAM_RET_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RAM_RET_SET(x)                                    	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RAM_RET_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RAM_RET_CLEAR                                     	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RAM_RET_MASK)

/* Field RAM_OFF definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RAM_OFF_POS                                       	4
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RAM_OFF_WIDTH                                     	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RAM_OFF_MASK                                      	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RAM_OFF_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RAM_OFF_SET(x)                                    	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RAM_OFF_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RAM_OFF_CLEAR                                     	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RAM_OFF_MASK)

/* Field RETFF_SAVE definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_SAVE_POS                                    	5
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_SAVE_WIDTH                                  	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_SAVE_MASK                                   	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_SAVE_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_SAVE_SET(x)                                 	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_SAVE_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_SAVE_CLEAR                                  	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_SAVE_MASK)

/* Field RETFF_RESTORE definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_RESTORE_POS                                 	6
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_RESTORE_WIDTH                               	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_RESTORE_MASK                                	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_RESTORE_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_RESTORE_SET(x)                              	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_RESTORE_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_RESTORE_CLEAR                               	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_RESTORE_MASK)

/* Field RETFF_CLK_DISABLE definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_CLK_DISABLE_POS                             	7
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_CLK_DISABLE_WIDTH                           	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_CLK_DISABLE_MASK                            	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_CLK_DISABLE_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_CLK_DISABLE_SET(x)                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_CLK_DISABLE_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_CLK_DISABLE_CLEAR                           	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_CLK_DISABLE_MASK)

/* Field MRET_RSTN definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__MRET_RSTN_POS                                     	8
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__MRET_RSTN_WIDTH                                   	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__MRET_RSTN_MASK                                    	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__MRET_RSTN_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__MRET_RSTN_SET(x)                                  	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__MRET_RSTN_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__MRET_RSTN_CLEAR                                   	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__MRET_RSTN_MASK)

/* Field FRET_RSTN definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__FRET_RSTN_POS                                     	9
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__FRET_RSTN_WIDTH                                   	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__FRET_RSTN_MASK                                    	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__FRET_RSTN_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__FRET_RSTN_SET(x)                                  	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__FRET_RSTN_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__FRET_RSTN_CLEAR                                   	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__FRET_RSTN_MASK)

/* Field AON_ISO_EN definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__AON_ISO_EN_POS                                    	10
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__AON_ISO_EN_WIDTH                                  	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__AON_ISO_EN_MASK                                   	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__AON_ISO_EN_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__AON_ISO_EN_SET(x)                                 	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__AON_ISO_EN_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__AON_ISO_EN_CLEAR                                  	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__AON_ISO_EN_MASK)

/* Field AON_HFRCOSC_PD definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__AON_HFRCOSC_PD_POS                                	11
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__AON_HFRCOSC_PD_WIDTH                              	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__AON_HFRCOSC_PD_MASK                               	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__AON_HFRCOSC_PD_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__AON_HFRCOSC_PD_SET(x)                             	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__AON_HFRCOSC_PD_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__AON_HFRCOSC_PD_CLEAR                              	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__AON_HFRCOSC_PD_MASK)

/* Field RETFF_RET_N definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_RET_N_POS                                   	12
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_RET_N_WIDTH                                 	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_RET_N_MASK                                  	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_RET_N_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_RET_N_SET(x)                                	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_RET_N_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_RET_N_CLEAR                                 	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_SIG_OV_VAL__RETFF_RET_N_MASK)

/* Register cfg_sec_pwr_ctrl_pcsm_dly_reg1 */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG1_OFFSET                                               	0x00000510
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG1_SIZE                                                 	0x32

/* Field RAM_ON2RET definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG1__RAM_ON2RET_POS                                      	0
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG1__RAM_ON2RET_WIDTH                                    	8
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG1__RAM_ON2RET_MASK                                     	(0xff << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG1__RAM_ON2RET_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG1__RAM_ON2RET_SET(x)                                   	(((x) & 0xff) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG1__RAM_ON2RET_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG1__RAM_ON2RET_CLEAR                                    	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG1__RAM_ON2RET_MASK)

/* Field RAM_RET definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG1__RAM_RET_POS                                         	8
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG1__RAM_RET_WIDTH                                       	8
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG1__RAM_RET_MASK                                        	(0xff << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG1__RAM_RET_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG1__RAM_RET_SET(x)                                      	(((x) & 0xff) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG1__RAM_RET_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG1__RAM_RET_CLEAR                                       	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG1__RAM_RET_MASK)

/* Register cfg_sec_pwr_ctrl_pcsm_dly_reg2 */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG2_OFFSET                                               	0x00000514
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG2_SIZE                                                 	0x32

/* Field RAM_ON2OFF definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG2__RAM_ON2OFF_POS                                      	0
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG2__RAM_ON2OFF_WIDTH                                    	8
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG2__RAM_ON2OFF_MASK                                     	(0xff << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG2__RAM_ON2OFF_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG2__RAM_ON2OFF_SET(x)                                   	(((x) & 0xff) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG2__RAM_ON2OFF_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG2__RAM_ON2OFF_CLEAR                                    	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG2__RAM_ON2OFF_MASK)

/* Field RAM_OFF definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG2__RAM_OFF_POS                                         	8
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG2__RAM_OFF_WIDTH                                       	8
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG2__RAM_OFF_MASK                                        	(0xff << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG2__RAM_OFF_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG2__RAM_OFF_SET(x)                                      	(((x) & 0xff) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG2__RAM_OFF_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG2__RAM_OFF_CLEAR                                       	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG2__RAM_OFF_MASK)

/* Register cfg_sec_pwr_ctrl_pcsm_dly_reg3 */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG3_OFFSET                                               	0x00000518
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG3_SIZE                                                 	0x32

/* Field LGC_ON2RET definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG3__LGC_ON2RET_POS                                      	0
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG3__LGC_ON2RET_WIDTH                                    	8
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG3__LGC_ON2RET_MASK                                     	(0xff << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG3__LGC_ON2RET_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG3__LGC_ON2RET_SET(x)                                   	(((x) & 0xff) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG3__LGC_ON2RET_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG3__LGC_ON2RET_CLEAR                                    	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG3__LGC_ON2RET_MASK)

/* Field LGC_RET definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG3__LGC_RET_POS                                         	8
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG3__LGC_RET_WIDTH                                       	8
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG3__LGC_RET_MASK                                        	(0xff << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG3__LGC_RET_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG3__LGC_RET_SET(x)                                      	(((x) & 0xff) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG3__LGC_RET_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG3__LGC_RET_CLEAR                                       	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG3__LGC_RET_MASK)

/* Field LGC_OFF definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG3__LGC_OFF_POS                                         	16
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG3__LGC_OFF_WIDTH                                       	8
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG3__LGC_OFF_MASK                                        	(0xff << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG3__LGC_OFF_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG3__LGC_OFF_SET(x)                                      	(((x) & 0xff) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG3__LGC_OFF_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG3__LGC_OFF_CLEAR                                       	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG3__LGC_OFF_MASK)

/* Register cfg_sec_pwr_ctrl_pcsm_dly_reg4 */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG4_OFFSET                                               	0x0000051C
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG4_SIZE                                                 	0x32

/* Field RAM_RET2ON definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG4__RAM_RET2ON_POS                                      	0
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG4__RAM_RET2ON_WIDTH                                    	8
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG4__RAM_RET2ON_MASK                                     	(0xff << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG4__RAM_RET2ON_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG4__RAM_RET2ON_SET(x)                                   	(((x) & 0xff) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG4__RAM_RET2ON_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG4__RAM_RET2ON_CLEAR                                    	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG4__RAM_RET2ON_MASK)

/* Field RAM_ON definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG4__RAM_ON_POS                                          	8
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG4__RAM_ON_WIDTH                                        	8
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG4__RAM_ON_MASK                                         	(0xff << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG4__RAM_ON_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG4__RAM_ON_SET(x)                                       	(((x) & 0xff) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG4__RAM_ON_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG4__RAM_ON_CLEAR                                        	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG4__RAM_ON_MASK)

/* Register cfg_sec_pwr_ctrl_pcsm_dly_reg5 */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG5_OFFSET                                               	0x00000520
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG5_SIZE                                                 	0x32

/* Field LGC_RET2ON definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG5__LGC_RET2ON_POS                                      	0
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG5__LGC_RET2ON_WIDTH                                    	8
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG5__LGC_RET2ON_MASK                                     	(0xff << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG5__LGC_RET2ON_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG5__LGC_RET2ON_SET(x)                                   	(((x) & 0xff) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG5__LGC_RET2ON_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG5__LGC_RET2ON_CLEAR                                    	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG5__LGC_RET2ON_MASK)

/* Field LGC_ON definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG5__LGC_ON_POS                                          	8
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG5__LGC_ON_WIDTH                                        	8
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG5__LGC_ON_MASK                                         	(0xff << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG5__LGC_ON_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG5__LGC_ON_SET(x)                                       	(((x) & 0xff) << MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG5__LGC_ON_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG5__LGC_ON_CLEAR                                        	(~MCU_GBL_CFG_SEC_PWR_CTRL_PCSM_DLY_REG5__LGC_ON_MASK)

/* Register cfg_sec_pwr_ctrl_clkch_ctrl_reg */
#define MCU_GBL_CFG_SEC_PWR_CTRL_CLKCH_CTRL_REG_OFFSET                                              	0x00000524
#define MCU_GBL_CFG_SEC_PWR_CTRL_CLKCH_CTRL_REG_SIZE                                                	0x32

/* Field QENTRY_DLY definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_CLKCH_CTRL_REG__QENTRY_DLY_POS                                     	0
#define MCU_GBL_CFG_SEC_PWR_CTRL_CLKCH_CTRL_REG__QENTRY_DLY_WIDTH                                   	8
#define MCU_GBL_CFG_SEC_PWR_CTRL_CLKCH_CTRL_REG__QENTRY_DLY_MASK                                    	(0xff << MCU_GBL_CFG_SEC_PWR_CTRL_CLKCH_CTRL_REG__QENTRY_DLY_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_CLKCH_CTRL_REG__QENTRY_DLY_SET(x)                                  	(((x) & 0xff) << MCU_GBL_CFG_SEC_PWR_CTRL_CLKCH_CTRL_REG__QENTRY_DLY_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_CLKCH_CTRL_REG__QENTRY_DLY_CLEAR                                   	(~MCU_GBL_CFG_SEC_PWR_CTRL_CLKCH_CTRL_REG__QENTRY_DLY_MASK)

/* Field CLKCH_CTRL_DIS definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_CLKCH_CTRL_REG__CLKCH_CTRL_DIS_POS                                 	8
#define MCU_GBL_CFG_SEC_PWR_CTRL_CLKCH_CTRL_REG__CLKCH_CTRL_DIS_WIDTH                               	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_CLKCH_CTRL_REG__CLKCH_CTRL_DIS_MASK                                	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_CLKCH_CTRL_REG__CLKCH_CTRL_DIS_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_CLKCH_CTRL_REG__CLKCH_CTRL_DIS_SET(x)                              	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_CLKCH_CTRL_REG__CLKCH_CTRL_DIS_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_CLKCH_CTRL_REG__CLKCH_CTRL_DIS_CLEAR                               	(~MCU_GBL_CFG_SEC_PWR_CTRL_CLKCH_CTRL_REG__CLKCH_CTRL_DIS_MASK)

/* Register cfg_sec_pwr_ctrl_mcu_vctl_ctrl */
#define MCU_GBL_CFG_SEC_PWR_CTRL_MCU_VCTL_CTRL_OFFSET                                               	0x00000528
#define MCU_GBL_CFG_SEC_PWR_CTRL_MCU_VCTL_CTRL_SIZE                                                 	0x32

/* Field MCU_0P9V_EN definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_MCU_VCTL_CTRL__MCU_0P9V_EN_POS                                     	0
#define MCU_GBL_CFG_SEC_PWR_CTRL_MCU_VCTL_CTRL__MCU_0P9V_EN_WIDTH                                   	1
#define MCU_GBL_CFG_SEC_PWR_CTRL_MCU_VCTL_CTRL__MCU_0P9V_EN_MASK                                    	(0x1 << MCU_GBL_CFG_SEC_PWR_CTRL_MCU_VCTL_CTRL__MCU_0P9V_EN_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_MCU_VCTL_CTRL__MCU_0P9V_EN_SET(x)                                  	(((x) & 0x1) << MCU_GBL_CFG_SEC_PWR_CTRL_MCU_VCTL_CTRL__MCU_0P9V_EN_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_MCU_VCTL_CTRL__MCU_0P9V_EN_CLEAR                                   	(~MCU_GBL_CFG_SEC_PWR_CTRL_MCU_VCTL_CTRL__MCU_0P9V_EN_MASK)

/* Register cfg_sec_pwr_ctrl_mcu_vctl_sts */
#define MCU_GBL_CFG_SEC_PWR_CTRL_MCU_VCTL_STS_OFFSET                                                	0x0000052C
#define MCU_GBL_CFG_SEC_PWR_CTRL_MCU_VCTL_STS_SIZE                                                  	0x32

/* Field MCU_VCTL_STATE definition */
#define MCU_GBL_CFG_SEC_PWR_CTRL_MCU_VCTL_STS__MCU_VCTL_STATE_POS                                   	0
#define MCU_GBL_CFG_SEC_PWR_CTRL_MCU_VCTL_STS__MCU_VCTL_STATE_WIDTH                                 	2
#define MCU_GBL_CFG_SEC_PWR_CTRL_MCU_VCTL_STS__MCU_VCTL_STATE_MASK                                  	(0x3 << MCU_GBL_CFG_SEC_PWR_CTRL_MCU_VCTL_STS__MCU_VCTL_STATE_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_MCU_VCTL_STS__MCU_VCTL_STATE_SET(x)                                	(((x) & 0x3) << MCU_GBL_CFG_SEC_PWR_CTRL_MCU_VCTL_STS__MCU_VCTL_STATE_POS)
#define MCU_GBL_CFG_SEC_PWR_CTRL_MCU_VCTL_STS__MCU_VCTL_STATE_CLEAR                                 	(~MCU_GBL_CFG_SEC_PWR_CTRL_MCU_VCTL_STS__MCU_VCTL_STATE_MASK)

/* Register cfg_sec_clk_gen_clk_gate_ctrl0 */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0_OFFSET                                               	0x00000600
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0_SIZE                                                 	0x32

/* Field CLK_MCU_CPU_CLK_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_CPU_CLK_EN_POS                              	0
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_CPU_CLK_EN_WIDTH                            	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_CPU_CLK_EN_MASK                             	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_CPU_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_CPU_CLK_EN_SET(x)                           	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_CPU_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_CPU_CLK_EN_CLEAR                            	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_CPU_CLK_EN_MASK)

/* Field CLK_MCU_REF_CLK_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_REF_CLK_EN_POS                              	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_REF_CLK_EN_WIDTH                            	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_REF_CLK_EN_MASK                             	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_REF_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_REF_CLK_EN_SET(x)                           	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_REF_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_REF_CLK_EN_CLEAR                            	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_REF_CLK_EN_MASK)

/* Field CLK_MCU_CNT_CLK_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_CNT_CLK_EN_POS                              	2
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_CNT_CLK_EN_WIDTH                            	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_CNT_CLK_EN_MASK                             	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_CNT_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_CNT_CLK_EN_SET(x)                           	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_CNT_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_CNT_CLK_EN_CLEAR                            	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_CNT_CLK_EN_MASK)

/* Field CLK_POW_CLK_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_POW_CLK_EN_POS                                  	3
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_POW_CLK_EN_WIDTH                                	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_POW_CLK_EN_MASK                                 	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_POW_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_POW_CLK_EN_SET(x)                               	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_POW_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_POW_CLK_EN_CLEAR                                	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_POW_CLK_EN_MASK)

/* Field CLK_MCU_AXI_CLK_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_AXI_CLK_EN_POS                              	4
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_AXI_CLK_EN_WIDTH                            	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_AXI_CLK_EN_MASK                             	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_AXI_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_AXI_CLK_EN_SET(x)                           	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_AXI_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_AXI_CLK_EN_CLEAR                            	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_AXI_CLK_EN_MASK)

/* Field CLK_MCU_APB_CLK_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_APB_CLK_EN_POS                              	5
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_APB_CLK_EN_WIDTH                            	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_APB_CLK_EN_MASK                             	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_APB_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_APB_CLK_EN_SET(x)                           	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_APB_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_APB_CLK_EN_CLEAR                            	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_APB_CLK_EN_MASK)

/* Field CLK_MCU_EWIC_CLK_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_EWIC_CLK_EN_POS                             	6
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_EWIC_CLK_EN_WIDTH                           	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_EWIC_CLK_EN_MASK                            	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_EWIC_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_EWIC_CLK_EN_SET(x)                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_EWIC_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_EWIC_CLK_EN_CLEAR                           	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_EWIC_CLK_EN_MASK)

/* Field CLK_MCU_DEBUG_CLK_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_DEBUG_CLK_EN_POS                            	7
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_DEBUG_CLK_EN_WIDTH                          	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_DEBUG_CLK_EN_MASK                           	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_DEBUG_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_DEBUG_CLK_EN_SET(x)                         	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_DEBUG_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_DEBUG_CLK_EN_CLEAR                          	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_MCU_DEBUG_CLK_EN_MASK)

/* Field CLK_SYS_SPROT_CLK_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_SYS_SPROT_CLK_EN_POS                            	8
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_SYS_SPROT_CLK_EN_WIDTH                          	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_SYS_SPROT_CLK_EN_MASK                           	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_SYS_SPROT_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_SYS_SPROT_CLK_EN_SET(x)                         	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_SYS_SPROT_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_SYS_SPROT_CLK_EN_CLEAR                          	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_SYS_SPROT_CLK_EN_MASK)

/* Field CLK_M3_SPROT_CLK_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_M3_SPROT_CLK_EN_POS                             	9
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_M3_SPROT_CLK_EN_WIDTH                           	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_M3_SPROT_CLK_EN_MASK                            	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_M3_SPROT_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_M3_SPROT_CLK_EN_SET(x)                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_M3_SPROT_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_M3_SPROT_CLK_EN_CLEAR                           	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_M3_SPROT_CLK_EN_MASK)

/* Field CLK_AES_SPROT_CLK_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_AES_SPROT_CLK_EN_POS                            	10
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_AES_SPROT_CLK_EN_WIDTH                          	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_AES_SPROT_CLK_EN_MASK                           	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_AES_SPROT_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_AES_SPROT_CLK_EN_SET(x)                         	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_AES_SPROT_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_AES_SPROT_CLK_EN_CLEAR                          	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_AES_SPROT_CLK_EN_MASK)

/* Field CLK_SHA_SPROT_CLK_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_SHA_SPROT_CLK_EN_POS                            	11
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_SHA_SPROT_CLK_EN_WIDTH                          	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_SHA_SPROT_CLK_EN_MASK                           	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_SHA_SPROT_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_SHA_SPROT_CLK_EN_SET(x)                         	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_SHA_SPROT_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_SHA_SPROT_CLK_EN_CLEAR                          	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_SHA_SPROT_CLK_EN_MASK)

/* Field CLK_PKSE_SPROT_CLK_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_PKSE_SPROT_CLK_EN_POS                           	12
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_PKSE_SPROT_CLK_EN_WIDTH                         	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_PKSE_SPROT_CLK_EN_MASK                          	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_PKSE_SPROT_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_PKSE_SPROT_CLK_EN_SET(x)                        	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_PKSE_SPROT_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_PKSE_SPROT_CLK_EN_CLEAR                         	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_PKSE_SPROT_CLK_EN_MASK)

/* Field CLK_DBG_SPROT_CLK_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_DBG_SPROT_CLK_EN_POS                            	13
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_DBG_SPROT_CLK_EN_WIDTH                          	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_DBG_SPROT_CLK_EN_MASK                           	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_DBG_SPROT_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_DBG_SPROT_CLK_EN_SET(x)                         	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_DBG_SPROT_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_DBG_SPROT_CLK_EN_CLEAR                          	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_DBG_SPROT_CLK_EN_MASK)

/* Field CLK_TRNG_SPROT_CLK_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_TRNG_SPROT_CLK_EN_POS                           	14
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_TRNG_SPROT_CLK_EN_WIDTH                         	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_TRNG_SPROT_CLK_EN_MASK                          	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_TRNG_SPROT_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_TRNG_SPROT_CLK_EN_SET(x)                        	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_TRNG_SPROT_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_TRNG_SPROT_CLK_EN_CLEAR                         	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_TRNG_SPROT_CLK_EN_MASK)

/* Field CLK_OTP_REF_CLK_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_OTP_REF_CLK_EN_POS                              	15
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_OTP_REF_CLK_EN_WIDTH                            	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_OTP_REF_CLK_EN_MASK                             	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_OTP_REF_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_OTP_REF_CLK_EN_SET(x)                           	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_OTP_REF_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_OTP_REF_CLK_EN_CLEAR                            	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_OTP_REF_CLK_EN_MASK)

/* Field CLK_OTF_CRYPTO_CLK_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_OTF_CRYPTO_CLK_EN_POS                           	16
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_OTF_CRYPTO_CLK_EN_WIDTH                         	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_OTF_CRYPTO_CLK_EN_MASK                          	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_OTF_CRYPTO_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_OTF_CRYPTO_CLK_EN_SET(x)                        	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_OTF_CRYPTO_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_OTF_CRYPTO_CLK_EN_CLEAR                         	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_OTF_CRYPTO_CLK_EN_MASK)

/* Field CLK_PDMA_CLK_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_PDMA_CLK_EN_POS                                 	17
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_PDMA_CLK_EN_WIDTH                               	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_PDMA_CLK_EN_MASK                                	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_PDMA_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_PDMA_CLK_EN_SET(x)                              	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_PDMA_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_PDMA_CLK_EN_CLEAR                               	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_PDMA_CLK_EN_MASK)

/* Field CLK_SDMA_CLK_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_SDMA_CLK_EN_POS                                 	18
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_SDMA_CLK_EN_WIDTH                               	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_SDMA_CLK_EN_MASK                                	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_SDMA_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_SDMA_CLK_EN_SET(x)                              	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_SDMA_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_SDMA_CLK_EN_CLEAR                               	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_SDMA_CLK_EN_MASK)

/* Field CLK_APP_CRYPTO_CLK_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_APP_CRYPTO_CLK_EN_POS                           	19
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_APP_CRYPTO_CLK_EN_WIDTH                         	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_APP_CRYPTO_CLK_EN_MASK                          	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_APP_CRYPTO_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_APP_CRYPTO_CLK_EN_SET(x)                        	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_APP_CRYPTO_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_APP_CRYPTO_CLK_EN_CLEAR                         	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_APP_CRYPTO_CLK_EN_MASK)

/* Field CLK_LCS_CLK_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_LCS_CLK_EN_POS                                  	20
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_LCS_CLK_EN_WIDTH                                	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_LCS_CLK_EN_MASK                                 	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_LCS_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_LCS_CLK_EN_SET(x)                               	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_LCS_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_LCS_CLK_EN_CLEAR                                	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_LCS_CLK_EN_MASK)

/* Field CLK_TRNG_CLK_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_TRNG_CLK_EN_POS                                 	21
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_TRNG_CLK_EN_WIDTH                               	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_TRNG_CLK_EN_MASK                                	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_TRNG_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_TRNG_CLK_EN_SET(x)                              	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_TRNG_CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_TRNG_CLK_EN_CLEAR                               	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_GATE_CTRL0__CLK_TRNG_CLK_EN_MASK)

/* Register cfg_sec_clk_gen_clk_mcu_main_ctrl */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_MAIN_CTRL_OFFSET                                            	0x00000604
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_MAIN_CTRL_SIZE                                              	0x32

/* Field CLK_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_MAIN_CTRL__CLK_EN_POS                                       	0
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_MAIN_CTRL__CLK_EN_WIDTH                                     	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_MAIN_CTRL__CLK_EN_MASK                                      	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_MAIN_CTRL__CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_MAIN_CTRL__CLK_EN_SET(x)                                    	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_MAIN_CTRL__CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_MAIN_CTRL__CLK_EN_CLEAR                                     	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_MAIN_CTRL__CLK_EN_MASK)

/* Field DIV_CHNG_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_MAIN_CTRL__DIV_CHNG_EN_POS                                  	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_MAIN_CTRL__DIV_CHNG_EN_WIDTH                                	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_MAIN_CTRL__DIV_CHNG_EN_MASK                                 	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_MAIN_CTRL__DIV_CHNG_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_MAIN_CTRL__DIV_CHNG_EN_SET(x)                               	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_MAIN_CTRL__DIV_CHNG_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_MAIN_CTRL__DIV_CHNG_EN_CLEAR                                	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_MAIN_CTRL__DIV_CHNG_EN_MASK)

/* Field DCTRL definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_MAIN_CTRL__DCTRL_POS                                        	2
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_MAIN_CTRL__DCTRL_WIDTH                                      	8
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_MAIN_CTRL__DCTRL_MASK                                       	(0xff << MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_MAIN_CTRL__DCTRL_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_MAIN_CTRL__DCTRL_SET(x)                                     	(((x) & 0xff) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_MAIN_CTRL__DCTRL_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_MAIN_CTRL__DCTRL_CLEAR                                      	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_MAIN_CTRL__DCTRL_MASK)

/* Register cfg_sec_clk_gen_clk_mcu_ahb_ctrl */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_AHB_CTRL_OFFSET                                             	0x00000608
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_AHB_CTRL_SIZE                                               	0x32

/* Field CLK_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_AHB_CTRL__CLK_EN_POS                                        	0
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_AHB_CTRL__CLK_EN_WIDTH                                      	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_AHB_CTRL__CLK_EN_MASK                                       	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_AHB_CTRL__CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_AHB_CTRL__CLK_EN_SET(x)                                     	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_AHB_CTRL__CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_AHB_CTRL__CLK_EN_CLEAR                                      	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_AHB_CTRL__CLK_EN_MASK)

/* Field DIV_CHNG_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_AHB_CTRL__DIV_CHNG_EN_POS                                   	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_AHB_CTRL__DIV_CHNG_EN_WIDTH                                 	1
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_AHB_CTRL__DIV_CHNG_EN_MASK                                  	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_AHB_CTRL__DIV_CHNG_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_AHB_CTRL__DIV_CHNG_EN_SET(x)                                	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_AHB_CTRL__DIV_CHNG_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_AHB_CTRL__DIV_CHNG_EN_CLEAR                                 	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_AHB_CTRL__DIV_CHNG_EN_MASK)

/* Field DCTRL definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_AHB_CTRL__DCTRL_POS                                         	2
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_AHB_CTRL__DCTRL_WIDTH                                       	4
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_AHB_CTRL__DCTRL_MASK                                        	(0xf << MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_AHB_CTRL__DCTRL_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_AHB_CTRL__DCTRL_SET(x)                                      	(((x) & 0xf) << MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_AHB_CTRL__DCTRL_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_AHB_CTRL__DCTRL_CLEAR                                       	(~MCU_GBL_CFG_SEC_CLK_GEN_CLK_MCU_AHB_CTRL__DCTRL_MASK)

/* Register cfg_sec_clk_gen_test_clk_mcu_ahb_ctrl */
#define MCU_GBL_CFG_SEC_CLK_GEN_TEST_CLK_MCU_AHB_CTRL_OFFSET                                        	0x0000060C
#define MCU_GBL_CFG_SEC_CLK_GEN_TEST_CLK_MCU_AHB_CTRL_SIZE                                          	0x32

/* Field CLK_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_TEST_CLK_MCU_AHB_CTRL__CLK_EN_POS                                   	0
#define MCU_GBL_CFG_SEC_CLK_GEN_TEST_CLK_MCU_AHB_CTRL__CLK_EN_WIDTH                                 	1
#define MCU_GBL_CFG_SEC_CLK_GEN_TEST_CLK_MCU_AHB_CTRL__CLK_EN_MASK                                  	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_TEST_CLK_MCU_AHB_CTRL__CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_TEST_CLK_MCU_AHB_CTRL__CLK_EN_SET(x)                                	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_TEST_CLK_MCU_AHB_CTRL__CLK_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_TEST_CLK_MCU_AHB_CTRL__CLK_EN_CLEAR                                 	(~MCU_GBL_CFG_SEC_CLK_GEN_TEST_CLK_MCU_AHB_CTRL__CLK_EN_MASK)

/* Field DIV_CHNG_EN definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_TEST_CLK_MCU_AHB_CTRL__DIV_CHNG_EN_POS                              	1
#define MCU_GBL_CFG_SEC_CLK_GEN_TEST_CLK_MCU_AHB_CTRL__DIV_CHNG_EN_WIDTH                            	1
#define MCU_GBL_CFG_SEC_CLK_GEN_TEST_CLK_MCU_AHB_CTRL__DIV_CHNG_EN_MASK                             	(0x1 << MCU_GBL_CFG_SEC_CLK_GEN_TEST_CLK_MCU_AHB_CTRL__DIV_CHNG_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_TEST_CLK_MCU_AHB_CTRL__DIV_CHNG_EN_SET(x)                           	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_GEN_TEST_CLK_MCU_AHB_CTRL__DIV_CHNG_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_TEST_CLK_MCU_AHB_CTRL__DIV_CHNG_EN_CLEAR                            	(~MCU_GBL_CFG_SEC_CLK_GEN_TEST_CLK_MCU_AHB_CTRL__DIV_CHNG_EN_MASK)

/* Field DCTRL definition */
#define MCU_GBL_CFG_SEC_CLK_GEN_TEST_CLK_MCU_AHB_CTRL__DCTRL_POS                                    	2
#define MCU_GBL_CFG_SEC_CLK_GEN_TEST_CLK_MCU_AHB_CTRL__DCTRL_WIDTH                                  	4
#define MCU_GBL_CFG_SEC_CLK_GEN_TEST_CLK_MCU_AHB_CTRL__DCTRL_MASK                                   	(0xf << MCU_GBL_CFG_SEC_CLK_GEN_TEST_CLK_MCU_AHB_CTRL__DCTRL_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_TEST_CLK_MCU_AHB_CTRL__DCTRL_SET(x)                                 	(((x) & 0xf) << MCU_GBL_CFG_SEC_CLK_GEN_TEST_CLK_MCU_AHB_CTRL__DCTRL_POS)
#define MCU_GBL_CFG_SEC_CLK_GEN_TEST_CLK_MCU_AHB_CTRL__DCTRL_CLEAR                                  	(~MCU_GBL_CFG_SEC_CLK_GEN_TEST_CLK_MCU_AHB_CTRL__DCTRL_MASK)

/* Register cfg_sec_PLL_COUNTER_CTRL */
#define MCU_GBL_CFG_SEC_PLL_COUNTER_CTRL_OFFSET                                                     	0x00000700
#define MCU_GBL_CFG_SEC_PLL_COUNTER_CTRL_SIZE                                                       	0x32

/* Field REF_COUNT_MAX definition */
#define MCU_GBL_CFG_SEC_PLL_COUNTER_CTRL__REF_COUNT_MAX_POS                                         	0
#define MCU_GBL_CFG_SEC_PLL_COUNTER_CTRL__REF_COUNT_MAX_WIDTH                                       	16
#define MCU_GBL_CFG_SEC_PLL_COUNTER_CTRL__REF_COUNT_MAX_MASK                                        	(0xffff << MCU_GBL_CFG_SEC_PLL_COUNTER_CTRL__REF_COUNT_MAX_POS)
#define MCU_GBL_CFG_SEC_PLL_COUNTER_CTRL__REF_COUNT_MAX_SET(x)                                      	(((x) & 0xffff) << MCU_GBL_CFG_SEC_PLL_COUNTER_CTRL__REF_COUNT_MAX_POS)
#define MCU_GBL_CFG_SEC_PLL_COUNTER_CTRL__REF_COUNT_MAX_CLEAR                                       	(~MCU_GBL_CFG_SEC_PLL_COUNTER_CTRL__REF_COUNT_MAX_MASK)

/* Field START definition */
#define MCU_GBL_CFG_SEC_PLL_COUNTER_CTRL__START_POS                                                 	16
#define MCU_GBL_CFG_SEC_PLL_COUNTER_CTRL__START_WIDTH                                               	1
#define MCU_GBL_CFG_SEC_PLL_COUNTER_CTRL__START_MASK                                                	(0x1 << MCU_GBL_CFG_SEC_PLL_COUNTER_CTRL__START_POS)
#define MCU_GBL_CFG_SEC_PLL_COUNTER_CTRL__START_SET(x)                                              	(((x) & 0x1) << MCU_GBL_CFG_SEC_PLL_COUNTER_CTRL__START_POS)
#define MCU_GBL_CFG_SEC_PLL_COUNTER_CTRL__START_CLEAR                                               	(~MCU_GBL_CFG_SEC_PLL_COUNTER_CTRL__START_MASK)

/* Field CLK_SEL definition */
#define MCU_GBL_CFG_SEC_PLL_COUNTER_CTRL__CLK_SEL_POS                                               	17
#define MCU_GBL_CFG_SEC_PLL_COUNTER_CTRL__CLK_SEL_WIDTH                                             	3
#define MCU_GBL_CFG_SEC_PLL_COUNTER_CTRL__CLK_SEL_MASK                                              	(0x7 << MCU_GBL_CFG_SEC_PLL_COUNTER_CTRL__CLK_SEL_POS)
#define MCU_GBL_CFG_SEC_PLL_COUNTER_CTRL__CLK_SEL_SET(x)                                            	(((x) & 0x7) << MCU_GBL_CFG_SEC_PLL_COUNTER_CTRL__CLK_SEL_POS)
#define MCU_GBL_CFG_SEC_PLL_COUNTER_CTRL__CLK_SEL_CLEAR                                             	(~MCU_GBL_CFG_SEC_PLL_COUNTER_CTRL__CLK_SEL_MASK)

/* Register cfg_sec_PLL_COUNTER_STATUS */
#define MCU_GBL_CFG_SEC_PLL_COUNTER_STATUS_OFFSET                                                   	0x00000704
#define MCU_GBL_CFG_SEC_PLL_COUNTER_STATUS_SIZE                                                     	0x32

/* Field DONE definition */
#define MCU_GBL_CFG_SEC_PLL_COUNTER_STATUS__DONE_POS                                                	0
#define MCU_GBL_CFG_SEC_PLL_COUNTER_STATUS__DONE_WIDTH                                              	1
#define MCU_GBL_CFG_SEC_PLL_COUNTER_STATUS__DONE_MASK                                               	(0x1 << MCU_GBL_CFG_SEC_PLL_COUNTER_STATUS__DONE_POS)
#define MCU_GBL_CFG_SEC_PLL_COUNTER_STATUS__DONE_SET(x)                                             	(((x) & 0x1) << MCU_GBL_CFG_SEC_PLL_COUNTER_STATUS__DONE_POS)
#define MCU_GBL_CFG_SEC_PLL_COUNTER_STATUS__DONE_CLEAR                                              	(~MCU_GBL_CFG_SEC_PLL_COUNTER_STATUS__DONE_MASK)

/* Register cfg_sec_PLL_COUNTER_RESULT */
#define MCU_GBL_CFG_SEC_PLL_COUNTER_RESULT_OFFSET                                                   	0x00000708
#define MCU_GBL_CFG_SEC_PLL_COUNTER_RESULT_SIZE                                                     	0x32

/* Field PLL_COUNT definition */
#define MCU_GBL_CFG_SEC_PLL_COUNTER_RESULT__PLL_COUNT_POS                                           	0
#define MCU_GBL_CFG_SEC_PLL_COUNTER_RESULT__PLL_COUNT_WIDTH                                         	24
#define MCU_GBL_CFG_SEC_PLL_COUNTER_RESULT__PLL_COUNT_MASK                                          	(0xffffff << MCU_GBL_CFG_SEC_PLL_COUNTER_RESULT__PLL_COUNT_POS)
#define MCU_GBL_CFG_SEC_PLL_COUNTER_RESULT__PLL_COUNT_SET(x)                                        	(((x) & 0xffffff) << MCU_GBL_CFG_SEC_PLL_COUNTER_RESULT__PLL_COUNT_POS)
#define MCU_GBL_CFG_SEC_PLL_COUNTER_RESULT__PLL_COUNT_CLEAR                                         	(~MCU_GBL_CFG_SEC_PLL_COUNTER_RESULT__PLL_COUNT_MASK)

/* Register cfg_sec_CLK_CALIB_HPCALIB_CTRL */
#define MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_CTRL_OFFSET                                               	0x0000070C
#define MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_CTRL_SIZE                                                 	0x32

/* Field START definition */
#define MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_CTRL__START_POS                                           	0
#define MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_CTRL__START_WIDTH                                         	1
#define MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_CTRL__START_MASK                                          	(0x1 << MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_CTRL__START_POS)
#define MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_CTRL__START_SET(x)                                        	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_CTRL__START_POS)
#define MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_CTRL__START_CLEAR                                         	(~MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_CTRL__START_MASK)

/* Register cfg_sec_CLK_CALIB_HPCALIB_CNTR */
#define MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_CNTR_OFFSET                                               	0x00000710
#define MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_CNTR_SIZE                                                 	0x32

/* Field VALUE definition */
#define MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_CNTR__VALUE_POS                                           	0
#define MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_CNTR__VALUE_WIDTH                                         	16
#define MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_CNTR__VALUE_MASK                                          	(0xffff << MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_CNTR__VALUE_POS)
#define MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_CNTR__VALUE_SET(x)                                        	(((x) & 0xffff) << MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_CNTR__VALUE_POS)
#define MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_CNTR__VALUE_CLEAR                                         	(~MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_CNTR__VALUE_MASK)

/* Register cfg_sec_CLK_CALIB_HPCALIB_RESULT */
#define MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_RESULT_OFFSET                                             	0x00000714
#define MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_RESULT_SIZE                                               	0x32

/* Field VALUE definition */
#define MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_RESULT__VALUE_POS                                         	0
#define MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_RESULT__VALUE_WIDTH                                       	16
#define MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_RESULT__VALUE_MASK                                        	(0xffff << MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_RESULT__VALUE_POS)
#define MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_RESULT__VALUE_SET(x)                                      	(((x) & 0xffff) << MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_RESULT__VALUE_POS)
#define MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_RESULT__VALUE_CLEAR                                       	(~MCU_GBL_CFG_SEC_CLK_CALIB_HPCALIB_RESULT__VALUE_MASK)

/* Register cfg_sec_CLK_CALIB_LPCALIB_CTRL */
#define MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_CTRL_OFFSET                                               	0x00000718
#define MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_CTRL_SIZE                                                 	0x32

/* Field START definition */
#define MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_CTRL__START_POS                                           	0
#define MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_CTRL__START_WIDTH                                         	1
#define MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_CTRL__START_MASK                                          	(0x1 << MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_CTRL__START_POS)
#define MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_CTRL__START_SET(x)                                        	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_CTRL__START_POS)
#define MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_CTRL__START_CLEAR                                         	(~MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_CTRL__START_MASK)

/* Register cfg_sec_CLK_CALIB_LPCALIB_CNTR */
#define MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_CNTR_OFFSET                                               	0x0000071C
#define MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_CNTR_SIZE                                                 	0x32

/* Field VALUE definition */
#define MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_CNTR__VALUE_POS                                           	0
#define MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_CNTR__VALUE_WIDTH                                         	3
#define MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_CNTR__VALUE_MASK                                          	(0x7 << MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_CNTR__VALUE_POS)
#define MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_CNTR__VALUE_SET(x)                                        	(((x) & 0x7) << MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_CNTR__VALUE_POS)
#define MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_CNTR__VALUE_CLEAR                                         	(~MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_CNTR__VALUE_MASK)

/* Register cfg_sec_CLK_CALIB_LPCALIB_RESULT */
#define MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_RESULT_OFFSET                                             	0x00000720
#define MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_RESULT_SIZE                                               	0x32

/* Field VALUE definition */
#define MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_RESULT__VALUE_POS                                         	0
#define MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_RESULT__VALUE_WIDTH                                       	16
#define MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_RESULT__VALUE_MASK                                        	(0xffff << MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_RESULT__VALUE_POS)
#define MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_RESULT__VALUE_SET(x)                                      	(((x) & 0xffff) << MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_RESULT__VALUE_POS)
#define MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_RESULT__VALUE_CLEAR                                       	(~MCU_GBL_CFG_SEC_CLK_CALIB_LPCALIB_RESULT__VALUE_MASK)

/* Register cfg_sec_CLK_CALIB_DLYCALIB_CTRL */
#define MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_CTRL_OFFSET                                              	0x00000724
#define MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_CTRL_SIZE                                                	0x32

/* Field START definition */
#define MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_CTRL__START_POS                                          	0
#define MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_CTRL__START_WIDTH                                        	1
#define MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_CTRL__START_MASK                                         	(0x1 << MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_CTRL__START_POS)
#define MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_CTRL__START_SET(x)                                       	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_CTRL__START_POS)
#define MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_CTRL__START_CLEAR                                        	(~MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_CTRL__START_MASK)

/* Field BYPASS definition */
#define MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_CTRL__BYPASS_POS                                         	1
#define MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_CTRL__BYPASS_WIDTH                                       	1
#define MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_CTRL__BYPASS_MASK                                        	(0x1 << MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_CTRL__BYPASS_POS)
#define MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_CTRL__BYPASS_SET(x)                                      	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_CTRL__BYPASS_POS)
#define MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_CTRL__BYPASS_CLEAR                                       	(~MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_CTRL__BYPASS_MASK)

/* Register cfg_sec_CLK_CALIB_DLYCALIB_PWM_DS */
#define MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_PWM_DS_OFFSET                                            	0x00000728
#define MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_PWM_DS_SIZE                                              	0x32

/* Field VALUE definition */
#define MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_PWM_DS__VALUE_POS                                        	0
#define MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_PWM_DS__VALUE_WIDTH                                      	20
#define MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_PWM_DS__VALUE_MASK                                       	(0xfffff << MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_PWM_DS__VALUE_POS)
#define MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_PWM_DS__VALUE_SET(x)                                     	(((x) & 0xfffff) << MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_PWM_DS__VALUE_POS)
#define MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_PWM_DS__VALUE_CLEAR                                      	(~MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_PWM_DS__VALUE_MASK)

/* Register cfg_sec_CLK_CALIB_DLYCALIB_RESULT */
#define MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_RESULT_OFFSET                                            	0x0000072C
#define MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_RESULT_SIZE                                              	0x32

/* Field VALUE definition */
#define MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_RESULT__VALUE_POS                                        	0
#define MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_RESULT__VALUE_WIDTH                                      	8
#define MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_RESULT__VALUE_MASK                                       	(0xff << MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_RESULT__VALUE_POS)
#define MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_RESULT__VALUE_SET(x)                                     	(((x) & 0xff) << MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_RESULT__VALUE_POS)
#define MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_RESULT__VALUE_CLEAR                                      	(~MCU_GBL_CFG_SEC_CLK_CALIB_DLYCALIB_RESULT__VALUE_MASK)

/* Register cfg_sec_CLK_MON_CTRL */
#define MCU_GBL_CFG_SEC_CLK_MON_CTRL_OFFSET                                                         	0x00000730
#define MCU_GBL_CFG_SEC_CLK_MON_CTRL_SIZE                                                           	0x32

/* Field EN definition */
#define MCU_GBL_CFG_SEC_CLK_MON_CTRL__EN_POS                                                        	0
#define MCU_GBL_CFG_SEC_CLK_MON_CTRL__EN_WIDTH                                                      	1
#define MCU_GBL_CFG_SEC_CLK_MON_CTRL__EN_MASK                                                       	(0x1 << MCU_GBL_CFG_SEC_CLK_MON_CTRL__EN_POS)
#define MCU_GBL_CFG_SEC_CLK_MON_CTRL__EN_SET(x)                                                     	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_MON_CTRL__EN_POS)
#define MCU_GBL_CFG_SEC_CLK_MON_CTRL__EN_CLEAR                                                      	(~MCU_GBL_CFG_SEC_CLK_MON_CTRL__EN_MASK)

/* Field FAULT_INTR_EN definition */
#define MCU_GBL_CFG_SEC_CLK_MON_CTRL__FAULT_INTR_EN_POS                                             	1
#define MCU_GBL_CFG_SEC_CLK_MON_CTRL__FAULT_INTR_EN_WIDTH                                           	1
#define MCU_GBL_CFG_SEC_CLK_MON_CTRL__FAULT_INTR_EN_MASK                                            	(0x1 << MCU_GBL_CFG_SEC_CLK_MON_CTRL__FAULT_INTR_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_MON_CTRL__FAULT_INTR_EN_SET(x)                                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_MON_CTRL__FAULT_INTR_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_MON_CTRL__FAULT_INTR_EN_CLEAR                                           	(~MCU_GBL_CFG_SEC_CLK_MON_CTRL__FAULT_INTR_EN_MASK)

/* Field FAULT_RST_EN definition */
#define MCU_GBL_CFG_SEC_CLK_MON_CTRL__FAULT_RST_EN_POS                                              	2
#define MCU_GBL_CFG_SEC_CLK_MON_CTRL__FAULT_RST_EN_WIDTH                                            	1
#define MCU_GBL_CFG_SEC_CLK_MON_CTRL__FAULT_RST_EN_MASK                                             	(0x1 << MCU_GBL_CFG_SEC_CLK_MON_CTRL__FAULT_RST_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_MON_CTRL__FAULT_RST_EN_SET(x)                                           	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_MON_CTRL__FAULT_RST_EN_POS)
#define MCU_GBL_CFG_SEC_CLK_MON_CTRL__FAULT_RST_EN_CLEAR                                            	(~MCU_GBL_CFG_SEC_CLK_MON_CTRL__FAULT_RST_EN_MASK)

/* Register cfg_sec_CLK_MON_FASTCLK_ULIMIT */
#define MCU_GBL_CFG_SEC_CLK_MON_FASTCLK_ULIMIT_OFFSET                                               	0x00000734
#define MCU_GBL_CFG_SEC_CLK_MON_FASTCLK_ULIMIT_SIZE                                                 	0x32

/* Field VALUE definition */
#define MCU_GBL_CFG_SEC_CLK_MON_FASTCLK_ULIMIT__VALUE_POS                                           	0
#define MCU_GBL_CFG_SEC_CLK_MON_FASTCLK_ULIMIT__VALUE_WIDTH                                         	16
#define MCU_GBL_CFG_SEC_CLK_MON_FASTCLK_ULIMIT__VALUE_MASK                                          	(0xffff << MCU_GBL_CFG_SEC_CLK_MON_FASTCLK_ULIMIT__VALUE_POS)
#define MCU_GBL_CFG_SEC_CLK_MON_FASTCLK_ULIMIT__VALUE_SET(x)                                        	(((x) & 0xffff) << MCU_GBL_CFG_SEC_CLK_MON_FASTCLK_ULIMIT__VALUE_POS)
#define MCU_GBL_CFG_SEC_CLK_MON_FASTCLK_ULIMIT__VALUE_CLEAR                                         	(~MCU_GBL_CFG_SEC_CLK_MON_FASTCLK_ULIMIT__VALUE_MASK)

/* Register cfg_sec_CLK_MON_SLOWCLK_LLIMIT */
#define MCU_GBL_CFG_SEC_CLK_MON_SLOWCLK_LLIMIT_OFFSET                                               	0x00000738
#define MCU_GBL_CFG_SEC_CLK_MON_SLOWCLK_LLIMIT_SIZE                                                 	0x32

/* Field VALUE definition */
#define MCU_GBL_CFG_SEC_CLK_MON_SLOWCLK_LLIMIT__VALUE_POS                                           	0
#define MCU_GBL_CFG_SEC_CLK_MON_SLOWCLK_LLIMIT__VALUE_WIDTH                                         	16
#define MCU_GBL_CFG_SEC_CLK_MON_SLOWCLK_LLIMIT__VALUE_MASK                                          	(0xffff << MCU_GBL_CFG_SEC_CLK_MON_SLOWCLK_LLIMIT__VALUE_POS)
#define MCU_GBL_CFG_SEC_CLK_MON_SLOWCLK_LLIMIT__VALUE_SET(x)                                        	(((x) & 0xffff) << MCU_GBL_CFG_SEC_CLK_MON_SLOWCLK_LLIMIT__VALUE_POS)
#define MCU_GBL_CFG_SEC_CLK_MON_SLOWCLK_LLIMIT__VALUE_CLEAR                                         	(~MCU_GBL_CFG_SEC_CLK_MON_SLOWCLK_LLIMIT__VALUE_MASK)

/* Register cfg_sec_CLK_MON_FASTCLK_ADJUST */
#define MCU_GBL_CFG_SEC_CLK_MON_FASTCLK_ADJUST_OFFSET                                               	0x0000073C
#define MCU_GBL_CFG_SEC_CLK_MON_FASTCLK_ADJUST_SIZE                                                 	0x32

/* Field VALUE definition */
#define MCU_GBL_CFG_SEC_CLK_MON_FASTCLK_ADJUST__VALUE_POS                                           	0
#define MCU_GBL_CFG_SEC_CLK_MON_FASTCLK_ADJUST__VALUE_WIDTH                                         	16
#define MCU_GBL_CFG_SEC_CLK_MON_FASTCLK_ADJUST__VALUE_MASK                                          	(0xffff << MCU_GBL_CFG_SEC_CLK_MON_FASTCLK_ADJUST__VALUE_POS)
#define MCU_GBL_CFG_SEC_CLK_MON_FASTCLK_ADJUST__VALUE_SET(x)                                        	(((x) & 0xffff) << MCU_GBL_CFG_SEC_CLK_MON_FASTCLK_ADJUST__VALUE_POS)
#define MCU_GBL_CFG_SEC_CLK_MON_FASTCLK_ADJUST__VALUE_CLEAR                                         	(~MCU_GBL_CFG_SEC_CLK_MON_FASTCLK_ADJUST__VALUE_MASK)

/* Register cfg_sec_CLK_MON_SLOWCLK_ADJUST */
#define MCU_GBL_CFG_SEC_CLK_MON_SLOWCLK_ADJUST_OFFSET                                               	0x00000740
#define MCU_GBL_CFG_SEC_CLK_MON_SLOWCLK_ADJUST_SIZE                                                 	0x32

/* Field VALUE definition */
#define MCU_GBL_CFG_SEC_CLK_MON_SLOWCLK_ADJUST__VALUE_POS                                           	0
#define MCU_GBL_CFG_SEC_CLK_MON_SLOWCLK_ADJUST__VALUE_WIDTH                                         	16
#define MCU_GBL_CFG_SEC_CLK_MON_SLOWCLK_ADJUST__VALUE_MASK                                          	(0xffff << MCU_GBL_CFG_SEC_CLK_MON_SLOWCLK_ADJUST__VALUE_POS)
#define MCU_GBL_CFG_SEC_CLK_MON_SLOWCLK_ADJUST__VALUE_SET(x)                                        	(((x) & 0xffff) << MCU_GBL_CFG_SEC_CLK_MON_SLOWCLK_ADJUST__VALUE_POS)
#define MCU_GBL_CFG_SEC_CLK_MON_SLOWCLK_ADJUST__VALUE_CLEAR                                         	(~MCU_GBL_CFG_SEC_CLK_MON_SLOWCLK_ADJUST__VALUE_MASK)

/* Register cfg_sec_CLK_MON_CLKMON_PERIOD */
#define MCU_GBL_CFG_SEC_CLK_MON_CLKMON_PERIOD_OFFSET                                                	0x00000744
#define MCU_GBL_CFG_SEC_CLK_MON_CLKMON_PERIOD_SIZE                                                  	0x32

/* Field VALUE definition */
#define MCU_GBL_CFG_SEC_CLK_MON_CLKMON_PERIOD__VALUE_POS                                            	0
#define MCU_GBL_CFG_SEC_CLK_MON_CLKMON_PERIOD__VALUE_WIDTH                                          	16
#define MCU_GBL_CFG_SEC_CLK_MON_CLKMON_PERIOD__VALUE_MASK                                           	(0xffff << MCU_GBL_CFG_SEC_CLK_MON_CLKMON_PERIOD__VALUE_POS)
#define MCU_GBL_CFG_SEC_CLK_MON_CLKMON_PERIOD__VALUE_SET(x)                                         	(((x) & 0xffff) << MCU_GBL_CFG_SEC_CLK_MON_CLKMON_PERIOD__VALUE_POS)
#define MCU_GBL_CFG_SEC_CLK_MON_CLKMON_PERIOD__VALUE_CLEAR                                          	(~MCU_GBL_CFG_SEC_CLK_MON_CLKMON_PERIOD__VALUE_MASK)

/* Register cfg_sec_CLK_MON_STATUS */
#define MCU_GBL_CFG_SEC_CLK_MON_STATUS_OFFSET                                                       	0x00000748
#define MCU_GBL_CFG_SEC_CLK_MON_STATUS_SIZE                                                         	0x32

/* Field CLK_MON_FAULT_INTR definition */
#define MCU_GBL_CFG_SEC_CLK_MON_STATUS__CLK_MON_FAULT_INTR_POS                                      	0
#define MCU_GBL_CFG_SEC_CLK_MON_STATUS__CLK_MON_FAULT_INTR_WIDTH                                    	1
#define MCU_GBL_CFG_SEC_CLK_MON_STATUS__CLK_MON_FAULT_INTR_MASK                                     	(0x1 << MCU_GBL_CFG_SEC_CLK_MON_STATUS__CLK_MON_FAULT_INTR_POS)
#define MCU_GBL_CFG_SEC_CLK_MON_STATUS__CLK_MON_FAULT_INTR_SET(x)                                   	(((x) & 0x1) << MCU_GBL_CFG_SEC_CLK_MON_STATUS__CLK_MON_FAULT_INTR_POS)
#define MCU_GBL_CFG_SEC_CLK_MON_STATUS__CLK_MON_FAULT_INTR_CLEAR                                    	(~MCU_GBL_CFG_SEC_CLK_MON_STATUS__CLK_MON_FAULT_INTR_MASK)

/* Register cfg_sec_DIG_SENSE_TRIM0 */
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM0_OFFSET                                                      	0x00000800
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM0_SIZE                                                        	0x32

/* Field VALUE definition */
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM0__VALUE_POS                                                  	0
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM0__VALUE_WIDTH                                                	32
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM0__VALUE_MASK                                                 	(0xffffffff << MCU_GBL_CFG_SEC_DIG_SENSE_TRIM0__VALUE_POS)
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM0__VALUE_SET(x)                                               	(((x) & 0xffffffff) << MCU_GBL_CFG_SEC_DIG_SENSE_TRIM0__VALUE_POS)
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM0__VALUE_CLEAR                                                	(~MCU_GBL_CFG_SEC_DIG_SENSE_TRIM0__VALUE_MASK)

/* Register cfg_sec_DIG_SENSE_TRIM1 */
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM1_OFFSET                                                      	0x00000804
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM1_SIZE                                                        	0x32

/* Field VALUE definition */
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM1__VALUE_POS                                                  	0
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM1__VALUE_WIDTH                                                	32
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM1__VALUE_MASK                                                 	(0xffffffff << MCU_GBL_CFG_SEC_DIG_SENSE_TRIM1__VALUE_POS)
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM1__VALUE_SET(x)                                               	(((x) & 0xffffffff) << MCU_GBL_CFG_SEC_DIG_SENSE_TRIM1__VALUE_POS)
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM1__VALUE_CLEAR                                                	(~MCU_GBL_CFG_SEC_DIG_SENSE_TRIM1__VALUE_MASK)

/* Register cfg_sec_DIG_SENSE_TRIM2 */
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM2_OFFSET                                                      	0x00000808
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM2_SIZE                                                        	0x32

/* Field VALUE definition */
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM2__VALUE_POS                                                  	0
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM2__VALUE_WIDTH                                                	32
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM2__VALUE_MASK                                                 	(0xffffffff << MCU_GBL_CFG_SEC_DIG_SENSE_TRIM2__VALUE_POS)
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM2__VALUE_SET(x)                                               	(((x) & 0xffffffff) << MCU_GBL_CFG_SEC_DIG_SENSE_TRIM2__VALUE_POS)
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM2__VALUE_CLEAR                                                	(~MCU_GBL_CFG_SEC_DIG_SENSE_TRIM2__VALUE_MASK)

/* Register cfg_sec_DIG_SENSE_TRIM_VALID */
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM_VALID_OFFSET                                                 	0x0000080C
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM_VALID_SIZE                                                   	0x32

/* Field VALUE definition */
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM_VALID__VALUE_POS                                             	0
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM_VALID__VALUE_WIDTH                                           	1
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM_VALID__VALUE_MASK                                            	(0x1 << MCU_GBL_CFG_SEC_DIG_SENSE_TRIM_VALID__VALUE_POS)
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM_VALID__VALUE_SET(x)                                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_DIG_SENSE_TRIM_VALID__VALUE_POS)
#define MCU_GBL_CFG_SEC_DIG_SENSE_TRIM_VALID__VALUE_CLEAR                                           	(~MCU_GBL_CFG_SEC_DIG_SENSE_TRIM_VALID__VALUE_MASK)

/* Register cfg_sec_DIG_SENSE_FAULT_INJECT0 */
#define MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT0_OFFSET                                              	0x00000810
#define MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT0_SIZE                                                	0x32

/* Field VALUE definition */
#define MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT0__VALUE_POS                                          	0
#define MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT0__VALUE_WIDTH                                        	32
#define MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT0__VALUE_MASK                                         	(0xffffffff << MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT0__VALUE_POS)
#define MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT0__VALUE_SET(x)                                       	(((x) & 0xffffffff) << MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT0__VALUE_POS)
#define MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT0__VALUE_CLEAR                                        	(~MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT0__VALUE_MASK)

/* Register cfg_sec_DIG_SENSE_FAULT_INJECT1 */
#define MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT1_OFFSET                                              	0x00000814
#define MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT1_SIZE                                                	0x32

/* Field VALUE definition */
#define MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT1__VALUE_POS                                          	0
#define MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT1__VALUE_WIDTH                                        	32
#define MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT1__VALUE_MASK                                         	(0xffffffff << MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT1__VALUE_POS)
#define MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT1__VALUE_SET(x)                                       	(((x) & 0xffffffff) << MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT1__VALUE_POS)
#define MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT1__VALUE_CLEAR                                        	(~MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT1__VALUE_MASK)

/* Register cfg_sec_DIG_SENSE_FAULT_INJECT2 */
#define MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT2_OFFSET                                              	0x00000818
#define MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT2_SIZE                                                	0x32

/* Field VALUE definition */
#define MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT2__VALUE_POS                                          	0
#define MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT2__VALUE_WIDTH                                        	32
#define MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT2__VALUE_MASK                                         	(0xffffffff << MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT2__VALUE_POS)
#define MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT2__VALUE_SET(x)                                       	(((x) & 0xffffffff) << MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT2__VALUE_POS)
#define MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT2__VALUE_CLEAR                                        	(~MCU_GBL_CFG_SEC_DIG_SENSE_FAULT_INJECT2__VALUE_MASK)

/* Register cfg_sec_DIG_SENSE_CTRL */
#define MCU_GBL_CFG_SEC_DIG_SENSE_CTRL_OFFSET                                                       	0x0000081C
#define MCU_GBL_CFG_SEC_DIG_SENSE_CTRL_SIZE                                                         	0x32

/* Field SRSTN definition */
#define MCU_GBL_CFG_SEC_DIG_SENSE_CTRL__SRSTN_POS                                                   	0
#define MCU_GBL_CFG_SEC_DIG_SENSE_CTRL__SRSTN_WIDTH                                                 	2
#define MCU_GBL_CFG_SEC_DIG_SENSE_CTRL__SRSTN_MASK                                                  	(0x3 << MCU_GBL_CFG_SEC_DIG_SENSE_CTRL__SRSTN_POS)
#define MCU_GBL_CFG_SEC_DIG_SENSE_CTRL__SRSTN_SET(x)                                                	(((x) & 0x3) << MCU_GBL_CFG_SEC_DIG_SENSE_CTRL__SRSTN_POS)
#define MCU_GBL_CFG_SEC_DIG_SENSE_CTRL__SRSTN_CLEAR                                                 	(~MCU_GBL_CFG_SEC_DIG_SENSE_CTRL__SRSTN_MASK)

/* Field SCLK_EN definition */
#define MCU_GBL_CFG_SEC_DIG_SENSE_CTRL__SCLK_EN_POS                                                 	2
#define MCU_GBL_CFG_SEC_DIG_SENSE_CTRL__SCLK_EN_WIDTH                                               	2
#define MCU_GBL_CFG_SEC_DIG_SENSE_CTRL__SCLK_EN_MASK                                                	(0x3 << MCU_GBL_CFG_SEC_DIG_SENSE_CTRL__SCLK_EN_POS)
#define MCU_GBL_CFG_SEC_DIG_SENSE_CTRL__SCLK_EN_SET(x)                                              	(((x) & 0x3) << MCU_GBL_CFG_SEC_DIG_SENSE_CTRL__SCLK_EN_POS)
#define MCU_GBL_CFG_SEC_DIG_SENSE_CTRL__SCLK_EN_CLEAR                                               	(~MCU_GBL_CFG_SEC_DIG_SENSE_CTRL__SCLK_EN_MASK)

/* Register cfg_sec_DIG_SENSE_STATUS */
#define MCU_GBL_CFG_SEC_DIG_SENSE_STATUS_OFFSET                                                     	0x00000820
#define MCU_GBL_CFG_SEC_DIG_SENSE_STATUS_SIZE                                                       	0x32

/* Field ALARM definition */
#define MCU_GBL_CFG_SEC_DIG_SENSE_STATUS__ALARM_POS                                                 	0
#define MCU_GBL_CFG_SEC_DIG_SENSE_STATUS__ALARM_WIDTH                                               	2
#define MCU_GBL_CFG_SEC_DIG_SENSE_STATUS__ALARM_MASK                                                	(0x3 << MCU_GBL_CFG_SEC_DIG_SENSE_STATUS__ALARM_POS)
#define MCU_GBL_CFG_SEC_DIG_SENSE_STATUS__ALARM_SET(x)                                              	(((x) & 0x3) << MCU_GBL_CFG_SEC_DIG_SENSE_STATUS__ALARM_POS)
#define MCU_GBL_CFG_SEC_DIG_SENSE_STATUS__ALARM_CLEAR                                               	(~MCU_GBL_CFG_SEC_DIG_SENSE_STATUS__ALARM_MASK)

/* Field FSM_SECDED definition */
#define MCU_GBL_CFG_SEC_DIG_SENSE_STATUS__FSM_SECDED_POS                                            	2
#define MCU_GBL_CFG_SEC_DIG_SENSE_STATUS__FSM_SECDED_WIDTH                                          	4
#define MCU_GBL_CFG_SEC_DIG_SENSE_STATUS__FSM_SECDED_MASK                                           	(0xf << MCU_GBL_CFG_SEC_DIG_SENSE_STATUS__FSM_SECDED_POS)
#define MCU_GBL_CFG_SEC_DIG_SENSE_STATUS__FSM_SECDED_SET(x)                                         	(((x) & 0xf) << MCU_GBL_CFG_SEC_DIG_SENSE_STATUS__FSM_SECDED_POS)
#define MCU_GBL_CFG_SEC_DIG_SENSE_STATUS__FSM_SECDED_CLEAR                                          	(~MCU_GBL_CFG_SEC_DIG_SENSE_STATUS__FSM_SECDED_MASK)

/* Register cfg_sec_mcu_sram_rwtc_ctrl0 */
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0_OFFSET                                                  	0x00000A00
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0_SIZE                                                    	0x32

/* Field RF1P definition */
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__RF1P_POS                                               	0
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__RF1P_WIDTH                                             	4
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__RF1P_MASK                                              	(0xf << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__RF1P_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__RF1P_SET(x)                                            	(((x) & 0xf) << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__RF1P_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__RF1P_CLEAR                                             	(~MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__RF1P_MASK)

/* Field UHDRF1P definition */
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__UHDRF1P_POS                                            	4
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__UHDRF1P_WIDTH                                          	4
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__UHDRF1P_MASK                                           	(0xf << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__UHDRF1P_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__UHDRF1P_SET(x)                                         	(((x) & 0xf) << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__UHDRF1P_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__UHDRF1P_CLEAR                                          	(~MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__UHDRF1P_MASK)

/* Field RF2P definition */
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__RF2P_POS                                               	8
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__RF2P_WIDTH                                             	8
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__RF2P_MASK                                              	(0xff << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__RF2P_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__RF2P_SET(x)                                            	(((x) & 0xff) << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__RF2P_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__RF2P_CLEAR                                             	(~MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__RF2P_MASK)

/* Field UHDRF2P definition */
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__UHDRF2P_POS                                            	16
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__UHDRF2P_WIDTH                                          	8
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__UHDRF2P_MASK                                           	(0xff << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__UHDRF2P_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__UHDRF2P_SET(x)                                         	(((x) & 0xff) << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__UHDRF2P_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__UHDRF2P_CLEAR                                          	(~MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__UHDRF2P_MASK)

/* Field UHDRF2P_ULVT definition */
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__UHDRF2P_ULVT_POS                                       	24
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__UHDRF2P_ULVT_WIDTH                                     	8
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__UHDRF2P_ULVT_MASK                                      	(0xff << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__UHDRF2P_ULVT_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__UHDRF2P_ULVT_SET(x)                                    	(((x) & 0xff) << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__UHDRF2P_ULVT_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__UHDRF2P_ULVT_CLEAR                                     	(~MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL0__UHDRF2P_ULVT_MASK)

/* Register cfg_sec_mcu_sram_rwtc_ctrl1 */
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1_OFFSET                                                  	0x00000A04
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1_SIZE                                                    	0x32

/* Field SHDMBSR1P definition */
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHDMBSR1P_POS                                          	0
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHDMBSR1P_WIDTH                                        	4
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHDMBSR1P_MASK                                         	(0xf << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHDMBSR1P_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHDMBSR1P_SET(x)                                       	(((x) & 0xf) << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHDMBSR1P_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHDMBSR1P_CLEAR                                        	(~MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHDMBSR1P_MASK)

/* Field SHDSBSR1P definition */
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHDSBSR1P_POS                                          	4
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHDSBSR1P_WIDTH                                        	4
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHDSBSR1P_MASK                                         	(0xf << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHDSBSR1P_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHDSBSR1P_SET(x)                                       	(((x) & 0xf) << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHDSBSR1P_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHDSBSR1P_CLEAR                                        	(~MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHDSBSR1P_MASK)

/* Field SHCMBSR1P_SSEG definition */
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCMBSR1P_SSEG_POS                                     	8
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCMBSR1P_SSEG_WIDTH                                   	4
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCMBSR1P_SSEG_MASK                                    	(0xf << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCMBSR1P_SSEG_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCMBSR1P_SSEG_SET(x)                                  	(((x) & 0xf) << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCMBSR1P_SSEG_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCMBSR1P_SSEG_CLEAR                                   	(~MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCMBSR1P_SSEG_MASK)

/* Field SHCMBSR1P_USEG definition */
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCMBSR1P_USEG_POS                                     	12
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCMBSR1P_USEG_WIDTH                                   	4
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCMBSR1P_USEG_MASK                                    	(0xf << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCMBSR1P_USEG_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCMBSR1P_USEG_SET(x)                                  	(((x) & 0xf) << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCMBSR1P_USEG_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCMBSR1P_USEG_CLEAR                                   	(~MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCMBSR1P_USEG_MASK)

/* Field SHCSBSR1P definition */
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCSBSR1P_POS                                          	16
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCSBSR1P_WIDTH                                        	4
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCSBSR1P_MASK                                         	(0xf << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCSBSR1P_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCSBSR1P_SET(x)                                       	(((x) & 0xf) << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCSBSR1P_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCSBSR1P_CLEAR                                        	(~MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCSBSR1P_MASK)

/* Field SHCSBSR1P_CUSTM definition */
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCSBSR1P_CUSTM_POS                                    	20
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCSBSR1P_CUSTM_WIDTH                                  	4
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCSBSR1P_CUSTM_MASK                                   	(0xf << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCSBSR1P_CUSTM_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCSBSR1P_CUSTM_SET(x)                                 	(((x) & 0xf) << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCSBSR1P_CUSTM_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCSBSR1P_CUSTM_CLEAR                                  	(~MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SHCSBSR1P_CUSTM_MASK)

/* Field SPSRAM_WT0 definition */
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SPSRAM_WT0_POS                                         	24
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SPSRAM_WT0_WIDTH                                       	4
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SPSRAM_WT0_MASK                                        	(0xf << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SPSRAM_WT0_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SPSRAM_WT0_SET(x)                                      	(((x) & 0xf) << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SPSRAM_WT0_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SPSRAM_WT0_CLEAR                                       	(~MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SPSRAM_WT0_MASK)

/* Field SPSRAM_WT1 definition */
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SPSRAM_WT1_POS                                         	28
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SPSRAM_WT1_WIDTH                                       	4
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SPSRAM_WT1_MASK                                        	(0xf << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SPSRAM_WT1_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SPSRAM_WT1_SET(x)                                      	(((x) & 0xf) << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SPSRAM_WT1_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SPSRAM_WT1_CLEAR                                       	(~MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL1__SPSRAM_WT1_MASK)

/* Register cfg_sec_mcu_sram_rwtc_ctrl2 */
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL2_OFFSET                                                  	0x00000A08
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL2_SIZE                                                    	0x32

/* Field L1CACHE definition */
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL2__L1CACHE_POS                                            	0
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL2__L1CACHE_WIDTH                                          	4
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL2__L1CACHE_MASK                                           	(0xf << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL2__L1CACHE_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL2__L1CACHE_SET(x)                                         	(((x) & 0xf) << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL2__L1CACHE_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL2__L1CACHE_CLEAR                                          	(~MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL2__L1CACHE_MASK)

/* Field DPSR2P definition */
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL2__DPSR2P_POS                                             	4
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL2__DPSR2P_WIDTH                                           	4
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL2__DPSR2P_MASK                                            	(0xf << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL2__DPSR2P_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL2__DPSR2P_SET(x)                                          	(((x) & 0xf) << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL2__DPSR2P_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL2__DPSR2P_CLEAR                                           	(~MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL2__DPSR2P_MASK)

/* Field ROM definition */
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL2__ROM_POS                                                	8
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL2__ROM_WIDTH                                              	8
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL2__ROM_MASK                                               	(0xff << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL2__ROM_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL2__ROM_SET(x)                                             	(((x) & 0xff) << MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL2__ROM_POS)
#define MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL2__ROM_CLEAR                                              	(~MCU_GBL_CFG_SEC_MCU_SRAM_RWTC_CTRL2__ROM_MASK)

/* Register cfg_sec_SPROT_ROM_0_PWR_ctrl */
#define MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL_OFFSET                                                 	0x00000A0C
#define MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL_SIZE                                                   	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL__SD_POS                                                	0
#define MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL__SD_WIDTH                                              	1
#define MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL__SD_MASK                                               	(0x1 << MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL__SD_SET(x)                                             	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL__SD_CLEAR                                              	(~MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL__DSLP_POS                                              	1
#define MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL__DSLP_WIDTH                                            	1
#define MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL__DSLP_MASK                                             	(0x1 << MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL__DSLP_SET(x)                                           	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL__DSLP_CLEAR                                            	(~MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL__SLP_POS                                               	2
#define MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL__SLP_WIDTH                                             	1
#define MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL__SLP_MASK                                              	(0x1 << MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL__SLP_SET(x)                                            	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL__SLP_CLEAR                                             	(~MCU_GBL_CFG_SEC_SPROT_ROM_0_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_SPROT_ROM_1_PWR_ctrl */
#define MCU_GBL_CFG_SEC_SPROT_ROM_1_PWR_CTRL_OFFSET                                                 	0x00000A10
#define MCU_GBL_CFG_SEC_SPROT_ROM_1_PWR_CTRL_SIZE                                                   	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_SPROT_ROM_1_PWR_CTRL__SD_POS                                                	0
#define MCU_GBL_CFG_SEC_SPROT_ROM_1_PWR_CTRL__SD_WIDTH                                              	1
#define MCU_GBL_CFG_SEC_SPROT_ROM_1_PWR_CTRL__SD_MASK                                               	(0x1 << MCU_GBL_CFG_SEC_SPROT_ROM_1_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_SPROT_ROM_1_PWR_CTRL__SD_SET(x)                                             	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_ROM_1_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_SPROT_ROM_1_PWR_CTRL__SD_CLEAR                                              	(~MCU_GBL_CFG_SEC_SPROT_ROM_1_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_SPROT_ROM_1_PWR_CTRL__DSLP_POS                                              	1
#define MCU_GBL_CFG_SEC_SPROT_ROM_1_PWR_CTRL__DSLP_WIDTH                                            	1
#define MCU_GBL_CFG_SEC_SPROT_ROM_1_PWR_CTRL__DSLP_MASK                                             	(0x1 << MCU_GBL_CFG_SEC_SPROT_ROM_1_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_ROM_1_PWR_CTRL__DSLP_SET(x)                                           	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_ROM_1_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_ROM_1_PWR_CTRL__DSLP_CLEAR                                            	(~MCU_GBL_CFG_SEC_SPROT_ROM_1_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_SPROT_ROM_1_PWR_CTRL__SLP_POS                                               	2
#define MCU_GBL_CFG_SEC_SPROT_ROM_1_PWR_CTRL__SLP_WIDTH                                             	1
#define MCU_GBL_CFG_SEC_SPROT_ROM_1_PWR_CTRL__SLP_MASK                                              	(0x1 << MCU_GBL_CFG_SEC_SPROT_ROM_1_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_ROM_1_PWR_CTRL__SLP_SET(x)                                            	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_ROM_1_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_ROM_1_PWR_CTRL__SLP_CLEAR                                             	(~MCU_GBL_CFG_SEC_SPROT_ROM_1_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_SPROT_ROM_2_PWR_ctrl */
#define MCU_GBL_CFG_SEC_SPROT_ROM_2_PWR_CTRL_OFFSET                                                 	0x00000A14
#define MCU_GBL_CFG_SEC_SPROT_ROM_2_PWR_CTRL_SIZE                                                   	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_SPROT_ROM_2_PWR_CTRL__SD_POS                                                	0
#define MCU_GBL_CFG_SEC_SPROT_ROM_2_PWR_CTRL__SD_WIDTH                                              	1
#define MCU_GBL_CFG_SEC_SPROT_ROM_2_PWR_CTRL__SD_MASK                                               	(0x1 << MCU_GBL_CFG_SEC_SPROT_ROM_2_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_SPROT_ROM_2_PWR_CTRL__SD_SET(x)                                             	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_ROM_2_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_SPROT_ROM_2_PWR_CTRL__SD_CLEAR                                              	(~MCU_GBL_CFG_SEC_SPROT_ROM_2_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_SPROT_ROM_2_PWR_CTRL__DSLP_POS                                              	1
#define MCU_GBL_CFG_SEC_SPROT_ROM_2_PWR_CTRL__DSLP_WIDTH                                            	1
#define MCU_GBL_CFG_SEC_SPROT_ROM_2_PWR_CTRL__DSLP_MASK                                             	(0x1 << MCU_GBL_CFG_SEC_SPROT_ROM_2_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_ROM_2_PWR_CTRL__DSLP_SET(x)                                           	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_ROM_2_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_ROM_2_PWR_CTRL__DSLP_CLEAR                                            	(~MCU_GBL_CFG_SEC_SPROT_ROM_2_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_SPROT_ROM_2_PWR_CTRL__SLP_POS                                               	2
#define MCU_GBL_CFG_SEC_SPROT_ROM_2_PWR_CTRL__SLP_WIDTH                                             	1
#define MCU_GBL_CFG_SEC_SPROT_ROM_2_PWR_CTRL__SLP_MASK                                              	(0x1 << MCU_GBL_CFG_SEC_SPROT_ROM_2_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_ROM_2_PWR_CTRL__SLP_SET(x)                                            	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_ROM_2_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_ROM_2_PWR_CTRL__SLP_CLEAR                                             	(~MCU_GBL_CFG_SEC_SPROT_ROM_2_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_SPROT_ROM_3_PWR_ctrl */
#define MCU_GBL_CFG_SEC_SPROT_ROM_3_PWR_CTRL_OFFSET                                                 	0x00000A18
#define MCU_GBL_CFG_SEC_SPROT_ROM_3_PWR_CTRL_SIZE                                                   	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_SPROT_ROM_3_PWR_CTRL__SD_POS                                                	0
#define MCU_GBL_CFG_SEC_SPROT_ROM_3_PWR_CTRL__SD_WIDTH                                              	1
#define MCU_GBL_CFG_SEC_SPROT_ROM_3_PWR_CTRL__SD_MASK                                               	(0x1 << MCU_GBL_CFG_SEC_SPROT_ROM_3_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_SPROT_ROM_3_PWR_CTRL__SD_SET(x)                                             	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_ROM_3_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_SPROT_ROM_3_PWR_CTRL__SD_CLEAR                                              	(~MCU_GBL_CFG_SEC_SPROT_ROM_3_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_SPROT_ROM_3_PWR_CTRL__DSLP_POS                                              	1
#define MCU_GBL_CFG_SEC_SPROT_ROM_3_PWR_CTRL__DSLP_WIDTH                                            	1
#define MCU_GBL_CFG_SEC_SPROT_ROM_3_PWR_CTRL__DSLP_MASK                                             	(0x1 << MCU_GBL_CFG_SEC_SPROT_ROM_3_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_ROM_3_PWR_CTRL__DSLP_SET(x)                                           	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_ROM_3_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_ROM_3_PWR_CTRL__DSLP_CLEAR                                            	(~MCU_GBL_CFG_SEC_SPROT_ROM_3_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_SPROT_ROM_3_PWR_CTRL__SLP_POS                                               	2
#define MCU_GBL_CFG_SEC_SPROT_ROM_3_PWR_CTRL__SLP_WIDTH                                             	1
#define MCU_GBL_CFG_SEC_SPROT_ROM_3_PWR_CTRL__SLP_MASK                                              	(0x1 << MCU_GBL_CFG_SEC_SPROT_ROM_3_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_ROM_3_PWR_CTRL__SLP_SET(x)                                            	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_ROM_3_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_ROM_3_PWR_CTRL__SLP_CLEAR                                             	(~MCU_GBL_CFG_SEC_SPROT_ROM_3_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_SPROT_SRAM_0_PWR_ctrl */
#define MCU_GBL_CFG_SEC_SPROT_SRAM_0_PWR_CTRL_OFFSET                                                	0x00000A1C
#define MCU_GBL_CFG_SEC_SPROT_SRAM_0_PWR_CTRL_SIZE                                                  	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_SPROT_SRAM_0_PWR_CTRL__SD_POS                                               	0
#define MCU_GBL_CFG_SEC_SPROT_SRAM_0_PWR_CTRL__SD_WIDTH                                             	1
#define MCU_GBL_CFG_SEC_SPROT_SRAM_0_PWR_CTRL__SD_MASK                                              	(0x1 << MCU_GBL_CFG_SEC_SPROT_SRAM_0_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_0_PWR_CTRL__SD_SET(x)                                            	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_SRAM_0_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_0_PWR_CTRL__SD_CLEAR                                             	(~MCU_GBL_CFG_SEC_SPROT_SRAM_0_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_SPROT_SRAM_0_PWR_CTRL__DSLP_POS                                             	1
#define MCU_GBL_CFG_SEC_SPROT_SRAM_0_PWR_CTRL__DSLP_WIDTH                                           	1
#define MCU_GBL_CFG_SEC_SPROT_SRAM_0_PWR_CTRL__DSLP_MASK                                            	(0x1 << MCU_GBL_CFG_SEC_SPROT_SRAM_0_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_0_PWR_CTRL__DSLP_SET(x)                                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_SRAM_0_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_0_PWR_CTRL__DSLP_CLEAR                                           	(~MCU_GBL_CFG_SEC_SPROT_SRAM_0_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_SPROT_SRAM_0_PWR_CTRL__SLP_POS                                              	2
#define MCU_GBL_CFG_SEC_SPROT_SRAM_0_PWR_CTRL__SLP_WIDTH                                            	1
#define MCU_GBL_CFG_SEC_SPROT_SRAM_0_PWR_CTRL__SLP_MASK                                             	(0x1 << MCU_GBL_CFG_SEC_SPROT_SRAM_0_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_0_PWR_CTRL__SLP_SET(x)                                           	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_SRAM_0_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_0_PWR_CTRL__SLP_CLEAR                                            	(~MCU_GBL_CFG_SEC_SPROT_SRAM_0_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_SPROT_SRAM_1_PWR_ctrl */
#define MCU_GBL_CFG_SEC_SPROT_SRAM_1_PWR_CTRL_OFFSET                                                	0x00000A20
#define MCU_GBL_CFG_SEC_SPROT_SRAM_1_PWR_CTRL_SIZE                                                  	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_SPROT_SRAM_1_PWR_CTRL__SD_POS                                               	0
#define MCU_GBL_CFG_SEC_SPROT_SRAM_1_PWR_CTRL__SD_WIDTH                                             	1
#define MCU_GBL_CFG_SEC_SPROT_SRAM_1_PWR_CTRL__SD_MASK                                              	(0x1 << MCU_GBL_CFG_SEC_SPROT_SRAM_1_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_1_PWR_CTRL__SD_SET(x)                                            	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_SRAM_1_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_1_PWR_CTRL__SD_CLEAR                                             	(~MCU_GBL_CFG_SEC_SPROT_SRAM_1_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_SPROT_SRAM_1_PWR_CTRL__DSLP_POS                                             	1
#define MCU_GBL_CFG_SEC_SPROT_SRAM_1_PWR_CTRL__DSLP_WIDTH                                           	1
#define MCU_GBL_CFG_SEC_SPROT_SRAM_1_PWR_CTRL__DSLP_MASK                                            	(0x1 << MCU_GBL_CFG_SEC_SPROT_SRAM_1_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_1_PWR_CTRL__DSLP_SET(x)                                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_SRAM_1_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_1_PWR_CTRL__DSLP_CLEAR                                           	(~MCU_GBL_CFG_SEC_SPROT_SRAM_1_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_SPROT_SRAM_1_PWR_CTRL__SLP_POS                                              	2
#define MCU_GBL_CFG_SEC_SPROT_SRAM_1_PWR_CTRL__SLP_WIDTH                                            	1
#define MCU_GBL_CFG_SEC_SPROT_SRAM_1_PWR_CTRL__SLP_MASK                                             	(0x1 << MCU_GBL_CFG_SEC_SPROT_SRAM_1_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_1_PWR_CTRL__SLP_SET(x)                                           	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_SRAM_1_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_1_PWR_CTRL__SLP_CLEAR                                            	(~MCU_GBL_CFG_SEC_SPROT_SRAM_1_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_SPROT_SRAM_2_PWR_ctrl */
#define MCU_GBL_CFG_SEC_SPROT_SRAM_2_PWR_CTRL_OFFSET                                                	0x00000A24
#define MCU_GBL_CFG_SEC_SPROT_SRAM_2_PWR_CTRL_SIZE                                                  	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_SPROT_SRAM_2_PWR_CTRL__SD_POS                                               	0
#define MCU_GBL_CFG_SEC_SPROT_SRAM_2_PWR_CTRL__SD_WIDTH                                             	1
#define MCU_GBL_CFG_SEC_SPROT_SRAM_2_PWR_CTRL__SD_MASK                                              	(0x1 << MCU_GBL_CFG_SEC_SPROT_SRAM_2_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_2_PWR_CTRL__SD_SET(x)                                            	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_SRAM_2_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_2_PWR_CTRL__SD_CLEAR                                             	(~MCU_GBL_CFG_SEC_SPROT_SRAM_2_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_SPROT_SRAM_2_PWR_CTRL__DSLP_POS                                             	1
#define MCU_GBL_CFG_SEC_SPROT_SRAM_2_PWR_CTRL__DSLP_WIDTH                                           	1
#define MCU_GBL_CFG_SEC_SPROT_SRAM_2_PWR_CTRL__DSLP_MASK                                            	(0x1 << MCU_GBL_CFG_SEC_SPROT_SRAM_2_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_2_PWR_CTRL__DSLP_SET(x)                                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_SRAM_2_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_2_PWR_CTRL__DSLP_CLEAR                                           	(~MCU_GBL_CFG_SEC_SPROT_SRAM_2_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_SPROT_SRAM_2_PWR_CTRL__SLP_POS                                              	2
#define MCU_GBL_CFG_SEC_SPROT_SRAM_2_PWR_CTRL__SLP_WIDTH                                            	1
#define MCU_GBL_CFG_SEC_SPROT_SRAM_2_PWR_CTRL__SLP_MASK                                             	(0x1 << MCU_GBL_CFG_SEC_SPROT_SRAM_2_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_2_PWR_CTRL__SLP_SET(x)                                           	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_SRAM_2_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_2_PWR_CTRL__SLP_CLEAR                                            	(~MCU_GBL_CFG_SEC_SPROT_SRAM_2_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_SPROT_SRAM_3_PWR_ctrl */
#define MCU_GBL_CFG_SEC_SPROT_SRAM_3_PWR_CTRL_OFFSET                                                	0x00000A28
#define MCU_GBL_CFG_SEC_SPROT_SRAM_3_PWR_CTRL_SIZE                                                  	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_SPROT_SRAM_3_PWR_CTRL__SD_POS                                               	0
#define MCU_GBL_CFG_SEC_SPROT_SRAM_3_PWR_CTRL__SD_WIDTH                                             	1
#define MCU_GBL_CFG_SEC_SPROT_SRAM_3_PWR_CTRL__SD_MASK                                              	(0x1 << MCU_GBL_CFG_SEC_SPROT_SRAM_3_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_3_PWR_CTRL__SD_SET(x)                                            	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_SRAM_3_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_3_PWR_CTRL__SD_CLEAR                                             	(~MCU_GBL_CFG_SEC_SPROT_SRAM_3_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_SPROT_SRAM_3_PWR_CTRL__DSLP_POS                                             	1
#define MCU_GBL_CFG_SEC_SPROT_SRAM_3_PWR_CTRL__DSLP_WIDTH                                           	1
#define MCU_GBL_CFG_SEC_SPROT_SRAM_3_PWR_CTRL__DSLP_MASK                                            	(0x1 << MCU_GBL_CFG_SEC_SPROT_SRAM_3_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_3_PWR_CTRL__DSLP_SET(x)                                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_SRAM_3_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_3_PWR_CTRL__DSLP_CLEAR                                           	(~MCU_GBL_CFG_SEC_SPROT_SRAM_3_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_SPROT_SRAM_3_PWR_CTRL__SLP_POS                                              	2
#define MCU_GBL_CFG_SEC_SPROT_SRAM_3_PWR_CTRL__SLP_WIDTH                                            	1
#define MCU_GBL_CFG_SEC_SPROT_SRAM_3_PWR_CTRL__SLP_MASK                                             	(0x1 << MCU_GBL_CFG_SEC_SPROT_SRAM_3_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_3_PWR_CTRL__SLP_SET(x)                                           	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_SRAM_3_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_3_PWR_CTRL__SLP_CLEAR                                            	(~MCU_GBL_CFG_SEC_SPROT_SRAM_3_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_SPROT_SRAM_4_PWR_ctrl */
#define MCU_GBL_CFG_SEC_SPROT_SRAM_4_PWR_CTRL_OFFSET                                                	0x00000A2C
#define MCU_GBL_CFG_SEC_SPROT_SRAM_4_PWR_CTRL_SIZE                                                  	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_SPROT_SRAM_4_PWR_CTRL__SD_POS                                               	0
#define MCU_GBL_CFG_SEC_SPROT_SRAM_4_PWR_CTRL__SD_WIDTH                                             	1
#define MCU_GBL_CFG_SEC_SPROT_SRAM_4_PWR_CTRL__SD_MASK                                              	(0x1 << MCU_GBL_CFG_SEC_SPROT_SRAM_4_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_4_PWR_CTRL__SD_SET(x)                                            	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_SRAM_4_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_4_PWR_CTRL__SD_CLEAR                                             	(~MCU_GBL_CFG_SEC_SPROT_SRAM_4_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_SPROT_SRAM_4_PWR_CTRL__DSLP_POS                                             	1
#define MCU_GBL_CFG_SEC_SPROT_SRAM_4_PWR_CTRL__DSLP_WIDTH                                           	1
#define MCU_GBL_CFG_SEC_SPROT_SRAM_4_PWR_CTRL__DSLP_MASK                                            	(0x1 << MCU_GBL_CFG_SEC_SPROT_SRAM_4_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_4_PWR_CTRL__DSLP_SET(x)                                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_SRAM_4_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_4_PWR_CTRL__DSLP_CLEAR                                           	(~MCU_GBL_CFG_SEC_SPROT_SRAM_4_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_SPROT_SRAM_4_PWR_CTRL__SLP_POS                                              	2
#define MCU_GBL_CFG_SEC_SPROT_SRAM_4_PWR_CTRL__SLP_WIDTH                                            	1
#define MCU_GBL_CFG_SEC_SPROT_SRAM_4_PWR_CTRL__SLP_MASK                                             	(0x1 << MCU_GBL_CFG_SEC_SPROT_SRAM_4_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_4_PWR_CTRL__SLP_SET(x)                                           	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_SRAM_4_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_4_PWR_CTRL__SLP_CLEAR                                            	(~MCU_GBL_CFG_SEC_SPROT_SRAM_4_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_SPROT_SRAM_5_PWR_ctrl */
#define MCU_GBL_CFG_SEC_SPROT_SRAM_5_PWR_CTRL_OFFSET                                                	0x00000A30
#define MCU_GBL_CFG_SEC_SPROT_SRAM_5_PWR_CTRL_SIZE                                                  	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_SPROT_SRAM_5_PWR_CTRL__SD_POS                                               	0
#define MCU_GBL_CFG_SEC_SPROT_SRAM_5_PWR_CTRL__SD_WIDTH                                             	1
#define MCU_GBL_CFG_SEC_SPROT_SRAM_5_PWR_CTRL__SD_MASK                                              	(0x1 << MCU_GBL_CFG_SEC_SPROT_SRAM_5_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_5_PWR_CTRL__SD_SET(x)                                            	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_SRAM_5_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_5_PWR_CTRL__SD_CLEAR                                             	(~MCU_GBL_CFG_SEC_SPROT_SRAM_5_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_SPROT_SRAM_5_PWR_CTRL__DSLP_POS                                             	1
#define MCU_GBL_CFG_SEC_SPROT_SRAM_5_PWR_CTRL__DSLP_WIDTH                                           	1
#define MCU_GBL_CFG_SEC_SPROT_SRAM_5_PWR_CTRL__DSLP_MASK                                            	(0x1 << MCU_GBL_CFG_SEC_SPROT_SRAM_5_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_5_PWR_CTRL__DSLP_SET(x)                                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_SRAM_5_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_5_PWR_CTRL__DSLP_CLEAR                                           	(~MCU_GBL_CFG_SEC_SPROT_SRAM_5_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_SPROT_SRAM_5_PWR_CTRL__SLP_POS                                              	2
#define MCU_GBL_CFG_SEC_SPROT_SRAM_5_PWR_CTRL__SLP_WIDTH                                            	1
#define MCU_GBL_CFG_SEC_SPROT_SRAM_5_PWR_CTRL__SLP_MASK                                             	(0x1 << MCU_GBL_CFG_SEC_SPROT_SRAM_5_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_5_PWR_CTRL__SLP_SET(x)                                           	(((x) & 0x1) << MCU_GBL_CFG_SEC_SPROT_SRAM_5_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_SPROT_SRAM_5_PWR_CTRL__SLP_CLEAR                                            	(~MCU_GBL_CFG_SEC_SPROT_SRAM_5_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_SYS_ROM_PWR_ctrl */
#define MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL_OFFSET                                                     	0x00000A34
#define MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL_SIZE                                                       	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL__SD_POS                                                    	0
#define MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL__SD_WIDTH                                                  	1
#define MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL__SD_MASK                                                   	(0x1 << MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL__SD_SET(x)                                                 	(((x) & 0x1) << MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL__SD_CLEAR                                                  	(~MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL__DSLP_POS                                                  	1
#define MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL__DSLP_WIDTH                                                	1
#define MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL__DSLP_MASK                                                 	(0x1 << MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL__DSLP_SET(x)                                               	(((x) & 0x1) << MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL__DSLP_CLEAR                                                	(~MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL__SLP_POS                                                   	2
#define MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL__SLP_WIDTH                                                 	1
#define MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL__SLP_MASK                                                  	(0x1 << MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL__SLP_SET(x)                                                	(((x) & 0x1) << MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL__SLP_CLEAR                                                 	(~MCU_GBL_CFG_SEC_SYS_ROM_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_SOC_ROM_PWR_ctrl */
#define MCU_GBL_CFG_SEC_SOC_ROM_PWR_CTRL_OFFSET                                                     	0x00000A38
#define MCU_GBL_CFG_SEC_SOC_ROM_PWR_CTRL_SIZE                                                       	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_SOC_ROM_PWR_CTRL__SD_POS                                                    	0
#define MCU_GBL_CFG_SEC_SOC_ROM_PWR_CTRL__SD_WIDTH                                                  	1
#define MCU_GBL_CFG_SEC_SOC_ROM_PWR_CTRL__SD_MASK                                                   	(0x1 << MCU_GBL_CFG_SEC_SOC_ROM_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_SOC_ROM_PWR_CTRL__SD_SET(x)                                                 	(((x) & 0x1) << MCU_GBL_CFG_SEC_SOC_ROM_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_SOC_ROM_PWR_CTRL__SD_CLEAR                                                  	(~MCU_GBL_CFG_SEC_SOC_ROM_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_SOC_ROM_PWR_CTRL__DSLP_POS                                                  	1
#define MCU_GBL_CFG_SEC_SOC_ROM_PWR_CTRL__DSLP_WIDTH                                                	1
#define MCU_GBL_CFG_SEC_SOC_ROM_PWR_CTRL__DSLP_MASK                                                 	(0x1 << MCU_GBL_CFG_SEC_SOC_ROM_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_SOC_ROM_PWR_CTRL__DSLP_SET(x)                                               	(((x) & 0x1) << MCU_GBL_CFG_SEC_SOC_ROM_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_SOC_ROM_PWR_CTRL__DSLP_CLEAR                                                	(~MCU_GBL_CFG_SEC_SOC_ROM_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_SOC_ROM_PWR_CTRL__SLP_POS                                                   	2
#define MCU_GBL_CFG_SEC_SOC_ROM_PWR_CTRL__SLP_WIDTH                                                 	1
#define MCU_GBL_CFG_SEC_SOC_ROM_PWR_CTRL__SLP_MASK                                                  	(0x1 << MCU_GBL_CFG_SEC_SOC_ROM_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_SOC_ROM_PWR_CTRL__SLP_SET(x)                                                	(((x) & 0x1) << MCU_GBL_CFG_SEC_SOC_ROM_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_SOC_ROM_PWR_CTRL__SLP_CLEAR                                                 	(~MCU_GBL_CFG_SEC_SOC_ROM_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_MCU_ICACHE_TAG_SRAM_PWR_ctrl */
#define MCU_GBL_CFG_SEC_MCU_ICACHE_TAG_SRAM_PWR_CTRL_OFFSET                                         	0x00000A3C
#define MCU_GBL_CFG_SEC_MCU_ICACHE_TAG_SRAM_PWR_CTRL_SIZE                                           	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_MCU_ICACHE_TAG_SRAM_PWR_CTRL__SD_POS                                        	0
#define MCU_GBL_CFG_SEC_MCU_ICACHE_TAG_SRAM_PWR_CTRL__SD_WIDTH                                      	1
#define MCU_GBL_CFG_SEC_MCU_ICACHE_TAG_SRAM_PWR_CTRL__SD_MASK                                       	(0x1 << MCU_GBL_CFG_SEC_MCU_ICACHE_TAG_SRAM_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_ICACHE_TAG_SRAM_PWR_CTRL__SD_SET(x)                                     	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_ICACHE_TAG_SRAM_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_ICACHE_TAG_SRAM_PWR_CTRL__SD_CLEAR                                      	(~MCU_GBL_CFG_SEC_MCU_ICACHE_TAG_SRAM_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_MCU_ICACHE_TAG_SRAM_PWR_CTRL__DSLP_POS                                      	1
#define MCU_GBL_CFG_SEC_MCU_ICACHE_TAG_SRAM_PWR_CTRL__DSLP_WIDTH                                    	1
#define MCU_GBL_CFG_SEC_MCU_ICACHE_TAG_SRAM_PWR_CTRL__DSLP_MASK                                     	(0x1 << MCU_GBL_CFG_SEC_MCU_ICACHE_TAG_SRAM_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_ICACHE_TAG_SRAM_PWR_CTRL__DSLP_SET(x)                                   	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_ICACHE_TAG_SRAM_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_ICACHE_TAG_SRAM_PWR_CTRL__DSLP_CLEAR                                    	(~MCU_GBL_CFG_SEC_MCU_ICACHE_TAG_SRAM_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_MCU_ICACHE_TAG_SRAM_PWR_CTRL__SLP_POS                                       	2
#define MCU_GBL_CFG_SEC_MCU_ICACHE_TAG_SRAM_PWR_CTRL__SLP_WIDTH                                     	1
#define MCU_GBL_CFG_SEC_MCU_ICACHE_TAG_SRAM_PWR_CTRL__SLP_MASK                                      	(0x1 << MCU_GBL_CFG_SEC_MCU_ICACHE_TAG_SRAM_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_ICACHE_TAG_SRAM_PWR_CTRL__SLP_SET(x)                                    	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_ICACHE_TAG_SRAM_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_ICACHE_TAG_SRAM_PWR_CTRL__SLP_CLEAR                                     	(~MCU_GBL_CFG_SEC_MCU_ICACHE_TAG_SRAM_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_MCU_ICACHE_DATA_SRAM_PWR_ctrl */
#define MCU_GBL_CFG_SEC_MCU_ICACHE_DATA_SRAM_PWR_CTRL_OFFSET                                        	0x00000A40
#define MCU_GBL_CFG_SEC_MCU_ICACHE_DATA_SRAM_PWR_CTRL_SIZE                                          	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_MCU_ICACHE_DATA_SRAM_PWR_CTRL__SD_POS                                       	0
#define MCU_GBL_CFG_SEC_MCU_ICACHE_DATA_SRAM_PWR_CTRL__SD_WIDTH                                     	1
#define MCU_GBL_CFG_SEC_MCU_ICACHE_DATA_SRAM_PWR_CTRL__SD_MASK                                      	(0x1 << MCU_GBL_CFG_SEC_MCU_ICACHE_DATA_SRAM_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_ICACHE_DATA_SRAM_PWR_CTRL__SD_SET(x)                                    	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_ICACHE_DATA_SRAM_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_ICACHE_DATA_SRAM_PWR_CTRL__SD_CLEAR                                     	(~MCU_GBL_CFG_SEC_MCU_ICACHE_DATA_SRAM_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_MCU_ICACHE_DATA_SRAM_PWR_CTRL__DSLP_POS                                     	1
#define MCU_GBL_CFG_SEC_MCU_ICACHE_DATA_SRAM_PWR_CTRL__DSLP_WIDTH                                   	1
#define MCU_GBL_CFG_SEC_MCU_ICACHE_DATA_SRAM_PWR_CTRL__DSLP_MASK                                    	(0x1 << MCU_GBL_CFG_SEC_MCU_ICACHE_DATA_SRAM_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_ICACHE_DATA_SRAM_PWR_CTRL__DSLP_SET(x)                                  	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_ICACHE_DATA_SRAM_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_ICACHE_DATA_SRAM_PWR_CTRL__DSLP_CLEAR                                   	(~MCU_GBL_CFG_SEC_MCU_ICACHE_DATA_SRAM_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_MCU_ICACHE_DATA_SRAM_PWR_CTRL__SLP_POS                                      	2
#define MCU_GBL_CFG_SEC_MCU_ICACHE_DATA_SRAM_PWR_CTRL__SLP_WIDTH                                    	1
#define MCU_GBL_CFG_SEC_MCU_ICACHE_DATA_SRAM_PWR_CTRL__SLP_MASK                                     	(0x1 << MCU_GBL_CFG_SEC_MCU_ICACHE_DATA_SRAM_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_ICACHE_DATA_SRAM_PWR_CTRL__SLP_SET(x)                                   	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_ICACHE_DATA_SRAM_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_ICACHE_DATA_SRAM_PWR_CTRL__SLP_CLEAR                                    	(~MCU_GBL_CFG_SEC_MCU_ICACHE_DATA_SRAM_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_MCU_DCACHE_TAG_SRAM_PWR_ctrl */
#define MCU_GBL_CFG_SEC_MCU_DCACHE_TAG_SRAM_PWR_CTRL_OFFSET                                         	0x00000A44
#define MCU_GBL_CFG_SEC_MCU_DCACHE_TAG_SRAM_PWR_CTRL_SIZE                                           	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_MCU_DCACHE_TAG_SRAM_PWR_CTRL__SD_POS                                        	0
#define MCU_GBL_CFG_SEC_MCU_DCACHE_TAG_SRAM_PWR_CTRL__SD_WIDTH                                      	1
#define MCU_GBL_CFG_SEC_MCU_DCACHE_TAG_SRAM_PWR_CTRL__SD_MASK                                       	(0x1 << MCU_GBL_CFG_SEC_MCU_DCACHE_TAG_SRAM_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_DCACHE_TAG_SRAM_PWR_CTRL__SD_SET(x)                                     	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_DCACHE_TAG_SRAM_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_DCACHE_TAG_SRAM_PWR_CTRL__SD_CLEAR                                      	(~MCU_GBL_CFG_SEC_MCU_DCACHE_TAG_SRAM_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_MCU_DCACHE_TAG_SRAM_PWR_CTRL__DSLP_POS                                      	1
#define MCU_GBL_CFG_SEC_MCU_DCACHE_TAG_SRAM_PWR_CTRL__DSLP_WIDTH                                    	1
#define MCU_GBL_CFG_SEC_MCU_DCACHE_TAG_SRAM_PWR_CTRL__DSLP_MASK                                     	(0x1 << MCU_GBL_CFG_SEC_MCU_DCACHE_TAG_SRAM_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_DCACHE_TAG_SRAM_PWR_CTRL__DSLP_SET(x)                                   	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_DCACHE_TAG_SRAM_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_DCACHE_TAG_SRAM_PWR_CTRL__DSLP_CLEAR                                    	(~MCU_GBL_CFG_SEC_MCU_DCACHE_TAG_SRAM_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_MCU_DCACHE_TAG_SRAM_PWR_CTRL__SLP_POS                                       	2
#define MCU_GBL_CFG_SEC_MCU_DCACHE_TAG_SRAM_PWR_CTRL__SLP_WIDTH                                     	1
#define MCU_GBL_CFG_SEC_MCU_DCACHE_TAG_SRAM_PWR_CTRL__SLP_MASK                                      	(0x1 << MCU_GBL_CFG_SEC_MCU_DCACHE_TAG_SRAM_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_DCACHE_TAG_SRAM_PWR_CTRL__SLP_SET(x)                                    	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_DCACHE_TAG_SRAM_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_DCACHE_TAG_SRAM_PWR_CTRL__SLP_CLEAR                                     	(~MCU_GBL_CFG_SEC_MCU_DCACHE_TAG_SRAM_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_MCU_DCACHE_DATA_SRAM_PWR_ctrl */
#define MCU_GBL_CFG_SEC_MCU_DCACHE_DATA_SRAM_PWR_CTRL_OFFSET                                        	0x00000A48
#define MCU_GBL_CFG_SEC_MCU_DCACHE_DATA_SRAM_PWR_CTRL_SIZE                                          	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_MCU_DCACHE_DATA_SRAM_PWR_CTRL__SD_POS                                       	0
#define MCU_GBL_CFG_SEC_MCU_DCACHE_DATA_SRAM_PWR_CTRL__SD_WIDTH                                     	1
#define MCU_GBL_CFG_SEC_MCU_DCACHE_DATA_SRAM_PWR_CTRL__SD_MASK                                      	(0x1 << MCU_GBL_CFG_SEC_MCU_DCACHE_DATA_SRAM_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_DCACHE_DATA_SRAM_PWR_CTRL__SD_SET(x)                                    	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_DCACHE_DATA_SRAM_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_DCACHE_DATA_SRAM_PWR_CTRL__SD_CLEAR                                     	(~MCU_GBL_CFG_SEC_MCU_DCACHE_DATA_SRAM_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_MCU_DCACHE_DATA_SRAM_PWR_CTRL__DSLP_POS                                     	1
#define MCU_GBL_CFG_SEC_MCU_DCACHE_DATA_SRAM_PWR_CTRL__DSLP_WIDTH                                   	1
#define MCU_GBL_CFG_SEC_MCU_DCACHE_DATA_SRAM_PWR_CTRL__DSLP_MASK                                    	(0x1 << MCU_GBL_CFG_SEC_MCU_DCACHE_DATA_SRAM_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_DCACHE_DATA_SRAM_PWR_CTRL__DSLP_SET(x)                                  	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_DCACHE_DATA_SRAM_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_DCACHE_DATA_SRAM_PWR_CTRL__DSLP_CLEAR                                   	(~MCU_GBL_CFG_SEC_MCU_DCACHE_DATA_SRAM_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_MCU_DCACHE_DATA_SRAM_PWR_CTRL__SLP_POS                                      	2
#define MCU_GBL_CFG_SEC_MCU_DCACHE_DATA_SRAM_PWR_CTRL__SLP_WIDTH                                    	1
#define MCU_GBL_CFG_SEC_MCU_DCACHE_DATA_SRAM_PWR_CTRL__SLP_MASK                                     	(0x1 << MCU_GBL_CFG_SEC_MCU_DCACHE_DATA_SRAM_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_DCACHE_DATA_SRAM_PWR_CTRL__SLP_SET(x)                                   	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_DCACHE_DATA_SRAM_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_DCACHE_DATA_SRAM_PWR_CTRL__SLP_CLEAR                                    	(~MCU_GBL_CFG_SEC_MCU_DCACHE_DATA_SRAM_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_MCU_ITCM_SRAM_PWR_ctrl */
#define MCU_GBL_CFG_SEC_MCU_ITCM_SRAM_PWR_CTRL_OFFSET                                               	0x00000A4C
#define MCU_GBL_CFG_SEC_MCU_ITCM_SRAM_PWR_CTRL_SIZE                                                 	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_MCU_ITCM_SRAM_PWR_CTRL__SD_POS                                              	0
#define MCU_GBL_CFG_SEC_MCU_ITCM_SRAM_PWR_CTRL__SD_WIDTH                                            	1
#define MCU_GBL_CFG_SEC_MCU_ITCM_SRAM_PWR_CTRL__SD_MASK                                             	(0x1 << MCU_GBL_CFG_SEC_MCU_ITCM_SRAM_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_ITCM_SRAM_PWR_CTRL__SD_SET(x)                                           	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_ITCM_SRAM_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_ITCM_SRAM_PWR_CTRL__SD_CLEAR                                            	(~MCU_GBL_CFG_SEC_MCU_ITCM_SRAM_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_MCU_ITCM_SRAM_PWR_CTRL__DSLP_POS                                            	1
#define MCU_GBL_CFG_SEC_MCU_ITCM_SRAM_PWR_CTRL__DSLP_WIDTH                                          	1
#define MCU_GBL_CFG_SEC_MCU_ITCM_SRAM_PWR_CTRL__DSLP_MASK                                           	(0x1 << MCU_GBL_CFG_SEC_MCU_ITCM_SRAM_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_ITCM_SRAM_PWR_CTRL__DSLP_SET(x)                                         	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_ITCM_SRAM_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_ITCM_SRAM_PWR_CTRL__DSLP_CLEAR                                          	(~MCU_GBL_CFG_SEC_MCU_ITCM_SRAM_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_MCU_ITCM_SRAM_PWR_CTRL__SLP_POS                                             	2
#define MCU_GBL_CFG_SEC_MCU_ITCM_SRAM_PWR_CTRL__SLP_WIDTH                                           	1
#define MCU_GBL_CFG_SEC_MCU_ITCM_SRAM_PWR_CTRL__SLP_MASK                                            	(0x1 << MCU_GBL_CFG_SEC_MCU_ITCM_SRAM_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_ITCM_SRAM_PWR_CTRL__SLP_SET(x)                                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_ITCM_SRAM_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_ITCM_SRAM_PWR_CTRL__SLP_CLEAR                                           	(~MCU_GBL_CFG_SEC_MCU_ITCM_SRAM_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_MCU_DTCM_SRAM_PWR_ctrl */
#define MCU_GBL_CFG_SEC_MCU_DTCM_SRAM_PWR_CTRL_OFFSET                                               	0x00000A50
#define MCU_GBL_CFG_SEC_MCU_DTCM_SRAM_PWR_CTRL_SIZE                                                 	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_MCU_DTCM_SRAM_PWR_CTRL__SD_POS                                              	0
#define MCU_GBL_CFG_SEC_MCU_DTCM_SRAM_PWR_CTRL__SD_WIDTH                                            	1
#define MCU_GBL_CFG_SEC_MCU_DTCM_SRAM_PWR_CTRL__SD_MASK                                             	(0x1 << MCU_GBL_CFG_SEC_MCU_DTCM_SRAM_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_DTCM_SRAM_PWR_CTRL__SD_SET(x)                                           	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_DTCM_SRAM_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_DTCM_SRAM_PWR_CTRL__SD_CLEAR                                            	(~MCU_GBL_CFG_SEC_MCU_DTCM_SRAM_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_MCU_DTCM_SRAM_PWR_CTRL__DSLP_POS                                            	1
#define MCU_GBL_CFG_SEC_MCU_DTCM_SRAM_PWR_CTRL__DSLP_WIDTH                                          	1
#define MCU_GBL_CFG_SEC_MCU_DTCM_SRAM_PWR_CTRL__DSLP_MASK                                           	(0x1 << MCU_GBL_CFG_SEC_MCU_DTCM_SRAM_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_DTCM_SRAM_PWR_CTRL__DSLP_SET(x)                                         	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_DTCM_SRAM_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_DTCM_SRAM_PWR_CTRL__DSLP_CLEAR                                          	(~MCU_GBL_CFG_SEC_MCU_DTCM_SRAM_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_MCU_DTCM_SRAM_PWR_CTRL__SLP_POS                                             	2
#define MCU_GBL_CFG_SEC_MCU_DTCM_SRAM_PWR_CTRL__SLP_WIDTH                                           	1
#define MCU_GBL_CFG_SEC_MCU_DTCM_SRAM_PWR_CTRL__SLP_MASK                                            	(0x1 << MCU_GBL_CFG_SEC_MCU_DTCM_SRAM_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_DTCM_SRAM_PWR_CTRL__SLP_SET(x)                                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_DTCM_SRAM_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_DTCM_SRAM_PWR_CTRL__SLP_CLEAR                                           	(~MCU_GBL_CFG_SEC_MCU_DTCM_SRAM_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_MCU_OTF_SRAM_0_PWR_ctrl */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_0_PWR_CTRL_OFFSET                                              	0x00000A54
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_0_PWR_CTRL_SIZE                                                	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_0_PWR_CTRL__SD_POS                                             	0
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_0_PWR_CTRL__SD_WIDTH                                           	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_0_PWR_CTRL__SD_MASK                                            	(0x1 << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_0_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_0_PWR_CTRL__SD_SET(x)                                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_0_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_0_PWR_CTRL__SD_CLEAR                                           	(~MCU_GBL_CFG_SEC_MCU_OTF_SRAM_0_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_0_PWR_CTRL__DSLP_POS                                           	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_0_PWR_CTRL__DSLP_WIDTH                                         	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_0_PWR_CTRL__DSLP_MASK                                          	(0x1 << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_0_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_0_PWR_CTRL__DSLP_SET(x)                                        	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_0_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_0_PWR_CTRL__DSLP_CLEAR                                         	(~MCU_GBL_CFG_SEC_MCU_OTF_SRAM_0_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_0_PWR_CTRL__SLP_POS                                            	2
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_0_PWR_CTRL__SLP_WIDTH                                          	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_0_PWR_CTRL__SLP_MASK                                           	(0x1 << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_0_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_0_PWR_CTRL__SLP_SET(x)                                         	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_0_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_0_PWR_CTRL__SLP_CLEAR                                          	(~MCU_GBL_CFG_SEC_MCU_OTF_SRAM_0_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_MCU_OTF_SRAM_1_PWR_ctrl */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_1_PWR_CTRL_OFFSET                                              	0x00000A58
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_1_PWR_CTRL_SIZE                                                	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_1_PWR_CTRL__SD_POS                                             	0
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_1_PWR_CTRL__SD_WIDTH                                           	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_1_PWR_CTRL__SD_MASK                                            	(0x1 << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_1_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_1_PWR_CTRL__SD_SET(x)                                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_1_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_1_PWR_CTRL__SD_CLEAR                                           	(~MCU_GBL_CFG_SEC_MCU_OTF_SRAM_1_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_1_PWR_CTRL__DSLP_POS                                           	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_1_PWR_CTRL__DSLP_WIDTH                                         	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_1_PWR_CTRL__DSLP_MASK                                          	(0x1 << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_1_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_1_PWR_CTRL__DSLP_SET(x)                                        	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_1_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_1_PWR_CTRL__DSLP_CLEAR                                         	(~MCU_GBL_CFG_SEC_MCU_OTF_SRAM_1_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_1_PWR_CTRL__SLP_POS                                            	2
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_1_PWR_CTRL__SLP_WIDTH                                          	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_1_PWR_CTRL__SLP_MASK                                           	(0x1 << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_1_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_1_PWR_CTRL__SLP_SET(x)                                         	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_1_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_1_PWR_CTRL__SLP_CLEAR                                          	(~MCU_GBL_CFG_SEC_MCU_OTF_SRAM_1_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_MCU_OTF_SRAM_2_PWR_ctrl */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_2_PWR_CTRL_OFFSET                                              	0x00000A5C
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_2_PWR_CTRL_SIZE                                                	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_2_PWR_CTRL__SD_POS                                             	0
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_2_PWR_CTRL__SD_WIDTH                                           	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_2_PWR_CTRL__SD_MASK                                            	(0x1 << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_2_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_2_PWR_CTRL__SD_SET(x)                                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_2_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_2_PWR_CTRL__SD_CLEAR                                           	(~MCU_GBL_CFG_SEC_MCU_OTF_SRAM_2_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_2_PWR_CTRL__DSLP_POS                                           	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_2_PWR_CTRL__DSLP_WIDTH                                         	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_2_PWR_CTRL__DSLP_MASK                                          	(0x1 << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_2_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_2_PWR_CTRL__DSLP_SET(x)                                        	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_2_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_2_PWR_CTRL__DSLP_CLEAR                                         	(~MCU_GBL_CFG_SEC_MCU_OTF_SRAM_2_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_2_PWR_CTRL__SLP_POS                                            	2
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_2_PWR_CTRL__SLP_WIDTH                                          	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_2_PWR_CTRL__SLP_MASK                                           	(0x1 << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_2_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_2_PWR_CTRL__SLP_SET(x)                                         	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_2_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_2_PWR_CTRL__SLP_CLEAR                                          	(~MCU_GBL_CFG_SEC_MCU_OTF_SRAM_2_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_MCU_OTF_SRAM_3_PWR_ctrl */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_3_PWR_CTRL_OFFSET                                              	0x00000A60
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_3_PWR_CTRL_SIZE                                                	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_3_PWR_CTRL__SD_POS                                             	0
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_3_PWR_CTRL__SD_WIDTH                                           	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_3_PWR_CTRL__SD_MASK                                            	(0x1 << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_3_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_3_PWR_CTRL__SD_SET(x)                                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_3_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_3_PWR_CTRL__SD_CLEAR                                           	(~MCU_GBL_CFG_SEC_MCU_OTF_SRAM_3_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_3_PWR_CTRL__DSLP_POS                                           	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_3_PWR_CTRL__DSLP_WIDTH                                         	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_3_PWR_CTRL__DSLP_MASK                                          	(0x1 << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_3_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_3_PWR_CTRL__DSLP_SET(x)                                        	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_3_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_3_PWR_CTRL__DSLP_CLEAR                                         	(~MCU_GBL_CFG_SEC_MCU_OTF_SRAM_3_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_3_PWR_CTRL__SLP_POS                                            	2
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_3_PWR_CTRL__SLP_WIDTH                                          	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_3_PWR_CTRL__SLP_MASK                                           	(0x1 << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_3_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_3_PWR_CTRL__SLP_SET(x)                                         	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_3_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_3_PWR_CTRL__SLP_CLEAR                                          	(~MCU_GBL_CFG_SEC_MCU_OTF_SRAM_3_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_MCU_OTF_SRAM_4_PWR_ctrl */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_4_PWR_CTRL_OFFSET                                              	0x00000A64
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_4_PWR_CTRL_SIZE                                                	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_4_PWR_CTRL__SD_POS                                             	0
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_4_PWR_CTRL__SD_WIDTH                                           	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_4_PWR_CTRL__SD_MASK                                            	(0x1 << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_4_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_4_PWR_CTRL__SD_SET(x)                                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_4_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_4_PWR_CTRL__SD_CLEAR                                           	(~MCU_GBL_CFG_SEC_MCU_OTF_SRAM_4_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_4_PWR_CTRL__DSLP_POS                                           	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_4_PWR_CTRL__DSLP_WIDTH                                         	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_4_PWR_CTRL__DSLP_MASK                                          	(0x1 << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_4_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_4_PWR_CTRL__DSLP_SET(x)                                        	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_4_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_4_PWR_CTRL__DSLP_CLEAR                                         	(~MCU_GBL_CFG_SEC_MCU_OTF_SRAM_4_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_4_PWR_CTRL__SLP_POS                                            	2
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_4_PWR_CTRL__SLP_WIDTH                                          	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_4_PWR_CTRL__SLP_MASK                                           	(0x1 << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_4_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_4_PWR_CTRL__SLP_SET(x)                                         	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_4_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_4_PWR_CTRL__SLP_CLEAR                                          	(~MCU_GBL_CFG_SEC_MCU_OTF_SRAM_4_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_MCU_OTF_SRAM_5_PWR_ctrl */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_5_PWR_CTRL_OFFSET                                              	0x00000A68
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_5_PWR_CTRL_SIZE                                                	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_5_PWR_CTRL__SD_POS                                             	0
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_5_PWR_CTRL__SD_WIDTH                                           	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_5_PWR_CTRL__SD_MASK                                            	(0x1 << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_5_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_5_PWR_CTRL__SD_SET(x)                                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_5_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_5_PWR_CTRL__SD_CLEAR                                           	(~MCU_GBL_CFG_SEC_MCU_OTF_SRAM_5_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_5_PWR_CTRL__DSLP_POS                                           	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_5_PWR_CTRL__DSLP_WIDTH                                         	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_5_PWR_CTRL__DSLP_MASK                                          	(0x1 << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_5_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_5_PWR_CTRL__DSLP_SET(x)                                        	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_5_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_5_PWR_CTRL__DSLP_CLEAR                                         	(~MCU_GBL_CFG_SEC_MCU_OTF_SRAM_5_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_5_PWR_CTRL__SLP_POS                                            	2
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_5_PWR_CTRL__SLP_WIDTH                                          	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_5_PWR_CTRL__SLP_MASK                                           	(0x1 << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_5_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_5_PWR_CTRL__SLP_SET(x)                                         	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_5_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_5_PWR_CTRL__SLP_CLEAR                                          	(~MCU_GBL_CFG_SEC_MCU_OTF_SRAM_5_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_MCU_OTF_SRAM_6_PWR_ctrl */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_6_PWR_CTRL_OFFSET                                              	0x00000A6C
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_6_PWR_CTRL_SIZE                                                	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_6_PWR_CTRL__SD_POS                                             	0
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_6_PWR_CTRL__SD_WIDTH                                           	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_6_PWR_CTRL__SD_MASK                                            	(0x1 << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_6_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_6_PWR_CTRL__SD_SET(x)                                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_6_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_6_PWR_CTRL__SD_CLEAR                                           	(~MCU_GBL_CFG_SEC_MCU_OTF_SRAM_6_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_6_PWR_CTRL__DSLP_POS                                           	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_6_PWR_CTRL__DSLP_WIDTH                                         	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_6_PWR_CTRL__DSLP_MASK                                          	(0x1 << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_6_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_6_PWR_CTRL__DSLP_SET(x)                                        	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_6_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_6_PWR_CTRL__DSLP_CLEAR                                         	(~MCU_GBL_CFG_SEC_MCU_OTF_SRAM_6_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_6_PWR_CTRL__SLP_POS                                            	2
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_6_PWR_CTRL__SLP_WIDTH                                          	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_6_PWR_CTRL__SLP_MASK                                           	(0x1 << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_6_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_6_PWR_CTRL__SLP_SET(x)                                         	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_6_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_6_PWR_CTRL__SLP_CLEAR                                          	(~MCU_GBL_CFG_SEC_MCU_OTF_SRAM_6_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_MCU_OTF_SRAM_7_PWR_ctrl */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_7_PWR_CTRL_OFFSET                                              	0x00000A70
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_7_PWR_CTRL_SIZE                                                	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_7_PWR_CTRL__SD_POS                                             	0
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_7_PWR_CTRL__SD_WIDTH                                           	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_7_PWR_CTRL__SD_MASK                                            	(0x1 << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_7_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_7_PWR_CTRL__SD_SET(x)                                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_7_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_7_PWR_CTRL__SD_CLEAR                                           	(~MCU_GBL_CFG_SEC_MCU_OTF_SRAM_7_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_7_PWR_CTRL__DSLP_POS                                           	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_7_PWR_CTRL__DSLP_WIDTH                                         	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_7_PWR_CTRL__DSLP_MASK                                          	(0x1 << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_7_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_7_PWR_CTRL__DSLP_SET(x)                                        	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_7_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_7_PWR_CTRL__DSLP_CLEAR                                         	(~MCU_GBL_CFG_SEC_MCU_OTF_SRAM_7_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_7_PWR_CTRL__SLP_POS                                            	2
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_7_PWR_CTRL__SLP_WIDTH                                          	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_7_PWR_CTRL__SLP_MASK                                           	(0x1 << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_7_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_7_PWR_CTRL__SLP_SET(x)                                         	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_7_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_7_PWR_CTRL__SLP_CLEAR                                          	(~MCU_GBL_CFG_SEC_MCU_OTF_SRAM_7_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_MCU_OTF_SRAM_8_PWR_ctrl */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_8_PWR_CTRL_OFFSET                                              	0x00000A74
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_8_PWR_CTRL_SIZE                                                	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_8_PWR_CTRL__SD_POS                                             	0
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_8_PWR_CTRL__SD_WIDTH                                           	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_8_PWR_CTRL__SD_MASK                                            	(0x1 << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_8_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_8_PWR_CTRL__SD_SET(x)                                          	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_8_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_8_PWR_CTRL__SD_CLEAR                                           	(~MCU_GBL_CFG_SEC_MCU_OTF_SRAM_8_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_8_PWR_CTRL__DSLP_POS                                           	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_8_PWR_CTRL__DSLP_WIDTH                                         	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_8_PWR_CTRL__DSLP_MASK                                          	(0x1 << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_8_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_8_PWR_CTRL__DSLP_SET(x)                                        	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_8_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_8_PWR_CTRL__DSLP_CLEAR                                         	(~MCU_GBL_CFG_SEC_MCU_OTF_SRAM_8_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_8_PWR_CTRL__SLP_POS                                            	2
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_8_PWR_CTRL__SLP_WIDTH                                          	1
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_8_PWR_CTRL__SLP_MASK                                           	(0x1 << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_8_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_8_PWR_CTRL__SLP_SET(x)                                         	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_OTF_SRAM_8_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_OTF_SRAM_8_PWR_CTRL__SLP_CLEAR                                          	(~MCU_GBL_CFG_SEC_MCU_OTF_SRAM_8_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_MCU_APP_CRYPTO_SRAM_PWR_ctrl */
#define MCU_GBL_CFG_SEC_MCU_APP_CRYPTO_SRAM_PWR_CTRL_OFFSET                                         	0x00000A78
#define MCU_GBL_CFG_SEC_MCU_APP_CRYPTO_SRAM_PWR_CTRL_SIZE                                           	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_MCU_APP_CRYPTO_SRAM_PWR_CTRL__SD_POS                                        	0
#define MCU_GBL_CFG_SEC_MCU_APP_CRYPTO_SRAM_PWR_CTRL__SD_WIDTH                                      	1
#define MCU_GBL_CFG_SEC_MCU_APP_CRYPTO_SRAM_PWR_CTRL__SD_MASK                                       	(0x1 << MCU_GBL_CFG_SEC_MCU_APP_CRYPTO_SRAM_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_APP_CRYPTO_SRAM_PWR_CTRL__SD_SET(x)                                     	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_APP_CRYPTO_SRAM_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_MCU_APP_CRYPTO_SRAM_PWR_CTRL__SD_CLEAR                                      	(~MCU_GBL_CFG_SEC_MCU_APP_CRYPTO_SRAM_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_MCU_APP_CRYPTO_SRAM_PWR_CTRL__DSLP_POS                                      	1
#define MCU_GBL_CFG_SEC_MCU_APP_CRYPTO_SRAM_PWR_CTRL__DSLP_WIDTH                                    	1
#define MCU_GBL_CFG_SEC_MCU_APP_CRYPTO_SRAM_PWR_CTRL__DSLP_MASK                                     	(0x1 << MCU_GBL_CFG_SEC_MCU_APP_CRYPTO_SRAM_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_APP_CRYPTO_SRAM_PWR_CTRL__DSLP_SET(x)                                   	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_APP_CRYPTO_SRAM_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_MCU_APP_CRYPTO_SRAM_PWR_CTRL__DSLP_CLEAR                                    	(~MCU_GBL_CFG_SEC_MCU_APP_CRYPTO_SRAM_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_MCU_APP_CRYPTO_SRAM_PWR_CTRL__SLP_POS                                       	2
#define MCU_GBL_CFG_SEC_MCU_APP_CRYPTO_SRAM_PWR_CTRL__SLP_WIDTH                                     	1
#define MCU_GBL_CFG_SEC_MCU_APP_CRYPTO_SRAM_PWR_CTRL__SLP_MASK                                      	(0x1 << MCU_GBL_CFG_SEC_MCU_APP_CRYPTO_SRAM_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_APP_CRYPTO_SRAM_PWR_CTRL__SLP_SET(x)                                    	(((x) & 0x1) << MCU_GBL_CFG_SEC_MCU_APP_CRYPTO_SRAM_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_MCU_APP_CRYPTO_SRAM_PWR_CTRL__SLP_CLEAR                                     	(~MCU_GBL_CFG_SEC_MCU_APP_CRYPTO_SRAM_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_BMC_BANK0_PWR_ctrl */
#define MCU_GBL_CFG_SEC_BMC_BANK0_PWR_CTRL_OFFSET                                                   	0x00000A7C
#define MCU_GBL_CFG_SEC_BMC_BANK0_PWR_CTRL_SIZE                                                     	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_BMC_BANK0_PWR_CTRL__SD_POS                                                  	0
#define MCU_GBL_CFG_SEC_BMC_BANK0_PWR_CTRL__SD_WIDTH                                                	1
#define MCU_GBL_CFG_SEC_BMC_BANK0_PWR_CTRL__SD_MASK                                                 	(0x1 << MCU_GBL_CFG_SEC_BMC_BANK0_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_BMC_BANK0_PWR_CTRL__SD_SET(x)                                               	(((x) & 0x1) << MCU_GBL_CFG_SEC_BMC_BANK0_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_BMC_BANK0_PWR_CTRL__SD_CLEAR                                                	(~MCU_GBL_CFG_SEC_BMC_BANK0_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_BMC_BANK0_PWR_CTRL__DSLP_POS                                                	1
#define MCU_GBL_CFG_SEC_BMC_BANK0_PWR_CTRL__DSLP_WIDTH                                              	1
#define MCU_GBL_CFG_SEC_BMC_BANK0_PWR_CTRL__DSLP_MASK                                               	(0x1 << MCU_GBL_CFG_SEC_BMC_BANK0_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_BMC_BANK0_PWR_CTRL__DSLP_SET(x)                                             	(((x) & 0x1) << MCU_GBL_CFG_SEC_BMC_BANK0_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_BMC_BANK0_PWR_CTRL__DSLP_CLEAR                                              	(~MCU_GBL_CFG_SEC_BMC_BANK0_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_BMC_BANK0_PWR_CTRL__SLP_POS                                                 	2
#define MCU_GBL_CFG_SEC_BMC_BANK0_PWR_CTRL__SLP_WIDTH                                               	1
#define MCU_GBL_CFG_SEC_BMC_BANK0_PWR_CTRL__SLP_MASK                                                	(0x1 << MCU_GBL_CFG_SEC_BMC_BANK0_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_BMC_BANK0_PWR_CTRL__SLP_SET(x)                                              	(((x) & 0x1) << MCU_GBL_CFG_SEC_BMC_BANK0_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_BMC_BANK0_PWR_CTRL__SLP_CLEAR                                               	(~MCU_GBL_CFG_SEC_BMC_BANK0_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_BMC_BANK1_PWR_ctrl */
#define MCU_GBL_CFG_SEC_BMC_BANK1_PWR_CTRL_OFFSET                                                   	0x00000A80
#define MCU_GBL_CFG_SEC_BMC_BANK1_PWR_CTRL_SIZE                                                     	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_BMC_BANK1_PWR_CTRL__SD_POS                                                  	0
#define MCU_GBL_CFG_SEC_BMC_BANK1_PWR_CTRL__SD_WIDTH                                                	1
#define MCU_GBL_CFG_SEC_BMC_BANK1_PWR_CTRL__SD_MASK                                                 	(0x1 << MCU_GBL_CFG_SEC_BMC_BANK1_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_BMC_BANK1_PWR_CTRL__SD_SET(x)                                               	(((x) & 0x1) << MCU_GBL_CFG_SEC_BMC_BANK1_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_BMC_BANK1_PWR_CTRL__SD_CLEAR                                                	(~MCU_GBL_CFG_SEC_BMC_BANK1_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_BMC_BANK1_PWR_CTRL__DSLP_POS                                                	1
#define MCU_GBL_CFG_SEC_BMC_BANK1_PWR_CTRL__DSLP_WIDTH                                              	1
#define MCU_GBL_CFG_SEC_BMC_BANK1_PWR_CTRL__DSLP_MASK                                               	(0x1 << MCU_GBL_CFG_SEC_BMC_BANK1_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_BMC_BANK1_PWR_CTRL__DSLP_SET(x)                                             	(((x) & 0x1) << MCU_GBL_CFG_SEC_BMC_BANK1_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_BMC_BANK1_PWR_CTRL__DSLP_CLEAR                                              	(~MCU_GBL_CFG_SEC_BMC_BANK1_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_BMC_BANK1_PWR_CTRL__SLP_POS                                                 	2
#define MCU_GBL_CFG_SEC_BMC_BANK1_PWR_CTRL__SLP_WIDTH                                               	1
#define MCU_GBL_CFG_SEC_BMC_BANK1_PWR_CTRL__SLP_MASK                                                	(0x1 << MCU_GBL_CFG_SEC_BMC_BANK1_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_BMC_BANK1_PWR_CTRL__SLP_SET(x)                                              	(((x) & 0x1) << MCU_GBL_CFG_SEC_BMC_BANK1_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_BMC_BANK1_PWR_CTRL__SLP_CLEAR                                               	(~MCU_GBL_CFG_SEC_BMC_BANK1_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_BMC_BANK2_PWR_ctrl */
#define MCU_GBL_CFG_SEC_BMC_BANK2_PWR_CTRL_OFFSET                                                   	0x00000A84
#define MCU_GBL_CFG_SEC_BMC_BANK2_PWR_CTRL_SIZE                                                     	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_BMC_BANK2_PWR_CTRL__SD_POS                                                  	0
#define MCU_GBL_CFG_SEC_BMC_BANK2_PWR_CTRL__SD_WIDTH                                                	1
#define MCU_GBL_CFG_SEC_BMC_BANK2_PWR_CTRL__SD_MASK                                                 	(0x1 << MCU_GBL_CFG_SEC_BMC_BANK2_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_BMC_BANK2_PWR_CTRL__SD_SET(x)                                               	(((x) & 0x1) << MCU_GBL_CFG_SEC_BMC_BANK2_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_BMC_BANK2_PWR_CTRL__SD_CLEAR                                                	(~MCU_GBL_CFG_SEC_BMC_BANK2_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_BMC_BANK2_PWR_CTRL__DSLP_POS                                                	1
#define MCU_GBL_CFG_SEC_BMC_BANK2_PWR_CTRL__DSLP_WIDTH                                              	1
#define MCU_GBL_CFG_SEC_BMC_BANK2_PWR_CTRL__DSLP_MASK                                               	(0x1 << MCU_GBL_CFG_SEC_BMC_BANK2_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_BMC_BANK2_PWR_CTRL__DSLP_SET(x)                                             	(((x) & 0x1) << MCU_GBL_CFG_SEC_BMC_BANK2_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_BMC_BANK2_PWR_CTRL__DSLP_CLEAR                                              	(~MCU_GBL_CFG_SEC_BMC_BANK2_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_BMC_BANK2_PWR_CTRL__SLP_POS                                                 	2
#define MCU_GBL_CFG_SEC_BMC_BANK2_PWR_CTRL__SLP_WIDTH                                               	1
#define MCU_GBL_CFG_SEC_BMC_BANK2_PWR_CTRL__SLP_MASK                                                	(0x1 << MCU_GBL_CFG_SEC_BMC_BANK2_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_BMC_BANK2_PWR_CTRL__SLP_SET(x)                                              	(((x) & 0x1) << MCU_GBL_CFG_SEC_BMC_BANK2_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_BMC_BANK2_PWR_CTRL__SLP_CLEAR                                               	(~MCU_GBL_CFG_SEC_BMC_BANK2_PWR_CTRL__SLP_MASK)

/* Register cfg_sec_BMC_BANK3_PWR_ctrl */
#define MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL_OFFSET                                                   	0x00000A88
#define MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL_SIZE                                                     	0x32

/* Field SD definition */
#define MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL__SD_POS                                                  	0
#define MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL__SD_WIDTH                                                	1
#define MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL__SD_MASK                                                 	(0x1 << MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL__SD_SET(x)                                               	(((x) & 0x1) << MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL__SD_POS)
#define MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL__SD_CLEAR                                                	(~MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL__SD_MASK)

/* Field DSLP definition */
#define MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL__DSLP_POS                                                	1
#define MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL__DSLP_WIDTH                                              	1
#define MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL__DSLP_MASK                                               	(0x1 << MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL__DSLP_SET(x)                                             	(((x) & 0x1) << MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL__DSLP_POS)
#define MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL__DSLP_CLEAR                                              	(~MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL__DSLP_MASK)

/* Field SLP definition */
#define MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL__SLP_POS                                                 	2
#define MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL__SLP_WIDTH                                               	1
#define MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL__SLP_MASK                                                	(0x1 << MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL__SLP_SET(x)                                              	(((x) & 0x1) << MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL__SLP_POS)
#define MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL__SLP_CLEAR                                               	(~MCU_GBL_CFG_SEC_BMC_BANK3_PWR_CTRL__SLP_MASK)

#ifdef __cplusplus
}
#endif

#endif /* _GLOBAL_SEC_REGISTERS_H_ */
