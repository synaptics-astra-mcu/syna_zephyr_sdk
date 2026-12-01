/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/*************************************************************************************************/
/*!
 *  \file   pal_mcu2btss.h
 *
 *  \brief  mcu to BTSS.
 *
 *
 *  $$LICENSE$$
 */
/*************************************************************************************************/
#ifndef PAL_MCU2BTSS_H
#define PAL_MCU2BTSS_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>

/* Include SoC memmap and register definitions */
#include "syn765x_memmap.h"
#include "gci_registers.h"
#include "global_sec_registers.h"

/* Derive state register addresses from SoC memmap base address and offsets */
#define MCU_STATE_REG_ADDR        (MEMMAP_GCI_BASE_ADDRESS + GCI_MCU_STATE_REG_OFFSET)
#define WL_STATE_REG_ADDR         (MEMMAP_GCI_BASE_ADDRESS + GCI_WL_STATE_REG_OFFSET)
#define BT_STATE_REG_ADDR         (MEMMAP_GCI_BASE_ADDRESS + GCI_BT_STATE_REG_OFFSET)

/* Register field masks from GCI register definitions */
#define GCI_BT_STATE              GCI_BT_STATE__BT_STATE_MASK

/* MCU ASOC Power Control wake-request bit definitions (within SOC_SW_WAKE_REQ field) */
/* SOC_SW_WAKE_REQ is an 8-bit field at bits [13:6] where each bit controls a wake source */
/* Bit 0 of field = WLAN wake request, Bit 1 of field = BT wake request */
#define ASOC_PWR_CTRL_SOC_SW_WAKE_REQ_BT_POS   (MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__SOC_SW_WAKE_REQ_POS + 1)
#define ASOC_PWR_CTRL_SOC_SW_WAKE_REQ_BT_MASK  (1 << ASOC_PWR_CTRL_SOC_SW_WAKE_REQ_BT_POS)

/**************************************************************************************************
  Function Declarations
**************************************************************************************************/
bool PalMcu2BtssFwDlShmCfg(void);
bool get_ipc_status(void);
bool PalMcu2BtssTurnOff(void);
bool PalMcu2BtssTurnOn(void);
bool PalMcu2BtssSleep(void);
bool PalMcu2BtssWake(void);
bool get_btss_power_state(void);
void PalMcuBTSS_BTSSBoot_Ble2mcu_Intr_hander(void);

/* Initialize BT sleep/wake callbacks registered with MCU power management */
#ifdef CONFIG_MODULE_PWR_MNG_ENABLED
void PalMcu2BtssInitSleepWakeCallbacks(void);

/*************************************************************************************************/
/*!
 *  \brief      Initialize inactivity monitoring for MCU-BTSS communication.
 *              Called once during system initialization.
 *              Sets up the inactivity timeout timer to monitor communication activity.
 */
/*************************************************************************************************/
void PalMcu2BtssInitInactivityMonitoring(void);

/*************************************************************************************************/
/*!
 *  \brief      Reset the inactivity timer on BTSS to MCU data transfer or
 *              MCU to BTSS data transfer.
 *              Non-blocking; safe to call from ISR or task context.
 */
/*************************************************************************************************/
void PalMcu2BtssResetInactivityTimer(void);
#endif
#ifdef __cplusplus
};
#endif

#endif /* PAL_MCU2BTSS_H */
