/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/*************************************************************************************************/
/*!
 *  \file
 *
 *  \brief      IPC driver implementation.
 *
 *  $$LICENSE$$
 */
/*************************************************************************************************/

#include <zephyr/kernel.h>

#include <stdio.h>
#include "pal_ipc.h"
#include "pal_sys.h"
#include "pal_mcu2btss.h"

#include "hw_reg_macro.h"
//#include "clk_table.h"

#include <string.h>

#include "ggc_registers.h"


#include <errno.h>
#include <string.h>
#include <stdint.h>
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/sys/barrier.h>
#include <zephyr/sys/sys_io.h>
#include <syn765x_memmap.h>
#include <ggc_registers.h>
#include <gsc_registers.h>
#include <global_sec_registers.h>
#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/buf.h>
#include <zephyr/bluetooth/hci.h>
#include <zephyr/drivers/bluetooth.h>

#define LOG_LEVEL CONFIG_BT_HCI_DRIVER_LOG_LEVELs
#include <zephyr/logging/log.h>

//LOG_MODULE_DECLARE(syna_bt_hci_ipc);
LOG_MODULE_REGISTER(syna_bt_pal_ipc);

//#include "task.h"

/**************************************************************************************************
  Macros
**************************************************************************************************/
#define IPC_SHMEM_START             0xC0000014//0x200014
//MCU_SOC1_NS block: 0xC0000000 -> 0x00200000,  0xC0000000 + 000014 ==> 0xC0000014
//MCU_SOC1_S block: 0xD0000000 -> 0x00200000,  0xD0000000 + 000014 ==> 0xD0000014

#define IPC_MAX_MSG_HDR_LEN         sizeof(palIpcMessage_t)
#define IPC_MAX_MSG_PLD_LEN         PAL_IPC_MAX_MSG_PLD_LEN

#define PAL_IPC_ROUND4(a)           ((a + 3) & ~3)

#define HDLC_FLAG                   0x7E    /* HDLC frame delimiter */
#define ZIGBEE_FLAG                 0xA0    /* ZigBee frame identifier */

/**************************************************************************************************
  Type Definitions
**************************************************************************************************/


/**************************************************************************************************
  Global Variables
**************************************************************************************************/
/*! \brief  IPC message in Shared memory Queue */
typedef struct
{
  struct
  {
    uint16_t len;     /*!< Payload length. */
    uint16_t type;    /*!< Message type. */
  } header;           /*!< IPC header. */

  uint8_t payload[];  /*!< IPC payload. */
} palIpcMessage_t;

/*! \brief      IPC shared memory details */
typedef struct
{
  struct
  {
    uint32_t memory_offset;   /*!< IPC Shared memory MCU_TO_BTSS Queue offset*/
    uint32_t memory_size;     /*!< IPC Shared memory MCU_TO_BTSS Queue Size*/
    uint16_t read_size;       /*!< Write offset Consumer */
    uint16_t write_size;      /*!< Write offset Producer */
  } wr;                       /*!< MCU_TO_BTSS Queue*/
  struct
  {
    uint32_t memory_offset;  /*!< IPC Shared memory BTSS_TO_MCU Queue offset*/
    uint32_t memory_size;    /*!< IPC Shared memory BTSS_TO_MCU Queue Size*/
    uint16_t read_size;      /*!< Read offset consumer */
    uint16_t write_size;     /*!< Read offset producer */
  } rd;                      /*!< BTSS_TO_MCU Queue*/
} palIpcShm_t;

/*! \brief      IPC control block. */
static struct
{
  PalIpcMsgHandler_t recvCback;     /*!< Receive callback. */
  PalIpcMsgHandler_t msgHdlrTbl[PAL_IPC_TYPE_MAX];
                                    /*!< Message event handler. */
  PalIpcMsgHandler_t btCallback;    /*!< BT subsystem callback. */
  PalIpcMsgHandler_t zbCallback;    /*!< ZigBee subsystem callback. */
  PalIpcMsgHandler_t otCallback;    /*!< OpenThread subsystem callback. */
} palIpcShmCb;

/* Serialize all producers that write to the MCU-to-BTSS shared-memory ring. */
K_SEM_DEFINE(s_ipcWrMutex, 1, 1);

/*************************************************************************************************/
/*!
 *  \brief      print the data
 *
 *  \param      len   length of the data.
 *  \param      data  data buffer.
 */
