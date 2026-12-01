/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef _GSC_REGISTERS_H_
#define _GSC_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

//#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       1P0

/* Register GSC_REG_EM_NSPPCEXP0 */
#define GSC_REG_EM_NSPPCEXP0_OFFSET                                                                 	0x00000000
#define GSC_REG_EM_NSPPCEXP0_SIZE                                                                   	0x32

/* Field NSPPCEXP0_RSVD0 definition */
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_RSVD0_POS                                                   	0
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_RSVD0_WIDTH                                                 	1
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_RSVD0_MASK                                                  	(0x1 << GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_RSVD0_POS)
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_RSVD0_SET(x)                                                	(((x) & 0x1) << GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_RSVD0_POS)
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_RSVD0_CLEAR                                                 	(~GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_RSVD0_MASK)

/* Field NSPPCEXP0_GGC definition */
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_GGC_POS                                                     	1
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_GGC_WIDTH                                                   	1
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_GGC_MASK                                                    	(0x1 << GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_GGC_POS)
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_GGC_SET(x)                                                  	(((x) & 0x1) << GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_GGC_POS)
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_GGC_CLEAR                                                   	(~GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_GGC_MASK)

/* Field NSPPCEXP0_SPIS definition */
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_SPIS_POS                                                    	2
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_SPIS_WIDTH                                                  	1
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_SPIS_MASK                                                   	(0x1 << GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_SPIS_POS)
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_SPIS_SET(x)                                                 	(((x) & 0x1) << GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_SPIS_POS)
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_SPIS_CLEAR                                                  	(~GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_SPIS_MASK)

/* Field NSPPCEXP0_I2S definition */
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_I2S_POS                                                     	3
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_I2S_WIDTH                                                   	1
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_I2S_MASK                                                    	(0x1 << GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_I2S_POS)
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_I2S_SET(x)                                                  	(((x) & 0x1) << GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_I2S_POS)
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_I2S_CLEAR                                                   	(~GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_I2S_MASK)

/* Field NSPPCEXP0_AUX definition */
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_AUX_POS                                                     	4
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_AUX_WIDTH                                                   	1
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_AUX_MASK                                                    	(0x1 << GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_AUX_POS)
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_AUX_SET(x)                                                  	(((x) & 0x1) << GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_AUX_POS)
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_AUX_CLEAR                                                   	(~GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_AUX_MASK)

/* Field NSPPCEXP0_CSHL definition */
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_CSHL_POS                                                    	5
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_CSHL_WIDTH                                                  	1
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_CSHL_MASK                                                   	(0x1 << GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_CSHL_POS)
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_CSHL_SET(x)                                                 	(((x) & 0x1) << GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_CSHL_POS)
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_CSHL_CLEAR                                                  	(~GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_CSHL_MASK)

/* Field NSPPCEXP0_I2C definition */
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_I2C_POS                                                     	6
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_I2C_WIDTH                                                   	1
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_I2C_MASK                                                    	(0x1 << GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_I2C_POS)
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_I2C_SET(x)                                                  	(((x) & 0x1) << GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_I2C_POS)
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_I2C_CLEAR                                                   	(~GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_I2C_MASK)

/* Field NSPPCEXP0_ROSC definition */
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_ROSC_POS                                                    	7
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_ROSC_WIDTH                                                  	1
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_ROSC_MASK                                                   	(0x1 << GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_ROSC_POS)
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_ROSC_SET(x)                                                 	(((x) & 0x1) << GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_ROSC_POS)
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_ROSC_CLEAR                                                  	(~GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_ROSC_MASK)

/* Field NSPPCEXP0_SOC definition */
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_SOC_POS                                                     	8
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_SOC_WIDTH                                                   	8
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_SOC_MASK                                                    	(0xff << GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_SOC_POS)
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_SOC_SET(x)                                                  	(((x) & 0xff) << GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_SOC_POS)
#define GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_SOC_CLEAR                                                   	(~GSC_REG_EM_NSPPCEXP0__NSPPCEXP0_SOC_MASK)

/* Register GSC_REG_EM_NSPPCEXP1 */
#define GSC_REG_EM_NSPPCEXP1_OFFSET                                                                 	0x00000004
#define GSC_REG_EM_NSPPCEXP1_SIZE                                                                   	0x32

/* Field NSPPCEXP1_USB_CTL definition */
#define GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_USB_CTL_POS                                                 	0
#define GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_USB_CTL_WIDTH                                               	1
#define GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_USB_CTL_MASK                                                	(0x1 << GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_USB_CTL_POS)
#define GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_USB_CTL_SET(x)                                              	(((x) & 0x1) << GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_USB_CTL_POS)
#define GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_USB_CTL_CLEAR                                               	(~GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_USB_CTL_MASK)

/* Field NSPPCEXP1_USB_CFG definition */
#define GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_USB_CFG_POS                                                 	1
#define GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_USB_CFG_WIDTH                                               	1
#define GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_USB_CFG_MASK                                                	(0x1 << GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_USB_CFG_POS)
#define GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_USB_CFG_SET(x)                                              	(((x) & 0x1) << GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_USB_CFG_POS)
#define GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_USB_CFG_CLEAR                                               	(~GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_USB_CFG_MASK)

/* Field NSPPCEXP1_USB_PHY definition */
#define GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_USB_PHY_POS                                                 	2
#define GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_USB_PHY_WIDTH                                               	1
#define GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_USB_PHY_MASK                                                	(0x1 << GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_USB_PHY_POS)
#define GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_USB_PHY_SET(x)                                              	(((x) & 0x1) << GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_USB_PHY_POS)
#define GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_USB_PHY_CLEAR                                               	(~GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_USB_PHY_MASK)

/* Field NSPPCEXP1_NPU definition */
#define GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_NPU_POS                                                     	3
#define GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_NPU_WIDTH                                                   	1
#define GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_NPU_MASK                                                    	(0x1 << GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_NPU_POS)
#define GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_NPU_SET(x)                                                  	(((x) & 0x1) << GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_NPU_POS)
#define GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_NPU_CLEAR                                                   	(~GSC_REG_EM_NSPPCEXP1__NSPPCEXP1_NPU_MASK)

/* Register GSC_REG_EM_PRPPCEXP0 */
#define GSC_REG_EM_PRPPCEXP0_OFFSET                                                                 	0x00000008
#define GSC_REG_EM_PRPPCEXP0_SIZE                                                                   	0x32

/* Field PRPPCEXP0_GSC definition */
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_GSC_POS                                                     	0
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_GSC_WIDTH                                                   	1
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_GSC_MASK                                                    	(0x1 << GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_GSC_POS)
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_GSC_SET(x)                                                  	(((x) & 0x1) << GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_GSC_POS)
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_GSC_CLEAR                                                   	(~GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_GSC_MASK)

/* Field PRPPCEXP0_GGC definition */
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_GGC_POS                                                     	1
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_GGC_WIDTH                                                   	1
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_GGC_MASK                                                    	(0x1 << GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_GGC_POS)
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_GGC_SET(x)                                                  	(((x) & 0x1) << GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_GGC_POS)
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_GGC_CLEAR                                                   	(~GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_GGC_MASK)

/* Field PRPPCEXP0_SPIS definition */
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_SPIS_POS                                                    	2
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_SPIS_WIDTH                                                  	1
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_SPIS_MASK                                                   	(0x1 << GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_SPIS_POS)
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_SPIS_SET(x)                                                 	(((x) & 0x1) << GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_SPIS_POS)
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_SPIS_CLEAR                                                  	(~GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_SPIS_MASK)

/* Field PRPPCEXP0_I2S definition */
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_I2S_POS                                                     	3
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_I2S_WIDTH                                                   	1
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_I2S_MASK                                                    	(0x1 << GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_I2S_POS)
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_I2S_SET(x)                                                  	(((x) & 0x1) << GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_I2S_POS)
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_I2S_CLEAR                                                   	(~GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_I2S_MASK)

/* Field PRPPCEXP0_AUX definition */
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_AUX_POS                                                     	4
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_AUX_WIDTH                                                   	1
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_AUX_MASK                                                    	(0x1 << GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_AUX_POS)
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_AUX_SET(x)                                                  	(((x) & 0x1) << GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_AUX_POS)
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_AUX_CLEAR                                                   	(~GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_AUX_MASK)

/* Field PRPPCEXP0_CSHL definition */
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_CSHL_POS                                                    	5
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_CSHL_WIDTH                                                  	1
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_CSHL_MASK                                                   	(0x1 << GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_CSHL_POS)
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_CSHL_SET(x)                                                 	(((x) & 0x1) << GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_CSHL_POS)
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_CSHL_CLEAR                                                  	(~GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_CSHL_MASK)

/* Field PRPPCEXP0_I2C definition */
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_I2C_POS                                                     	6
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_I2C_WIDTH                                                   	1
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_I2C_MASK                                                    	(0x1 << GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_I2C_POS)
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_I2C_SET(x)                                                  	(((x) & 0x1) << GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_I2C_POS)
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_I2C_CLEAR                                                   	(~GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_I2C_MASK)

/* Field PRPPCEXP0_ROSC definition */
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_ROSC_POS                                                    	7
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_ROSC_WIDTH                                                  	1
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_ROSC_MASK                                                   	(0x1 << GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_ROSC_POS)
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_ROSC_SET(x)                                                 	(((x) & 0x1) << GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_ROSC_POS)
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_ROSC_CLEAR                                                  	(~GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_ROSC_MASK)

/* Field PRPPCEXP0_SOC definition */
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_SOC_POS                                                     	8
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_SOC_WIDTH                                                   	8
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_SOC_MASK                                                    	(0xff << GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_SOC_POS)
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_SOC_SET(x)                                                  	(((x) & 0xff) << GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_SOC_POS)
#define GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_SOC_CLEAR                                                   	(~GSC_REG_EM_PRPPCEXP0__PRPPCEXP0_SOC_MASK)

/* Register GSC_REG_EM_PRPPCEXP1 */
#define GSC_REG_EM_PRPPCEXP1_OFFSET                                                                 	0x0000000C
#define GSC_REG_EM_PRPPCEXP1_SIZE                                                                   	0x32

