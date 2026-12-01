/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef _GGC_REGISTERS_H_
#define _GGC_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

//#include "syna_device.h"

#define REGISTERS_VERSION_NUM                                                       1P0

/* Register GGC_REG_PINMUX_CTL0 */
#define GGC_REG_PINMUX_CTL0_OFFSET                                                                  	0x00000000
#define GGC_REG_PINMUX_CTL0_SIZE                                                                    	0x32

/* Field PINMUX_CTL0_GPIO0 definition */
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO0_POS                                                  	0
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO0_WIDTH                                                	4
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO0_MASK                                                 	(0xf << GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO0_POS)
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO0_SET(x)                                               	(((x) & 0xf) << GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO0_POS)
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO0_CLEAR                                                	(~GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO0_MASK)

/* Field PINMUX_CTL0_GPIO1 definition */
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO1_POS                                                  	4
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO1_WIDTH                                                	4
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO1_MASK                                                 	(0xf << GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO1_POS)
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO1_SET(x)                                               	(((x) & 0xf) << GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO1_POS)
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO1_CLEAR                                                	(~GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO1_MASK)

/* Field PINMUX_CTL0_GPIO2 definition */
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO2_POS                                                  	8
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO2_WIDTH                                                	4
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO2_MASK                                                 	(0xf << GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO2_POS)
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO2_SET(x)                                               	(((x) & 0xf) << GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO2_POS)
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO2_CLEAR                                                	(~GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO2_MASK)

/* Field PINMUX_CTL0_GPIO3 definition */
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO3_POS                                                  	12
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO3_WIDTH                                                	4
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO3_MASK                                                 	(0xf << GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO3_POS)
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO3_SET(x)                                               	(((x) & 0xf) << GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO3_POS)
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO3_CLEAR                                                	(~GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO3_MASK)

/* Field PINMUX_CTL0_GPIO4 definition */
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO4_POS                                                  	16
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO4_WIDTH                                                	4
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO4_MASK                                                 	(0xf << GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO4_POS)
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO4_SET(x)                                               	(((x) & 0xf) << GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO4_POS)
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO4_CLEAR                                                	(~GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO4_MASK)

/* Field PINMUX_CTL0_GPIO5 definition */
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO5_POS                                                  	20
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO5_WIDTH                                                	4
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO5_MASK                                                 	(0xf << GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO5_POS)
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO5_SET(x)                                               	(((x) & 0xf) << GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO5_POS)
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO5_CLEAR                                                	(~GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO5_MASK)

/* Field PINMUX_CTL0_GPIO6 definition */
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO6_POS                                                  	24
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO6_WIDTH                                                	4
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO6_MASK                                                 	(0xf << GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO6_POS)
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO6_SET(x)                                               	(((x) & 0xf) << GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO6_POS)
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO6_CLEAR                                                	(~GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO6_MASK)

/* Field PINMUX_CTL0_GPIO7 definition */
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO7_POS                                                  	28
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO7_WIDTH                                                	4
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO7_MASK                                                 	(0xf << GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO7_POS)
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO7_SET(x)                                               	(((x) & 0xf) << GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO7_POS)
#define GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO7_CLEAR                                                	(~GGC_REG_PINMUX_CTL0__PINMUX_CTL0_GPIO7_MASK)

/* Register GGC_REG_PINMUX_CTL1 */
#define GGC_REG_PINMUX_CTL1_OFFSET                                                                  	0x00000004
#define GGC_REG_PINMUX_CTL1_SIZE                                                                    	0x32

/* Field PINMUX_CTL1_GPIO8 definition */
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO8_POS                                                  	0
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO8_WIDTH                                                	4
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO8_MASK                                                 	(0xf << GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO8_POS)
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO8_SET(x)                                               	(((x) & 0xf) << GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO8_POS)
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO8_CLEAR                                                	(~GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO8_MASK)

/* Field PINMUX_CTL1_GPIO9 definition */
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO9_POS                                                  	4
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO9_WIDTH                                                	4
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO9_MASK                                                 	(0xf << GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO9_POS)
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO9_SET(x)                                               	(((x) & 0xf) << GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO9_POS)
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO9_CLEAR                                                	(~GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO9_MASK)

/* Field PINMUX_CTL1_GPIO10 definition */
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO10_POS                                                 	8
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO10_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO10_MASK                                                	(0xf << GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO10_POS)
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO10_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO10_POS)
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO10_CLEAR                                               	(~GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO10_MASK)

/* Field PINMUX_CTL1_GPIO11 definition */
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO11_POS                                                 	12
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO11_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO11_MASK                                                	(0xf << GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO11_POS)
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO11_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO11_POS)
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO11_CLEAR                                               	(~GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO11_MASK)

/* Field PINMUX_CTL1_GPIO12 definition */
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO12_POS                                                 	16
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO12_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO12_MASK                                                	(0xf << GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO12_POS)
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO12_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO12_POS)
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO12_CLEAR                                               	(~GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO12_MASK)

/* Field PINMUX_CTL1_GPIO13 definition */
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO13_POS                                                 	20
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO13_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO13_MASK                                                	(0xf << GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO13_POS)
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO13_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO13_POS)
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO13_CLEAR                                               	(~GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO13_MASK)

/* Field PINMUX_CTL1_GPIO14 definition */
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO14_POS                                                 	24
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO14_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO14_MASK                                                	(0xf << GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO14_POS)
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO14_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO14_POS)
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO14_CLEAR                                               	(~GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO14_MASK)

/* Field PINMUX_CTL1_GPIO15 definition */
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO15_POS                                                 	28
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO15_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO15_MASK                                                	(0xf << GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO15_POS)
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO15_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO15_POS)
#define GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO15_CLEAR                                               	(~GGC_REG_PINMUX_CTL1__PINMUX_CTL1_GPIO15_MASK)

/* Register GGC_REG_PINMUX_CTL2 */
#define GGC_REG_PINMUX_CTL2_OFFSET                                                                  	0x00000008
#define GGC_REG_PINMUX_CTL2_SIZE                                                                    	0x32

/* Field PINMUX_CTL2_GPIO16 definition */
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO16_POS                                                 	0
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO16_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO16_MASK                                                	(0xf << GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO16_POS)
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO16_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO16_POS)
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO16_CLEAR                                               	(~GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO16_MASK)

/* Field PINMUX_CTL2_GPIO17 definition */
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO17_POS                                                 	4
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO17_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO17_MASK                                                	(0xf << GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO17_POS)
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO17_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO17_POS)
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO17_CLEAR                                               	(~GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO17_MASK)

/* Field PINMUX_CTL2_GPIO18 definition */
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO18_POS                                                 	8
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO18_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO18_MASK                                                	(0xf << GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO18_POS)
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO18_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO18_POS)
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO18_CLEAR                                               	(~GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO18_MASK)

/* Field PINMUX_CTL2_GPIO19 definition */
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO19_POS                                                 	12
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO19_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO19_MASK                                                	(0xf << GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO19_POS)
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO19_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO19_POS)
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO19_CLEAR                                               	(~GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO19_MASK)

/* Field PINMUX_CTL2_GPIO20 definition */
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO20_POS                                                 	16
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO20_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO20_MASK                                                	(0xf << GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO20_POS)
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO20_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO20_POS)
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO20_CLEAR                                               	(~GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO20_MASK)

/* Field PINMUX_CTL2_GPIO21 definition */
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO21_POS                                                 	20
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO21_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO21_MASK                                                	(0xf << GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO21_POS)
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO21_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO21_POS)
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO21_CLEAR                                               	(~GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO21_MASK)

/* Field PINMUX_CTL2_GPIO22 definition */
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO22_POS                                                 	24
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO22_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO22_MASK                                                	(0xf << GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO22_POS)
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO22_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO22_POS)
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO22_CLEAR                                               	(~GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO22_MASK)

/* Field PINMUX_CTL2_GPIO23 definition */
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO23_POS                                                 	28
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO23_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO23_MASK                                                	(0xf << GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO23_POS)
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO23_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO23_POS)
#define GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO23_CLEAR                                               	(~GGC_REG_PINMUX_CTL2__PINMUX_CTL2_GPIO23_MASK)

/* Register GGC_REG_PINMUX_CTL3 */
#define GGC_REG_PINMUX_CTL3_OFFSET                                                                  	0x0000000C
#define GGC_REG_PINMUX_CTL3_SIZE                                                                    	0x32

/* Field PINMUX_CTL3_GPIO24 definition */
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO24_POS                                                 	0
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO24_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO24_MASK                                                	(0xf << GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO24_POS)
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO24_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO24_POS)
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO24_CLEAR                                               	(~GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO24_MASK)

/* Field PINMUX_CTL3_GPIO25 definition */
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO25_POS                                                 	4
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO25_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO25_MASK                                                	(0xf << GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO25_POS)
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO25_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO25_POS)
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO25_CLEAR                                               	(~GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO25_MASK)

/* Field PINMUX_CTL3_GPIO26 definition */
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO26_POS                                                 	8
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO26_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO26_MASK                                                	(0xf << GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO26_POS)
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO26_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO26_POS)
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO26_CLEAR                                               	(~GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO26_MASK)

/* Field PINMUX_CTL3_GPIO27 definition */
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO27_POS                                                 	12
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO27_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO27_MASK                                                	(0xf << GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO27_POS)
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO27_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO27_POS)
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO27_CLEAR                                               	(~GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO27_MASK)

/* Field PINMUX_CTL3_GPIO28 definition */
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO28_POS                                                 	16
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO28_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO28_MASK                                                	(0xf << GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO28_POS)
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO28_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO28_POS)
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO28_CLEAR                                               	(~GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO28_MASK)

/* Field PINMUX_CTL3_GPIO29 definition */
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO29_POS                                                 	20
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO29_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO29_MASK                                                	(0xf << GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO29_POS)
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO29_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO29_POS)
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO29_CLEAR                                               	(~GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO29_MASK)

/* Field PINMUX_CTL3_GPIO30 definition */
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO30_POS                                                 	24
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO30_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO30_MASK                                                	(0xf << GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO30_POS)
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO30_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO30_POS)
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO30_CLEAR                                               	(~GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO30_MASK)

/* Field PINMUX_CTL3_GPIO31 definition */
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO31_POS                                                 	28
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO31_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO31_MASK                                                	(0xf << GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO31_POS)
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO31_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO31_POS)
#define GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO31_CLEAR                                               	(~GGC_REG_PINMUX_CTL3__PINMUX_CTL3_GPIO31_MASK)

/* Register GGC_REG_PAD_REG0_reg */
#define GGC_REG_PAD_REG0_REG_OFFSET                                                                 	0x00000010
#define GGC_REG_PAD_REG0_REG_SIZE                                                                   	0x32

/* Field IE_0 definition */
#define GGC_REG_PAD_REG0_REG__IE_0_POS                                                              	0
#define GGC_REG_PAD_REG0_REG__IE_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG0_REG__IE_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG0_REG__IE_0_POS)
#define GGC_REG_PAD_REG0_REG__IE_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG0_REG__IE_0_POS)
#define GGC_REG_PAD_REG0_REG__IE_0_CLEAR                                                            	(~GGC_REG_PAD_REG0_REG__IE_0_MASK)

/* Field PIN1_0 definition */
#define GGC_REG_PAD_REG0_REG__PIN1_0_POS                                                            	1
#define GGC_REG_PAD_REG0_REG__PIN1_0_WIDTH                                                          	1
#define GGC_REG_PAD_REG0_REG__PIN1_0_MASK                                                           	(0x1 << GGC_REG_PAD_REG0_REG__PIN1_0_POS)
#define GGC_REG_PAD_REG0_REG__PIN1_0_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG0_REG__PIN1_0_POS)
#define GGC_REG_PAD_REG0_REG__PIN1_0_CLEAR                                                          	(~GGC_REG_PAD_REG0_REG__PIN1_0_MASK)

/* Field PIN2_0 definition */
#define GGC_REG_PAD_REG0_REG__PIN2_0_POS                                                            	2
#define GGC_REG_PAD_REG0_REG__PIN2_0_WIDTH                                                          	1
#define GGC_REG_PAD_REG0_REG__PIN2_0_MASK                                                           	(0x1 << GGC_REG_PAD_REG0_REG__PIN2_0_POS)
#define GGC_REG_PAD_REG0_REG__PIN2_0_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG0_REG__PIN2_0_POS)
#define GGC_REG_PAD_REG0_REG__PIN2_0_CLEAR                                                          	(~GGC_REG_PAD_REG0_REG__PIN2_0_MASK)

/* Field PD_0 definition */
#define GGC_REG_PAD_REG0_REG__PD_0_POS                                                              	3
#define GGC_REG_PAD_REG0_REG__PD_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG0_REG__PD_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG0_REG__PD_0_POS)
#define GGC_REG_PAD_REG0_REG__PD_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG0_REG__PD_0_POS)
#define GGC_REG_PAD_REG0_REG__PD_0_CLEAR                                                            	(~GGC_REG_PAD_REG0_REG__PD_0_MASK)

/* Field PU_0 definition */
#define GGC_REG_PAD_REG0_REG__PU_0_POS                                                              	4
#define GGC_REG_PAD_REG0_REG__PU_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG0_REG__PU_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG0_REG__PU_0_POS)
#define GGC_REG_PAD_REG0_REG__PU_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG0_REG__PU_0_POS)
#define GGC_REG_PAD_REG0_REG__PU_0_CLEAR                                                            	(~GGC_REG_PAD_REG0_REG__PU_0_MASK)

/* Field SMT_0 definition */
#define GGC_REG_PAD_REG0_REG__SMT_0_POS                                                             	5
#define GGC_REG_PAD_REG0_REG__SMT_0_WIDTH                                                           	1
#define GGC_REG_PAD_REG0_REG__SMT_0_MASK                                                            	(0x1 << GGC_REG_PAD_REG0_REG__SMT_0_POS)
#define GGC_REG_PAD_REG0_REG__SMT_0_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG0_REG__SMT_0_POS)
#define GGC_REG_PAD_REG0_REG__SMT_0_CLEAR                                                           	(~GGC_REG_PAD_REG0_REG__SMT_0_MASK)

/* Field PAD_CFG_RSVD_0 definition */
#define GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_0_POS                                                    	6
#define GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_0_WIDTH                                                  	2
#define GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_0_MASK                                                   	(0x3 << GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_0_POS)
#define GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_0_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_0_POS)
#define GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_0_CLEAR                                                  	(~GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_0_MASK)

/* Field IE_1 definition */
#define GGC_REG_PAD_REG0_REG__IE_1_POS                                                              	8
#define GGC_REG_PAD_REG0_REG__IE_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG0_REG__IE_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG0_REG__IE_1_POS)
#define GGC_REG_PAD_REG0_REG__IE_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG0_REG__IE_1_POS)
#define GGC_REG_PAD_REG0_REG__IE_1_CLEAR                                                            	(~GGC_REG_PAD_REG0_REG__IE_1_MASK)

/* Field PIN1_1 definition */
#define GGC_REG_PAD_REG0_REG__PIN1_1_POS                                                            	9
#define GGC_REG_PAD_REG0_REG__PIN1_1_WIDTH                                                          	1
#define GGC_REG_PAD_REG0_REG__PIN1_1_MASK                                                           	(0x1 << GGC_REG_PAD_REG0_REG__PIN1_1_POS)
#define GGC_REG_PAD_REG0_REG__PIN1_1_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG0_REG__PIN1_1_POS)
#define GGC_REG_PAD_REG0_REG__PIN1_1_CLEAR                                                          	(~GGC_REG_PAD_REG0_REG__PIN1_1_MASK)

/* Field PIN2_1 definition */
#define GGC_REG_PAD_REG0_REG__PIN2_1_POS                                                            	10
#define GGC_REG_PAD_REG0_REG__PIN2_1_WIDTH                                                          	1
#define GGC_REG_PAD_REG0_REG__PIN2_1_MASK                                                           	(0x1 << GGC_REG_PAD_REG0_REG__PIN2_1_POS)
#define GGC_REG_PAD_REG0_REG__PIN2_1_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG0_REG__PIN2_1_POS)
#define GGC_REG_PAD_REG0_REG__PIN2_1_CLEAR                                                          	(~GGC_REG_PAD_REG0_REG__PIN2_1_MASK)

/* Field PD_1 definition */
#define GGC_REG_PAD_REG0_REG__PD_1_POS                                                              	11
#define GGC_REG_PAD_REG0_REG__PD_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG0_REG__PD_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG0_REG__PD_1_POS)
#define GGC_REG_PAD_REG0_REG__PD_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG0_REG__PD_1_POS)
#define GGC_REG_PAD_REG0_REG__PD_1_CLEAR                                                            	(~GGC_REG_PAD_REG0_REG__PD_1_MASK)

/* Field PU_1 definition */
#define GGC_REG_PAD_REG0_REG__PU_1_POS                                                              	12
#define GGC_REG_PAD_REG0_REG__PU_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG0_REG__PU_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG0_REG__PU_1_POS)
#define GGC_REG_PAD_REG0_REG__PU_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG0_REG__PU_1_POS)
#define GGC_REG_PAD_REG0_REG__PU_1_CLEAR                                                            	(~GGC_REG_PAD_REG0_REG__PU_1_MASK)

/* Field SMT_1 definition */
#define GGC_REG_PAD_REG0_REG__SMT_1_POS                                                             	13
#define GGC_REG_PAD_REG0_REG__SMT_1_WIDTH                                                           	1
#define GGC_REG_PAD_REG0_REG__SMT_1_MASK                                                            	(0x1 << GGC_REG_PAD_REG0_REG__SMT_1_POS)
#define GGC_REG_PAD_REG0_REG__SMT_1_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG0_REG__SMT_1_POS)
#define GGC_REG_PAD_REG0_REG__SMT_1_CLEAR                                                           	(~GGC_REG_PAD_REG0_REG__SMT_1_MASK)

/* Field PAD_CFG_RSVD_1 definition */
#define GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_1_POS                                                    	14
#define GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_1_WIDTH                                                  	2
#define GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_1_MASK                                                   	(0x3 << GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_1_POS)
#define GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_1_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_1_POS)
#define GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_1_CLEAR                                                  	(~GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_1_MASK)

/* Field IE_2 definition */
#define GGC_REG_PAD_REG0_REG__IE_2_POS                                                              	16
#define GGC_REG_PAD_REG0_REG__IE_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG0_REG__IE_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG0_REG__IE_2_POS)
#define GGC_REG_PAD_REG0_REG__IE_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG0_REG__IE_2_POS)
#define GGC_REG_PAD_REG0_REG__IE_2_CLEAR                                                            	(~GGC_REG_PAD_REG0_REG__IE_2_MASK)

/* Field PIN1_2 definition */
#define GGC_REG_PAD_REG0_REG__PIN1_2_POS                                                            	17
#define GGC_REG_PAD_REG0_REG__PIN1_2_WIDTH                                                          	1
#define GGC_REG_PAD_REG0_REG__PIN1_2_MASK                                                           	(0x1 << GGC_REG_PAD_REG0_REG__PIN1_2_POS)
#define GGC_REG_PAD_REG0_REG__PIN1_2_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG0_REG__PIN1_2_POS)
#define GGC_REG_PAD_REG0_REG__PIN1_2_CLEAR                                                          	(~GGC_REG_PAD_REG0_REG__PIN1_2_MASK)

/* Field PIN2_2 definition */
#define GGC_REG_PAD_REG0_REG__PIN2_2_POS                                                            	18
#define GGC_REG_PAD_REG0_REG__PIN2_2_WIDTH                                                          	1
#define GGC_REG_PAD_REG0_REG__PIN2_2_MASK                                                           	(0x1 << GGC_REG_PAD_REG0_REG__PIN2_2_POS)
#define GGC_REG_PAD_REG0_REG__PIN2_2_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG0_REG__PIN2_2_POS)
#define GGC_REG_PAD_REG0_REG__PIN2_2_CLEAR                                                          	(~GGC_REG_PAD_REG0_REG__PIN2_2_MASK)

/* Field PD_2 definition */
#define GGC_REG_PAD_REG0_REG__PD_2_POS                                                              	19
#define GGC_REG_PAD_REG0_REG__PD_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG0_REG__PD_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG0_REG__PD_2_POS)
#define GGC_REG_PAD_REG0_REG__PD_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG0_REG__PD_2_POS)
#define GGC_REG_PAD_REG0_REG__PD_2_CLEAR                                                            	(~GGC_REG_PAD_REG0_REG__PD_2_MASK)

/* Field PU_2 definition */
#define GGC_REG_PAD_REG0_REG__PU_2_POS                                                              	20
#define GGC_REG_PAD_REG0_REG__PU_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG0_REG__PU_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG0_REG__PU_2_POS)
#define GGC_REG_PAD_REG0_REG__PU_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG0_REG__PU_2_POS)
#define GGC_REG_PAD_REG0_REG__PU_2_CLEAR                                                            	(~GGC_REG_PAD_REG0_REG__PU_2_MASK)

/* Field SMT_2 definition */
#define GGC_REG_PAD_REG0_REG__SMT_2_POS                                                             	21
#define GGC_REG_PAD_REG0_REG__SMT_2_WIDTH                                                           	1
#define GGC_REG_PAD_REG0_REG__SMT_2_MASK                                                            	(0x1 << GGC_REG_PAD_REG0_REG__SMT_2_POS)
#define GGC_REG_PAD_REG0_REG__SMT_2_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG0_REG__SMT_2_POS)
#define GGC_REG_PAD_REG0_REG__SMT_2_CLEAR                                                           	(~GGC_REG_PAD_REG0_REG__SMT_2_MASK)

/* Field PAD_CFG_RSVD_2 definition */
#define GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_2_POS                                                    	22
#define GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_2_WIDTH                                                  	2
#define GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_2_MASK                                                   	(0x3 << GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_2_POS)
#define GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_2_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_2_POS)
#define GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_2_CLEAR                                                  	(~GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_2_MASK)

/* Field IE_3 definition */
#define GGC_REG_PAD_REG0_REG__IE_3_POS                                                              	24
#define GGC_REG_PAD_REG0_REG__IE_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG0_REG__IE_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG0_REG__IE_3_POS)
#define GGC_REG_PAD_REG0_REG__IE_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG0_REG__IE_3_POS)
#define GGC_REG_PAD_REG0_REG__IE_3_CLEAR                                                            	(~GGC_REG_PAD_REG0_REG__IE_3_MASK)

/* Field PIN1_3 definition */
#define GGC_REG_PAD_REG0_REG__PIN1_3_POS                                                            	25
#define GGC_REG_PAD_REG0_REG__PIN1_3_WIDTH                                                          	1
#define GGC_REG_PAD_REG0_REG__PIN1_3_MASK                                                           	(0x1 << GGC_REG_PAD_REG0_REG__PIN1_3_POS)
#define GGC_REG_PAD_REG0_REG__PIN1_3_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG0_REG__PIN1_3_POS)
#define GGC_REG_PAD_REG0_REG__PIN1_3_CLEAR                                                          	(~GGC_REG_PAD_REG0_REG__PIN1_3_MASK)

/* Field PIN2_3 definition */
#define GGC_REG_PAD_REG0_REG__PIN2_3_POS                                                            	26
#define GGC_REG_PAD_REG0_REG__PIN2_3_WIDTH                                                          	1
#define GGC_REG_PAD_REG0_REG__PIN2_3_MASK                                                           	(0x1 << GGC_REG_PAD_REG0_REG__PIN2_3_POS)
#define GGC_REG_PAD_REG0_REG__PIN2_3_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG0_REG__PIN2_3_POS)
#define GGC_REG_PAD_REG0_REG__PIN2_3_CLEAR                                                          	(~GGC_REG_PAD_REG0_REG__PIN2_3_MASK)

/* Field PD_3 definition */
#define GGC_REG_PAD_REG0_REG__PD_3_POS                                                              	27
#define GGC_REG_PAD_REG0_REG__PD_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG0_REG__PD_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG0_REG__PD_3_POS)
#define GGC_REG_PAD_REG0_REG__PD_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG0_REG__PD_3_POS)
#define GGC_REG_PAD_REG0_REG__PD_3_CLEAR                                                            	(~GGC_REG_PAD_REG0_REG__PD_3_MASK)

/* Field PU_3 definition */
#define GGC_REG_PAD_REG0_REG__PU_3_POS                                                              	28
#define GGC_REG_PAD_REG0_REG__PU_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG0_REG__PU_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG0_REG__PU_3_POS)
#define GGC_REG_PAD_REG0_REG__PU_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG0_REG__PU_3_POS)
#define GGC_REG_PAD_REG0_REG__PU_3_CLEAR                                                            	(~GGC_REG_PAD_REG0_REG__PU_3_MASK)

/* Field SMT_3 definition */
#define GGC_REG_PAD_REG0_REG__SMT_3_POS                                                             	29
#define GGC_REG_PAD_REG0_REG__SMT_3_WIDTH                                                           	1
#define GGC_REG_PAD_REG0_REG__SMT_3_MASK                                                            	(0x1 << GGC_REG_PAD_REG0_REG__SMT_3_POS)
#define GGC_REG_PAD_REG0_REG__SMT_3_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG0_REG__SMT_3_POS)
#define GGC_REG_PAD_REG0_REG__SMT_3_CLEAR                                                           	(~GGC_REG_PAD_REG0_REG__SMT_3_MASK)

/* Field PAD_CFG_RSVD_3 definition */
#define GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_3_POS                                                    	30
#define GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_3_WIDTH                                                  	2
#define GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_3_MASK                                                   	(0x3 << GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_3_POS)
#define GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_3_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_3_POS)
#define GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_3_CLEAR                                                  	(~GGC_REG_PAD_REG0_REG__PAD_CFG_RSVD_3_MASK)

/* Register GGC_REG_PAD_REG1_reg */
#define GGC_REG_PAD_REG1_REG_OFFSET                                                                 	0x00000014
#define GGC_REG_PAD_REG1_REG_SIZE                                                                   	0x32

/* Field IE_0 definition */
#define GGC_REG_PAD_REG1_REG__IE_0_POS                                                              	0
#define GGC_REG_PAD_REG1_REG__IE_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG1_REG__IE_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG1_REG__IE_0_POS)
#define GGC_REG_PAD_REG1_REG__IE_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG1_REG__IE_0_POS)
#define GGC_REG_PAD_REG1_REG__IE_0_CLEAR                                                            	(~GGC_REG_PAD_REG1_REG__IE_0_MASK)

/* Field PIN1_0 definition */
#define GGC_REG_PAD_REG1_REG__PIN1_0_POS                                                            	1
#define GGC_REG_PAD_REG1_REG__PIN1_0_WIDTH                                                          	1
#define GGC_REG_PAD_REG1_REG__PIN1_0_MASK                                                           	(0x1 << GGC_REG_PAD_REG1_REG__PIN1_0_POS)
#define GGC_REG_PAD_REG1_REG__PIN1_0_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG1_REG__PIN1_0_POS)
#define GGC_REG_PAD_REG1_REG__PIN1_0_CLEAR                                                          	(~GGC_REG_PAD_REG1_REG__PIN1_0_MASK)

/* Field PIN2_0 definition */
#define GGC_REG_PAD_REG1_REG__PIN2_0_POS                                                            	2
#define GGC_REG_PAD_REG1_REG__PIN2_0_WIDTH                                                          	1
#define GGC_REG_PAD_REG1_REG__PIN2_0_MASK                                                           	(0x1 << GGC_REG_PAD_REG1_REG__PIN2_0_POS)
#define GGC_REG_PAD_REG1_REG__PIN2_0_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG1_REG__PIN2_0_POS)
#define GGC_REG_PAD_REG1_REG__PIN2_0_CLEAR                                                          	(~GGC_REG_PAD_REG1_REG__PIN2_0_MASK)

/* Field PD_0 definition */
#define GGC_REG_PAD_REG1_REG__PD_0_POS                                                              	3
#define GGC_REG_PAD_REG1_REG__PD_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG1_REG__PD_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG1_REG__PD_0_POS)
#define GGC_REG_PAD_REG1_REG__PD_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG1_REG__PD_0_POS)
#define GGC_REG_PAD_REG1_REG__PD_0_CLEAR                                                            	(~GGC_REG_PAD_REG1_REG__PD_0_MASK)

/* Field PU_0 definition */
#define GGC_REG_PAD_REG1_REG__PU_0_POS                                                              	4
#define GGC_REG_PAD_REG1_REG__PU_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG1_REG__PU_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG1_REG__PU_0_POS)
#define GGC_REG_PAD_REG1_REG__PU_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG1_REG__PU_0_POS)
#define GGC_REG_PAD_REG1_REG__PU_0_CLEAR                                                            	(~GGC_REG_PAD_REG1_REG__PU_0_MASK)

/* Field SMT_0 definition */
#define GGC_REG_PAD_REG1_REG__SMT_0_POS                                                             	5
#define GGC_REG_PAD_REG1_REG__SMT_0_WIDTH                                                           	1
#define GGC_REG_PAD_REG1_REG__SMT_0_MASK                                                            	(0x1 << GGC_REG_PAD_REG1_REG__SMT_0_POS)
#define GGC_REG_PAD_REG1_REG__SMT_0_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG1_REG__SMT_0_POS)
#define GGC_REG_PAD_REG1_REG__SMT_0_CLEAR                                                           	(~GGC_REG_PAD_REG1_REG__SMT_0_MASK)

/* Field PAD_CFG_RSVD_0 definition */
#define GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_0_POS                                                    	6
#define GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_0_WIDTH                                                  	2
#define GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_0_MASK                                                   	(0x3 << GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_0_POS)
#define GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_0_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_0_POS)
#define GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_0_CLEAR                                                  	(~GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_0_MASK)

/* Field IE_1 definition */
#define GGC_REG_PAD_REG1_REG__IE_1_POS                                                              	8
#define GGC_REG_PAD_REG1_REG__IE_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG1_REG__IE_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG1_REG__IE_1_POS)
#define GGC_REG_PAD_REG1_REG__IE_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG1_REG__IE_1_POS)
#define GGC_REG_PAD_REG1_REG__IE_1_CLEAR                                                            	(~GGC_REG_PAD_REG1_REG__IE_1_MASK)

/* Field PIN1_1 definition */
#define GGC_REG_PAD_REG1_REG__PIN1_1_POS                                                            	9
#define GGC_REG_PAD_REG1_REG__PIN1_1_WIDTH                                                          	1
#define GGC_REG_PAD_REG1_REG__PIN1_1_MASK                                                           	(0x1 << GGC_REG_PAD_REG1_REG__PIN1_1_POS)
#define GGC_REG_PAD_REG1_REG__PIN1_1_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG1_REG__PIN1_1_POS)
#define GGC_REG_PAD_REG1_REG__PIN1_1_CLEAR                                                          	(~GGC_REG_PAD_REG1_REG__PIN1_1_MASK)

/* Field PIN2_1 definition */
#define GGC_REG_PAD_REG1_REG__PIN2_1_POS                                                            	10
#define GGC_REG_PAD_REG1_REG__PIN2_1_WIDTH                                                          	1
#define GGC_REG_PAD_REG1_REG__PIN2_1_MASK                                                           	(0x1 << GGC_REG_PAD_REG1_REG__PIN2_1_POS)
#define GGC_REG_PAD_REG1_REG__PIN2_1_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG1_REG__PIN2_1_POS)
#define GGC_REG_PAD_REG1_REG__PIN2_1_CLEAR                                                          	(~GGC_REG_PAD_REG1_REG__PIN2_1_MASK)

/* Field PD_1 definition */
#define GGC_REG_PAD_REG1_REG__PD_1_POS                                                              	11
#define GGC_REG_PAD_REG1_REG__PD_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG1_REG__PD_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG1_REG__PD_1_POS)
#define GGC_REG_PAD_REG1_REG__PD_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG1_REG__PD_1_POS)
#define GGC_REG_PAD_REG1_REG__PD_1_CLEAR                                                            	(~GGC_REG_PAD_REG1_REG__PD_1_MASK)

/* Field PU_1 definition */
#define GGC_REG_PAD_REG1_REG__PU_1_POS                                                              	12
#define GGC_REG_PAD_REG1_REG__PU_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG1_REG__PU_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG1_REG__PU_1_POS)
#define GGC_REG_PAD_REG1_REG__PU_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG1_REG__PU_1_POS)
#define GGC_REG_PAD_REG1_REG__PU_1_CLEAR                                                            	(~GGC_REG_PAD_REG1_REG__PU_1_MASK)

/* Field SMT_1 definition */
#define GGC_REG_PAD_REG1_REG__SMT_1_POS                                                             	13
#define GGC_REG_PAD_REG1_REG__SMT_1_WIDTH                                                           	1
#define GGC_REG_PAD_REG1_REG__SMT_1_MASK                                                            	(0x1 << GGC_REG_PAD_REG1_REG__SMT_1_POS)
#define GGC_REG_PAD_REG1_REG__SMT_1_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG1_REG__SMT_1_POS)
#define GGC_REG_PAD_REG1_REG__SMT_1_CLEAR                                                           	(~GGC_REG_PAD_REG1_REG__SMT_1_MASK)

/* Field PAD_CFG_RSVD_1 definition */
#define GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_1_POS                                                    	14
#define GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_1_WIDTH                                                  	2
#define GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_1_MASK                                                   	(0x3 << GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_1_POS)
#define GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_1_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_1_POS)
#define GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_1_CLEAR                                                  	(~GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_1_MASK)

/* Field IE_2 definition */
#define GGC_REG_PAD_REG1_REG__IE_2_POS                                                              	16
#define GGC_REG_PAD_REG1_REG__IE_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG1_REG__IE_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG1_REG__IE_2_POS)
#define GGC_REG_PAD_REG1_REG__IE_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG1_REG__IE_2_POS)
#define GGC_REG_PAD_REG1_REG__IE_2_CLEAR                                                            	(~GGC_REG_PAD_REG1_REG__IE_2_MASK)

/* Field PIN1_2 definition */
#define GGC_REG_PAD_REG1_REG__PIN1_2_POS                                                            	17
#define GGC_REG_PAD_REG1_REG__PIN1_2_WIDTH                                                          	1
#define GGC_REG_PAD_REG1_REG__PIN1_2_MASK                                                           	(0x1 << GGC_REG_PAD_REG1_REG__PIN1_2_POS)
#define GGC_REG_PAD_REG1_REG__PIN1_2_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG1_REG__PIN1_2_POS)
#define GGC_REG_PAD_REG1_REG__PIN1_2_CLEAR                                                          	(~GGC_REG_PAD_REG1_REG__PIN1_2_MASK)

/* Field PIN2_2 definition */
#define GGC_REG_PAD_REG1_REG__PIN2_2_POS                                                            	18
#define GGC_REG_PAD_REG1_REG__PIN2_2_WIDTH                                                          	1
#define GGC_REG_PAD_REG1_REG__PIN2_2_MASK                                                           	(0x1 << GGC_REG_PAD_REG1_REG__PIN2_2_POS)
#define GGC_REG_PAD_REG1_REG__PIN2_2_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG1_REG__PIN2_2_POS)
#define GGC_REG_PAD_REG1_REG__PIN2_2_CLEAR                                                          	(~GGC_REG_PAD_REG1_REG__PIN2_2_MASK)

/* Field PD_2 definition */
#define GGC_REG_PAD_REG1_REG__PD_2_POS                                                              	19
#define GGC_REG_PAD_REG1_REG__PD_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG1_REG__PD_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG1_REG__PD_2_POS)
#define GGC_REG_PAD_REG1_REG__PD_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG1_REG__PD_2_POS)
#define GGC_REG_PAD_REG1_REG__PD_2_CLEAR                                                            	(~GGC_REG_PAD_REG1_REG__PD_2_MASK)

/* Field PU_2 definition */
#define GGC_REG_PAD_REG1_REG__PU_2_POS                                                              	20
#define GGC_REG_PAD_REG1_REG__PU_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG1_REG__PU_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG1_REG__PU_2_POS)
#define GGC_REG_PAD_REG1_REG__PU_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG1_REG__PU_2_POS)
#define GGC_REG_PAD_REG1_REG__PU_2_CLEAR                                                            	(~GGC_REG_PAD_REG1_REG__PU_2_MASK)

/* Field SMT_2 definition */
#define GGC_REG_PAD_REG1_REG__SMT_2_POS                                                             	21
#define GGC_REG_PAD_REG1_REG__SMT_2_WIDTH                                                           	1
#define GGC_REG_PAD_REG1_REG__SMT_2_MASK                                                            	(0x1 << GGC_REG_PAD_REG1_REG__SMT_2_POS)
#define GGC_REG_PAD_REG1_REG__SMT_2_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG1_REG__SMT_2_POS)
#define GGC_REG_PAD_REG1_REG__SMT_2_CLEAR                                                           	(~GGC_REG_PAD_REG1_REG__SMT_2_MASK)

/* Field PAD_CFG_RSVD_2 definition */
#define GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_2_POS                                                    	22
#define GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_2_WIDTH                                                  	2
#define GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_2_MASK                                                   	(0x3 << GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_2_POS)
#define GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_2_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_2_POS)
#define GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_2_CLEAR                                                  	(~GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_2_MASK)

/* Field IE_3 definition */
#define GGC_REG_PAD_REG1_REG__IE_3_POS                                                              	24
#define GGC_REG_PAD_REG1_REG__IE_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG1_REG__IE_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG1_REG__IE_3_POS)
#define GGC_REG_PAD_REG1_REG__IE_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG1_REG__IE_3_POS)
#define GGC_REG_PAD_REG1_REG__IE_3_CLEAR                                                            	(~GGC_REG_PAD_REG1_REG__IE_3_MASK)

/* Field PIN1_3 definition */
#define GGC_REG_PAD_REG1_REG__PIN1_3_POS                                                            	25
#define GGC_REG_PAD_REG1_REG__PIN1_3_WIDTH                                                          	1
#define GGC_REG_PAD_REG1_REG__PIN1_3_MASK                                                           	(0x1 << GGC_REG_PAD_REG1_REG__PIN1_3_POS)
#define GGC_REG_PAD_REG1_REG__PIN1_3_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG1_REG__PIN1_3_POS)
#define GGC_REG_PAD_REG1_REG__PIN1_3_CLEAR                                                          	(~GGC_REG_PAD_REG1_REG__PIN1_3_MASK)

/* Field PIN2_3 definition */
#define GGC_REG_PAD_REG1_REG__PIN2_3_POS                                                            	26
#define GGC_REG_PAD_REG1_REG__PIN2_3_WIDTH                                                          	1
#define GGC_REG_PAD_REG1_REG__PIN2_3_MASK                                                           	(0x1 << GGC_REG_PAD_REG1_REG__PIN2_3_POS)
#define GGC_REG_PAD_REG1_REG__PIN2_3_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG1_REG__PIN2_3_POS)
#define GGC_REG_PAD_REG1_REG__PIN2_3_CLEAR                                                          	(~GGC_REG_PAD_REG1_REG__PIN2_3_MASK)

/* Field PD_3 definition */
#define GGC_REG_PAD_REG1_REG__PD_3_POS                                                              	27
#define GGC_REG_PAD_REG1_REG__PD_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG1_REG__PD_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG1_REG__PD_3_POS)
#define GGC_REG_PAD_REG1_REG__PD_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG1_REG__PD_3_POS)
#define GGC_REG_PAD_REG1_REG__PD_3_CLEAR                                                            	(~GGC_REG_PAD_REG1_REG__PD_3_MASK)

/* Field PU_3 definition */
#define GGC_REG_PAD_REG1_REG__PU_3_POS                                                              	28
#define GGC_REG_PAD_REG1_REG__PU_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG1_REG__PU_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG1_REG__PU_3_POS)
#define GGC_REG_PAD_REG1_REG__PU_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG1_REG__PU_3_POS)
#define GGC_REG_PAD_REG1_REG__PU_3_CLEAR                                                            	(~GGC_REG_PAD_REG1_REG__PU_3_MASK)

/* Field SMT_3 definition */
#define GGC_REG_PAD_REG1_REG__SMT_3_POS                                                             	29
#define GGC_REG_PAD_REG1_REG__SMT_3_WIDTH                                                           	1
#define GGC_REG_PAD_REG1_REG__SMT_3_MASK                                                            	(0x1 << GGC_REG_PAD_REG1_REG__SMT_3_POS)
#define GGC_REG_PAD_REG1_REG__SMT_3_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG1_REG__SMT_3_POS)
#define GGC_REG_PAD_REG1_REG__SMT_3_CLEAR                                                           	(~GGC_REG_PAD_REG1_REG__SMT_3_MASK)

/* Field PAD_CFG_RSVD_3 definition */
#define GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_3_POS                                                    	30
#define GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_3_WIDTH                                                  	2
#define GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_3_MASK                                                   	(0x3 << GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_3_POS)
#define GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_3_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_3_POS)
#define GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_3_CLEAR                                                  	(~GGC_REG_PAD_REG1_REG__PAD_CFG_RSVD_3_MASK)

/* Register GGC_REG_PAD_REG2_reg */
#define GGC_REG_PAD_REG2_REG_OFFSET                                                                 	0x00000018
#define GGC_REG_PAD_REG2_REG_SIZE                                                                   	0x32

/* Field IE_0 definition */
#define GGC_REG_PAD_REG2_REG__IE_0_POS                                                              	0
#define GGC_REG_PAD_REG2_REG__IE_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG2_REG__IE_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG2_REG__IE_0_POS)
#define GGC_REG_PAD_REG2_REG__IE_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG2_REG__IE_0_POS)
#define GGC_REG_PAD_REG2_REG__IE_0_CLEAR                                                            	(~GGC_REG_PAD_REG2_REG__IE_0_MASK)

/* Field PIN1_0 definition */
#define GGC_REG_PAD_REG2_REG__PIN1_0_POS                                                            	1
#define GGC_REG_PAD_REG2_REG__PIN1_0_WIDTH                                                          	1
#define GGC_REG_PAD_REG2_REG__PIN1_0_MASK                                                           	(0x1 << GGC_REG_PAD_REG2_REG__PIN1_0_POS)
#define GGC_REG_PAD_REG2_REG__PIN1_0_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG2_REG__PIN1_0_POS)
#define GGC_REG_PAD_REG2_REG__PIN1_0_CLEAR                                                          	(~GGC_REG_PAD_REG2_REG__PIN1_0_MASK)

/* Field PIN2_0 definition */
#define GGC_REG_PAD_REG2_REG__PIN2_0_POS                                                            	2
#define GGC_REG_PAD_REG2_REG__PIN2_0_WIDTH                                                          	1
#define GGC_REG_PAD_REG2_REG__PIN2_0_MASK                                                           	(0x1 << GGC_REG_PAD_REG2_REG__PIN2_0_POS)
#define GGC_REG_PAD_REG2_REG__PIN2_0_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG2_REG__PIN2_0_POS)
#define GGC_REG_PAD_REG2_REG__PIN2_0_CLEAR                                                          	(~GGC_REG_PAD_REG2_REG__PIN2_0_MASK)

/* Field PD_0 definition */
#define GGC_REG_PAD_REG2_REG__PD_0_POS                                                              	3
#define GGC_REG_PAD_REG2_REG__PD_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG2_REG__PD_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG2_REG__PD_0_POS)
#define GGC_REG_PAD_REG2_REG__PD_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG2_REG__PD_0_POS)
#define GGC_REG_PAD_REG2_REG__PD_0_CLEAR                                                            	(~GGC_REG_PAD_REG2_REG__PD_0_MASK)

/* Field PU_0 definition */
#define GGC_REG_PAD_REG2_REG__PU_0_POS                                                              	4
#define GGC_REG_PAD_REG2_REG__PU_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG2_REG__PU_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG2_REG__PU_0_POS)
#define GGC_REG_PAD_REG2_REG__PU_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG2_REG__PU_0_POS)
#define GGC_REG_PAD_REG2_REG__PU_0_CLEAR                                                            	(~GGC_REG_PAD_REG2_REG__PU_0_MASK)

/* Field SMT_0 definition */
#define GGC_REG_PAD_REG2_REG__SMT_0_POS                                                             	5
#define GGC_REG_PAD_REG2_REG__SMT_0_WIDTH                                                           	1
#define GGC_REG_PAD_REG2_REG__SMT_0_MASK                                                            	(0x1 << GGC_REG_PAD_REG2_REG__SMT_0_POS)
#define GGC_REG_PAD_REG2_REG__SMT_0_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG2_REG__SMT_0_POS)
#define GGC_REG_PAD_REG2_REG__SMT_0_CLEAR                                                           	(~GGC_REG_PAD_REG2_REG__SMT_0_MASK)

/* Field PAD_CFG_RSVD_0 definition */
#define GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_0_POS                                                    	6
#define GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_0_WIDTH                                                  	2
#define GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_0_MASK                                                   	(0x3 << GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_0_POS)
#define GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_0_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_0_POS)
#define GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_0_CLEAR                                                  	(~GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_0_MASK)

/* Field IE_1 definition */
#define GGC_REG_PAD_REG2_REG__IE_1_POS                                                              	8
#define GGC_REG_PAD_REG2_REG__IE_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG2_REG__IE_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG2_REG__IE_1_POS)
#define GGC_REG_PAD_REG2_REG__IE_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG2_REG__IE_1_POS)
#define GGC_REG_PAD_REG2_REG__IE_1_CLEAR                                                            	(~GGC_REG_PAD_REG2_REG__IE_1_MASK)

/* Field PIN1_1 definition */
#define GGC_REG_PAD_REG2_REG__PIN1_1_POS                                                            	9
#define GGC_REG_PAD_REG2_REG__PIN1_1_WIDTH                                                          	1
#define GGC_REG_PAD_REG2_REG__PIN1_1_MASK                                                           	(0x1 << GGC_REG_PAD_REG2_REG__PIN1_1_POS)
#define GGC_REG_PAD_REG2_REG__PIN1_1_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG2_REG__PIN1_1_POS)
#define GGC_REG_PAD_REG2_REG__PIN1_1_CLEAR                                                          	(~GGC_REG_PAD_REG2_REG__PIN1_1_MASK)

/* Field PIN2_1 definition */
#define GGC_REG_PAD_REG2_REG__PIN2_1_POS                                                            	10
#define GGC_REG_PAD_REG2_REG__PIN2_1_WIDTH                                                          	1
#define GGC_REG_PAD_REG2_REG__PIN2_1_MASK                                                           	(0x1 << GGC_REG_PAD_REG2_REG__PIN2_1_POS)
#define GGC_REG_PAD_REG2_REG__PIN2_1_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG2_REG__PIN2_1_POS)
#define GGC_REG_PAD_REG2_REG__PIN2_1_CLEAR                                                          	(~GGC_REG_PAD_REG2_REG__PIN2_1_MASK)

/* Field PD_1 definition */
#define GGC_REG_PAD_REG2_REG__PD_1_POS                                                              	11
#define GGC_REG_PAD_REG2_REG__PD_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG2_REG__PD_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG2_REG__PD_1_POS)
#define GGC_REG_PAD_REG2_REG__PD_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG2_REG__PD_1_POS)
#define GGC_REG_PAD_REG2_REG__PD_1_CLEAR                                                            	(~GGC_REG_PAD_REG2_REG__PD_1_MASK)

/* Field PU_1 definition */
#define GGC_REG_PAD_REG2_REG__PU_1_POS                                                              	12
#define GGC_REG_PAD_REG2_REG__PU_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG2_REG__PU_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG2_REG__PU_1_POS)
#define GGC_REG_PAD_REG2_REG__PU_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG2_REG__PU_1_POS)
#define GGC_REG_PAD_REG2_REG__PU_1_CLEAR                                                            	(~GGC_REG_PAD_REG2_REG__PU_1_MASK)

/* Field SMT_1 definition */
#define GGC_REG_PAD_REG2_REG__SMT_1_POS                                                             	13
#define GGC_REG_PAD_REG2_REG__SMT_1_WIDTH                                                           	1
#define GGC_REG_PAD_REG2_REG__SMT_1_MASK                                                            	(0x1 << GGC_REG_PAD_REG2_REG__SMT_1_POS)
#define GGC_REG_PAD_REG2_REG__SMT_1_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG2_REG__SMT_1_POS)
#define GGC_REG_PAD_REG2_REG__SMT_1_CLEAR                                                           	(~GGC_REG_PAD_REG2_REG__SMT_1_MASK)

/* Field PAD_CFG_RSVD_1 definition */
#define GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_1_POS                                                    	14
#define GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_1_WIDTH                                                  	2
#define GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_1_MASK                                                   	(0x3 << GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_1_POS)
#define GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_1_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_1_POS)
#define GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_1_CLEAR                                                  	(~GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_1_MASK)

/* Field IE_2 definition */
#define GGC_REG_PAD_REG2_REG__IE_2_POS                                                              	16
#define GGC_REG_PAD_REG2_REG__IE_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG2_REG__IE_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG2_REG__IE_2_POS)
#define GGC_REG_PAD_REG2_REG__IE_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG2_REG__IE_2_POS)
#define GGC_REG_PAD_REG2_REG__IE_2_CLEAR                                                            	(~GGC_REG_PAD_REG2_REG__IE_2_MASK)

/* Field PIN1_2 definition */
#define GGC_REG_PAD_REG2_REG__PIN1_2_POS                                                            	17
#define GGC_REG_PAD_REG2_REG__PIN1_2_WIDTH                                                          	1
#define GGC_REG_PAD_REG2_REG__PIN1_2_MASK                                                           	(0x1 << GGC_REG_PAD_REG2_REG__PIN1_2_POS)
#define GGC_REG_PAD_REG2_REG__PIN1_2_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG2_REG__PIN1_2_POS)
#define GGC_REG_PAD_REG2_REG__PIN1_2_CLEAR                                                          	(~GGC_REG_PAD_REG2_REG__PIN1_2_MASK)

/* Field PIN2_2 definition */
#define GGC_REG_PAD_REG2_REG__PIN2_2_POS                                                            	18
#define GGC_REG_PAD_REG2_REG__PIN2_2_WIDTH                                                          	1
#define GGC_REG_PAD_REG2_REG__PIN2_2_MASK                                                           	(0x1 << GGC_REG_PAD_REG2_REG__PIN2_2_POS)
#define GGC_REG_PAD_REG2_REG__PIN2_2_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG2_REG__PIN2_2_POS)
#define GGC_REG_PAD_REG2_REG__PIN2_2_CLEAR                                                          	(~GGC_REG_PAD_REG2_REG__PIN2_2_MASK)

/* Field PD_2 definition */
#define GGC_REG_PAD_REG2_REG__PD_2_POS                                                              	19
#define GGC_REG_PAD_REG2_REG__PD_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG2_REG__PD_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG2_REG__PD_2_POS)
#define GGC_REG_PAD_REG2_REG__PD_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG2_REG__PD_2_POS)
#define GGC_REG_PAD_REG2_REG__PD_2_CLEAR                                                            	(~GGC_REG_PAD_REG2_REG__PD_2_MASK)

/* Field PU_2 definition */
#define GGC_REG_PAD_REG2_REG__PU_2_POS                                                              	20
#define GGC_REG_PAD_REG2_REG__PU_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG2_REG__PU_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG2_REG__PU_2_POS)
#define GGC_REG_PAD_REG2_REG__PU_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG2_REG__PU_2_POS)
#define GGC_REG_PAD_REG2_REG__PU_2_CLEAR                                                            	(~GGC_REG_PAD_REG2_REG__PU_2_MASK)

/* Field SMT_2 definition */
#define GGC_REG_PAD_REG2_REG__SMT_2_POS                                                             	21
#define GGC_REG_PAD_REG2_REG__SMT_2_WIDTH                                                           	1
#define GGC_REG_PAD_REG2_REG__SMT_2_MASK                                                            	(0x1 << GGC_REG_PAD_REG2_REG__SMT_2_POS)
#define GGC_REG_PAD_REG2_REG__SMT_2_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG2_REG__SMT_2_POS)
#define GGC_REG_PAD_REG2_REG__SMT_2_CLEAR                                                           	(~GGC_REG_PAD_REG2_REG__SMT_2_MASK)

/* Field PAD_CFG_RSVD_2 definition */
#define GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_2_POS                                                    	22
#define GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_2_WIDTH                                                  	2
#define GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_2_MASK                                                   	(0x3 << GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_2_POS)
#define GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_2_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_2_POS)
#define GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_2_CLEAR                                                  	(~GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_2_MASK)

/* Field IE_3 definition */
#define GGC_REG_PAD_REG2_REG__IE_3_POS                                                              	24
#define GGC_REG_PAD_REG2_REG__IE_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG2_REG__IE_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG2_REG__IE_3_POS)
#define GGC_REG_PAD_REG2_REG__IE_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG2_REG__IE_3_POS)
#define GGC_REG_PAD_REG2_REG__IE_3_CLEAR                                                            	(~GGC_REG_PAD_REG2_REG__IE_3_MASK)

/* Field PIN1_3 definition */
#define GGC_REG_PAD_REG2_REG__PIN1_3_POS                                                            	25
#define GGC_REG_PAD_REG2_REG__PIN1_3_WIDTH                                                          	1
#define GGC_REG_PAD_REG2_REG__PIN1_3_MASK                                                           	(0x1 << GGC_REG_PAD_REG2_REG__PIN1_3_POS)
#define GGC_REG_PAD_REG2_REG__PIN1_3_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG2_REG__PIN1_3_POS)
#define GGC_REG_PAD_REG2_REG__PIN1_3_CLEAR                                                          	(~GGC_REG_PAD_REG2_REG__PIN1_3_MASK)

/* Field PIN2_3 definition */
#define GGC_REG_PAD_REG2_REG__PIN2_3_POS                                                            	26
#define GGC_REG_PAD_REG2_REG__PIN2_3_WIDTH                                                          	1
#define GGC_REG_PAD_REG2_REG__PIN2_3_MASK                                                           	(0x1 << GGC_REG_PAD_REG2_REG__PIN2_3_POS)
#define GGC_REG_PAD_REG2_REG__PIN2_3_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG2_REG__PIN2_3_POS)
#define GGC_REG_PAD_REG2_REG__PIN2_3_CLEAR                                                          	(~GGC_REG_PAD_REG2_REG__PIN2_3_MASK)

/* Field PD_3 definition */
#define GGC_REG_PAD_REG2_REG__PD_3_POS                                                              	27
#define GGC_REG_PAD_REG2_REG__PD_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG2_REG__PD_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG2_REG__PD_3_POS)
#define GGC_REG_PAD_REG2_REG__PD_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG2_REG__PD_3_POS)
#define GGC_REG_PAD_REG2_REG__PD_3_CLEAR                                                            	(~GGC_REG_PAD_REG2_REG__PD_3_MASK)

/* Field PU_3 definition */
#define GGC_REG_PAD_REG2_REG__PU_3_POS                                                              	28
#define GGC_REG_PAD_REG2_REG__PU_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG2_REG__PU_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG2_REG__PU_3_POS)
#define GGC_REG_PAD_REG2_REG__PU_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG2_REG__PU_3_POS)
#define GGC_REG_PAD_REG2_REG__PU_3_CLEAR                                                            	(~GGC_REG_PAD_REG2_REG__PU_3_MASK)

/* Field SMT_3 definition */
#define GGC_REG_PAD_REG2_REG__SMT_3_POS                                                             	29
#define GGC_REG_PAD_REG2_REG__SMT_3_WIDTH                                                           	1
#define GGC_REG_PAD_REG2_REG__SMT_3_MASK                                                            	(0x1 << GGC_REG_PAD_REG2_REG__SMT_3_POS)
#define GGC_REG_PAD_REG2_REG__SMT_3_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG2_REG__SMT_3_POS)
#define GGC_REG_PAD_REG2_REG__SMT_3_CLEAR                                                           	(~GGC_REG_PAD_REG2_REG__SMT_3_MASK)

/* Field PAD_CFG_RSVD_3 definition */
#define GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_3_POS                                                    	30
#define GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_3_WIDTH                                                  	2
#define GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_3_MASK                                                   	(0x3 << GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_3_POS)
#define GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_3_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_3_POS)
#define GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_3_CLEAR                                                  	(~GGC_REG_PAD_REG2_REG__PAD_CFG_RSVD_3_MASK)

/* Register GGC_REG_PAD_REG3_reg */
#define GGC_REG_PAD_REG3_REG_OFFSET                                                                 	0x0000001C
#define GGC_REG_PAD_REG3_REG_SIZE                                                                   	0x32

/* Field IE_0 definition */
#define GGC_REG_PAD_REG3_REG__IE_0_POS                                                              	0
#define GGC_REG_PAD_REG3_REG__IE_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG3_REG__IE_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG3_REG__IE_0_POS)
#define GGC_REG_PAD_REG3_REG__IE_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG3_REG__IE_0_POS)
#define GGC_REG_PAD_REG3_REG__IE_0_CLEAR                                                            	(~GGC_REG_PAD_REG3_REG__IE_0_MASK)

/* Field PIN1_0 definition */
#define GGC_REG_PAD_REG3_REG__PIN1_0_POS                                                            	1
#define GGC_REG_PAD_REG3_REG__PIN1_0_WIDTH                                                          	1
#define GGC_REG_PAD_REG3_REG__PIN1_0_MASK                                                           	(0x1 << GGC_REG_PAD_REG3_REG__PIN1_0_POS)
#define GGC_REG_PAD_REG3_REG__PIN1_0_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG3_REG__PIN1_0_POS)
#define GGC_REG_PAD_REG3_REG__PIN1_0_CLEAR                                                          	(~GGC_REG_PAD_REG3_REG__PIN1_0_MASK)

/* Field PIN2_0 definition */
#define GGC_REG_PAD_REG3_REG__PIN2_0_POS                                                            	2
#define GGC_REG_PAD_REG3_REG__PIN2_0_WIDTH                                                          	1
#define GGC_REG_PAD_REG3_REG__PIN2_0_MASK                                                           	(0x1 << GGC_REG_PAD_REG3_REG__PIN2_0_POS)
#define GGC_REG_PAD_REG3_REG__PIN2_0_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG3_REG__PIN2_0_POS)
#define GGC_REG_PAD_REG3_REG__PIN2_0_CLEAR                                                          	(~GGC_REG_PAD_REG3_REG__PIN2_0_MASK)

/* Field PD_0 definition */
#define GGC_REG_PAD_REG3_REG__PD_0_POS                                                              	3
#define GGC_REG_PAD_REG3_REG__PD_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG3_REG__PD_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG3_REG__PD_0_POS)
#define GGC_REG_PAD_REG3_REG__PD_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG3_REG__PD_0_POS)
#define GGC_REG_PAD_REG3_REG__PD_0_CLEAR                                                            	(~GGC_REG_PAD_REG3_REG__PD_0_MASK)

/* Field PU_0 definition */
#define GGC_REG_PAD_REG3_REG__PU_0_POS                                                              	4
#define GGC_REG_PAD_REG3_REG__PU_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG3_REG__PU_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG3_REG__PU_0_POS)
#define GGC_REG_PAD_REG3_REG__PU_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG3_REG__PU_0_POS)
#define GGC_REG_PAD_REG3_REG__PU_0_CLEAR                                                            	(~GGC_REG_PAD_REG3_REG__PU_0_MASK)

/* Field SMT_0 definition */
#define GGC_REG_PAD_REG3_REG__SMT_0_POS                                                             	5
#define GGC_REG_PAD_REG3_REG__SMT_0_WIDTH                                                           	1
#define GGC_REG_PAD_REG3_REG__SMT_0_MASK                                                            	(0x1 << GGC_REG_PAD_REG3_REG__SMT_0_POS)
#define GGC_REG_PAD_REG3_REG__SMT_0_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG3_REG__SMT_0_POS)
#define GGC_REG_PAD_REG3_REG__SMT_0_CLEAR                                                           	(~GGC_REG_PAD_REG3_REG__SMT_0_MASK)

/* Field PAD_CFG_RSVD_0 definition */
#define GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_0_POS                                                    	6
#define GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_0_WIDTH                                                  	2
#define GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_0_MASK                                                   	(0x3 << GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_0_POS)
#define GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_0_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_0_POS)
#define GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_0_CLEAR                                                  	(~GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_0_MASK)

/* Field IE_1 definition */
#define GGC_REG_PAD_REG3_REG__IE_1_POS                                                              	8
#define GGC_REG_PAD_REG3_REG__IE_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG3_REG__IE_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG3_REG__IE_1_POS)
#define GGC_REG_PAD_REG3_REG__IE_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG3_REG__IE_1_POS)
#define GGC_REG_PAD_REG3_REG__IE_1_CLEAR                                                            	(~GGC_REG_PAD_REG3_REG__IE_1_MASK)

/* Field PIN1_1 definition */
#define GGC_REG_PAD_REG3_REG__PIN1_1_POS                                                            	9
#define GGC_REG_PAD_REG3_REG__PIN1_1_WIDTH                                                          	1
#define GGC_REG_PAD_REG3_REG__PIN1_1_MASK                                                           	(0x1 << GGC_REG_PAD_REG3_REG__PIN1_1_POS)
#define GGC_REG_PAD_REG3_REG__PIN1_1_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG3_REG__PIN1_1_POS)
#define GGC_REG_PAD_REG3_REG__PIN1_1_CLEAR                                                          	(~GGC_REG_PAD_REG3_REG__PIN1_1_MASK)

/* Field PIN2_1 definition */
#define GGC_REG_PAD_REG3_REG__PIN2_1_POS                                                            	10
#define GGC_REG_PAD_REG3_REG__PIN2_1_WIDTH                                                          	1
#define GGC_REG_PAD_REG3_REG__PIN2_1_MASK                                                           	(0x1 << GGC_REG_PAD_REG3_REG__PIN2_1_POS)
#define GGC_REG_PAD_REG3_REG__PIN2_1_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG3_REG__PIN2_1_POS)
#define GGC_REG_PAD_REG3_REG__PIN2_1_CLEAR                                                          	(~GGC_REG_PAD_REG3_REG__PIN2_1_MASK)

/* Field PD_1 definition */
#define GGC_REG_PAD_REG3_REG__PD_1_POS                                                              	11
#define GGC_REG_PAD_REG3_REG__PD_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG3_REG__PD_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG3_REG__PD_1_POS)
#define GGC_REG_PAD_REG3_REG__PD_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG3_REG__PD_1_POS)
#define GGC_REG_PAD_REG3_REG__PD_1_CLEAR                                                            	(~GGC_REG_PAD_REG3_REG__PD_1_MASK)

/* Field PU_1 definition */
#define GGC_REG_PAD_REG3_REG__PU_1_POS                                                              	12
#define GGC_REG_PAD_REG3_REG__PU_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG3_REG__PU_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG3_REG__PU_1_POS)
#define GGC_REG_PAD_REG3_REG__PU_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG3_REG__PU_1_POS)
#define GGC_REG_PAD_REG3_REG__PU_1_CLEAR                                                            	(~GGC_REG_PAD_REG3_REG__PU_1_MASK)

/* Field SMT_1 definition */
#define GGC_REG_PAD_REG3_REG__SMT_1_POS                                                             	13
#define GGC_REG_PAD_REG3_REG__SMT_1_WIDTH                                                           	1
#define GGC_REG_PAD_REG3_REG__SMT_1_MASK                                                            	(0x1 << GGC_REG_PAD_REG3_REG__SMT_1_POS)
#define GGC_REG_PAD_REG3_REG__SMT_1_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG3_REG__SMT_1_POS)
#define GGC_REG_PAD_REG3_REG__SMT_1_CLEAR                                                           	(~GGC_REG_PAD_REG3_REG__SMT_1_MASK)

/* Field PAD_CFG_RSVD_1 definition */
#define GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_1_POS                                                    	14
#define GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_1_WIDTH                                                  	2
#define GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_1_MASK                                                   	(0x3 << GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_1_POS)
#define GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_1_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_1_POS)
#define GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_1_CLEAR                                                  	(~GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_1_MASK)

/* Field IE_2 definition */
#define GGC_REG_PAD_REG3_REG__IE_2_POS                                                              	16
#define GGC_REG_PAD_REG3_REG__IE_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG3_REG__IE_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG3_REG__IE_2_POS)
#define GGC_REG_PAD_REG3_REG__IE_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG3_REG__IE_2_POS)
#define GGC_REG_PAD_REG3_REG__IE_2_CLEAR                                                            	(~GGC_REG_PAD_REG3_REG__IE_2_MASK)

/* Field PIN1_2 definition */
#define GGC_REG_PAD_REG3_REG__PIN1_2_POS                                                            	17
#define GGC_REG_PAD_REG3_REG__PIN1_2_WIDTH                                                          	1
#define GGC_REG_PAD_REG3_REG__PIN1_2_MASK                                                           	(0x1 << GGC_REG_PAD_REG3_REG__PIN1_2_POS)
#define GGC_REG_PAD_REG3_REG__PIN1_2_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG3_REG__PIN1_2_POS)
#define GGC_REG_PAD_REG3_REG__PIN1_2_CLEAR                                                          	(~GGC_REG_PAD_REG3_REG__PIN1_2_MASK)

/* Field PIN2_2 definition */
#define GGC_REG_PAD_REG3_REG__PIN2_2_POS                                                            	18
#define GGC_REG_PAD_REG3_REG__PIN2_2_WIDTH                                                          	1
#define GGC_REG_PAD_REG3_REG__PIN2_2_MASK                                                           	(0x1 << GGC_REG_PAD_REG3_REG__PIN2_2_POS)
#define GGC_REG_PAD_REG3_REG__PIN2_2_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG3_REG__PIN2_2_POS)
#define GGC_REG_PAD_REG3_REG__PIN2_2_CLEAR                                                          	(~GGC_REG_PAD_REG3_REG__PIN2_2_MASK)

/* Field PD_2 definition */
#define GGC_REG_PAD_REG3_REG__PD_2_POS                                                              	19
#define GGC_REG_PAD_REG3_REG__PD_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG3_REG__PD_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG3_REG__PD_2_POS)
#define GGC_REG_PAD_REG3_REG__PD_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG3_REG__PD_2_POS)
#define GGC_REG_PAD_REG3_REG__PD_2_CLEAR                                                            	(~GGC_REG_PAD_REG3_REG__PD_2_MASK)

/* Field PU_2 definition */
#define GGC_REG_PAD_REG3_REG__PU_2_POS                                                              	20
#define GGC_REG_PAD_REG3_REG__PU_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG3_REG__PU_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG3_REG__PU_2_POS)
#define GGC_REG_PAD_REG3_REG__PU_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG3_REG__PU_2_POS)
#define GGC_REG_PAD_REG3_REG__PU_2_CLEAR                                                            	(~GGC_REG_PAD_REG3_REG__PU_2_MASK)

/* Field SMT_2 definition */
#define GGC_REG_PAD_REG3_REG__SMT_2_POS                                                             	21
#define GGC_REG_PAD_REG3_REG__SMT_2_WIDTH                                                           	1
#define GGC_REG_PAD_REG3_REG__SMT_2_MASK                                                            	(0x1 << GGC_REG_PAD_REG3_REG__SMT_2_POS)
#define GGC_REG_PAD_REG3_REG__SMT_2_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG3_REG__SMT_2_POS)
#define GGC_REG_PAD_REG3_REG__SMT_2_CLEAR                                                           	(~GGC_REG_PAD_REG3_REG__SMT_2_MASK)

/* Field PAD_CFG_RSVD_2 definition */
#define GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_2_POS                                                    	22
#define GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_2_WIDTH                                                  	2
#define GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_2_MASK                                                   	(0x3 << GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_2_POS)
#define GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_2_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_2_POS)
#define GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_2_CLEAR                                                  	(~GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_2_MASK)

/* Field IE_3 definition */
#define GGC_REG_PAD_REG3_REG__IE_3_POS                                                              	24
#define GGC_REG_PAD_REG3_REG__IE_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG3_REG__IE_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG3_REG__IE_3_POS)
#define GGC_REG_PAD_REG3_REG__IE_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG3_REG__IE_3_POS)
#define GGC_REG_PAD_REG3_REG__IE_3_CLEAR                                                            	(~GGC_REG_PAD_REG3_REG__IE_3_MASK)

/* Field PIN1_3 definition */
#define GGC_REG_PAD_REG3_REG__PIN1_3_POS                                                            	25
#define GGC_REG_PAD_REG3_REG__PIN1_3_WIDTH                                                          	1
#define GGC_REG_PAD_REG3_REG__PIN1_3_MASK                                                           	(0x1 << GGC_REG_PAD_REG3_REG__PIN1_3_POS)
#define GGC_REG_PAD_REG3_REG__PIN1_3_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG3_REG__PIN1_3_POS)
#define GGC_REG_PAD_REG3_REG__PIN1_3_CLEAR                                                          	(~GGC_REG_PAD_REG3_REG__PIN1_3_MASK)

/* Field PIN2_3 definition */
#define GGC_REG_PAD_REG3_REG__PIN2_3_POS                                                            	26
#define GGC_REG_PAD_REG3_REG__PIN2_3_WIDTH                                                          	1
#define GGC_REG_PAD_REG3_REG__PIN2_3_MASK                                                           	(0x1 << GGC_REG_PAD_REG3_REG__PIN2_3_POS)
#define GGC_REG_PAD_REG3_REG__PIN2_3_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG3_REG__PIN2_3_POS)
#define GGC_REG_PAD_REG3_REG__PIN2_3_CLEAR                                                          	(~GGC_REG_PAD_REG3_REG__PIN2_3_MASK)

/* Field PD_3 definition */
#define GGC_REG_PAD_REG3_REG__PD_3_POS                                                              	27
#define GGC_REG_PAD_REG3_REG__PD_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG3_REG__PD_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG3_REG__PD_3_POS)
#define GGC_REG_PAD_REG3_REG__PD_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG3_REG__PD_3_POS)
#define GGC_REG_PAD_REG3_REG__PD_3_CLEAR                                                            	(~GGC_REG_PAD_REG3_REG__PD_3_MASK)

/* Field PU_3 definition */
#define GGC_REG_PAD_REG3_REG__PU_3_POS                                                              	28
#define GGC_REG_PAD_REG3_REG__PU_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG3_REG__PU_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG3_REG__PU_3_POS)
#define GGC_REG_PAD_REG3_REG__PU_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG3_REG__PU_3_POS)
#define GGC_REG_PAD_REG3_REG__PU_3_CLEAR                                                            	(~GGC_REG_PAD_REG3_REG__PU_3_MASK)

/* Field SMT_3 definition */
#define GGC_REG_PAD_REG3_REG__SMT_3_POS                                                             	29
#define GGC_REG_PAD_REG3_REG__SMT_3_WIDTH                                                           	1
#define GGC_REG_PAD_REG3_REG__SMT_3_MASK                                                            	(0x1 << GGC_REG_PAD_REG3_REG__SMT_3_POS)
#define GGC_REG_PAD_REG3_REG__SMT_3_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG3_REG__SMT_3_POS)
#define GGC_REG_PAD_REG3_REG__SMT_3_CLEAR                                                           	(~GGC_REG_PAD_REG3_REG__SMT_3_MASK)

/* Field PAD_CFG_RSVD_3 definition */
#define GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_3_POS                                                    	30
#define GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_3_WIDTH                                                  	2
#define GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_3_MASK                                                   	(0x3 << GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_3_POS)
#define GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_3_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_3_POS)
#define GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_3_CLEAR                                                  	(~GGC_REG_PAD_REG3_REG__PAD_CFG_RSVD_3_MASK)

/* Register GGC_REG_PAD_REG4_reg */
#define GGC_REG_PAD_REG4_REG_OFFSET                                                                 	0x00000020
#define GGC_REG_PAD_REG4_REG_SIZE                                                                   	0x32

/* Field IE_0 definition */
#define GGC_REG_PAD_REG4_REG__IE_0_POS                                                              	0
#define GGC_REG_PAD_REG4_REG__IE_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG4_REG__IE_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG4_REG__IE_0_POS)
#define GGC_REG_PAD_REG4_REG__IE_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG4_REG__IE_0_POS)
#define GGC_REG_PAD_REG4_REG__IE_0_CLEAR                                                            	(~GGC_REG_PAD_REG4_REG__IE_0_MASK)

/* Field PIN1_0 definition */
#define GGC_REG_PAD_REG4_REG__PIN1_0_POS                                                            	1
#define GGC_REG_PAD_REG4_REG__PIN1_0_WIDTH                                                          	1
#define GGC_REG_PAD_REG4_REG__PIN1_0_MASK                                                           	(0x1 << GGC_REG_PAD_REG4_REG__PIN1_0_POS)
#define GGC_REG_PAD_REG4_REG__PIN1_0_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG4_REG__PIN1_0_POS)
#define GGC_REG_PAD_REG4_REG__PIN1_0_CLEAR                                                          	(~GGC_REG_PAD_REG4_REG__PIN1_0_MASK)

/* Field PIN2_0 definition */
#define GGC_REG_PAD_REG4_REG__PIN2_0_POS                                                            	2
#define GGC_REG_PAD_REG4_REG__PIN2_0_WIDTH                                                          	1
#define GGC_REG_PAD_REG4_REG__PIN2_0_MASK                                                           	(0x1 << GGC_REG_PAD_REG4_REG__PIN2_0_POS)
#define GGC_REG_PAD_REG4_REG__PIN2_0_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG4_REG__PIN2_0_POS)
#define GGC_REG_PAD_REG4_REG__PIN2_0_CLEAR                                                          	(~GGC_REG_PAD_REG4_REG__PIN2_0_MASK)

/* Field PD_0 definition */
#define GGC_REG_PAD_REG4_REG__PD_0_POS                                                              	3
#define GGC_REG_PAD_REG4_REG__PD_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG4_REG__PD_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG4_REG__PD_0_POS)
#define GGC_REG_PAD_REG4_REG__PD_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG4_REG__PD_0_POS)
#define GGC_REG_PAD_REG4_REG__PD_0_CLEAR                                                            	(~GGC_REG_PAD_REG4_REG__PD_0_MASK)

/* Field PU_0 definition */
#define GGC_REG_PAD_REG4_REG__PU_0_POS                                                              	4
#define GGC_REG_PAD_REG4_REG__PU_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG4_REG__PU_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG4_REG__PU_0_POS)
#define GGC_REG_PAD_REG4_REG__PU_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG4_REG__PU_0_POS)
#define GGC_REG_PAD_REG4_REG__PU_0_CLEAR                                                            	(~GGC_REG_PAD_REG4_REG__PU_0_MASK)

/* Field SMT_0 definition */
#define GGC_REG_PAD_REG4_REG__SMT_0_POS                                                             	5
#define GGC_REG_PAD_REG4_REG__SMT_0_WIDTH                                                           	1
#define GGC_REG_PAD_REG4_REG__SMT_0_MASK                                                            	(0x1 << GGC_REG_PAD_REG4_REG__SMT_0_POS)
#define GGC_REG_PAD_REG4_REG__SMT_0_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG4_REG__SMT_0_POS)
#define GGC_REG_PAD_REG4_REG__SMT_0_CLEAR                                                           	(~GGC_REG_PAD_REG4_REG__SMT_0_MASK)

/* Field PAD_CFG_RSVD_0 definition */
#define GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_0_POS                                                    	6
#define GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_0_WIDTH                                                  	2
#define GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_0_MASK                                                   	(0x3 << GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_0_POS)
#define GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_0_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_0_POS)
#define GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_0_CLEAR                                                  	(~GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_0_MASK)

/* Field IE_1 definition */
#define GGC_REG_PAD_REG4_REG__IE_1_POS                                                              	8
#define GGC_REG_PAD_REG4_REG__IE_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG4_REG__IE_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG4_REG__IE_1_POS)
#define GGC_REG_PAD_REG4_REG__IE_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG4_REG__IE_1_POS)
#define GGC_REG_PAD_REG4_REG__IE_1_CLEAR                                                            	(~GGC_REG_PAD_REG4_REG__IE_1_MASK)

/* Field PIN1_1 definition */
#define GGC_REG_PAD_REG4_REG__PIN1_1_POS                                                            	9
#define GGC_REG_PAD_REG4_REG__PIN1_1_WIDTH                                                          	1
#define GGC_REG_PAD_REG4_REG__PIN1_1_MASK                                                           	(0x1 << GGC_REG_PAD_REG4_REG__PIN1_1_POS)
#define GGC_REG_PAD_REG4_REG__PIN1_1_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG4_REG__PIN1_1_POS)
#define GGC_REG_PAD_REG4_REG__PIN1_1_CLEAR                                                          	(~GGC_REG_PAD_REG4_REG__PIN1_1_MASK)

/* Field PIN2_1 definition */
#define GGC_REG_PAD_REG4_REG__PIN2_1_POS                                                            	10
#define GGC_REG_PAD_REG4_REG__PIN2_1_WIDTH                                                          	1
#define GGC_REG_PAD_REG4_REG__PIN2_1_MASK                                                           	(0x1 << GGC_REG_PAD_REG4_REG__PIN2_1_POS)
#define GGC_REG_PAD_REG4_REG__PIN2_1_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG4_REG__PIN2_1_POS)
#define GGC_REG_PAD_REG4_REG__PIN2_1_CLEAR                                                          	(~GGC_REG_PAD_REG4_REG__PIN2_1_MASK)

/* Field PD_1 definition */
#define GGC_REG_PAD_REG4_REG__PD_1_POS                                                              	11
#define GGC_REG_PAD_REG4_REG__PD_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG4_REG__PD_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG4_REG__PD_1_POS)
#define GGC_REG_PAD_REG4_REG__PD_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG4_REG__PD_1_POS)
#define GGC_REG_PAD_REG4_REG__PD_1_CLEAR                                                            	(~GGC_REG_PAD_REG4_REG__PD_1_MASK)

/* Field PU_1 definition */
#define GGC_REG_PAD_REG4_REG__PU_1_POS                                                              	12
#define GGC_REG_PAD_REG4_REG__PU_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG4_REG__PU_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG4_REG__PU_1_POS)
#define GGC_REG_PAD_REG4_REG__PU_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG4_REG__PU_1_POS)
#define GGC_REG_PAD_REG4_REG__PU_1_CLEAR                                                            	(~GGC_REG_PAD_REG4_REG__PU_1_MASK)

/* Field SMT_1 definition */
#define GGC_REG_PAD_REG4_REG__SMT_1_POS                                                             	13
#define GGC_REG_PAD_REG4_REG__SMT_1_WIDTH                                                           	1
#define GGC_REG_PAD_REG4_REG__SMT_1_MASK                                                            	(0x1 << GGC_REG_PAD_REG4_REG__SMT_1_POS)
#define GGC_REG_PAD_REG4_REG__SMT_1_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG4_REG__SMT_1_POS)
#define GGC_REG_PAD_REG4_REG__SMT_1_CLEAR                                                           	(~GGC_REG_PAD_REG4_REG__SMT_1_MASK)

/* Field PAD_CFG_RSVD_1 definition */
#define GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_1_POS                                                    	14
#define GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_1_WIDTH                                                  	2
#define GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_1_MASK                                                   	(0x3 << GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_1_POS)
#define GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_1_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_1_POS)
#define GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_1_CLEAR                                                  	(~GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_1_MASK)

/* Field IE_2 definition */
#define GGC_REG_PAD_REG4_REG__IE_2_POS                                                              	16
#define GGC_REG_PAD_REG4_REG__IE_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG4_REG__IE_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG4_REG__IE_2_POS)
#define GGC_REG_PAD_REG4_REG__IE_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG4_REG__IE_2_POS)
#define GGC_REG_PAD_REG4_REG__IE_2_CLEAR                                                            	(~GGC_REG_PAD_REG4_REG__IE_2_MASK)

/* Field PIN1_2 definition */
#define GGC_REG_PAD_REG4_REG__PIN1_2_POS                                                            	17
#define GGC_REG_PAD_REG4_REG__PIN1_2_WIDTH                                                          	1
#define GGC_REG_PAD_REG4_REG__PIN1_2_MASK                                                           	(0x1 << GGC_REG_PAD_REG4_REG__PIN1_2_POS)
#define GGC_REG_PAD_REG4_REG__PIN1_2_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG4_REG__PIN1_2_POS)
#define GGC_REG_PAD_REG4_REG__PIN1_2_CLEAR                                                          	(~GGC_REG_PAD_REG4_REG__PIN1_2_MASK)

/* Field PIN2_2 definition */
#define GGC_REG_PAD_REG4_REG__PIN2_2_POS                                                            	18
#define GGC_REG_PAD_REG4_REG__PIN2_2_WIDTH                                                          	1
#define GGC_REG_PAD_REG4_REG__PIN2_2_MASK                                                           	(0x1 << GGC_REG_PAD_REG4_REG__PIN2_2_POS)
#define GGC_REG_PAD_REG4_REG__PIN2_2_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG4_REG__PIN2_2_POS)
#define GGC_REG_PAD_REG4_REG__PIN2_2_CLEAR                                                          	(~GGC_REG_PAD_REG4_REG__PIN2_2_MASK)

/* Field PD_2 definition */
#define GGC_REG_PAD_REG4_REG__PD_2_POS                                                              	19
#define GGC_REG_PAD_REG4_REG__PD_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG4_REG__PD_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG4_REG__PD_2_POS)
#define GGC_REG_PAD_REG4_REG__PD_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG4_REG__PD_2_POS)
#define GGC_REG_PAD_REG4_REG__PD_2_CLEAR                                                            	(~GGC_REG_PAD_REG4_REG__PD_2_MASK)

/* Field PU_2 definition */
#define GGC_REG_PAD_REG4_REG__PU_2_POS                                                              	20
#define GGC_REG_PAD_REG4_REG__PU_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG4_REG__PU_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG4_REG__PU_2_POS)
#define GGC_REG_PAD_REG4_REG__PU_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG4_REG__PU_2_POS)
#define GGC_REG_PAD_REG4_REG__PU_2_CLEAR                                                            	(~GGC_REG_PAD_REG4_REG__PU_2_MASK)

/* Field SMT_2 definition */
#define GGC_REG_PAD_REG4_REG__SMT_2_POS                                                             	21
#define GGC_REG_PAD_REG4_REG__SMT_2_WIDTH                                                           	1
#define GGC_REG_PAD_REG4_REG__SMT_2_MASK                                                            	(0x1 << GGC_REG_PAD_REG4_REG__SMT_2_POS)
#define GGC_REG_PAD_REG4_REG__SMT_2_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG4_REG__SMT_2_POS)
#define GGC_REG_PAD_REG4_REG__SMT_2_CLEAR                                                           	(~GGC_REG_PAD_REG4_REG__SMT_2_MASK)

/* Field PAD_CFG_RSVD_2 definition */
#define GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_2_POS                                                    	22
#define GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_2_WIDTH                                                  	2
#define GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_2_MASK                                                   	(0x3 << GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_2_POS)
#define GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_2_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_2_POS)
#define GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_2_CLEAR                                                  	(~GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_2_MASK)

/* Field IE_3 definition */
#define GGC_REG_PAD_REG4_REG__IE_3_POS                                                              	24
#define GGC_REG_PAD_REG4_REG__IE_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG4_REG__IE_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG4_REG__IE_3_POS)
#define GGC_REG_PAD_REG4_REG__IE_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG4_REG__IE_3_POS)
#define GGC_REG_PAD_REG4_REG__IE_3_CLEAR                                                            	(~GGC_REG_PAD_REG4_REG__IE_3_MASK)

/* Field PIN1_3 definition */
#define GGC_REG_PAD_REG4_REG__PIN1_3_POS                                                            	25
#define GGC_REG_PAD_REG4_REG__PIN1_3_WIDTH                                                          	1
#define GGC_REG_PAD_REG4_REG__PIN1_3_MASK                                                           	(0x1 << GGC_REG_PAD_REG4_REG__PIN1_3_POS)
#define GGC_REG_PAD_REG4_REG__PIN1_3_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG4_REG__PIN1_3_POS)
#define GGC_REG_PAD_REG4_REG__PIN1_3_CLEAR                                                          	(~GGC_REG_PAD_REG4_REG__PIN1_3_MASK)

/* Field PIN2_3 definition */
#define GGC_REG_PAD_REG4_REG__PIN2_3_POS                                                            	26
#define GGC_REG_PAD_REG4_REG__PIN2_3_WIDTH                                                          	1
#define GGC_REG_PAD_REG4_REG__PIN2_3_MASK                                                           	(0x1 << GGC_REG_PAD_REG4_REG__PIN2_3_POS)
#define GGC_REG_PAD_REG4_REG__PIN2_3_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG4_REG__PIN2_3_POS)
#define GGC_REG_PAD_REG4_REG__PIN2_3_CLEAR                                                          	(~GGC_REG_PAD_REG4_REG__PIN2_3_MASK)

/* Field PD_3 definition */
#define GGC_REG_PAD_REG4_REG__PD_3_POS                                                              	27
#define GGC_REG_PAD_REG4_REG__PD_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG4_REG__PD_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG4_REG__PD_3_POS)
#define GGC_REG_PAD_REG4_REG__PD_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG4_REG__PD_3_POS)
#define GGC_REG_PAD_REG4_REG__PD_3_CLEAR                                                            	(~GGC_REG_PAD_REG4_REG__PD_3_MASK)

/* Field PU_3 definition */
#define GGC_REG_PAD_REG4_REG__PU_3_POS                                                              	28
#define GGC_REG_PAD_REG4_REG__PU_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG4_REG__PU_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG4_REG__PU_3_POS)
#define GGC_REG_PAD_REG4_REG__PU_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG4_REG__PU_3_POS)
#define GGC_REG_PAD_REG4_REG__PU_3_CLEAR                                                            	(~GGC_REG_PAD_REG4_REG__PU_3_MASK)

/* Field SMT_3 definition */
#define GGC_REG_PAD_REG4_REG__SMT_3_POS                                                             	29
#define GGC_REG_PAD_REG4_REG__SMT_3_WIDTH                                                           	1
#define GGC_REG_PAD_REG4_REG__SMT_3_MASK                                                            	(0x1 << GGC_REG_PAD_REG4_REG__SMT_3_POS)
#define GGC_REG_PAD_REG4_REG__SMT_3_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG4_REG__SMT_3_POS)
#define GGC_REG_PAD_REG4_REG__SMT_3_CLEAR                                                           	(~GGC_REG_PAD_REG4_REG__SMT_3_MASK)

/* Field PAD_CFG_RSVD_3 definition */
#define GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_3_POS                                                    	30
#define GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_3_WIDTH                                                  	2
#define GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_3_MASK                                                   	(0x3 << GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_3_POS)
#define GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_3_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_3_POS)
#define GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_3_CLEAR                                                  	(~GGC_REG_PAD_REG4_REG__PAD_CFG_RSVD_3_MASK)

/* Register GGC_REG_PAD_REG5_reg */
#define GGC_REG_PAD_REG5_REG_OFFSET                                                                 	0x00000024
#define GGC_REG_PAD_REG5_REG_SIZE                                                                   	0x32

/* Field IE_0 definition */
#define GGC_REG_PAD_REG5_REG__IE_0_POS                                                              	0
#define GGC_REG_PAD_REG5_REG__IE_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG5_REG__IE_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG5_REG__IE_0_POS)
#define GGC_REG_PAD_REG5_REG__IE_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG5_REG__IE_0_POS)
#define GGC_REG_PAD_REG5_REG__IE_0_CLEAR                                                            	(~GGC_REG_PAD_REG5_REG__IE_0_MASK)

/* Field PIN1_0 definition */
#define GGC_REG_PAD_REG5_REG__PIN1_0_POS                                                            	1
#define GGC_REG_PAD_REG5_REG__PIN1_0_WIDTH                                                          	1
#define GGC_REG_PAD_REG5_REG__PIN1_0_MASK                                                           	(0x1 << GGC_REG_PAD_REG5_REG__PIN1_0_POS)
#define GGC_REG_PAD_REG5_REG__PIN1_0_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG5_REG__PIN1_0_POS)
#define GGC_REG_PAD_REG5_REG__PIN1_0_CLEAR                                                          	(~GGC_REG_PAD_REG5_REG__PIN1_0_MASK)

/* Field PIN2_0 definition */
#define GGC_REG_PAD_REG5_REG__PIN2_0_POS                                                            	2
#define GGC_REG_PAD_REG5_REG__PIN2_0_WIDTH                                                          	1
#define GGC_REG_PAD_REG5_REG__PIN2_0_MASK                                                           	(0x1 << GGC_REG_PAD_REG5_REG__PIN2_0_POS)
#define GGC_REG_PAD_REG5_REG__PIN2_0_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG5_REG__PIN2_0_POS)
#define GGC_REG_PAD_REG5_REG__PIN2_0_CLEAR                                                          	(~GGC_REG_PAD_REG5_REG__PIN2_0_MASK)

/* Field PD_0 definition */
#define GGC_REG_PAD_REG5_REG__PD_0_POS                                                              	3
#define GGC_REG_PAD_REG5_REG__PD_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG5_REG__PD_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG5_REG__PD_0_POS)
#define GGC_REG_PAD_REG5_REG__PD_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG5_REG__PD_0_POS)
#define GGC_REG_PAD_REG5_REG__PD_0_CLEAR                                                            	(~GGC_REG_PAD_REG5_REG__PD_0_MASK)

/* Field PU_0 definition */
#define GGC_REG_PAD_REG5_REG__PU_0_POS                                                              	4
#define GGC_REG_PAD_REG5_REG__PU_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG5_REG__PU_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG5_REG__PU_0_POS)
#define GGC_REG_PAD_REG5_REG__PU_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG5_REG__PU_0_POS)
#define GGC_REG_PAD_REG5_REG__PU_0_CLEAR                                                            	(~GGC_REG_PAD_REG5_REG__PU_0_MASK)

/* Field SMT_0 definition */
#define GGC_REG_PAD_REG5_REG__SMT_0_POS                                                             	5
#define GGC_REG_PAD_REG5_REG__SMT_0_WIDTH                                                           	1
#define GGC_REG_PAD_REG5_REG__SMT_0_MASK                                                            	(0x1 << GGC_REG_PAD_REG5_REG__SMT_0_POS)
#define GGC_REG_PAD_REG5_REG__SMT_0_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG5_REG__SMT_0_POS)
#define GGC_REG_PAD_REG5_REG__SMT_0_CLEAR                                                           	(~GGC_REG_PAD_REG5_REG__SMT_0_MASK)

/* Field PAD_CFG_RSVD_0 definition */
#define GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_0_POS                                                    	6
#define GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_0_WIDTH                                                  	2
#define GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_0_MASK                                                   	(0x3 << GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_0_POS)
#define GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_0_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_0_POS)
#define GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_0_CLEAR                                                  	(~GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_0_MASK)

/* Field IE_1 definition */
#define GGC_REG_PAD_REG5_REG__IE_1_POS                                                              	8
#define GGC_REG_PAD_REG5_REG__IE_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG5_REG__IE_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG5_REG__IE_1_POS)
#define GGC_REG_PAD_REG5_REG__IE_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG5_REG__IE_1_POS)
#define GGC_REG_PAD_REG5_REG__IE_1_CLEAR                                                            	(~GGC_REG_PAD_REG5_REG__IE_1_MASK)

/* Field PIN1_1 definition */
#define GGC_REG_PAD_REG5_REG__PIN1_1_POS                                                            	9
#define GGC_REG_PAD_REG5_REG__PIN1_1_WIDTH                                                          	1
#define GGC_REG_PAD_REG5_REG__PIN1_1_MASK                                                           	(0x1 << GGC_REG_PAD_REG5_REG__PIN1_1_POS)
#define GGC_REG_PAD_REG5_REG__PIN1_1_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG5_REG__PIN1_1_POS)
#define GGC_REG_PAD_REG5_REG__PIN1_1_CLEAR                                                          	(~GGC_REG_PAD_REG5_REG__PIN1_1_MASK)

/* Field PIN2_1 definition */
#define GGC_REG_PAD_REG5_REG__PIN2_1_POS                                                            	10
#define GGC_REG_PAD_REG5_REG__PIN2_1_WIDTH                                                          	1
#define GGC_REG_PAD_REG5_REG__PIN2_1_MASK                                                           	(0x1 << GGC_REG_PAD_REG5_REG__PIN2_1_POS)
#define GGC_REG_PAD_REG5_REG__PIN2_1_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG5_REG__PIN2_1_POS)
#define GGC_REG_PAD_REG5_REG__PIN2_1_CLEAR                                                          	(~GGC_REG_PAD_REG5_REG__PIN2_1_MASK)

/* Field PD_1 definition */
#define GGC_REG_PAD_REG5_REG__PD_1_POS                                                              	11
#define GGC_REG_PAD_REG5_REG__PD_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG5_REG__PD_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG5_REG__PD_1_POS)
#define GGC_REG_PAD_REG5_REG__PD_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG5_REG__PD_1_POS)
#define GGC_REG_PAD_REG5_REG__PD_1_CLEAR                                                            	(~GGC_REG_PAD_REG5_REG__PD_1_MASK)

/* Field PU_1 definition */
#define GGC_REG_PAD_REG5_REG__PU_1_POS                                                              	12
#define GGC_REG_PAD_REG5_REG__PU_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG5_REG__PU_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG5_REG__PU_1_POS)
#define GGC_REG_PAD_REG5_REG__PU_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG5_REG__PU_1_POS)
#define GGC_REG_PAD_REG5_REG__PU_1_CLEAR                                                            	(~GGC_REG_PAD_REG5_REG__PU_1_MASK)

/* Field SMT_1 definition */
#define GGC_REG_PAD_REG5_REG__SMT_1_POS                                                             	13
#define GGC_REG_PAD_REG5_REG__SMT_1_WIDTH                                                           	1
#define GGC_REG_PAD_REG5_REG__SMT_1_MASK                                                            	(0x1 << GGC_REG_PAD_REG5_REG__SMT_1_POS)
#define GGC_REG_PAD_REG5_REG__SMT_1_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG5_REG__SMT_1_POS)
#define GGC_REG_PAD_REG5_REG__SMT_1_CLEAR                                                           	(~GGC_REG_PAD_REG5_REG__SMT_1_MASK)

/* Field PAD_CFG_RSVD_1 definition */
#define GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_1_POS                                                    	14
#define GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_1_WIDTH                                                  	2
#define GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_1_MASK                                                   	(0x3 << GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_1_POS)
#define GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_1_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_1_POS)
#define GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_1_CLEAR                                                  	(~GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_1_MASK)

/* Field IE_2 definition */
#define GGC_REG_PAD_REG5_REG__IE_2_POS                                                              	16
#define GGC_REG_PAD_REG5_REG__IE_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG5_REG__IE_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG5_REG__IE_2_POS)
#define GGC_REG_PAD_REG5_REG__IE_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG5_REG__IE_2_POS)
#define GGC_REG_PAD_REG5_REG__IE_2_CLEAR                                                            	(~GGC_REG_PAD_REG5_REG__IE_2_MASK)

/* Field PIN1_2 definition */
#define GGC_REG_PAD_REG5_REG__PIN1_2_POS                                                            	17
#define GGC_REG_PAD_REG5_REG__PIN1_2_WIDTH                                                          	1
#define GGC_REG_PAD_REG5_REG__PIN1_2_MASK                                                           	(0x1 << GGC_REG_PAD_REG5_REG__PIN1_2_POS)
#define GGC_REG_PAD_REG5_REG__PIN1_2_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG5_REG__PIN1_2_POS)
#define GGC_REG_PAD_REG5_REG__PIN1_2_CLEAR                                                          	(~GGC_REG_PAD_REG5_REG__PIN1_2_MASK)

/* Field PIN2_2 definition */
#define GGC_REG_PAD_REG5_REG__PIN2_2_POS                                                            	18
#define GGC_REG_PAD_REG5_REG__PIN2_2_WIDTH                                                          	1
#define GGC_REG_PAD_REG5_REG__PIN2_2_MASK                                                           	(0x1 << GGC_REG_PAD_REG5_REG__PIN2_2_POS)
#define GGC_REG_PAD_REG5_REG__PIN2_2_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG5_REG__PIN2_2_POS)
#define GGC_REG_PAD_REG5_REG__PIN2_2_CLEAR                                                          	(~GGC_REG_PAD_REG5_REG__PIN2_2_MASK)

/* Field PD_2 definition */
#define GGC_REG_PAD_REG5_REG__PD_2_POS                                                              	19
#define GGC_REG_PAD_REG5_REG__PD_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG5_REG__PD_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG5_REG__PD_2_POS)
#define GGC_REG_PAD_REG5_REG__PD_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG5_REG__PD_2_POS)
#define GGC_REG_PAD_REG5_REG__PD_2_CLEAR                                                            	(~GGC_REG_PAD_REG5_REG__PD_2_MASK)

/* Field PU_2 definition */
#define GGC_REG_PAD_REG5_REG__PU_2_POS                                                              	20
#define GGC_REG_PAD_REG5_REG__PU_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG5_REG__PU_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG5_REG__PU_2_POS)
#define GGC_REG_PAD_REG5_REG__PU_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG5_REG__PU_2_POS)
#define GGC_REG_PAD_REG5_REG__PU_2_CLEAR                                                            	(~GGC_REG_PAD_REG5_REG__PU_2_MASK)

/* Field SMT_2 definition */
#define GGC_REG_PAD_REG5_REG__SMT_2_POS                                                             	21
#define GGC_REG_PAD_REG5_REG__SMT_2_WIDTH                                                           	1
#define GGC_REG_PAD_REG5_REG__SMT_2_MASK                                                            	(0x1 << GGC_REG_PAD_REG5_REG__SMT_2_POS)
#define GGC_REG_PAD_REG5_REG__SMT_2_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG5_REG__SMT_2_POS)
#define GGC_REG_PAD_REG5_REG__SMT_2_CLEAR                                                           	(~GGC_REG_PAD_REG5_REG__SMT_2_MASK)

/* Field PAD_CFG_RSVD_2 definition */
#define GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_2_POS                                                    	22
#define GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_2_WIDTH                                                  	2
#define GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_2_MASK                                                   	(0x3 << GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_2_POS)
#define GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_2_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_2_POS)
#define GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_2_CLEAR                                                  	(~GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_2_MASK)

/* Field IE_3 definition */
#define GGC_REG_PAD_REG5_REG__IE_3_POS                                                              	24
#define GGC_REG_PAD_REG5_REG__IE_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG5_REG__IE_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG5_REG__IE_3_POS)
#define GGC_REG_PAD_REG5_REG__IE_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG5_REG__IE_3_POS)
#define GGC_REG_PAD_REG5_REG__IE_3_CLEAR                                                            	(~GGC_REG_PAD_REG5_REG__IE_3_MASK)

/* Field PIN1_3 definition */
#define GGC_REG_PAD_REG5_REG__PIN1_3_POS                                                            	25
#define GGC_REG_PAD_REG5_REG__PIN1_3_WIDTH                                                          	1
#define GGC_REG_PAD_REG5_REG__PIN1_3_MASK                                                           	(0x1 << GGC_REG_PAD_REG5_REG__PIN1_3_POS)
#define GGC_REG_PAD_REG5_REG__PIN1_3_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG5_REG__PIN1_3_POS)
#define GGC_REG_PAD_REG5_REG__PIN1_3_CLEAR                                                          	(~GGC_REG_PAD_REG5_REG__PIN1_3_MASK)

/* Field PIN2_3 definition */
#define GGC_REG_PAD_REG5_REG__PIN2_3_POS                                                            	26
#define GGC_REG_PAD_REG5_REG__PIN2_3_WIDTH                                                          	1
#define GGC_REG_PAD_REG5_REG__PIN2_3_MASK                                                           	(0x1 << GGC_REG_PAD_REG5_REG__PIN2_3_POS)
#define GGC_REG_PAD_REG5_REG__PIN2_3_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG5_REG__PIN2_3_POS)
#define GGC_REG_PAD_REG5_REG__PIN2_3_CLEAR                                                          	(~GGC_REG_PAD_REG5_REG__PIN2_3_MASK)

/* Field PD_3 definition */
#define GGC_REG_PAD_REG5_REG__PD_3_POS                                                              	27
#define GGC_REG_PAD_REG5_REG__PD_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG5_REG__PD_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG5_REG__PD_3_POS)
#define GGC_REG_PAD_REG5_REG__PD_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG5_REG__PD_3_POS)
#define GGC_REG_PAD_REG5_REG__PD_3_CLEAR                                                            	(~GGC_REG_PAD_REG5_REG__PD_3_MASK)

/* Field PU_3 definition */
#define GGC_REG_PAD_REG5_REG__PU_3_POS                                                              	28
#define GGC_REG_PAD_REG5_REG__PU_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG5_REG__PU_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG5_REG__PU_3_POS)
#define GGC_REG_PAD_REG5_REG__PU_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG5_REG__PU_3_POS)
#define GGC_REG_PAD_REG5_REG__PU_3_CLEAR                                                            	(~GGC_REG_PAD_REG5_REG__PU_3_MASK)

/* Field SMT_3 definition */
#define GGC_REG_PAD_REG5_REG__SMT_3_POS                                                             	29
#define GGC_REG_PAD_REG5_REG__SMT_3_WIDTH                                                           	1
#define GGC_REG_PAD_REG5_REG__SMT_3_MASK                                                            	(0x1 << GGC_REG_PAD_REG5_REG__SMT_3_POS)
#define GGC_REG_PAD_REG5_REG__SMT_3_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG5_REG__SMT_3_POS)
#define GGC_REG_PAD_REG5_REG__SMT_3_CLEAR                                                           	(~GGC_REG_PAD_REG5_REG__SMT_3_MASK)

/* Field PAD_CFG_RSVD_3 definition */
#define GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_3_POS                                                    	30
#define GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_3_WIDTH                                                  	2
#define GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_3_MASK                                                   	(0x3 << GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_3_POS)
#define GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_3_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_3_POS)
#define GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_3_CLEAR                                                  	(~GGC_REG_PAD_REG5_REG__PAD_CFG_RSVD_3_MASK)

/* Register GGC_REG_PAD_REG6_reg */
#define GGC_REG_PAD_REG6_REG_OFFSET                                                                 	0x00000028
#define GGC_REG_PAD_REG6_REG_SIZE                                                                   	0x32

/* Field IE_0 definition */
#define GGC_REG_PAD_REG6_REG__IE_0_POS                                                              	0
#define GGC_REG_PAD_REG6_REG__IE_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG6_REG__IE_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG6_REG__IE_0_POS)
#define GGC_REG_PAD_REG6_REG__IE_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG6_REG__IE_0_POS)
#define GGC_REG_PAD_REG6_REG__IE_0_CLEAR                                                            	(~GGC_REG_PAD_REG6_REG__IE_0_MASK)

/* Field PIN1_0 definition */
#define GGC_REG_PAD_REG6_REG__PIN1_0_POS                                                            	1
#define GGC_REG_PAD_REG6_REG__PIN1_0_WIDTH                                                          	1
#define GGC_REG_PAD_REG6_REG__PIN1_0_MASK                                                           	(0x1 << GGC_REG_PAD_REG6_REG__PIN1_0_POS)
#define GGC_REG_PAD_REG6_REG__PIN1_0_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG6_REG__PIN1_0_POS)
#define GGC_REG_PAD_REG6_REG__PIN1_0_CLEAR                                                          	(~GGC_REG_PAD_REG6_REG__PIN1_0_MASK)

/* Field PIN2_0 definition */
#define GGC_REG_PAD_REG6_REG__PIN2_0_POS                                                            	2
#define GGC_REG_PAD_REG6_REG__PIN2_0_WIDTH                                                          	1
#define GGC_REG_PAD_REG6_REG__PIN2_0_MASK                                                           	(0x1 << GGC_REG_PAD_REG6_REG__PIN2_0_POS)
#define GGC_REG_PAD_REG6_REG__PIN2_0_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG6_REG__PIN2_0_POS)
#define GGC_REG_PAD_REG6_REG__PIN2_0_CLEAR                                                          	(~GGC_REG_PAD_REG6_REG__PIN2_0_MASK)

/* Field PD_0 definition */
#define GGC_REG_PAD_REG6_REG__PD_0_POS                                                              	3
#define GGC_REG_PAD_REG6_REG__PD_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG6_REG__PD_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG6_REG__PD_0_POS)
#define GGC_REG_PAD_REG6_REG__PD_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG6_REG__PD_0_POS)
#define GGC_REG_PAD_REG6_REG__PD_0_CLEAR                                                            	(~GGC_REG_PAD_REG6_REG__PD_0_MASK)

/* Field PU_0 definition */
#define GGC_REG_PAD_REG6_REG__PU_0_POS                                                              	4
#define GGC_REG_PAD_REG6_REG__PU_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG6_REG__PU_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG6_REG__PU_0_POS)
#define GGC_REG_PAD_REG6_REG__PU_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG6_REG__PU_0_POS)
#define GGC_REG_PAD_REG6_REG__PU_0_CLEAR                                                            	(~GGC_REG_PAD_REG6_REG__PU_0_MASK)

/* Field SMT_0 definition */
#define GGC_REG_PAD_REG6_REG__SMT_0_POS                                                             	5
#define GGC_REG_PAD_REG6_REG__SMT_0_WIDTH                                                           	1
#define GGC_REG_PAD_REG6_REG__SMT_0_MASK                                                            	(0x1 << GGC_REG_PAD_REG6_REG__SMT_0_POS)
#define GGC_REG_PAD_REG6_REG__SMT_0_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG6_REG__SMT_0_POS)
#define GGC_REG_PAD_REG6_REG__SMT_0_CLEAR                                                           	(~GGC_REG_PAD_REG6_REG__SMT_0_MASK)

/* Field PAD_CFG_RSVD_0 definition */
#define GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_0_POS                                                    	6
#define GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_0_WIDTH                                                  	2
#define GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_0_MASK                                                   	(0x3 << GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_0_POS)
#define GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_0_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_0_POS)
#define GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_0_CLEAR                                                  	(~GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_0_MASK)

/* Field IE_1 definition */
#define GGC_REG_PAD_REG6_REG__IE_1_POS                                                              	8
#define GGC_REG_PAD_REG6_REG__IE_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG6_REG__IE_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG6_REG__IE_1_POS)
#define GGC_REG_PAD_REG6_REG__IE_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG6_REG__IE_1_POS)
#define GGC_REG_PAD_REG6_REG__IE_1_CLEAR                                                            	(~GGC_REG_PAD_REG6_REG__IE_1_MASK)

/* Field PIN1_1 definition */
#define GGC_REG_PAD_REG6_REG__PIN1_1_POS                                                            	9
#define GGC_REG_PAD_REG6_REG__PIN1_1_WIDTH                                                          	1
#define GGC_REG_PAD_REG6_REG__PIN1_1_MASK                                                           	(0x1 << GGC_REG_PAD_REG6_REG__PIN1_1_POS)
#define GGC_REG_PAD_REG6_REG__PIN1_1_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG6_REG__PIN1_1_POS)
#define GGC_REG_PAD_REG6_REG__PIN1_1_CLEAR                                                          	(~GGC_REG_PAD_REG6_REG__PIN1_1_MASK)

/* Field PIN2_1 definition */
#define GGC_REG_PAD_REG6_REG__PIN2_1_POS                                                            	10
#define GGC_REG_PAD_REG6_REG__PIN2_1_WIDTH                                                          	1
#define GGC_REG_PAD_REG6_REG__PIN2_1_MASK                                                           	(0x1 << GGC_REG_PAD_REG6_REG__PIN2_1_POS)
#define GGC_REG_PAD_REG6_REG__PIN2_1_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG6_REG__PIN2_1_POS)
#define GGC_REG_PAD_REG6_REG__PIN2_1_CLEAR                                                          	(~GGC_REG_PAD_REG6_REG__PIN2_1_MASK)

/* Field PD_1 definition */
#define GGC_REG_PAD_REG6_REG__PD_1_POS                                                              	11
#define GGC_REG_PAD_REG6_REG__PD_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG6_REG__PD_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG6_REG__PD_1_POS)
#define GGC_REG_PAD_REG6_REG__PD_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG6_REG__PD_1_POS)
#define GGC_REG_PAD_REG6_REG__PD_1_CLEAR                                                            	(~GGC_REG_PAD_REG6_REG__PD_1_MASK)

/* Field PU_1 definition */
#define GGC_REG_PAD_REG6_REG__PU_1_POS                                                              	12
#define GGC_REG_PAD_REG6_REG__PU_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG6_REG__PU_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG6_REG__PU_1_POS)
#define GGC_REG_PAD_REG6_REG__PU_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG6_REG__PU_1_POS)
#define GGC_REG_PAD_REG6_REG__PU_1_CLEAR                                                            	(~GGC_REG_PAD_REG6_REG__PU_1_MASK)

/* Field SMT_1 definition */
#define GGC_REG_PAD_REG6_REG__SMT_1_POS                                                             	13
#define GGC_REG_PAD_REG6_REG__SMT_1_WIDTH                                                           	1
#define GGC_REG_PAD_REG6_REG__SMT_1_MASK                                                            	(0x1 << GGC_REG_PAD_REG6_REG__SMT_1_POS)
#define GGC_REG_PAD_REG6_REG__SMT_1_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG6_REG__SMT_1_POS)
#define GGC_REG_PAD_REG6_REG__SMT_1_CLEAR                                                           	(~GGC_REG_PAD_REG6_REG__SMT_1_MASK)

/* Field PAD_CFG_RSVD_1 definition */
#define GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_1_POS                                                    	14
#define GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_1_WIDTH                                                  	2
#define GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_1_MASK                                                   	(0x3 << GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_1_POS)
#define GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_1_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_1_POS)
#define GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_1_CLEAR                                                  	(~GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_1_MASK)

/* Field IE_2 definition */
#define GGC_REG_PAD_REG6_REG__IE_2_POS                                                              	16
#define GGC_REG_PAD_REG6_REG__IE_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG6_REG__IE_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG6_REG__IE_2_POS)
#define GGC_REG_PAD_REG6_REG__IE_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG6_REG__IE_2_POS)
#define GGC_REG_PAD_REG6_REG__IE_2_CLEAR                                                            	(~GGC_REG_PAD_REG6_REG__IE_2_MASK)

/* Field PIN1_2 definition */
#define GGC_REG_PAD_REG6_REG__PIN1_2_POS                                                            	17
#define GGC_REG_PAD_REG6_REG__PIN1_2_WIDTH                                                          	1
#define GGC_REG_PAD_REG6_REG__PIN1_2_MASK                                                           	(0x1 << GGC_REG_PAD_REG6_REG__PIN1_2_POS)
#define GGC_REG_PAD_REG6_REG__PIN1_2_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG6_REG__PIN1_2_POS)
#define GGC_REG_PAD_REG6_REG__PIN1_2_CLEAR                                                          	(~GGC_REG_PAD_REG6_REG__PIN1_2_MASK)

/* Field PIN2_2 definition */
#define GGC_REG_PAD_REG6_REG__PIN2_2_POS                                                            	18
#define GGC_REG_PAD_REG6_REG__PIN2_2_WIDTH                                                          	1
#define GGC_REG_PAD_REG6_REG__PIN2_2_MASK                                                           	(0x1 << GGC_REG_PAD_REG6_REG__PIN2_2_POS)
#define GGC_REG_PAD_REG6_REG__PIN2_2_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG6_REG__PIN2_2_POS)
#define GGC_REG_PAD_REG6_REG__PIN2_2_CLEAR                                                          	(~GGC_REG_PAD_REG6_REG__PIN2_2_MASK)

/* Field PD_2 definition */
#define GGC_REG_PAD_REG6_REG__PD_2_POS                                                              	19
#define GGC_REG_PAD_REG6_REG__PD_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG6_REG__PD_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG6_REG__PD_2_POS)
#define GGC_REG_PAD_REG6_REG__PD_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG6_REG__PD_2_POS)
#define GGC_REG_PAD_REG6_REG__PD_2_CLEAR                                                            	(~GGC_REG_PAD_REG6_REG__PD_2_MASK)

/* Field PU_2 definition */
#define GGC_REG_PAD_REG6_REG__PU_2_POS                                                              	20
#define GGC_REG_PAD_REG6_REG__PU_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG6_REG__PU_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG6_REG__PU_2_POS)
#define GGC_REG_PAD_REG6_REG__PU_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG6_REG__PU_2_POS)
#define GGC_REG_PAD_REG6_REG__PU_2_CLEAR                                                            	(~GGC_REG_PAD_REG6_REG__PU_2_MASK)

/* Field SMT_2 definition */
#define GGC_REG_PAD_REG6_REG__SMT_2_POS                                                             	21
#define GGC_REG_PAD_REG6_REG__SMT_2_WIDTH                                                           	1
#define GGC_REG_PAD_REG6_REG__SMT_2_MASK                                                            	(0x1 << GGC_REG_PAD_REG6_REG__SMT_2_POS)
#define GGC_REG_PAD_REG6_REG__SMT_2_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG6_REG__SMT_2_POS)
#define GGC_REG_PAD_REG6_REG__SMT_2_CLEAR                                                           	(~GGC_REG_PAD_REG6_REG__SMT_2_MASK)

/* Field PAD_CFG_RSVD_2 definition */
#define GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_2_POS                                                    	22
#define GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_2_WIDTH                                                  	2
#define GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_2_MASK                                                   	(0x3 << GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_2_POS)
#define GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_2_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_2_POS)
#define GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_2_CLEAR                                                  	(~GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_2_MASK)

/* Field IE_3 definition */
#define GGC_REG_PAD_REG6_REG__IE_3_POS                                                              	24
#define GGC_REG_PAD_REG6_REG__IE_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG6_REG__IE_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG6_REG__IE_3_POS)
#define GGC_REG_PAD_REG6_REG__IE_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG6_REG__IE_3_POS)
#define GGC_REG_PAD_REG6_REG__IE_3_CLEAR                                                            	(~GGC_REG_PAD_REG6_REG__IE_3_MASK)

/* Field PIN1_3 definition */
#define GGC_REG_PAD_REG6_REG__PIN1_3_POS                                                            	25
#define GGC_REG_PAD_REG6_REG__PIN1_3_WIDTH                                                          	1
#define GGC_REG_PAD_REG6_REG__PIN1_3_MASK                                                           	(0x1 << GGC_REG_PAD_REG6_REG__PIN1_3_POS)
#define GGC_REG_PAD_REG6_REG__PIN1_3_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG6_REG__PIN1_3_POS)
#define GGC_REG_PAD_REG6_REG__PIN1_3_CLEAR                                                          	(~GGC_REG_PAD_REG6_REG__PIN1_3_MASK)

/* Field PIN2_3 definition */
#define GGC_REG_PAD_REG6_REG__PIN2_3_POS                                                            	26
#define GGC_REG_PAD_REG6_REG__PIN2_3_WIDTH                                                          	1
#define GGC_REG_PAD_REG6_REG__PIN2_3_MASK                                                           	(0x1 << GGC_REG_PAD_REG6_REG__PIN2_3_POS)
#define GGC_REG_PAD_REG6_REG__PIN2_3_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG6_REG__PIN2_3_POS)
#define GGC_REG_PAD_REG6_REG__PIN2_3_CLEAR                                                          	(~GGC_REG_PAD_REG6_REG__PIN2_3_MASK)

/* Field PD_3 definition */
#define GGC_REG_PAD_REG6_REG__PD_3_POS                                                              	27
#define GGC_REG_PAD_REG6_REG__PD_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG6_REG__PD_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG6_REG__PD_3_POS)
#define GGC_REG_PAD_REG6_REG__PD_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG6_REG__PD_3_POS)
#define GGC_REG_PAD_REG6_REG__PD_3_CLEAR                                                            	(~GGC_REG_PAD_REG6_REG__PD_3_MASK)

/* Field PU_3 definition */
#define GGC_REG_PAD_REG6_REG__PU_3_POS                                                              	28
#define GGC_REG_PAD_REG6_REG__PU_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG6_REG__PU_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG6_REG__PU_3_POS)
#define GGC_REG_PAD_REG6_REG__PU_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG6_REG__PU_3_POS)
#define GGC_REG_PAD_REG6_REG__PU_3_CLEAR                                                            	(~GGC_REG_PAD_REG6_REG__PU_3_MASK)

/* Field SMT_3 definition */
#define GGC_REG_PAD_REG6_REG__SMT_3_POS                                                             	29
#define GGC_REG_PAD_REG6_REG__SMT_3_WIDTH                                                           	1
#define GGC_REG_PAD_REG6_REG__SMT_3_MASK                                                            	(0x1 << GGC_REG_PAD_REG6_REG__SMT_3_POS)
#define GGC_REG_PAD_REG6_REG__SMT_3_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG6_REG__SMT_3_POS)
#define GGC_REG_PAD_REG6_REG__SMT_3_CLEAR                                                           	(~GGC_REG_PAD_REG6_REG__SMT_3_MASK)

/* Field PAD_CFG_RSVD_3 definition */
#define GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_3_POS                                                    	30
#define GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_3_WIDTH                                                  	2
#define GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_3_MASK                                                   	(0x3 << GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_3_POS)
#define GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_3_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_3_POS)
#define GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_3_CLEAR                                                  	(~GGC_REG_PAD_REG6_REG__PAD_CFG_RSVD_3_MASK)

/* Register GGC_REG_PAD_REG7_reg */
#define GGC_REG_PAD_REG7_REG_OFFSET                                                                 	0x0000002C
#define GGC_REG_PAD_REG7_REG_SIZE                                                                   	0x32

/* Field IE_0 definition */
#define GGC_REG_PAD_REG7_REG__IE_0_POS                                                              	0
#define GGC_REG_PAD_REG7_REG__IE_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG7_REG__IE_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG7_REG__IE_0_POS)
#define GGC_REG_PAD_REG7_REG__IE_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG7_REG__IE_0_POS)
#define GGC_REG_PAD_REG7_REG__IE_0_CLEAR                                                            	(~GGC_REG_PAD_REG7_REG__IE_0_MASK)

/* Field PIN1_0 definition */
#define GGC_REG_PAD_REG7_REG__PIN1_0_POS                                                            	1
#define GGC_REG_PAD_REG7_REG__PIN1_0_WIDTH                                                          	1
#define GGC_REG_PAD_REG7_REG__PIN1_0_MASK                                                           	(0x1 << GGC_REG_PAD_REG7_REG__PIN1_0_POS)
#define GGC_REG_PAD_REG7_REG__PIN1_0_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG7_REG__PIN1_0_POS)
#define GGC_REG_PAD_REG7_REG__PIN1_0_CLEAR                                                          	(~GGC_REG_PAD_REG7_REG__PIN1_0_MASK)

/* Field PIN2_0 definition */
#define GGC_REG_PAD_REG7_REG__PIN2_0_POS                                                            	2
#define GGC_REG_PAD_REG7_REG__PIN2_0_WIDTH                                                          	1
#define GGC_REG_PAD_REG7_REG__PIN2_0_MASK                                                           	(0x1 << GGC_REG_PAD_REG7_REG__PIN2_0_POS)
#define GGC_REG_PAD_REG7_REG__PIN2_0_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG7_REG__PIN2_0_POS)
#define GGC_REG_PAD_REG7_REG__PIN2_0_CLEAR                                                          	(~GGC_REG_PAD_REG7_REG__PIN2_0_MASK)

/* Field PD_0 definition */
#define GGC_REG_PAD_REG7_REG__PD_0_POS                                                              	3
#define GGC_REG_PAD_REG7_REG__PD_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG7_REG__PD_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG7_REG__PD_0_POS)
#define GGC_REG_PAD_REG7_REG__PD_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG7_REG__PD_0_POS)
#define GGC_REG_PAD_REG7_REG__PD_0_CLEAR                                                            	(~GGC_REG_PAD_REG7_REG__PD_0_MASK)

/* Field PU_0 definition */
#define GGC_REG_PAD_REG7_REG__PU_0_POS                                                              	4
#define GGC_REG_PAD_REG7_REG__PU_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG7_REG__PU_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG7_REG__PU_0_POS)
#define GGC_REG_PAD_REG7_REG__PU_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG7_REG__PU_0_POS)
#define GGC_REG_PAD_REG7_REG__PU_0_CLEAR                                                            	(~GGC_REG_PAD_REG7_REG__PU_0_MASK)

/* Field SMT_0 definition */
#define GGC_REG_PAD_REG7_REG__SMT_0_POS                                                             	5
#define GGC_REG_PAD_REG7_REG__SMT_0_WIDTH                                                           	1
#define GGC_REG_PAD_REG7_REG__SMT_0_MASK                                                            	(0x1 << GGC_REG_PAD_REG7_REG__SMT_0_POS)
#define GGC_REG_PAD_REG7_REG__SMT_0_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG7_REG__SMT_0_POS)
#define GGC_REG_PAD_REG7_REG__SMT_0_CLEAR                                                           	(~GGC_REG_PAD_REG7_REG__SMT_0_MASK)

/* Field PAD_CFG_RSVD_0 definition */
#define GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_0_POS                                                    	6
#define GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_0_WIDTH                                                  	2
#define GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_0_MASK                                                   	(0x3 << GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_0_POS)
#define GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_0_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_0_POS)
#define GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_0_CLEAR                                                  	(~GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_0_MASK)

/* Field IE_1 definition */
#define GGC_REG_PAD_REG7_REG__IE_1_POS                                                              	8
#define GGC_REG_PAD_REG7_REG__IE_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG7_REG__IE_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG7_REG__IE_1_POS)
#define GGC_REG_PAD_REG7_REG__IE_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG7_REG__IE_1_POS)
#define GGC_REG_PAD_REG7_REG__IE_1_CLEAR                                                            	(~GGC_REG_PAD_REG7_REG__IE_1_MASK)

/* Field PIN1_1 definition */
#define GGC_REG_PAD_REG7_REG__PIN1_1_POS                                                            	9
#define GGC_REG_PAD_REG7_REG__PIN1_1_WIDTH                                                          	1
#define GGC_REG_PAD_REG7_REG__PIN1_1_MASK                                                           	(0x1 << GGC_REG_PAD_REG7_REG__PIN1_1_POS)
#define GGC_REG_PAD_REG7_REG__PIN1_1_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG7_REG__PIN1_1_POS)
#define GGC_REG_PAD_REG7_REG__PIN1_1_CLEAR                                                          	(~GGC_REG_PAD_REG7_REG__PIN1_1_MASK)

/* Field PIN2_1 definition */
#define GGC_REG_PAD_REG7_REG__PIN2_1_POS                                                            	10
#define GGC_REG_PAD_REG7_REG__PIN2_1_WIDTH                                                          	1
#define GGC_REG_PAD_REG7_REG__PIN2_1_MASK                                                           	(0x1 << GGC_REG_PAD_REG7_REG__PIN2_1_POS)
#define GGC_REG_PAD_REG7_REG__PIN2_1_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG7_REG__PIN2_1_POS)
#define GGC_REG_PAD_REG7_REG__PIN2_1_CLEAR                                                          	(~GGC_REG_PAD_REG7_REG__PIN2_1_MASK)

/* Field PD_1 definition */
#define GGC_REG_PAD_REG7_REG__PD_1_POS                                                              	11
#define GGC_REG_PAD_REG7_REG__PD_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG7_REG__PD_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG7_REG__PD_1_POS)
#define GGC_REG_PAD_REG7_REG__PD_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG7_REG__PD_1_POS)
#define GGC_REG_PAD_REG7_REG__PD_1_CLEAR                                                            	(~GGC_REG_PAD_REG7_REG__PD_1_MASK)

/* Field PU_1 definition */
#define GGC_REG_PAD_REG7_REG__PU_1_POS                                                              	12
#define GGC_REG_PAD_REG7_REG__PU_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG7_REG__PU_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG7_REG__PU_1_POS)
#define GGC_REG_PAD_REG7_REG__PU_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG7_REG__PU_1_POS)
#define GGC_REG_PAD_REG7_REG__PU_1_CLEAR                                                            	(~GGC_REG_PAD_REG7_REG__PU_1_MASK)

/* Field SMT_1 definition */
#define GGC_REG_PAD_REG7_REG__SMT_1_POS                                                             	13
#define GGC_REG_PAD_REG7_REG__SMT_1_WIDTH                                                           	1
#define GGC_REG_PAD_REG7_REG__SMT_1_MASK                                                            	(0x1 << GGC_REG_PAD_REG7_REG__SMT_1_POS)
#define GGC_REG_PAD_REG7_REG__SMT_1_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG7_REG__SMT_1_POS)
#define GGC_REG_PAD_REG7_REG__SMT_1_CLEAR                                                           	(~GGC_REG_PAD_REG7_REG__SMT_1_MASK)

/* Field PAD_CFG_RSVD_1 definition */
#define GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_1_POS                                                    	14
#define GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_1_WIDTH                                                  	2
#define GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_1_MASK                                                   	(0x3 << GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_1_POS)
#define GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_1_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_1_POS)
#define GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_1_CLEAR                                                  	(~GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_1_MASK)

/* Field IE_2 definition */
#define GGC_REG_PAD_REG7_REG__IE_2_POS                                                              	16
#define GGC_REG_PAD_REG7_REG__IE_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG7_REG__IE_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG7_REG__IE_2_POS)
#define GGC_REG_PAD_REG7_REG__IE_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG7_REG__IE_2_POS)
#define GGC_REG_PAD_REG7_REG__IE_2_CLEAR                                                            	(~GGC_REG_PAD_REG7_REG__IE_2_MASK)

/* Field PIN1_2 definition */
#define GGC_REG_PAD_REG7_REG__PIN1_2_POS                                                            	17
#define GGC_REG_PAD_REG7_REG__PIN1_2_WIDTH                                                          	1
#define GGC_REG_PAD_REG7_REG__PIN1_2_MASK                                                           	(0x1 << GGC_REG_PAD_REG7_REG__PIN1_2_POS)
#define GGC_REG_PAD_REG7_REG__PIN1_2_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG7_REG__PIN1_2_POS)
#define GGC_REG_PAD_REG7_REG__PIN1_2_CLEAR                                                          	(~GGC_REG_PAD_REG7_REG__PIN1_2_MASK)

/* Field PIN2_2 definition */
#define GGC_REG_PAD_REG7_REG__PIN2_2_POS                                                            	18
#define GGC_REG_PAD_REG7_REG__PIN2_2_WIDTH                                                          	1
#define GGC_REG_PAD_REG7_REG__PIN2_2_MASK                                                           	(0x1 << GGC_REG_PAD_REG7_REG__PIN2_2_POS)
#define GGC_REG_PAD_REG7_REG__PIN2_2_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG7_REG__PIN2_2_POS)
#define GGC_REG_PAD_REG7_REG__PIN2_2_CLEAR                                                          	(~GGC_REG_PAD_REG7_REG__PIN2_2_MASK)

/* Field PD_2 definition */
#define GGC_REG_PAD_REG7_REG__PD_2_POS                                                              	19
#define GGC_REG_PAD_REG7_REG__PD_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG7_REG__PD_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG7_REG__PD_2_POS)
#define GGC_REG_PAD_REG7_REG__PD_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG7_REG__PD_2_POS)
#define GGC_REG_PAD_REG7_REG__PD_2_CLEAR                                                            	(~GGC_REG_PAD_REG7_REG__PD_2_MASK)

/* Field PU_2 definition */
#define GGC_REG_PAD_REG7_REG__PU_2_POS                                                              	20
#define GGC_REG_PAD_REG7_REG__PU_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG7_REG__PU_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG7_REG__PU_2_POS)
#define GGC_REG_PAD_REG7_REG__PU_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG7_REG__PU_2_POS)
#define GGC_REG_PAD_REG7_REG__PU_2_CLEAR                                                            	(~GGC_REG_PAD_REG7_REG__PU_2_MASK)

/* Field SMT_2 definition */
#define GGC_REG_PAD_REG7_REG__SMT_2_POS                                                             	21
#define GGC_REG_PAD_REG7_REG__SMT_2_WIDTH                                                           	1
#define GGC_REG_PAD_REG7_REG__SMT_2_MASK                                                            	(0x1 << GGC_REG_PAD_REG7_REG__SMT_2_POS)
#define GGC_REG_PAD_REG7_REG__SMT_2_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG7_REG__SMT_2_POS)
#define GGC_REG_PAD_REG7_REG__SMT_2_CLEAR                                                           	(~GGC_REG_PAD_REG7_REG__SMT_2_MASK)

/* Field PAD_CFG_RSVD_2 definition */
#define GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_2_POS                                                    	22
#define GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_2_WIDTH                                                  	2
#define GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_2_MASK                                                   	(0x3 << GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_2_POS)
#define GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_2_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_2_POS)
#define GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_2_CLEAR                                                  	(~GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_2_MASK)

/* Field IE_3 definition */
#define GGC_REG_PAD_REG7_REG__IE_3_POS                                                              	24
#define GGC_REG_PAD_REG7_REG__IE_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG7_REG__IE_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG7_REG__IE_3_POS)
#define GGC_REG_PAD_REG7_REG__IE_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG7_REG__IE_3_POS)
#define GGC_REG_PAD_REG7_REG__IE_3_CLEAR                                                            	(~GGC_REG_PAD_REG7_REG__IE_3_MASK)

/* Field PIN1_3 definition */
#define GGC_REG_PAD_REG7_REG__PIN1_3_POS                                                            	25
#define GGC_REG_PAD_REG7_REG__PIN1_3_WIDTH                                                          	1
#define GGC_REG_PAD_REG7_REG__PIN1_3_MASK                                                           	(0x1 << GGC_REG_PAD_REG7_REG__PIN1_3_POS)
#define GGC_REG_PAD_REG7_REG__PIN1_3_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG7_REG__PIN1_3_POS)
#define GGC_REG_PAD_REG7_REG__PIN1_3_CLEAR                                                          	(~GGC_REG_PAD_REG7_REG__PIN1_3_MASK)

/* Field PIN2_3 definition */
#define GGC_REG_PAD_REG7_REG__PIN2_3_POS                                                            	26
#define GGC_REG_PAD_REG7_REG__PIN2_3_WIDTH                                                          	1
#define GGC_REG_PAD_REG7_REG__PIN2_3_MASK                                                           	(0x1 << GGC_REG_PAD_REG7_REG__PIN2_3_POS)
#define GGC_REG_PAD_REG7_REG__PIN2_3_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG7_REG__PIN2_3_POS)
#define GGC_REG_PAD_REG7_REG__PIN2_3_CLEAR                                                          	(~GGC_REG_PAD_REG7_REG__PIN2_3_MASK)

/* Field PD_3 definition */
#define GGC_REG_PAD_REG7_REG__PD_3_POS                                                              	27
#define GGC_REG_PAD_REG7_REG__PD_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG7_REG__PD_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG7_REG__PD_3_POS)
#define GGC_REG_PAD_REG7_REG__PD_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG7_REG__PD_3_POS)
#define GGC_REG_PAD_REG7_REG__PD_3_CLEAR                                                            	(~GGC_REG_PAD_REG7_REG__PD_3_MASK)

/* Field PU_3 definition */
#define GGC_REG_PAD_REG7_REG__PU_3_POS                                                              	28
#define GGC_REG_PAD_REG7_REG__PU_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG7_REG__PU_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG7_REG__PU_3_POS)
#define GGC_REG_PAD_REG7_REG__PU_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG7_REG__PU_3_POS)
#define GGC_REG_PAD_REG7_REG__PU_3_CLEAR                                                            	(~GGC_REG_PAD_REG7_REG__PU_3_MASK)

/* Field SMT_3 definition */
#define GGC_REG_PAD_REG7_REG__SMT_3_POS                                                             	29
#define GGC_REG_PAD_REG7_REG__SMT_3_WIDTH                                                           	1
#define GGC_REG_PAD_REG7_REG__SMT_3_MASK                                                            	(0x1 << GGC_REG_PAD_REG7_REG__SMT_3_POS)
#define GGC_REG_PAD_REG7_REG__SMT_3_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG7_REG__SMT_3_POS)
#define GGC_REG_PAD_REG7_REG__SMT_3_CLEAR                                                           	(~GGC_REG_PAD_REG7_REG__SMT_3_MASK)

/* Field PAD_CFG_RSVD_3 definition */
#define GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_3_POS                                                    	30
#define GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_3_WIDTH                                                  	2
#define GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_3_MASK                                                   	(0x3 << GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_3_POS)
#define GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_3_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_3_POS)
#define GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_3_CLEAR                                                  	(~GGC_REG_PAD_REG7_REG__PAD_CFG_RSVD_3_MASK)

/* Register GGC_REG_RESET_CFG */
#define GGC_REG_RESET_CFG_OFFSET                                                                    	0x00000030
#define GGC_REG_RESET_CFG_SIZE                                                                      	0x32

/* Field USB_PHY_RSTN definition */
#define GGC_REG_RESET_CFG__USB_PHY_RSTN_POS                                                         	0
#define GGC_REG_RESET_CFG__USB_PHY_RSTN_WIDTH                                                       	1
#define GGC_REG_RESET_CFG__USB_PHY_RSTN_MASK                                                        	(0x1 << GGC_REG_RESET_CFG__USB_PHY_RSTN_POS)
#define GGC_REG_RESET_CFG__USB_PHY_RSTN_SET(x)                                                      	(((x) & 0x1) << GGC_REG_RESET_CFG__USB_PHY_RSTN_POS)
#define GGC_REG_RESET_CFG__USB_PHY_RSTN_CLEAR                                                       	(~GGC_REG_RESET_CFG__USB_PHY_RSTN_MASK)

/* Field USB_CORE_RSTN definition */
#define GGC_REG_RESET_CFG__USB_CORE_RSTN_POS                                                        	1
#define GGC_REG_RESET_CFG__USB_CORE_RSTN_WIDTH                                                      	1
#define GGC_REG_RESET_CFG__USB_CORE_RSTN_MASK                                                       	(0x1 << GGC_REG_RESET_CFG__USB_CORE_RSTN_POS)
#define GGC_REG_RESET_CFG__USB_CORE_RSTN_SET(x)                                                     	(((x) & 0x1) << GGC_REG_RESET_CFG__USB_CORE_RSTN_POS)
#define GGC_REG_RESET_CFG__USB_CORE_RSTN_CLEAR                                                      	(~GGC_REG_RESET_CFG__USB_CORE_RSTN_MASK)

/* Field USB_AHB_RSTN definition */
#define GGC_REG_RESET_CFG__USB_AHB_RSTN_POS                                                         	2
#define GGC_REG_RESET_CFG__USB_AHB_RSTN_WIDTH                                                       	1
#define GGC_REG_RESET_CFG__USB_AHB_RSTN_MASK                                                        	(0x1 << GGC_REG_RESET_CFG__USB_AHB_RSTN_POS)
#define GGC_REG_RESET_CFG__USB_AHB_RSTN_SET(x)                                                      	(((x) & 0x1) << GGC_REG_RESET_CFG__USB_AHB_RSTN_POS)
#define GGC_REG_RESET_CFG__USB_AHB_RSTN_CLEAR                                                       	(~GGC_REG_RESET_CFG__USB_AHB_RSTN_MASK)

/* Field NPU_RSTN definition */
#define GGC_REG_RESET_CFG__NPU_RSTN_POS                                                             	3
#define GGC_REG_RESET_CFG__NPU_RSTN_WIDTH                                                           	1
#define GGC_REG_RESET_CFG__NPU_RSTN_MASK                                                            	(0x1 << GGC_REG_RESET_CFG__NPU_RSTN_POS)
#define GGC_REG_RESET_CFG__NPU_RSTN_SET(x)                                                          	(((x) & 0x1) << GGC_REG_RESET_CFG__NPU_RSTN_POS)
#define GGC_REG_RESET_CFG__NPU_RSTN_CLEAR                                                           	(~GGC_REG_RESET_CFG__NPU_RSTN_MASK)

/* Field SDIO_RSTN definition */
#define GGC_REG_RESET_CFG__SDIO_RSTN_POS                                                            	4
#define GGC_REG_RESET_CFG__SDIO_RSTN_WIDTH                                                          	1
#define GGC_REG_RESET_CFG__SDIO_RSTN_MASK                                                           	(0x1 << GGC_REG_RESET_CFG__SDIO_RSTN_POS)
#define GGC_REG_RESET_CFG__SDIO_RSTN_SET(x)                                                         	(((x) & 0x1) << GGC_REG_RESET_CFG__SDIO_RSTN_POS)
#define GGC_REG_RESET_CFG__SDIO_RSTN_CLEAR                                                          	(~GGC_REG_RESET_CFG__SDIO_RSTN_MASK)

/* Field SET_USB_SS_RST definition */
#define GGC_REG_RESET_CFG__SET_USB_SS_RST_POS                                                       	5
#define GGC_REG_RESET_CFG__SET_USB_SS_RST_WIDTH                                                     	1
#define GGC_REG_RESET_CFG__SET_USB_SS_RST_MASK                                                      	(0x1 << GGC_REG_RESET_CFG__SET_USB_SS_RST_POS)
#define GGC_REG_RESET_CFG__SET_USB_SS_RST_SET(x)                                                    	(((x) & 0x1) << GGC_REG_RESET_CFG__SET_USB_SS_RST_POS)
#define GGC_REG_RESET_CFG__SET_USB_SS_RST_CLEAR                                                     	(~GGC_REG_RESET_CFG__SET_USB_SS_RST_MASK)

/* Field SET_PERIPH_RST definition */
#define GGC_REG_RESET_CFG__SET_PERIPH_RST_POS                                                       	6
#define GGC_REG_RESET_CFG__SET_PERIPH_RST_WIDTH                                                     	1
#define GGC_REG_RESET_CFG__SET_PERIPH_RST_MASK                                                      	(0x1 << GGC_REG_RESET_CFG__SET_PERIPH_RST_POS)
#define GGC_REG_RESET_CFG__SET_PERIPH_RST_SET(x)                                                    	(((x) & 0x1) << GGC_REG_RESET_CFG__SET_PERIPH_RST_POS)
#define GGC_REG_RESET_CFG__SET_PERIPH_RST_CLEAR                                                     	(~GGC_REG_RESET_CFG__SET_PERIPH_RST_MASK)

/* Field SET_MCU_SW_RST definition */
#define GGC_REG_RESET_CFG__SET_MCU_SW_RST_POS                                                       	7
#define GGC_REG_RESET_CFG__SET_MCU_SW_RST_WIDTH                                                     	1
#define GGC_REG_RESET_CFG__SET_MCU_SW_RST_MASK                                                      	(0x1 << GGC_REG_RESET_CFG__SET_MCU_SW_RST_POS)
#define GGC_REG_RESET_CFG__SET_MCU_SW_RST_SET(x)                                                    	(((x) & 0x1) << GGC_REG_RESET_CFG__SET_MCU_SW_RST_POS)
#define GGC_REG_RESET_CFG__SET_MCU_SW_RST_CLEAR                                                     	(~GGC_REG_RESET_CFG__SET_MCU_SW_RST_MASK)

/* Field RESET_CFG_RSVD1 definition */
#define GGC_REG_RESET_CFG__RESET_CFG_RSVD1_POS                                                      	8
#define GGC_REG_RESET_CFG__RESET_CFG_RSVD1_WIDTH                                                    	1
#define GGC_REG_RESET_CFG__RESET_CFG_RSVD1_MASK                                                     	(0x1 << GGC_REG_RESET_CFG__RESET_CFG_RSVD1_POS)
#define GGC_REG_RESET_CFG__RESET_CFG_RSVD1_SET(x)                                                   	(((x) & 0x1) << GGC_REG_RESET_CFG__RESET_CFG_RSVD1_POS)
#define GGC_REG_RESET_CFG__RESET_CFG_RSVD1_CLEAR                                                    	(~GGC_REG_RESET_CFG__RESET_CFG_RSVD1_MASK)

/* Field I2C_PRSTN definition */
#define GGC_REG_RESET_CFG__I2C_PRSTN_POS                                                            	9
#define GGC_REG_RESET_CFG__I2C_PRSTN_WIDTH                                                          	1
#define GGC_REG_RESET_CFG__I2C_PRSTN_MASK                                                           	(0x1 << GGC_REG_RESET_CFG__I2C_PRSTN_POS)
#define GGC_REG_RESET_CFG__I2C_PRSTN_SET(x)                                                         	(((x) & 0x1) << GGC_REG_RESET_CFG__I2C_PRSTN_POS)
#define GGC_REG_RESET_CFG__I2C_PRSTN_CLEAR                                                          	(~GGC_REG_RESET_CFG__I2C_PRSTN_MASK)

/* Field I2C_SRSTN definition */
#define GGC_REG_RESET_CFG__I2C_SRSTN_POS                                                            	10
#define GGC_REG_RESET_CFG__I2C_SRSTN_WIDTH                                                          	1
#define GGC_REG_RESET_CFG__I2C_SRSTN_MASK                                                           	(0x1 << GGC_REG_RESET_CFG__I2C_SRSTN_POS)
#define GGC_REG_RESET_CFG__I2C_SRSTN_SET(x)                                                         	(((x) & 0x1) << GGC_REG_RESET_CFG__I2C_SRSTN_POS)
#define GGC_REG_RESET_CFG__I2C_SRSTN_CLEAR                                                          	(~GGC_REG_RESET_CFG__I2C_SRSTN_MASK)

/* Field I2S_PRSTN definition */
#define GGC_REG_RESET_CFG__I2S_PRSTN_POS                                                            	11
#define GGC_REG_RESET_CFG__I2S_PRSTN_WIDTH                                                          	1
#define GGC_REG_RESET_CFG__I2S_PRSTN_MASK                                                           	(0x1 << GGC_REG_RESET_CFG__I2S_PRSTN_POS)
#define GGC_REG_RESET_CFG__I2S_PRSTN_SET(x)                                                         	(((x) & 0x1) << GGC_REG_RESET_CFG__I2S_PRSTN_POS)
#define GGC_REG_RESET_CFG__I2S_PRSTN_CLEAR                                                          	(~GGC_REG_RESET_CFG__I2S_PRSTN_MASK)

/* Field I2S_RX_PRSTN definition */
#define GGC_REG_RESET_CFG__I2S_RX_PRSTN_POS                                                         	12
#define GGC_REG_RESET_CFG__I2S_RX_PRSTN_WIDTH                                                       	4
#define GGC_REG_RESET_CFG__I2S_RX_PRSTN_MASK                                                        	(0xf << GGC_REG_RESET_CFG__I2S_RX_PRSTN_POS)
#define GGC_REG_RESET_CFG__I2S_RX_PRSTN_SET(x)                                                      	(((x) & 0xf) << GGC_REG_RESET_CFG__I2S_RX_PRSTN_POS)
#define GGC_REG_RESET_CFG__I2S_RX_PRSTN_CLEAR                                                       	(~GGC_REG_RESET_CFG__I2S_RX_PRSTN_MASK)

/* Field I2S_TX_PRSTN definition */
#define GGC_REG_RESET_CFG__I2S_TX_PRSTN_POS                                                         	16
#define GGC_REG_RESET_CFG__I2S_TX_PRSTN_WIDTH                                                       	4
#define GGC_REG_RESET_CFG__I2S_TX_PRSTN_MASK                                                        	(0xf << GGC_REG_RESET_CFG__I2S_TX_PRSTN_POS)
#define GGC_REG_RESET_CFG__I2S_TX_PRSTN_SET(x)                                                      	(((x) & 0xf) << GGC_REG_RESET_CFG__I2S_TX_PRSTN_POS)
#define GGC_REG_RESET_CFG__I2S_TX_PRSTN_CLEAR                                                       	(~GGC_REG_RESET_CFG__I2S_TX_PRSTN_MASK)

/* Field I2S_RX_SRSTN definition */
#define GGC_REG_RESET_CFG__I2S_RX_SRSTN_POS                                                         	20
#define GGC_REG_RESET_CFG__I2S_RX_SRSTN_WIDTH                                                       	1
#define GGC_REG_RESET_CFG__I2S_RX_SRSTN_MASK                                                        	(0x1 << GGC_REG_RESET_CFG__I2S_RX_SRSTN_POS)
#define GGC_REG_RESET_CFG__I2S_RX_SRSTN_SET(x)                                                      	(((x) & 0x1) << GGC_REG_RESET_CFG__I2S_RX_SRSTN_POS)
#define GGC_REG_RESET_CFG__I2S_RX_SRSTN_CLEAR                                                       	(~GGC_REG_RESET_CFG__I2S_RX_SRSTN_MASK)

/* Field I2S_TX_SRSTN definition */
#define GGC_REG_RESET_CFG__I2S_TX_SRSTN_POS                                                         	21
#define GGC_REG_RESET_CFG__I2S_TX_SRSTN_WIDTH                                                       	1
#define GGC_REG_RESET_CFG__I2S_TX_SRSTN_MASK                                                        	(0x1 << GGC_REG_RESET_CFG__I2S_TX_SRSTN_POS)
#define GGC_REG_RESET_CFG__I2S_TX_SRSTN_SET(x)                                                      	(((x) & 0x1) << GGC_REG_RESET_CFG__I2S_TX_SRSTN_POS)
#define GGC_REG_RESET_CFG__I2S_TX_SRSTN_CLEAR                                                       	(~GGC_REG_RESET_CFG__I2S_TX_SRSTN_MASK)

/* Field AUX_PRSTN definition */
#define GGC_REG_RESET_CFG__AUX_PRSTN_POS                                                            	22
#define GGC_REG_RESET_CFG__AUX_PRSTN_WIDTH                                                          	1
#define GGC_REG_RESET_CFG__AUX_PRSTN_MASK                                                           	(0x1 << GGC_REG_RESET_CFG__AUX_PRSTN_POS)
#define GGC_REG_RESET_CFG__AUX_PRSTN_SET(x)                                                         	(((x) & 0x1) << GGC_REG_RESET_CFG__AUX_PRSTN_POS)
#define GGC_REG_RESET_CFG__AUX_PRSTN_CLEAR                                                          	(~GGC_REG_RESET_CFG__AUX_PRSTN_MASK)

/* Field CSHL_PRSTN definition */
#define GGC_REG_RESET_CFG__CSHL_PRSTN_POS                                                           	23
#define GGC_REG_RESET_CFG__CSHL_PRSTN_WIDTH                                                         	1
#define GGC_REG_RESET_CFG__CSHL_PRSTN_MASK                                                          	(0x1 << GGC_REG_RESET_CFG__CSHL_PRSTN_POS)
#define GGC_REG_RESET_CFG__CSHL_PRSTN_SET(x)                                                        	(((x) & 0x1) << GGC_REG_RESET_CFG__CSHL_PRSTN_POS)
#define GGC_REG_RESET_CFG__CSHL_PRSTN_CLEAR                                                         	(~GGC_REG_RESET_CFG__CSHL_PRSTN_MASK)

/* Field ROSC_PRSTN definition */
#define GGC_REG_RESET_CFG__ROSC_PRSTN_POS                                                           	24
#define GGC_REG_RESET_CFG__ROSC_PRSTN_WIDTH                                                         	1
#define GGC_REG_RESET_CFG__ROSC_PRSTN_MASK                                                          	(0x1 << GGC_REG_RESET_CFG__ROSC_PRSTN_POS)
#define GGC_REG_RESET_CFG__ROSC_PRSTN_SET(x)                                                        	(((x) & 0x1) << GGC_REG_RESET_CFG__ROSC_PRSTN_POS)
#define GGC_REG_RESET_CFG__ROSC_PRSTN_CLEAR                                                         	(~GGC_REG_RESET_CFG__ROSC_PRSTN_MASK)

/* Register GGC_REG_CLK_CTL0 */
#define GGC_REG_CLK_CTL0_OFFSET                                                                     	0x00000034
#define GGC_REG_CLK_CTL0_SIZE                                                                       	0x32

/* Field CORE_NPU_CLK_EN definition */
#define GGC_REG_CLK_CTL0__CORE_NPU_CLK_EN_POS                                                       	0
#define GGC_REG_CLK_CTL0__CORE_NPU_CLK_EN_WIDTH                                                     	1
#define GGC_REG_CLK_CTL0__CORE_NPU_CLK_EN_MASK                                                      	(0x1 << GGC_REG_CLK_CTL0__CORE_NPU_CLK_EN_POS)
#define GGC_REG_CLK_CTL0__CORE_NPU_CLK_EN_SET(x)                                                    	(((x) & 0x1) << GGC_REG_CLK_CTL0__CORE_NPU_CLK_EN_POS)
#define GGC_REG_CLK_CTL0__CORE_NPU_CLK_EN_CLEAR                                                     	(~GGC_REG_CLK_CTL0__CORE_NPU_CLK_EN_MASK)

/* Field CFG_I2S_CLK_EN definition */
#define GGC_REG_CLK_CTL0__CFG_I2S_CLK_EN_POS                                                        	1
#define GGC_REG_CLK_CTL0__CFG_I2S_CLK_EN_WIDTH                                                      	1
#define GGC_REG_CLK_CTL0__CFG_I2S_CLK_EN_MASK                                                       	(0x1 << GGC_REG_CLK_CTL0__CFG_I2S_CLK_EN_POS)
#define GGC_REG_CLK_CTL0__CFG_I2S_CLK_EN_SET(x)                                                     	(((x) & 0x1) << GGC_REG_CLK_CTL0__CFG_I2S_CLK_EN_POS)
#define GGC_REG_CLK_CTL0__CFG_I2S_CLK_EN_CLEAR                                                      	(~GGC_REG_CLK_CTL0__CFG_I2S_CLK_EN_MASK)

/* Field CFG_I2C_CLK_EN definition */
#define GGC_REG_CLK_CTL0__CFG_I2C_CLK_EN_POS                                                        	2
#define GGC_REG_CLK_CTL0__CFG_I2C_CLK_EN_WIDTH                                                      	1
#define GGC_REG_CLK_CTL0__CFG_I2C_CLK_EN_MASK                                                       	(0x1 << GGC_REG_CLK_CTL0__CFG_I2C_CLK_EN_POS)
#define GGC_REG_CLK_CTL0__CFG_I2C_CLK_EN_SET(x)                                                     	(((x) & 0x1) << GGC_REG_CLK_CTL0__CFG_I2C_CLK_EN_POS)
#define GGC_REG_CLK_CTL0__CFG_I2C_CLK_EN_CLEAR                                                      	(~GGC_REG_CLK_CTL0__CFG_I2C_CLK_EN_MASK)

/* Field CORE_USB_CLK_EN definition */
#define GGC_REG_CLK_CTL0__CORE_USB_CLK_EN_POS                                                       	3
#define GGC_REG_CLK_CTL0__CORE_USB_CLK_EN_WIDTH                                                     	1
#define GGC_REG_CLK_CTL0__CORE_USB_CLK_EN_MASK                                                      	(0x1 << GGC_REG_CLK_CTL0__CORE_USB_CLK_EN_POS)
#define GGC_REG_CLK_CTL0__CORE_USB_CLK_EN_SET(x)                                                    	(((x) & 0x1) << GGC_REG_CLK_CTL0__CORE_USB_CLK_EN_POS)
#define GGC_REG_CLK_CTL0__CORE_USB_CLK_EN_CLEAR                                                     	(~GGC_REG_CLK_CTL0__CORE_USB_CLK_EN_MASK)

/* Field CFG_USB2_CLK_EN definition */
#define GGC_REG_CLK_CTL0__CFG_USB2_CLK_EN_POS                                                       	4
#define GGC_REG_CLK_CTL0__CFG_USB2_CLK_EN_WIDTH                                                     	1
#define GGC_REG_CLK_CTL0__CFG_USB2_CLK_EN_MASK                                                      	(0x1 << GGC_REG_CLK_CTL0__CFG_USB2_CLK_EN_POS)
#define GGC_REG_CLK_CTL0__CFG_USB2_CLK_EN_SET(x)                                                    	(((x) & 0x1) << GGC_REG_CLK_CTL0__CFG_USB2_CLK_EN_POS)
#define GGC_REG_CLK_CTL0__CFG_USB2_CLK_EN_CLEAR                                                     	(~GGC_REG_CLK_CTL0__CFG_USB2_CLK_EN_MASK)

/* Field CFG_AUX_CLK_EN definition */
#define GGC_REG_CLK_CTL0__CFG_AUX_CLK_EN_POS                                                        	5
#define GGC_REG_CLK_CTL0__CFG_AUX_CLK_EN_WIDTH                                                      	1
#define GGC_REG_CLK_CTL0__CFG_AUX_CLK_EN_MASK                                                       	(0x1 << GGC_REG_CLK_CTL0__CFG_AUX_CLK_EN_POS)
#define GGC_REG_CLK_CTL0__CFG_AUX_CLK_EN_SET(x)                                                     	(((x) & 0x1) << GGC_REG_CLK_CTL0__CFG_AUX_CLK_EN_POS)
#define GGC_REG_CLK_CTL0__CFG_AUX_CLK_EN_CLEAR                                                      	(~GGC_REG_CLK_CTL0__CFG_AUX_CLK_EN_MASK)

/* Field CLK_CTL0_RSVD0 definition */
#define GGC_REG_CLK_CTL0__CLK_CTL0_RSVD0_POS                                                        	6
#define GGC_REG_CLK_CTL0__CLK_CTL0_RSVD0_WIDTH                                                      	2
#define GGC_REG_CLK_CTL0__CLK_CTL0_RSVD0_MASK                                                       	(0x3 << GGC_REG_CLK_CTL0__CLK_CTL0_RSVD0_POS)
#define GGC_REG_CLK_CTL0__CLK_CTL0_RSVD0_SET(x)                                                     	(((x) & 0x3) << GGC_REG_CLK_CTL0__CLK_CTL0_RSVD0_POS)
#define GGC_REG_CLK_CTL0__CLK_CTL0_RSVD0_CLEAR                                                      	(~GGC_REG_CLK_CTL0__CLK_CTL0_RSVD0_MASK)

/* Field WL_CLK_REQ definition */
#define GGC_REG_CLK_CTL0__WL_CLK_REQ_POS                                                            	8
#define GGC_REG_CLK_CTL0__WL_CLK_REQ_WIDTH                                                          	1
#define GGC_REG_CLK_CTL0__WL_CLK_REQ_MASK                                                           	(0x1 << GGC_REG_CLK_CTL0__WL_CLK_REQ_POS)
#define GGC_REG_CLK_CTL0__WL_CLK_REQ_SET(x)                                                         	(((x) & 0x1) << GGC_REG_CLK_CTL0__WL_CLK_REQ_POS)
#define GGC_REG_CLK_CTL0__WL_CLK_REQ_CLEAR                                                          	(~GGC_REG_CLK_CTL0__WL_CLK_REQ_MASK)

/* Field BLE_CLK_REQ definition */
#define GGC_REG_CLK_CTL0__BLE_CLK_REQ_POS                                                           	9
#define GGC_REG_CLK_CTL0__BLE_CLK_REQ_WIDTH                                                         	1
#define GGC_REG_CLK_CTL0__BLE_CLK_REQ_MASK                                                          	(0x1 << GGC_REG_CLK_CTL0__BLE_CLK_REQ_POS)
#define GGC_REG_CLK_CTL0__BLE_CLK_REQ_SET(x)                                                        	(((x) & 0x1) << GGC_REG_CLK_CTL0__BLE_CLK_REQ_POS)
#define GGC_REG_CLK_CTL0__BLE_CLK_REQ_CLEAR                                                         	(~GGC_REG_CLK_CTL0__BLE_CLK_REQ_MASK)

/* Field AXI_CLK_REQ definition */
#define GGC_REG_CLK_CTL0__AXI_CLK_REQ_POS                                                           	10
#define GGC_REG_CLK_CTL0__AXI_CLK_REQ_WIDTH                                                         	1
#define GGC_REG_CLK_CTL0__AXI_CLK_REQ_MASK                                                          	(0x1 << GGC_REG_CLK_CTL0__AXI_CLK_REQ_POS)
#define GGC_REG_CLK_CTL0__AXI_CLK_REQ_SET(x)                                                        	(((x) & 0x1) << GGC_REG_CLK_CTL0__AXI_CLK_REQ_POS)
#define GGC_REG_CLK_CTL0__AXI_CLK_REQ_CLEAR                                                         	(~GGC_REG_CLK_CTL0__AXI_CLK_REQ_MASK)

/* Field CFG_CSHL_CLK_EN definition */
#define GGC_REG_CLK_CTL0__CFG_CSHL_CLK_EN_POS                                                       	11
#define GGC_REG_CLK_CTL0__CFG_CSHL_CLK_EN_WIDTH                                                     	1
#define GGC_REG_CLK_CTL0__CFG_CSHL_CLK_EN_MASK                                                      	(0x1 << GGC_REG_CLK_CTL0__CFG_CSHL_CLK_EN_POS)
#define GGC_REG_CLK_CTL0__CFG_CSHL_CLK_EN_SET(x)                                                    	(((x) & 0x1) << GGC_REG_CLK_CTL0__CFG_CSHL_CLK_EN_POS)
#define GGC_REG_CLK_CTL0__CFG_CSHL_CLK_EN_CLEAR                                                     	(~GGC_REG_CLK_CTL0__CFG_CSHL_CLK_EN_MASK)

/* Field CFG_ROSC_CLK_EN definition */
#define GGC_REG_CLK_CTL0__CFG_ROSC_CLK_EN_POS                                                       	12
#define GGC_REG_CLK_CTL0__CFG_ROSC_CLK_EN_WIDTH                                                     	1
#define GGC_REG_CLK_CTL0__CFG_ROSC_CLK_EN_MASK                                                      	(0x1 << GGC_REG_CLK_CTL0__CFG_ROSC_CLK_EN_POS)
#define GGC_REG_CLK_CTL0__CFG_ROSC_CLK_EN_SET(x)                                                    	(((x) & 0x1) << GGC_REG_CLK_CTL0__CFG_ROSC_CLK_EN_POS)
#define GGC_REG_CLK_CTL0__CFG_ROSC_CLK_EN_CLEAR                                                     	(~GGC_REG_CLK_CTL0__CFG_ROSC_CLK_EN_MASK)

/* Field XTAL_ROSC_CLK_EN definition */
#define GGC_REG_CLK_CTL0__XTAL_ROSC_CLK_EN_POS                                                      	13
#define GGC_REG_CLK_CTL0__XTAL_ROSC_CLK_EN_WIDTH                                                    	1
#define GGC_REG_CLK_CTL0__XTAL_ROSC_CLK_EN_MASK                                                     	(0x1 << GGC_REG_CLK_CTL0__XTAL_ROSC_CLK_EN_POS)
#define GGC_REG_CLK_CTL0__XTAL_ROSC_CLK_EN_SET(x)                                                   	(((x) & 0x1) << GGC_REG_CLK_CTL0__XTAL_ROSC_CLK_EN_POS)
#define GGC_REG_CLK_CTL0__XTAL_ROSC_CLK_EN_CLEAR                                                    	(~GGC_REG_CLK_CTL0__XTAL_ROSC_CLK_EN_MASK)

/* Register GGC_REG_CLK_CTL1 */
#define GGC_REG_CLK_CTL1_OFFSET                                                                     	0x00000038
#define GGC_REG_CLK_CTL1_SIZE                                                                       	0x32

/* Field CORE_I2S_CLK_EN definition */
#define GGC_REG_CLK_CTL1__CORE_I2S_CLK_EN_POS                                                       	0
#define GGC_REG_CLK_CTL1__CORE_I2S_CLK_EN_WIDTH                                                     	1
#define GGC_REG_CLK_CTL1__CORE_I2S_CLK_EN_MASK                                                      	(0x1 << GGC_REG_CLK_CTL1__CORE_I2S_CLK_EN_POS)
#define GGC_REG_CLK_CTL1__CORE_I2S_CLK_EN_SET(x)                                                    	(((x) & 0x1) << GGC_REG_CLK_CTL1__CORE_I2S_CLK_EN_POS)
#define GGC_REG_CLK_CTL1__CORE_I2S_CLK_EN_CLEAR                                                     	(~GGC_REG_CLK_CTL1__CORE_I2S_CLK_EN_MASK)

/* Field CORE_I2S_CLKDIV_CHG definition */
#define GGC_REG_CLK_CTL1__CORE_I2S_CLKDIV_CHG_POS                                                   	1
#define GGC_REG_CLK_CTL1__CORE_I2S_CLKDIV_CHG_WIDTH                                                 	1
#define GGC_REG_CLK_CTL1__CORE_I2S_CLKDIV_CHG_MASK                                                  	(0x1 << GGC_REG_CLK_CTL1__CORE_I2S_CLKDIV_CHG_POS)
#define GGC_REG_CLK_CTL1__CORE_I2S_CLKDIV_CHG_SET(x)                                                	(((x) & 0x1) << GGC_REG_CLK_CTL1__CORE_I2S_CLKDIV_CHG_POS)
#define GGC_REG_CLK_CTL1__CORE_I2S_CLKDIV_CHG_CLEAR                                                 	(~GGC_REG_CLK_CTL1__CORE_I2S_CLKDIV_CHG_MASK)

/* Field CORE_I2S_CLKDIV_CTRL definition */
#define GGC_REG_CLK_CTL1__CORE_I2S_CLKDIV_CTRL_POS                                                  	2
#define GGC_REG_CLK_CTL1__CORE_I2S_CLKDIV_CTRL_WIDTH                                                	7
#define GGC_REG_CLK_CTL1__CORE_I2S_CLKDIV_CTRL_MASK                                                 	(0x7f << GGC_REG_CLK_CTL1__CORE_I2S_CLKDIV_CTRL_POS)
#define GGC_REG_CLK_CTL1__CORE_I2S_CLKDIV_CTRL_SET(x)                                               	(((x) & 0x7f) << GGC_REG_CLK_CTL1__CORE_I2S_CLKDIV_CTRL_POS)
#define GGC_REG_CLK_CTL1__CORE_I2S_CLKDIV_CTRL_CLEAR                                                	(~GGC_REG_CLK_CTL1__CORE_I2S_CLKDIV_CTRL_MASK)

/* Field CLK_CTL1_RSVD0 definition */
#define GGC_REG_CLK_CTL1__CLK_CTL1_RSVD0_POS                                                        	9
#define GGC_REG_CLK_CTL1__CLK_CTL1_RSVD0_WIDTH                                                      	7
#define GGC_REG_CLK_CTL1__CLK_CTL1_RSVD0_MASK                                                       	(0x7f << GGC_REG_CLK_CTL1__CLK_CTL1_RSVD0_POS)
#define GGC_REG_CLK_CTL1__CLK_CTL1_RSVD0_SET(x)                                                     	(((x) & 0x7f) << GGC_REG_CLK_CTL1__CLK_CTL1_RSVD0_POS)
#define GGC_REG_CLK_CTL1__CLK_CTL1_RSVD0_CLEAR                                                      	(~GGC_REG_CLK_CTL1__CLK_CTL1_RSVD0_MASK)

/* Field CORE_SDIO_CLK_EN definition */
#define GGC_REG_CLK_CTL1__CORE_SDIO_CLK_EN_POS                                                      	16
#define GGC_REG_CLK_CTL1__CORE_SDIO_CLK_EN_WIDTH                                                    	1
#define GGC_REG_CLK_CTL1__CORE_SDIO_CLK_EN_MASK                                                     	(0x1 << GGC_REG_CLK_CTL1__CORE_SDIO_CLK_EN_POS)
#define GGC_REG_CLK_CTL1__CORE_SDIO_CLK_EN_SET(x)                                                   	(((x) & 0x1) << GGC_REG_CLK_CTL1__CORE_SDIO_CLK_EN_POS)
#define GGC_REG_CLK_CTL1__CORE_SDIO_CLK_EN_CLEAR                                                    	(~GGC_REG_CLK_CTL1__CORE_SDIO_CLK_EN_MASK)

/* Field CORE_SDIO_CLKDIV_CHG definition */
#define GGC_REG_CLK_CTL1__CORE_SDIO_CLKDIV_CHG_POS                                                  	17
#define GGC_REG_CLK_CTL1__CORE_SDIO_CLKDIV_CHG_WIDTH                                                	1
#define GGC_REG_CLK_CTL1__CORE_SDIO_CLKDIV_CHG_MASK                                                 	(0x1 << GGC_REG_CLK_CTL1__CORE_SDIO_CLKDIV_CHG_POS)
#define GGC_REG_CLK_CTL1__CORE_SDIO_CLKDIV_CHG_SET(x)                                               	(((x) & 0x1) << GGC_REG_CLK_CTL1__CORE_SDIO_CLKDIV_CHG_POS)
#define GGC_REG_CLK_CTL1__CORE_SDIO_CLKDIV_CHG_CLEAR                                                	(~GGC_REG_CLK_CTL1__CORE_SDIO_CLKDIV_CHG_MASK)

/* Field CORE_SDIO_CLKDIV_CTRL definition */
#define GGC_REG_CLK_CTL1__CORE_SDIO_CLKDIV_CTRL_POS                                                 	18
#define GGC_REG_CLK_CTL1__CORE_SDIO_CLKDIV_CTRL_WIDTH                                               	5
#define GGC_REG_CLK_CTL1__CORE_SDIO_CLKDIV_CTRL_MASK                                                	(0x1f << GGC_REG_CLK_CTL1__CORE_SDIO_CLKDIV_CTRL_POS)
#define GGC_REG_CLK_CTL1__CORE_SDIO_CLKDIV_CTRL_SET(x)                                              	(((x) & 0x1f) << GGC_REG_CLK_CTL1__CORE_SDIO_CLKDIV_CTRL_POS)
#define GGC_REG_CLK_CTL1__CORE_SDIO_CLKDIV_CTRL_CLEAR                                               	(~GGC_REG_CLK_CTL1__CORE_SDIO_CLKDIV_CTRL_MASK)

/* Field CLK_CTL1_RSVD1 definition */
#define GGC_REG_CLK_CTL1__CLK_CTL1_RSVD1_POS                                                        	23
#define GGC_REG_CLK_CTL1__CLK_CTL1_RSVD1_WIDTH                                                      	1
#define GGC_REG_CLK_CTL1__CLK_CTL1_RSVD1_MASK                                                       	(0x1 << GGC_REG_CLK_CTL1__CLK_CTL1_RSVD1_POS)
#define GGC_REG_CLK_CTL1__CLK_CTL1_RSVD1_SET(x)                                                     	(((x) & 0x1) << GGC_REG_CLK_CTL1__CLK_CTL1_RSVD1_POS)
#define GGC_REG_CLK_CTL1__CLK_CTL1_RSVD1_CLEAR                                                      	(~GGC_REG_CLK_CTL1__CLK_CTL1_RSVD1_MASK)

/* Field CORE_I2C_CLK_EN definition */
#define GGC_REG_CLK_CTL1__CORE_I2C_CLK_EN_POS                                                       	24
#define GGC_REG_CLK_CTL1__CORE_I2C_CLK_EN_WIDTH                                                     	1
#define GGC_REG_CLK_CTL1__CORE_I2C_CLK_EN_MASK                                                      	(0x1 << GGC_REG_CLK_CTL1__CORE_I2C_CLK_EN_POS)
#define GGC_REG_CLK_CTL1__CORE_I2C_CLK_EN_SET(x)                                                    	(((x) & 0x1) << GGC_REG_CLK_CTL1__CORE_I2C_CLK_EN_POS)
#define GGC_REG_CLK_CTL1__CORE_I2C_CLK_EN_CLEAR                                                     	(~GGC_REG_CLK_CTL1__CORE_I2C_CLK_EN_MASK)

/* Field CORE_I2C_CLKDIV_CHG definition */
#define GGC_REG_CLK_CTL1__CORE_I2C_CLKDIV_CHG_POS                                                   	25
#define GGC_REG_CLK_CTL1__CORE_I2C_CLKDIV_CHG_WIDTH                                                 	1
#define GGC_REG_CLK_CTL1__CORE_I2C_CLKDIV_CHG_MASK                                                  	(0x1 << GGC_REG_CLK_CTL1__CORE_I2C_CLKDIV_CHG_POS)
#define GGC_REG_CLK_CTL1__CORE_I2C_CLKDIV_CHG_SET(x)                                                	(((x) & 0x1) << GGC_REG_CLK_CTL1__CORE_I2C_CLKDIV_CHG_POS)
#define GGC_REG_CLK_CTL1__CORE_I2C_CLKDIV_CHG_CLEAR                                                 	(~GGC_REG_CLK_CTL1__CORE_I2C_CLKDIV_CHG_MASK)

/* Field CORE_I2C_CLKDIV_CTRL definition */
#define GGC_REG_CLK_CTL1__CORE_I2C_CLKDIV_CTRL_POS                                                  	26
#define GGC_REG_CLK_CTL1__CORE_I2C_CLKDIV_CTRL_WIDTH                                                	5
#define GGC_REG_CLK_CTL1__CORE_I2C_CLKDIV_CTRL_MASK                                                 	(0x1f << GGC_REG_CLK_CTL1__CORE_I2C_CLKDIV_CTRL_POS)
#define GGC_REG_CLK_CTL1__CORE_I2C_CLKDIV_CTRL_SET(x)                                               	(((x) & 0x1f) << GGC_REG_CLK_CTL1__CORE_I2C_CLKDIV_CTRL_POS)
#define GGC_REG_CLK_CTL1__CORE_I2C_CLKDIV_CTRL_CLEAR                                                	(~GGC_REG_CLK_CTL1__CORE_I2C_CLKDIV_CTRL_MASK)

/* Register GGC_REG_CLK_CTL2 */
#define GGC_REG_CLK_CTL2_OFFSET                                                                     	0x0000003C
#define GGC_REG_CLK_CTL2_SIZE                                                                       	0x32

/* Field CORE_AUX_CLK_EN definition */
#define GGC_REG_CLK_CTL2__CORE_AUX_CLK_EN_POS                                                       	0
#define GGC_REG_CLK_CTL2__CORE_AUX_CLK_EN_WIDTH                                                     	1
#define GGC_REG_CLK_CTL2__CORE_AUX_CLK_EN_MASK                                                      	(0x1 << GGC_REG_CLK_CTL2__CORE_AUX_CLK_EN_POS)
#define GGC_REG_CLK_CTL2__CORE_AUX_CLK_EN_SET(x)                                                    	(((x) & 0x1) << GGC_REG_CLK_CTL2__CORE_AUX_CLK_EN_POS)
#define GGC_REG_CLK_CTL2__CORE_AUX_CLK_EN_CLEAR                                                     	(~GGC_REG_CLK_CTL2__CORE_AUX_CLK_EN_MASK)

/* Field CORE_AUX_CLKDIV_CHG definition */
#define GGC_REG_CLK_CTL2__CORE_AUX_CLKDIV_CHG_POS                                                   	1
#define GGC_REG_CLK_CTL2__CORE_AUX_CLKDIV_CHG_WIDTH                                                 	1
#define GGC_REG_CLK_CTL2__CORE_AUX_CLKDIV_CHG_MASK                                                  	(0x1 << GGC_REG_CLK_CTL2__CORE_AUX_CLKDIV_CHG_POS)
#define GGC_REG_CLK_CTL2__CORE_AUX_CLKDIV_CHG_SET(x)                                                	(((x) & 0x1) << GGC_REG_CLK_CTL2__CORE_AUX_CLKDIV_CHG_POS)
#define GGC_REG_CLK_CTL2__CORE_AUX_CLKDIV_CHG_CLEAR                                                 	(~GGC_REG_CLK_CTL2__CORE_AUX_CLKDIV_CHG_MASK)

/* Field CORE_AUX_CLKDIV_CTRL definition */
#define GGC_REG_CLK_CTL2__CORE_AUX_CLKDIV_CTRL_POS                                                  	2
#define GGC_REG_CLK_CTL2__CORE_AUX_CLKDIV_CTRL_WIDTH                                                	9
#define GGC_REG_CLK_CTL2__CORE_AUX_CLKDIV_CTRL_MASK                                                 	(0x1ff << GGC_REG_CLK_CTL2__CORE_AUX_CLKDIV_CTRL_POS)
#define GGC_REG_CLK_CTL2__CORE_AUX_CLKDIV_CTRL_SET(x)                                               	(((x) & 0x1ff) << GGC_REG_CLK_CTL2__CORE_AUX_CLKDIV_CTRL_POS)
#define GGC_REG_CLK_CTL2__CORE_AUX_CLKDIV_CTRL_CLEAR                                                	(~GGC_REG_CLK_CTL2__CORE_AUX_CLKDIV_CTRL_MASK)

/* Register GGC_REG_CLK_STS */
#define GGC_REG_CLK_STS_OFFSET                                                                      	0x00000040
#define GGC_REG_CLK_STS_SIZE                                                                        	0x32

/* Field WL_CLK_VALID definition */
#define GGC_REG_CLK_STS__WL_CLK_VALID_POS                                                           	0
#define GGC_REG_CLK_STS__WL_CLK_VALID_WIDTH                                                         	1
#define GGC_REG_CLK_STS__WL_CLK_VALID_MASK                                                          	(0x1 << GGC_REG_CLK_STS__WL_CLK_VALID_POS)
#define GGC_REG_CLK_STS__WL_CLK_VALID_SET(x)                                                        	(((x) & 0x1) << GGC_REG_CLK_STS__WL_CLK_VALID_POS)
#define GGC_REG_CLK_STS__WL_CLK_VALID_CLEAR                                                         	(~GGC_REG_CLK_STS__WL_CLK_VALID_MASK)

/* Field BLE_CLK_VALID definition */
#define GGC_REG_CLK_STS__BLE_CLK_VALID_POS                                                          	1
#define GGC_REG_CLK_STS__BLE_CLK_VALID_WIDTH                                                        	1
#define GGC_REG_CLK_STS__BLE_CLK_VALID_MASK                                                         	(0x1 << GGC_REG_CLK_STS__BLE_CLK_VALID_POS)
#define GGC_REG_CLK_STS__BLE_CLK_VALID_SET(x)                                                       	(((x) & 0x1) << GGC_REG_CLK_STS__BLE_CLK_VALID_POS)
#define GGC_REG_CLK_STS__BLE_CLK_VALID_CLEAR                                                        	(~GGC_REG_CLK_STS__BLE_CLK_VALID_MASK)

/* Field AXI_CLK_VALID definition */
#define GGC_REG_CLK_STS__AXI_CLK_VALID_POS                                                          	2
#define GGC_REG_CLK_STS__AXI_CLK_VALID_WIDTH                                                        	1
#define GGC_REG_CLK_STS__AXI_CLK_VALID_MASK                                                         	(0x1 << GGC_REG_CLK_STS__AXI_CLK_VALID_POS)
#define GGC_REG_CLK_STS__AXI_CLK_VALID_SET(x)                                                       	(((x) & 0x1) << GGC_REG_CLK_STS__AXI_CLK_VALID_POS)
#define GGC_REG_CLK_STS__AXI_CLK_VALID_CLEAR                                                        	(~GGC_REG_CLK_STS__AXI_CLK_VALID_MASK)

/* Field AHB_CLK_VALID definition */
#define GGC_REG_CLK_STS__AHB_CLK_VALID_POS                                                          	3
#define GGC_REG_CLK_STS__AHB_CLK_VALID_WIDTH                                                        	1
#define GGC_REG_CLK_STS__AHB_CLK_VALID_MASK                                                         	(0x1 << GGC_REG_CLK_STS__AHB_CLK_VALID_POS)
#define GGC_REG_CLK_STS__AHB_CLK_VALID_SET(x)                                                       	(((x) & 0x1) << GGC_REG_CLK_STS__AHB_CLK_VALID_POS)
#define GGC_REG_CLK_STS__AHB_CLK_VALID_CLEAR                                                        	(~GGC_REG_CLK_STS__AHB_CLK_VALID_MASK)

/* Register GGC_REG_EM_PERIF_INTSTS */
#define GGC_REG_EM_PERIF_INTSTS_OFFSET                                                              	0x00000044
#define GGC_REG_EM_PERIF_INTSTS_SIZE                                                                	0x32

/* Field APB_PPC definition */
#define GGC_REG_EM_PERIF_INTSTS__APB_PPC_POS                                                        	0
#define GGC_REG_EM_PERIF_INTSTS__APB_PPC_WIDTH                                                      	1
#define GGC_REG_EM_PERIF_INTSTS__APB_PPC_MASK                                                       	(0x1 << GGC_REG_EM_PERIF_INTSTS__APB_PPC_POS)
#define GGC_REG_EM_PERIF_INTSTS__APB_PPC_SET(x)                                                     	(((x) & 0x1) << GGC_REG_EM_PERIF_INTSTS__APB_PPC_POS)
#define GGC_REG_EM_PERIF_INTSTS__APB_PPC_CLEAR                                                      	(~GGC_REG_EM_PERIF_INTSTS__APB_PPC_MASK)

/* Field USB_PPC definition */
#define GGC_REG_EM_PERIF_INTSTS__USB_PPC_POS                                                        	1
#define GGC_REG_EM_PERIF_INTSTS__USB_PPC_WIDTH                                                      	1
#define GGC_REG_EM_PERIF_INTSTS__USB_PPC_MASK                                                       	(0x1 << GGC_REG_EM_PERIF_INTSTS__USB_PPC_POS)
#define GGC_REG_EM_PERIF_INTSTS__USB_PPC_SET(x)                                                     	(((x) & 0x1) << GGC_REG_EM_PERIF_INTSTS__USB_PPC_POS)
#define GGC_REG_EM_PERIF_INTSTS__USB_PPC_CLEAR                                                      	(~GGC_REG_EM_PERIF_INTSTS__USB_PPC_MASK)

/* Field NPU_PPC definition */
#define GGC_REG_EM_PERIF_INTSTS__NPU_PPC_POS                                                        	2
#define GGC_REG_EM_PERIF_INTSTS__NPU_PPC_WIDTH                                                      	1
#define GGC_REG_EM_PERIF_INTSTS__NPU_PPC_MASK                                                       	(0x1 << GGC_REG_EM_PERIF_INTSTS__NPU_PPC_POS)
#define GGC_REG_EM_PERIF_INTSTS__NPU_PPC_SET(x)                                                     	(((x) & 0x1) << GGC_REG_EM_PERIF_INTSTS__NPU_PPC_POS)
#define GGC_REG_EM_PERIF_INTSTS__NPU_PPC_CLEAR                                                      	(~GGC_REG_EM_PERIF_INTSTS__NPU_PPC_MASK)

/* Field CSHL_PPC definition */
#define GGC_REG_EM_PERIF_INTSTS__CSHL_PPC_POS                                                       	3
#define GGC_REG_EM_PERIF_INTSTS__CSHL_PPC_WIDTH                                                     	1
#define GGC_REG_EM_PERIF_INTSTS__CSHL_PPC_MASK                                                      	(0x1 << GGC_REG_EM_PERIF_INTSTS__CSHL_PPC_POS)
#define GGC_REG_EM_PERIF_INTSTS__CSHL_PPC_SET(x)                                                    	(((x) & 0x1) << GGC_REG_EM_PERIF_INTSTS__CSHL_PPC_POS)
#define GGC_REG_EM_PERIF_INTSTS__CSHL_PPC_CLEAR                                                     	(~GGC_REG_EM_PERIF_INTSTS__CSHL_PPC_MASK)

/* Field APB_PPC_SOCPERIF definition */
#define GGC_REG_EM_PERIF_INTSTS__APB_PPC_SOCPERIF_POS                                               	4
#define GGC_REG_EM_PERIF_INTSTS__APB_PPC_SOCPERIF_WIDTH                                             	1
#define GGC_REG_EM_PERIF_INTSTS__APB_PPC_SOCPERIF_MASK                                              	(0x1 << GGC_REG_EM_PERIF_INTSTS__APB_PPC_SOCPERIF_POS)
#define GGC_REG_EM_PERIF_INTSTS__APB_PPC_SOCPERIF_SET(x)                                            	(((x) & 0x1) << GGC_REG_EM_PERIF_INTSTS__APB_PPC_SOCPERIF_POS)
#define GGC_REG_EM_PERIF_INTSTS__APB_PPC_SOCPERIF_CLEAR                                             	(~GGC_REG_EM_PERIF_INTSTS__APB_PPC_SOCPERIF_MASK)

/* Field PERIF_INTCLR_RSVD1 definition */
#define GGC_REG_EM_PERIF_INTSTS__PERIF_INTCLR_RSVD1_POS                                             	5
#define GGC_REG_EM_PERIF_INTSTS__PERIF_INTCLR_RSVD1_WIDTH                                           	10
#define GGC_REG_EM_PERIF_INTSTS__PERIF_INTCLR_RSVD1_MASK                                            	(0x3ff << GGC_REG_EM_PERIF_INTSTS__PERIF_INTCLR_RSVD1_POS)
#define GGC_REG_EM_PERIF_INTSTS__PERIF_INTCLR_RSVD1_SET(x)                                          	(((x) & 0x3ff) << GGC_REG_EM_PERIF_INTSTS__PERIF_INTCLR_RSVD1_POS)
#define GGC_REG_EM_PERIF_INTSTS__PERIF_INTCLR_RSVD1_CLEAR                                           	(~GGC_REG_EM_PERIF_INTSTS__PERIF_INTCLR_RSVD1_MASK)

/* Field SDIO_MSC definition */
#define GGC_REG_EM_PERIF_INTSTS__SDIO_MSC_POS                                                       	15
#define GGC_REG_EM_PERIF_INTSTS__SDIO_MSC_WIDTH                                                     	1
#define GGC_REG_EM_PERIF_INTSTS__SDIO_MSC_MASK                                                      	(0x1 << GGC_REG_EM_PERIF_INTSTS__SDIO_MSC_POS)
#define GGC_REG_EM_PERIF_INTSTS__SDIO_MSC_SET(x)                                                    	(((x) & 0x1) << GGC_REG_EM_PERIF_INTSTS__SDIO_MSC_POS)
#define GGC_REG_EM_PERIF_INTSTS__SDIO_MSC_CLEAR                                                     	(~GGC_REG_EM_PERIF_INTSTS__SDIO_MSC_MASK)

/* Field NPU0_MSC definition */
#define GGC_REG_EM_PERIF_INTSTS__NPU0_MSC_POS                                                       	16
#define GGC_REG_EM_PERIF_INTSTS__NPU0_MSC_WIDTH                                                     	1
#define GGC_REG_EM_PERIF_INTSTS__NPU0_MSC_MASK                                                      	(0x1 << GGC_REG_EM_PERIF_INTSTS__NPU0_MSC_POS)
#define GGC_REG_EM_PERIF_INTSTS__NPU0_MSC_SET(x)                                                    	(((x) & 0x1) << GGC_REG_EM_PERIF_INTSTS__NPU0_MSC_POS)
#define GGC_REG_EM_PERIF_INTSTS__NPU0_MSC_CLEAR                                                     	(~GGC_REG_EM_PERIF_INTSTS__NPU0_MSC_MASK)

/* Field NPU1_MSC definition */
#define GGC_REG_EM_PERIF_INTSTS__NPU1_MSC_POS                                                       	17
#define GGC_REG_EM_PERIF_INTSTS__NPU1_MSC_WIDTH                                                     	1
#define GGC_REG_EM_PERIF_INTSTS__NPU1_MSC_MASK                                                      	(0x1 << GGC_REG_EM_PERIF_INTSTS__NPU1_MSC_POS)
#define GGC_REG_EM_PERIF_INTSTS__NPU1_MSC_SET(x)                                                    	(((x) & 0x1) << GGC_REG_EM_PERIF_INTSTS__NPU1_MSC_POS)
#define GGC_REG_EM_PERIF_INTSTS__NPU1_MSC_CLEAR                                                     	(~GGC_REG_EM_PERIF_INTSTS__NPU1_MSC_MASK)

/* Field USB_MSC definition */
#define GGC_REG_EM_PERIF_INTSTS__USB_MSC_POS                                                        	18
#define GGC_REG_EM_PERIF_INTSTS__USB_MSC_WIDTH                                                      	1
#define GGC_REG_EM_PERIF_INTSTS__USB_MSC_MASK                                                       	(0x1 << GGC_REG_EM_PERIF_INTSTS__USB_MSC_POS)
#define GGC_REG_EM_PERIF_INTSTS__USB_MSC_SET(x)                                                     	(((x) & 0x1) << GGC_REG_EM_PERIF_INTSTS__USB_MSC_POS)
#define GGC_REG_EM_PERIF_INTSTS__USB_MSC_CLEAR                                                      	(~GGC_REG_EM_PERIF_INTSTS__USB_MSC_MASK)

/* Field PERIF_INTCLR_RSVD2 definition */
#define GGC_REG_EM_PERIF_INTSTS__PERIF_INTCLR_RSVD2_POS                                             	19
#define GGC_REG_EM_PERIF_INTSTS__PERIF_INTCLR_RSVD2_WIDTH                                           	1
#define GGC_REG_EM_PERIF_INTSTS__PERIF_INTCLR_RSVD2_MASK                                            	(0x1 << GGC_REG_EM_PERIF_INTSTS__PERIF_INTCLR_RSVD2_POS)
#define GGC_REG_EM_PERIF_INTSTS__PERIF_INTCLR_RSVD2_SET(x)                                          	(((x) & 0x1) << GGC_REG_EM_PERIF_INTSTS__PERIF_INTCLR_RSVD2_POS)
#define GGC_REG_EM_PERIF_INTSTS__PERIF_INTCLR_RSVD2_CLEAR                                           	(~GGC_REG_EM_PERIF_INTSTS__PERIF_INTCLR_RSVD2_MASK)

/* Field USB_XHB500 definition */
#define GGC_REG_EM_PERIF_INTSTS__USB_XHB500_POS                                                     	20
#define GGC_REG_EM_PERIF_INTSTS__USB_XHB500_WIDTH                                                   	1
#define GGC_REG_EM_PERIF_INTSTS__USB_XHB500_MASK                                                    	(0x1 << GGC_REG_EM_PERIF_INTSTS__USB_XHB500_POS)
#define GGC_REG_EM_PERIF_INTSTS__USB_XHB500_SET(x)                                                  	(((x) & 0x1) << GGC_REG_EM_PERIF_INTSTS__USB_XHB500_POS)
#define GGC_REG_EM_PERIF_INTSTS__USB_XHB500_CLEAR                                                   	(~GGC_REG_EM_PERIF_INTSTS__USB_XHB500_MASK)

/* Field BLE_XHB500 definition */
#define GGC_REG_EM_PERIF_INTSTS__BLE_XHB500_POS                                                     	21
#define GGC_REG_EM_PERIF_INTSTS__BLE_XHB500_WIDTH                                                   	1
#define GGC_REG_EM_PERIF_INTSTS__BLE_XHB500_MASK                                                    	(0x1 << GGC_REG_EM_PERIF_INTSTS__BLE_XHB500_POS)
#define GGC_REG_EM_PERIF_INTSTS__BLE_XHB500_SET(x)                                                  	(((x) & 0x1) << GGC_REG_EM_PERIF_INTSTS__BLE_XHB500_POS)
#define GGC_REG_EM_PERIF_INTSTS__BLE_XHB500_CLEAR                                                   	(~GGC_REG_EM_PERIF_INTSTS__BLE_XHB500_MASK)

/* Field CS_DONE_IRQ_CLR definition */
#define GGC_REG_EM_PERIF_INTSTS__CS_DONE_IRQ_CLR_POS                                                	22
#define GGC_REG_EM_PERIF_INTSTS__CS_DONE_IRQ_CLR_WIDTH                                              	1
#define GGC_REG_EM_PERIF_INTSTS__CS_DONE_IRQ_CLR_MASK                                               	(0x1 << GGC_REG_EM_PERIF_INTSTS__CS_DONE_IRQ_CLR_POS)
#define GGC_REG_EM_PERIF_INTSTS__CS_DONE_IRQ_CLR_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_PERIF_INTSTS__CS_DONE_IRQ_CLR_POS)
#define GGC_REG_EM_PERIF_INTSTS__CS_DONE_IRQ_CLR_CLEAR                                              	(~GGC_REG_EM_PERIF_INTSTS__CS_DONE_IRQ_CLR_MASK)

/* Register GGC_REG_EM_WL2MCU_INTSTS */
#define GGC_REG_EM_WL2MCU_INTSTS_OFFSET                                                             	0x00000048
#define GGC_REG_EM_WL2MCU_INTSTS_SIZE                                                               	0x32

/* Field WL2MCU_INT0 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT0_POS                                                   	0
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT0_WIDTH                                                 	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT0_MASK                                                  	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT0_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT0_SET(x)                                                	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT0_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT0_CLEAR                                                 	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT0_MASK)

/* Field WL2MCU_INT1 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT1_POS                                                   	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT1_WIDTH                                                 	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT1_MASK                                                  	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT1_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT1_SET(x)                                                	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT1_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT1_CLEAR                                                 	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT1_MASK)

/* Field WL2MCU_INT2 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT2_POS                                                   	2
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT2_WIDTH                                                 	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT2_MASK                                                  	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT2_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT2_SET(x)                                                	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT2_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT2_CLEAR                                                 	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT2_MASK)

/* Field WL2MCU_INT3 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT3_POS                                                   	3
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT3_WIDTH                                                 	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT3_MASK                                                  	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT3_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT3_SET(x)                                                	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT3_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT3_CLEAR                                                 	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT3_MASK)

/* Field WL2MCU_INT4 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT4_POS                                                   	4
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT4_WIDTH                                                 	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT4_MASK                                                  	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT4_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT4_SET(x)                                                	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT4_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT4_CLEAR                                                 	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT4_MASK)

/* Field WL2MCU_INT5 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT5_POS                                                   	5
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT5_WIDTH                                                 	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT5_MASK                                                  	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT5_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT5_SET(x)                                                	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT5_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT5_CLEAR                                                 	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT5_MASK)

/* Field WL2MCU_INT6 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT6_POS                                                   	6
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT6_WIDTH                                                 	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT6_MASK                                                  	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT6_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT6_SET(x)                                                	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT6_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT6_CLEAR                                                 	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT6_MASK)

/* Field WL2MCU_INT7 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT7_POS                                                   	7
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT7_WIDTH                                                 	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT7_MASK                                                  	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT7_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT7_SET(x)                                                	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT7_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT7_CLEAR                                                 	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT7_MASK)

/* Field WL2MCU_INT8 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT8_POS                                                   	8
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT8_WIDTH                                                 	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT8_MASK                                                  	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT8_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT8_SET(x)                                                	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT8_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT8_CLEAR                                                 	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT8_MASK)

/* Field WL2MCU_INT9 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT9_POS                                                   	9
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT9_WIDTH                                                 	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT9_MASK                                                  	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT9_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT9_SET(x)                                                	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT9_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT9_CLEAR                                                 	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT9_MASK)

/* Field WL2MCU_INT10 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT10_POS                                                  	10
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT10_WIDTH                                                	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT10_MASK                                                 	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT10_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT10_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT10_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT10_CLEAR                                                	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT10_MASK)

/* Field WL2MCU_INT11 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT11_POS                                                  	11
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT11_WIDTH                                                	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT11_MASK                                                 	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT11_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT11_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT11_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT11_CLEAR                                                	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT11_MASK)

/* Field WL2MCU_INT12 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT12_POS                                                  	12
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT12_WIDTH                                                	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT12_MASK                                                 	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT12_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT12_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT12_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT12_CLEAR                                                	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT12_MASK)

/* Field WL2MCU_INT13 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT13_POS                                                  	13
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT13_WIDTH                                                	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT13_MASK                                                 	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT13_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT13_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT13_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT13_CLEAR                                                	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT13_MASK)

/* Field WL2MCU_INT14 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT14_POS                                                  	14
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT14_WIDTH                                                	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT14_MASK                                                 	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT14_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT14_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT14_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT14_CLEAR                                                	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT14_MASK)

/* Field WL2MCU_INT15 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT15_POS                                                  	15
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT15_WIDTH                                                	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT15_MASK                                                 	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT15_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT15_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT15_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT15_CLEAR                                                	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT15_MASK)

/* Field WL2MCU_INT16 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT16_POS                                                  	16
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT16_WIDTH                                                	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT16_MASK                                                 	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT16_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT16_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT16_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT16_CLEAR                                                	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT16_MASK)

/* Field WL2MCU_INT17 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT17_POS                                                  	17
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT17_WIDTH                                                	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT17_MASK                                                 	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT17_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT17_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT17_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT17_CLEAR                                                	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT17_MASK)

/* Field WL2MCU_INT18 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT18_POS                                                  	18
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT18_WIDTH                                                	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT18_MASK                                                 	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT18_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT18_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT18_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT18_CLEAR                                                	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT18_MASK)

/* Field WL2MCU_INT19 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT19_POS                                                  	19
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT19_WIDTH                                                	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT19_MASK                                                 	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT19_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT19_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT19_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT19_CLEAR                                                	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT19_MASK)

/* Field WL2MCU_INT20 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT20_POS                                                  	20
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT20_WIDTH                                                	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT20_MASK                                                 	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT20_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT20_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT20_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT20_CLEAR                                                	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT20_MASK)

/* Field WL2MCU_INT21 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT21_POS                                                  	21
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT21_WIDTH                                                	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT21_MASK                                                 	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT21_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT21_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT21_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT21_CLEAR                                                	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT21_MASK)

/* Field WL2MCU_INT22 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT22_POS                                                  	22
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT22_WIDTH                                                	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT22_MASK                                                 	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT22_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT22_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT22_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT22_CLEAR                                                	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT22_MASK)

/* Field WL2MCU_INT23 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT23_POS                                                  	23
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT23_WIDTH                                                	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT23_MASK                                                 	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT23_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT23_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT23_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT23_CLEAR                                                	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT23_MASK)

/* Field WL2MCU_INT24 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT24_POS                                                  	24
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT24_WIDTH                                                	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT24_MASK                                                 	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT24_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT24_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT24_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT24_CLEAR                                                	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT24_MASK)

/* Field WL2MCU_INT25 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT25_POS                                                  	25
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT25_WIDTH                                                	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT25_MASK                                                 	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT25_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT25_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT25_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT25_CLEAR                                                	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT25_MASK)

/* Field WL2MCU_INT26 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT26_POS                                                  	26
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT26_WIDTH                                                	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT26_MASK                                                 	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT26_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT26_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT26_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT26_CLEAR                                                	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT26_MASK)

/* Field WL2MCU_INT27 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT27_POS                                                  	27
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT27_WIDTH                                                	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT27_MASK                                                 	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT27_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT27_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT27_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT27_CLEAR                                                	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT27_MASK)

/* Field WL2MCU_INT28 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT28_POS                                                  	28
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT28_WIDTH                                                	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT28_MASK                                                 	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT28_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT28_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT28_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT28_CLEAR                                                	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT28_MASK)

/* Field WL2MCU_INT29 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT29_POS                                                  	29
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT29_WIDTH                                                	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT29_MASK                                                 	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT29_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT29_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT29_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT29_CLEAR                                                	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT29_MASK)

/* Field WL2MCU_INT30 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT30_POS                                                  	30
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT30_WIDTH                                                	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT30_MASK                                                 	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT30_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT30_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT30_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT30_CLEAR                                                	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT30_MASK)

/* Field WL2MCU_INT31 definition */
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT31_POS                                                  	31
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT31_WIDTH                                                	1
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT31_MASK                                                 	(0x1 << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT31_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT31_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT31_POS)
#define GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT31_CLEAR                                                	(~GGC_REG_EM_WL2MCU_INTSTS__WL2MCU_INT31_MASK)

/* Register GGC_REG_EM_WL2MCU_INTMASK */
#define GGC_REG_EM_WL2MCU_INTMASK_OFFSET                                                            	0x0000004C
#define GGC_REG_EM_WL2MCU_INTMASK_SIZE                                                              	0x32

/* Field WL2MCU_INTMASK definition */
#define GGC_REG_EM_WL2MCU_INTMASK__WL2MCU_INTMASK_POS                                               	0
#define GGC_REG_EM_WL2MCU_INTMASK__WL2MCU_INTMASK_WIDTH                                             	32
#define GGC_REG_EM_WL2MCU_INTMASK__WL2MCU_INTMASK_MASK                                              	(0xffffffff << GGC_REG_EM_WL2MCU_INTMASK__WL2MCU_INTMASK_POS)
#define GGC_REG_EM_WL2MCU_INTMASK__WL2MCU_INTMASK_SET(x)                                            	(((x) & 0xffffffff) << GGC_REG_EM_WL2MCU_INTMASK__WL2MCU_INTMASK_POS)
#define GGC_REG_EM_WL2MCU_INTMASK__WL2MCU_INTMASK_CLEAR                                             	(~GGC_REG_EM_WL2MCU_INTMASK__WL2MCU_INTMASK_MASK)

/* Register GGC_REG_EM_BLE2MCU_INTSTS */
#define GGC_REG_EM_BLE2MCU_INTSTS_OFFSET                                                            	0x00000050
#define GGC_REG_EM_BLE2MCU_INTSTS_SIZE                                                              	0x32

/* Field BLE2MCU_INT0 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT0_POS                                                 	0
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT0_WIDTH                                               	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT0_MASK                                                	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT0_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT0_SET(x)                                              	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT0_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT0_CLEAR                                               	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT0_MASK)

/* Field BLE2MCU_INT1 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT1_POS                                                 	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT1_WIDTH                                               	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT1_MASK                                                	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT1_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT1_SET(x)                                              	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT1_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT1_CLEAR                                               	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT1_MASK)

/* Field BLE2MCU_INT2 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT2_POS                                                 	2
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT2_WIDTH                                               	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT2_MASK                                                	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT2_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT2_SET(x)                                              	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT2_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT2_CLEAR                                               	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT2_MASK)

/* Field BLE2MCU_INT3 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT3_POS                                                 	3
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT3_WIDTH                                               	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT3_MASK                                                	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT3_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT3_SET(x)                                              	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT3_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT3_CLEAR                                               	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT3_MASK)

/* Field BLE2MCU_INT4 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT4_POS                                                 	4
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT4_WIDTH                                               	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT4_MASK                                                	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT4_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT4_SET(x)                                              	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT4_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT4_CLEAR                                               	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT4_MASK)

/* Field BLE2MCU_INT5 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT5_POS                                                 	5
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT5_WIDTH                                               	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT5_MASK                                                	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT5_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT5_SET(x)                                              	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT5_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT5_CLEAR                                               	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT5_MASK)

/* Field BLE2MCU_INT6 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT6_POS                                                 	6
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT6_WIDTH                                               	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT6_MASK                                                	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT6_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT6_SET(x)                                              	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT6_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT6_CLEAR                                               	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT6_MASK)

/* Field BLE2MCU_INT7 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT7_POS                                                 	7
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT7_WIDTH                                               	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT7_MASK                                                	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT7_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT7_SET(x)                                              	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT7_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT7_CLEAR                                               	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT7_MASK)

/* Field BLE2MCU_INT8 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT8_POS                                                 	8
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT8_WIDTH                                               	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT8_MASK                                                	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT8_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT8_SET(x)                                              	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT8_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT8_CLEAR                                               	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT8_MASK)

/* Field BLE2MCU_INT9 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT9_POS                                                 	9
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT9_WIDTH                                               	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT9_MASK                                                	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT9_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT9_SET(x)                                              	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT9_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT9_CLEAR                                               	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT9_MASK)

/* Field BLE2MCU_INT10 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT10_POS                                                	10
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT10_WIDTH                                              	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT10_MASK                                               	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT10_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT10_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT10_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT10_CLEAR                                              	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT10_MASK)

/* Field BLE2MCU_INT11 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT11_POS                                                	11
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT11_WIDTH                                              	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT11_MASK                                               	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT11_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT11_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT11_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT11_CLEAR                                              	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT11_MASK)

/* Field BLE2MCU_INT12 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT12_POS                                                	12
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT12_WIDTH                                              	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT12_MASK                                               	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT12_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT12_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT12_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT12_CLEAR                                              	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT12_MASK)

/* Field BLE2MCU_INT13 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT13_POS                                                	13
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT13_WIDTH                                              	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT13_MASK                                               	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT13_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT13_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT13_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT13_CLEAR                                              	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT13_MASK)

/* Field BLE2MCU_INT14 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT14_POS                                                	14
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT14_WIDTH                                              	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT14_MASK                                               	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT14_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT14_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT14_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT14_CLEAR                                              	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT14_MASK)

/* Field BLE2MCU_INT15 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT15_POS                                                	15
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT15_WIDTH                                              	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT15_MASK                                               	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT15_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT15_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT15_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT15_CLEAR                                              	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT15_MASK)

/* Field BLE2MCU_INT16 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT16_POS                                                	16
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT16_WIDTH                                              	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT16_MASK                                               	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT16_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT16_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT16_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT16_CLEAR                                              	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT16_MASK)

/* Field BLE2MCU_INT17 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT17_POS                                                	17
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT17_WIDTH                                              	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT17_MASK                                               	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT17_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT17_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT17_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT17_CLEAR                                              	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT17_MASK)

/* Field BLE2MCU_INT18 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT18_POS                                                	18
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT18_WIDTH                                              	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT18_MASK                                               	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT18_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT18_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT18_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT18_CLEAR                                              	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT18_MASK)

/* Field BLE2MCU_INT19 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT19_POS                                                	19
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT19_WIDTH                                              	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT19_MASK                                               	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT19_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT19_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT19_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT19_CLEAR                                              	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT19_MASK)

/* Field BLE2MCU_INT20 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT20_POS                                                	20
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT20_WIDTH                                              	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT20_MASK                                               	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT20_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT20_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT20_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT20_CLEAR                                              	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT20_MASK)

/* Field BLE2MCU_INT21 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT21_POS                                                	21
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT21_WIDTH                                              	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT21_MASK                                               	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT21_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT21_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT21_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT21_CLEAR                                              	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT21_MASK)

/* Field BLE2MCU_INT22 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT22_POS                                                	22
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT22_WIDTH                                              	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT22_MASK                                               	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT22_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT22_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT22_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT22_CLEAR                                              	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT22_MASK)

/* Field BLE2MCU_INT23 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT23_POS                                                	23
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT23_WIDTH                                              	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT23_MASK                                               	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT23_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT23_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT23_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT23_CLEAR                                              	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT23_MASK)

/* Field BLE2MCU_INT24 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT24_POS                                                	24
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT24_WIDTH                                              	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT24_MASK                                               	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT24_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT24_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT24_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT24_CLEAR                                              	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT24_MASK)

/* Field BLE2MCU_INT25 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT25_POS                                                	25
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT25_WIDTH                                              	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT25_MASK                                               	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT25_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT25_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT25_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT25_CLEAR                                              	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT25_MASK)

/* Field BLE2MCU_INT26 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT26_POS                                                	26
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT26_WIDTH                                              	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT26_MASK                                               	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT26_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT26_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT26_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT26_CLEAR                                              	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT26_MASK)

/* Field BLE2MCU_INT27 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT27_POS                                                	27
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT27_WIDTH                                              	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT27_MASK                                               	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT27_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT27_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT27_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT27_CLEAR                                              	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT27_MASK)

/* Field BLE2MCU_INT28 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT28_POS                                                	28
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT28_WIDTH                                              	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT28_MASK                                               	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT28_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT28_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT28_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT28_CLEAR                                              	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT28_MASK)

/* Field BLE2MCU_INT29 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT29_POS                                                	29
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT29_WIDTH                                              	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT29_MASK                                               	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT29_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT29_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT29_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT29_CLEAR                                              	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT29_MASK)

/* Field BLE2MCU_INT30 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT30_POS                                                	30
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT30_WIDTH                                              	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT30_MASK                                               	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT30_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT30_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT30_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT30_CLEAR                                              	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT30_MASK)

/* Field BLE2MCU_INT31 definition */
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT31_POS                                                	31
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT31_WIDTH                                              	1
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT31_MASK                                               	(0x1 << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT31_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT31_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT31_POS)
#define GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT31_CLEAR                                              	(~GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT31_MASK)

/* Register GGC_REG_EM_BLE2MCU_INTMASK */
#define GGC_REG_EM_BLE2MCU_INTMASK_OFFSET                                                           	0x00000054
#define GGC_REG_EM_BLE2MCU_INTMASK_SIZE                                                             	0x32

/* Field BLE2MCU_INTMASK definition */
#define GGC_REG_EM_BLE2MCU_INTMASK__BLE2MCU_INTMASK_POS                                             	0
#define GGC_REG_EM_BLE2MCU_INTMASK__BLE2MCU_INTMASK_WIDTH                                           	32
#define GGC_REG_EM_BLE2MCU_INTMASK__BLE2MCU_INTMASK_MASK                                            	(0xffffffff << GGC_REG_EM_BLE2MCU_INTMASK__BLE2MCU_INTMASK_POS)
#define GGC_REG_EM_BLE2MCU_INTMASK__BLE2MCU_INTMASK_SET(x)                                          	(((x) & 0xffffffff) << GGC_REG_EM_BLE2MCU_INTMASK__BLE2MCU_INTMASK_POS)
#define GGC_REG_EM_BLE2MCU_INTMASK__BLE2MCU_INTMASK_CLEAR                                           	(~GGC_REG_EM_BLE2MCU_INTMASK__BLE2MCU_INTMASK_MASK)

/* Register GGC_REG_EM_MCU2WL_INTSTS */
#define GGC_REG_EM_MCU2WL_INTSTS_OFFSET                                                             	0x00000058
#define GGC_REG_EM_MCU2WL_INTSTS_SIZE                                                               	0x32

/* Field MCU2WL_INT0 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT0_POS                                                   	0
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT0_WIDTH                                                 	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT0_MASK                                                  	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT0_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT0_SET(x)                                                	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT0_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT0_CLEAR                                                 	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT0_MASK)

/* Field MCU2WL_INT1 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT1_POS                                                   	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT1_WIDTH                                                 	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT1_MASK                                                  	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT1_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT1_SET(x)                                                	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT1_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT1_CLEAR                                                 	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT1_MASK)

/* Field MCU2WL_INT2 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT2_POS                                                   	2
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT2_WIDTH                                                 	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT2_MASK                                                  	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT2_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT2_SET(x)                                                	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT2_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT2_CLEAR                                                 	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT2_MASK)

/* Field MCU2WL_INT3 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT3_POS                                                   	3
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT3_WIDTH                                                 	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT3_MASK                                                  	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT3_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT3_SET(x)                                                	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT3_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT3_CLEAR                                                 	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT3_MASK)

/* Field MCU2WL_INT4 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT4_POS                                                   	4
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT4_WIDTH                                                 	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT4_MASK                                                  	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT4_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT4_SET(x)                                                	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT4_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT4_CLEAR                                                 	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT4_MASK)

/* Field MCU2WL_INT5 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT5_POS                                                   	5
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT5_WIDTH                                                 	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT5_MASK                                                  	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT5_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT5_SET(x)                                                	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT5_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT5_CLEAR                                                 	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT5_MASK)

/* Field MCU2WL_INT6 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT6_POS                                                   	6
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT6_WIDTH                                                 	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT6_MASK                                                  	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT6_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT6_SET(x)                                                	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT6_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT6_CLEAR                                                 	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT6_MASK)

/* Field MCU2WL_INT7 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT7_POS                                                   	7
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT7_WIDTH                                                 	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT7_MASK                                                  	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT7_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT7_SET(x)                                                	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT7_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT7_CLEAR                                                 	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT7_MASK)

/* Field MCU2WL_INT8 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT8_POS                                                   	8
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT8_WIDTH                                                 	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT8_MASK                                                  	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT8_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT8_SET(x)                                                	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT8_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT8_CLEAR                                                 	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT8_MASK)

/* Field MCU2WL_INT9 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT9_POS                                                   	9
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT9_WIDTH                                                 	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT9_MASK                                                  	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT9_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT9_SET(x)                                                	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT9_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT9_CLEAR                                                 	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT9_MASK)

/* Field MCU2WL_INT10 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT10_POS                                                  	10
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT10_WIDTH                                                	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT10_MASK                                                 	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT10_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT10_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT10_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT10_CLEAR                                                	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT10_MASK)

/* Field MCU2WL_INT11 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT11_POS                                                  	11
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT11_WIDTH                                                	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT11_MASK                                                 	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT11_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT11_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT11_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT11_CLEAR                                                	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT11_MASK)

/* Field MCU2WL_INT12 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT12_POS                                                  	12
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT12_WIDTH                                                	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT12_MASK                                                 	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT12_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT12_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT12_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT12_CLEAR                                                	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT12_MASK)

/* Field MCU2WL_INT13 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT13_POS                                                  	13
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT13_WIDTH                                                	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT13_MASK                                                 	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT13_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT13_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT13_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT13_CLEAR                                                	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT13_MASK)

/* Field MCU2WL_INT14 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT14_POS                                                  	14
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT14_WIDTH                                                	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT14_MASK                                                 	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT14_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT14_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT14_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT14_CLEAR                                                	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT14_MASK)

/* Field MCU2WL_INT15 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT15_POS                                                  	15
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT15_WIDTH                                                	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT15_MASK                                                 	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT15_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT15_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT15_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT15_CLEAR                                                	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT15_MASK)

/* Field MCU2WL_INT16 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT16_POS                                                  	16
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT16_WIDTH                                                	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT16_MASK                                                 	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT16_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT16_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT16_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT16_CLEAR                                                	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT16_MASK)

/* Field MCU2WL_INT17 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT17_POS                                                  	17
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT17_WIDTH                                                	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT17_MASK                                                 	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT17_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT17_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT17_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT17_CLEAR                                                	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT17_MASK)

/* Field MCU2WL_INT18 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT18_POS                                                  	18
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT18_WIDTH                                                	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT18_MASK                                                 	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT18_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT18_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT18_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT18_CLEAR                                                	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT18_MASK)

/* Field MCU2WL_INT19 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT19_POS                                                  	19
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT19_WIDTH                                                	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT19_MASK                                                 	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT19_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT19_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT19_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT19_CLEAR                                                	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT19_MASK)

/* Field MCU2WL_INT20 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT20_POS                                                  	20
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT20_WIDTH                                                	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT20_MASK                                                 	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT20_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT20_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT20_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT20_CLEAR                                                	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT20_MASK)

/* Field MCU2WL_INT21 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT21_POS                                                  	21
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT21_WIDTH                                                	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT21_MASK                                                 	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT21_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT21_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT21_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT21_CLEAR                                                	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT21_MASK)

/* Field MCU2WL_INT22 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT22_POS                                                  	22
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT22_WIDTH                                                	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT22_MASK                                                 	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT22_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT22_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT22_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT22_CLEAR                                                	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT22_MASK)

/* Field MCU2WL_INT23 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT23_POS                                                  	23
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT23_WIDTH                                                	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT23_MASK                                                 	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT23_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT23_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT23_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT23_CLEAR                                                	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT23_MASK)

/* Field MCU2WL_INT24 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT24_POS                                                  	24
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT24_WIDTH                                                	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT24_MASK                                                 	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT24_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT24_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT24_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT24_CLEAR                                                	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT24_MASK)

/* Field MCU2WL_INT25 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT25_POS                                                  	25
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT25_WIDTH                                                	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT25_MASK                                                 	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT25_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT25_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT25_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT25_CLEAR                                                	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT25_MASK)

/* Field MCU2WL_INT26 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT26_POS                                                  	26
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT26_WIDTH                                                	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT26_MASK                                                 	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT26_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT26_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT26_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT26_CLEAR                                                	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT26_MASK)

/* Field MCU2WL_INT27 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT27_POS                                                  	27
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT27_WIDTH                                                	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT27_MASK                                                 	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT27_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT27_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT27_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT27_CLEAR                                                	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT27_MASK)

/* Field MCU2WL_INT28 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT28_POS                                                  	28
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT28_WIDTH                                                	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT28_MASK                                                 	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT28_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT28_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT28_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT28_CLEAR                                                	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT28_MASK)

/* Field MCU2WL_INT29 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT29_POS                                                  	29
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT29_WIDTH                                                	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT29_MASK                                                 	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT29_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT29_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT29_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT29_CLEAR                                                	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT29_MASK)

/* Field MCU2WL_INT30 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT30_POS                                                  	30
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT30_WIDTH                                                	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT30_MASK                                                 	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT30_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT30_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT30_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT30_CLEAR                                                	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT30_MASK)

/* Field MCU2WL_INT31 definition */
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT31_POS                                                  	31
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT31_WIDTH                                                	1
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT31_MASK                                                 	(0x1 << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT31_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT31_SET(x)                                               	(((x) & 0x1) << GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT31_POS)
#define GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT31_CLEAR                                                	(~GGC_REG_EM_MCU2WL_INTSTS__MCU2WL_INT31_MASK)

/* Register GGC_REG_EM_MCU2BLE_INTSTS */
#define GGC_REG_EM_MCU2BLE_INTSTS_OFFSET                                                            	0x0000005C
#define GGC_REG_EM_MCU2BLE_INTSTS_SIZE                                                              	0x32

/* Field MCU2BLE_INT0 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT0_POS                                                 	0
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT0_WIDTH                                               	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT0_MASK                                                	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT0_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT0_SET(x)                                              	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT0_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT0_CLEAR                                               	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT0_MASK)

/* Field MCU2BLE_INT1 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT1_POS                                                 	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT1_WIDTH                                               	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT1_MASK                                                	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT1_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT1_SET(x)                                              	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT1_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT1_CLEAR                                               	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT1_MASK)

/* Field MCU2BLE_INT2 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT2_POS                                                 	2
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT2_WIDTH                                               	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT2_MASK                                                	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT2_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT2_SET(x)                                              	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT2_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT2_CLEAR                                               	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT2_MASK)

/* Field MCU2BLE_INT3 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT3_POS                                                 	3
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT3_WIDTH                                               	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT3_MASK                                                	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT3_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT3_SET(x)                                              	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT3_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT3_CLEAR                                               	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT3_MASK)

/* Field MCU2BLE_INT4 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT4_POS                                                 	4
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT4_WIDTH                                               	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT4_MASK                                                	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT4_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT4_SET(x)                                              	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT4_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT4_CLEAR                                               	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT4_MASK)

/* Field MCU2BLE_INT5 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT5_POS                                                 	5
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT5_WIDTH                                               	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT5_MASK                                                	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT5_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT5_SET(x)                                              	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT5_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT5_CLEAR                                               	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT5_MASK)

/* Field MCU2BLE_INT6 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT6_POS                                                 	6
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT6_WIDTH                                               	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT6_MASK                                                	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT6_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT6_SET(x)                                              	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT6_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT6_CLEAR                                               	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT6_MASK)

/* Field MCU2BLE_INT7 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT7_POS                                                 	7
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT7_WIDTH                                               	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT7_MASK                                                	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT7_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT7_SET(x)                                              	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT7_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT7_CLEAR                                               	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT7_MASK)

/* Field MCU2BLE_INT8 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT8_POS                                                 	8
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT8_WIDTH                                               	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT8_MASK                                                	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT8_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT8_SET(x)                                              	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT8_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT8_CLEAR                                               	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT8_MASK)

/* Field MCU2BLE_INT9 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT9_POS                                                 	9
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT9_WIDTH                                               	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT9_MASK                                                	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT9_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT9_SET(x)                                              	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT9_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT9_CLEAR                                               	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT9_MASK)

/* Field MCU2BLE_INT10 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT10_POS                                                	10
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT10_WIDTH                                              	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT10_MASK                                               	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT10_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT10_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT10_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT10_CLEAR                                              	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT10_MASK)

/* Field MCU2BLE_INT11 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT11_POS                                                	11
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT11_WIDTH                                              	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT11_MASK                                               	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT11_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT11_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT11_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT11_CLEAR                                              	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT11_MASK)

/* Field MCU2BLE_INT12 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT12_POS                                                	12
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT12_WIDTH                                              	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT12_MASK                                               	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT12_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT12_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT12_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT12_CLEAR                                              	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT12_MASK)

/* Field MCU2BLE_INT13 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT13_POS                                                	13
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT13_WIDTH                                              	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT13_MASK                                               	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT13_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT13_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT13_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT13_CLEAR                                              	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT13_MASK)

/* Field MCU2BLE_INT14 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT14_POS                                                	14
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT14_WIDTH                                              	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT14_MASK                                               	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT14_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT14_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT14_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT14_CLEAR                                              	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT14_MASK)

/* Field MCU2BLE_INT15 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT15_POS                                                	15
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT15_WIDTH                                              	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT15_MASK                                               	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT15_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT15_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT15_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT15_CLEAR                                              	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT15_MASK)

/* Field MCU2BLE_INT16 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT16_POS                                                	16
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT16_WIDTH                                              	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT16_MASK                                               	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT16_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT16_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT16_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT16_CLEAR                                              	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT16_MASK)

/* Field MCU2BLE_INT17 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT17_POS                                                	17
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT17_WIDTH                                              	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT17_MASK                                               	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT17_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT17_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT17_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT17_CLEAR                                              	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT17_MASK)

/* Field MCU2BLE_INT18 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT18_POS                                                	18
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT18_WIDTH                                              	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT18_MASK                                               	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT18_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT18_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT18_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT18_CLEAR                                              	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT18_MASK)

/* Field MCU2BLE_INT19 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT19_POS                                                	19
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT19_WIDTH                                              	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT19_MASK                                               	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT19_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT19_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT19_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT19_CLEAR                                              	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT19_MASK)

/* Field MCU2BLE_INT20 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT20_POS                                                	20
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT20_WIDTH                                              	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT20_MASK                                               	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT20_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT20_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT20_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT20_CLEAR                                              	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT20_MASK)

/* Field MCU2BLE_INT21 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT21_POS                                                	21
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT21_WIDTH                                              	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT21_MASK                                               	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT21_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT21_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT21_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT21_CLEAR                                              	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT21_MASK)

/* Field MCU2BLE_INT22 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT22_POS                                                	22
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT22_WIDTH                                              	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT22_MASK                                               	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT22_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT22_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT22_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT22_CLEAR                                              	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT22_MASK)

/* Field MCU2BLE_INT23 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT23_POS                                                	23
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT23_WIDTH                                              	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT23_MASK                                               	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT23_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT23_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT23_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT23_CLEAR                                              	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT23_MASK)

/* Field MCU2BLE_INT24 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT24_POS                                                	24
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT24_WIDTH                                              	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT24_MASK                                               	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT24_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT24_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT24_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT24_CLEAR                                              	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT24_MASK)

/* Field MCU2BLE_INT25 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT25_POS                                                	25
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT25_WIDTH                                              	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT25_MASK                                               	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT25_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT25_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT25_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT25_CLEAR                                              	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT25_MASK)

/* Field MCU2BLE_INT26 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT26_POS                                                	26
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT26_WIDTH                                              	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT26_MASK                                               	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT26_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT26_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT26_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT26_CLEAR                                              	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT26_MASK)

/* Field MCU2BLE_INT27 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT27_POS                                                	27
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT27_WIDTH                                              	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT27_MASK                                               	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT27_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT27_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT27_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT27_CLEAR                                              	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT27_MASK)

/* Field MCU2BLE_INT28 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT28_POS                                                	28
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT28_WIDTH                                              	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT28_MASK                                               	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT28_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT28_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT28_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT28_CLEAR                                              	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT28_MASK)

/* Field MCU2BLE_INT29 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT29_POS                                                	29
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT29_WIDTH                                              	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT29_MASK                                               	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT29_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT29_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT29_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT29_CLEAR                                              	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT29_MASK)

/* Field MCU2BLE_INT30 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT30_POS                                                	30
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT30_WIDTH                                              	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT30_MASK                                               	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT30_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT30_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT30_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT30_CLEAR                                              	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT30_MASK)

/* Field MCU2BLE_INT31 definition */
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT31_POS                                                	31
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT31_WIDTH                                              	1
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT31_MASK                                               	(0x1 << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT31_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT31_SET(x)                                             	(((x) & 0x1) << GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT31_POS)
#define GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT31_CLEAR                                              	(~GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT31_MASK)

/* Register GGC_REG_EM_I2S_CTL */
#define GGC_REG_EM_I2S_CTL_OFFSET                                                                   	0x00000060
#define GGC_REG_EM_I2S_CTL_SIZE                                                                     	0x32

/* Field I2S_TX_BCLK_POL definition */
#define GGC_REG_EM_I2S_CTL__I2S_TX_BCLK_POL_POS                                                     	0
#define GGC_REG_EM_I2S_CTL__I2S_TX_BCLK_POL_WIDTH                                                   	1
#define GGC_REG_EM_I2S_CTL__I2S_TX_BCLK_POL_MASK                                                    	(0x1 << GGC_REG_EM_I2S_CTL__I2S_TX_BCLK_POL_POS)
#define GGC_REG_EM_I2S_CTL__I2S_TX_BCLK_POL_SET(x)                                                  	(((x) & 0x1) << GGC_REG_EM_I2S_CTL__I2S_TX_BCLK_POL_POS)
#define GGC_REG_EM_I2S_CTL__I2S_TX_BCLK_POL_CLEAR                                                   	(~GGC_REG_EM_I2S_CTL__I2S_TX_BCLK_POL_MASK)

/* Field I2S_RX_BCLK_POL definition */
#define GGC_REG_EM_I2S_CTL__I2S_RX_BCLK_POL_POS                                                     	1
#define GGC_REG_EM_I2S_CTL__I2S_RX_BCLK_POL_WIDTH                                                   	1
#define GGC_REG_EM_I2S_CTL__I2S_RX_BCLK_POL_MASK                                                    	(0x1 << GGC_REG_EM_I2S_CTL__I2S_RX_BCLK_POL_POS)
#define GGC_REG_EM_I2S_CTL__I2S_RX_BCLK_POL_SET(x)                                                  	(((x) & 0x1) << GGC_REG_EM_I2S_CTL__I2S_RX_BCLK_POL_POS)
#define GGC_REG_EM_I2S_CTL__I2S_RX_BCLK_POL_CLEAR                                                   	(~GGC_REG_EM_I2S_CTL__I2S_RX_BCLK_POL_MASK)

/* Field I2S_TX_BCLK_EN definition */
#define GGC_REG_EM_I2S_CTL__I2S_TX_BCLK_EN_POS                                                      	2
#define GGC_REG_EM_I2S_CTL__I2S_TX_BCLK_EN_WIDTH                                                    	1
#define GGC_REG_EM_I2S_CTL__I2S_TX_BCLK_EN_MASK                                                     	(0x1 << GGC_REG_EM_I2S_CTL__I2S_TX_BCLK_EN_POS)
#define GGC_REG_EM_I2S_CTL__I2S_TX_BCLK_EN_SET(x)                                                   	(((x) & 0x1) << GGC_REG_EM_I2S_CTL__I2S_TX_BCLK_EN_POS)
#define GGC_REG_EM_I2S_CTL__I2S_TX_BCLK_EN_CLEAR                                                    	(~GGC_REG_EM_I2S_CTL__I2S_TX_BCLK_EN_MASK)

/* Field I2S_RX_BCLK_EN definition */
#define GGC_REG_EM_I2S_CTL__I2S_RX_BCLK_EN_POS                                                      	3
#define GGC_REG_EM_I2S_CTL__I2S_RX_BCLK_EN_WIDTH                                                    	1
#define GGC_REG_EM_I2S_CTL__I2S_RX_BCLK_EN_MASK                                                     	(0x1 << GGC_REG_EM_I2S_CTL__I2S_RX_BCLK_EN_POS)
#define GGC_REG_EM_I2S_CTL__I2S_RX_BCLK_EN_SET(x)                                                   	(((x) & 0x1) << GGC_REG_EM_I2S_CTL__I2S_RX_BCLK_EN_POS)
#define GGC_REG_EM_I2S_CTL__I2S_RX_BCLK_EN_CLEAR                                                    	(~GGC_REG_EM_I2S_CTL__I2S_RX_BCLK_EN_MASK)

/* Field I2S_TX_PCLK_EN definition */
#define GGC_REG_EM_I2S_CTL__I2S_TX_PCLK_EN_POS                                                      	4
#define GGC_REG_EM_I2S_CTL__I2S_TX_PCLK_EN_WIDTH                                                    	4
#define GGC_REG_EM_I2S_CTL__I2S_TX_PCLK_EN_MASK                                                     	(0xf << GGC_REG_EM_I2S_CTL__I2S_TX_PCLK_EN_POS)
#define GGC_REG_EM_I2S_CTL__I2S_TX_PCLK_EN_SET(x)                                                   	(((x) & 0xf) << GGC_REG_EM_I2S_CTL__I2S_TX_PCLK_EN_POS)
#define GGC_REG_EM_I2S_CTL__I2S_TX_PCLK_EN_CLEAR                                                    	(~GGC_REG_EM_I2S_CTL__I2S_TX_PCLK_EN_MASK)

/* Field I2S_RX_PCLK_EN definition */
#define GGC_REG_EM_I2S_CTL__I2S_RX_PCLK_EN_POS                                                      	8
#define GGC_REG_EM_I2S_CTL__I2S_RX_PCLK_EN_WIDTH                                                    	4
#define GGC_REG_EM_I2S_CTL__I2S_RX_PCLK_EN_MASK                                                     	(0xf << GGC_REG_EM_I2S_CTL__I2S_RX_PCLK_EN_POS)
#define GGC_REG_EM_I2S_CTL__I2S_RX_PCLK_EN_SET(x)                                                   	(((x) & 0xf) << GGC_REG_EM_I2S_CTL__I2S_RX_PCLK_EN_POS)
#define GGC_REG_EM_I2S_CTL__I2S_RX_PCLK_EN_CLEAR                                                    	(~GGC_REG_EM_I2S_CTL__I2S_RX_PCLK_EN_MASK)

/* Field I2S_SEL_LRCK definition */
#define GGC_REG_EM_I2S_CTL__I2S_SEL_LRCK_POS                                                        	12
#define GGC_REG_EM_I2S_CTL__I2S_SEL_LRCK_WIDTH                                                      	1
#define GGC_REG_EM_I2S_CTL__I2S_SEL_LRCK_MASK                                                       	(0x1 << GGC_REG_EM_I2S_CTL__I2S_SEL_LRCK_POS)
#define GGC_REG_EM_I2S_CTL__I2S_SEL_LRCK_SET(x)                                                     	(((x) & 0x1) << GGC_REG_EM_I2S_CTL__I2S_SEL_LRCK_POS)
#define GGC_REG_EM_I2S_CTL__I2S_SEL_LRCK_CLEAR                                                      	(~GGC_REG_EM_I2S_CTL__I2S_SEL_LRCK_MASK)

/* Field I2S_TX_POL_LRCK definition */
#define GGC_REG_EM_I2S_CTL__I2S_TX_POL_LRCK_POS                                                     	13
#define GGC_REG_EM_I2S_CTL__I2S_TX_POL_LRCK_WIDTH                                                   	1
#define GGC_REG_EM_I2S_CTL__I2S_TX_POL_LRCK_MASK                                                    	(0x1 << GGC_REG_EM_I2S_CTL__I2S_TX_POL_LRCK_POS)
#define GGC_REG_EM_I2S_CTL__I2S_TX_POL_LRCK_SET(x)                                                  	(((x) & 0x1) << GGC_REG_EM_I2S_CTL__I2S_TX_POL_LRCK_POS)
#define GGC_REG_EM_I2S_CTL__I2S_TX_POL_LRCK_CLEAR                                                   	(~GGC_REG_EM_I2S_CTL__I2S_TX_POL_LRCK_MASK)

/* Field I2S_RX_POL_LRCK definition */
#define GGC_REG_EM_I2S_CTL__I2S_RX_POL_LRCK_POS                                                     	14
#define GGC_REG_EM_I2S_CTL__I2S_RX_POL_LRCK_WIDTH                                                   	1
#define GGC_REG_EM_I2S_CTL__I2S_RX_POL_LRCK_MASK                                                    	(0x1 << GGC_REG_EM_I2S_CTL__I2S_RX_POL_LRCK_POS)
#define GGC_REG_EM_I2S_CTL__I2S_RX_POL_LRCK_SET(x)                                                  	(((x) & 0x1) << GGC_REG_EM_I2S_CTL__I2S_RX_POL_LRCK_POS)
#define GGC_REG_EM_I2S_CTL__I2S_RX_POL_LRCK_CLEAR                                                   	(~GGC_REG_EM_I2S_CTL__I2S_RX_POL_LRCK_MASK)

/* Field I2S_MUTE definition */
#define GGC_REG_EM_I2S_CTL__I2S_MUTE_POS                                                            	15
#define GGC_REG_EM_I2S_CTL__I2S_MUTE_WIDTH                                                          	1
#define GGC_REG_EM_I2S_CTL__I2S_MUTE_MASK                                                           	(0x1 << GGC_REG_EM_I2S_CTL__I2S_MUTE_POS)
#define GGC_REG_EM_I2S_CTL__I2S_MUTE_SET(x)                                                         	(((x) & 0x1) << GGC_REG_EM_I2S_CTL__I2S_MUTE_POS)
#define GGC_REG_EM_I2S_CTL__I2S_MUTE_CLEAR                                                          	(~GGC_REG_EM_I2S_CTL__I2S_MUTE_MASK)

/* Register GGC_REG_CSS_CTL */
#define GGC_REG_CSS_CTL_OFFSET                                                                      	0x00000064
#define GGC_REG_CSS_CTL_SIZE                                                                        	0x32

/* Field WL_REG_EN definition */
#define GGC_REG_CSS_CTL__WL_REG_EN_POS                                                              	0
#define GGC_REG_CSS_CTL__WL_REG_EN_WIDTH                                                            	1
#define GGC_REG_CSS_CTL__WL_REG_EN_MASK                                                             	(0x1 << GGC_REG_CSS_CTL__WL_REG_EN_POS)
#define GGC_REG_CSS_CTL__WL_REG_EN_SET(x)                                                           	(((x) & 0x1) << GGC_REG_CSS_CTL__WL_REG_EN_POS)
#define GGC_REG_CSS_CTL__WL_REG_EN_CLEAR                                                            	(~GGC_REG_CSS_CTL__WL_REG_EN_MASK)

/* Field BT_REG_EN definition */
#define GGC_REG_CSS_CTL__BT_REG_EN_POS                                                              	1
#define GGC_REG_CSS_CTL__BT_REG_EN_WIDTH                                                            	1
#define GGC_REG_CSS_CTL__BT_REG_EN_MASK                                                             	(0x1 << GGC_REG_CSS_CTL__BT_REG_EN_POS)
#define GGC_REG_CSS_CTL__BT_REG_EN_SET(x)                                                           	(((x) & 0x1) << GGC_REG_CSS_CTL__BT_REG_EN_POS)
#define GGC_REG_CSS_CTL__BT_REG_EN_CLEAR                                                            	(~GGC_REG_CSS_CTL__BT_REG_EN_MASK)

/* Field CSS_DAP_SEL definition */
#define GGC_REG_CSS_CTL__CSS_DAP_SEL_POS                                                            	2
#define GGC_REG_CSS_CTL__CSS_DAP_SEL_WIDTH                                                          	2
#define GGC_REG_CSS_CTL__CSS_DAP_SEL_MASK                                                           	(0x3 << GGC_REG_CSS_CTL__CSS_DAP_SEL_POS)
#define GGC_REG_CSS_CTL__CSS_DAP_SEL_SET(x)                                                         	(((x) & 0x3) << GGC_REG_CSS_CTL__CSS_DAP_SEL_POS)
#define GGC_REG_CSS_CTL__CSS_DAP_SEL_CLEAR                                                          	(~GGC_REG_CSS_CTL__CSS_DAP_SEL_MASK)

/* Field MCU_SW_ACTIVE definition */
#define GGC_REG_CSS_CTL__MCU_SW_ACTIVE_POS                                                          	4
#define GGC_REG_CSS_CTL__MCU_SW_ACTIVE_WIDTH                                                        	1
#define GGC_REG_CSS_CTL__MCU_SW_ACTIVE_MASK                                                         	(0x1 << GGC_REG_CSS_CTL__MCU_SW_ACTIVE_POS)
#define GGC_REG_CSS_CTL__MCU_SW_ACTIVE_SET(x)                                                       	(((x) & 0x1) << GGC_REG_CSS_CTL__MCU_SW_ACTIVE_POS)
#define GGC_REG_CSS_CTL__MCU_SW_ACTIVE_CLEAR                                                        	(~GGC_REG_CSS_CTL__MCU_SW_ACTIVE_MASK)

/* Field MCU_CTRL_WL_ARMCR4_CLK_EN definition */
#define GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_CLK_EN_POS                                              	5
#define GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_CLK_EN_WIDTH                                            	1
#define GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_CLK_EN_MASK                                             	(0x1 << GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_CLK_EN_POS)
#define GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_CLK_EN_SET(x)                                           	(((x) & 0x1) << GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_CLK_EN_POS)
#define GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_CLK_EN_CLEAR                                            	(~GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_CLK_EN_MASK)

/* Field MCU_CTRL_WL_ARMCR4_FORCE_GATED_CLK_ON definition */
#define GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_FORCE_GATED_CLK_ON_POS                                  	6
#define GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_FORCE_GATED_CLK_ON_WIDTH                                	1
#define GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_FORCE_GATED_CLK_ON_MASK                                 	(0x1 << GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_FORCE_GATED_CLK_ON_POS)
#define GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_FORCE_GATED_CLK_ON_SET(x)                               	(((x) & 0x1) << GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_FORCE_GATED_CLK_ON_POS)
#define GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_FORCE_GATED_CLK_ON_CLEAR                                	(~GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_FORCE_GATED_CLK_ON_MASK)

/* Field MCU_CTRL_WL_ARMCR4_HALT_CTRL definition */
#define GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_HALT_CTRL_POS                                           	7
#define GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_HALT_CTRL_WIDTH                                         	1
#define GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_HALT_CTRL_MASK                                          	(0x1 << GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_HALT_CTRL_POS)
#define GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_HALT_CTRL_SET(x)                                        	(((x) & 0x1) << GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_HALT_CTRL_POS)
#define GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_HALT_CTRL_CLEAR                                         	(~GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_HALT_CTRL_MASK)

/* Field MCU_CTRL_WL_ARMCR4_RESET_CTRL definition */
#define GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_RESET_CTRL_POS                                          	8
#define GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_RESET_CTRL_WIDTH                                        	1
#define GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_RESET_CTRL_MASK                                         	(0x1 << GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_RESET_CTRL_POS)
#define GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_RESET_CTRL_SET(x)                                       	(((x) & 0x1) << GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_RESET_CTRL_POS)
#define GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_RESET_CTRL_CLEAR                                        	(~GGC_REG_CSS_CTL__MCU_CTRL_WL_ARMCR4_RESET_CTRL_MASK)

/* Field AWCACHE_EN_WL2MCU definition */
#define GGC_REG_CSS_CTL__AWCACHE_EN_WL2MCU_POS                                                      	9
#define GGC_REG_CSS_CTL__AWCACHE_EN_WL2MCU_WIDTH                                                    	1
#define GGC_REG_CSS_CTL__AWCACHE_EN_WL2MCU_MASK                                                     	(0x1 << GGC_REG_CSS_CTL__AWCACHE_EN_WL2MCU_POS)
#define GGC_REG_CSS_CTL__AWCACHE_EN_WL2MCU_SET(x)                                                   	(((x) & 0x1) << GGC_REG_CSS_CTL__AWCACHE_EN_WL2MCU_POS)
#define GGC_REG_CSS_CTL__AWCACHE_EN_WL2MCU_CLEAR                                                    	(~GGC_REG_CSS_CTL__AWCACHE_EN_WL2MCU_MASK)

/* Field ARCACHE_EN_WL2MCU definition */
#define GGC_REG_CSS_CTL__ARCACHE_EN_WL2MCU_POS                                                      	10
#define GGC_REG_CSS_CTL__ARCACHE_EN_WL2MCU_WIDTH                                                    	1
#define GGC_REG_CSS_CTL__ARCACHE_EN_WL2MCU_MASK                                                     	(0x1 << GGC_REG_CSS_CTL__ARCACHE_EN_WL2MCU_POS)
#define GGC_REG_CSS_CTL__ARCACHE_EN_WL2MCU_SET(x)                                                   	(((x) & 0x1) << GGC_REG_CSS_CTL__ARCACHE_EN_WL2MCU_POS)
#define GGC_REG_CSS_CTL__ARCACHE_EN_WL2MCU_CLEAR                                                    	(~GGC_REG_CSS_CTL__ARCACHE_EN_WL2MCU_MASK)

/* Field RET_EN_WL_BLE definition */
#define GGC_REG_CSS_CTL__RET_EN_WL_BLE_POS                                                          	11
#define GGC_REG_CSS_CTL__RET_EN_WL_BLE_WIDTH                                                        	1
#define GGC_REG_CSS_CTL__RET_EN_WL_BLE_MASK                                                         	(0x1 << GGC_REG_CSS_CTL__RET_EN_WL_BLE_POS)
#define GGC_REG_CSS_CTL__RET_EN_WL_BLE_SET(x)                                                       	(((x) & 0x1) << GGC_REG_CSS_CTL__RET_EN_WL_BLE_POS)
#define GGC_REG_CSS_CTL__RET_EN_WL_BLE_CLEAR                                                        	(~GGC_REG_CSS_CTL__RET_EN_WL_BLE_MASK)

/* Field CSS_CTL_RSVD0 definition */
#define GGC_REG_CSS_CTL__CSS_CTL_RSVD0_POS                                                          	12
#define GGC_REG_CSS_CTL__CSS_CTL_RSVD0_WIDTH                                                        	12
#define GGC_REG_CSS_CTL__CSS_CTL_RSVD0_MASK                                                         	(0xfff << GGC_REG_CSS_CTL__CSS_CTL_RSVD0_POS)
#define GGC_REG_CSS_CTL__CSS_CTL_RSVD0_SET(x)                                                       	(((x) & 0xfff) << GGC_REG_CSS_CTL__CSS_CTL_RSVD0_POS)
#define GGC_REG_CSS_CTL__CSS_CTL_RSVD0_CLEAR                                                        	(~GGC_REG_CSS_CTL__CSS_CTL_RSVD0_MASK)

/* Field MCU2SDIO_IRQ definition */
#define GGC_REG_CSS_CTL__MCU2SDIO_IRQ_POS                                                           	24
#define GGC_REG_CSS_CTL__MCU2SDIO_IRQ_WIDTH                                                         	8
#define GGC_REG_CSS_CTL__MCU2SDIO_IRQ_MASK                                                          	(0xff << GGC_REG_CSS_CTL__MCU2SDIO_IRQ_POS)
#define GGC_REG_CSS_CTL__MCU2SDIO_IRQ_SET(x)                                                        	(((x) & 0xff) << GGC_REG_CSS_CTL__MCU2SDIO_IRQ_POS)
#define GGC_REG_CSS_CTL__MCU2SDIO_IRQ_CLEAR                                                         	(~GGC_REG_CSS_CTL__MCU2SDIO_IRQ_MASK)

/* Register GGC_REG_ERR_STS */
#define GGC_REG_ERR_STS_OFFSET                                                                      	0x00000068
#define GGC_REG_ERR_STS_SIZE                                                                        	0x32

/* Field CSSREGION_RDERR definition */
#define GGC_REG_ERR_STS__CSSREGION_RDERR_POS                                                        	0
#define GGC_REG_ERR_STS__CSSREGION_RDERR_WIDTH                                                      	1
#define GGC_REG_ERR_STS__CSSREGION_RDERR_MASK                                                       	(0x1 << GGC_REG_ERR_STS__CSSREGION_RDERR_POS)
#define GGC_REG_ERR_STS__CSSREGION_RDERR_SET(x)                                                     	(((x) & 0x1) << GGC_REG_ERR_STS__CSSREGION_RDERR_POS)
#define GGC_REG_ERR_STS__CSSREGION_RDERR_CLEAR                                                      	(~GGC_REG_ERR_STS__CSSREGION_RDERR_MASK)

/* Field CSSREGION_WRERR definition */
#define GGC_REG_ERR_STS__CSSREGION_WRERR_POS                                                        	1
#define GGC_REG_ERR_STS__CSSREGION_WRERR_WIDTH                                                      	1
#define GGC_REG_ERR_STS__CSSREGION_WRERR_MASK                                                       	(0x1 << GGC_REG_ERR_STS__CSSREGION_WRERR_POS)
#define GGC_REG_ERR_STS__CSSREGION_WRERR_SET(x)                                                     	(((x) & 0x1) << GGC_REG_ERR_STS__CSSREGION_WRERR_POS)
#define GGC_REG_ERR_STS__CSSREGION_WRERR_CLEAR                                                      	(~GGC_REG_ERR_STS__CSSREGION_WRERR_MASK)

/* Field CSSREGION_AHBERR definition */
#define GGC_REG_ERR_STS__CSSREGION_AHBERR_POS                                                       	2
#define GGC_REG_ERR_STS__CSSREGION_AHBERR_WIDTH                                                     	1
#define GGC_REG_ERR_STS__CSSREGION_AHBERR_MASK                                                      	(0x1 << GGC_REG_ERR_STS__CSSREGION_AHBERR_POS)
#define GGC_REG_ERR_STS__CSSREGION_AHBERR_SET(x)                                                    	(((x) & 0x1) << GGC_REG_ERR_STS__CSSREGION_AHBERR_POS)
#define GGC_REG_ERR_STS__CSSREGION_AHBERR_CLEAR                                                     	(~GGC_REG_ERR_STS__CSSREGION_AHBERR_MASK)

/* Field MCUREGION_RDERR definition */
#define GGC_REG_ERR_STS__MCUREGION_RDERR_POS                                                        	3
#define GGC_REG_ERR_STS__MCUREGION_RDERR_WIDTH                                                      	1
#define GGC_REG_ERR_STS__MCUREGION_RDERR_MASK                                                       	(0x1 << GGC_REG_ERR_STS__MCUREGION_RDERR_POS)
#define GGC_REG_ERR_STS__MCUREGION_RDERR_SET(x)                                                     	(((x) & 0x1) << GGC_REG_ERR_STS__MCUREGION_RDERR_POS)
#define GGC_REG_ERR_STS__MCUREGION_RDERR_CLEAR                                                      	(~GGC_REG_ERR_STS__MCUREGION_RDERR_MASK)

/* Field MCUREGION_WRERR definition */
#define GGC_REG_ERR_STS__MCUREGION_WRERR_POS                                                        	4
#define GGC_REG_ERR_STS__MCUREGION_WRERR_WIDTH                                                      	1
#define GGC_REG_ERR_STS__MCUREGION_WRERR_MASK                                                       	(0x1 << GGC_REG_ERR_STS__MCUREGION_WRERR_POS)
#define GGC_REG_ERR_STS__MCUREGION_WRERR_SET(x)                                                     	(((x) & 0x1) << GGC_REG_ERR_STS__MCUREGION_WRERR_POS)
#define GGC_REG_ERR_STS__MCUREGION_WRERR_CLEAR                                                      	(~GGC_REG_ERR_STS__MCUREGION_WRERR_MASK)

/* Field MCUREGION_AHBERR definition */
#define GGC_REG_ERR_STS__MCUREGION_AHBERR_POS                                                       	5
#define GGC_REG_ERR_STS__MCUREGION_AHBERR_WIDTH                                                     	1
#define GGC_REG_ERR_STS__MCUREGION_AHBERR_MASK                                                      	(0x1 << GGC_REG_ERR_STS__MCUREGION_AHBERR_POS)
#define GGC_REG_ERR_STS__MCUREGION_AHBERR_SET(x)                                                    	(((x) & 0x1) << GGC_REG_ERR_STS__MCUREGION_AHBERR_POS)
#define GGC_REG_ERR_STS__MCUREGION_AHBERR_CLEAR                                                     	(~GGC_REG_ERR_STS__MCUREGION_AHBERR_MASK)

/* Register GGC_REG_EXT_MCU_STS */
#define GGC_REG_EXT_MCU_STS_OFFSET                                                                  	0x0000006C
#define GGC_REG_EXT_MCU_STS_SIZE                                                                    	0x32

/* Field SW_STRAP0 definition */
#define GGC_REG_EXT_MCU_STS__SW_STRAP0_POS                                                          	0
#define GGC_REG_EXT_MCU_STS__SW_STRAP0_WIDTH                                                        	1
#define GGC_REG_EXT_MCU_STS__SW_STRAP0_MASK                                                         	(0x1 << GGC_REG_EXT_MCU_STS__SW_STRAP0_POS)
#define GGC_REG_EXT_MCU_STS__SW_STRAP0_SET(x)                                                       	(((x) & 0x1) << GGC_REG_EXT_MCU_STS__SW_STRAP0_POS)
#define GGC_REG_EXT_MCU_STS__SW_STRAP0_CLEAR                                                        	(~GGC_REG_EXT_MCU_STS__SW_STRAP0_MASK)

/* Field SW_STRAP1 definition */
#define GGC_REG_EXT_MCU_STS__SW_STRAP1_POS                                                          	1
#define GGC_REG_EXT_MCU_STS__SW_STRAP1_WIDTH                                                        	2
#define GGC_REG_EXT_MCU_STS__SW_STRAP1_MASK                                                         	(0x3 << GGC_REG_EXT_MCU_STS__SW_STRAP1_POS)
#define GGC_REG_EXT_MCU_STS__SW_STRAP1_SET(x)                                                       	(((x) & 0x3) << GGC_REG_EXT_MCU_STS__SW_STRAP1_POS)
#define GGC_REG_EXT_MCU_STS__SW_STRAP1_CLEAR                                                        	(~GGC_REG_EXT_MCU_STS__SW_STRAP1_MASK)

/* Field DAP_SEL_STRAP definition */
#define GGC_REG_EXT_MCU_STS__DAP_SEL_STRAP_POS                                                      	3
#define GGC_REG_EXT_MCU_STS__DAP_SEL_STRAP_WIDTH                                                    	2
#define GGC_REG_EXT_MCU_STS__DAP_SEL_STRAP_MASK                                                     	(0x3 << GGC_REG_EXT_MCU_STS__DAP_SEL_STRAP_POS)
#define GGC_REG_EXT_MCU_STS__DAP_SEL_STRAP_SET(x)                                                   	(((x) & 0x3) << GGC_REG_EXT_MCU_STS__DAP_SEL_STRAP_POS)
#define GGC_REG_EXT_MCU_STS__DAP_SEL_STRAP_CLEAR                                                    	(~GGC_REG_EXT_MCU_STS__DAP_SEL_STRAP_MASK)

/* Register GGC_REG_MCU_DBG_CTL */
#define GGC_REG_MCU_DBG_CTL_OFFSET                                                                  	0x00000070
#define GGC_REG_MCU_DBG_CTL_SIZE                                                                    	0x32

/* Field DBG_CLK_GATE_EN definition */
#define GGC_REG_MCU_DBG_CTL__DBG_CLK_GATE_EN_POS                                                    	0
#define GGC_REG_MCU_DBG_CTL__DBG_CLK_GATE_EN_WIDTH                                                  	1
#define GGC_REG_MCU_DBG_CTL__DBG_CLK_GATE_EN_MASK                                                   	(0x1 << GGC_REG_MCU_DBG_CTL__DBG_CLK_GATE_EN_POS)
#define GGC_REG_MCU_DBG_CTL__DBG_CLK_GATE_EN_SET(x)                                                 	(((x) & 0x1) << GGC_REG_MCU_DBG_CTL__DBG_CLK_GATE_EN_POS)
#define GGC_REG_MCU_DBG_CTL__DBG_CLK_GATE_EN_CLEAR                                                  	(~GGC_REG_MCU_DBG_CTL__DBG_CLK_GATE_EN_MASK)

/* Field EXT_DBG_SEL definition */
#define GGC_REG_MCU_DBG_CTL__EXT_DBG_SEL_POS                                                        	1
#define GGC_REG_MCU_DBG_CTL__EXT_DBG_SEL_WIDTH                                                      	4
#define GGC_REG_MCU_DBG_CTL__EXT_DBG_SEL_MASK                                                       	(0xf << GGC_REG_MCU_DBG_CTL__EXT_DBG_SEL_POS)
#define GGC_REG_MCU_DBG_CTL__EXT_DBG_SEL_SET(x)                                                     	(((x) & 0xf) << GGC_REG_MCU_DBG_CTL__EXT_DBG_SEL_POS)
#define GGC_REG_MCU_DBG_CTL__EXT_DBG_SEL_CLEAR                                                      	(~GGC_REG_MCU_DBG_CTL__EXT_DBG_SEL_MASK)

/* Field MCU_DBG_CTRL_RSVD0 definition */
#define GGC_REG_MCU_DBG_CTL__MCU_DBG_CTRL_RSVD0_POS                                                 	5
#define GGC_REG_MCU_DBG_CTL__MCU_DBG_CTRL_RSVD0_WIDTH                                               	1
#define GGC_REG_MCU_DBG_CTL__MCU_DBG_CTRL_RSVD0_MASK                                                	(0x1 << GGC_REG_MCU_DBG_CTL__MCU_DBG_CTRL_RSVD0_POS)
#define GGC_REG_MCU_DBG_CTL__MCU_DBG_CTRL_RSVD0_SET(x)                                              	(((x) & 0x1) << GGC_REG_MCU_DBG_CTL__MCU_DBG_CTRL_RSVD0_POS)
#define GGC_REG_MCU_DBG_CTL__MCU_DBG_CTRL_RSVD0_CLEAR                                               	(~GGC_REG_MCU_DBG_CTL__MCU_DBG_CTRL_RSVD0_MASK)

/* Field MCU_DBG_BUS_OUT definition */
#define GGC_REG_MCU_DBG_CTL__MCU_DBG_BUS_OUT_POS                                                    	6
#define GGC_REG_MCU_DBG_CTL__MCU_DBG_BUS_OUT_WIDTH                                                  	5
#define GGC_REG_MCU_DBG_CTL__MCU_DBG_BUS_OUT_MASK                                                   	(0x1f << GGC_REG_MCU_DBG_CTL__MCU_DBG_BUS_OUT_POS)
#define GGC_REG_MCU_DBG_CTL__MCU_DBG_BUS_OUT_SET(x)                                                 	(((x) & 0x1f) << GGC_REG_MCU_DBG_CTL__MCU_DBG_BUS_OUT_POS)
#define GGC_REG_MCU_DBG_CTL__MCU_DBG_BUS_OUT_CLEAR                                                  	(~GGC_REG_MCU_DBG_CTL__MCU_DBG_BUS_OUT_MASK)

/* Field MCU_DBG_BUS_ROTATE definition */
#define GGC_REG_MCU_DBG_CTL__MCU_DBG_BUS_ROTATE_POS                                                 	11
#define GGC_REG_MCU_DBG_CTL__MCU_DBG_BUS_ROTATE_WIDTH                                               	3
#define GGC_REG_MCU_DBG_CTL__MCU_DBG_BUS_ROTATE_MASK                                                	(0x7 << GGC_REG_MCU_DBG_CTL__MCU_DBG_BUS_ROTATE_POS)
#define GGC_REG_MCU_DBG_CTL__MCU_DBG_BUS_ROTATE_SET(x)                                              	(((x) & 0x7) << GGC_REG_MCU_DBG_CTL__MCU_DBG_BUS_ROTATE_POS)
#define GGC_REG_MCU_DBG_CTL__MCU_DBG_BUS_ROTATE_CLEAR                                               	(~GGC_REG_MCU_DBG_CTL__MCU_DBG_BUS_ROTATE_MASK)

/* Register GGC_REG_MCU_SDIOD_CTL */
#define GGC_REG_MCU_SDIOD_CTL_OFFSET                                                                	0x00000074
#define GGC_REG_MCU_SDIOD_CTL_SIZE                                                                  	0x32

/* Field SDIO_SLOWCLK_MUX_CFG definition */
#define GGC_REG_MCU_SDIOD_CTL__SDIO_SLOWCLK_MUX_CFG_POS                                             	0
#define GGC_REG_MCU_SDIOD_CTL__SDIO_SLOWCLK_MUX_CFG_WIDTH                                           	1
#define GGC_REG_MCU_SDIOD_CTL__SDIO_SLOWCLK_MUX_CFG_MASK                                            	(0x1 << GGC_REG_MCU_SDIOD_CTL__SDIO_SLOWCLK_MUX_CFG_POS)
#define GGC_REG_MCU_SDIOD_CTL__SDIO_SLOWCLK_MUX_CFG_SET(x)                                          	(((x) & 0x1) << GGC_REG_MCU_SDIOD_CTL__SDIO_SLOWCLK_MUX_CFG_POS)
#define GGC_REG_MCU_SDIOD_CTL__SDIO_SLOWCLK_MUX_CFG_CLEAR                                           	(~GGC_REG_MCU_SDIOD_CTL__SDIO_SLOWCLK_MUX_CFG_MASK)

/* Field PAD_SDIOD_CLK_EN definition */
#define GGC_REG_MCU_SDIOD_CTL__PAD_SDIOD_CLK_EN_POS                                                 	1
#define GGC_REG_MCU_SDIOD_CTL__PAD_SDIOD_CLK_EN_WIDTH                                               	1
#define GGC_REG_MCU_SDIOD_CTL__PAD_SDIOD_CLK_EN_MASK                                                	(0x1 << GGC_REG_MCU_SDIOD_CTL__PAD_SDIOD_CLK_EN_POS)
#define GGC_REG_MCU_SDIOD_CTL__PAD_SDIOD_CLK_EN_SET(x)                                              	(((x) & 0x1) << GGC_REG_MCU_SDIOD_CTL__PAD_SDIOD_CLK_EN_POS)
#define GGC_REG_MCU_SDIOD_CTL__PAD_SDIOD_CLK_EN_CLEAR                                               	(~GGC_REG_MCU_SDIOD_CTL__PAD_SDIOD_CLK_EN_MASK)

/* Field SDIODOFF definition */
#define GGC_REG_MCU_SDIOD_CTL__SDIODOFF_POS                                                         	2
#define GGC_REG_MCU_SDIOD_CTL__SDIODOFF_WIDTH                                                       	1
#define GGC_REG_MCU_SDIOD_CTL__SDIODOFF_MASK                                                        	(0x1 << GGC_REG_MCU_SDIOD_CTL__SDIODOFF_POS)
#define GGC_REG_MCU_SDIOD_CTL__SDIODOFF_SET(x)                                                      	(((x) & 0x1) << GGC_REG_MCU_SDIOD_CTL__SDIODOFF_POS)
#define GGC_REG_MCU_SDIOD_CTL__SDIODOFF_CLEAR                                                       	(~GGC_REG_MCU_SDIOD_CTL__SDIODOFF_MASK)

/* Field SDIOD_SOFT_RESET definition */
#define GGC_REG_MCU_SDIOD_CTL__SDIOD_SOFT_RESET_POS                                                 	3
#define GGC_REG_MCU_SDIOD_CTL__SDIOD_SOFT_RESET_WIDTH                                               	1
#define GGC_REG_MCU_SDIOD_CTL__SDIOD_SOFT_RESET_MASK                                                	(0x1 << GGC_REG_MCU_SDIOD_CTL__SDIOD_SOFT_RESET_POS)
#define GGC_REG_MCU_SDIOD_CTL__SDIOD_SOFT_RESET_SET(x)                                              	(((x) & 0x1) << GGC_REG_MCU_SDIOD_CTL__SDIOD_SOFT_RESET_POS)
#define GGC_REG_MCU_SDIOD_CTL__SDIOD_SOFT_RESET_CLEAR                                               	(~GGC_REG_MCU_SDIOD_CTL__SDIOD_SOFT_RESET_MASK)

/* Field SDIOD_AXI_CLK_EN definition */
#define GGC_REG_MCU_SDIOD_CTL__SDIOD_AXI_CLK_EN_POS                                                 	4
#define GGC_REG_MCU_SDIOD_CTL__SDIOD_AXI_CLK_EN_WIDTH                                               	1
#define GGC_REG_MCU_SDIOD_CTL__SDIOD_AXI_CLK_EN_MASK                                                	(0x1 << GGC_REG_MCU_SDIOD_CTL__SDIOD_AXI_CLK_EN_POS)
#define GGC_REG_MCU_SDIOD_CTL__SDIOD_AXI_CLK_EN_SET(x)                                              	(((x) & 0x1) << GGC_REG_MCU_SDIOD_CTL__SDIOD_AXI_CLK_EN_POS)
#define GGC_REG_MCU_SDIOD_CTL__SDIOD_AXI_CLK_EN_CLEAR                                               	(~GGC_REG_MCU_SDIOD_CTL__SDIOD_AXI_CLK_EN_MASK)

/* Register GGC_REG_MEM_PWR_CTL */
#define GGC_REG_MEM_PWR_CTL_OFFSET                                                                  	0x00000078
#define GGC_REG_MEM_PWR_CTL_SIZE                                                                    	0x32

/* Field NPU_RET1N definition */
#define GGC_REG_MEM_PWR_CTL__NPU_RET1N_POS                                                          	0
#define GGC_REG_MEM_PWR_CTL__NPU_RET1N_WIDTH                                                        	1
#define GGC_REG_MEM_PWR_CTL__NPU_RET1N_MASK                                                         	(0x1 << GGC_REG_MEM_PWR_CTL__NPU_RET1N_POS)
#define GGC_REG_MEM_PWR_CTL__NPU_RET1N_SET(x)                                                       	(((x) & 0x1) << GGC_REG_MEM_PWR_CTL__NPU_RET1N_POS)
#define GGC_REG_MEM_PWR_CTL__NPU_RET1N_CLEAR                                                        	(~GGC_REG_MEM_PWR_CTL__NPU_RET1N_MASK)

/* Field NPU_RET2N definition */
#define GGC_REG_MEM_PWR_CTL__NPU_RET2N_POS                                                          	1
#define GGC_REG_MEM_PWR_CTL__NPU_RET2N_WIDTH                                                        	1
#define GGC_REG_MEM_PWR_CTL__NPU_RET2N_MASK                                                         	(0x1 << GGC_REG_MEM_PWR_CTL__NPU_RET2N_POS)
#define GGC_REG_MEM_PWR_CTL__NPU_RET2N_SET(x)                                                       	(((x) & 0x1) << GGC_REG_MEM_PWR_CTL__NPU_RET2N_POS)
#define GGC_REG_MEM_PWR_CTL__NPU_RET2N_CLEAR                                                        	(~GGC_REG_MEM_PWR_CTL__NPU_RET2N_MASK)

/* Field NPU_PGEN definition */
#define GGC_REG_MEM_PWR_CTL__NPU_PGEN_POS                                                           	2
#define GGC_REG_MEM_PWR_CTL__NPU_PGEN_WIDTH                                                         	1
#define GGC_REG_MEM_PWR_CTL__NPU_PGEN_MASK                                                          	(0x1 << GGC_REG_MEM_PWR_CTL__NPU_PGEN_POS)
#define GGC_REG_MEM_PWR_CTL__NPU_PGEN_SET(x)                                                        	(((x) & 0x1) << GGC_REG_MEM_PWR_CTL__NPU_PGEN_POS)
#define GGC_REG_MEM_PWR_CTL__NPU_PGEN_CLEAR                                                         	(~GGC_REG_MEM_PWR_CTL__NPU_PGEN_MASK)

/* Field USB_RET1N definition */
#define GGC_REG_MEM_PWR_CTL__USB_RET1N_POS                                                          	3
#define GGC_REG_MEM_PWR_CTL__USB_RET1N_WIDTH                                                        	1
#define GGC_REG_MEM_PWR_CTL__USB_RET1N_MASK                                                         	(0x1 << GGC_REG_MEM_PWR_CTL__USB_RET1N_POS)
#define GGC_REG_MEM_PWR_CTL__USB_RET1N_SET(x)                                                       	(((x) & 0x1) << GGC_REG_MEM_PWR_CTL__USB_RET1N_POS)
#define GGC_REG_MEM_PWR_CTL__USB_RET1N_CLEAR                                                        	(~GGC_REG_MEM_PWR_CTL__USB_RET1N_MASK)

/* Field USB_RET2N definition */
#define GGC_REG_MEM_PWR_CTL__USB_RET2N_POS                                                          	4
#define GGC_REG_MEM_PWR_CTL__USB_RET2N_WIDTH                                                        	1
#define GGC_REG_MEM_PWR_CTL__USB_RET2N_MASK                                                         	(0x1 << GGC_REG_MEM_PWR_CTL__USB_RET2N_POS)
#define GGC_REG_MEM_PWR_CTL__USB_RET2N_SET(x)                                                       	(((x) & 0x1) << GGC_REG_MEM_PWR_CTL__USB_RET2N_POS)
#define GGC_REG_MEM_PWR_CTL__USB_RET2N_CLEAR                                                        	(~GGC_REG_MEM_PWR_CTL__USB_RET2N_MASK)

/* Field USB_PGEN definition */
#define GGC_REG_MEM_PWR_CTL__USB_PGEN_POS                                                           	5
#define GGC_REG_MEM_PWR_CTL__USB_PGEN_WIDTH                                                         	1
#define GGC_REG_MEM_PWR_CTL__USB_PGEN_MASK                                                          	(0x1 << GGC_REG_MEM_PWR_CTL__USB_PGEN_POS)
#define GGC_REG_MEM_PWR_CTL__USB_PGEN_SET(x)                                                        	(((x) & 0x1) << GGC_REG_MEM_PWR_CTL__USB_PGEN_POS)
#define GGC_REG_MEM_PWR_CTL__USB_PGEN_CLEAR                                                         	(~GGC_REG_MEM_PWR_CTL__USB_PGEN_MASK)

/* Register GGC_REG_MEM_PWR_STS */
#define GGC_REG_MEM_PWR_STS_OFFSET                                                                  	0x0000007C
#define GGC_REG_MEM_PWR_STS_SIZE                                                                    	0x32

/* Field NPU_PRDYN definition */
#define GGC_REG_MEM_PWR_STS__NPU_PRDYN_POS                                                          	0
#define GGC_REG_MEM_PWR_STS__NPU_PRDYN_WIDTH                                                        	14
#define GGC_REG_MEM_PWR_STS__NPU_PRDYN_MASK                                                         	(0x3fff << GGC_REG_MEM_PWR_STS__NPU_PRDYN_POS)
#define GGC_REG_MEM_PWR_STS__NPU_PRDYN_SET(x)                                                       	(((x) & 0x3fff) << GGC_REG_MEM_PWR_STS__NPU_PRDYN_POS)
#define GGC_REG_MEM_PWR_STS__NPU_PRDYN_CLEAR                                                        	(~GGC_REG_MEM_PWR_STS__NPU_PRDYN_MASK)

/* Field USB_PRDYN definition */
#define GGC_REG_MEM_PWR_STS__USB_PRDYN_POS                                                          	14
#define GGC_REG_MEM_PWR_STS__USB_PRDYN_WIDTH                                                        	1
#define GGC_REG_MEM_PWR_STS__USB_PRDYN_MASK                                                         	(0x1 << GGC_REG_MEM_PWR_STS__USB_PRDYN_POS)
#define GGC_REG_MEM_PWR_STS__USB_PRDYN_SET(x)                                                       	(((x) & 0x1) << GGC_REG_MEM_PWR_STS__USB_PRDYN_POS)
#define GGC_REG_MEM_PWR_STS__USB_PRDYN_CLEAR                                                        	(~GGC_REG_MEM_PWR_STS__USB_PRDYN_MASK)

/* Register GGC_REG_PWR_CTL_REG */
#define GGC_REG_PWR_CTL_REG_OFFSET                                                                  	0x00000080
#define GGC_REG_PWR_CTL_REG_SIZE                                                                    	0x32

/* Field THRES_SEL_SW definition */
#define GGC_REG_PWR_CTL_REG__THRES_SEL_SW_POS                                                       	0
#define GGC_REG_PWR_CTL_REG__THRES_SEL_SW_WIDTH                                                     	2
#define GGC_REG_PWR_CTL_REG__THRES_SEL_SW_MASK                                                      	(0x3 << GGC_REG_PWR_CTL_REG__THRES_SEL_SW_POS)
#define GGC_REG_PWR_CTL_REG__THRES_SEL_SW_SET(x)                                                    	(((x) & 0x3) << GGC_REG_PWR_CTL_REG__THRES_SEL_SW_POS)
#define GGC_REG_PWR_CTL_REG__THRES_SEL_SW_CLEAR                                                     	(~GGC_REG_PWR_CTL_REG__THRES_SEL_SW_MASK)

/* Field THRES_SEL_MRET definition */
#define GGC_REG_PWR_CTL_REG__THRES_SEL_MRET_POS                                                     	2
#define GGC_REG_PWR_CTL_REG__THRES_SEL_MRET_WIDTH                                                   	2
#define GGC_REG_PWR_CTL_REG__THRES_SEL_MRET_MASK                                                    	(0x3 << GGC_REG_PWR_CTL_REG__THRES_SEL_MRET_POS)
#define GGC_REG_PWR_CTL_REG__THRES_SEL_MRET_SET(x)                                                  	(((x) & 0x3) << GGC_REG_PWR_CTL_REG__THRES_SEL_MRET_POS)
#define GGC_REG_PWR_CTL_REG__THRES_SEL_MRET_CLEAR                                                   	(~GGC_REG_PWR_CTL_REG__THRES_SEL_MRET_MASK)

/* Field THRES_SEL_LRET definition */
#define GGC_REG_PWR_CTL_REG__THRES_SEL_LRET_POS                                                     	4
#define GGC_REG_PWR_CTL_REG__THRES_SEL_LRET_WIDTH                                                   	2
#define GGC_REG_PWR_CTL_REG__THRES_SEL_LRET_MASK                                                    	(0x3 << GGC_REG_PWR_CTL_REG__THRES_SEL_LRET_POS)
#define GGC_REG_PWR_CTL_REG__THRES_SEL_LRET_SET(x)                                                  	(((x) & 0x3) << GGC_REG_PWR_CTL_REG__THRES_SEL_LRET_POS)
#define GGC_REG_PWR_CTL_REG__THRES_SEL_LRET_CLEAR                                                   	(~GGC_REG_PWR_CTL_REG__THRES_SEL_LRET_MASK)

/* Field POK_DEL_SEL_SW definition */
#define GGC_REG_PWR_CTL_REG__POK_DEL_SEL_SW_POS                                                     	6
#define GGC_REG_PWR_CTL_REG__POK_DEL_SEL_SW_WIDTH                                                   	3
#define GGC_REG_PWR_CTL_REG__POK_DEL_SEL_SW_MASK                                                    	(0x7 << GGC_REG_PWR_CTL_REG__POK_DEL_SEL_SW_POS)
#define GGC_REG_PWR_CTL_REG__POK_DEL_SEL_SW_SET(x)                                                  	(((x) & 0x7) << GGC_REG_PWR_CTL_REG__POK_DEL_SEL_SW_POS)
#define GGC_REG_PWR_CTL_REG__POK_DEL_SEL_SW_CLEAR                                                   	(~GGC_REG_PWR_CTL_REG__POK_DEL_SEL_SW_MASK)

/* Field POK_DEL_SEL_MRET definition */
#define GGC_REG_PWR_CTL_REG__POK_DEL_SEL_MRET_POS                                                   	9
#define GGC_REG_PWR_CTL_REG__POK_DEL_SEL_MRET_WIDTH                                                 	3
#define GGC_REG_PWR_CTL_REG__POK_DEL_SEL_MRET_MASK                                                  	(0x7 << GGC_REG_PWR_CTL_REG__POK_DEL_SEL_MRET_POS)
#define GGC_REG_PWR_CTL_REG__POK_DEL_SEL_MRET_SET(x)                                                	(((x) & 0x7) << GGC_REG_PWR_CTL_REG__POK_DEL_SEL_MRET_POS)
#define GGC_REG_PWR_CTL_REG__POK_DEL_SEL_MRET_CLEAR                                                 	(~GGC_REG_PWR_CTL_REG__POK_DEL_SEL_MRET_MASK)

/* Field POK_DEL_SEL_LRET definition */
#define GGC_REG_PWR_CTL_REG__POK_DEL_SEL_LRET_POS                                                   	12
#define GGC_REG_PWR_CTL_REG__POK_DEL_SEL_LRET_WIDTH                                                 	3
#define GGC_REG_PWR_CTL_REG__POK_DEL_SEL_LRET_MASK                                                  	(0x7 << GGC_REG_PWR_CTL_REG__POK_DEL_SEL_LRET_POS)
#define GGC_REG_PWR_CTL_REG__POK_DEL_SEL_LRET_SET(x)                                                	(((x) & 0x7) << GGC_REG_PWR_CTL_REG__POK_DEL_SEL_LRET_POS)
#define GGC_REG_PWR_CTL_REG__POK_DEL_SEL_LRET_CLEAR                                                 	(~GGC_REG_PWR_CTL_REG__POK_DEL_SEL_LRET_MASK)

/* Field WDT_EN_SW definition */
#define GGC_REG_PWR_CTL_REG__WDT_EN_SW_POS                                                          	15
#define GGC_REG_PWR_CTL_REG__WDT_EN_SW_WIDTH                                                        	1
#define GGC_REG_PWR_CTL_REG__WDT_EN_SW_MASK                                                         	(0x1 << GGC_REG_PWR_CTL_REG__WDT_EN_SW_POS)
#define GGC_REG_PWR_CTL_REG__WDT_EN_SW_SET(x)                                                       	(((x) & 0x1) << GGC_REG_PWR_CTL_REG__WDT_EN_SW_POS)
#define GGC_REG_PWR_CTL_REG__WDT_EN_SW_CLEAR                                                        	(~GGC_REG_PWR_CTL_REG__WDT_EN_SW_MASK)

/* Field WDT_EN_MRET definition */
#define GGC_REG_PWR_CTL_REG__WDT_EN_MRET_POS                                                        	16
#define GGC_REG_PWR_CTL_REG__WDT_EN_MRET_WIDTH                                                      	1
#define GGC_REG_PWR_CTL_REG__WDT_EN_MRET_MASK                                                       	(0x1 << GGC_REG_PWR_CTL_REG__WDT_EN_MRET_POS)
#define GGC_REG_PWR_CTL_REG__WDT_EN_MRET_SET(x)                                                     	(((x) & 0x1) << GGC_REG_PWR_CTL_REG__WDT_EN_MRET_POS)
#define GGC_REG_PWR_CTL_REG__WDT_EN_MRET_CLEAR                                                      	(~GGC_REG_PWR_CTL_REG__WDT_EN_MRET_MASK)

/* Field WDT_EN_LRET definition */
#define GGC_REG_PWR_CTL_REG__WDT_EN_LRET_POS                                                        	17
#define GGC_REG_PWR_CTL_REG__WDT_EN_LRET_WIDTH                                                      	1
#define GGC_REG_PWR_CTL_REG__WDT_EN_LRET_MASK                                                       	(0x1 << GGC_REG_PWR_CTL_REG__WDT_EN_LRET_POS)
#define GGC_REG_PWR_CTL_REG__WDT_EN_LRET_SET(x)                                                     	(((x) & 0x1) << GGC_REG_PWR_CTL_REG__WDT_EN_LRET_POS)
#define GGC_REG_PWR_CTL_REG__WDT_EN_LRET_CLEAR                                                      	(~GGC_REG_PWR_CTL_REG__WDT_EN_LRET_MASK)

/* Field CURRENT_LIMIT_SW definition */
#define GGC_REG_PWR_CTL_REG__CURRENT_LIMIT_SW_POS                                                   	18
#define GGC_REG_PWR_CTL_REG__CURRENT_LIMIT_SW_WIDTH                                                 	2
#define GGC_REG_PWR_CTL_REG__CURRENT_LIMIT_SW_MASK                                                  	(0x3 << GGC_REG_PWR_CTL_REG__CURRENT_LIMIT_SW_POS)
#define GGC_REG_PWR_CTL_REG__CURRENT_LIMIT_SW_SET(x)                                                	(((x) & 0x3) << GGC_REG_PWR_CTL_REG__CURRENT_LIMIT_SW_POS)
#define GGC_REG_PWR_CTL_REG__CURRENT_LIMIT_SW_CLEAR                                                 	(~GGC_REG_PWR_CTL_REG__CURRENT_LIMIT_SW_MASK)

/* Field CURRENT_LIMIT_MRET definition */
#define GGC_REG_PWR_CTL_REG__CURRENT_LIMIT_MRET_POS                                                 	20
#define GGC_REG_PWR_CTL_REG__CURRENT_LIMIT_MRET_WIDTH                                               	2
#define GGC_REG_PWR_CTL_REG__CURRENT_LIMIT_MRET_MASK                                                	(0x3 << GGC_REG_PWR_CTL_REG__CURRENT_LIMIT_MRET_POS)
#define GGC_REG_PWR_CTL_REG__CURRENT_LIMIT_MRET_SET(x)                                              	(((x) & 0x3) << GGC_REG_PWR_CTL_REG__CURRENT_LIMIT_MRET_POS)
#define GGC_REG_PWR_CTL_REG__CURRENT_LIMIT_MRET_CLEAR                                               	(~GGC_REG_PWR_CTL_REG__CURRENT_LIMIT_MRET_MASK)

/* Field CURRENT_LIMIT_LRET definition */
#define GGC_REG_PWR_CTL_REG__CURRENT_LIMIT_LRET_POS                                                 	22
#define GGC_REG_PWR_CTL_REG__CURRENT_LIMIT_LRET_WIDTH                                               	2
#define GGC_REG_PWR_CTL_REG__CURRENT_LIMIT_LRET_MASK                                                	(0x3 << GGC_REG_PWR_CTL_REG__CURRENT_LIMIT_LRET_POS)
#define GGC_REG_PWR_CTL_REG__CURRENT_LIMIT_LRET_SET(x)                                              	(((x) & 0x3) << GGC_REG_PWR_CTL_REG__CURRENT_LIMIT_LRET_POS)
#define GGC_REG_PWR_CTL_REG__CURRENT_LIMIT_LRET_CLEAR                                               	(~GGC_REG_PWR_CTL_REG__CURRENT_LIMIT_LRET_MASK)

/* Field DISABLE_PWROK_OVR definition */
#define GGC_REG_PWR_CTL_REG__DISABLE_PWROK_OVR_POS                                                  	24
#define GGC_REG_PWR_CTL_REG__DISABLE_PWROK_OVR_WIDTH                                                	1
#define GGC_REG_PWR_CTL_REG__DISABLE_PWROK_OVR_MASK                                                 	(0x1 << GGC_REG_PWR_CTL_REG__DISABLE_PWROK_OVR_POS)
#define GGC_REG_PWR_CTL_REG__DISABLE_PWROK_OVR_SET(x)                                               	(((x) & 0x1) << GGC_REG_PWR_CTL_REG__DISABLE_PWROK_OVR_POS)
#define GGC_REG_PWR_CTL_REG__DISABLE_PWROK_OVR_CLEAR                                                	(~GGC_REG_PWR_CTL_REG__DISABLE_PWROK_OVR_MASK)

/* Register GGC_REG_PWR_STS_REG */
#define GGC_REG_PWR_STS_REG_OFFSET                                                                  	0x00000084
#define GGC_REG_PWR_STS_REG_SIZE                                                                    	0x32

/* Field SW_ON_OUT_SW definition */
#define GGC_REG_PWR_STS_REG__SW_ON_OUT_SW_POS                                                       	0
#define GGC_REG_PWR_STS_REG__SW_ON_OUT_SW_WIDTH                                                     	1
#define GGC_REG_PWR_STS_REG__SW_ON_OUT_SW_MASK                                                      	(0x1 << GGC_REG_PWR_STS_REG__SW_ON_OUT_SW_POS)
#define GGC_REG_PWR_STS_REG__SW_ON_OUT_SW_SET(x)                                                    	(((x) & 0x1) << GGC_REG_PWR_STS_REG__SW_ON_OUT_SW_POS)
#define GGC_REG_PWR_STS_REG__SW_ON_OUT_SW_CLEAR                                                     	(~GGC_REG_PWR_STS_REG__SW_ON_OUT_SW_MASK)

/* Field SW_ON_OUT_MRET definition */
#define GGC_REG_PWR_STS_REG__SW_ON_OUT_MRET_POS                                                     	1
#define GGC_REG_PWR_STS_REG__SW_ON_OUT_MRET_WIDTH                                                   	1
#define GGC_REG_PWR_STS_REG__SW_ON_OUT_MRET_MASK                                                    	(0x1 << GGC_REG_PWR_STS_REG__SW_ON_OUT_MRET_POS)
#define GGC_REG_PWR_STS_REG__SW_ON_OUT_MRET_SET(x)                                                  	(((x) & 0x1) << GGC_REG_PWR_STS_REG__SW_ON_OUT_MRET_POS)
#define GGC_REG_PWR_STS_REG__SW_ON_OUT_MRET_CLEAR                                                   	(~GGC_REG_PWR_STS_REG__SW_ON_OUT_MRET_MASK)

/* Field SW_ON_OUT_LRET definition */
#define GGC_REG_PWR_STS_REG__SW_ON_OUT_LRET_POS                                                     	2
#define GGC_REG_PWR_STS_REG__SW_ON_OUT_LRET_WIDTH                                                   	1
#define GGC_REG_PWR_STS_REG__SW_ON_OUT_LRET_MASK                                                    	(0x1 << GGC_REG_PWR_STS_REG__SW_ON_OUT_LRET_POS)
#define GGC_REG_PWR_STS_REG__SW_ON_OUT_LRET_SET(x)                                                  	(((x) & 0x1) << GGC_REG_PWR_STS_REG__SW_ON_OUT_LRET_POS)
#define GGC_REG_PWR_STS_REG__SW_ON_OUT_LRET_CLEAR                                                   	(~GGC_REG_PWR_STS_REG__SW_ON_OUT_LRET_MASK)

/* Field PWROK_OUT_SW definition */
#define GGC_REG_PWR_STS_REG__PWROK_OUT_SW_POS                                                       	3
#define GGC_REG_PWR_STS_REG__PWROK_OUT_SW_WIDTH                                                     	1
#define GGC_REG_PWR_STS_REG__PWROK_OUT_SW_MASK                                                      	(0x1 << GGC_REG_PWR_STS_REG__PWROK_OUT_SW_POS)
#define GGC_REG_PWR_STS_REG__PWROK_OUT_SW_SET(x)                                                    	(((x) & 0x1) << GGC_REG_PWR_STS_REG__PWROK_OUT_SW_POS)
#define GGC_REG_PWR_STS_REG__PWROK_OUT_SW_CLEAR                                                     	(~GGC_REG_PWR_STS_REG__PWROK_OUT_SW_MASK)

/* Field PWROK_OUT_MRET definition */
#define GGC_REG_PWR_STS_REG__PWROK_OUT_MRET_POS                                                     	4
#define GGC_REG_PWR_STS_REG__PWROK_OUT_MRET_WIDTH                                                   	1
#define GGC_REG_PWR_STS_REG__PWROK_OUT_MRET_MASK                                                    	(0x1 << GGC_REG_PWR_STS_REG__PWROK_OUT_MRET_POS)
#define GGC_REG_PWR_STS_REG__PWROK_OUT_MRET_SET(x)                                                  	(((x) & 0x1) << GGC_REG_PWR_STS_REG__PWROK_OUT_MRET_POS)
#define GGC_REG_PWR_STS_REG__PWROK_OUT_MRET_CLEAR                                                   	(~GGC_REG_PWR_STS_REG__PWROK_OUT_MRET_MASK)

/* Field PWROK_OUT_LRET definition */
#define GGC_REG_PWR_STS_REG__PWROK_OUT_LRET_POS                                                     	5
#define GGC_REG_PWR_STS_REG__PWROK_OUT_LRET_WIDTH                                                   	1
#define GGC_REG_PWR_STS_REG__PWROK_OUT_LRET_MASK                                                    	(0x1 << GGC_REG_PWR_STS_REG__PWROK_OUT_LRET_POS)
#define GGC_REG_PWR_STS_REG__PWROK_OUT_LRET_SET(x)                                                  	(((x) & 0x1) << GGC_REG_PWR_STS_REG__PWROK_OUT_LRET_POS)
#define GGC_REG_PWR_STS_REG__PWROK_OUT_LRET_CLEAR                                                   	(~GGC_REG_PWR_STS_REG__PWROK_OUT_LRET_MASK)

/* Field PWR_ERR_OUT_SW definition */
#define GGC_REG_PWR_STS_REG__PWR_ERR_OUT_SW_POS                                                     	6
#define GGC_REG_PWR_STS_REG__PWR_ERR_OUT_SW_WIDTH                                                   	1
#define GGC_REG_PWR_STS_REG__PWR_ERR_OUT_SW_MASK                                                    	(0x1 << GGC_REG_PWR_STS_REG__PWR_ERR_OUT_SW_POS)
#define GGC_REG_PWR_STS_REG__PWR_ERR_OUT_SW_SET(x)                                                  	(((x) & 0x1) << GGC_REG_PWR_STS_REG__PWR_ERR_OUT_SW_POS)
#define GGC_REG_PWR_STS_REG__PWR_ERR_OUT_SW_CLEAR                                                   	(~GGC_REG_PWR_STS_REG__PWR_ERR_OUT_SW_MASK)

/* Field PWR_ERR_OUT_MRET definition */
#define GGC_REG_PWR_STS_REG__PWR_ERR_OUT_MRET_POS                                                   	7
#define GGC_REG_PWR_STS_REG__PWR_ERR_OUT_MRET_WIDTH                                                 	1
#define GGC_REG_PWR_STS_REG__PWR_ERR_OUT_MRET_MASK                                                  	(0x1 << GGC_REG_PWR_STS_REG__PWR_ERR_OUT_MRET_POS)
#define GGC_REG_PWR_STS_REG__PWR_ERR_OUT_MRET_SET(x)                                                	(((x) & 0x1) << GGC_REG_PWR_STS_REG__PWR_ERR_OUT_MRET_POS)
#define GGC_REG_PWR_STS_REG__PWR_ERR_OUT_MRET_CLEAR                                                 	(~GGC_REG_PWR_STS_REG__PWR_ERR_OUT_MRET_MASK)

/* Field PWR_ERR_OUT_LRET definition */
#define GGC_REG_PWR_STS_REG__PWR_ERR_OUT_LRET_POS                                                   	8
#define GGC_REG_PWR_STS_REG__PWR_ERR_OUT_LRET_WIDTH                                                 	1
#define GGC_REG_PWR_STS_REG__PWR_ERR_OUT_LRET_MASK                                                  	(0x1 << GGC_REG_PWR_STS_REG__PWR_ERR_OUT_LRET_POS)
#define GGC_REG_PWR_STS_REG__PWR_ERR_OUT_LRET_SET(x)                                                	(((x) & 0x1) << GGC_REG_PWR_STS_REG__PWR_ERR_OUT_LRET_POS)
#define GGC_REG_PWR_STS_REG__PWR_ERR_OUT_LRET_CLEAR                                                 	(~GGC_REG_PWR_STS_REG__PWR_ERR_OUT_LRET_MASK)

/* Field SWOK_OUT_SW definition */
#define GGC_REG_PWR_STS_REG__SWOK_OUT_SW_POS                                                        	9
#define GGC_REG_PWR_STS_REG__SWOK_OUT_SW_WIDTH                                                      	1
#define GGC_REG_PWR_STS_REG__SWOK_OUT_SW_MASK                                                       	(0x1 << GGC_REG_PWR_STS_REG__SWOK_OUT_SW_POS)
#define GGC_REG_PWR_STS_REG__SWOK_OUT_SW_SET(x)                                                     	(((x) & 0x1) << GGC_REG_PWR_STS_REG__SWOK_OUT_SW_POS)
#define GGC_REG_PWR_STS_REG__SWOK_OUT_SW_CLEAR                                                      	(~GGC_REG_PWR_STS_REG__SWOK_OUT_SW_MASK)

/* Field SWOK_OUT_MRET definition */
#define GGC_REG_PWR_STS_REG__SWOK_OUT_MRET_POS                                                      	10
#define GGC_REG_PWR_STS_REG__SWOK_OUT_MRET_WIDTH                                                    	1
#define GGC_REG_PWR_STS_REG__SWOK_OUT_MRET_MASK                                                     	(0x1 << GGC_REG_PWR_STS_REG__SWOK_OUT_MRET_POS)
#define GGC_REG_PWR_STS_REG__SWOK_OUT_MRET_SET(x)                                                   	(((x) & 0x1) << GGC_REG_PWR_STS_REG__SWOK_OUT_MRET_POS)
#define GGC_REG_PWR_STS_REG__SWOK_OUT_MRET_CLEAR                                                    	(~GGC_REG_PWR_STS_REG__SWOK_OUT_MRET_MASK)

/* Field SWOK_OUT_LRET definition */
#define GGC_REG_PWR_STS_REG__SWOK_OUT_LRET_POS                                                      	11
#define GGC_REG_PWR_STS_REG__SWOK_OUT_LRET_WIDTH                                                    	1
#define GGC_REG_PWR_STS_REG__SWOK_OUT_LRET_MASK                                                     	(0x1 << GGC_REG_PWR_STS_REG__SWOK_OUT_LRET_POS)
#define GGC_REG_PWR_STS_REG__SWOK_OUT_LRET_SET(x)                                                   	(((x) & 0x1) << GGC_REG_PWR_STS_REG__SWOK_OUT_LRET_POS)
#define GGC_REG_PWR_STS_REG__SWOK_OUT_LRET_CLEAR                                                    	(~GGC_REG_PWR_STS_REG__SWOK_OUT_LRET_MASK)

/* Register GGC_REG_SPARE_REG */
#define GGC_REG_SPARE_REG_OFFSET                                                                    	0x00000088
#define GGC_REG_SPARE_REG_SIZE                                                                      	0x32

/* Field SPARE0 definition */
#define GGC_REG_SPARE_REG__SPARE0_POS                                                               	0
#define GGC_REG_SPARE_REG__SPARE0_WIDTH                                                             	16
#define GGC_REG_SPARE_REG__SPARE0_MASK                                                              	(0xffff << GGC_REG_SPARE_REG__SPARE0_POS)
#define GGC_REG_SPARE_REG__SPARE0_SET(x)                                                            	(((x) & 0xffff) << GGC_REG_SPARE_REG__SPARE0_POS)
#define GGC_REG_SPARE_REG__SPARE0_CLEAR                                                             	(~GGC_REG_SPARE_REG__SPARE0_MASK)

/* Field SPARE1 definition */
#define GGC_REG_SPARE_REG__SPARE1_POS                                                               	16
#define GGC_REG_SPARE_REG__SPARE1_WIDTH                                                             	16
#define GGC_REG_SPARE_REG__SPARE1_MASK                                                              	(0xffff << GGC_REG_SPARE_REG__SPARE1_POS)
#define GGC_REG_SPARE_REG__SPARE1_SET(x)                                                            	(((x) & 0xffff) << GGC_REG_SPARE_REG__SPARE1_POS)
#define GGC_REG_SPARE_REG__SPARE1_CLEAR                                                             	(~GGC_REG_SPARE_REG__SPARE1_MASK)

/* Register GGC_REG_CSHL_Frame_Avail */
#define GGC_REG_CSHL_FRAME_AVAIL_OFFSET                                                             	0x00000400
#define GGC_REG_CSHL_FRAME_AVAIL_SIZE                                                               	0x32

/* Field FRAME_AVAIL definition */
#define GGC_REG_CSHL_FRAME_AVAIL__FRAME_AVAIL_POS                                                   	0
#define GGC_REG_CSHL_FRAME_AVAIL__FRAME_AVAIL_WIDTH                                                 	1
#define GGC_REG_CSHL_FRAME_AVAIL__FRAME_AVAIL_MASK                                                  	(0x1 << GGC_REG_CSHL_FRAME_AVAIL__FRAME_AVAIL_POS)
#define GGC_REG_CSHL_FRAME_AVAIL__FRAME_AVAIL_SET(x)                                                	(((x) & 0x1) << GGC_REG_CSHL_FRAME_AVAIL__FRAME_AVAIL_POS)
#define GGC_REG_CSHL_FRAME_AVAIL__FRAME_AVAIL_CLEAR                                                 	(~GGC_REG_CSHL_FRAME_AVAIL__FRAME_AVAIL_MASK)

/* Field IPV4 definition */
#define GGC_REG_CSHL_FRAME_AVAIL__IPV4_POS                                                          	1
#define GGC_REG_CSHL_FRAME_AVAIL__IPV4_WIDTH                                                        	1
#define GGC_REG_CSHL_FRAME_AVAIL__IPV4_MASK                                                         	(0x1 << GGC_REG_CSHL_FRAME_AVAIL__IPV4_POS)
#define GGC_REG_CSHL_FRAME_AVAIL__IPV4_SET(x)                                                       	(((x) & 0x1) << GGC_REG_CSHL_FRAME_AVAIL__IPV4_POS)
#define GGC_REG_CSHL_FRAME_AVAIL__IPV4_CLEAR                                                        	(~GGC_REG_CSHL_FRAME_AVAIL__IPV4_MASK)

/* Field IPV6 definition */
#define GGC_REG_CSHL_FRAME_AVAIL__IPV6_POS                                                          	2
#define GGC_REG_CSHL_FRAME_AVAIL__IPV6_WIDTH                                                        	1
#define GGC_REG_CSHL_FRAME_AVAIL__IPV6_MASK                                                         	(0x1 << GGC_REG_CSHL_FRAME_AVAIL__IPV6_POS)
#define GGC_REG_CSHL_FRAME_AVAIL__IPV6_SET(x)                                                       	(((x) & 0x1) << GGC_REG_CSHL_FRAME_AVAIL__IPV6_POS)
#define GGC_REG_CSHL_FRAME_AVAIL__IPV6_CLEAR                                                        	(~GGC_REG_CSHL_FRAME_AVAIL__IPV6_MASK)

/* Field TCP definition */
#define GGC_REG_CSHL_FRAME_AVAIL__TCP_POS                                                           	3
#define GGC_REG_CSHL_FRAME_AVAIL__TCP_WIDTH                                                         	1
#define GGC_REG_CSHL_FRAME_AVAIL__TCP_MASK                                                          	(0x1 << GGC_REG_CSHL_FRAME_AVAIL__TCP_POS)
#define GGC_REG_CSHL_FRAME_AVAIL__TCP_SET(x)                                                        	(((x) & 0x1) << GGC_REG_CSHL_FRAME_AVAIL__TCP_POS)
#define GGC_REG_CSHL_FRAME_AVAIL__TCP_CLEAR                                                         	(~GGC_REG_CSHL_FRAME_AVAIL__TCP_MASK)

/* Field UDP definition */
#define GGC_REG_CSHL_FRAME_AVAIL__UDP_POS                                                           	4
#define GGC_REG_CSHL_FRAME_AVAIL__UDP_WIDTH                                                         	1
#define GGC_REG_CSHL_FRAME_AVAIL__UDP_MASK                                                          	(0x1 << GGC_REG_CSHL_FRAME_AVAIL__UDP_POS)
#define GGC_REG_CSHL_FRAME_AVAIL__UDP_SET(x)                                                        	(((x) & 0x1) << GGC_REG_CSHL_FRAME_AVAIL__UDP_POS)
#define GGC_REG_CSHL_FRAME_AVAIL__UDP_CLEAR                                                         	(~GGC_REG_CSHL_FRAME_AVAIL__UDP_MASK)

/* Field BIT_REV_EN definition */
#define GGC_REG_CSHL_FRAME_AVAIL__BIT_REV_EN_POS                                                    	5
#define GGC_REG_CSHL_FRAME_AVAIL__BIT_REV_EN_WIDTH                                                  	1
#define GGC_REG_CSHL_FRAME_AVAIL__BIT_REV_EN_MASK                                                   	(0x1 << GGC_REG_CSHL_FRAME_AVAIL__BIT_REV_EN_POS)
#define GGC_REG_CSHL_FRAME_AVAIL__BIT_REV_EN_SET(x)                                                 	(((x) & 0x1) << GGC_REG_CSHL_FRAME_AVAIL__BIT_REV_EN_POS)
#define GGC_REG_CSHL_FRAME_AVAIL__BIT_REV_EN_CLEAR                                                  	(~GGC_REG_CSHL_FRAME_AVAIL__BIT_REV_EN_MASK)

/* Field HW_REV_EN definition */
#define GGC_REG_CSHL_FRAME_AVAIL__HW_REV_EN_POS                                                     	6
#define GGC_REG_CSHL_FRAME_AVAIL__HW_REV_EN_WIDTH                                                   	1
#define GGC_REG_CSHL_FRAME_AVAIL__HW_REV_EN_MASK                                                    	(0x1 << GGC_REG_CSHL_FRAME_AVAIL__HW_REV_EN_POS)
#define GGC_REG_CSHL_FRAME_AVAIL__HW_REV_EN_SET(x)                                                  	(((x) & 0x1) << GGC_REG_CSHL_FRAME_AVAIL__HW_REV_EN_POS)
#define GGC_REG_CSHL_FRAME_AVAIL__HW_REV_EN_CLEAR                                                   	(~GGC_REG_CSHL_FRAME_AVAIL__HW_REV_EN_MASK)

/* Field W_REV_EN definition */
#define GGC_REG_CSHL_FRAME_AVAIL__W_REV_EN_POS                                                      	7
#define GGC_REG_CSHL_FRAME_AVAIL__W_REV_EN_WIDTH                                                    	1
#define GGC_REG_CSHL_FRAME_AVAIL__W_REV_EN_MASK                                                     	(0x1 << GGC_REG_CSHL_FRAME_AVAIL__W_REV_EN_POS)
#define GGC_REG_CSHL_FRAME_AVAIL__W_REV_EN_SET(x)                                                   	(((x) & 0x1) << GGC_REG_CSHL_FRAME_AVAIL__W_REV_EN_POS)
#define GGC_REG_CSHL_FRAME_AVAIL__W_REV_EN_CLEAR                                                    	(~GGC_REG_CSHL_FRAME_AVAIL__W_REV_EN_MASK)

/* Field IP_HEADER_LENGTH definition */
#define GGC_REG_CSHL_FRAME_AVAIL__IP_HEADER_LENGTH_POS                                              	8
#define GGC_REG_CSHL_FRAME_AVAIL__IP_HEADER_LENGTH_WIDTH                                            	8
#define GGC_REG_CSHL_FRAME_AVAIL__IP_HEADER_LENGTH_MASK                                             	(0xff << GGC_REG_CSHL_FRAME_AVAIL__IP_HEADER_LENGTH_POS)
#define GGC_REG_CSHL_FRAME_AVAIL__IP_HEADER_LENGTH_SET(x)                                           	(((x) & 0xff) << GGC_REG_CSHL_FRAME_AVAIL__IP_HEADER_LENGTH_POS)
#define GGC_REG_CSHL_FRAME_AVAIL__IP_HEADER_LENGTH_CLEAR                                            	(~GGC_REG_CSHL_FRAME_AVAIL__IP_HEADER_LENGTH_MASK)

/* Field TL_PACKET_LENGTH definition */
#define GGC_REG_CSHL_FRAME_AVAIL__TL_PACKET_LENGTH_POS                                              	16
#define GGC_REG_CSHL_FRAME_AVAIL__TL_PACKET_LENGTH_WIDTH                                            	16
#define GGC_REG_CSHL_FRAME_AVAIL__TL_PACKET_LENGTH_MASK                                             	(0xffff << GGC_REG_CSHL_FRAME_AVAIL__TL_PACKET_LENGTH_POS)
#define GGC_REG_CSHL_FRAME_AVAIL__TL_PACKET_LENGTH_SET(x)                                           	(((x) & 0xffff) << GGC_REG_CSHL_FRAME_AVAIL__TL_PACKET_LENGTH_POS)
#define GGC_REG_CSHL_FRAME_AVAIL__TL_PACKET_LENGTH_CLEAR                                            	(~GGC_REG_CSHL_FRAME_AVAIL__TL_PACKET_LENGTH_MASK)

/* Register GGC_REG_Checksum_STS1 */
#define GGC_REG_CHECKSUM_STS1_OFFSET                                                                	0x00000404
#define GGC_REG_CHECKSUM_STS1_SIZE                                                                  	0x32

/* Field IP_CS definition */
#define GGC_REG_CHECKSUM_STS1__IP_CS_POS                                                            	0
#define GGC_REG_CHECKSUM_STS1__IP_CS_WIDTH                                                          	16
#define GGC_REG_CHECKSUM_STS1__IP_CS_MASK                                                           	(0xffff << GGC_REG_CHECKSUM_STS1__IP_CS_POS)
#define GGC_REG_CHECKSUM_STS1__IP_CS_SET(x)                                                         	(((x) & 0xffff) << GGC_REG_CHECKSUM_STS1__IP_CS_POS)
#define GGC_REG_CHECKSUM_STS1__IP_CS_CLEAR                                                          	(~GGC_REG_CHECKSUM_STS1__IP_CS_MASK)

/* Field TL_CS definition */
#define GGC_REG_CHECKSUM_STS1__TL_CS_POS                                                            	16
#define GGC_REG_CHECKSUM_STS1__TL_CS_WIDTH                                                          	16
#define GGC_REG_CHECKSUM_STS1__TL_CS_MASK                                                           	(0xffff << GGC_REG_CHECKSUM_STS1__TL_CS_POS)
#define GGC_REG_CHECKSUM_STS1__TL_CS_SET(x)                                                         	(((x) & 0xffff) << GGC_REG_CHECKSUM_STS1__TL_CS_POS)
#define GGC_REG_CHECKSUM_STS1__TL_CS_CLEAR                                                          	(~GGC_REG_CHECKSUM_STS1__TL_CS_MASK)

/* Register GGC_REG_Checksum_STS2 */
#define GGC_REG_CHECKSUM_STS2_OFFSET                                                                	0x00000408
#define GGC_REG_CHECKSUM_STS2_SIZE                                                                  	0x32

/* Field IP_VERIFY definition */
#define GGC_REG_CHECKSUM_STS2__IP_VERIFY_POS                                                        	0
#define GGC_REG_CHECKSUM_STS2__IP_VERIFY_WIDTH                                                      	1
#define GGC_REG_CHECKSUM_STS2__IP_VERIFY_MASK                                                       	(0x1 << GGC_REG_CHECKSUM_STS2__IP_VERIFY_POS)
#define GGC_REG_CHECKSUM_STS2__IP_VERIFY_SET(x)                                                     	(((x) & 0x1) << GGC_REG_CHECKSUM_STS2__IP_VERIFY_POS)
#define GGC_REG_CHECKSUM_STS2__IP_VERIFY_CLEAR                                                      	(~GGC_REG_CHECKSUM_STS2__IP_VERIFY_MASK)

/* Field TL_VERIFY definition */
#define GGC_REG_CHECKSUM_STS2__TL_VERIFY_POS                                                        	1
#define GGC_REG_CHECKSUM_STS2__TL_VERIFY_WIDTH                                                      	1
#define GGC_REG_CHECKSUM_STS2__TL_VERIFY_MASK                                                       	(0x1 << GGC_REG_CHECKSUM_STS2__TL_VERIFY_POS)
#define GGC_REG_CHECKSUM_STS2__TL_VERIFY_SET(x)                                                     	(((x) & 0x1) << GGC_REG_CHECKSUM_STS2__TL_VERIFY_POS)
#define GGC_REG_CHECKSUM_STS2__TL_VERIFY_CLEAR                                                      	(~GGC_REG_CHECKSUM_STS2__TL_VERIFY_MASK)

/* Field STATE definition */
#define GGC_REG_CHECKSUM_STS2__STATE_POS                                                            	2
#define GGC_REG_CHECKSUM_STS2__STATE_WIDTH                                                          	3
#define GGC_REG_CHECKSUM_STS2__STATE_MASK                                                           	(0x7 << GGC_REG_CHECKSUM_STS2__STATE_POS)
#define GGC_REG_CHECKSUM_STS2__STATE_SET(x)                                                         	(((x) & 0x7) << GGC_REG_CHECKSUM_STS2__STATE_POS)
#define GGC_REG_CHECKSUM_STS2__STATE_CLEAR                                                          	(~GGC_REG_CHECKSUM_STS2__STATE_MASK)

/* Field COUNTER definition */
#define GGC_REG_CHECKSUM_STS2__COUNTER_POS                                                          	5
#define GGC_REG_CHECKSUM_STS2__COUNTER_WIDTH                                                        	14
#define GGC_REG_CHECKSUM_STS2__COUNTER_MASK                                                         	(0x3fff << GGC_REG_CHECKSUM_STS2__COUNTER_POS)
#define GGC_REG_CHECKSUM_STS2__COUNTER_SET(x)                                                       	(((x) & 0x3fff) << GGC_REG_CHECKSUM_STS2__COUNTER_POS)
#define GGC_REG_CHECKSUM_STS2__COUNTER_CLEAR                                                        	(~GGC_REG_CHECKSUM_STS2__COUNTER_MASK)

/* Register GGC_REG_Checksum_STS3 */
#define GGC_REG_CHECKSUM_STS3_OFFSET                                                                	0x0000040C
#define GGC_REG_CHECKSUM_STS3_SIZE                                                                  	0x32

/* Field IP_SUM definition */
#define GGC_REG_CHECKSUM_STS3__IP_SUM_POS                                                           	0
#define GGC_REG_CHECKSUM_STS3__IP_SUM_WIDTH                                                         	16
#define GGC_REG_CHECKSUM_STS3__IP_SUM_MASK                                                          	(0xffff << GGC_REG_CHECKSUM_STS3__IP_SUM_POS)
#define GGC_REG_CHECKSUM_STS3__IP_SUM_SET(x)                                                        	(((x) & 0xffff) << GGC_REG_CHECKSUM_STS3__IP_SUM_POS)
#define GGC_REG_CHECKSUM_STS3__IP_SUM_CLEAR                                                         	(~GGC_REG_CHECKSUM_STS3__IP_SUM_MASK)

/* Field TL_SUM definition */
#define GGC_REG_CHECKSUM_STS3__TL_SUM_POS                                                           	16
#define GGC_REG_CHECKSUM_STS3__TL_SUM_WIDTH                                                         	16
#define GGC_REG_CHECKSUM_STS3__TL_SUM_MASK                                                          	(0xffff << GGC_REG_CHECKSUM_STS3__TL_SUM_POS)
#define GGC_REG_CHECKSUM_STS3__TL_SUM_SET(x)                                                        	(((x) & 0xffff) << GGC_REG_CHECKSUM_STS3__TL_SUM_POS)
#define GGC_REG_CHECKSUM_STS3__TL_SUM_CLEAR                                                         	(~GGC_REG_CHECKSUM_STS3__TL_SUM_MASK)

/* Register GGC_REG_Checksum_STS4 */
#define GGC_REG_CHECKSUM_STS4_OFFSET                                                                	0x00000410
#define GGC_REG_CHECKSUM_STS4_SIZE                                                                  	0x32

/* Field DATA_IN definition */
#define GGC_REG_CHECKSUM_STS4__DATA_IN_POS                                                          	0
#define GGC_REG_CHECKSUM_STS4__DATA_IN_WIDTH                                                        	32
#define GGC_REG_CHECKSUM_STS4__DATA_IN_MASK                                                         	(0xffffffff << GGC_REG_CHECKSUM_STS4__DATA_IN_POS)
#define GGC_REG_CHECKSUM_STS4__DATA_IN_SET(x)                                                       	(((x) & 0xffffffff) << GGC_REG_CHECKSUM_STS4__DATA_IN_POS)
#define GGC_REG_CHECKSUM_STS4__DATA_IN_CLEAR                                                        	(~GGC_REG_CHECKSUM_STS4__DATA_IN_MASK)

/* Register GGC_REG_Checksum_Allign_offset */
#define GGC_REG_CHECKSUM_ALLIGN_OFFSET_OFFSET                                                       	0x00000414
#define GGC_REG_CHECKSUM_ALLIGN_OFFSET_SIZE                                                         	0x32

/* Field CS_ALLIGN_OFFSET definition */
#define GGC_REG_CHECKSUM_ALLIGN_OFFSET__CS_ALLIGN_OFFSET_POS                                        	0
#define GGC_REG_CHECKSUM_ALLIGN_OFFSET__CS_ALLIGN_OFFSET_WIDTH                                      	8
#define GGC_REG_CHECKSUM_ALLIGN_OFFSET__CS_ALLIGN_OFFSET_MASK                                       	(0xff << GGC_REG_CHECKSUM_ALLIGN_OFFSET__CS_ALLIGN_OFFSET_POS)
#define GGC_REG_CHECKSUM_ALLIGN_OFFSET__CS_ALLIGN_OFFSET_SET(x)                                     	(((x) & 0xff) << GGC_REG_CHECKSUM_ALLIGN_OFFSET__CS_ALLIGN_OFFSET_POS)
#define GGC_REG_CHECKSUM_ALLIGN_OFFSET__CS_ALLIGN_OFFSET_CLEAR                                      	(~GGC_REG_CHECKSUM_ALLIGN_OFFSET__CS_ALLIGN_OFFSET_MASK)

/* Register GGC_REG_PINMUX_CTL4 */
#define GGC_REG_PINMUX_CTL4_OFFSET                                                                  	0x00000418
#define GGC_REG_PINMUX_CTL4_SIZE                                                                    	0x32

/* Field PINMUX_CTL4_GPIO32 definition */
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO32_POS                                                 	0
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO32_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO32_MASK                                                	(0xf << GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO32_POS)
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO32_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO32_POS)
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO32_CLEAR                                               	(~GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO32_MASK)

/* Field PINMUX_CTL4_GPIO33 definition */
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO33_POS                                                 	4
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO33_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO33_MASK                                                	(0xf << GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO33_POS)
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO33_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO33_POS)
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO33_CLEAR                                               	(~GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO33_MASK)

/* Field PINMUX_CTL4_GPIO34 definition */
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO34_POS                                                 	8
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO34_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO34_MASK                                                	(0xf << GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO34_POS)
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO34_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO34_POS)
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO34_CLEAR                                               	(~GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO34_MASK)

/* Field PINMUX_CTL4_GPIO35 definition */
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO35_POS                                                 	12
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO35_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO35_MASK                                                	(0xf << GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO35_POS)
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO35_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO35_POS)
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO35_CLEAR                                               	(~GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO35_MASK)

/* Field PINMUX_CTL4_GPIO36 definition */
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO36_POS                                                 	16
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO36_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO36_MASK                                                	(0xf << GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO36_POS)
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO36_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO36_POS)
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO36_CLEAR                                               	(~GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO36_MASK)

/* Field PINMUX_CTL4_GPIO37 definition */
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO37_POS                                                 	20
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO37_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO37_MASK                                                	(0xf << GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO37_POS)
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO37_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO37_POS)
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO37_CLEAR                                               	(~GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO37_MASK)

/* Field PINMUX_CTL4_GPIO38 definition */
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO38_POS                                                 	24
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO38_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO38_MASK                                                	(0xf << GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO38_POS)
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO38_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO38_POS)
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO38_CLEAR                                               	(~GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO38_MASK)

/* Field PINMUX_CTL4_GPIO39 definition */
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO39_POS                                                 	28
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO39_WIDTH                                               	4
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO39_MASK                                                	(0xf << GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO39_POS)
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO39_SET(x)                                              	(((x) & 0xf) << GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO39_POS)
#define GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO39_CLEAR                                               	(~GGC_REG_PINMUX_CTL4__PINMUX_CTL4_GPIO39_MASK)

/* Register GGC_REG_PAD_REG8_reg */
#define GGC_REG_PAD_REG8_REG_OFFSET                                                                 	0x0000041C
#define GGC_REG_PAD_REG8_REG_SIZE                                                                   	0x32

/* Field IE_0 definition */
#define GGC_REG_PAD_REG8_REG__IE_0_POS                                                              	0
#define GGC_REG_PAD_REG8_REG__IE_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG8_REG__IE_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG8_REG__IE_0_POS)
#define GGC_REG_PAD_REG8_REG__IE_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG8_REG__IE_0_POS)
#define GGC_REG_PAD_REG8_REG__IE_0_CLEAR                                                            	(~GGC_REG_PAD_REG8_REG__IE_0_MASK)

/* Field PIN1_0 definition */
#define GGC_REG_PAD_REG8_REG__PIN1_0_POS                                                            	1
#define GGC_REG_PAD_REG8_REG__PIN1_0_WIDTH                                                          	1
#define GGC_REG_PAD_REG8_REG__PIN1_0_MASK                                                           	(0x1 << GGC_REG_PAD_REG8_REG__PIN1_0_POS)
#define GGC_REG_PAD_REG8_REG__PIN1_0_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG8_REG__PIN1_0_POS)
#define GGC_REG_PAD_REG8_REG__PIN1_0_CLEAR                                                          	(~GGC_REG_PAD_REG8_REG__PIN1_0_MASK)

/* Field PIN2_0 definition */
#define GGC_REG_PAD_REG8_REG__PIN2_0_POS                                                            	2
#define GGC_REG_PAD_REG8_REG__PIN2_0_WIDTH                                                          	1
#define GGC_REG_PAD_REG8_REG__PIN2_0_MASK                                                           	(0x1 << GGC_REG_PAD_REG8_REG__PIN2_0_POS)
#define GGC_REG_PAD_REG8_REG__PIN2_0_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG8_REG__PIN2_0_POS)
#define GGC_REG_PAD_REG8_REG__PIN2_0_CLEAR                                                          	(~GGC_REG_PAD_REG8_REG__PIN2_0_MASK)

/* Field PD_0 definition */
#define GGC_REG_PAD_REG8_REG__PD_0_POS                                                              	3
#define GGC_REG_PAD_REG8_REG__PD_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG8_REG__PD_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG8_REG__PD_0_POS)
#define GGC_REG_PAD_REG8_REG__PD_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG8_REG__PD_0_POS)
#define GGC_REG_PAD_REG8_REG__PD_0_CLEAR                                                            	(~GGC_REG_PAD_REG8_REG__PD_0_MASK)

/* Field PU_0 definition */
#define GGC_REG_PAD_REG8_REG__PU_0_POS                                                              	4
#define GGC_REG_PAD_REG8_REG__PU_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG8_REG__PU_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG8_REG__PU_0_POS)
#define GGC_REG_PAD_REG8_REG__PU_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG8_REG__PU_0_POS)
#define GGC_REG_PAD_REG8_REG__PU_0_CLEAR                                                            	(~GGC_REG_PAD_REG8_REG__PU_0_MASK)

/* Field SMT_0 definition */
#define GGC_REG_PAD_REG8_REG__SMT_0_POS                                                             	5
#define GGC_REG_PAD_REG8_REG__SMT_0_WIDTH                                                           	1
#define GGC_REG_PAD_REG8_REG__SMT_0_MASK                                                            	(0x1 << GGC_REG_PAD_REG8_REG__SMT_0_POS)
#define GGC_REG_PAD_REG8_REG__SMT_0_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG8_REG__SMT_0_POS)
#define GGC_REG_PAD_REG8_REG__SMT_0_CLEAR                                                           	(~GGC_REG_PAD_REG8_REG__SMT_0_MASK)

/* Field PAD_CFG_RSVD_0 definition */
#define GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_0_POS                                                    	6
#define GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_0_WIDTH                                                  	2
#define GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_0_MASK                                                   	(0x3 << GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_0_POS)
#define GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_0_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_0_POS)
#define GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_0_CLEAR                                                  	(~GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_0_MASK)

/* Field IE_1 definition */
#define GGC_REG_PAD_REG8_REG__IE_1_POS                                                              	8
#define GGC_REG_PAD_REG8_REG__IE_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG8_REG__IE_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG8_REG__IE_1_POS)
#define GGC_REG_PAD_REG8_REG__IE_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG8_REG__IE_1_POS)
#define GGC_REG_PAD_REG8_REG__IE_1_CLEAR                                                            	(~GGC_REG_PAD_REG8_REG__IE_1_MASK)

/* Field PIN1_1 definition */
#define GGC_REG_PAD_REG8_REG__PIN1_1_POS                                                            	9
#define GGC_REG_PAD_REG8_REG__PIN1_1_WIDTH                                                          	1
#define GGC_REG_PAD_REG8_REG__PIN1_1_MASK                                                           	(0x1 << GGC_REG_PAD_REG8_REG__PIN1_1_POS)
#define GGC_REG_PAD_REG8_REG__PIN1_1_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG8_REG__PIN1_1_POS)
#define GGC_REG_PAD_REG8_REG__PIN1_1_CLEAR                                                          	(~GGC_REG_PAD_REG8_REG__PIN1_1_MASK)

/* Field PIN2_1 definition */
#define GGC_REG_PAD_REG8_REG__PIN2_1_POS                                                            	10
#define GGC_REG_PAD_REG8_REG__PIN2_1_WIDTH                                                          	1
#define GGC_REG_PAD_REG8_REG__PIN2_1_MASK                                                           	(0x1 << GGC_REG_PAD_REG8_REG__PIN2_1_POS)
#define GGC_REG_PAD_REG8_REG__PIN2_1_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG8_REG__PIN2_1_POS)
#define GGC_REG_PAD_REG8_REG__PIN2_1_CLEAR                                                          	(~GGC_REG_PAD_REG8_REG__PIN2_1_MASK)

/* Field PD_1 definition */
#define GGC_REG_PAD_REG8_REG__PD_1_POS                                                              	11
#define GGC_REG_PAD_REG8_REG__PD_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG8_REG__PD_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG8_REG__PD_1_POS)
#define GGC_REG_PAD_REG8_REG__PD_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG8_REG__PD_1_POS)
#define GGC_REG_PAD_REG8_REG__PD_1_CLEAR                                                            	(~GGC_REG_PAD_REG8_REG__PD_1_MASK)

/* Field PU_1 definition */
#define GGC_REG_PAD_REG8_REG__PU_1_POS                                                              	12
#define GGC_REG_PAD_REG8_REG__PU_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG8_REG__PU_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG8_REG__PU_1_POS)
#define GGC_REG_PAD_REG8_REG__PU_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG8_REG__PU_1_POS)
#define GGC_REG_PAD_REG8_REG__PU_1_CLEAR                                                            	(~GGC_REG_PAD_REG8_REG__PU_1_MASK)

/* Field SMT_1 definition */
#define GGC_REG_PAD_REG8_REG__SMT_1_POS                                                             	13
#define GGC_REG_PAD_REG8_REG__SMT_1_WIDTH                                                           	1
#define GGC_REG_PAD_REG8_REG__SMT_1_MASK                                                            	(0x1 << GGC_REG_PAD_REG8_REG__SMT_1_POS)
#define GGC_REG_PAD_REG8_REG__SMT_1_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG8_REG__SMT_1_POS)
#define GGC_REG_PAD_REG8_REG__SMT_1_CLEAR                                                           	(~GGC_REG_PAD_REG8_REG__SMT_1_MASK)

/* Field PAD_CFG_RSVD_1 definition */
#define GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_1_POS                                                    	14
#define GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_1_WIDTH                                                  	2
#define GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_1_MASK                                                   	(0x3 << GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_1_POS)
#define GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_1_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_1_POS)
#define GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_1_CLEAR                                                  	(~GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_1_MASK)

/* Field IE_2 definition */
#define GGC_REG_PAD_REG8_REG__IE_2_POS                                                              	16
#define GGC_REG_PAD_REG8_REG__IE_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG8_REG__IE_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG8_REG__IE_2_POS)
#define GGC_REG_PAD_REG8_REG__IE_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG8_REG__IE_2_POS)
#define GGC_REG_PAD_REG8_REG__IE_2_CLEAR                                                            	(~GGC_REG_PAD_REG8_REG__IE_2_MASK)

/* Field PIN1_2 definition */
#define GGC_REG_PAD_REG8_REG__PIN1_2_POS                                                            	17
#define GGC_REG_PAD_REG8_REG__PIN1_2_WIDTH                                                          	1
#define GGC_REG_PAD_REG8_REG__PIN1_2_MASK                                                           	(0x1 << GGC_REG_PAD_REG8_REG__PIN1_2_POS)
#define GGC_REG_PAD_REG8_REG__PIN1_2_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG8_REG__PIN1_2_POS)
#define GGC_REG_PAD_REG8_REG__PIN1_2_CLEAR                                                          	(~GGC_REG_PAD_REG8_REG__PIN1_2_MASK)

/* Field PIN2_2 definition */
#define GGC_REG_PAD_REG8_REG__PIN2_2_POS                                                            	18
#define GGC_REG_PAD_REG8_REG__PIN2_2_WIDTH                                                          	1
#define GGC_REG_PAD_REG8_REG__PIN2_2_MASK                                                           	(0x1 << GGC_REG_PAD_REG8_REG__PIN2_2_POS)
#define GGC_REG_PAD_REG8_REG__PIN2_2_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG8_REG__PIN2_2_POS)
#define GGC_REG_PAD_REG8_REG__PIN2_2_CLEAR                                                          	(~GGC_REG_PAD_REG8_REG__PIN2_2_MASK)

/* Field PD_2 definition */
#define GGC_REG_PAD_REG8_REG__PD_2_POS                                                              	19
#define GGC_REG_PAD_REG8_REG__PD_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG8_REG__PD_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG8_REG__PD_2_POS)
#define GGC_REG_PAD_REG8_REG__PD_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG8_REG__PD_2_POS)
#define GGC_REG_PAD_REG8_REG__PD_2_CLEAR                                                            	(~GGC_REG_PAD_REG8_REG__PD_2_MASK)

/* Field PU_2 definition */
#define GGC_REG_PAD_REG8_REG__PU_2_POS                                                              	20
#define GGC_REG_PAD_REG8_REG__PU_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG8_REG__PU_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG8_REG__PU_2_POS)
#define GGC_REG_PAD_REG8_REG__PU_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG8_REG__PU_2_POS)
#define GGC_REG_PAD_REG8_REG__PU_2_CLEAR                                                            	(~GGC_REG_PAD_REG8_REG__PU_2_MASK)

/* Field SMT_2 definition */
#define GGC_REG_PAD_REG8_REG__SMT_2_POS                                                             	21
#define GGC_REG_PAD_REG8_REG__SMT_2_WIDTH                                                           	1
#define GGC_REG_PAD_REG8_REG__SMT_2_MASK                                                            	(0x1 << GGC_REG_PAD_REG8_REG__SMT_2_POS)
#define GGC_REG_PAD_REG8_REG__SMT_2_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG8_REG__SMT_2_POS)
#define GGC_REG_PAD_REG8_REG__SMT_2_CLEAR                                                           	(~GGC_REG_PAD_REG8_REG__SMT_2_MASK)

/* Field PAD_CFG_RSVD_2 definition */
#define GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_2_POS                                                    	22
#define GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_2_WIDTH                                                  	2
#define GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_2_MASK                                                   	(0x3 << GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_2_POS)
#define GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_2_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_2_POS)
#define GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_2_CLEAR                                                  	(~GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_2_MASK)

/* Field IE_3 definition */
#define GGC_REG_PAD_REG8_REG__IE_3_POS                                                              	24
#define GGC_REG_PAD_REG8_REG__IE_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG8_REG__IE_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG8_REG__IE_3_POS)
#define GGC_REG_PAD_REG8_REG__IE_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG8_REG__IE_3_POS)
#define GGC_REG_PAD_REG8_REG__IE_3_CLEAR                                                            	(~GGC_REG_PAD_REG8_REG__IE_3_MASK)

/* Field PIN1_3 definition */
#define GGC_REG_PAD_REG8_REG__PIN1_3_POS                                                            	25
#define GGC_REG_PAD_REG8_REG__PIN1_3_WIDTH                                                          	1
#define GGC_REG_PAD_REG8_REG__PIN1_3_MASK                                                           	(0x1 << GGC_REG_PAD_REG8_REG__PIN1_3_POS)
#define GGC_REG_PAD_REG8_REG__PIN1_3_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG8_REG__PIN1_3_POS)
#define GGC_REG_PAD_REG8_REG__PIN1_3_CLEAR                                                          	(~GGC_REG_PAD_REG8_REG__PIN1_3_MASK)

/* Field PIN2_3 definition */
#define GGC_REG_PAD_REG8_REG__PIN2_3_POS                                                            	26
#define GGC_REG_PAD_REG8_REG__PIN2_3_WIDTH                                                          	1
#define GGC_REG_PAD_REG8_REG__PIN2_3_MASK                                                           	(0x1 << GGC_REG_PAD_REG8_REG__PIN2_3_POS)
#define GGC_REG_PAD_REG8_REG__PIN2_3_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG8_REG__PIN2_3_POS)
#define GGC_REG_PAD_REG8_REG__PIN2_3_CLEAR                                                          	(~GGC_REG_PAD_REG8_REG__PIN2_3_MASK)

/* Field PD_3 definition */
#define GGC_REG_PAD_REG8_REG__PD_3_POS                                                              	27
#define GGC_REG_PAD_REG8_REG__PD_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG8_REG__PD_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG8_REG__PD_3_POS)
#define GGC_REG_PAD_REG8_REG__PD_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG8_REG__PD_3_POS)
#define GGC_REG_PAD_REG8_REG__PD_3_CLEAR                                                            	(~GGC_REG_PAD_REG8_REG__PD_3_MASK)

/* Field PU_3 definition */
#define GGC_REG_PAD_REG8_REG__PU_3_POS                                                              	28
#define GGC_REG_PAD_REG8_REG__PU_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG8_REG__PU_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG8_REG__PU_3_POS)
#define GGC_REG_PAD_REG8_REG__PU_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG8_REG__PU_3_POS)
#define GGC_REG_PAD_REG8_REG__PU_3_CLEAR                                                            	(~GGC_REG_PAD_REG8_REG__PU_3_MASK)

/* Field SMT_3 definition */
#define GGC_REG_PAD_REG8_REG__SMT_3_POS                                                             	29
#define GGC_REG_PAD_REG8_REG__SMT_3_WIDTH                                                           	1
#define GGC_REG_PAD_REG8_REG__SMT_3_MASK                                                            	(0x1 << GGC_REG_PAD_REG8_REG__SMT_3_POS)
#define GGC_REG_PAD_REG8_REG__SMT_3_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG8_REG__SMT_3_POS)
#define GGC_REG_PAD_REG8_REG__SMT_3_CLEAR                                                           	(~GGC_REG_PAD_REG8_REG__SMT_3_MASK)

/* Field PAD_CFG_RSVD_3 definition */
#define GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_3_POS                                                    	30
#define GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_3_WIDTH                                                  	2
#define GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_3_MASK                                                   	(0x3 << GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_3_POS)
#define GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_3_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_3_POS)
#define GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_3_CLEAR                                                  	(~GGC_REG_PAD_REG8_REG__PAD_CFG_RSVD_3_MASK)

/* Register GGC_REG_PAD_REG9_reg */
#define GGC_REG_PAD_REG9_REG_OFFSET                                                                 	0x00000420
#define GGC_REG_PAD_REG9_REG_SIZE                                                                   	0x32

/* Field IE_0 definition */
#define GGC_REG_PAD_REG9_REG__IE_0_POS                                                              	0
#define GGC_REG_PAD_REG9_REG__IE_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG9_REG__IE_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG9_REG__IE_0_POS)
#define GGC_REG_PAD_REG9_REG__IE_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG9_REG__IE_0_POS)
#define GGC_REG_PAD_REG9_REG__IE_0_CLEAR                                                            	(~GGC_REG_PAD_REG9_REG__IE_0_MASK)

/* Field PIN1_0 definition */
#define GGC_REG_PAD_REG9_REG__PIN1_0_POS                                                            	1
#define GGC_REG_PAD_REG9_REG__PIN1_0_WIDTH                                                          	1
#define GGC_REG_PAD_REG9_REG__PIN1_0_MASK                                                           	(0x1 << GGC_REG_PAD_REG9_REG__PIN1_0_POS)
#define GGC_REG_PAD_REG9_REG__PIN1_0_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG9_REG__PIN1_0_POS)
#define GGC_REG_PAD_REG9_REG__PIN1_0_CLEAR                                                          	(~GGC_REG_PAD_REG9_REG__PIN1_0_MASK)

/* Field PIN2_0 definition */
#define GGC_REG_PAD_REG9_REG__PIN2_0_POS                                                            	2
#define GGC_REG_PAD_REG9_REG__PIN2_0_WIDTH                                                          	1
#define GGC_REG_PAD_REG9_REG__PIN2_0_MASK                                                           	(0x1 << GGC_REG_PAD_REG9_REG__PIN2_0_POS)
#define GGC_REG_PAD_REG9_REG__PIN2_0_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG9_REG__PIN2_0_POS)
#define GGC_REG_PAD_REG9_REG__PIN2_0_CLEAR                                                          	(~GGC_REG_PAD_REG9_REG__PIN2_0_MASK)

/* Field PD_0 definition */
#define GGC_REG_PAD_REG9_REG__PD_0_POS                                                              	3
#define GGC_REG_PAD_REG9_REG__PD_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG9_REG__PD_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG9_REG__PD_0_POS)
#define GGC_REG_PAD_REG9_REG__PD_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG9_REG__PD_0_POS)
#define GGC_REG_PAD_REG9_REG__PD_0_CLEAR                                                            	(~GGC_REG_PAD_REG9_REG__PD_0_MASK)

/* Field PU_0 definition */
#define GGC_REG_PAD_REG9_REG__PU_0_POS                                                              	4
#define GGC_REG_PAD_REG9_REG__PU_0_WIDTH                                                            	1
#define GGC_REG_PAD_REG9_REG__PU_0_MASK                                                             	(0x1 << GGC_REG_PAD_REG9_REG__PU_0_POS)
#define GGC_REG_PAD_REG9_REG__PU_0_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG9_REG__PU_0_POS)
#define GGC_REG_PAD_REG9_REG__PU_0_CLEAR                                                            	(~GGC_REG_PAD_REG9_REG__PU_0_MASK)

/* Field SMT_0 definition */
#define GGC_REG_PAD_REG9_REG__SMT_0_POS                                                             	5
#define GGC_REG_PAD_REG9_REG__SMT_0_WIDTH                                                           	1
#define GGC_REG_PAD_REG9_REG__SMT_0_MASK                                                            	(0x1 << GGC_REG_PAD_REG9_REG__SMT_0_POS)
#define GGC_REG_PAD_REG9_REG__SMT_0_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG9_REG__SMT_0_POS)
#define GGC_REG_PAD_REG9_REG__SMT_0_CLEAR                                                           	(~GGC_REG_PAD_REG9_REG__SMT_0_MASK)

/* Field PAD_CFG_RSVD_0 definition */
#define GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_0_POS                                                    	6
#define GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_0_WIDTH                                                  	2
#define GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_0_MASK                                                   	(0x3 << GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_0_POS)
#define GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_0_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_0_POS)
#define GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_0_CLEAR                                                  	(~GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_0_MASK)

/* Field IE_1 definition */
#define GGC_REG_PAD_REG9_REG__IE_1_POS                                                              	8
#define GGC_REG_PAD_REG9_REG__IE_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG9_REG__IE_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG9_REG__IE_1_POS)
#define GGC_REG_PAD_REG9_REG__IE_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG9_REG__IE_1_POS)
#define GGC_REG_PAD_REG9_REG__IE_1_CLEAR                                                            	(~GGC_REG_PAD_REG9_REG__IE_1_MASK)

/* Field PIN1_1 definition */
#define GGC_REG_PAD_REG9_REG__PIN1_1_POS                                                            	9
#define GGC_REG_PAD_REG9_REG__PIN1_1_WIDTH                                                          	1
#define GGC_REG_PAD_REG9_REG__PIN1_1_MASK                                                           	(0x1 << GGC_REG_PAD_REG9_REG__PIN1_1_POS)
#define GGC_REG_PAD_REG9_REG__PIN1_1_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG9_REG__PIN1_1_POS)
#define GGC_REG_PAD_REG9_REG__PIN1_1_CLEAR                                                          	(~GGC_REG_PAD_REG9_REG__PIN1_1_MASK)

/* Field PIN2_1 definition */
#define GGC_REG_PAD_REG9_REG__PIN2_1_POS                                                            	10
#define GGC_REG_PAD_REG9_REG__PIN2_1_WIDTH                                                          	1
#define GGC_REG_PAD_REG9_REG__PIN2_1_MASK                                                           	(0x1 << GGC_REG_PAD_REG9_REG__PIN2_1_POS)
#define GGC_REG_PAD_REG9_REG__PIN2_1_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG9_REG__PIN2_1_POS)
#define GGC_REG_PAD_REG9_REG__PIN2_1_CLEAR                                                          	(~GGC_REG_PAD_REG9_REG__PIN2_1_MASK)

/* Field PD_1 definition */
#define GGC_REG_PAD_REG9_REG__PD_1_POS                                                              	11
#define GGC_REG_PAD_REG9_REG__PD_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG9_REG__PD_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG9_REG__PD_1_POS)
#define GGC_REG_PAD_REG9_REG__PD_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG9_REG__PD_1_POS)
#define GGC_REG_PAD_REG9_REG__PD_1_CLEAR                                                            	(~GGC_REG_PAD_REG9_REG__PD_1_MASK)

/* Field PU_1 definition */
#define GGC_REG_PAD_REG9_REG__PU_1_POS                                                              	12
#define GGC_REG_PAD_REG9_REG__PU_1_WIDTH                                                            	1
#define GGC_REG_PAD_REG9_REG__PU_1_MASK                                                             	(0x1 << GGC_REG_PAD_REG9_REG__PU_1_POS)
#define GGC_REG_PAD_REG9_REG__PU_1_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG9_REG__PU_1_POS)
#define GGC_REG_PAD_REG9_REG__PU_1_CLEAR                                                            	(~GGC_REG_PAD_REG9_REG__PU_1_MASK)

/* Field SMT_1 definition */
#define GGC_REG_PAD_REG9_REG__SMT_1_POS                                                             	13
#define GGC_REG_PAD_REG9_REG__SMT_1_WIDTH                                                           	1
#define GGC_REG_PAD_REG9_REG__SMT_1_MASK                                                            	(0x1 << GGC_REG_PAD_REG9_REG__SMT_1_POS)
#define GGC_REG_PAD_REG9_REG__SMT_1_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG9_REG__SMT_1_POS)
#define GGC_REG_PAD_REG9_REG__SMT_1_CLEAR                                                           	(~GGC_REG_PAD_REG9_REG__SMT_1_MASK)

/* Field PAD_CFG_RSVD_1 definition */
#define GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_1_POS                                                    	14
#define GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_1_WIDTH                                                  	2
#define GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_1_MASK                                                   	(0x3 << GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_1_POS)
#define GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_1_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_1_POS)
#define GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_1_CLEAR                                                  	(~GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_1_MASK)

/* Field IE_2 definition */
#define GGC_REG_PAD_REG9_REG__IE_2_POS                                                              	16
#define GGC_REG_PAD_REG9_REG__IE_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG9_REG__IE_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG9_REG__IE_2_POS)
#define GGC_REG_PAD_REG9_REG__IE_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG9_REG__IE_2_POS)
#define GGC_REG_PAD_REG9_REG__IE_2_CLEAR                                                            	(~GGC_REG_PAD_REG9_REG__IE_2_MASK)

/* Field PIN1_2 definition */
#define GGC_REG_PAD_REG9_REG__PIN1_2_POS                                                            	17
#define GGC_REG_PAD_REG9_REG__PIN1_2_WIDTH                                                          	1
#define GGC_REG_PAD_REG9_REG__PIN1_2_MASK                                                           	(0x1 << GGC_REG_PAD_REG9_REG__PIN1_2_POS)
#define GGC_REG_PAD_REG9_REG__PIN1_2_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG9_REG__PIN1_2_POS)
#define GGC_REG_PAD_REG9_REG__PIN1_2_CLEAR                                                          	(~GGC_REG_PAD_REG9_REG__PIN1_2_MASK)

/* Field PIN2_2 definition */
#define GGC_REG_PAD_REG9_REG__PIN2_2_POS                                                            	18
#define GGC_REG_PAD_REG9_REG__PIN2_2_WIDTH                                                          	1
#define GGC_REG_PAD_REG9_REG__PIN2_2_MASK                                                           	(0x1 << GGC_REG_PAD_REG9_REG__PIN2_2_POS)
#define GGC_REG_PAD_REG9_REG__PIN2_2_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG9_REG__PIN2_2_POS)
#define GGC_REG_PAD_REG9_REG__PIN2_2_CLEAR                                                          	(~GGC_REG_PAD_REG9_REG__PIN2_2_MASK)

/* Field PD_2 definition */
#define GGC_REG_PAD_REG9_REG__PD_2_POS                                                              	19
#define GGC_REG_PAD_REG9_REG__PD_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG9_REG__PD_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG9_REG__PD_2_POS)
#define GGC_REG_PAD_REG9_REG__PD_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG9_REG__PD_2_POS)
#define GGC_REG_PAD_REG9_REG__PD_2_CLEAR                                                            	(~GGC_REG_PAD_REG9_REG__PD_2_MASK)

/* Field PU_2 definition */
#define GGC_REG_PAD_REG9_REG__PU_2_POS                                                              	20
#define GGC_REG_PAD_REG9_REG__PU_2_WIDTH                                                            	1
#define GGC_REG_PAD_REG9_REG__PU_2_MASK                                                             	(0x1 << GGC_REG_PAD_REG9_REG__PU_2_POS)
#define GGC_REG_PAD_REG9_REG__PU_2_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG9_REG__PU_2_POS)
#define GGC_REG_PAD_REG9_REG__PU_2_CLEAR                                                            	(~GGC_REG_PAD_REG9_REG__PU_2_MASK)

/* Field SMT_2 definition */
#define GGC_REG_PAD_REG9_REG__SMT_2_POS                                                             	21
#define GGC_REG_PAD_REG9_REG__SMT_2_WIDTH                                                           	1
#define GGC_REG_PAD_REG9_REG__SMT_2_MASK                                                            	(0x1 << GGC_REG_PAD_REG9_REG__SMT_2_POS)
#define GGC_REG_PAD_REG9_REG__SMT_2_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG9_REG__SMT_2_POS)
#define GGC_REG_PAD_REG9_REG__SMT_2_CLEAR                                                           	(~GGC_REG_PAD_REG9_REG__SMT_2_MASK)

/* Field PAD_CFG_RSVD_2 definition */
#define GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_2_POS                                                    	22
#define GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_2_WIDTH                                                  	2
#define GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_2_MASK                                                   	(0x3 << GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_2_POS)
#define GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_2_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_2_POS)
#define GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_2_CLEAR                                                  	(~GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_2_MASK)

/* Field IE_3 definition */
#define GGC_REG_PAD_REG9_REG__IE_3_POS                                                              	24
#define GGC_REG_PAD_REG9_REG__IE_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG9_REG__IE_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG9_REG__IE_3_POS)
#define GGC_REG_PAD_REG9_REG__IE_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG9_REG__IE_3_POS)
#define GGC_REG_PAD_REG9_REG__IE_3_CLEAR                                                            	(~GGC_REG_PAD_REG9_REG__IE_3_MASK)

/* Field PIN1_3 definition */
#define GGC_REG_PAD_REG9_REG__PIN1_3_POS                                                            	25
#define GGC_REG_PAD_REG9_REG__PIN1_3_WIDTH                                                          	1
#define GGC_REG_PAD_REG9_REG__PIN1_3_MASK                                                           	(0x1 << GGC_REG_PAD_REG9_REG__PIN1_3_POS)
#define GGC_REG_PAD_REG9_REG__PIN1_3_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG9_REG__PIN1_3_POS)
#define GGC_REG_PAD_REG9_REG__PIN1_3_CLEAR                                                          	(~GGC_REG_PAD_REG9_REG__PIN1_3_MASK)

/* Field PIN2_3 definition */
#define GGC_REG_PAD_REG9_REG__PIN2_3_POS                                                            	26
#define GGC_REG_PAD_REG9_REG__PIN2_3_WIDTH                                                          	1
#define GGC_REG_PAD_REG9_REG__PIN2_3_MASK                                                           	(0x1 << GGC_REG_PAD_REG9_REG__PIN2_3_POS)
#define GGC_REG_PAD_REG9_REG__PIN2_3_SET(x)                                                         	(((x) & 0x1) << GGC_REG_PAD_REG9_REG__PIN2_3_POS)
#define GGC_REG_PAD_REG9_REG__PIN2_3_CLEAR                                                          	(~GGC_REG_PAD_REG9_REG__PIN2_3_MASK)

/* Field PD_3 definition */
#define GGC_REG_PAD_REG9_REG__PD_3_POS                                                              	27
#define GGC_REG_PAD_REG9_REG__PD_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG9_REG__PD_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG9_REG__PD_3_POS)
#define GGC_REG_PAD_REG9_REG__PD_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG9_REG__PD_3_POS)
#define GGC_REG_PAD_REG9_REG__PD_3_CLEAR                                                            	(~GGC_REG_PAD_REG9_REG__PD_3_MASK)

/* Field PU_3 definition */
#define GGC_REG_PAD_REG9_REG__PU_3_POS                                                              	28
#define GGC_REG_PAD_REG9_REG__PU_3_WIDTH                                                            	1
#define GGC_REG_PAD_REG9_REG__PU_3_MASK                                                             	(0x1 << GGC_REG_PAD_REG9_REG__PU_3_POS)
#define GGC_REG_PAD_REG9_REG__PU_3_SET(x)                                                           	(((x) & 0x1) << GGC_REG_PAD_REG9_REG__PU_3_POS)
#define GGC_REG_PAD_REG9_REG__PU_3_CLEAR                                                            	(~GGC_REG_PAD_REG9_REG__PU_3_MASK)

/* Field SMT_3 definition */
#define GGC_REG_PAD_REG9_REG__SMT_3_POS                                                             	29
#define GGC_REG_PAD_REG9_REG__SMT_3_WIDTH                                                           	1
#define GGC_REG_PAD_REG9_REG__SMT_3_MASK                                                            	(0x1 << GGC_REG_PAD_REG9_REG__SMT_3_POS)
#define GGC_REG_PAD_REG9_REG__SMT_3_SET(x)                                                          	(((x) & 0x1) << GGC_REG_PAD_REG9_REG__SMT_3_POS)
#define GGC_REG_PAD_REG9_REG__SMT_3_CLEAR                                                           	(~GGC_REG_PAD_REG9_REG__SMT_3_MASK)

/* Field PAD_CFG_RSVD_3 definition */
#define GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_3_POS                                                    	30
#define GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_3_WIDTH                                                  	2
#define GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_3_MASK                                                   	(0x3 << GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_3_POS)
#define GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_3_SET(x)                                                 	(((x) & 0x3) << GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_3_POS)
#define GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_3_CLEAR                                                  	(~GGC_REG_PAD_REG9_REG__PAD_CFG_RSVD_3_MASK)

/* Register GGC_REG_SDIOD_OTP_BLANK_STATUS_REG */
#define GGC_REG_SDIOD_OTP_BLANK_STATUS_REG_OFFSET                                                   	0x00000800
#define GGC_REG_SDIOD_OTP_BLANK_STATUS_REG_SIZE                                                     	0x32

/* Field SDIOD_OTP_RSVD0 definition */
#define GGC_REG_SDIOD_OTP_BLANK_STATUS_REG__SDIOD_OTP_RSVD0_POS                                     	0
#define GGC_REG_SDIOD_OTP_BLANK_STATUS_REG__SDIOD_OTP_RSVD0_WIDTH                                   	8
#define GGC_REG_SDIOD_OTP_BLANK_STATUS_REG__SDIOD_OTP_RSVD0_MASK                                    	(0xff << GGC_REG_SDIOD_OTP_BLANK_STATUS_REG__SDIOD_OTP_RSVD0_POS)
#define GGC_REG_SDIOD_OTP_BLANK_STATUS_REG__SDIOD_OTP_RSVD0_SET(x)                                  	(((x) & 0xff) << GGC_REG_SDIOD_OTP_BLANK_STATUS_REG__SDIOD_OTP_RSVD0_POS)
#define GGC_REG_SDIOD_OTP_BLANK_STATUS_REG__SDIOD_OTP_RSVD0_CLEAR                                   	(~GGC_REG_SDIOD_OTP_BLANK_STATUS_REG__SDIOD_OTP_RSVD0_MASK)

/* Field SDIOD_OTP_NON_BLANK definition */
#define GGC_REG_SDIOD_OTP_BLANK_STATUS_REG__SDIOD_OTP_NON_BLANK_POS                                 	8
#define GGC_REG_SDIOD_OTP_BLANK_STATUS_REG__SDIOD_OTP_NON_BLANK_WIDTH                               	1
#define GGC_REG_SDIOD_OTP_BLANK_STATUS_REG__SDIOD_OTP_NON_BLANK_MASK                                	(0x1 << GGC_REG_SDIOD_OTP_BLANK_STATUS_REG__SDIOD_OTP_NON_BLANK_POS)
#define GGC_REG_SDIOD_OTP_BLANK_STATUS_REG__SDIOD_OTP_NON_BLANK_SET(x)                              	(((x) & 0x1) << GGC_REG_SDIOD_OTP_BLANK_STATUS_REG__SDIOD_OTP_NON_BLANK_POS)
#define GGC_REG_SDIOD_OTP_BLANK_STATUS_REG__SDIOD_OTP_NON_BLANK_CLEAR                               	(~GGC_REG_SDIOD_OTP_BLANK_STATUS_REG__SDIOD_OTP_NON_BLANK_MASK)

/* Register GGC_REG_SDIOD_CIS_OFFSET_REG */
#define GGC_REG_SDIOD_CIS_OFFSET_REG_OFFSET                                                         	0x00000804
#define GGC_REG_SDIOD_CIS_OFFSET_REG_SIZE                                                           	0x32

/* Field CIS_OFFSET definition */
#define GGC_REG_SDIOD_CIS_OFFSET_REG__CIS_OFFSET_POS                                                	0
#define GGC_REG_SDIOD_CIS_OFFSET_REG__CIS_OFFSET_WIDTH                                              	12
#define GGC_REG_SDIOD_CIS_OFFSET_REG__CIS_OFFSET_MASK                                               	(0xfff << GGC_REG_SDIOD_CIS_OFFSET_REG__CIS_OFFSET_POS)
#define GGC_REG_SDIOD_CIS_OFFSET_REG__CIS_OFFSET_SET(x)                                             	(((x) & 0xfff) << GGC_REG_SDIOD_CIS_OFFSET_REG__CIS_OFFSET_POS)
#define GGC_REG_SDIOD_CIS_OFFSET_REG__CIS_OFFSET_CLEAR                                              	(~GGC_REG_SDIOD_CIS_OFFSET_REG__CIS_OFFSET_MASK)

/* Field OTP_SIZE definition */
#define GGC_REG_SDIOD_CIS_OFFSET_REG__OTP_SIZE_POS                                                  	12
#define GGC_REG_SDIOD_CIS_OFFSET_REG__OTP_SIZE_WIDTH                                                	4
#define GGC_REG_SDIOD_CIS_OFFSET_REG__OTP_SIZE_MASK                                                 	(0xf << GGC_REG_SDIOD_CIS_OFFSET_REG__OTP_SIZE_POS)
#define GGC_REG_SDIOD_CIS_OFFSET_REG__OTP_SIZE_SET(x)                                               	(((x) & 0xf) << GGC_REG_SDIOD_CIS_OFFSET_REG__OTP_SIZE_POS)
#define GGC_REG_SDIOD_CIS_OFFSET_REG__OTP_SIZE_CLEAR                                                	(~GGC_REG_SDIOD_CIS_OFFSET_REG__OTP_SIZE_MASK)

/* Field SDIOD_CIS_RSVD definition */
#define GGC_REG_SDIOD_CIS_OFFSET_REG__SDIOD_CIS_RSVD_POS                                            	16
#define GGC_REG_SDIOD_CIS_OFFSET_REG__SDIOD_CIS_RSVD_WIDTH                                          	15
#define GGC_REG_SDIOD_CIS_OFFSET_REG__SDIOD_CIS_RSVD_MASK                                           	(0x7fff << GGC_REG_SDIOD_CIS_OFFSET_REG__SDIOD_CIS_RSVD_POS)
#define GGC_REG_SDIOD_CIS_OFFSET_REG__SDIOD_CIS_RSVD_SET(x)                                         	(((x) & 0x7fff) << GGC_REG_SDIOD_CIS_OFFSET_REG__SDIOD_CIS_RSVD_POS)
#define GGC_REG_SDIOD_CIS_OFFSET_REG__SDIOD_CIS_RSVD_CLEAR                                          	(~GGC_REG_SDIOD_CIS_OFFSET_REG__SDIOD_CIS_RSVD_MASK)

/* Field CIS_FORMAT definition */
#define GGC_REG_SDIOD_CIS_OFFSET_REG__CIS_FORMAT_POS                                                	31
#define GGC_REG_SDIOD_CIS_OFFSET_REG__CIS_FORMAT_WIDTH                                              	1
#define GGC_REG_SDIOD_CIS_OFFSET_REG__CIS_FORMAT_MASK                                               	(0x1 << GGC_REG_SDIOD_CIS_OFFSET_REG__CIS_FORMAT_POS)
#define GGC_REG_SDIOD_CIS_OFFSET_REG__CIS_FORMAT_SET(x)                                             	(((x) & 0x1) << GGC_REG_SDIOD_CIS_OFFSET_REG__CIS_FORMAT_POS)
#define GGC_REG_SDIOD_CIS_OFFSET_REG__CIS_FORMAT_CLEAR                                              	(~GGC_REG_SDIOD_CIS_OFFSET_REG__CIS_FORMAT_MASK)

/* Register GGC_REG_MCU_XTAL_CTL_0 */
#define GGC_REG_MCU_XTAL_CTL_0_OFFSET                                                               	0x00000F00
#define GGC_REG_MCU_XTAL_CTL_0_SIZE                                                                 	0x32

/* Field MCU_XTAL_REG_0 definition */
#define GGC_REG_MCU_XTAL_CTL_0__MCU_XTAL_REG_0_POS                                                  	0
#define GGC_REG_MCU_XTAL_CTL_0__MCU_XTAL_REG_0_WIDTH                                                	32
#define GGC_REG_MCU_XTAL_CTL_0__MCU_XTAL_REG_0_MASK                                                 	(0xffffffff << GGC_REG_MCU_XTAL_CTL_0__MCU_XTAL_REG_0_POS)
#define GGC_REG_MCU_XTAL_CTL_0__MCU_XTAL_REG_0_SET(x)                                               	(((x) & 0xffffffff) << GGC_REG_MCU_XTAL_CTL_0__MCU_XTAL_REG_0_POS)
#define GGC_REG_MCU_XTAL_CTL_0__MCU_XTAL_REG_0_CLEAR                                                	(~GGC_REG_MCU_XTAL_CTL_0__MCU_XTAL_REG_0_MASK)

/* Register GGC_REG_MCU_XTAL_CTL_1 */
#define GGC_REG_MCU_XTAL_CTL_1_OFFSET                                                               	0x00000F04
#define GGC_REG_MCU_XTAL_CTL_1_SIZE                                                                 	0x32

/* Field MCU_XTAL_REG_1 definition */
#define GGC_REG_MCU_XTAL_CTL_1__MCU_XTAL_REG_1_POS                                                  	0
#define GGC_REG_MCU_XTAL_CTL_1__MCU_XTAL_REG_1_WIDTH                                                	31
#define GGC_REG_MCU_XTAL_CTL_1__MCU_XTAL_REG_1_MASK                                                 	(0x7fffffff << GGC_REG_MCU_XTAL_CTL_1__MCU_XTAL_REG_1_POS)
#define GGC_REG_MCU_XTAL_CTL_1__MCU_XTAL_REG_1_SET(x)                                               	(((x) & 0x7fffffff) << GGC_REG_MCU_XTAL_CTL_1__MCU_XTAL_REG_1_POS)
#define GGC_REG_MCU_XTAL_CTL_1__MCU_XTAL_REG_1_CLEAR                                                	(~GGC_REG_MCU_XTAL_CTL_1__MCU_XTAL_REG_1_MASK)

/* Register GGC_REG_MCU_XTAL_CTL_2 */
#define GGC_REG_MCU_XTAL_CTL_2_OFFSET                                                               	0x00000F08
#define GGC_REG_MCU_XTAL_CTL_2_SIZE                                                                 	0x32

/* Field MCU_XTAL_REG_2 definition */
#define GGC_REG_MCU_XTAL_CTL_2__MCU_XTAL_REG_2_POS                                                  	0
#define GGC_REG_MCU_XTAL_CTL_2__MCU_XTAL_REG_2_WIDTH                                                	32
#define GGC_REG_MCU_XTAL_CTL_2__MCU_XTAL_REG_2_MASK                                                 	(0xffffffff << GGC_REG_MCU_XTAL_CTL_2__MCU_XTAL_REG_2_POS)
#define GGC_REG_MCU_XTAL_CTL_2__MCU_XTAL_REG_2_SET(x)                                               	(((x) & 0xffffffff) << GGC_REG_MCU_XTAL_CTL_2__MCU_XTAL_REG_2_POS)
#define GGC_REG_MCU_XTAL_CTL_2__MCU_XTAL_REG_2_CLEAR                                                	(~GGC_REG_MCU_XTAL_CTL_2__MCU_XTAL_REG_2_MASK)

/* Register GGC_REG_MCU_XTAL_CTL_3 */
#define GGC_REG_MCU_XTAL_CTL_3_OFFSET                                                               	0x00000F0C
#define GGC_REG_MCU_XTAL_CTL_3_SIZE                                                                 	0x32

/* Field MCU_XTAL_REG_3 definition */
#define GGC_REG_MCU_XTAL_CTL_3__MCU_XTAL_REG_3_POS                                                  	0
#define GGC_REG_MCU_XTAL_CTL_3__MCU_XTAL_REG_3_WIDTH                                                	25
#define GGC_REG_MCU_XTAL_CTL_3__MCU_XTAL_REG_3_MASK                                                 	(0x1ffffff << GGC_REG_MCU_XTAL_CTL_3__MCU_XTAL_REG_3_POS)
#define GGC_REG_MCU_XTAL_CTL_3__MCU_XTAL_REG_3_SET(x)                                               	(((x) & 0x1ffffff) << GGC_REG_MCU_XTAL_CTL_3__MCU_XTAL_REG_3_POS)
#define GGC_REG_MCU_XTAL_CTL_3__MCU_XTAL_REG_3_CLEAR                                                	(~GGC_REG_MCU_XTAL_CTL_3__MCU_XTAL_REG_3_MASK)

/* Register GGC_REG_MCU_XTAL_CTL_4 */
#define GGC_REG_MCU_XTAL_CTL_4_OFFSET                                                               	0x00000F10
#define GGC_REG_MCU_XTAL_CTL_4_SIZE                                                                 	0x32

/* Field MCU_XTAL_REG_4 definition */
#define GGC_REG_MCU_XTAL_CTL_4__MCU_XTAL_REG_4_POS                                                  	0
#define GGC_REG_MCU_XTAL_CTL_4__MCU_XTAL_REG_4_WIDTH                                                	31
#define GGC_REG_MCU_XTAL_CTL_4__MCU_XTAL_REG_4_MASK                                                 	(0x7fffffff << GGC_REG_MCU_XTAL_CTL_4__MCU_XTAL_REG_4_POS)
#define GGC_REG_MCU_XTAL_CTL_4__MCU_XTAL_REG_4_SET(x)                                               	(((x) & 0x7fffffff) << GGC_REG_MCU_XTAL_CTL_4__MCU_XTAL_REG_4_POS)
#define GGC_REG_MCU_XTAL_CTL_4__MCU_XTAL_REG_4_CLEAR                                                	(~GGC_REG_MCU_XTAL_CTL_4__MCU_XTAL_REG_4_MASK)

/* Register GGC_REG_MCU_XTAL_CTL_5 */
#define GGC_REG_MCU_XTAL_CTL_5_OFFSET                                                               	0x00000F14
#define GGC_REG_MCU_XTAL_CTL_5_SIZE                                                                 	0x32

/* Field MCU_XTAL_REG_5 definition */
#define GGC_REG_MCU_XTAL_CTL_5__MCU_XTAL_REG_5_POS                                                  	0
#define GGC_REG_MCU_XTAL_CTL_5__MCU_XTAL_REG_5_WIDTH                                                	20
#define GGC_REG_MCU_XTAL_CTL_5__MCU_XTAL_REG_5_MASK                                                 	(0xfffff << GGC_REG_MCU_XTAL_CTL_5__MCU_XTAL_REG_5_POS)
#define GGC_REG_MCU_XTAL_CTL_5__MCU_XTAL_REG_5_SET(x)                                               	(((x) & 0xfffff) << GGC_REG_MCU_XTAL_CTL_5__MCU_XTAL_REG_5_POS)
#define GGC_REG_MCU_XTAL_CTL_5__MCU_XTAL_REG_5_CLEAR                                                	(~GGC_REG_MCU_XTAL_CTL_5__MCU_XTAL_REG_5_MASK)

/* Register GGC_REG_MCU_BBPLL_CTL_0 */
#define GGC_REG_MCU_BBPLL_CTL_0_OFFSET                                                              	0x00000F18
#define GGC_REG_MCU_BBPLL_CTL_0_SIZE                                                                	0x32

/* Field MCU_BBPLL_REG_0 definition */
#define GGC_REG_MCU_BBPLL_CTL_0__MCU_BBPLL_REG_0_POS                                                	0
#define GGC_REG_MCU_BBPLL_CTL_0__MCU_BBPLL_REG_0_WIDTH                                              	5
#define GGC_REG_MCU_BBPLL_CTL_0__MCU_BBPLL_REG_0_MASK                                               	(0x1f << GGC_REG_MCU_BBPLL_CTL_0__MCU_BBPLL_REG_0_POS)
#define GGC_REG_MCU_BBPLL_CTL_0__MCU_BBPLL_REG_0_SET(x)                                             	(((x) & 0x1f) << GGC_REG_MCU_BBPLL_CTL_0__MCU_BBPLL_REG_0_POS)
#define GGC_REG_MCU_BBPLL_CTL_0__MCU_BBPLL_REG_0_CLEAR                                              	(~GGC_REG_MCU_BBPLL_CTL_0__MCU_BBPLL_REG_0_MASK)

/* Register GGC_REG_MCU_BBPLL_CTL_1 */
#define GGC_REG_MCU_BBPLL_CTL_1_OFFSET                                                              	0x00000F1C
#define GGC_REG_MCU_BBPLL_CTL_1_SIZE                                                                	0x32

/* Field MCU_BBPLL_REG_1 definition */
#define GGC_REG_MCU_BBPLL_CTL_1__MCU_BBPLL_REG_1_POS                                                	0
#define GGC_REG_MCU_BBPLL_CTL_1__MCU_BBPLL_REG_1_WIDTH                                              	32
#define GGC_REG_MCU_BBPLL_CTL_1__MCU_BBPLL_REG_1_MASK                                               	(0xffffffff << GGC_REG_MCU_BBPLL_CTL_1__MCU_BBPLL_REG_1_POS)
#define GGC_REG_MCU_BBPLL_CTL_1__MCU_BBPLL_REG_1_SET(x)                                             	(((x) & 0xffffffff) << GGC_REG_MCU_BBPLL_CTL_1__MCU_BBPLL_REG_1_POS)
#define GGC_REG_MCU_BBPLL_CTL_1__MCU_BBPLL_REG_1_CLEAR                                              	(~GGC_REG_MCU_BBPLL_CTL_1__MCU_BBPLL_REG_1_MASK)

/* Register GGC_REG_MCU_BBPLL_CTL_2 */
#define GGC_REG_MCU_BBPLL_CTL_2_OFFSET                                                              	0x00000F20
#define GGC_REG_MCU_BBPLL_CTL_2_SIZE                                                                	0x32

/* Field MCU_BBPLL_REG_2 definition */
#define GGC_REG_MCU_BBPLL_CTL_2__MCU_BBPLL_REG_2_POS                                                	0
#define GGC_REG_MCU_BBPLL_CTL_2__MCU_BBPLL_REG_2_WIDTH                                              	30
#define GGC_REG_MCU_BBPLL_CTL_2__MCU_BBPLL_REG_2_MASK                                               	(0x3fffffff << GGC_REG_MCU_BBPLL_CTL_2__MCU_BBPLL_REG_2_POS)
#define GGC_REG_MCU_BBPLL_CTL_2__MCU_BBPLL_REG_2_SET(x)                                             	(((x) & 0x3fffffff) << GGC_REG_MCU_BBPLL_CTL_2__MCU_BBPLL_REG_2_POS)
#define GGC_REG_MCU_BBPLL_CTL_2__MCU_BBPLL_REG_2_CLEAR                                              	(~GGC_REG_MCU_BBPLL_CTL_2__MCU_BBPLL_REG_2_MASK)

/* Register GGC_REG_MCU_BBPLL_CTL_3 */
#define GGC_REG_MCU_BBPLL_CTL_3_OFFSET                                                              	0x00000F24
#define GGC_REG_MCU_BBPLL_CTL_3_SIZE                                                                	0x32

/* Field MCU_BBPLL_REG_3 definition */
#define GGC_REG_MCU_BBPLL_CTL_3__MCU_BBPLL_REG_3_POS                                                	0
#define GGC_REG_MCU_BBPLL_CTL_3__MCU_BBPLL_REG_3_WIDTH                                              	31
#define GGC_REG_MCU_BBPLL_CTL_3__MCU_BBPLL_REG_3_MASK                                               	(0x7fffffff << GGC_REG_MCU_BBPLL_CTL_3__MCU_BBPLL_REG_3_POS)
#define GGC_REG_MCU_BBPLL_CTL_3__MCU_BBPLL_REG_3_SET(x)                                             	(((x) & 0x7fffffff) << GGC_REG_MCU_BBPLL_CTL_3__MCU_BBPLL_REG_3_POS)
#define GGC_REG_MCU_BBPLL_CTL_3__MCU_BBPLL_REG_3_CLEAR                                              	(~GGC_REG_MCU_BBPLL_CTL_3__MCU_BBPLL_REG_3_MASK)

/* Register GGC_REG_MCU_BBPLL_CTL_4 */
#define GGC_REG_MCU_BBPLL_CTL_4_OFFSET                                                              	0x00000F28
#define GGC_REG_MCU_BBPLL_CTL_4_SIZE                                                                	0x32

/* Field MCU_BBPLL_REG_4 definition */
#define GGC_REG_MCU_BBPLL_CTL_4__MCU_BBPLL_REG_4_POS                                                	0
#define GGC_REG_MCU_BBPLL_CTL_4__MCU_BBPLL_REG_4_WIDTH                                              	32
#define GGC_REG_MCU_BBPLL_CTL_4__MCU_BBPLL_REG_4_MASK                                               	(0xffffffff << GGC_REG_MCU_BBPLL_CTL_4__MCU_BBPLL_REG_4_POS)
#define GGC_REG_MCU_BBPLL_CTL_4__MCU_BBPLL_REG_4_SET(x)                                             	(((x) & 0xffffffff) << GGC_REG_MCU_BBPLL_CTL_4__MCU_BBPLL_REG_4_POS)
#define GGC_REG_MCU_BBPLL_CTL_4__MCU_BBPLL_REG_4_CLEAR                                              	(~GGC_REG_MCU_BBPLL_CTL_4__MCU_BBPLL_REG_4_MASK)

/* Register GGC_REG_MCU_BBPLL_CTL_5 */
#define GGC_REG_MCU_BBPLL_CTL_5_OFFSET                                                              	0x00000F2C
#define GGC_REG_MCU_BBPLL_CTL_5_SIZE                                                                	0x32

/* Field MCU_BBPLL_REG_5 definition */
#define GGC_REG_MCU_BBPLL_CTL_5__MCU_BBPLL_REG_5_POS                                                	0
#define GGC_REG_MCU_BBPLL_CTL_5__MCU_BBPLL_REG_5_WIDTH                                              	32
#define GGC_REG_MCU_BBPLL_CTL_5__MCU_BBPLL_REG_5_MASK                                               	(0xffffffff << GGC_REG_MCU_BBPLL_CTL_5__MCU_BBPLL_REG_5_POS)
#define GGC_REG_MCU_BBPLL_CTL_5__MCU_BBPLL_REG_5_SET(x)                                             	(((x) & 0xffffffff) << GGC_REG_MCU_BBPLL_CTL_5__MCU_BBPLL_REG_5_POS)
#define GGC_REG_MCU_BBPLL_CTL_5__MCU_BBPLL_REG_5_CLEAR                                              	(~GGC_REG_MCU_BBPLL_CTL_5__MCU_BBPLL_REG_5_MASK)

/* Register GGC_REG_MCU_BBPLL_CTL_6 */
#define GGC_REG_MCU_BBPLL_CTL_6_OFFSET                                                              	0x00000F30
#define GGC_REG_MCU_BBPLL_CTL_6_SIZE                                                                	0x32

/* Field MCU_BBPLL_REG_6 definition */
#define GGC_REG_MCU_BBPLL_CTL_6__MCU_BBPLL_REG_6_POS                                                	0
#define GGC_REG_MCU_BBPLL_CTL_6__MCU_BBPLL_REG_6_WIDTH                                              	30
#define GGC_REG_MCU_BBPLL_CTL_6__MCU_BBPLL_REG_6_MASK                                               	(0x3fffffff << GGC_REG_MCU_BBPLL_CTL_6__MCU_BBPLL_REG_6_POS)
#define GGC_REG_MCU_BBPLL_CTL_6__MCU_BBPLL_REG_6_SET(x)                                             	(((x) & 0x3fffffff) << GGC_REG_MCU_BBPLL_CTL_6__MCU_BBPLL_REG_6_POS)
#define GGC_REG_MCU_BBPLL_CTL_6__MCU_BBPLL_REG_6_CLEAR                                              	(~GGC_REG_MCU_BBPLL_CTL_6__MCU_BBPLL_REG_6_MASK)

/* Register GGC_REG_MCU_BBPLL_CTL_7 */
#define GGC_REG_MCU_BBPLL_CTL_7_OFFSET                                                              	0x00000F34
#define GGC_REG_MCU_BBPLL_CTL_7_SIZE                                                                	0x32

/* Field MCU_BBPLL_REG_7 definition */
#define GGC_REG_MCU_BBPLL_CTL_7__MCU_BBPLL_REG_7_POS                                                	0
#define GGC_REG_MCU_BBPLL_CTL_7__MCU_BBPLL_REG_7_WIDTH                                              	30
#define GGC_REG_MCU_BBPLL_CTL_7__MCU_BBPLL_REG_7_MASK                                               	(0x3fffffff << GGC_REG_MCU_BBPLL_CTL_7__MCU_BBPLL_REG_7_POS)
#define GGC_REG_MCU_BBPLL_CTL_7__MCU_BBPLL_REG_7_SET(x)                                             	(((x) & 0x3fffffff) << GGC_REG_MCU_BBPLL_CTL_7__MCU_BBPLL_REG_7_POS)
#define GGC_REG_MCU_BBPLL_CTL_7__MCU_BBPLL_REG_7_CLEAR                                              	(~GGC_REG_MCU_BBPLL_CTL_7__MCU_BBPLL_REG_7_MASK)

/* Register GGC_REG_MCU_BBPLL_CTL_8 */
#define GGC_REG_MCU_BBPLL_CTL_8_OFFSET                                                              	0x00000F38
#define GGC_REG_MCU_BBPLL_CTL_8_SIZE                                                                	0x32

/* Field MCU_BBPLL_REG_8 definition */
#define GGC_REG_MCU_BBPLL_CTL_8__MCU_BBPLL_REG_8_POS                                                	0
#define GGC_REG_MCU_BBPLL_CTL_8__MCU_BBPLL_REG_8_WIDTH                                              	24
#define GGC_REG_MCU_BBPLL_CTL_8__MCU_BBPLL_REG_8_MASK                                               	(0xffffff << GGC_REG_MCU_BBPLL_CTL_8__MCU_BBPLL_REG_8_POS)
#define GGC_REG_MCU_BBPLL_CTL_8__MCU_BBPLL_REG_8_SET(x)                                             	(((x) & 0xffffff) << GGC_REG_MCU_BBPLL_CTL_8__MCU_BBPLL_REG_8_POS)
#define GGC_REG_MCU_BBPLL_CTL_8__MCU_BBPLL_REG_8_CLEAR                                              	(~GGC_REG_MCU_BBPLL_CTL_8__MCU_BBPLL_REG_8_MASK)

/* Register GGC_REG_MCU_PMU_CTL_0 */
#define GGC_REG_MCU_PMU_CTL_0_OFFSET                                                                	0x00000F3C
#define GGC_REG_MCU_PMU_CTL_0_SIZE                                                                  	0x32

/* Field MCU_PMU_REG_0 definition */
#define GGC_REG_MCU_PMU_CTL_0__MCU_PMU_REG_0_POS                                                    	0
#define GGC_REG_MCU_PMU_CTL_0__MCU_PMU_REG_0_WIDTH                                                  	24
#define GGC_REG_MCU_PMU_CTL_0__MCU_PMU_REG_0_MASK                                                   	(0xffffff << GGC_REG_MCU_PMU_CTL_0__MCU_PMU_REG_0_POS)
#define GGC_REG_MCU_PMU_CTL_0__MCU_PMU_REG_0_SET(x)                                                 	(((x) & 0xffffff) << GGC_REG_MCU_PMU_CTL_0__MCU_PMU_REG_0_POS)
#define GGC_REG_MCU_PMU_CTL_0__MCU_PMU_REG_0_CLEAR                                                  	(~GGC_REG_MCU_PMU_CTL_0__MCU_PMU_REG_0_MASK)

/* Register GGC_REG_MCU_RCOSC_CTL_0 */
#define GGC_REG_MCU_RCOSC_CTL_0_OFFSET                                                              	0x00000F40
#define GGC_REG_MCU_RCOSC_CTL_0_SIZE                                                                	0x32

/* Field MCU_RCOSC_REG_0 definition */
#define GGC_REG_MCU_RCOSC_CTL_0__MCU_RCOSC_REG_0_POS                                                	0
#define GGC_REG_MCU_RCOSC_CTL_0__MCU_RCOSC_REG_0_WIDTH                                              	31
#define GGC_REG_MCU_RCOSC_CTL_0__MCU_RCOSC_REG_0_MASK                                               	(0x7fffffff << GGC_REG_MCU_RCOSC_CTL_0__MCU_RCOSC_REG_0_POS)
#define GGC_REG_MCU_RCOSC_CTL_0__MCU_RCOSC_REG_0_SET(x)                                             	(((x) & 0x7fffffff) << GGC_REG_MCU_RCOSC_CTL_0__MCU_RCOSC_REG_0_POS)
#define GGC_REG_MCU_RCOSC_CTL_0__MCU_RCOSC_REG_0_CLEAR                                              	(~GGC_REG_MCU_RCOSC_CTL_0__MCU_RCOSC_REG_0_MASK)

/* Register GGC_REG_MCU_RCOSC_CTL_1 */
#define GGC_REG_MCU_RCOSC_CTL_1_OFFSET                                                              	0x00000F44
#define GGC_REG_MCU_RCOSC_CTL_1_SIZE                                                                	0x32

/* Field MCU_RCOSC_REG_1 definition */
#define GGC_REG_MCU_RCOSC_CTL_1__MCU_RCOSC_REG_1_POS                                                	0
#define GGC_REG_MCU_RCOSC_CTL_1__MCU_RCOSC_REG_1_WIDTH                                              	32
#define GGC_REG_MCU_RCOSC_CTL_1__MCU_RCOSC_REG_1_MASK                                               	(0xffffffff << GGC_REG_MCU_RCOSC_CTL_1__MCU_RCOSC_REG_1_POS)
#define GGC_REG_MCU_RCOSC_CTL_1__MCU_RCOSC_REG_1_SET(x)                                             	(((x) & 0xffffffff) << GGC_REG_MCU_RCOSC_CTL_1__MCU_RCOSC_REG_1_POS)
#define GGC_REG_MCU_RCOSC_CTL_1__MCU_RCOSC_REG_1_CLEAR                                              	(~GGC_REG_MCU_RCOSC_CTL_1__MCU_RCOSC_REG_1_MASK)

/* Register GGC_REG_MCU_RCOSC_CTL_2 */
#define GGC_REG_MCU_RCOSC_CTL_2_OFFSET                                                              	0x00000F48
#define GGC_REG_MCU_RCOSC_CTL_2_SIZE                                                                	0x32

/* Field MCU_RCOSC_REG_2 definition */
#define GGC_REG_MCU_RCOSC_CTL_2__MCU_RCOSC_REG_2_POS                                                	0
#define GGC_REG_MCU_RCOSC_CTL_2__MCU_RCOSC_REG_2_WIDTH                                              	19
#define GGC_REG_MCU_RCOSC_CTL_2__MCU_RCOSC_REG_2_MASK                                               	(0x7ffff << GGC_REG_MCU_RCOSC_CTL_2__MCU_RCOSC_REG_2_POS)
#define GGC_REG_MCU_RCOSC_CTL_2__MCU_RCOSC_REG_2_SET(x)                                             	(((x) & 0x7ffff) << GGC_REG_MCU_RCOSC_CTL_2__MCU_RCOSC_REG_2_POS)
#define GGC_REG_MCU_RCOSC_CTL_2__MCU_RCOSC_REG_2_CLEAR                                              	(~GGC_REG_MCU_RCOSC_CTL_2__MCU_RCOSC_REG_2_MASK)

/* Register GGC_REG_MCU_BG_CTL_0 */
#define GGC_REG_MCU_BG_CTL_0_OFFSET                                                                 	0x00000F4C
#define GGC_REG_MCU_BG_CTL_0_SIZE                                                                   	0x32

/* Field MCU_BG_REG_0 definition */
#define GGC_REG_MCU_BG_CTL_0__MCU_BG_REG_0_POS                                                      	0
#define GGC_REG_MCU_BG_CTL_0__MCU_BG_REG_0_WIDTH                                                    	32
#define GGC_REG_MCU_BG_CTL_0__MCU_BG_REG_0_MASK                                                     	(0xffffffff << GGC_REG_MCU_BG_CTL_0__MCU_BG_REG_0_POS)
#define GGC_REG_MCU_BG_CTL_0__MCU_BG_REG_0_SET(x)                                                   	(((x) & 0xffffffff) << GGC_REG_MCU_BG_CTL_0__MCU_BG_REG_0_POS)
#define GGC_REG_MCU_BG_CTL_0__MCU_BG_REG_0_CLEAR                                                    	(~GGC_REG_MCU_BG_CTL_0__MCU_BG_REG_0_MASK)

/* Register GGC_REG_MCU_BG_CTL_1 */
#define GGC_REG_MCU_BG_CTL_1_OFFSET                                                                 	0x00000F50
#define GGC_REG_MCU_BG_CTL_1_SIZE                                                                   	0x32

/* Field MCU_BG_REG_1 definition */
#define GGC_REG_MCU_BG_CTL_1__MCU_BG_REG_1_POS                                                      	0
#define GGC_REG_MCU_BG_CTL_1__MCU_BG_REG_1_WIDTH                                                    	32
#define GGC_REG_MCU_BG_CTL_1__MCU_BG_REG_1_MASK                                                     	(0xffffffff << GGC_REG_MCU_BG_CTL_1__MCU_BG_REG_1_POS)
#define GGC_REG_MCU_BG_CTL_1__MCU_BG_REG_1_SET(x)                                                   	(((x) & 0xffffffff) << GGC_REG_MCU_BG_CTL_1__MCU_BG_REG_1_POS)
#define GGC_REG_MCU_BG_CTL_1__MCU_BG_REG_1_CLEAR                                                    	(~GGC_REG_MCU_BG_CTL_1__MCU_BG_REG_1_MASK)

/* Register GGC_REG_MCU_BG_CTL_2 */
#define GGC_REG_MCU_BG_CTL_2_OFFSET                                                                 	0x00000F54
#define GGC_REG_MCU_BG_CTL_2_SIZE                                                                   	0x32

/* Field MCU_BG_REG_2 definition */
#define GGC_REG_MCU_BG_CTL_2__MCU_BG_REG_2_POS                                                      	0
#define GGC_REG_MCU_BG_CTL_2__MCU_BG_REG_2_WIDTH                                                    	32
#define GGC_REG_MCU_BG_CTL_2__MCU_BG_REG_2_MASK                                                     	(0xffffffff << GGC_REG_MCU_BG_CTL_2__MCU_BG_REG_2_POS)
#define GGC_REG_MCU_BG_CTL_2__MCU_BG_REG_2_SET(x)                                                   	(((x) & 0xffffffff) << GGC_REG_MCU_BG_CTL_2__MCU_BG_REG_2_POS)
#define GGC_REG_MCU_BG_CTL_2__MCU_BG_REG_2_CLEAR                                                    	(~GGC_REG_MCU_BG_CTL_2__MCU_BG_REG_2_MASK)

/* Register GGC_REG_MCU_BG_CTL_3 */
#define GGC_REG_MCU_BG_CTL_3_OFFSET                                                                 	0x00000F58
#define GGC_REG_MCU_BG_CTL_3_SIZE                                                                   	0x32

/* Field MCU_BG_REG_3 definition */
#define GGC_REG_MCU_BG_CTL_3__MCU_BG_REG_3_POS                                                      	0
#define GGC_REG_MCU_BG_CTL_3__MCU_BG_REG_3_WIDTH                                                    	32
#define GGC_REG_MCU_BG_CTL_3__MCU_BG_REG_3_MASK                                                     	(0xffffffff << GGC_REG_MCU_BG_CTL_3__MCU_BG_REG_3_POS)
#define GGC_REG_MCU_BG_CTL_3__MCU_BG_REG_3_SET(x)                                                   	(((x) & 0xffffffff) << GGC_REG_MCU_BG_CTL_3__MCU_BG_REG_3_POS)
#define GGC_REG_MCU_BG_CTL_3__MCU_BG_REG_3_CLEAR                                                    	(~GGC_REG_MCU_BG_CTL_3__MCU_BG_REG_3_MASK)

/* Register GGC_REG_MCU_BG_CTL_4 */
#define GGC_REG_MCU_BG_CTL_4_OFFSET                                                                 	0x00000F5C
#define GGC_REG_MCU_BG_CTL_4_SIZE                                                                   	0x32

/* Field MCU_BG_REG_4 definition */
#define GGC_REG_MCU_BG_CTL_4__MCU_BG_REG_4_POS                                                      	0
#define GGC_REG_MCU_BG_CTL_4__MCU_BG_REG_4_WIDTH                                                    	32
#define GGC_REG_MCU_BG_CTL_4__MCU_BG_REG_4_MASK                                                     	(0xffffffff << GGC_REG_MCU_BG_CTL_4__MCU_BG_REG_4_POS)
#define GGC_REG_MCU_BG_CTL_4__MCU_BG_REG_4_SET(x)                                                   	(((x) & 0xffffffff) << GGC_REG_MCU_BG_CTL_4__MCU_BG_REG_4_POS)
#define GGC_REG_MCU_BG_CTL_4__MCU_BG_REG_4_CLEAR                                                    	(~GGC_REG_MCU_BG_CTL_4__MCU_BG_REG_4_MASK)

/* Register GGC_REG_MCU_BG_CTL_5 */
#define GGC_REG_MCU_BG_CTL_5_OFFSET                                                                 	0x00000F60
#define GGC_REG_MCU_BG_CTL_5_SIZE                                                                   	0x32

/* Field MCU_BG_REG_5 definition */
#define GGC_REG_MCU_BG_CTL_5__MCU_BG_REG_5_POS                                                      	0
#define GGC_REG_MCU_BG_CTL_5__MCU_BG_REG_5_WIDTH                                                    	32
#define GGC_REG_MCU_BG_CTL_5__MCU_BG_REG_5_MASK                                                     	(0xffffffff << GGC_REG_MCU_BG_CTL_5__MCU_BG_REG_5_POS)
#define GGC_REG_MCU_BG_CTL_5__MCU_BG_REG_5_SET(x)                                                   	(((x) & 0xffffffff) << GGC_REG_MCU_BG_CTL_5__MCU_BG_REG_5_POS)
#define GGC_REG_MCU_BG_CTL_5__MCU_BG_REG_5_CLEAR                                                    	(~GGC_REG_MCU_BG_CTL_5__MCU_BG_REG_5_MASK)

/* Register GGC_REG_MCU_BG_CTL_6 */
#define GGC_REG_MCU_BG_CTL_6_OFFSET                                                                 	0x00000F64
#define GGC_REG_MCU_BG_CTL_6_SIZE                                                                   	0x32

/* Field MCU_BG_REG_6 definition */
#define GGC_REG_MCU_BG_CTL_6__MCU_BG_REG_6_POS                                                      	0
#define GGC_REG_MCU_BG_CTL_6__MCU_BG_REG_6_WIDTH                                                    	23
#define GGC_REG_MCU_BG_CTL_6__MCU_BG_REG_6_MASK                                                     	(0x7fffff << GGC_REG_MCU_BG_CTL_6__MCU_BG_REG_6_POS)
#define GGC_REG_MCU_BG_CTL_6__MCU_BG_REG_6_SET(x)                                                   	(((x) & 0x7fffff) << GGC_REG_MCU_BG_CTL_6__MCU_BG_REG_6_POS)
#define GGC_REG_MCU_BG_CTL_6__MCU_BG_REG_6_CLEAR                                                    	(~GGC_REG_MCU_BG_CTL_6__MCU_BG_REG_6_MASK)

/* Register GGC_REG_MCU_RCOSC_CTL_3 */
#define GGC_REG_MCU_RCOSC_CTL_3_OFFSET                                                              	0x00000F68
#define GGC_REG_MCU_RCOSC_CTL_3_SIZE                                                                	0x32

/* Field MCU_RCOSC_REG_3 definition */
#define GGC_REG_MCU_RCOSC_CTL_3__MCU_RCOSC_REG_3_POS                                                	0
#define GGC_REG_MCU_RCOSC_CTL_3__MCU_RCOSC_REG_3_WIDTH                                              	17
#define GGC_REG_MCU_RCOSC_CTL_3__MCU_RCOSC_REG_3_MASK                                               	(0x1ffff << GGC_REG_MCU_RCOSC_CTL_3__MCU_RCOSC_REG_3_POS)
#define GGC_REG_MCU_RCOSC_CTL_3__MCU_RCOSC_REG_3_SET(x)                                             	(((x) & 0x1ffff) << GGC_REG_MCU_RCOSC_CTL_3__MCU_RCOSC_REG_3_POS)
#define GGC_REG_MCU_RCOSC_CTL_3__MCU_RCOSC_REG_3_CLEAR                                              	(~GGC_REG_MCU_RCOSC_CTL_3__MCU_RCOSC_REG_3_MASK)

/* Register GGC_REG_MCU_XTAL_CTL_IN_0 */
#define GGC_REG_MCU_XTAL_CTL_IN_0_OFFSET                                                            	0x00000F6C
#define GGC_REG_MCU_XTAL_CTL_IN_0_SIZE                                                              	0x32

/* Field MCU_XTAL_REG_R definition */
#define GGC_REG_MCU_XTAL_CTL_IN_0__MCU_XTAL_REG_R_POS                                               	0
#define GGC_REG_MCU_XTAL_CTL_IN_0__MCU_XTAL_REG_R_WIDTH                                             	1
#define GGC_REG_MCU_XTAL_CTL_IN_0__MCU_XTAL_REG_R_MASK                                              	(0x1 << GGC_REG_MCU_XTAL_CTL_IN_0__MCU_XTAL_REG_R_POS)
#define GGC_REG_MCU_XTAL_CTL_IN_0__MCU_XTAL_REG_R_SET(x)                                            	(((x) & 0x1) << GGC_REG_MCU_XTAL_CTL_IN_0__MCU_XTAL_REG_R_POS)
#define GGC_REG_MCU_XTAL_CTL_IN_0__MCU_XTAL_REG_R_CLEAR                                             	(~GGC_REG_MCU_XTAL_CTL_IN_0__MCU_XTAL_REG_R_MASK)

/* Register GGC_REG_MCU_BBPLL_CTL_IN_0 */
#define GGC_REG_MCU_BBPLL_CTL_IN_0_OFFSET                                                           	0x00000F70
#define GGC_REG_MCU_BBPLL_CTL_IN_0_SIZE                                                             	0x32

/* Field MCU_BBPLL_REG_R definition */
#define GGC_REG_MCU_BBPLL_CTL_IN_0__MCU_BBPLL_REG_R_POS                                             	0
#define GGC_REG_MCU_BBPLL_CTL_IN_0__MCU_BBPLL_REG_R_WIDTH                                           	13
#define GGC_REG_MCU_BBPLL_CTL_IN_0__MCU_BBPLL_REG_R_MASK                                            	(0x1fff << GGC_REG_MCU_BBPLL_CTL_IN_0__MCU_BBPLL_REG_R_POS)
#define GGC_REG_MCU_BBPLL_CTL_IN_0__MCU_BBPLL_REG_R_SET(x)                                          	(((x) & 0x1fff) << GGC_REG_MCU_BBPLL_CTL_IN_0__MCU_BBPLL_REG_R_POS)
#define GGC_REG_MCU_BBPLL_CTL_IN_0__MCU_BBPLL_REG_R_CLEAR                                           	(~GGC_REG_MCU_BBPLL_CTL_IN_0__MCU_BBPLL_REG_R_MASK)

/* Register GGC_REG_MCU_RCOSC_CTL_IN_0 */
#define GGC_REG_MCU_RCOSC_CTL_IN_0_OFFSET                                                           	0x00000F74
#define GGC_REG_MCU_RCOSC_CTL_IN_0_SIZE                                                             	0x32

/* Field MCU_RCOSC_REG_R definition */
#define GGC_REG_MCU_RCOSC_CTL_IN_0__MCU_RCOSC_REG_R_POS                                             	0
#define GGC_REG_MCU_RCOSC_CTL_IN_0__MCU_RCOSC_REG_R_WIDTH                                           	28
#define GGC_REG_MCU_RCOSC_CTL_IN_0__MCU_RCOSC_REG_R_MASK                                            	(0xfffffff << GGC_REG_MCU_RCOSC_CTL_IN_0__MCU_RCOSC_REG_R_POS)
#define GGC_REG_MCU_RCOSC_CTL_IN_0__MCU_RCOSC_REG_R_SET(x)                                          	(((x) & 0xfffffff) << GGC_REG_MCU_RCOSC_CTL_IN_0__MCU_RCOSC_REG_R_POS)
#define GGC_REG_MCU_RCOSC_CTL_IN_0__MCU_RCOSC_REG_R_CLEAR                                           	(~GGC_REG_MCU_RCOSC_CTL_IN_0__MCU_RCOSC_REG_R_MASK)

/* Register GGC_REG_MCU_BG_CTL_IN_0 */
#define GGC_REG_MCU_BG_CTL_IN_0_OFFSET                                                              	0x00000F78
#define GGC_REG_MCU_BG_CTL_IN_0_SIZE                                                                	0x32

/* Field MCU_BG_REG_R definition */
#define GGC_REG_MCU_BG_CTL_IN_0__MCU_BG_REG_R_POS                                                   	0
#define GGC_REG_MCU_BG_CTL_IN_0__MCU_BG_REG_R_WIDTH                                                 	7
#define GGC_REG_MCU_BG_CTL_IN_0__MCU_BG_REG_R_MASK                                                  	(0x7f << GGC_REG_MCU_BG_CTL_IN_0__MCU_BG_REG_R_POS)
#define GGC_REG_MCU_BG_CTL_IN_0__MCU_BG_REG_R_SET(x)                                                	(((x) & 0x7f) << GGC_REG_MCU_BG_CTL_IN_0__MCU_BG_REG_R_POS)
#define GGC_REG_MCU_BG_CTL_IN_0__MCU_BG_REG_R_CLEAR                                                 	(~GGC_REG_MCU_BG_CTL_IN_0__MCU_BG_REG_R_MASK)

#ifdef __cplusplus
}
#endif

#endif /* _GGC_REGISTERS_H_ */