/*************************************************************************************************/
//#ifdef CONFIG_BT_IPC_DEBUG
void pal_display_data(uint8_t len, uint8_t *data)
{
    uint8_t index = 0;

    LOG_INF("\n----------------------------------\n");
    for (index = 0 ; index < len ; index++)
    {
        LOG_INF("0x%02x ", *(data+index));

        if ((index + 1) % 16 == 0)
        {
            LOG_INF("\n");
        }
    }
    LOG_INF("\n----------------------------------\n");
}
//#endif

/*************************************************************************************************/
/*!
 *  \brief      ISR for the ble2mcu_intr
 *
 */
/*************************************************************************************************/
void pal_ble2mcu_intr_Handler()
{
  /* Read from shared memory */
  volatile palIpcShm_t *palIpcShm = (volatile palIpcShm_t *)(IPC_SHMEM_START);
#ifdef CONFIG_BT_IPC_DEBUG
    LOG_INF("rd.write_size:%d, rd.read_size:%d\n",palIpcShm->rd.write_size, palIpcShm->rd.read_size);
    LOG_INF("rd.memory_size:%d rd.memory_offset:0x%08X\n", palIpcShm->rd.memory_size, palIpcShm->rd.memory_offset);
#endif

  /* Read from shared memory queue on Interrupt from MCU */
  while (palIpcShm->rd.read_size != palIpcShm->rd.write_size)
  {
    if(palIpcShm->rd.write_size < palIpcShm->rd.read_size)
    {
      palIpcShm->rd.read_size = 0;
#ifdef CONFIG_BT_IPC_DEBUG
        LOG_INF("Reset rd.read_size:%d ", palIpcShm->rd.read_size);
#endif
      if (palIpcShm->rd.read_size == palIpcShm->rd.write_size)
      {
        break;
      }
    }

    /* Read BLE2MCU Shared memory Queue - Include MCU2CSS memory offset */
    palIpcMessage_t *pMessage = (palIpcMessage_t *)(((palIpcShm->rd.memory_offset & 0xFFFFF) | 0xC0000000) + palIpcShm->rd.read_size);

    PAL_SYS_ASSERT(pMessage->header.len <= IPC_MAX_MSG_PLD_LEN);

#ifdef CONFIG_BT_IPC_DEBUG
      LOG_INF("header.len:%d, header.type: %d",pMessage->header.len, pMessage->header.type);
      pal_display_data(pMessage->header.len, pMessage->payload);
#endif

      /* Skip processing of any more header type in shared memory,
     * Only HCI Protocol type is Supported
     */
    if (pMessage->header.type != PAL_IPC_TYPE_HCI)
    {
      palIpcShm->rd.read_size += IPC_MAX_MSG_HDR_LEN + pMessage->header.len;
      palIpcShm->rd.read_size = PAL_IPC_ROUND4(palIpcShm->rd.read_size);
      continue;
    }

    uint16_t next_read_size = PAL_IPC_ROUND4(palIpcShm->rd.read_size + IPC_MAX_MSG_HDR_LEN + pMessage->header.len);
#ifdef CONFIG_BT_IPC_DEBUG
    LOG_INF("rd.write_size:%d, next_read_size:%d",palIpcShm->rd.write_size, next_read_size);
#endif

    /*Pass the received data to registered function of upper layer/Application*/

    /* Parse payload to determine subsystem and call appropriate callback */
    bool callbackInvoked = false;

    if (pMessage->header.len > 0)
    {
      /* Check first byte of payload to determine subsystem */
      if (pMessage->payload[0] == HDLC_FLAG && pMessage->header.len > 1)
      {
        /* HDLC frame - check second byte to differentiate ZB and OT */
        if (pMessage->payload[1] == ZIGBEE_FLAG)
        {
          /* ZigBee packet: starts with HDLC_FLAG (0x7E) followed by ZIGBEE_FLAG (0xA0) */
          if (palIpcShmCb.zbCallback)
          {
            palIpcShmCb.zbCallback(pMessage->payload, pMessage->header.len);
#if defined(CONFIG_MODULE_PWR_MNG_ENABLED) && (CONFIG_MODULE_PWR_MNG_ENABLED != 0)
          /* Reset inactivity timer on BTSS to MCU data reception */
          PalMcu2BtssResetInactivityTimer();
#endif
            callbackInvoked = true;
          }
          else
          {
#ifdef CONFIG_BT_IPC_DEBUG
              LOG_INF("WARNING: ZB callback is not registered\n");
#endif
          }
        }
        else
        {
          /* OpenThread packet: starts with HDLC_FLAG (0x7E) but not ZIGBEE_FLAG */
          if (palIpcShmCb.otCallback)
          {
            palIpcShmCb.otCallback(pMessage->payload, pMessage->header.len);
#if defined(CONFIG_MODULE_PWR_MNG_ENABLED) && (CONFIG_MODULE_PWR_MNG_ENABLED != 0)
          /* Reset inactivity timer on BTSS to MCU data reception */
          PalMcu2BtssResetInactivityTimer();
#endif
            callbackInvoked = true;
          }
          else
          {
#ifdef CONFIG_BT_IPC_DEBUG
                LOG_INF("WARNING: OT callback is not registered\n");
#endif
          }
        }
      }
      else
      {
        /* BT packet: everything else */
        if (palIpcShmCb.btCallback)
        {
          palIpcShmCb.btCallback(pMessage->payload, pMessage->header.len);
#if defined(CONFIG_MODULE_PWR_MNG_ENABLED) && (CONFIG_MODULE_PWR_MNG_ENABLED != 0)
          /* Reset inactivity timer on BTSS to MCU data reception */
          PalMcu2BtssResetInactivityTimer();
#endif
          callbackInvoked = true;
        }
        else
        {
#ifdef CONFIG_BT_IPC_DEBUG
            LOG_INF("WARNING: BT callback is not registered\n");
#endif
        }
      }
    }

    /* Call legacy message type handler if registered and no subsystem-specific callback was invoked */
    if (!callbackInvoked && palIpcShmCb.msgHdlrTbl[pMessage->header.type])
    {
      palIpcShmCb.msgHdlrTbl[pMessage->header.type](pMessage->payload, pMessage->header.len);
#if defined(CONFIG_MODULE_PWR_MNG_ENABLED) && (CONFIG_MODULE_PWR_MNG_ENABLED != 0)
      /* Reset inactivity timer on BTSS to MCU data reception (legacy handler) */
      PalMcu2BtssResetInactivityTimer();
#endif
    }

    palIpcShm->rd.read_size = next_read_size;

    if (palIpcShm->rd.read_size >= palIpcShm->rd.memory_size)
    {
      palIpcShm->rd.read_size = 0;
      /* Break the loop and wait for new interrupt from MCU before
       *processsing the start of queue
       */
      break;
    }
  }
}