/* Field PRPPCEXP1_USB_CTL definition */
#define GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_USB_CTL_POS                                                 	0
#define GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_USB_CTL_WIDTH                                               	1
#define GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_USB_CTL_MASK                                                	(0x1 << GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_USB_CTL_POS)
#define GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_USB_CTL_SET(x)                                              	(((x) & 0x1) << GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_USB_CTL_POS)
#define GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_USB_CTL_CLEAR                                               	(~GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_USB_CTL_MASK)

/* Field PRPPCEXP1_USB_CFG definition */
#define GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_USB_CFG_POS                                                 	1
#define GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_USB_CFG_WIDTH                                               	1
#define GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_USB_CFG_MASK                                                	(0x1 << GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_USB_CFG_POS)
#define GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_USB_CFG_SET(x)                                              	(((x) & 0x1) << GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_USB_CFG_POS)
#define GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_USB_CFG_CLEAR                                               	(~GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_USB_CFG_MASK)

/* Field PRPPCEXP1_USB_PHY definition */
#define GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_USB_PHY_POS                                                 	2
#define GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_USB_PHY_WIDTH                                               	1
#define GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_USB_PHY_MASK                                                	(0x1 << GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_USB_PHY_POS)
#define GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_USB_PHY_SET(x)                                              	(((x) & 0x1) << GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_USB_PHY_POS)
#define GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_USB_PHY_CLEAR                                               	(~GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_USB_PHY_MASK)

/* Field PRPPCEXP1_NPU definition */
#define GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_NPU_POS                                                     	3
#define GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_NPU_WIDTH                                                   	1
#define GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_NPU_MASK                                                    	(0x1 << GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_NPU_POS)
#define GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_NPU_SET(x)                                                  	(((x) & 0x1) << GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_NPU_POS)
#define GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_NPU_CLEAR                                                   	(~GSC_REG_EM_PRPPCEXP1__PRPPCEXP1_NPU_MASK)

/* Register GSC_REG_EM_NSMSCEXP */
#define GSC_REG_EM_NSMSCEXP_OFFSET                                                                  	0x00000010
#define GSC_REG_EM_NSMSCEXP_SIZE                                                                    	0x32

/* Field NSMSCEXP_NPU0 definition */
#define GSC_REG_EM_NSMSCEXP__NSMSCEXP_NPU0_POS                                                      	0
#define GSC_REG_EM_NSMSCEXP__NSMSCEXP_NPU0_WIDTH                                                    	1
#define GSC_REG_EM_NSMSCEXP__NSMSCEXP_NPU0_MASK                                                     	(0x1 << GSC_REG_EM_NSMSCEXP__NSMSCEXP_NPU0_POS)
#define GSC_REG_EM_NSMSCEXP__NSMSCEXP_NPU0_SET(x)                                                   	(((x) & 0x1) << GSC_REG_EM_NSMSCEXP__NSMSCEXP_NPU0_POS)
#define GSC_REG_EM_NSMSCEXP__NSMSCEXP_NPU0_CLEAR                                                    	(~GSC_REG_EM_NSMSCEXP__NSMSCEXP_NPU0_MASK)

/* Field NSMSCEXP_NPU1 definition */
#define GSC_REG_EM_NSMSCEXP__NSMSCEXP_NPU1_POS                                                      	1
#define GSC_REG_EM_NSMSCEXP__NSMSCEXP_NPU1_WIDTH                                                    	1
#define GSC_REG_EM_NSMSCEXP__NSMSCEXP_NPU1_MASK                                                     	(0x1 << GSC_REG_EM_NSMSCEXP__NSMSCEXP_NPU1_POS)
#define GSC_REG_EM_NSMSCEXP__NSMSCEXP_NPU1_SET(x)                                                   	(((x) & 0x1) << GSC_REG_EM_NSMSCEXP__NSMSCEXP_NPU1_POS)
#define GSC_REG_EM_NSMSCEXP__NSMSCEXP_NPU1_CLEAR                                                    	(~GSC_REG_EM_NSMSCEXP__NSMSCEXP_NPU1_MASK)

/* Field NSMSCEXP_USB definition */
#define GSC_REG_EM_NSMSCEXP__NSMSCEXP_USB_POS                                                       	2
#define GSC_REG_EM_NSMSCEXP__NSMSCEXP_USB_WIDTH                                                     	1
#define GSC_REG_EM_NSMSCEXP__NSMSCEXP_USB_MASK                                                      	(0x1 << GSC_REG_EM_NSMSCEXP__NSMSCEXP_USB_POS)
#define GSC_REG_EM_NSMSCEXP__NSMSCEXP_USB_SET(x)                                                    	(((x) & 0x1) << GSC_REG_EM_NSMSCEXP__NSMSCEXP_USB_POS)
#define GSC_REG_EM_NSMSCEXP__NSMSCEXP_USB_CLEAR                                                     	(~GSC_REG_EM_NSMSCEXP__NSMSCEXP_USB_MASK)

/* Field NSMSCEXP_SDIO definition */
#define GSC_REG_EM_NSMSCEXP__NSMSCEXP_SDIO_POS                                                      	3
#define GSC_REG_EM_NSMSCEXP__NSMSCEXP_SDIO_WIDTH                                                    	1
#define GSC_REG_EM_NSMSCEXP__NSMSCEXP_SDIO_MASK                                                     	(0x1 << GSC_REG_EM_NSMSCEXP__NSMSCEXP_SDIO_POS)
#define GSC_REG_EM_NSMSCEXP__NSMSCEXP_SDIO_SET(x)                                                   	(((x) & 0x1) << GSC_REG_EM_NSMSCEXP__NSMSCEXP_SDIO_POS)
#define GSC_REG_EM_NSMSCEXP__NSMSCEXP_SDIO_CLEAR                                                    	(~GSC_REG_EM_NSMSCEXP__NSMSCEXP_SDIO_MASK)

/* Register GSC_REG_EM_SECRESP0 */
#define GSC_REG_EM_SECRESP0_OFFSET                                                                  	0x00000014
#define GSC_REG_EM_SECRESP0_SIZE                                                                    	0x32

/* Field SECRESP_APB_PPC definition */
#define GSC_REG_EM_SECRESP0__SECRESP_APB_PPC_POS                                                    	0
#define GSC_REG_EM_SECRESP0__SECRESP_APB_PPC_WIDTH                                                  	1
#define GSC_REG_EM_SECRESP0__SECRESP_APB_PPC_MASK                                                   	(0x1 << GSC_REG_EM_SECRESP0__SECRESP_APB_PPC_POS)
#define GSC_REG_EM_SECRESP0__SECRESP_APB_PPC_SET(x)                                                 	(((x) & 0x1) << GSC_REG_EM_SECRESP0__SECRESP_APB_PPC_POS)
#define GSC_REG_EM_SECRESP0__SECRESP_APB_PPC_CLEAR                                                  	(~GSC_REG_EM_SECRESP0__SECRESP_APB_PPC_MASK)

/* Field SECRESP_USB_CFG definition */
#define GSC_REG_EM_SECRESP0__SECRESP_USB_CFG_POS                                                    	1
#define GSC_REG_EM_SECRESP0__SECRESP_USB_CFG_WIDTH                                                  	1
#define GSC_REG_EM_SECRESP0__SECRESP_USB_CFG_MASK                                                   	(0x1 << GSC_REG_EM_SECRESP0__SECRESP_USB_CFG_POS)
#define GSC_REG_EM_SECRESP0__SECRESP_USB_CFG_SET(x)                                                 	(((x) & 0x1) << GSC_REG_EM_SECRESP0__SECRESP_USB_CFG_POS)
#define GSC_REG_EM_SECRESP0__SECRESP_USB_CFG_CLEAR                                                  	(~GSC_REG_EM_SECRESP0__SECRESP_USB_CFG_MASK)

/* Field SECRESP_NPU_CFG definition */
#define GSC_REG_EM_SECRESP0__SECRESP_NPU_CFG_POS                                                    	2
#define GSC_REG_EM_SECRESP0__SECRESP_NPU_CFG_WIDTH                                                  	1
#define GSC_REG_EM_SECRESP0__SECRESP_NPU_CFG_MASK                                                   	(0x1 << GSC_REG_EM_SECRESP0__SECRESP_NPU_CFG_POS)
#define GSC_REG_EM_SECRESP0__SECRESP_NPU_CFG_SET(x)                                                 	(((x) & 0x1) << GSC_REG_EM_SECRESP0__SECRESP_NPU_CFG_POS)
#define GSC_REG_EM_SECRESP0__SECRESP_NPU_CFG_CLEAR                                                  	(~GSC_REG_EM_SECRESP0__SECRESP_NPU_CFG_MASK)

/* Field SECRESP_SOC_PERIF definition */
#define GSC_REG_EM_SECRESP0__SECRESP_SOC_PERIF_POS                                                  	3
#define GSC_REG_EM_SECRESP0__SECRESP_SOC_PERIF_WIDTH                                                	1
#define GSC_REG_EM_SECRESP0__SECRESP_SOC_PERIF_MASK                                                 	(0x1 << GSC_REG_EM_SECRESP0__SECRESP_SOC_PERIF_POS)
#define GSC_REG_EM_SECRESP0__SECRESP_SOC_PERIF_SET(x)                                               	(((x) & 0x1) << GSC_REG_EM_SECRESP0__SECRESP_SOC_PERIF_POS)
#define GSC_REG_EM_SECRESP0__SECRESP_SOC_PERIF_CLEAR                                                	(~GSC_REG_EM_SECRESP0__SECRESP_SOC_PERIF_MASK)

