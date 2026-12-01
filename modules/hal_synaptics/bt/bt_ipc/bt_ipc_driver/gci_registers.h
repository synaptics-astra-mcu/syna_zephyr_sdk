/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef _GCI_REGISTERS_H_
#define _GCI_REGISTERS_H_

#ifdef __cplusplus
extern "C" {
#endif

#define GCI_GENERAL_PURPOSE_REG1_ADDR_OFFSET                                        0x60C
#define GCI_INDIRECT_ADDR_OFFSET                                                    0x040

#define GCI_CHIP_CTRL_OFFSET                                                        0x200

/* MCU/WL/BT State Registers */
#define GCI_MCU_STATE_REG_OFFSET                                                    0x600
#define GCI_WL_STATE_REG_OFFSET                                                     0x604
#define GCI_BT_STATE_REG_OFFSET                                                     0x608

/* BT State Register Fields */
#define GCI_BT_STATE__BT_STATE_POS                                                  0
#define GCI_BT_STATE__BT_STATE_WIDTH                                                1
#define GCI_BT_STATE__BT_STATE_MASK                                                 (0x1 << GCI_BT_STATE__BT_STATE_POS)

/* ASOC Power Control Fields */
#define GCI_BT_STATE__MCU_WAKE_REQ_POS                                              7
#define GCI_BT_STATE__MCU_WAKE_REQ_WIDTH                                            1
#define GCI_BT_STATE__MCU_WAKE_REQ_MASK                                             (0x1 << GCI_BT_STATE__MCU_WAKE_REQ_POS)

#define GCI_INDIRECT_ADDR__REG_IDX_POS                                              0
#define GCI_INDIRECT_ADDR__REG_IDX_WIDTH                                            5
#define GCI_INDIRECT_ADDR__REG_IDX_MASK                                             (0x1f << GCI_INDIRECT_ADDR__REG_IDX_POS)
#define GCI_INDIRECT_ADDR__REG_IDX_SET(x)                                           (((x) & 0x11) << GCI_INDIRECT_ADDR__REG_IDX_POS)
#define GCI_INDIRECT_ADDR__REG_IDX_CLEAR                                            (~GCI_INDIRECT_ADDR__REG_IDX_MASK)



#define GCI_WL_CLOCK_CONTROL_REG_ADDR_Register_OFFSET                               0x624


#define GCI_WL_CLOCK_CONTROL_REG_ADDR_Register__ForceHTRequest_POS                  0
#define GCI_WL_CLOCK_CONTROL_REG_ADDR_Register__ForceHTRequest_WIDTH                1
#define GCI_WL_CLOCK_CONTROL_REG_ADDR_Register__ForceHTRequest_MASK                 (0x1 << GCI_WL_CLOCK_CONTROL_REG_ADDR_Register__ForceHTRequest_POS)
#define GCI_WL_CLOCK_CONTROL_REG_ADDR_Register__ForceHTRequest_SET                  (((x) & 0x1) << GCI_WL_CLOCK_CONTROL_REG_ADDR_Register__ForceHTRequest_POS)
#define GCI_WL_CLOCK_CONTROL_REG_ADDR_Register__ForceHTRequest_CLEAR                (~GCI_WL_CLOCK_CONTROL_REG_ADDR_Register__ForceHTRequest_MASK)

#define GCI_WL_CLOCK_CONTROL_REG_ADDR_Register__HT_AVAIL_POS                        3
#define GCI_WL_CLOCK_CONTROL_REG_ADDR_Register__HT_AVAIL_WIDTH                      1
#define GCI_WL_CLOCK_CONTROL_REG_ADDR_Register__HT_AVAIL_MASK                       (0x1 << GCI_WL_CLOCK_CONTROL_REG_ADDR_Register__HT_AVAIL_POS)
#define GCI_WL_CLOCK_CONTROL_REG_ADDR_Register__HT_AVAIL_SET                        (((x) & 0x1) << GCI_WL_CLOCK_CONTROL_REG_ADDR_Register__HT_AVAIL_POS)
#define GCI_WL_CLOCK_CONTROL_REG_ADDR_Register__HT_AVAIL_CLEAR                      (~GCI_WL_CLOCK_CONTROL_REG_ADDR_Register__HT_AVAIL_MASK)

#define GCI_LHL_MAIN_CONTROL_OFFSET                                                 0xC04

#ifdef __cplusplus
}
#endif

#endif // _GCI_REGISTERS_H_