/*************************************************************************************************/
/*!
 *  \brief      Initialize IPC.
 */
/*************************************************************************************************/
void PalIpcInit(void)
{
  /* Read IPC Shared memory Queues details from BTSS RAM */
  volatile palIpcShm_t *palIpcShm = (volatile palIpcShm_t *)(IPC_SHMEM_START);

#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("palIpcShm MCU2BTSS Queue details: memory offset:%d memory size:%d read_size: %d write_size:%d",
    palIpcShm->wr.memory_offset,palIpcShm->wr.memory_size,palIpcShm->wr.read_size,palIpcShm->wr.write_size);
  LOG_INF("palIpcShm BTSS2MCU Queue details: memory offset:%d memory size:%d read_size: %d write_size:%d",
    palIpcShm->rd.memory_offset,palIpcShm->rd.memory_size,palIpcShm->rd.read_size,palIpcShm->rd.write_size);
#endif
}

/*************************************************************************************************/
/*!
 *  \brief      De-Initialize IPC.
 */
/*************************************************************************************************/
void PalIpcDeInit(void)
{

}

/**************************************************************************************************
  Functions: Data Transfer
**************************************************************************************************/

/*************************************************************************************************/
/*!
 *  \brief      Write data over IPC.
 *
 *  \param      msgType IPC message type.
 *  \param      pData   Write buffer.
 *  \param      len     Number of bytes to write.
 */