/* Field SECRESP_NPU0 definition */
#define GSC_REG_EM_SECRESP0__SECRESP_NPU0_POS                                                       	4
#define GSC_REG_EM_SECRESP0__SECRESP_NPU0_WIDTH                                                     	1
#define GSC_REG_EM_SECRESP0__SECRESP_NPU0_MASK                                                      	(0x1 << GSC_REG_EM_SECRESP0__SECRESP_NPU0_POS)
#define GSC_REG_EM_SECRESP0__SECRESP_NPU0_SET(x)                                                    	(((x) & 0x1) << GSC_REG_EM_SECRESP0__SECRESP_NPU0_POS)
#define GSC_REG_EM_SECRESP0__SECRESP_NPU0_CLEAR                                                     	(~GSC_REG_EM_SECRESP0__SECRESP_NPU0_MASK)

/* Field SECRESP_NPU1 definition */
#define GSC_REG_EM_SECRESP0__SECRESP_NPU1_POS                                                       	5
#define GSC_REG_EM_SECRESP0__SECRESP_NPU1_WIDTH                                                     	1
#define GSC_REG_EM_SECRESP0__SECRESP_NPU1_MASK                                                      	(0x1 << GSC_REG_EM_SECRESP0__SECRESP_NPU1_POS)
#define GSC_REG_EM_SECRESP0__SECRESP_NPU1_SET(x)                                                    	(((x) & 0x1) << GSC_REG_EM_SECRESP0__SECRESP_NPU1_POS)
#define GSC_REG_EM_SECRESP0__SECRESP_NPU1_CLEAR                                                     	(~GSC_REG_EM_SECRESP0__SECRESP_NPU1_MASK)

/* Field SECRESP_USB definition */
#define GSC_REG_EM_SECRESP0__SECRESP_USB_POS                                                        	6
#define GSC_REG_EM_SECRESP0__SECRESP_USB_WIDTH                                                      	1
#define GSC_REG_EM_SECRESP0__SECRESP_USB_MASK                                                       	(0x1 << GSC_REG_EM_SECRESP0__SECRESP_USB_POS)
#define GSC_REG_EM_SECRESP0__SECRESP_USB_SET(x)                                                     	(((x) & 0x1) << GSC_REG_EM_SECRESP0__SECRESP_USB_POS)
#define GSC_REG_EM_SECRESP0__SECRESP_USB_CLEAR                                                      	(~GSC_REG_EM_SECRESP0__SECRESP_USB_MASK)

/* Field SECRESP_SDIO definition */
#define GSC_REG_EM_SECRESP0__SECRESP_SDIO_POS                                                       	7
#define GSC_REG_EM_SECRESP0__SECRESP_SDIO_WIDTH                                                     	1
#define GSC_REG_EM_SECRESP0__SECRESP_SDIO_MASK                                                      	(0x1 << GSC_REG_EM_SECRESP0__SECRESP_SDIO_POS)
#define GSC_REG_EM_SECRESP0__SECRESP_SDIO_SET(x)                                                    	(((x) & 0x1) << GSC_REG_EM_SECRESP0__SECRESP_SDIO_POS)
#define GSC_REG_EM_SECRESP0__SECRESP_SDIO_CLEAR                                                     	(~GSC_REG_EM_SECRESP0__SECRESP_SDIO_MASK)

/* Field SECRESP_CSHL_CFG definition */
#define GSC_REG_EM_SECRESP0__SECRESP_CSHL_CFG_POS                                                   	8
#define GSC_REG_EM_SECRESP0__SECRESP_CSHL_CFG_WIDTH                                                 	1
#define GSC_REG_EM_SECRESP0__SECRESP_CSHL_CFG_MASK                                                  	(0x1 << GSC_REG_EM_SECRESP0__SECRESP_CSHL_CFG_POS)
#define GSC_REG_EM_SECRESP0__SECRESP_CSHL_CFG_SET(x)                                                	(((x) & 0x1) << GSC_REG_EM_SECRESP0__SECRESP_CSHL_CFG_POS)
#define GSC_REG_EM_SECRESP0__SECRESP_CSHL_CFG_CLEAR                                                 	(~GSC_REG_EM_SECRESP0__SECRESP_CSHL_CFG_MASK)

/* Register GSC_REG_CSS2MCU_RegionV */
#define GSC_REG_CSS2MCU_REGIONV_OFFSET                                                              	0x00000018
#define GSC_REG_CSS2MCU_REGIONV_SIZE                                                                	0x32

/* Field REGION_VALID definition */
#define GSC_REG_CSS2MCU_REGIONV__REGION_VALID_POS                                                   	0
#define GSC_REG_CSS2MCU_REGIONV__REGION_VALID_WIDTH                                                 	8
#define GSC_REG_CSS2MCU_REGIONV__REGION_VALID_MASK                                                  	(0xff << GSC_REG_CSS2MCU_REGIONV__REGION_VALID_POS)
#define GSC_REG_CSS2MCU_REGIONV__REGION_VALID_SET(x)                                                	(((x) & 0xff) << GSC_REG_CSS2MCU_REGIONV__REGION_VALID_POS)
#define GSC_REG_CSS2MCU_REGIONV__REGION_VALID_CLEAR                                                 	(~GSC_REG_CSS2MCU_REGIONV__REGION_VALID_MASK)

/* Register GSC_REG_CSS2MCU_RegionS0 */
#define GSC_REG_CSS2MCU_REGIONS0_OFFSET                                                             	0x0000001C
#define GSC_REG_CSS2MCU_REGIONS0_SIZE                                                               	0x32

/* Field REGION_START0 definition */
#define GSC_REG_CSS2MCU_REGIONS0__REGION_START0_POS                                                 	0
#define GSC_REG_CSS2MCU_REGIONS0__REGION_START0_WIDTH                                               	11
#define GSC_REG_CSS2MCU_REGIONS0__REGION_START0_MASK                                                	(0x7ff << GSC_REG_CSS2MCU_REGIONS0__REGION_START0_POS)
#define GSC_REG_CSS2MCU_REGIONS0__REGION_START0_SET(x)                                              	(((x) & 0x7ff) << GSC_REG_CSS2MCU_REGIONS0__REGION_START0_POS)
#define GSC_REG_CSS2MCU_REGIONS0__REGION_START0_CLEAR                                               	(~GSC_REG_CSS2MCU_REGIONS0__REGION_START0_MASK)

/* Register GSC_REG_CSS2MCU_RegionS1 */
#define GSC_REG_CSS2MCU_REGIONS1_OFFSET                                                             	0x00000020
#define GSC_REG_CSS2MCU_REGIONS1_SIZE                                                               	0x32

/* Field REGION_START1 definition */
#define GSC_REG_CSS2MCU_REGIONS1__REGION_START1_POS                                                 	0
#define GSC_REG_CSS2MCU_REGIONS1__REGION_START1_WIDTH                                               	11
#define GSC_REG_CSS2MCU_REGIONS1__REGION_START1_MASK                                                	(0x7ff << GSC_REG_CSS2MCU_REGIONS1__REGION_START1_POS)
#define GSC_REG_CSS2MCU_REGIONS1__REGION_START1_SET(x)                                              	(((x) & 0x7ff) << GSC_REG_CSS2MCU_REGIONS1__REGION_START1_POS)
#define GSC_REG_CSS2MCU_REGIONS1__REGION_START1_CLEAR                                               	(~GSC_REG_CSS2MCU_REGIONS1__REGION_START1_MASK)

/* Register GSC_REG_CSS2MCU_RegionS2 */
#define GSC_REG_CSS2MCU_REGIONS2_OFFSET                                                             	0x00000024
#define GSC_REG_CSS2MCU_REGIONS2_SIZE                                                               	0x32

/* Field REGION_START2 definition */
#define GSC_REG_CSS2MCU_REGIONS2__REGION_START2_POS                                                 	0
#define GSC_REG_CSS2MCU_REGIONS2__REGION_START2_WIDTH                                               	11
#define GSC_REG_CSS2MCU_REGIONS2__REGION_START2_MASK                                                	(0x7ff << GSC_REG_CSS2MCU_REGIONS2__REGION_START2_POS)
#define GSC_REG_CSS2MCU_REGIONS2__REGION_START2_SET(x)                                              	(((x) & 0x7ff) << GSC_REG_CSS2MCU_REGIONS2__REGION_START2_POS)
#define GSC_REG_CSS2MCU_REGIONS2__REGION_START2_CLEAR                                               	(~GSC_REG_CSS2MCU_REGIONS2__REGION_START2_MASK)

/* Register GSC_REG_CSS2MCU_RegionS3 */
#define GSC_REG_CSS2MCU_REGIONS3_OFFSET                                                             	0x00000028
#define GSC_REG_CSS2MCU_REGIONS3_SIZE                                                               	0x32

/* Field REGION_START3 definition */
#define GSC_REG_CSS2MCU_REGIONS3__REGION_START3_POS                                                 	0
#define GSC_REG_CSS2MCU_REGIONS3__REGION_START3_WIDTH                                               	11
#define GSC_REG_CSS2MCU_REGIONS3__REGION_START3_MASK                                                	(0x7ff << GSC_REG_CSS2MCU_REGIONS3__REGION_START3_POS)
#define GSC_REG_CSS2MCU_REGIONS3__REGION_START3_SET(x)                                              	(((x) & 0x7ff) << GSC_REG_CSS2MCU_REGIONS3__REGION_START3_POS)
#define GSC_REG_CSS2MCU_REGIONS3__REGION_START3_CLEAR                                               	(~GSC_REG_CSS2MCU_REGIONS3__REGION_START3_MASK)

/* Register GSC_REG_CSS2MCU_RegionS4 */
#define GSC_REG_CSS2MCU_REGIONS4_OFFSET                                                             	0x0000002C
#define GSC_REG_CSS2MCU_REGIONS4_SIZE                                                               	0x32

/* Field REGION_START4 definition */
#define GSC_REG_CSS2MCU_REGIONS4__REGION_START4_POS                                                 	0
#define GSC_REG_CSS2MCU_REGIONS4__REGION_START4_WIDTH                                               	11
#define GSC_REG_CSS2MCU_REGIONS4__REGION_START4_MASK                                                	(0x7ff << GSC_REG_CSS2MCU_REGIONS4__REGION_START4_POS)
#define GSC_REG_CSS2MCU_REGIONS4__REGION_START4_SET(x)                                              	(((x) & 0x7ff) << GSC_REG_CSS2MCU_REGIONS4__REGION_START4_POS)
#define GSC_REG_CSS2MCU_REGIONS4__REGION_START4_CLEAR                                               	(~GSC_REG_CSS2MCU_REGIONS4__REGION_START4_MASK)

