/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/*************************************************************************************************/
/*!
 *  \file
 *
 *  \brief      IPC driver definition.
 *
 *  $$LICENSE$$
 */
/*************************************************************************************************/

#ifndef PAL_IPC_H
#define PAL_IPC_H

#include "pal_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/*! \addtogroup PAL_IPC
 *  \{ */

#define PAL_IPC_MAX_MSG_PLD_LEN 0x140U

/**************************************************************************************************
  Type Definitions
**************************************************************************************************/

/*! \brief      Message types. */
typedef enum
{
  /* Values 0-15 available for application-specific use. */
  PAL_IPC_TYPE_APP_MIN = 0,         /*!< Lower limit of IPC message types reserved for use by Application */
  PAL_IPC_TYPE_APP_MAX = 15,        /*!< Upper limit of IPC message types reserved for use by Application */
  /* System IPC types. */
  PAL_IPC_TYPE_HCI = 16,            /*!< HCI message type. */
  PAL_IPC_TYPE_AIF = 17,            /*!< AIF message type. */
  PAL_IPC_TYPE_BTN = 18,            /*!< Button message type. */
  PAL_IPC_TYPE_OOB_KEYS = 19,       /*!< OOB keys message type. */
  PAL_IPC_TYPE_TERMINAL = 20,       /*!< Terminal message type. */
  PAL_IPC_TYPE_TRACE = 21,          /*!< Trace message type. */
  PAL_IPC_TYPE_DIAG = 22,           /*!< Diagnostics message type. */
  PAL_IPC_TYPE_MAX                  /*!< Maximum message type. */
} PalIpcType_t;

/*! \brief      Operational states. */
typedef enum
{
  PAL_IPC_STATE_UNINIT = 0,         /*!< Uninitialized state. */
  PAL_IPC_STATE_ERROR  = 0,         /*!< Error state. */
  PAL_IPC_STATE_IDLE,               /*!< Initialized state. */
  PAL_IPC_STATE_BUSY                /*!< Busy state. */
} PalIpcState_t;

typedef void (*PalIpcMsgHandler_t)(const uint8_t *pBuf, uint16_t len);

/**************************************************************************************************
  Function Declarations
**************************************************************************************************/

/* Initialization */

/*************************************************************************************************/
/*!
 *  \brief      Initialize IPC.
 */
/*************************************************************************************************/
void PalIpcInit(void);

/*************************************************************************************************/
/*!
 *  \brief      De-Initialize IPC.
 */
/*************************************************************************************************/
void PalIpcDeInit(void);

/* Data Transfer */

/*************************************************************************************************/
/*!
 *  \brief      Write data over IPC.
 *
 *  \param      msgType IPC message type.
 *  \param      pData   Write buffer.
 *  \param      len     Number of bytes to write.
 */
/*************************************************************************************************/
int PalIpcWriteData(PalIpcType_t msgType, const uint8_t *pData, uint16_t len);

/*************************************************************************************************/
/*!
 *  \brief      Register receive message callback.
 *
 *  \param      msgType     IPC message type.
 *  \param      recvCback   Receive message callback.
 */
/*************************************************************************************************/
void PalIpcRegisterHandler(PalIpcType_t msgType, PalIpcMsgHandler_t recvCback);

/*************************************************************************************************/
/*!
 *  \brief      Register BT subsystem callback.
 *
 *  \param      recvCback   Receive message callback for BT.
 */
/*************************************************************************************************/
void PalIpcRegisterBTHandler(PalIpcMsgHandler_t recvCback);

/*************************************************************************************************/
/*!
 *  \brief      Unregister the BT subsystem receive callback.
 */
/*************************************************************************************************/
void PalIpcUnregisterBTHandler(void);

/*************************************************************************************************/
/*!
 *  \brief      Register ZigBee subsystem callback.
 *
 *  \param      recvCback   Receive message callback for ZigBee.
 */
/*************************************************************************************************/
void PalIpcRegisterZBHandler(PalIpcMsgHandler_t recvCback);

/*************************************************************************************************/
/*!
 *  \brief      Register OpenThread subsystem callback.
 *
 *  \param      recvCback   Receive message callback for OpenThread.
 */
/*************************************************************************************************/
void PalIpcRegisterOTHandler(PalIpcMsgHandler_t recvCback);
/*************************************************************************************************/
/*!
 *  \brief      ISR for the ble2mcu_intr
 *
 */
/*************************************************************************************************/
void pal_ble2mcu_intr_Handler(void);
#ifdef CONFIG_BT_IPC_DEBUG
void pal_display_data(uint8_t len, uint8_t *data);
#endif

/*! \} */    /* PAL_IPC */

#ifdef __cplusplus
};
#endif

#endif /* PAL_IPC_H */