/*************************************************************************************************/
int PalIpcWriteData(PalIpcType_t msgType, const uint8_t *pData, uint16_t len)
{
  bool in_isr = k_is_in_isr();
  int ret;
#if 1
  PAL_SYS_ASSERT(len > 0);
  PAL_SYS_ASSERT(len <= (IPC_MAX_MSG_HDR_LEN + IPC_MAX_MSG_PLD_LEN));
#else
  size_t padded_len;
  uint16_t write_pos;
  if ((pData == NULL) || (len == 0U)) {
    return -EINVAL;
  }
  if (len > IPC_MAX_MSG_PLD_LEN) {
    return -EMSGSIZE;
  }
  padded_len = PAL_IPC_ROUND4(len);
#endif

#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("PalIpcWriteData\n");
  pal_display_data(len, (uint8_t *)pData);
#endif

  /* BT wake-up logic (task context only) - performed BEFORE taking mutex to avoid blocking other IPC senders */
  if (!k_is_in_isr())
  {
    uint32_t btStateReg = hw_reg_read(BT_STATE_REG_ADDR);
    if (!(btStateReg & GCI_BT_STATE))
    {
#ifdef CONFIG_BT_IPC_DEBUG
      LOG_INF("Waking up BTSS");
#endif
      /* BT is not active, invoke PalMcu2BtssWake to wake it up */
      PalMcu2BtssWake();

      /* Continuously check if BT becomes active - with 1 second timeout */
      uint32_t timeout_ms = 1000;
      uint32_t start_time = k_uptime_get();
      uint32_t elapsed_ms = 0;

      while (elapsed_ms < timeout_ms)
      {
        btStateReg = hw_reg_read(BT_STATE_REG_ADDR);
        if (btStateReg & GCI_BT_STATE)
        {
          /* BT is now active, break out of loop */
          break;
        }
        /* Yield to prevent CPU starvation */
		k_msleep(1);
        elapsed_ms = (k_uptime_get() - start_time);
      }

      if (!(btStateReg & GCI_BT_STATE))
      {
#ifdef CONFIG_BT_IPC_DEBUG
        LOG_INF("ERROR: BT wake-up failed after %ldms - BT state bit still inactive, aborting write", (unsigned long)timeout_ms);
#endif
        /* Abort write without sending data */
        return -ETIMEDOUT;
      }
      else
      {
#ifdef CONFIG_BT_IPC_DEBUG
        LOG_INF("Woke up BTSS");
#endif
      }
    }
  }

  if (in_isr) {
    ret = k_sem_take(&s_ipcWrMutex, K_NO_WAIT);
  } else {
    ret = k_sem_take(&s_ipcWrMutex, K_FOREVER);
  }
  if (ret != 0) {
    return ret;
  }

  /* Read from shared memory */
  volatile palIpcShm_t *palIpcShm = (volatile palIpcShm_t *)(IPC_SHMEM_START);
#ifdef CONFIG_BT_IPC_DEBUG
    LOG_INF("wr.write_size:%d, wr.read_size:%d len:%d",palIpcShm->wr.write_size, palIpcShm->wr.read_size, len);
    LOG_INF("wr.memory_size:%d wr.memory_offset:0x%08X", palIpcShm->wr.memory_size, palIpcShm->wr.memory_offset);
#endif
#if 1
  if ((palIpcShm->wr.write_size + IPC_MAX_MSG_HDR_LEN + len) >= palIpcShm->wr.memory_size)
  {
    palIpcShm->wr.write_size = 0;
#else
  write_pos = palIpcShm->wr.write_size;
  if ((write_pos + IPC_MAX_MSG_HDR_LEN + padded_len) >= palIpcShm->wr.memory_size)
  {
    write_pos = 0U;
#endif
#ifdef CONFIG_BT_IPC_DEBUG
    LOG_INF("wr.write_size will wrap to 0\n");
#endif
  }

  /* Write to MCU2BLE Shared memory Queue - Include MCU2CSS memory offset */
#if 1
  palIpcMessage_t *pMessage = (palIpcMessage_t *)(((palIpcShm->wr.memory_offset & 0xFFFFF) | 0xC0000000) + palIpcShm->wr.write_size);

  int16_t availableSpace = palIpcShm->wr.write_size - palIpcShm->wr.read_size;
#else
  palIpcMessage_t *pMessage = (palIpcMessage_t *)(((palIpcShm->wr.memory_offset & 0xFFFFF) | 0xC0000000) + write_pos);

  int32_t availableSpace = (int32_t)write_pos - palIpcShm->wr.read_size;
#endif
  if (availableSpace <= 0)
  {
    availableSpace += palIpcShm->wr.memory_size - IPC_MAX_MSG_HDR_LEN - IPC_MAX_MSG_PLD_LEN;
  }
  /* Check if the ring buffer is not full. */
#if 1
  PAL_SYS_ASSERT((uint16_t)availableSpace > (IPC_MAX_MSG_HDR_LEN + len));
#else
  if ((uint32_t)availableSpace <= (IPC_MAX_MSG_HDR_LEN + padded_len)) {
    k_sem_give(&s_ipcWrMutex);
    return -ENOMEM;
  }
#endif

  // PalSysCsEnter();  //TBD

  /* Write header. */
  pMessage->header.len = len;
  pMessage->header.type = msgType;

#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("header.len:%d, header.type: %d\n",pMessage->header.len, pMessage->header.type);
#endif

  /* Write payload. */
#if 1
  memcpy(pMessage->payload, pData, PAL_IPC_ROUND4(len));

  palIpcShm->wr.write_size += IPC_MAX_MSG_HDR_LEN + len;
  palIpcShm->wr.write_size = PAL_IPC_ROUND4(palIpcShm->wr.write_size);
#else
  memcpy(pMessage->payload, pData, len);
  if (padded_len != len) {
    memset(pMessage->payload + len, 0, padded_len - len);
  }
  /* Publish the producer index only after the complete message is visible. */
  __DSB();
  palIpcShm->wr.write_size = write_pos + IPC_MAX_MSG_HDR_LEN + padded_len;
#endif

#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("wr.write_size:%d, wr.read_size:%d\n", palIpcShm->wr.write_size, palIpcShm->wr.read_size);
#endif

  /* Memory barrier to ensure write is visible to BTSS before signaling interrupt */
  __DSB();

  /* BT is active, set 1 to EM_MCU2CSS_INTSTS register to raise mcu2ble_intr */
  hw_reg_write_field((MEMMAP_GGC_BASE_ADDRESS+GGC_REG_EM_MCU2BLE_INTSTS_OFFSET), GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT1_POS, GGC_REG_EM_MCU2BLE_INTSTS__MCU2BLE_INT1_WIDTH,0x01);

#if defined(CONFIG_MODULE_PWR_MNG_ENABLED) && (CONFIG_MODULE_PWR_MNG_ENABLED != 0)
  /* Reset inactivity timer on MCU to BTSS data transmission */
  PalMcu2BtssResetInactivityTimer();
#endif

  k_sem_give(&s_ipcWrMutex);

  return len;
}

/*************************************************************************************************/
/*!
 *  \brief      Register receive message callback.
 *
 *  \param      msgType     IPC message type.
 *  \param      recvCback   Receive message callback.
 */
/*************************************************************************************************/
void PalIpcRegisterHandler(PalIpcType_t msgType, PalIpcMsgHandler_t recvCback)
{
  PAL_SYS_ASSERT(msgType < PAL_IPC_TYPE_MAX);
  PAL_SYS_ASSERT(recvCback);

  palIpcShmCb.msgHdlrTbl[msgType] = recvCback;
}

/*************************************************************************************************/
/*!
 *  \brief      Register BT subsystem callback.
 *
 *  \param      recvCback   Receive message callback for BT.
 */
/*************************************************************************************************/
void PalIpcRegisterBTHandler(PalIpcMsgHandler_t recvCback)
{
  PAL_SYS_ASSERT(recvCback);
  palIpcShmCb.btCallback = recvCback;
}

/*************************************************************************************************/
/*!
 *  \brief      Register ZigBee subsystem callback.
 *
 *  \param      recvCback   Receive message callback for ZigBee.
 */
/*************************************************************************************************/
void PalIpcRegisterZBHandler(PalIpcMsgHandler_t recvCback)
{
  PAL_SYS_ASSERT(recvCback);
  palIpcShmCb.zbCallback = recvCback;
}

/*************************************************************************************************/
/*!
 *  \brief      Register OpenThread subsystem callback.
 *
 *  \param      recvCback   Receive message callback for OpenThread.
 */
/*************************************************************************************************/
void PalIpcRegisterOTHandler(PalIpcMsgHandler_t recvCback)
{
  PAL_SYS_ASSERT(recvCback);
  palIpcShmCb.otCallback = recvCback;
}

void PalIpcUnregisterBTHandler(void)
{
  palIpcShmCb.btCallback = NULL;
}