/* Register GSC_REG_CSS2MCU_RegionS5 */
#define GSC_REG_CSS2MCU_REGIONS5_OFFSET                                                             	0x00000030
#define GSC_REG_CSS2MCU_REGIONS5_SIZE                                                               	0x32

/* Field REGION_START5 definition */
#define GSC_REG_CSS2MCU_REGIONS5__REGION_START5_POS                                                 	0
#define GSC_REG_CSS2MCU_REGIONS5__REGION_START5_WIDTH                                               	11
#define GSC_REG_CSS2MCU_REGIONS5__REGION_START5_MASK                                                	(0x7ff << GSC_REG_CSS2MCU_REGIONS5__REGION_START5_POS)
#define GSC_REG_CSS2MCU_REGIONS5__REGION_START5_SET(x)                                              	(((x) & 0x7ff) << GSC_REG_CSS2MCU_REGIONS5__REGION_START5_POS)
#define GSC_REG_CSS2MCU_REGIONS5__REGION_START5_CLEAR                                               	(~GSC_REG_CSS2MCU_REGIONS5__REGION_START5_MASK)

/* Register GSC_REG_CSS2MCU_RegionS6 */
#define GSC_REG_CSS2MCU_REGIONS6_OFFSET                                                             	0x00000034
#define GSC_REG_CSS2MCU_REGIONS6_SIZE                                                               	0x32

/* Field REGION_START6 definition */
#define GSC_REG_CSS2MCU_REGIONS6__REGION_START6_POS                                                 	0
#define GSC_REG_CSS2MCU_REGIONS6__REGION_START6_WIDTH                                               	11
#define GSC_REG_CSS2MCU_REGIONS6__REGION_START6_MASK                                                	(0x7ff << GSC_REG_CSS2MCU_REGIONS6__REGION_START6_POS)
#define GSC_REG_CSS2MCU_REGIONS6__REGION_START6_SET(x)                                              	(((x) & 0x7ff) << GSC_REG_CSS2MCU_REGIONS6__REGION_START6_POS)
#define GSC_REG_CSS2MCU_REGIONS6__REGION_START6_CLEAR                                               	(~GSC_REG_CSS2MCU_REGIONS6__REGION_START6_MASK)

/* Register GSC_REG_CSS2MCU_RegionS7 */
#define GSC_REG_CSS2MCU_REGIONS7_OFFSET                                                             	0x00000038
#define GSC_REG_CSS2MCU_REGIONS7_SIZE                                                               	0x32

/* Field REGION_START7 definition */
#define GSC_REG_CSS2MCU_REGIONS7__REGION_START7_POS                                                 	0
#define GSC_REG_CSS2MCU_REGIONS7__REGION_START7_WIDTH                                               	11
#define GSC_REG_CSS2MCU_REGIONS7__REGION_START7_MASK                                                	(0x7ff << GSC_REG_CSS2MCU_REGIONS7__REGION_START7_POS)
#define GSC_REG_CSS2MCU_REGIONS7__REGION_START7_SET(x)                                              	(((x) & 0x7ff) << GSC_REG_CSS2MCU_REGIONS7__REGION_START7_POS)
#define GSC_REG_CSS2MCU_REGIONS7__REGION_START7_CLEAR                                               	(~GSC_REG_CSS2MCU_REGIONS7__REGION_START7_MASK)

/* Register GSC_REG_CSS2MCU_RegionEnd0 */
#define GSC_REG_CSS2MCU_REGIONEND0_OFFSET                                                           	0x0000003C
#define GSC_REG_CSS2MCU_REGIONEND0_SIZE                                                             	0x32

/* Field REGION_END0 definition */
#define GSC_REG_CSS2MCU_REGIONEND0__REGION_END0_POS                                                 	0
#define GSC_REG_CSS2MCU_REGIONEND0__REGION_END0_WIDTH                                               	11
#define GSC_REG_CSS2MCU_REGIONEND0__REGION_END0_MASK                                                	(0x7ff << GSC_REG_CSS2MCU_REGIONEND0__REGION_END0_POS)
#define GSC_REG_CSS2MCU_REGIONEND0__REGION_END0_SET(x)                                              	(((x) & 0x7ff) << GSC_REG_CSS2MCU_REGIONEND0__REGION_END0_POS)
#define GSC_REG_CSS2MCU_REGIONEND0__REGION_END0_CLEAR                                               	(~GSC_REG_CSS2MCU_REGIONEND0__REGION_END0_MASK)

/* Register GSC_REG_CSS2MCU_RegionEnd1 */
#define GSC_REG_CSS2MCU_REGIONEND1_OFFSET                                                           	0x00000040
#define GSC_REG_CSS2MCU_REGIONEND1_SIZE                                                             	0x32

/* Field REGION_END1 definition */
#define GSC_REG_CSS2MCU_REGIONEND1__REGION_END1_POS                                                 	0
#define GSC_REG_CSS2MCU_REGIONEND1__REGION_END1_WIDTH                                               	11
#define GSC_REG_CSS2MCU_REGIONEND1__REGION_END1_MASK                                                	(0x7ff << GSC_REG_CSS2MCU_REGIONEND1__REGION_END1_POS)
#define GSC_REG_CSS2MCU_REGIONEND1__REGION_END1_SET(x)                                              	(((x) & 0x7ff) << GSC_REG_CSS2MCU_REGIONEND1__REGION_END1_POS)
#define GSC_REG_CSS2MCU_REGIONEND1__REGION_END1_CLEAR                                               	(~GSC_REG_CSS2MCU_REGIONEND1__REGION_END1_MASK)

/* Register GSC_REG_CSS2MCU_RegionEnd2 */
#define GSC_REG_CSS2MCU_REGIONEND2_OFFSET                                                           	0x00000044
#define GSC_REG_CSS2MCU_REGIONEND2_SIZE                                                             	0x32

/* Field REGION_END2 definition */
#define GSC_REG_CSS2MCU_REGIONEND2__REGION_END2_POS                                                 	0
#define GSC_REG_CSS2MCU_REGIONEND2__REGION_END2_WIDTH                                               	11
#define GSC_REG_CSS2MCU_REGIONEND2__REGION_END2_MASK                                                	(0x7ff << GSC_REG_CSS2MCU_REGIONEND2__REGION_END2_POS)
#define GSC_REG_CSS2MCU_REGIONEND2__REGION_END2_SET(x)                                              	(((x) & 0x7ff) << GSC_REG_CSS2MCU_REGIONEND2__REGION_END2_POS)
#define GSC_REG_CSS2MCU_REGIONEND2__REGION_END2_CLEAR                                               	(~GSC_REG_CSS2MCU_REGIONEND2__REGION_END2_MASK)

/* Register GSC_REG_CSS2MCU_RegionEnd3 */
#define GSC_REG_CSS2MCU_REGIONEND3_OFFSET                                                           	0x00000048
#define GSC_REG_CSS2MCU_REGIONEND3_SIZE                                                             	0x32

/* Field REGION_END3 definition */
#define GSC_REG_CSS2MCU_REGIONEND3__REGION_END3_POS                                                 	0
#define GSC_REG_CSS2MCU_REGIONEND3__REGION_END3_WIDTH                                               	11
#define GSC_REG_CSS2MCU_REGIONEND3__REGION_END3_MASK                                                	(0x7ff << GSC_REG_CSS2MCU_REGIONEND3__REGION_END3_POS)
#define GSC_REG_CSS2MCU_REGIONEND3__REGION_END3_SET(x)                                              	(((x) & 0x7ff) << GSC_REG_CSS2MCU_REGIONEND3__REGION_END3_POS)
#define GSC_REG_CSS2MCU_REGIONEND3__REGION_END3_CLEAR                                               	(~GSC_REG_CSS2MCU_REGIONEND3__REGION_END3_MASK)

/* Register GSC_REG_CSS2MCU_RegionEnd4 */
#define GSC_REG_CSS2MCU_REGIONEND4_OFFSET                                                           	0x0000004C
#define GSC_REG_CSS2MCU_REGIONEND4_SIZE                                                             	0x32

/* Field REGION_END4 definition */
#define GSC_REG_CSS2MCU_REGIONEND4__REGION_END4_POS                                                 	0
#define GSC_REG_CSS2MCU_REGIONEND4__REGION_END4_WIDTH                                               	11
#define GSC_REG_CSS2MCU_REGIONEND4__REGION_END4_MASK                                                	(0x7ff << GSC_REG_CSS2MCU_REGIONEND4__REGION_END4_POS)
#define GSC_REG_CSS2MCU_REGIONEND4__REGION_END4_SET(x)                                              	(((x) & 0x7ff) << GSC_REG_CSS2MCU_REGIONEND4__REGION_END4_POS)
#define GSC_REG_CSS2MCU_REGIONEND4__REGION_END4_CLEAR                                               	(~GSC_REG_CSS2MCU_REGIONEND4__REGION_END4_MASK)

/* Register GSC_REG_CSS2MCU_RegionEnd5 */
#define GSC_REG_CSS2MCU_REGIONEND5_OFFSET                                                           	0x00000050
#define GSC_REG_CSS2MCU_REGIONEND5_SIZE                                                             	0x32

/* Field REGION_END5 definition */
#define GSC_REG_CSS2MCU_REGIONEND5__REGION_END5_POS                                                 	0
#define GSC_REG_CSS2MCU_REGIONEND5__REGION_END5_WIDTH                                               	11
#define GSC_REG_CSS2MCU_REGIONEND5__REGION_END5_MASK                                                	(0x7ff << GSC_REG_CSS2MCU_REGIONEND5__REGION_END5_POS)
#define GSC_REG_CSS2MCU_REGIONEND5__REGION_END5_SET(x)                                              	(((x) & 0x7ff) << GSC_REG_CSS2MCU_REGIONEND5__REGION_END5_POS)
#define GSC_REG_CSS2MCU_REGIONEND5__REGION_END5_CLEAR                                               	(~GSC_REG_CSS2MCU_REGIONEND5__REGION_END5_MASK)

/* Register GSC_REG_CSS2MCU_RegionEnd6 */
#define GSC_REG_CSS2MCU_REGIONEND6_OFFSET                                                           	0x00000054
#define GSC_REG_CSS2MCU_REGIONEND6_SIZE                                                             	0x32

/* Field REGION_END6 definition */
#define GSC_REG_CSS2MCU_REGIONEND6__REGION_END6_POS                                                 	0
#define GSC_REG_CSS2MCU_REGIONEND6__REGION_END6_WIDTH                                               	11
#define GSC_REG_CSS2MCU_REGIONEND6__REGION_END6_MASK                                                	(0x7ff << GSC_REG_CSS2MCU_REGIONEND6__REGION_END6_POS)
#define GSC_REG_CSS2MCU_REGIONEND6__REGION_END6_SET(x)                                              	(((x) & 0x7ff) << GSC_REG_CSS2MCU_REGIONEND6__REGION_END6_POS)
#define GSC_REG_CSS2MCU_REGIONEND6__REGION_END6_CLEAR                                               	(~GSC_REG_CSS2MCU_REGIONEND6__REGION_END6_MASK)

/* Register GSC_REG_CSS2MCU_RegionEnd7 */
#define GSC_REG_CSS2MCU_REGIONEND7_OFFSET                                                           	0x00000058
#define GSC_REG_CSS2MCU_REGIONEND7_SIZE                                                             	0x32

/* Field REGION_END7 definition */
#define GSC_REG_CSS2MCU_REGIONEND7__REGION_END7_POS                                                 	0
#define GSC_REG_CSS2MCU_REGIONEND7__REGION_END7_WIDTH                                               	11
#define GSC_REG_CSS2MCU_REGIONEND7__REGION_END7_MASK                                                	(0x7ff << GSC_REG_CSS2MCU_REGIONEND7__REGION_END7_POS)
#define GSC_REG_CSS2MCU_REGIONEND7__REGION_END7_SET(x)                                              	(((x) & 0x7ff) << GSC_REG_CSS2MCU_REGIONEND7__REGION_END7_POS)
#define GSC_REG_CSS2MCU_REGIONEND7__REGION_END7_CLEAR                                               	(~GSC_REG_CSS2MCU_REGIONEND7__REGION_END7_MASK)

/* Register GSC_REG_CSS2MCU_RegionO0 */
#define GSC_REG_CSS2MCU_REGIONO0_OFFSET                                                             	0x0000005C
#define GSC_REG_CSS2MCU_REGIONO0_SIZE                                                               	0x32

/* Field REGION_OFFSET0 definition */
#define GSC_REG_CSS2MCU_REGIONO0__REGION_OFFSET0_POS                                                	0
#define GSC_REG_CSS2MCU_REGIONO0__REGION_OFFSET0_WIDTH                                              	20
#define GSC_REG_CSS2MCU_REGIONO0__REGION_OFFSET0_MASK                                               	(0xfffff << GSC_REG_CSS2MCU_REGIONO0__REGION_OFFSET0_POS)
#define GSC_REG_CSS2MCU_REGIONO0__REGION_OFFSET0_SET(x)                                             	(((x) & 0xfffff) << GSC_REG_CSS2MCU_REGIONO0__REGION_OFFSET0_POS)
#define GSC_REG_CSS2MCU_REGIONO0__REGION_OFFSET0_CLEAR                                              	(~GSC_REG_CSS2MCU_REGIONO0__REGION_OFFSET0_MASK)

/* Register GSC_REG_CSS2MCU_RegionO1 */
#define GSC_REG_CSS2MCU_REGIONO1_OFFSET                                                             	0x00000060
#define GSC_REG_CSS2MCU_REGIONO1_SIZE                                                               	0x32

/* Field REGION_OFFSET1 definition */
#define GSC_REG_CSS2MCU_REGIONO1__REGION_OFFSET1_POS                                                	0
#define GSC_REG_CSS2MCU_REGIONO1__REGION_OFFSET1_WIDTH                                              	20
#define GSC_REG_CSS2MCU_REGIONO1__REGION_OFFSET1_MASK                                               	(0xfffff << GSC_REG_CSS2MCU_REGIONO1__REGION_OFFSET1_POS)
#define GSC_REG_CSS2MCU_REGIONO1__REGION_OFFSET1_SET(x)                                             	(((x) & 0xfffff) << GSC_REG_CSS2MCU_REGIONO1__REGION_OFFSET1_POS)
#define GSC_REG_CSS2MCU_REGIONO1__REGION_OFFSET1_CLEAR                                              	(~GSC_REG_CSS2MCU_REGIONO1__REGION_OFFSET1_MASK)

/* Register GSC_REG_CSS2MCU_RegionO2 */
#define GSC_REG_CSS2MCU_REGIONO2_OFFSET                                                             	0x00000064
#define GSC_REG_CSS2MCU_REGIONO2_SIZE                                                               	0x32

/* Field REGION_OFFSET2 definition */
#define GSC_REG_CSS2MCU_REGIONO2__REGION_OFFSET2_POS                                                	0
#define GSC_REG_CSS2MCU_REGIONO2__REGION_OFFSET2_WIDTH                                              	20
#define GSC_REG_CSS2MCU_REGIONO2__REGION_OFFSET2_MASK                                               	(0xfffff << GSC_REG_CSS2MCU_REGIONO2__REGION_OFFSET2_POS)
#define GSC_REG_CSS2MCU_REGIONO2__REGION_OFFSET2_SET(x)                                             	(((x) & 0xfffff) << GSC_REG_CSS2MCU_REGIONO2__REGION_OFFSET2_POS)
#define GSC_REG_CSS2MCU_REGIONO2__REGION_OFFSET2_CLEAR                                              	(~GSC_REG_CSS2MCU_REGIONO2__REGION_OFFSET2_MASK)

/* Register GSC_REG_CSS2MCU_RegionO3 */
#define GSC_REG_CSS2MCU_REGIONO3_OFFSET                                                             	0x00000068
#define GSC_REG_CSS2MCU_REGIONO3_SIZE                                                               	0x32

/* Field REGION_OFFSET3 definition */
#define GSC_REG_CSS2MCU_REGIONO3__REGION_OFFSET3_POS                                                	0
#define GSC_REG_CSS2MCU_REGIONO3__REGION_OFFSET3_WIDTH                                              	20
#define GSC_REG_CSS2MCU_REGIONO3__REGION_OFFSET3_MASK                                               	(0xfffff << GSC_REG_CSS2MCU_REGIONO3__REGION_OFFSET3_POS)
#define GSC_REG_CSS2MCU_REGIONO3__REGION_OFFSET3_SET(x)                                             	(((x) & 0xfffff) << GSC_REG_CSS2MCU_REGIONO3__REGION_OFFSET3_POS)
#define GSC_REG_CSS2MCU_REGIONO3__REGION_OFFSET3_CLEAR                                              	(~GSC_REG_CSS2MCU_REGIONO3__REGION_OFFSET3_MASK)

/* Register GSC_REG_CSS2MCU_RegionO4 */
#define GSC_REG_CSS2MCU_REGIONO4_OFFSET                                                             	0x0000006C
#define GSC_REG_CSS2MCU_REGIONO4_SIZE                                                               	0x32

/* Field REGION_OFFSET4 definition */
#define GSC_REG_CSS2MCU_REGIONO4__REGION_OFFSET4_POS                                                	0
#define GSC_REG_CSS2MCU_REGIONO4__REGION_OFFSET4_WIDTH                                              	20
#define GSC_REG_CSS2MCU_REGIONO4__REGION_OFFSET4_MASK                                               	(0xfffff << GSC_REG_CSS2MCU_REGIONO4__REGION_OFFSET4_POS)
#define GSC_REG_CSS2MCU_REGIONO4__REGION_OFFSET4_SET(x)                                             	(((x) & 0xfffff) << GSC_REG_CSS2MCU_REGIONO4__REGION_OFFSET4_POS)
#define GSC_REG_CSS2MCU_REGIONO4__REGION_OFFSET4_CLEAR                                              	(~GSC_REG_CSS2MCU_REGIONO4__REGION_OFFSET4_MASK)

/* Register GSC_REG_CSS2MCU_RegionO5 */
#define GSC_REG_CSS2MCU_REGIONO5_OFFSET                                                             	0x00000070
#define GSC_REG_CSS2MCU_REGIONO5_SIZE                                                               	0x32

/* Field REGION_OFFSET5 definition */
#define GSC_REG_CSS2MCU_REGIONO5__REGION_OFFSET5_POS                                                	0
#define GSC_REG_CSS2MCU_REGIONO5__REGION_OFFSET5_WIDTH                                              	20
#define GSC_REG_CSS2MCU_REGIONO5__REGION_OFFSET5_MASK                                               	(0xfffff << GSC_REG_CSS2MCU_REGIONO5__REGION_OFFSET5_POS)
#define GSC_REG_CSS2MCU_REGIONO5__REGION_OFFSET5_SET(x)                                             	(((x) & 0xfffff) << GSC_REG_CSS2MCU_REGIONO5__REGION_OFFSET5_POS)
#define GSC_REG_CSS2MCU_REGIONO5__REGION_OFFSET5_CLEAR                                              	(~GSC_REG_CSS2MCU_REGIONO5__REGION_OFFSET5_MASK)

/* Register GSC_REG_CSS2MCU_RegionO6 */
#define GSC_REG_CSS2MCU_REGIONO6_OFFSET                                                             	0x00000074
#define GSC_REG_CSS2MCU_REGIONO6_SIZE                                                               	0x32

/* Field REGION_OFFSET6 definition */
#define GSC_REG_CSS2MCU_REGIONO6__REGION_OFFSET6_POS                                                	0
#define GSC_REG_CSS2MCU_REGIONO6__REGION_OFFSET6_WIDTH                                              	20
#define GSC_REG_CSS2MCU_REGIONO6__REGION_OFFSET6_MASK                                               	(0xfffff << GSC_REG_CSS2MCU_REGIONO6__REGION_OFFSET6_POS)
#define GSC_REG_CSS2MCU_REGIONO6__REGION_OFFSET6_SET(x)                                             	(((x) & 0xfffff) << GSC_REG_CSS2MCU_REGIONO6__REGION_OFFSET6_POS)
#define GSC_REG_CSS2MCU_REGIONO6__REGION_OFFSET6_CLEAR                                              	(~GSC_REG_CSS2MCU_REGIONO6__REGION_OFFSET6_MASK)

/* Register GSC_REG_CSS2MCU_RegionO7 */
#define GSC_REG_CSS2MCU_REGIONO7_OFFSET                                                             	0x00000078
#define GSC_REG_CSS2MCU_REGIONO7_SIZE                                                               	0x32

/* Field REGION_OFFSET7 definition */
#define GSC_REG_CSS2MCU_REGIONO7__REGION_OFFSET7_POS                                                	0
#define GSC_REG_CSS2MCU_REGIONO7__REGION_OFFSET7_WIDTH                                              	20
#define GSC_REG_CSS2MCU_REGIONO7__REGION_OFFSET7_MASK                                               	(0xfffff << GSC_REG_CSS2MCU_REGIONO7__REGION_OFFSET7_POS)
#define GSC_REG_CSS2MCU_REGIONO7__REGION_OFFSET7_SET(x)                                             	(((x) & 0xfffff) << GSC_REG_CSS2MCU_REGIONO7__REGION_OFFSET7_POS)
#define GSC_REG_CSS2MCU_REGIONO7__REGION_OFFSET7_CLEAR                                              	(~GSC_REG_CSS2MCU_REGIONO7__REGION_OFFSET7_MASK)

/* Register GSC_REG_MCU2CSS_RegionV */
#define GSC_REG_MCU2CSS_REGIONV_OFFSET                                                              	0x0000007C
#define GSC_REG_MCU2CSS_REGIONV_SIZE                                                                	0x32

/* Field REGION_VALID definition */
#define GSC_REG_MCU2CSS_REGIONV__REGION_VALID_POS                                                   	0
#define GSC_REG_MCU2CSS_REGIONV__REGION_VALID_WIDTH                                                 	8
#define GSC_REG_MCU2CSS_REGIONV__REGION_VALID_MASK                                                  	(0xff << GSC_REG_MCU2CSS_REGIONV__REGION_VALID_POS)
#define GSC_REG_MCU2CSS_REGIONV__REGION_VALID_SET(x)                                                	(((x) & 0xff) << GSC_REG_MCU2CSS_REGIONV__REGION_VALID_POS)
#define GSC_REG_MCU2CSS_REGIONV__REGION_VALID_CLEAR                                                 	(~GSC_REG_MCU2CSS_REGIONV__REGION_VALID_MASK)

/* Register GSC_REG_MCU2CSS_RegionS0 */
#define GSC_REG_MCU2CSS_REGIONS0_OFFSET                                                             	0x00000080
#define GSC_REG_MCU2CSS_REGIONS0_SIZE                                                               	0x32

/* Field REGION_START0 definition */
#define GSC_REG_MCU2CSS_REGIONS0__REGION_START0_POS                                                 	0
#define GSC_REG_MCU2CSS_REGIONS0__REGION_START0_WIDTH                                               	20
#define GSC_REG_MCU2CSS_REGIONS0__REGION_START0_MASK                                                	(0xfffff << GSC_REG_MCU2CSS_REGIONS0__REGION_START0_POS)
#define GSC_REG_MCU2CSS_REGIONS0__REGION_START0_SET(x)                                              	(((x) & 0xfffff) << GSC_REG_MCU2CSS_REGIONS0__REGION_START0_POS)
#define GSC_REG_MCU2CSS_REGIONS0__REGION_START0_CLEAR                                               	(~GSC_REG_MCU2CSS_REGIONS0__REGION_START0_MASK)

/* Register GSC_REG_MCU2CSS_RegionS1 */
#define GSC_REG_MCU2CSS_REGIONS1_OFFSET                                                             	0x00000084
#define GSC_REG_MCU2CSS_REGIONS1_SIZE                                                               	0x32

/* Field REGION_START1 definition */
#define GSC_REG_MCU2CSS_REGIONS1__REGION_START1_POS                                                 	0
#define GSC_REG_MCU2CSS_REGIONS1__REGION_START1_WIDTH                                               	20
#define GSC_REG_MCU2CSS_REGIONS1__REGION_START1_MASK                                                	(0xfffff << GSC_REG_MCU2CSS_REGIONS1__REGION_START1_POS)
#define GSC_REG_MCU2CSS_REGIONS1__REGION_START1_SET(x)                                              	(((x) & 0xfffff) << GSC_REG_MCU2CSS_REGIONS1__REGION_START1_POS)
#define GSC_REG_MCU2CSS_REGIONS1__REGION_START1_CLEAR                                               	(~GSC_REG_MCU2CSS_REGIONS1__REGION_START1_MASK)

/* Register GSC_REG_MCU2CSS_RegionS2 */
#define GSC_REG_MCU2CSS_REGIONS2_OFFSET                                                             	0x00000088
#define GSC_REG_MCU2CSS_REGIONS2_SIZE                                                               	0x32

/* Field REGION_START2 definition */
#define GSC_REG_MCU2CSS_REGIONS2__REGION_START2_POS                                                 	0
#define GSC_REG_MCU2CSS_REGIONS2__REGION_START2_WIDTH                                               	20
#define GSC_REG_MCU2CSS_REGIONS2__REGION_START2_MASK                                                	(0xfffff << GSC_REG_MCU2CSS_REGIONS2__REGION_START2_POS)
#define GSC_REG_MCU2CSS_REGIONS2__REGION_START2_SET(x)                                              	(((x) & 0xfffff) << GSC_REG_MCU2CSS_REGIONS2__REGION_START2_POS)
#define GSC_REG_MCU2CSS_REGIONS2__REGION_START2_CLEAR                                               	(~GSC_REG_MCU2CSS_REGIONS2__REGION_START2_MASK)

/* Register GSC_REG_MCU2CSS_RegionS3 */
#define GSC_REG_MCU2CSS_REGIONS3_OFFSET                                                             	0x0000008C
#define GSC_REG_MCU2CSS_REGIONS3_SIZE                                                               	0x32

/* Field REGION_START3 definition */
#define GSC_REG_MCU2CSS_REGIONS3__REGION_START3_POS                                                 	0
#define GSC_REG_MCU2CSS_REGIONS3__REGION_START3_WIDTH                                               	20
#define GSC_REG_MCU2CSS_REGIONS3__REGION_START3_MASK                                                	(0xfffff << GSC_REG_MCU2CSS_REGIONS3__REGION_START3_POS)
#define GSC_REG_MCU2CSS_REGIONS3__REGION_START3_SET(x)                                              	(((x) & 0xfffff) << GSC_REG_MCU2CSS_REGIONS3__REGION_START3_POS)
#define GSC_REG_MCU2CSS_REGIONS3__REGION_START3_CLEAR                                               	(~GSC_REG_MCU2CSS_REGIONS3__REGION_START3_MASK)

/* Register GSC_REG_MCU2CSS_RegionS4 */
#define GSC_REG_MCU2CSS_REGIONS4_OFFSET                                                             	0x00000090
#define GSC_REG_MCU2CSS_REGIONS4_SIZE                                                               	0x32

/* Field REGION_START4 definition */
#define GSC_REG_MCU2CSS_REGIONS4__REGION_START4_POS                                                 	0
#define GSC_REG_MCU2CSS_REGIONS4__REGION_START4_WIDTH                                               	20
#define GSC_REG_MCU2CSS_REGIONS4__REGION_START4_MASK                                                	(0xfffff << GSC_REG_MCU2CSS_REGIONS4__REGION_START4_POS)
#define GSC_REG_MCU2CSS_REGIONS4__REGION_START4_SET(x)                                              	(((x) & 0xfffff) << GSC_REG_MCU2CSS_REGIONS4__REGION_START4_POS)
#define GSC_REG_MCU2CSS_REGIONS4__REGION_START4_CLEAR                                               	(~GSC_REG_MCU2CSS_REGIONS4__REGION_START4_MASK)

/* Register GSC_REG_MCU2CSS_RegionS5 */
#define GSC_REG_MCU2CSS_REGIONS5_OFFSET                                                             	0x00000094
#define GSC_REG_MCU2CSS_REGIONS5_SIZE                                                               	0x32

/* Field REGION_START5 definition */
#define GSC_REG_MCU2CSS_REGIONS5__REGION_START5_POS                                                 	0
#define GSC_REG_MCU2CSS_REGIONS5__REGION_START5_WIDTH                                               	20
#define GSC_REG_MCU2CSS_REGIONS5__REGION_START5_MASK                                                	(0xfffff << GSC_REG_MCU2CSS_REGIONS5__REGION_START5_POS)
#define GSC_REG_MCU2CSS_REGIONS5__REGION_START5_SET(x)                                              	(((x) & 0xfffff) << GSC_REG_MCU2CSS_REGIONS5__REGION_START5_POS)
#define GSC_REG_MCU2CSS_REGIONS5__REGION_START5_CLEAR                                               	(~GSC_REG_MCU2CSS_REGIONS5__REGION_START5_MASK)

/* Register GSC_REG_MCU2CSS_RegionS6 */
#define GSC_REG_MCU2CSS_REGIONS6_OFFSET                                                             	0x00000098
#define GSC_REG_MCU2CSS_REGIONS6_SIZE                                                               	0x32

/* Field REGION_START6 definition */
#define GSC_REG_MCU2CSS_REGIONS6__REGION_START6_POS                                                 	0
#define GSC_REG_MCU2CSS_REGIONS6__REGION_START6_WIDTH                                               	20
#define GSC_REG_MCU2CSS_REGIONS6__REGION_START6_MASK                                                	(0xfffff << GSC_REG_MCU2CSS_REGIONS6__REGION_START6_POS)
#define GSC_REG_MCU2CSS_REGIONS6__REGION_START6_SET(x)                                              	(((x) & 0xfffff) << GSC_REG_MCU2CSS_REGIONS6__REGION_START6_POS)
#define GSC_REG_MCU2CSS_REGIONS6__REGION_START6_CLEAR                                               	(~GSC_REG_MCU2CSS_REGIONS6__REGION_START6_MASK)

/* Register GSC_REG_MCU2CSS_RegionS7 */
#define GSC_REG_MCU2CSS_REGIONS7_OFFSET                                                             	0x0000009C
#define GSC_REG_MCU2CSS_REGIONS7_SIZE                                                               	0x32

/* Field REGION_START7 definition */
#define GSC_REG_MCU2CSS_REGIONS7__REGION_START7_POS                                                 	0
#define GSC_REG_MCU2CSS_REGIONS7__REGION_START7_WIDTH                                               	20
#define GSC_REG_MCU2CSS_REGIONS7__REGION_START7_MASK                                                	(0xfffff << GSC_REG_MCU2CSS_REGIONS7__REGION_START7_POS)
#define GSC_REG_MCU2CSS_REGIONS7__REGION_START7_SET(x)                                              	(((x) & 0xfffff) << GSC_REG_MCU2CSS_REGIONS7__REGION_START7_POS)
#define GSC_REG_MCU2CSS_REGIONS7__REGION_START7_CLEAR                                               	(~GSC_REG_MCU2CSS_REGIONS7__REGION_START7_MASK)

/* Register GSC_REG_MCU2CSS_RegionEnd0 */
#define GSC_REG_MCU2CSS_REGIONEND0_OFFSET                                                           	0x000000A0
#define GSC_REG_MCU2CSS_REGIONEND0_SIZE                                                             	0x32

/* Field REGION_END0 definition */
#define GSC_REG_MCU2CSS_REGIONEND0__REGION_END0_POS                                                 	0
#define GSC_REG_MCU2CSS_REGIONEND0__REGION_END0_WIDTH                                               	20
#define GSC_REG_MCU2CSS_REGIONEND0__REGION_END0_MASK                                                	(0xfffff << GSC_REG_MCU2CSS_REGIONEND0__REGION_END0_POS)
#define GSC_REG_MCU2CSS_REGIONEND0__REGION_END0_SET(x)                                              	(((x) & 0xfffff) << GSC_REG_MCU2CSS_REGIONEND0__REGION_END0_POS)
#define GSC_REG_MCU2CSS_REGIONEND0__REGION_END0_CLEAR                                               	(~GSC_REG_MCU2CSS_REGIONEND0__REGION_END0_MASK)

/* Register GSC_REG_MCU2CSS_RegionEnd1 */
#define GSC_REG_MCU2CSS_REGIONEND1_OFFSET                                                           	0x000000A4
#define GSC_REG_MCU2CSS_REGIONEND1_SIZE                                                             	0x32

/* Field REGION_END1 definition */
#define GSC_REG_MCU2CSS_REGIONEND1__REGION_END1_POS                                                 	0
#define GSC_REG_MCU2CSS_REGIONEND1__REGION_END1_WIDTH                                               	20
#define GSC_REG_MCU2CSS_REGIONEND1__REGION_END1_MASK                                                	(0xfffff << GSC_REG_MCU2CSS_REGIONEND1__REGION_END1_POS)
#define GSC_REG_MCU2CSS_REGIONEND1__REGION_END1_SET(x)                                              	(((x) & 0xfffff) << GSC_REG_MCU2CSS_REGIONEND1__REGION_END1_POS)
#define GSC_REG_MCU2CSS_REGIONEND1__REGION_END1_CLEAR                                               	(~GSC_REG_MCU2CSS_REGIONEND1__REGION_END1_MASK)

/* Register GSC_REG_MCU2CSS_RegionEnd2 */
#define GSC_REG_MCU2CSS_REGIONEND2_OFFSET                                                           	0x000000A8
#define GSC_REG_MCU2CSS_REGIONEND2_SIZE                                                             	0x32

/* Field REGION_END2 definition */
#define GSC_REG_MCU2CSS_REGIONEND2__REGION_END2_POS                                                 	0
#define GSC_REG_MCU2CSS_REGIONEND2__REGION_END2_WIDTH                                               	20
#define GSC_REG_MCU2CSS_REGIONEND2__REGION_END2_MASK                                                	(0xfffff << GSC_REG_MCU2CSS_REGIONEND2__REGION_END2_POS)
#define GSC_REG_MCU2CSS_REGIONEND2__REGION_END2_SET(x)                                              	(((x) & 0xfffff) << GSC_REG_MCU2CSS_REGIONEND2__REGION_END2_POS)
#define GSC_REG_MCU2CSS_REGIONEND2__REGION_END2_CLEAR                                               	(~GSC_REG_MCU2CSS_REGIONEND2__REGION_END2_MASK)

/* Register GSC_REG_MCU2CSS_RegionEnd3 */
#define GSC_REG_MCU2CSS_REGIONEND3_OFFSET                                                           	0x000000AC
#define GSC_REG_MCU2CSS_REGIONEND3_SIZE                                                             	0x32

/* Field REGION_END3 definition */
#define GSC_REG_MCU2CSS_REGIONEND3__REGION_END3_POS                                                 	0
#define GSC_REG_MCU2CSS_REGIONEND3__REGION_END3_WIDTH                                               	20
#define GSC_REG_MCU2CSS_REGIONEND3__REGION_END3_MASK                                                	(0xfffff << GSC_REG_MCU2CSS_REGIONEND3__REGION_END3_POS)
#define GSC_REG_MCU2CSS_REGIONEND3__REGION_END3_SET(x)                                              	(((x) & 0xfffff) << GSC_REG_MCU2CSS_REGIONEND3__REGION_END3_POS)
#define GSC_REG_MCU2CSS_REGIONEND3__REGION_END3_CLEAR                                               	(~GSC_REG_MCU2CSS_REGIONEND3__REGION_END3_MASK)

/* Register GSC_REG_MCU2CSS_RegionEnd4 */
#define GSC_REG_MCU2CSS_REGIONEND4_OFFSET                                                           	0x000000B0
#define GSC_REG_MCU2CSS_REGIONEND4_SIZE                                                             	0x32

/* Field REGION_END4 definition */
#define GSC_REG_MCU2CSS_REGIONEND4__REGION_END4_POS                                                 	0
#define GSC_REG_MCU2CSS_REGIONEND4__REGION_END4_WIDTH                                               	20
#define GSC_REG_MCU2CSS_REGIONEND4__REGION_END4_MASK                                                	(0xfffff << GSC_REG_MCU2CSS_REGIONEND4__REGION_END4_POS)
#define GSC_REG_MCU2CSS_REGIONEND4__REGION_END4_SET(x)                                              	(((x) & 0xfffff) << GSC_REG_MCU2CSS_REGIONEND4__REGION_END4_POS)
#define GSC_REG_MCU2CSS_REGIONEND4__REGION_END4_CLEAR                                               	(~GSC_REG_MCU2CSS_REGIONEND4__REGION_END4_MASK)

/* Register GSC_REG_MCU2CSS_RegionEnd5 */
#define GSC_REG_MCU2CSS_REGIONEND5_OFFSET                                                           	0x000000B4
#define GSC_REG_MCU2CSS_REGIONEND5_SIZE                                                             	0x32

/* Field REGION_END5 definition */
#define GSC_REG_MCU2CSS_REGIONEND5__REGION_END5_POS                                                 	0
#define GSC_REG_MCU2CSS_REGIONEND5__REGION_END5_WIDTH                                               	20
#define GSC_REG_MCU2CSS_REGIONEND5__REGION_END5_MASK                                                	(0xfffff << GSC_REG_MCU2CSS_REGIONEND5__REGION_END5_POS)
#define GSC_REG_MCU2CSS_REGIONEND5__REGION_END5_SET(x)                                              	(((x) & 0xfffff) << GSC_REG_MCU2CSS_REGIONEND5__REGION_END5_POS)
#define GSC_REG_MCU2CSS_REGIONEND5__REGION_END5_CLEAR                                               	(~GSC_REG_MCU2CSS_REGIONEND5__REGION_END5_MASK)

/* Register GSC_REG_MCU2CSS_RegionEnd6 */
#define GSC_REG_MCU2CSS_REGIONEND6_OFFSET                                                           	0x000000B8
#define GSC_REG_MCU2CSS_REGIONEND6_SIZE                                                             	0x32

/* Field REGION_END6 definition */
#define GSC_REG_MCU2CSS_REGIONEND6__REGION_END6_POS                                                 	0
#define GSC_REG_MCU2CSS_REGIONEND6__REGION_END6_WIDTH                                               	20
#define GSC_REG_MCU2CSS_REGIONEND6__REGION_END6_MASK                                                	(0xfffff << GSC_REG_MCU2CSS_REGIONEND6__REGION_END6_POS)
#define GSC_REG_MCU2CSS_REGIONEND6__REGION_END6_SET(x)                                              	(((x) & 0xfffff) << GSC_REG_MCU2CSS_REGIONEND6__REGION_END6_POS)
#define GSC_REG_MCU2CSS_REGIONEND6__REGION_END6_CLEAR                                               	(~GSC_REG_MCU2CSS_REGIONEND6__REGION_END6_MASK)

/* Register GSC_REG_MCU2CSS_RegionEnd7 */
#define GSC_REG_MCU2CSS_REGIONEND7_OFFSET                                                           	0x000000BC
#define GSC_REG_MCU2CSS_REGIONEND7_SIZE                                                             	0x32

/* Field REGION_END7 definition */
#define GSC_REG_MCU2CSS_REGIONEND7__REGION_END7_POS                                                 	0
#define GSC_REG_MCU2CSS_REGIONEND7__REGION_END7_WIDTH                                               	20
#define GSC_REG_MCU2CSS_REGIONEND7__REGION_END7_MASK                                                	(0xfffff << GSC_REG_MCU2CSS_REGIONEND7__REGION_END7_POS)
#define GSC_REG_MCU2CSS_REGIONEND7__REGION_END7_SET(x)                                              	(((x) & 0xfffff) << GSC_REG_MCU2CSS_REGIONEND7__REGION_END7_POS)
#define GSC_REG_MCU2CSS_REGIONEND7__REGION_END7_CLEAR                                               	(~GSC_REG_MCU2CSS_REGIONEND7__REGION_END7_MASK)

/* Register GSC_REG_MCU2CSS_RegionO0 */
#define GSC_REG_MCU2CSS_REGIONO0_OFFSET                                                             	0x000000C0
#define GSC_REG_MCU2CSS_REGIONO0_SIZE                                                               	0x32

/* Field REGION_OFFSET0 definition */
#define GSC_REG_MCU2CSS_REGIONO0__REGION_OFFSET0_POS                                                	0
#define GSC_REG_MCU2CSS_REGIONO0__REGION_OFFSET0_WIDTH                                              	20
#define GSC_REG_MCU2CSS_REGIONO0__REGION_OFFSET0_MASK                                               	(0xfffff << GSC_REG_MCU2CSS_REGIONO0__REGION_OFFSET0_POS)
#define GSC_REG_MCU2CSS_REGIONO0__REGION_OFFSET0_SET(x)                                             	(((x) & 0xfffff) << GSC_REG_MCU2CSS_REGIONO0__REGION_OFFSET0_POS)
#define GSC_REG_MCU2CSS_REGIONO0__REGION_OFFSET0_CLEAR                                              	(~GSC_REG_MCU2CSS_REGIONO0__REGION_OFFSET0_MASK)

/* Register GSC_REG_MCU2CSS_RegionO1 */
#define GSC_REG_MCU2CSS_REGIONO1_OFFSET                                                             	0x000000C4
#define GSC_REG_MCU2CSS_REGIONO1_SIZE                                                               	0x32

/* Field REGION_OFFSET1 definition */
#define GSC_REG_MCU2CSS_REGIONO1__REGION_OFFSET1_POS                                                	0
#define GSC_REG_MCU2CSS_REGIONO1__REGION_OFFSET1_WIDTH                                              	20
#define GSC_REG_MCU2CSS_REGIONO1__REGION_OFFSET1_MASK                                               	(0xfffff << GSC_REG_MCU2CSS_REGIONO1__REGION_OFFSET1_POS)
#define GSC_REG_MCU2CSS_REGIONO1__REGION_OFFSET1_SET(x)                                             	(((x) & 0xfffff) << GSC_REG_MCU2CSS_REGIONO1__REGION_OFFSET1_POS)
#define GSC_REG_MCU2CSS_REGIONO1__REGION_OFFSET1_CLEAR                                              	(~GSC_REG_MCU2CSS_REGIONO1__REGION_OFFSET1_MASK)

/* Register GSC_REG_MCU2CSS_RegionO2 */
#define GSC_REG_MCU2CSS_REGIONO2_OFFSET                                                             	0x000000C8
#define GSC_REG_MCU2CSS_REGIONO2_SIZE                                                               	0x32

/* Field REGION_OFFSET2 definition */
#define GSC_REG_MCU2CSS_REGIONO2__REGION_OFFSET2_POS                                                	0
#define GSC_REG_MCU2CSS_REGIONO2__REGION_OFFSET2_WIDTH                                              	20
#define GSC_REG_MCU2CSS_REGIONO2__REGION_OFFSET2_MASK                                               	(0xfffff << GSC_REG_MCU2CSS_REGIONO2__REGION_OFFSET2_POS)
#define GSC_REG_MCU2CSS_REGIONO2__REGION_OFFSET2_SET(x)                                             	(((x) & 0xfffff) << GSC_REG_MCU2CSS_REGIONO2__REGION_OFFSET2_POS)
#define GSC_REG_MCU2CSS_REGIONO2__REGION_OFFSET2_CLEAR                                              	(~GSC_REG_MCU2CSS_REGIONO2__REGION_OFFSET2_MASK)

/* Register GSC_REG_MCU2CSS_RegionO3 */
#define GSC_REG_MCU2CSS_REGIONO3_OFFSET                                                             	0x000000CC
#define GSC_REG_MCU2CSS_REGIONO3_SIZE                                                               	0x32

/* Field REGION_OFFSET3 definition */
#define GSC_REG_MCU2CSS_REGIONO3__REGION_OFFSET3_POS                                                	0
#define GSC_REG_MCU2CSS_REGIONO3__REGION_OFFSET3_WIDTH                                              	20
#define GSC_REG_MCU2CSS_REGIONO3__REGION_OFFSET3_MASK                                               	(0xfffff << GSC_REG_MCU2CSS_REGIONO3__REGION_OFFSET3_POS)
#define GSC_REG_MCU2CSS_REGIONO3__REGION_OFFSET3_SET(x)                                             	(((x) & 0xfffff) << GSC_REG_MCU2CSS_REGIONO3__REGION_OFFSET3_POS)
#define GSC_REG_MCU2CSS_REGIONO3__REGION_OFFSET3_CLEAR                                              	(~GSC_REG_MCU2CSS_REGIONO3__REGION_OFFSET3_MASK)

/* Register GSC_REG_MCU2CSS_RegionO4 */
#define GSC_REG_MCU2CSS_REGIONO4_OFFSET                                                             	0x000000D0
#define GSC_REG_MCU2CSS_REGIONO4_SIZE                                                               	0x32

/* Field REGION_OFFSET4 definition */
#define GSC_REG_MCU2CSS_REGIONO4__REGION_OFFSET4_POS                                                	0
#define GSC_REG_MCU2CSS_REGIONO4__REGION_OFFSET4_WIDTH                                              	20
#define GSC_REG_MCU2CSS_REGIONO4__REGION_OFFSET4_MASK                                               	(0xfffff << GSC_REG_MCU2CSS_REGIONO4__REGION_OFFSET4_POS)
#define GSC_REG_MCU2CSS_REGIONO4__REGION_OFFSET4_SET(x)                                             	(((x) & 0xfffff) << GSC_REG_MCU2CSS_REGIONO4__REGION_OFFSET4_POS)
#define GSC_REG_MCU2CSS_REGIONO4__REGION_OFFSET4_CLEAR                                              	(~GSC_REG_MCU2CSS_REGIONO4__REGION_OFFSET4_MASK)

/* Register GSC_REG_MCU2CSS_RegionO5 */
#define GSC_REG_MCU2CSS_REGIONO5_OFFSET                                                             	0x000000D4
#define GSC_REG_MCU2CSS_REGIONO5_SIZE                                                               	0x32

/* Field REGION_OFFSET5 definition */
#define GSC_REG_MCU2CSS_REGIONO5__REGION_OFFSET5_POS                                                	0
#define GSC_REG_MCU2CSS_REGIONO5__REGION_OFFSET5_WIDTH                                              	20
#define GSC_REG_MCU2CSS_REGIONO5__REGION_OFFSET5_MASK                                               	(0xfffff << GSC_REG_MCU2CSS_REGIONO5__REGION_OFFSET5_POS)
#define GSC_REG_MCU2CSS_REGIONO5__REGION_OFFSET5_SET(x)                                             	(((x) & 0xfffff) << GSC_REG_MCU2CSS_REGIONO5__REGION_OFFSET5_POS)
#define GSC_REG_MCU2CSS_REGIONO5__REGION_OFFSET5_CLEAR                                              	(~GSC_REG_MCU2CSS_REGIONO5__REGION_OFFSET5_MASK)

/* Register GSC_REG_MCU2CSS_RegionO6 */
#define GSC_REG_MCU2CSS_REGIONO6_OFFSET                                                             	0x000000D8
#define GSC_REG_MCU2CSS_REGIONO6_SIZE                                                               	0x32

/* Field REGION_OFFSET6 definition */
#define GSC_REG_MCU2CSS_REGIONO6__REGION_OFFSET6_POS                                                	0
#define GSC_REG_MCU2CSS_REGIONO6__REGION_OFFSET6_WIDTH                                              	20
#define GSC_REG_MCU2CSS_REGIONO6__REGION_OFFSET6_MASK                                               	(0xfffff << GSC_REG_MCU2CSS_REGIONO6__REGION_OFFSET6_POS)
#define GSC_REG_MCU2CSS_REGIONO6__REGION_OFFSET6_SET(x)                                             	(((x) & 0xfffff) << GSC_REG_MCU2CSS_REGIONO6__REGION_OFFSET6_POS)
#define GSC_REG_MCU2CSS_REGIONO6__REGION_OFFSET6_CLEAR                                              	(~GSC_REG_MCU2CSS_REGIONO6__REGION_OFFSET6_MASK)

/* Register GSC_REG_MCU2CSS_RegionO7 */
#define GSC_REG_MCU2CSS_REGIONO7_OFFSET                                                             	0x000000DC
#define GSC_REG_MCU2CSS_REGIONO7_SIZE                                                               	0x32

/* Field REGION_OFFSET7 definition */
#define GSC_REG_MCU2CSS_REGIONO7__REGION_OFFSET7_POS                                                	0
#define GSC_REG_MCU2CSS_REGIONO7__REGION_OFFSET7_WIDTH                                              	20
#define GSC_REG_MCU2CSS_REGIONO7__REGION_OFFSET7_MASK                                               	(0xfffff << GSC_REG_MCU2CSS_REGIONO7__REGION_OFFSET7_POS)
#define GSC_REG_MCU2CSS_REGIONO7__REGION_OFFSET7_SET(x)                                             	(((x) & 0xfffff) << GSC_REG_MCU2CSS_REGIONO7__REGION_OFFSET7_POS)
#define GSC_REG_MCU2CSS_REGIONO7__REGION_OFFSET7_CLEAR                                              	(~GSC_REG_MCU2CSS_REGIONO7__REGION_OFFSET7_MASK)

#ifdef __cplusplus
}
#endif

#endif /* _GSC_REGISTERS_H_ */
