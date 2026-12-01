/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/*************************************************************************************************/
/*!
 *  \file
 *
 *  \brief  This file handles
 *  Reset BTSS
 *  MCU2CSS memory map
 *  CSS2MCU memory map
 *  FW download - Non secure / Secure
 *  MCU2BTSS Shared memory
 *  $$LICENSE$$
 */
/*************************************************************************************************/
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
#include <zephyr/drivers/flash.h>

#define LOG_LEVEL CONFIG_BT_HCI_DRIVER_LOG_LEVELs
#include <zephyr/logging/log.h>

//LOG_MODULE_DECLARE(syna_bt_hci_ipc);
LOG_MODULE_REGISTER(syna_bt_pal_mcu2btss);

#include <stdlib.h>
#include <string.h>
#include "pal_ipc.h"

#include "hw_reg_macro.h"
//#include "clk_table.h"
//#include "syn765x_hw_platform.h"

#define MCU_IRQ_ble_0 168

#include "ggc_registers.h"
#include "gsc_registers.h"
#include "global_sec_registers.h"
#include "pal_mcu2btss.h"
#include "con_boot.h"
#ifdef CONFIG_MODULE_PWR_MNG_ENABLED
#include "pwr_mng.h"
#endif

#include "fs_wrapper.h"

#include "flash_layout.h"
//#include "xspi_lld.h"
//#include "xspi_ctrl_registers.h"

/* Include HCI passthrough header if enabled to restore UART callbacks on wakeup */
#ifdef CONFIG_BT_HCI_PASSTHROUGH_ENABLED
#include "bt_hci_passthrough.h"
#endif

//Temporarily disabled FW Downloading using Flash file
#define FW_PATCH_DOWNLOAD_FLASH_FILESYS false

#define FW_PATCH_DOWNLOAD_RAM false

// New approach: Read FW meta file from fixed flash location
#define FW_PATCH_DOWNLOAD_FLASH_FIXED_LOCATION true

#define BT_USE_CON_BOOT true

#if (BT_USE_CON_BOOT == true) && \
    ((FW_PATCH_DOWNLOAD_FLASH_FIXED_LOCATION != true) || \
     (FW_PATCH_DOWNLOAD_RAM == true) || (FW_PATCH_DOWNLOAD_FLASH_FILESYS == true))
#error "BT con_boot firmware sources other than fixed flash are not supported"
#endif
//Reference: https://synaptics.atlassian.net/wiki/spaces/WCD/pages/40564097550/syn765x+Flash+Layout
//RAW_BT - 0x38600000 - Individual CSS to keep BT FW

#define BT_FLASH_IMAGE_BASE        0x28600000	//FLASH_NS_BT_AREA_START     /* RAW BT Area (Non secure)*/	//0x28600000
#define BT_FLASH_IMAGE_SIZE        FLASH_NS_BT_AREA_SIZE

// Create a pointer to btfw_patchfile that can point to either flash or array
#if FW_PATCH_DOWNLOAD_FLASH_FIXED_LOCATION == true
  /* Pointer will be set after flash validation in PalMcu2BtssInitFlashFW() */
  uint8_t const *btfw_patchfile = NULL;
#else
  extern uint8_t btfw_patchfile[];  // Compiled firmware array (non-const for RAM-based)
#endif

#define SHARED_REGN_ACCESS_TYPE_FIELD     0xC002CC00 //0x0022CC00
//0xC0000000 -> 0x00200000,  0xC0000000 + 02CC00 ==> 0xC002CC00
#define SHARED_REGN_DOWNLOAD_STATUS_FIELD		0xC002CC04 //Dest: 0x0022CC04
#define BTSS_FW_METAHEADER_LOCATION   0xC0000010 //Dest:0x00200010

#define SHARED_BL_CONSOLE_REG_ADDR    0xC002CC08 //Dest: 0x0022CC00 + 0x8 => 0x0022CC08 

// Flag to track if FW download has been completed, false, by default, turn on using btshm command.
static bool g_btss_fw_download_done = false;
// Flag to track if BTSS power is currently on, true, by default, BTSS would be turned on, after power up.
static bool g_btss_power_is_on = true;

/* Max time, BT Host shall wait for bootloader to get
 * Ready to Download Message (MEM_ACCESS_GRANTED)
 */
#define BL_MEM_ACCESS_GRANT_TIMEOUT_MS		20000  /* 20 sec */

/* Interval to poll over shared memory */
#define HOST_BL_SHARED_REGN_POLLING_INTERVAL_MS		60	/* 60 ms */

#define MEM_ACCESS_GRANTED		        		0xAAAAAAAA   /* Ready to Download */

/* Value to be filled in SHARED_REGN_DOWNLOAD_STATUS_FIELD of shared memory region
 * after completing download of all files */
#define HOST_FW_DL_COMPLETE            0xFFFFFFFF   /* FW Download completed*/

/* Meta header length: 4 bytes, Meta header address:4 bytes, Meta Signature:8 bytes */
#define MetaLengthAddressSignatureSize 16
#define MetaSectionSize 8 /* Length-4bytes, Address-4 bytes */

// Define the BTSS CERT Memory address
// #define BTSS_CERT_MEMORY_ADDRESS ((uint8_t *)0x00265800)
#define BTSS_CERT_MEMORY_ADDRESS ((uint8_t *)0xC0022800)  //0x00222800
//0xC0000000 -> 0x00200000,  0xC0000000 + 022800 ==> 0xC0022800 
#define BL2_MEMORY_ADDRESS      ((uint8_t *)0xC0015000) //0x00215000
//0xC0000000 -> 0x00200000,  0xC0000000 + 015000 ==> 0xC0015000

//Break the File size or any section length to smaller Chunk - For eg:1000 bytes
#define CHUNK_SIZE       1000

#define readl(addr) ( *((volatile uint32_t *) (addr)) )

/*******************************************************************************
 * Bootloader Console Log definitions
 ******************************************************************************/
/* 4-way handshake message values exchanged via SHARED_BL_CONSOLE_REG_ADDR */
#define BL_NO_UPDATE             0x00000000  /* BL hasn't written anything yet      */
#define HOST_RXED_CONS_ADDR      0xAAAAAAAA  /* Host ack: received console address  */
#define END_OF_BL_LOGS           0xFFFFFFFF  /* BL signals: no more logs            */
#define HOST_LOGS_PROCESSED      0x00000000  /* Host ack: all logs consumed         */

/* Timeout waiting for bootloader console logs */
#define BL_CONS_LOG_TIMEOUT_MS   5000   /* 5 seconds */

/* Max host-side buffer to accumulate BL console output */
#define BL_LOG_MAX_SIZE          0x3000 //12k or 12288 Bytes

/*
 * Minimal reproduction of the dongle-side console log ring-buffer header.
 *
 * The struct lives inside the BL's console structure at
 *   cons_addr + offsetof(hnd_cons_t, log)
 *
 * On the 5312 BT core the offset of the 'log' member is 8 bytes.
 */
#define HND_CONS_LOG_OFFSET      8   /* offsetof(hnd_cons_t, log) */

/* Console log header — lives in BL RAM, read by the host */
typedef struct {
    uint32_t buf;       /* Dongle-side address of the ring buffer        */
    uint32_t buf_size;  /* Total size of the ring buffer in bytes        */
    uint32_t idx;       /* Current write index (updated by bootloader)   */
} bt_bl_cons_log_t;

/* Local state kept across calls to bthost_read_bl_log_buffer() */
typedef struct {
    bt_bl_cons_log_t log;          /* Cached copy of the BL log header   */
    uint32_t         bufsize;      /* Cached buf_size                    */
    uint32_t         last;         /* Last-read index (host side)        */
    uint32_t         buf_addr;     /* Translated host address of ring buf*/
    bool             buf_inited;   /* TRUE once buf_addr/bufsize are set */
} bt_bl_console_t;

/* Forward declarations */
static bool  bthost_read_bl_log_buffer(uint32_t cons_addr,
                                       bt_bl_console_t *cons,
                                       uint8_t *host_buf,
                                       uint32_t *host_buf_used);
static void  bthost_print_console_from_buffer(const uint8_t *buffer,
                                              uint32_t length);
static uint32_t bthost_translate_bl_addr(uint32_t bl_addr);

bool PalMcu2BtssFWDownload(void);

/**
 * @brief Read and print BTSS bootloader console logs via shared memory handshake.
 *
 * Must be called after PalMcuFwDlCompletedUpdateBootROM() completes.
 * Uses the 4-way handshake protocol with the BT bootloader to retrieve
 * console output from the BL ring buffer.
 */
static void bthost_read_bl_cons_log(void);

/*
 *  \brief  Delay function that executes NOP instructions
 */
void DelayNOP(int delay_period)
{
    int i;

    for (i=0; i<delay_period; i++)
    {
        __asm ("nop");
    }
}

/*
 *  \brief  Convert FreeRTOS tick count to milliseconds
 */
uint32_t getTimeInMilliseconds()
{
    return k_uptime_get_32();
}

/**
 * @brief Validate BT firmware metadata at flash and set btfw_patchfile pointer.
 *
 * Reads the metadata header from the BT flash region using xspi_lld_direct_read
 * for validation, then assigns btfw_patchfile to the XIP memory-mapped address.
 *
 * @return true on success, false if validation fails.
 */
#if (FW_PATCH_DOWNLOAD_FLASH_FIXED_LOCATION == true) && (BT_USE_CON_BOOT != true)
bool PalMcu2BtssInitFlashFW(void)
{
    uint8_t meta_header[MetaLengthAddressSignatureSize];
	const struct device *flash = DEVICE_DT_GET(DT_NODELABEL(xspi));

	if (!device_is_ready(flash)) {
		LOG_ERR("Flash device is not ready");
		return false;
	}

    int ret = flash_read(flash, 0x600000,
                     meta_header, sizeof(meta_header));
	if (ret < 0) {
	    LOG_ERR("BT firmware header read failed: %d", ret);
	    return false;
	}
#if 0
    /* Read metadata header from flash for validation */
    xspi_lld_direct_read(XSPI_CTRL_BASE_ADDRESS,
                         BT_FLASH_IMAGE_BASE,
                         (uint32_t)MetaLengthAddressSignatureSize,
                         (char *)meta_header);
#endif
    /* Basic sanity: check that the region is not erased (all 0xFF) */
    bool all_ff = true;
    for (int i = 0; i < MetaLengthAddressSignatureSize; i++) {
        if (meta_header[i] != 0xFF) {
            all_ff = false;
            break;
        }
    }

    if (all_ff) {
        LOG_INF("BT FW flash region at 0x%08X is empty/erased",
               (unsigned int)BT_FLASH_IMAGE_BASE);
        return false;
    }

    /*
     * Flash is XIP (execute-in-place / memory-mapped), so we can
     * directly point to the memory-mapped address — no copy needed.
     */
    btfw_patchfile = (uint8_t const *)BT_FLASH_IMAGE_BASE;

#ifdef CONFIG_BT_IPC_DEBUG
    LOG_INF("BT FW flash pointer set to XIP address: 0x%08X",
           (unsigned int)BT_FLASH_IMAGE_BASE);
    LOG_INF("BT FW flash region size: 0x%08X (%u bytes)",
           (unsigned int)BT_FLASH_IMAGE_SIZE, (unsigned int)BT_FLASH_IMAGE_SIZE);
#endif

    return true;
}
#endif

/*************************************************************************************************/
/*!
 *  \brief  Wait for BootRom to open up the BTSS RAM Memory space
 */
/*************************************************************************************************/
bool PalMcu2BtssIsBTSSMemoryReady(void)
{
  bool btss_memory_ready = false;
  volatile uint32_t mem_access;
  volatile uint32_t start, curr;
  uint32_t timeout = BL_MEM_ACCESS_GRANT_TIMEOUT_MS;
  uint32_t val = 0;

  curr = getTimeInMilliseconds();
  start = curr;

  /* Poll BootRom for BTSS memory locations readiness */
   while ( curr - start < timeout )
   {
	  k_msleep(HOST_BL_SHARED_REGN_POLLING_INTERVAL_MS);
      val = hw_reg_read(SHARED_REGN_ACCESS_TYPE_FIELD);
#ifdef CONFIG_BT_IPC_DEBUG
      LOG_INF("SHARED_REGN_ACCESS_TYPE_FIELD val: %8.8x", val);
#endif

      if ( val == MEM_ACCESS_GRANTED ) {
        btss_memory_ready = true;
#ifdef CONFIG_BT_IPC_DEBUG
        LOG_INF("btss_memory_ready is true");
#endif
        /* Stop Polling */
        break;
      }

      /* Update current time */
     curr = getTimeInMilliseconds();
   }

   return btss_memory_ready;
}

bool get_ipc_status(void)
{
  if ((hw_reg_read(SHARED_REGN_DOWNLOAD_STATUS_FIELD) == HOST_FW_DL_COMPLETE) && (hw_reg_read(SHARED_REGN_ACCESS_TYPE_FIELD) == MEM_ACCESS_GRANTED))
  {
    return true;
  }
  else 
  {
    return false;
  }
}

bool PalMcu2BtssSleep(void)
{
  uint32_t assoc_pwr_ctrl = 0;
  assoc_pwr_ctrl = hw_reg_read(MEMMAP_GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_ASOC_PWR_CTRL_OFFSET);
  assoc_pwr_ctrl &= ~ASOC_PWR_CTRL_SOC_SW_WAKE_REQ_BT_MASK;
  hw_reg_write((MEMMAP_GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_ASOC_PWR_CTRL_OFFSET), assoc_pwr_ctrl);
#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("Clearing BT wake request bit to put BT to sleep");
  LOG_INF("MCU_GBL_CFG_SEC_ASOC_PWR_CTRL_OFFSET SOC_SW_WAKE_REQ field %x",
  hw_reg_read_field((MEMMAP_GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_ASOC_PWR_CTRL_OFFSET), 
    MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__SOC_SW_WAKE_REQ_POS, MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__SOC_SW_WAKE_REQ_WIDTH));
  LOG_INF("MCU_STATE_REG_ADDR %x", hw_reg_read(MCU_STATE_REG_ADDR));
  LOG_INF("WL_STATE_REG_ADDR %x", hw_reg_read(WL_STATE_REG_ADDR));
  LOG_INF("BT_STATE_REG_ADDR %x", hw_reg_read(BT_STATE_REG_ADDR));
#endif
  return true;
}

bool PalMcu2BtssWake(void)
{
  uint32_t assoc_pwr_ctrl = 0;
  assoc_pwr_ctrl = hw_reg_read(MEMMAP_GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_ASOC_PWR_CTRL_OFFSET);
  assoc_pwr_ctrl |= ASOC_PWR_CTRL_SOC_SW_WAKE_REQ_BT_MASK;
  hw_reg_write((MEMMAP_GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_ASOC_PWR_CTRL_OFFSET) , assoc_pwr_ctrl);
#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("Setting BT wake request bit to wake up BT");
  LOG_INF("MCU_GBL_CFG_SEC_ASOC_PWR_CTRL_OFFSET SOC_SW_WAKE_REQ field %x",
  hw_reg_read_field((MEMMAP_GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_ASOC_PWR_CTRL_OFFSET), 
    MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__SOC_SW_WAKE_REQ_POS, MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__SOC_SW_WAKE_REQ_WIDTH));
  LOG_INF("MCU_STATE_REG_ADDR %x", hw_reg_read(MCU_STATE_REG_ADDR));
  LOG_INF("WL_STATE_REG_ADDR %x", hw_reg_read(WL_STATE_REG_ADDR));
  LOG_INF("BT_STATE_REG_ADDR %x", hw_reg_read(BT_STATE_REG_ADDR));
#endif
  return true;
}

void power_off_btss(void)
{
#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("power_off_btss");
#endif
  /* set 0 to BT_EN field/bit of GGC CSS_CTL register for BT Power OFF */
  hw_reg_write_field((MEMMAP_GGC_BASE_ADDRESS + GGC_REG_CSS_CTL_OFFSET), GGC_REG_CSS_CTL__BT_REG_EN_POS, GGC_REG_CSS_CTL__BT_REG_EN_WIDTH, 0x0);
  //GGC register base address - 0x59001000, GGC_REG_CSS_CTL_OFFSET - 0x0064
#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("GGC_REG_CSS_CTL %x",
  hw_reg_read_field((MEMMAP_GGC_BASE_ADDRESS + GGC_REG_CSS_CTL_OFFSET), GGC_REG_CSS_CTL__BT_REG_EN_POS, GGC_REG_CSS_CTL__BT_REG_EN_WIDTH));
#endif
}

void assert_btss(void)
{
#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("Assert BTSS");
#endif

  hw_reg_write_field((MEMMAP_GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_ASOC_PWR_CTRL_OFFSET), MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC1_CPU_STICKY_RST_POS,
                     MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC1_CPU_STICKY_RST_WIDTH, 0X1);
  DelayNOP(20000);  //TBD: This is working scenario, but need to check if this much delay is required in actual SOC
  hw_reg_write_field((MEMMAP_GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_ASOC_PWR_CTRL_OFFSET), MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC1_CPU_STICKY_RST_POS,
                     MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__ASOC1_CPU_STICKY_RST_WIDTH, 0X0);
}

void power_on_btss( void )
{
#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("power_on_btss");
#endif
  /* set 1 to BT_EN field/bit of GGC CSS_CTL register for BT Power ON */
  hw_reg_write_field((MEMMAP_GGC_BASE_ADDRESS + GGC_REG_CSS_CTL_OFFSET), GGC_REG_CSS_CTL__BT_REG_EN_POS, GGC_REG_CSS_CTL__BT_REG_EN_WIDTH, 0x1);
  //GGC register base address - 0x59001000, GGC_REG_CSS_CTL_OFFSET - 0x0064
#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("GGC_REG_CSS_CTL %x",
  hw_reg_read_field((MEMMAP_GGC_BASE_ADDRESS + GGC_REG_CSS_CTL_OFFSET), GGC_REG_CSS_CTL__BT_REG_EN_POS, GGC_REG_CSS_CTL__BT_REG_EN_WIDTH));
#endif
}

/*************************************************************************************************/
/*!
 *  \brief     Program MCU2CSS registers to map with BTSS memory
 */
/*************************************************************************************************/
void PalMcu2BtssMemoryMap(void)
{
  int mcu2bt_regionValid_pos = 4, mcu2_bt_regionValid_width=4;
  /*
   * Program MCU2CSS Registers for S10 BT RAM regions
   * BTSS S10 RAM address:0x0020 0000 Ref: https://synaptics.atlassian.net/wiki/spaces/WCD/pages/39066730839/SYNsyn765x+BT+Processor+Address+Map
   * In AXI Window Programming, Input: Source Addr: c0000000, Dest Addr: 00200000, Start Addr: C0000, End Addr: C00FF, Offset: 40200,
  */
  hw_reg_write_field((MEMMAP_GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_ASOC_PWR_CTRL_OFFSET), MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__SOC_SW_WAKE_REQ_POS,
                     MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__SOC_SW_WAKE_REQ_WIDTH, 0XFF);
  hw_reg_write_field((MEMMAP_GSC_BASE_ADDRESS + GSC_REG_MCU2CSS_REGIONS4_OFFSET), GSC_REG_MCU2CSS_REGIONS4__REGION_START4_POS,
                     GSC_REG_MCU2CSS_REGIONS4__REGION_START4_WIDTH, 0xC0000);
  hw_reg_write_field((MEMMAP_GSC_BASE_ADDRESS + GSC_REG_MCU2CSS_REGIONEND4_OFFSET), GSC_REG_MCU2CSS_REGIONEND4__REGION_END4_POS,
                     GSC_REG_MCU2CSS_REGIONEND4__REGION_END4_WIDTH, 0xC00FF);
  hw_reg_write_field((MEMMAP_GSC_BASE_ADDRESS + GSC_REG_MCU2CSS_REGIONO4_OFFSET), GSC_REG_MCU2CSS_REGIONO4__REGION_OFFSET4_POS,
                     GSC_REG_MCU2CSS_REGIONO4__REGION_OFFSET4_WIDTH, 0x40200);
  hw_reg_write_field((MEMMAP_GSC_BASE_ADDRESS + GSC_REG_MCU2CSS_REGIONV_OFFSET), mcu2bt_regionValid_pos, mcu2_bt_regionValid_width, 0x1); //Programming only BT window
#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("MCU2CSS Registers programming for S10 BT RAM: %x , %x , %x , %x",
    hw_reg_read_field((MEMMAP_GSC_BASE_ADDRESS + GSC_REG_MCU2CSS_REGIONV_OFFSET), GSC_REG_MCU2CSS_REGIONV__REGION_VALID_POS,
                      GSC_REG_MCU2CSS_REGIONV__REGION_VALID_WIDTH),
    hw_reg_read_field((MEMMAP_GSC_BASE_ADDRESS + GSC_REG_MCU2CSS_REGIONS4_OFFSET), GSC_REG_MCU2CSS_REGIONS4__REGION_START4_POS,
                      GSC_REG_MCU2CSS_REGIONS4__REGION_START4_WIDTH),
    hw_reg_read_field((MEMMAP_GSC_BASE_ADDRESS + GSC_REG_MCU2CSS_REGIONEND4_OFFSET), GSC_REG_MCU2CSS_REGIONEND4__REGION_END4_POS,
                      GSC_REG_MCU2CSS_REGIONEND4__REGION_END4_WIDTH),
    hw_reg_read_field((MEMMAP_GSC_BASE_ADDRESS + GSC_REG_MCU2CSS_REGIONO4_OFFSET), GSC_REG_MCU2CSS_REGIONO4__REGION_OFFSET4_POS,
                      GSC_REG_MCU2CSS_REGIONO4__REGION_OFFSET4_WIDTH));
  LOG_INF("MCU Global SEC register: %x",
    hw_reg_read_field((MEMMAP_GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_ASOC_PWR_CTRL_OFFSET), MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__SOC_SW_WAKE_REQ_POS,
                       MCU_GBL_CFG_SEC_ASOC_PWR_CTRL__SOC_SW_WAKE_REQ_WIDTH));
#endif
}

void PalBtss2McuMemoryMap(void)
{
  int bt2mcu_regionValid_pos = 4, bt2mcu_regionValid_width=4;

/*
 * RegV --> Corresponding Window Bitmap
 * RegS --> Source[22:12]
 * RegE --> S + (Size>>12)  or End[22:12]
 * RegO --> (Dest>>12) - Source[22:12]
 *
 * Eg: Map 1MB Region BT 0x01100000  to MCU  0x58012000
 * 1MB = 0xfffff
 * RegO = 0x58012 - 0x100 = 0x57f21
 * RegS = 0x100
 * RegE = 0x100 + (0xfffff >> 12) = 0x1ff
*/
  /*
   * Program CSS2MCU register to access SPK memory for BT
  */
 //	Map BTSS RAM 0x01100000[S60 - MCU Mapped memory] to MCU Control Register
  hw_reg_write_field((MEMMAP_GSC_BASE_ADDRESS + GSC_REG_CSS2MCU_REGIONS4_OFFSET), GSC_REG_CSS2MCU_REGIONS4__REGION_START4_POS,
                     GSC_REG_CSS2MCU_REGIONS4__REGION_START4_WIDTH, 0x100); // Map BT's 0x01100000 start address
  hw_reg_write_field((MEMMAP_GSC_BASE_ADDRESS + GSC_REG_CSS2MCU_REGIONEND4_OFFSET), GSC_REG_CSS2MCU_REGIONEND4__REGION_END4_POS,
                     GSC_REG_CSS2MCU_REGIONEND4__REGION_END4_WIDTH, 0x1FF); // Map 1MB space from start
  hw_reg_write_field((MEMMAP_GSC_BASE_ADDRESS + GSC_REG_CSS2MCU_REGIONO4_OFFSET), GSC_REG_CSS2MCU_REGIONO4__REGION_OFFSET4_POS,
                     GSC_REG_CSS2MCU_REGIONO4__REGION_OFFSET4_WIDTH, 0x57f21); // Map Secure Control Register
  hw_reg_write_field((MEMMAP_GSC_BASE_ADDRESS + GSC_REG_CSS2MCU_REGIONV_OFFSET), bt2mcu_regionValid_pos, bt2mcu_regionValid_width, 0x1); //Enabling only BT Window-4
#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("CSS2MCU Registers programming for SPK memory of MCU to BTSS: %x , %x , %x , %x",
    hw_reg_read_field((MEMMAP_GSC_BASE_ADDRESS + GSC_REG_CSS2MCU_REGIONV_OFFSET), GSC_REG_CSS2MCU_REGIONV__REGION_VALID_POS,
                      GSC_REG_CSS2MCU_REGIONV__REGION_VALID_WIDTH),
    hw_reg_read_field((MEMMAP_GSC_BASE_ADDRESS + GSC_REG_CSS2MCU_REGIONS4_OFFSET), GSC_REG_CSS2MCU_REGIONS4__REGION_START4_POS,
                      GSC_REG_CSS2MCU_REGIONS4__REGION_START4_WIDTH),
    hw_reg_read_field((MEMMAP_GSC_BASE_ADDRESS + GSC_REG_CSS2MCU_REGIONEND4_OFFSET), GSC_REG_CSS2MCU_REGIONEND4__REGION_END4_POS,
                      GSC_REG_CSS2MCU_REGIONEND4__REGION_END4_WIDTH),
    hw_reg_read_field((MEMMAP_GSC_BASE_ADDRESS + GSC_REG_CSS2MCU_REGIONO4_OFFSET), GSC_REG_CSS2MCU_REGIONO4__REGION_OFFSET4_POS,
                      GSC_REG_CSS2MCU_REGIONO4__REGION_OFFSET4_WIDTH));
#endif

  bt2mcu_regionValid_pos = 5;
  //Program Region-2[window 5] for BTSS(RAM:0x01000000) to access Non-Secure Mail box of MCU.
  hw_reg_write_field((MEMMAP_GSC_BASE_ADDRESS + GSC_REG_CSS2MCU_REGIONS5_OFFSET), GSC_REG_CSS2MCU_REGIONS5__REGION_START5_POS,
                     GSC_REG_CSS2MCU_REGIONS5__REGION_START5_WIDTH, 0x0); // Map BT's 0x01000000 start address
  hw_reg_write_field((MEMMAP_GSC_BASE_ADDRESS + GSC_REG_CSS2MCU_REGIONEND5_OFFSET), GSC_REG_CSS2MCU_REGIONEND5__REGION_END5_POS,
                     GSC_REG_CSS2MCU_REGIONEND5__REGION_END5_WIDTH, 0xFF); // Map 1MB space from start (0x0 + (0xfffff >> 12))
  hw_reg_write_field((MEMMAP_GSC_BASE_ADDRESS + GSC_REG_CSS2MCU_REGIONO5_OFFSET), GSC_REG_CSS2MCU_REGIONO5__REGION_OFFSET5_POS,
                     GSC_REG_CSS2MCU_REGIONO5__REGION_OFFSET5_WIDTH, 0x40014); //Map Non-Secure mailbox
  hw_reg_write_field((MEMMAP_GSC_BASE_ADDRESS + GSC_REG_CSS2MCU_REGIONV_OFFSET), bt2mcu_regionValid_pos, bt2mcu_regionValid_width, 0x1); //Enabling only BT Window-5
#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("CSS2MCU Registers programming for Non-secure Mailbox of MCU to BTSS: %x , %x , %x , %x",
    hw_reg_read_field((MEMMAP_GSC_BASE_ADDRESS + GSC_REG_CSS2MCU_REGIONV_OFFSET), GSC_REG_CSS2MCU_REGIONV__REGION_VALID_POS,
                      GSC_REG_CSS2MCU_REGIONV__REGION_VALID_WIDTH),
    hw_reg_read_field((MEMMAP_GSC_BASE_ADDRESS + GSC_REG_CSS2MCU_REGIONS5_OFFSET), GSC_REG_CSS2MCU_REGIONS5__REGION_START5_POS,
                      GSC_REG_CSS2MCU_REGIONS5__REGION_START5_WIDTH),
    hw_reg_read_field((MEMMAP_GSC_BASE_ADDRESS + GSC_REG_CSS2MCU_REGIONEND5_OFFSET), GSC_REG_CSS2MCU_REGIONEND5__REGION_END5_POS,
                      GSC_REG_CSS2MCU_REGIONEND5__REGION_END5_WIDTH),
    hw_reg_read_field((MEMMAP_GSC_BASE_ADDRESS + GSC_REG_CSS2MCU_REGIONO5_OFFSET), GSC_REG_CSS2MCU_REGIONO5__REGION_OFFSET5_POS,
                      GSC_REG_CSS2MCU_REGIONO5__REGION_OFFSET5_WIDTH));
#endif
}

#ifdef CONFIG_BT_IPC_DEBUG
void memory_dump(uint32_t address, uint32_t length)
{
    uint8_t *ptr = (uint8_t *)address;
    LOG_INF("Memory dump from address 0x%08X for %u bytes:", address, length);

    for (uint32_t i = 0; i < length; i++) {
        LOG_INF("0x%02X ", *(ptr+i));
        // Optional: print 16 bytes per line
        if ((i + 1) % 16 == 0)
            LOG_INF("");
    }
    LOG_INF("\n");
}
#endif

//Temporarily disabling FW Downloading using Flash file since it takes around ~16hr to validate in Veloce.
#if FW_PATCH_DOWNLOAD_FLASH_FILESYS == true
/*************************************************************************************************/
/*!
 *  \brief     Download BT FW file to BTSS memory
 *   This function uses Flash File system APIs to read the BT FW file from flash and write it to BTSS RAM
 */
/*************************************************************************************************/
bool PalMcu2BtssFWDownload(void)
{
  /*
    * Download BT FW File along with BT Certificate bin to fixed memory locations for secure Boot
    * Download only BT FW File to fixed memory locations for non secure Boot
    */

  //Assumption: BT FW file is added to flash file system at File ID 0x1000
  uint32_t bt_fw_file_id = 0x1000;
  uint32_t bt_fw_file_handle;

  uint32_t MetaHeaderLength = 0;  //Size of entire Meta header
  uint32_t MetaHeaderAddress = 0;  //Address where this Meta header will be stored in BTSS RAM
  uint8_t  MetaHeaderSignature[8] = {0};
  uint8_t  *metaHeaderData;
  uint8_t numberOfSections;

  uint32_t position = 0;

  uint8_t sectionLoop = 0;
  uint32_t sectionLength = 0;
  uint32_t sectionAddress = 0;
 LOG_INF("FW download flash FILESYS");
#ifdef CONFIG_BT_SECURE_BOOT
/*
  * Download BT CERT file to BTSS memory for secure Boot
  * Download skipped for non secure Boot
  * Assumption: BT CERT file is added to flash file system at File ID 0x1001 
*/
  uint32_t bt_cert_file_id = 0x1001;
  uint32_t bt_cert_file_handle;
  // uint32_t bt_cert_fsize;
  int bt_cert_fsize;

/*
  * Download BL2[Boot loader-2] file to BTSS memory for secure Boot patch.
  * Download skipped for non secure Boot
  * Assumption: BL2 file is added to flash file system at File ID 0x1002
*/
  uint32_t bl2_file_id = 0x1002;
  uint32_t bl2_file_handle;
  // uint32_t bl2_fsize;
  int bl2_fsize;
#endif

  // Open the FW File from the flash file system.
	bt_fw_file_handle = file_mnt_open(bt_fw_file_id);
	if(bt_fw_file_handle < 0 )
	{
#ifdef CONFIG_BT_IPC_DEBUG
		LOG_INF("BT FW File mount failed, file-id %x bt_fw_file_handle=%d", bt_fw_file_id, bt_fw_file_handle);
#endif
		return false;
	}
	else
	{
#ifdef CONFIG_BT_IPC_DEBUG
		LOG_INF("BT FW file open success file-id %x bt_fw_file_handle=%d", bt_fw_file_id, bt_fw_file_handle);
#endif
  	}

  //Read Meta header length, Address, Signature
  file_read(bt_fw_file_handle, &MetaHeaderLength, sizeof(uint32_t));
  file_read(bt_fw_file_handle, &MetaHeaderAddress, sizeof(uint32_t));
  file_read(bt_fw_file_handle, MetaHeaderSignature, sizeof(MetaHeaderSignature));

  //Calculate number of sections present in BT FW file using Meta header
  numberOfSections = (MetaHeaderLength - MetaLengthAddressSignatureSize) / MetaSectionSize;

//#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("PalMcu2BtssFWDownload MetaHeaderLength:%d, MetaHeaderAddress:0x%08X, numberOfSections:%d", MetaHeaderLength, MetaHeaderAddress, numberOfSections);
//#endif

  //write the MetaHeaderAddress to BTSS
  hw_reg_write(BTSS_FW_METAHEADER_LOCATION, MetaHeaderAddress);
//#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("BTSS_FW_METAHEADER_LOCATION reg: %8.8x", hw_reg_read(BTSS_FW_METAHEADER_LOCATION));
//#endif

  //Add the offset to map from MCU
  MetaHeaderAddress =  0xC0000000 | (MetaHeaderAddress & 0xFFFFF);
//#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("MetaHeaderAddress after offset addition: 0x%08X", MetaHeaderAddress);
//#endif

  //Allocate temporary memory for Meta header data
  metaHeaderData = (uint8_t *)malloc(MetaHeaderLength);
  if (!metaHeaderData) {
      perror("Memory allocation failed");
      file_close(bt_fw_file_handle);
      return false;
  }

  //Read Meta header of MetaHeaderLength from the begining of the BT FW file.
  file_seek_read(bt_fw_file_handle, metaHeaderData, 0, MetaHeaderLength);

  //write the meta header in BTSS RAM location i.e MetaHeaderAddress
  memcpy((void*) MetaHeaderAddress, metaHeaderData, MetaHeaderLength);

#ifdef CONFIG_BT_IPC_DEBUG
  //LOG_INF("Retrieve BTFW file Meta header from S10:");
  //memory_dump(MetaHeaderAddress, MetaHeaderLength);
#endif

  //Skip Meta length-4 bytes, Meta address-4 bytes, Meta Signature- 8 bytes
  position += MetaLengthAddressSignatureSize;

  // Loop through sections, read the contents from FW File and write it in BTSS RAM
  while (sectionLoop < numberOfSections)
  {
    sectionLoop++;
    // Read sectionLength and sectionAddress from header buffer
    memcpy(&sectionLength, metaHeaderData + position, sizeof(uint32_t));
    memcpy(&sectionAddress, metaHeaderData + position + 4, sizeof(uint32_t));

//#ifdef CONFIG_BT_IPC_DEBUG
    LOG_INF("PalMcu2BtssFWDownload sectionLoop:%d, sectionLength:%d, sectionAddress:0x%08X\n", sectionLoop, sectionLength, sectionAddress);
//#endif
//This #if block handles MCU Crash while accessing BTFW file section address that are not word aligned
//TBD: Modifying section address as per word alignment should be done in BTSS FW patch generation not in MCU.
//TBD: In RAM based approach, this has been reverted, re-check!!
#if 1
    if ((sectionAddress % 4) == 0)
    {
#ifdef CONFIG_BT_IPC_DEBUG
        LOG_INF("sectionAddress aligned\n");
#endif
    }
    else
    {
#ifdef CONFIG_BT_IPC_DEBUG
        LOG_INF("sectionAddress not aligned\n");
#endif
        //MCU updating section address fixes crash due to address alignment but it is right BTSS updating word aligned section address in FW file.
        sectionAddress = (sectionAddress + 3) & ~0x03;
#ifdef CONFIG_BT_IPC_DEBUG
        LOG_INF("New sectionAddress:0x%08X\n", sectionAddress);
#endif
        //TBD: return as error?
    }
#endif
      sectionAddress =  0xC0000000 | (sectionAddress & 0xFFFFF);
#ifdef CONFIG_BT_IPC_DEBUG
      LOG_INF("sectionAddress after offset addition: 0x%08X", sectionAddress);
#endif

      //Below code uses DAX flash file API to read from FW file & directly wrie to RAM without malloc.
      {
          uint8_t *sectionPositionPtr = (uint8_t *)sectionAddress;
          //Divide section length into small chunks eg:1000 bytes
          int numberOfChunks = (sectionLength + CHUNK_SIZE -1) / CHUNK_SIZE;
#ifdef CONFIG_BT_IPC_DEBUG
          LOG_INF("numberOfChunks:%d", numberOfChunks);
#endif
          for (int i=0; i<numberOfChunks; i++)
          {
            uint32_t bytesToRead = CHUNK_SIZE;

            // If last chunk and less than CHUNK_SIZE bytes remaining
            if ((i + 1) * CHUNK_SIZE > sectionLength) {
                bytesToRead = sectionLength - i * CHUNK_SIZE;
            }
            file_read(bt_fw_file_handle, sectionPositionPtr, bytesToRead);
            sectionPositionPtr += bytesToRead;
          }
#ifdef CONFIG_BT_IPC_DEBUG
             //LOG_INF("Retrieve BTFW file %d.section from S10:", sectionLoop);
             //memory_dump(sectionAddress, sectionLength);
#endif
      }

      // Move to next section in meta header
      position += MetaSectionSize;
  }

  free(metaHeaderData);
  file_close(bt_fw_file_handle);

 //If BT secure boot supported
#ifdef CONFIG_BT_SECURE_BOOT
  // Open the BT CERT File from the flash file system.
	bt_cert_file_handle = file_mnt_open(bt_cert_file_id);
	if(bt_cert_file_handle < 0 )
	{
#ifdef CONFIG_BT_IPC_DEBUG
		LOG_INF("BT CERT File mount failed, file-id %x bt_cert_file_handle=%d\n", bt_cert_file_id, bt_cert_file_handle);
#endif
		return false;
	}
	else
	{
#ifdef CONFIG_BT_IPC_DEBUG
		LOG_INF("BT CERT file open success file-id %x bt_cert_file_handle=%d\n", bt_cert_file_id, bt_cert_file_handle);
#endif
  }

  file_size(bt_cert_file_handle, &bt_cert_fsize);

#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("BT CERT file size:%d bytes\n", bt_cert_fsize);
#endif

  //Below code uses DAX flash file API to read from BT security file & directly wrie to RAM without malloc.
  {
      //Divide file length into of small chunks eg:1000 bytes
      int numberOfChunks = (bt_cert_fsize + CHUNK_SIZE - 1) / CHUNK_SIZE;
      uint8_t *readAtMemoryAddr = BTSS_CERT_MEMORY_ADDRESS;
      uint32_t bytesToRead = CHUNK_SIZE;

#ifdef CONFIG_BT_IPC_DEBUG
      LOG_INF("numberOfChunks:%d\n", numberOfChunks);
#endif

      for (int i=0; i<numberOfChunks; i++)
      {
        // If last chunk and less than CHUNK_SIZE bytes remaining
        if ((i + 1) * CHUNK_SIZE > bt_cert_fsize) {
            bytesToRead = bt_cert_fsize - i * CHUNK_SIZE;
        }
        file_read(bt_cert_file_handle, readAtMemoryAddr, bytesToRead);

        readAtMemoryAddr += bytesToRead;
      }
#ifdef CONFIG_BT_IPC_DEBUG
        //LOG_INF("Retrieve BT CERT file from S10:\n", sectionLoop);
        //memory_dump((uint32_t)BTSS_CERT_MEMORY_ADDRESS, bt_cert_fsize);
#endif
  }
	file_close(bt_cert_file_handle);

  // Open the BL2 File from the flash file system.
  bl2_file_handle = file_mnt_open(bl2_file_id);
  if(bl2_file_handle < 0 )
  {
#ifdef CONFIG_BT_IPC_DEBUG
    LOG_INF("BL2 File mount failed, file-id %x bl2_file_handle=%d", bl2_file_id, bl2_file_handle);
#endif
    return false;
  }
  else
  {
#ifdef CONFIG_BT_IPC_DEBUG
    LOG_INF("BL2 file open success file-id %x bl2_file_handle=%d", bl2_file_id, bl2_file_handle);
#endif
  }
  file_size(bl2_file_handle, &bl2_fsize);
#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("BL2 file size:%d bytes", bl2_fsize);
#endif
  //Below code uses DAX flash file API to read from BL2 file & directly wrie to RAM without malloc.
  {
      //Divide file length into of small chunks eg:1000 bytes
      int numberOfChunks = (bl2_fsize + CHUNK_SIZE - 1) / CHUNK_SIZE;
      uint8_t *readAtMemoryAddr = BL2_MEMORY_ADDRESS;
      uint32_t bytesToRead = CHUNK_SIZE;

#ifdef CONFIG_BT_IPC_DEBUG
      LOG_INF("numberOfChunks:%d", numberOfChunks);
#endif

      for (int i=0; i<numberOfChunks; i++)
      {
        // If last chunk and less than CHUNK_SIZE bytes remaining
        if ((i + 1) * CHUNK_SIZE > bl2_fsize) {
            bytesToRead = bl2_fsize - i * CHUNK_SIZE;
        }
        file_read(bl2_file_handle, readAtMemoryAddr, bytesToRead);

        readAtMemoryAddr += bytesToRead;
      }
#ifdef CONFIG_BT_IPC_DEBUG
         //LOG_INF("Retrieve BL2 file from S10:", sectionLoop);
         //memory_dump((uint32_t)BL2_MEMORY_ADDRESS, bl2_fsize);
#endif
  }
  file_close(bl2_file_handle);
#endif
  return true;
}
#endif

// FW patch Download using RAM based [static byte array] approach.
#if FW_PATCH_DOWNLOAD_RAM == true
uint8_t btfw_patchfile[] = 
#ifdef CONFIG_BT_SECURE_BOOT
#error "Secure BT firmware RAM image is not provided"
#else
{
  //Convert BTSS non secure meta file to binary / byte array & keep in this place.

};
#endif
#endif

// Function implementation is conditional on having a valid firmware data source
#if (FW_PATCH_DOWNLOAD_FLASH_FIXED_LOCATION == true) || (FW_PATCH_DOWNLOAD_RAM == true)

/************************************************************************************************/
/*!
 *  \brief     Download BT FW file to BTSS memory
 *   This function reads BT FW patch file from either:
 *   - Static array (btfw_patchfile) when FW_PATCH_DOWNLOAD_FLASH_RAM is enabled.
 *   - Fixed flash location (0x38600000) when FW_PATCH_DOWNLOAD_FLASH_FIXED_LOCATION is enabled.
 *   The btfw_patchfile variable points to the appropriate source based on configuration.
 */
/*************************************************************************************************/
bool PalMcu2BtssFWDownload(void)
{
  uint32_t MetaHeaderLength = 0;  //Size of entire Meta header
  uint32_t MetaHeaderAddress = 0;  //Address where this Meta header will be stored in BTSS RAM
  uint8_t  MetaHeaderSignature[8] = {0};
  uint8_t  *metaHeaderData;
  uint8_t  numberOfSections = 0;

  // Ignore the first 20 bytes of the btfw_patchfile
  const uint32_t baseOffset = 20;
  uint32_t position = baseOffset;

  uint8_t  sectionLoop = 0;
  uint32_t sectionLength = 0;
  uint32_t sectionAddress = 0;

  //Read Meta header length, Address, Signature
  memcpy(&MetaHeaderLength, btfw_patchfile + position, sizeof(uint32_t));
  position += sizeof(uint32_t);
  memcpy(&MetaHeaderAddress, btfw_patchfile + position, sizeof(uint32_t));
  position += sizeof(uint32_t);
  memcpy(MetaHeaderSignature, btfw_patchfile + position, sizeof(MetaHeaderSignature));
  position += sizeof(MetaHeaderSignature);
  //Calculate number of sections using Meta header
  numberOfSections = (MetaHeaderLength - MetaLengthAddressSignatureSize) / MetaSectionSize;

//#ifdef CONFIG_BT_IPC_DEBUG
#if FW_PATCH_DOWNLOAD_RAM == true
  LOG_INF("size of btfw_patchfile:%d \n", sizeof(btfw_patchfile));
#endif
  LOG_INF("PalMcu2BtssFWDownload MetaHeaderLength:%d, MetaHeaderAddress:0x%08X, numberOfSections:%d\n", MetaHeaderLength, MetaHeaderAddress, numberOfSections);
//#endif

  //write the MetaHeaderAddress to BTSS
  hw_reg_write(BTSS_FW_METAHEADER_LOCATION, MetaHeaderAddress);
#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("BTSS_FW_METAHEADER_LOCATION reg: %8.8x", hw_reg_read(BTSS_FW_METAHEADER_LOCATION));
#endif

  //Add the offset to map from MCU
  MetaHeaderAddress =  0xC0000000 | (MetaHeaderAddress & 0xFFFFF);
#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("MetaHeaderAddress after offset addition: 0x%08X", MetaHeaderAddress);
#endif

  metaHeaderData = (uint8_t *)malloc(MetaHeaderLength);
  if(!metaHeaderData)
  {
#ifdef CONFIG_BT_IPC_DEBUG
    LOG_INF("memory allocation failed");
#endif
    return false;
  }

  //Read Meta header of MetaHeaderLength from the begining of the btfw_patchfile.
  memcpy(metaHeaderData, btfw_patchfile + baseOffset , MetaHeaderLength);

  //write the meta header in BTSS RAM location i.e MetaHeaderAddress
  memcpy((void *)MetaHeaderAddress, metaHeaderData, MetaHeaderLength);

#ifdef CONFIG_BT_IPC_DEBUG
  //LOG_INF("Retrieve BTFW file Meta header from S10:");
  //memory_dump(MetaHeaderAddress, MetaHeaderLength);
#endif

  uint32_t sectiondataOffset = baseOffset + MetaHeaderLength; // section data starts after the 20-byte skip + meta header
  // After copying metaHeaderData
  position = MetaLengthAddressSignatureSize; // relative to metaHeaderData now
  // Loop through sections, read the contents from data source and write it in BTSS RAM
  while (sectionLoop < numberOfSections)
  {
    sectionLoop++;
    // Read sectionLength and sectionAddress from header buffer
    memcpy(&sectionLength, metaHeaderData + position, sizeof(uint32_t));
    position += sizeof(uint32_t);
    memcpy(&sectionAddress, metaHeaderData + position, sizeof(uint32_t));
    position += sizeof(uint32_t);
#ifdef CONFIG_BT_IPC_DEBUG
    LOG_INF("PalMcu2BtssFWDownload sectionLoop:%d, sectionLength:%d, sectionAddress:0x%08X", sectionLoop, sectionLength, sectionAddress);
#endif

    sectionAddress =  0xC0000000 | (sectionAddress & 0xFFFFF);
#ifdef CONFIG_BT_IPC_DEBUG
    LOG_INF("sectionAddress after offset addition: 0x%08X", sectionAddress);
#endif
  // Write section data to BTSS RAM address stored in section address
    {
      volatile uint8_t *dst8 = (volatile uint8_t *)sectionAddress;
      //Advance by sectiondataOffset bytes from the start of the patch file.
      uint8_t const *src8 = (uint8_t const *)(btfw_patchfile + sectiondataOffset);
      for (uint32_t i = 0; i < sectionLength; ++i) {
        dst8[i] = src8[i];
      }
    }
    sectiondataOffset += sectionLength;
#ifdef CONFIG_BT_IPC_DEBUG
    LOG_INF("sectiondataOffset:%d",sectiondataOffset);
    //LOG_INF("Retrieve BTFW file %d.section from S10:", sectionLoop);
    //memory_dump(sectionAddress, sectionLength);
#endif
  }

  free(metaHeaderData);

#if (FW_PATCH_DOWNLOAD_FLASH_FIXED_LOCATION == true)
#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("Total meta file size read: %d bytes (header: %d bytes + sections: %d bytes)", sectiondataOffset, MetaHeaderLength, (sectiondataOffset - MetaHeaderLength));
#endif
#endif

  return true;
}

#endif  // Close: (FW_PATCH_DOWNLOAD_FLASH_FIXED_LOCATION == true) || (FW_PATCH_DOWNLOAD_RAM == true)

/*************************************************************************************************/
/*!
 *  \brief      BTSS firmware download completed, update BOOT ROM
 */
/*************************************************************************************************/
void PalMcuFwDlCompletedUpdateBootROM(void)
{
  hw_reg_write(SHARED_REGN_DOWNLOAD_STATUS_FIELD, HOST_FW_DL_COMPLETE);

#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("SHARED_REGN_DOWNLOAD_STATUS_FIELD reg: %8.8x\n", hw_reg_read(SHARED_REGN_DOWNLOAD_STATUS_FIELD));
#endif
  return;
}

/*******************************************************************************
 * bthost_translate_bl_addr
 *
 * Translate a BTSS dongle-side RAM address (e.g. 0x002XXXXX) to the
 * MCU-visible address via the MCU2CSS AXI window.
 *
 * The MCU2CSS window-4 maps:
 *   MCU  0xC0000000 .. 0xC00FFFFF  →  BTSS 0x00200000 .. 0x002FFFFF
 *
 * So:  host_addr = 0xC0000000 | (bl_addr & 0x000FFFFF)
 ******************************************************************************/
static uint32_t bthost_translate_bl_addr(uint32_t bl_addr)
{
    return 0xC0000000 | (bl_addr & 0x000FFFFF);
}

/*******************************************************************************
 * bthost_read_bl_log_buffer
 *
 * Reads the BL console ring buffer.  Handles wrap-around.
 * Appends new data to host_buf at offset *host_buf_used.
 *
 ******************************************************************************/
static bool bthost_read_bl_log_buffer(uint32_t cons_addr,
                                      bt_bl_console_t *cons,
                                      uint8_t *host_buf,
                                      uint32_t *host_buf_used)
{
    uint32_t index;
    uint32_t log_header_addr;
    uint32_t read_addr;
    uint32_t read_bytes;
    uint32_t space_left;

    if (cons_addr == 0) {
        LOG_INF("[BT-BL] Console address is zero");
        return false;
    }

    /* Read the log header struct from BL RAM.
     * Located at: cons_addr + HND_CONS_LOG_OFFSET */
    log_header_addr = bthost_translate_bl_addr(cons_addr + HND_CONS_LOG_OFFSET);

    /* Use readl() for safe single-word volatile reads */
    cons->log.buf      = readl(log_header_addr);
    cons->log.buf_size = readl(log_header_addr + 4);
    cons->log.idx      = readl(log_header_addr + 8);

    index = cons->log.idx;

    /* First time: capture ring buffer address and size */
    if (!cons->buf_inited) {
        cons->bufsize  = cons->log.buf_size;
        cons->buf_addr = bthost_translate_bl_addr(cons->log.buf);
        cons->last     = 0;
        cons->buf_inited = true;

        /* Validate — if BL hasn't initialized the struct yet, values will be
         * 0x00000000 or 0xFFFFFFFF */
        if (cons->bufsize == 0 || cons->bufsize > 0x10000 ||
            cons->log.buf == 0 || cons->log.buf == 0xFFFFFFFF) {
            LOG_INF("[BT-BL] Console buffer not ready yet: buf=0x%08X size=0x%x idx=0x%x",
                   (unsigned)cons->log.buf,
                   (unsigned)cons->bufsize,
                   (unsigned)index);
            cons->buf_inited = false;  /* Reset so we retry next time */
            return true;  /* Not an error — just not ready yet */
        }

#ifdef CONFIG_BT_IPC_DEBUG
        LOG_INF("[BT-BL] Console ring buf addr=0x%08X (host=0x%08X) size=%u",
               (unsigned)cons->log.buf,
               (unsigned)cons->buf_addr,
               (unsigned)cons->bufsize);
#endif
    }

    /* No new data? */
    if (index == cons->last) {
        return true;  /* Not an error, just nothing new */
    }

    /* Protect against corrupt index */
    if (index > cons->bufsize) {
        LOG_INF("[BT-BL] Console index corrupted: idx=%u bufsize=%u",
               (unsigned)index, (unsigned)cons->bufsize);
        return false;
    }

    /* Copy from ring buffer using word-aligned reads */
    #define COPY_TO_HOST_BUF(src_addr, nbytes) do {                         \
        uint32_t _nb = (nbytes);                                            \
        uint32_t _src = (src_addr);                                         \
        space_left = BL_LOG_MAX_SIZE - *host_buf_used;                      \
        if (_nb > space_left) _nb = space_left;                             \
        if (_nb > 0) {                                                      \
            /* Word-aligned copy to avoid AXI bus issues */                  \
            uint32_t _i;                                                    \
            for (_i = 0; _i < _nb; _i += 4) {                              \
                uint32_t _word = readl(_src + _i);                          \
                uint32_t _copy = (_nb - _i >= 4) ? 4 : (_nb - _i);         \
                memcpy(host_buf + *host_buf_used + _i, &_word, _copy);      \
            }                                                               \
            *host_buf_used += _nb;                                          \
        }                                                                   \
    } while (0)

    if (index > cons->last) {
        /*
         * No wrap-around:
         *   [0]...[last]====[index]...[bufsize-1]
         *          ^^^^^^^^^^^^
         *           new data
         */
        read_addr  = cons->buf_addr + cons->last;
        read_bytes = index - cons->last;
        COPY_TO_HOST_BUF(read_addr, read_bytes);
    } else {
        /*
         * Wrap-around:
         *   [0]==[index]......[last]====[bufsize-1]
         *    ^^^^                  ^^^^^^^^^^^^^^^^^^
         *   chunk2                     chunk1
         */
        /* Chunk 1: last → end of buffer */
        read_addr  = cons->buf_addr + cons->last;
        read_bytes = cons->bufsize - cons->last;
        COPY_TO_HOST_BUF(read_addr, read_bytes);

        /* Chunk 2: start of buffer → index */
        read_addr  = cons->buf_addr;
        read_bytes = index;
        COPY_TO_HOST_BUF(read_addr, read_bytes);
    }

    #undef COPY_TO_HOST_BUF

    cons->last = index;
    return true;
}

/*******************************************************************************
 * bthost_print_console_from_buffer
 *
 * Print accumulated BL console output line-by-line, prefixed with "BT_BL_CONSOLE:".
 *
 ******************************************************************************/
static void bthost_print_console_from_buffer(const uint8_t *buffer,
                                             uint32_t length)
{
    const char *end        = (const char *)buffer + length;
    const char *line_start = (const char *)buffer;
    const char *newline;

    if (length == 0)
        return;

    while (line_start < end) {
        newline = memchr(line_start, '\n', (size_t)(end - line_start));

        if (newline && newline < end) {
            LOG_INF("BT_BL_CONSOLE: %.*s",
                   (int)(newline - line_start), line_start);
            line_start = newline + 1;
        } else {
            /* Print remainder without trailing newline */
            LOG_INF("BT_BL_CONSOLE: %.*s",
                   (int)(end - line_start), line_start);
            break;
        }
    }
}

/* Minimum 1 tick delay to guarantee FreeRTOS context switch and tick advance */
#define BL_POLL_DELAY_TICKS   1//(pdMS_TO_TICKS(10) > 0 ? pdMS_TO_TICKS(10) : 1)

/*******************************************************************************
 * bthost_read_bl_cons_log
 *
 * 4-way handshake with BTSS bootloader to retrieve console logs.
 *
 *
 *   Host                  SHARED_BL_CONSOLE_REG        Bootloader
 *                         +-------------------+
 *   poll for value  <---  | BL_NO_UPDATE (0)  |  <---  initial state
 *                         +-------------------+
 *   poll for value  <---  | <cons_addr>       |  <---  BL writes console addr
 *   save cons_addr        +-------------------+
 *   write ack       --->  | HOST_RXED_CONS_ADDR| --->  BL sees ack, continues
 *                         +-------------------+
 *   read log buf    <---  | HOST_RXED_CONS_ADDR|       (host polls & reads)
 *                         +-------------------+
 *   read final      <---  | END_OF_BL_LOGS    |  <---  BL done logging
 *   write ack       --->  | HOST_LOGS_PROCESSED| --->  BL cleans up
 *                         +-------------------+
 *
 ******************************************************************************/
//static  //zhiwei
static void bthost_read_bl_cons_log(void)
{
    uint32_t timeout = BL_CONS_LOG_TIMEOUT_MS;
    volatile uint32_t cons_reg_msg = 0;
    uint32_t stop_logging = 0;
    uint32_t filled_cons_addr = 0;
    uint32_t cons_addr = 0;
    uint32_t start, curr;
    bool     ret;

    /* Host-side accumulation buffer */
    uint8_t *cons_buf_ptr = NULL;
    uint32_t host_buf_used = 0;

    /* Console state tracker */
    bt_bl_console_t cons;
    memset(&cons, 0, sizeof(cons));

    cons_buf_ptr = (uint8_t *)malloc(BL_LOG_MAX_SIZE);
    if (cons_buf_ptr == NULL) {
        LOG_INF("[BT-BL] Failed to allocate %d bytes for console log buffer",
               BL_LOG_MAX_SIZE);
        return;
    }
    memset(cons_buf_ptr, 0, BL_LOG_MAX_SIZE);

    start = curr = getTimeInMilliseconds();

#ifdef CONFIG_BT_IPC_DEBUG
    LOG_INF("[BT-BL] Waiting for bootloader console logs...");
#endif

    while (!stop_logging) {

        curr = getTimeInMilliseconds();

        /* Timeout guard */
        if ((curr - start) > timeout) {
            LOG_INF("[BT-BL] Console log read timed out after %u ms",
                   (unsigned)timeout);
            stop_logging = 1;
            break;
        }

        /* Read the console register (memory-mapped, direct read) */
        cons_reg_msg = hw_reg_read(SHARED_BL_CONSOLE_REG_ADDR);

        switch (cons_reg_msg) {

        case BL_NO_UPDATE:
            /* BL hasn't written anything yet — keep polling */
            k_msleep(BL_POLL_DELAY_TICKS);
            continue;

        case HOST_RXED_CONS_ADDR:
        /*
        Issue: DUT hang, while trying to read BL console logs of Secure BTSS [BL Logs Enabled]
        Analysis: readl() can still hang forever if the BL never initializes RAM region. The readl() is a
        volatile pointer dereference — if the AXI slave doesn't respond, the ARM Cortex-M55 will
        stall indefinitely (no bus timeout on this SoC).
        Safe Solution: Don't read from the console buffer address at ALL until END_OF_BL_LOGS is received.
        This guarantees BL has finished writing.
        */
            k_msleep(BL_POLL_DELAY_TICKS);
            break;

        case END_OF_BL_LOGS:
            /*
             * Bootloader is done logging.
             * Do one final read to pick up any remaining data.
             */
            LOG_INF("[BT-BL] Bootloader signaled END_OF_BL_LOGS");

            if (filled_cons_addr) {
                ret = bthost_read_bl_log_buffer(cons_addr, &cons,
                                                cons_buf_ptr, &host_buf_used);
                if (!ret)
                    LOG_INF("[BT-BL] Warning: final log buffer read failed");
            }

            /* Acknowledge to bootloader */
            hw_reg_write(SHARED_BL_CONSOLE_REG_ADDR, HOST_LOGS_PROCESSED);

            stop_logging = 1;
            break;

        default:
            /*
             * Any other value is the console struct address written by BL.
             * This happens once — save the address and acknowledge.
             */
            if (!filled_cons_addr) {
                cons_addr = cons_reg_msg;
                filled_cons_addr = 1;

                LOG_INF("[BT-BL] BL console address: 0x%08X",
                       (unsigned)cons_addr);

                /* Acknowledge receipt of console address */
                hw_reg_write(SHARED_BL_CONSOLE_REG_ADDR, HOST_RXED_CONS_ADDR);
            }
            k_msleep(BL_POLL_DELAY_TICKS);
            break;
        }
    }

    /* Print all accumulated logs */
    if (host_buf_used > 0) {
        bthost_print_console_from_buffer(cons_buf_ptr, host_buf_used);
    }

    if (stop_logging && cons_reg_msg == END_OF_BL_LOGS) {
        LOG_INF("[BT-BL] Bootloader console done (read %u bytes)",
               (unsigned)host_buf_used);
    } else if (host_buf_used == 0) {
        LOG_INF("[BT-BL] No bootloader console logs received");
    }

    free(cons_buf_ptr);
}

/*************************************************************************************************/
/*!
 *  \brief     Copy OTP Memory from MCU to BTSS S10 RAM
 */
/*************************************************************************************************/
#define BTSS_OTP_MEMORY_ADDRESS ((uint8_t *)0x200C00)
#define MCU_OTP_AUTOLOAD_REGION_ADDRESS ((uint8_t *)0x40010400)
#define MCU_OTP_BTSW_REGION_NONSECURE_ADDRESS ((uint8_t *)0x40010D00)

#define MCU_OTP_AUTOLOAD_REGION_SIZE 32 //256bits or 32Bytes
#define MCU_OTP_BTSW_REGION_NONSECURE_SIZE 512 //4096bits or 512Bytes
void PalMcu2Btss_CopyOtpMemorytoBTSS(void)
{
  uint8_t *writeAtMemoryAddr = BTSS_OTP_MEMORY_ADDRESS;

  memcpy(writeAtMemoryAddr, MCU_OTP_AUTOLOAD_REGION_ADDRESS, MCU_OTP_AUTOLOAD_REGION_SIZE);
  writeAtMemoryAddr += MCU_OTP_AUTOLOAD_REGION_SIZE;  
  memcpy(writeAtMemoryAddr, MCU_OTP_BTSW_REGION_NONSECURE_ADDRESS, MCU_OTP_BTSW_REGION_NONSECURE_SIZE);
}

/*************************************************************************************************/
/*!
 *  \brief      Interrupt handler to handle ble2mcu_intr from BTSS for Handshake on Boot completion
 */
/*************************************************************************************************/
uint32_t intr_counter=0;
void PalMcuBTSS_BTSSBoot_Ble2mcu_Intr_hander(void)
{
  uint32_t reg_EM_BLE2MCU;

  intr_counter++;

  //Disable NVIC Interrupt
  NVIC_DisableIRQ(MCU_IRQ_ble_0);

  reg_EM_BLE2MCU = hw_reg_read_field((MEMMAP_GGC_BASE_ADDRESS + GGC_REG_EM_BLE2MCU_INTSTS_OFFSET),
                    GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT0_POS, 8);  //width --> 8bit

  if (reg_EM_BLE2MCU & (1 << 0))  //if 0th bit is set
  {
    LOG_INF("boot valid");
  //Clear BLE Interrupt Source
  hw_reg_write_field((MEMMAP_GGC_BASE_ADDRESS + GGC_REG_EM_BLE2MCU_INTSTS_OFFSET),
                  GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT0_POS, GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT0_WIDTH, 0x1);

    // PalMcu2Btss_CopyOtpMemorytoBTSS(); //TBD: commenting for now, Since address are not valid

  }
  else if (reg_EM_BLE2MCU & (1 << 1))  //if 1st bit is set
  {

    pal_ble2mcu_intr_Handler();
    //Clear BLE Interrupt Source
    hw_reg_write_field((MEMMAP_GGC_BASE_ADDRESS + GGC_REG_EM_BLE2MCU_INTSTS_OFFSET),
                    GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT1_POS, GGC_REG_EM_BLE2MCU_INTSTS__BLE2MCU_INT1_WIDTH, 0x1);
  }
  else
  {
    LOG_INF("Invalid");
  }

  //Mask the interrupt by setting 1(EM_BLE2MCU_INTMASK)
  hw_reg_write_field((MEMMAP_GGC_BASE_ADDRESS + GGC_REG_EM_BLE2MCU_INTMASK_OFFSET),
                  GGC_REG_EM_BLE2MCU_INTMASK__BLE2MCU_INTMASK_POS, GGC_REG_EM_BLE2MCU_INTMASK_SIZE, 0x1);  //width --> 8bit->32bit?

  //Renable the Mask by setting 0
  hw_reg_write_field((MEMMAP_GGC_BASE_ADDRESS + GGC_REG_EM_BLE2MCU_INTMASK_OFFSET),
                  GGC_REG_EM_BLE2MCU_INTMASK__BLE2MCU_INTMASK_POS, GGC_REG_EM_BLE2MCU_INTMASK_SIZE, 0x0);  //width --> 8bit->32bit?

  //Clear NVIC Pending interrupt  //WAR-2 for CDC issue as per ASIC team suggestion
  // NVIC_ClearPendingIRQ(MCU_IRQ_ble_0);

  NVIC_EnableIRQ(MCU_IRQ_ble_0);
}

/*************************************************************************************************/
/*!
 *  \brief      Register for Handshake with BTSS on Boot completion
 */
/*************************************************************************************************/
void PalMcuRegisterBTSSBoot(void)
{
#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("PalMcuRegisterBTSSBoot");
#endif
  //Register ble2mcu_intr(bit 0) on which BTSS update Boot status
  //MCU_IRQ_ble_0   Ref: IRQ[168] = bitOR(EM_BLE2MCU_INTSTS[7:0])

  NVIC_DisableIRQ(MCU_IRQ_ble_0);
  NVIC_ClearPendingIRQ(MCU_IRQ_ble_0);
  /* Setting priority to a number greater than maxsyscall priority*/
  /* TBD: discuss with MCU team to determine the correct Priority*/
  NVIC_SetPriority(MCU_IRQ_ble_0, 35);
  NVIC_EnableIRQ(MCU_IRQ_ble_0);
}
/*************************************************************************************************/
/*!
 *  \brief      BTSS firmware download, MCU2CSS memory map
 */
/*************************************************************************************************/
bool PalMcu2BtssFwDlShmCfg(void)
{
#if BT_USE_CON_BOOT != true
  static bool initialized = false;
#endif

  if(!g_btss_power_is_on) {
#ifdef CONFIG_BT_IPC_DEBUG
    LOG_INF("BTSS is turned off, turn it ON first");
#endif
    return false;
  }

  if (g_btss_fw_download_done)
  {
#ifdef CONFIG_BT_IPC_DEBUG
    LOG_INF("PalMcu2BtssFwDlShmCfg: FW download already complete, skipping");
#endif
    return false;
  }

#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("PalMcu2BtssFwDlShmCfg");
#endif

#if BT_USE_CON_BOOT != true
  if(!initialized) {
    power_off_btss();
    //WAR: BL not responding for BTSS memory ready when initiated BTE stack from WiFiSensingApp
#ifndef CONFIG_WIFI_SENSING_DEMO
    assert_btss();
#endif
    PalMcu2BtssMemoryMap();
    PalBtss2McuMemoryMap();
    power_on_btss();
    g_btss_power_is_on = true;  // Mark BTSS as powered on
  }

#endif

#ifdef CONFIG_MODULE_PWR_MNG_ENABLED
  /* Disable BTSS sleep control (Do not allow MCU to sleep) only during FW download */
  pwr_mng_mcu_sleep_ctrl(PWR_MNG_CTRL_MODULE_BTSS, false);
#endif

#if BT_USE_CON_BOOT == true
  int ret = con_boot_bt_init();
  if (ret != 0) {
#ifdef CONFIG_MODULE_PWR_MNG_ENABLED
    pwr_mng_mcu_sleep_ctrl(PWR_MNG_CTRL_MODULE_BTSS, true);
#endif
    LOG_ERR("con_boot BT init failed: %d", ret);
    return false;
  }
#endif

  PalMcuRegisterBTSSBoot();

#ifdef CONFIG_MODULE_PWR_MNG_ENABLED
  /* Configure wakeup source - BT only */
  t_mcu_wake_up_cfg wake_up_cfg = {0};
  wake_up_cfg.bt = 1;
  pwr_mng_set_wake_up_source(&wake_up_cfg);

  /* Configure MCU sleep mode to full retention */
  pwr_mng_set_sleep_mode(PWR_MNG_DYNAMIC_FULL_RET);

  /* Initialize BT MCU sleep/wake callbacks with power manager (once per system) */
  static bool callbacks_initialized = false;
  if (!callbacks_initialized)
  {
    PalMcu2BtssInitSleepWakeCallbacks();
    callbacks_initialized = true;
  }
#endif

#if BT_USE_CON_BOOT == true
  ret = con_boot_bt_fixed_flash_download();
#ifdef CONFIG_MODULE_PWR_MNG_ENABLED
  pwr_mng_mcu_sleep_ctrl(PWR_MNG_CTRL_MODULE_BTSS, true);
#endif
  if (ret != 0) {
    LOG_ERR("con_boot BT download failed: %d", ret);
    return false;
  }
  g_btss_fw_download_done = true;
  LOG_INF("FW download successful");
  k_msleep(1000); /* Temporary delay for BT firmware initialization. */
#else
  // Check if BTSS memory is ready for FW download
  if (PalMcu2BtssIsBTSSMemoryReady() == true)
  {
#if FW_PATCH_DOWNLOAD_FLASH_FIXED_LOCATION == true
    if (!PalMcu2BtssInitFlashFW()) {
        LOG_INF("Failed to initialize BT FW from flash");
        return false;
    }
#endif
    // Initiate FW download!!
    if (PalMcu2BtssFWDownload() == true)
    {
      LOG_INF("FW download successful");
      PalMcuFwDlCompletedUpdateBootROM();
      g_btss_fw_download_done = true;  // Set flag to indicate FW download is complete
      //Bootloader console logs
      bthost_read_bl_cons_log();
      /* Re-enable BTSS sleep control after FW download completes */
#ifdef CONFIG_MODULE_PWR_MNG_ENABLED
      pwr_mng_mcu_sleep_ctrl(PWR_MNG_CTRL_MODULE_BTSS, true);
#endif
    }
    else
    {
      LOG_INF("FW download Failed");
      /* Re-enable BTSS sleep control on failure to prevent MCU being blocked awake */
#ifdef CONFIG_MODULE_PWR_MNG_ENABLED
      pwr_mng_mcu_sleep_ctrl(PWR_MNG_CTRL_MODULE_BTSS, true);
#endif
      return false;
    }
  }
  else
  {
#ifdef CONFIG_BT_IPC_DEBUG
    LOG_INF("BootRom failed open up BTSS RAM Memory space");
#endif
    return false;
  }

#endif
#if BT_USE_CON_BOOT != true
  initialized = true;
#endif
  return true;
}

/*************************************************************************************************/
/*!
 *  \brief      BTSS power state
 *              This function tells if BTSS is power ON or OFF
 */
/*************************************************************************************************/
bool get_btss_power_state(void)
{
  return g_btss_power_is_on;
}

/*************************************************************************************************/
/*!
 *  \brief     Turns off BTSS power
 *             This function should be called to turn off BTSS after FW download
 */
/*************************************************************************************************/
bool PalMcu2BtssTurnOff(void)
{
#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("PalMcu2BtssTurnOff: Performing BTSS turn off");
#endif

  if(!g_btss_power_is_on)
  {
#ifdef CONFIG_BT_IPC_DEBUG
    LOG_INF("BTSS is already turned off.");
#endif
    return false;
  }

  // Turn off BTSS power
  power_off_btss();
  g_btss_power_is_on = false;      // Mark BTSS as powered off
  g_btss_fw_download_done = false; // Mark FW Download as false, when BTSS powered off
#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("BTSS power turned off");
#endif
  return true;
}

/*************************************************************************************************/
/*!
 *  \brief     Resume BTSS operation after turn of
 *             This function should be called after PalMcu2BtssTurnOff to turn BTSS back on
 *             without doing assert/deassert
 */
/*************************************************************************************************/
bool PalMcu2BtssTurnOn(void)
{
#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("PalMcu2BtssTurnOn: Turning on BTSS");
#endif

  // Check if BTSS is already on
  if (g_btss_power_is_on)
  {
#ifdef CONFIG_BT_IPC_DEBUG
    LOG_INF("BTSS is already on");
#endif
    return false;
  }

  // Turn on BTSS power directly without assert/deassert
  power_on_btss();
  g_btss_power_is_on = true;  // Mark BTSS as powered on

  return true;
}

#ifdef CONFIG_MODULE_PWR_MNG_ENABLED
/* Callback functions are no longer exported - MCU power management handles invocation */

/*************************************************************************************************/
/*!
 *  \brief      Inactivity Monitoring for MCU-BTSS Communication
 *
 *  \details    This module implements a non-blocking timer-based mechanism to monitor
 *              communication activity between MCU and BTSS. If no data is exchanged for
 *              5 seconds, both systems are put back to sleep.
 *
 *  \note       Uses FreeRTOS Software Timers for non-blocking operation.
 */
/*************************************************************************************************/

/* Inactivity timeout in seconds */
#define INACTIVITY_TIMEOUT_SEC    5

/* Inactivity timeout in milliseconds */
#define INACTIVITY_TIMEOUT_MS     (INACTIVITY_TIMEOUT_SEC * 1000)

/* FreeRTOS Timer handle for inactivity monitoring */
static TimerHandle_t g_inactivity_timer = NULL;

/* Task handle for sleep worker task (handles blocking sleep operations) */
static TaskHandle_t g_sleep_worker_task = NULL;

/* Static flag to track if MCU is in the wakeup state (accessed from ISR, timer, and tasks) */
static volatile bool g_mcu_is_awake = false;

/* Static flag to control whether inactivity-based automatic sleep is enabled or not (accessed from ISR, timer, and tasks) */
static volatile bool g_inactivity_sleep_enabled = true;

/*************************************************************************************************/
/*!
 *  \brief      Worker task for MCU sleep operations.
 *              Handles blocking operations (HCI write, delays) that cannot run in timer context.
 *              This task is notified by the inactivity timer callback.
 *
 *  \param      pvParameters  Task parameters (unused).
 */
/*************************************************************************************************/
static void PalMcu2BtssSleepWorkerTask(void *pvParameters)
{
  (void)pvParameters;  /* Unused parameter */
  uint32_t primask;

  while (1)
  {
    /* Wait for notification from inactivity timer callback */
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

    /* Verify sleep is still needed (state could have changed) */
    if (!g_mcu_is_awake)
    {
#ifdef CONFIG_BT_IPC_DEBUG
      LOG_INF("Sleep worker: MCU already not awake, skipping sleep sequence");
#endif
      continue;
    }

#ifdef CONFIG_BT_IPC_DEBUG
    LOG_INF("Sleep worker: Starting BT sleep sequence");
#endif

    /* Step 1: Send HCI Enable BT Sleep command (can block on IPC mutex) */
    uint8_t hci_bt_sleep[] = {0x01, 0x27, 0xFC, 0x0C, 0x01, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    PalIpcWriteData(PAL_IPC_TYPE_HCI, hci_bt_sleep, sizeof(hci_bt_sleep));

    /* Step 2: Delay to allow ISR to process HCI response (blocking safe in task context) */
    k_msleep(50);

    /* Step 3: Put BTSS to sleep by clearing wake request */
    primask = irq_disable_all();
    PalMcu2BtssSleep();

    /* Step 4: Allow BTSS and APP modules to sleep */
    pwr_mng_mcu_sleep_ctrl(PWR_MNG_CTRL_MODULE_BTSS, true);

    /* Step 5: Clear the awake flag */
    g_mcu_is_awake = false;

    irq_restore_all(primask);

#ifdef CONFIG_BT_IPC_DEBUG
    LOG_INF("Sleep worker: BT sleep sequence complete, awaiting MCU idle hook");
#endif
  }
}

/*************************************************************************************************/
/*!
 *  \brief      Timer callback function invoked after inactivity timeout.
 *              Non-blocking: notifies sleep worker task instead of performing sleep operations.
 *
 *  \param      xTimer  FreeRTOS timer handle (unused).
 *
 *  \note       This callback must remain non-blocking to avoid stalling the timer service task.
 */
/*************************************************************************************************/
static void PalMcu2BtssInactivityTimeoutCallback(TimerHandle_t xTimer)
{
  (void)xTimer;  /* Unused parameter */

  /* Check if inactivity-based sleep is enabled */
  if (!g_inactivity_sleep_enabled)
  {
#ifdef CONFIG_BT_IPC_DEBUG
    LOG_INF("Inactivity timeout reached, but automatic sleep is disabled");
#endif
    return;
  }

#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("Inactivity timeout reached, notifying sleep worker task");
#endif

  /* Notify the sleep worker task (task context API, not ISR) */
  if (g_sleep_worker_task != NULL)
  {
    xTaskNotifyGive(g_sleep_worker_task);
  }
}

/*************************************************************************************************/
/*!
 *  \brief      Initialize inactivity monitoring for MCU-BTSS communication.
 *              Called once during system initialization.
 *              Sets up the inactivity timeout timer to monitor communication activity.
 */
/*************************************************************************************************/
void PalMcu2BtssInitInactivityMonitoring(void)
{
  /* Create the inactivity timer (one-shot timer, not auto-reloading) */
  g_inactivity_timer = xTimerCreate(
    "InactivityTimer",                          /* Timer name */
    pdMS_TO_TICKS(INACTIVITY_TIMEOUT_MS),      /* Timer period in ticks */
    pdFALSE,                                    /* Do not auto-reload (one-shot) */
    (void *)0,                                  /* Timer ID */
    PalMcu2BtssInactivityTimeoutCallback        /* Timer callback */
  );

  if (g_inactivity_timer == NULL)
  {
#ifdef CONFIG_BT_IPC_DEBUG
    LOG_INF("ERROR: Failed to create inactivity timer");
#endif
  }
  else
  {
#ifdef CONFIG_BT_IPC_DEBUG
    LOG_INF("Inactivity monitoring timer initialized (timeout: %d seconds)", INACTIVITY_TIMEOUT_SEC);
#endif
  }

  g_mcu_is_awake = false;
}

/*************************************************************************************************/
/*!
 *  \brief      Reset the inactivity timer on BTSS to MCU data transfer.
 *              Should be called whenever BTSS sends data to MCU.
 *              Non-blocking; safe to call from ISR or task context.
 */
/*************************************************************************************************/
void PalMcu2BtssResetInactivityTimer(void)
{
  if (g_inactivity_timer == NULL || !g_mcu_is_awake)
  {
    return;  /* Timer not initialized or MCU not in awake state */
  }

  BaseType_t xHigherPriorityTaskWoken = pdFALSE;

  /* Reset the timer from now (single command, atomic operation) */
  if (k_is_in_isr())
  {
    xTimerResetFromISR(g_inactivity_timer, &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
  }
  else
  {
    /* Use 0 block time to keep function non-blocking as documented */
    xTimerReset(g_inactivity_timer, 0);
  }

#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("Inactivity timer reset");
#endif
}

/*************************************************************************************************/
/*!
 *  \brief     BT MCU power management callback
 *             Restores the MCU wake request bit after wakeup
 *             Called by MCU power management after wakeup event
 *
 *  \param     mode           Sleep mode being entered (unused for BT logic)
 *  \param     event          PWR_MNG_EVENT_POST_WAKEUP
 *  \param     wakeup_source  Source of current wake event
 *
 *  \note      MCU sleep is handled by bt_sleep shell command which clears the bit,
 *             so this callback only needs to handle post-wakeup restoration
 */
/*************************************************************************************************/
static void PalMcu2BtssPwrMngCallback(t_e_pwr_mng_sleep_mode mode, t_e_pwr_mng_event event,t_e_pwr_mng_wakeup_source wakeup_source)
{
  uint32_t assoc_pwr_ctrl;
  BaseType_t xHigherPriorityTaskWoken = pdFALSE;

  (void)wakeup_source;
  if (event == PWR_MNG_EVENT_POST_WAKEUP)
  {
    assoc_pwr_ctrl = hw_reg_read(MEMMAP_GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_ASOC_PWR_CTRL_OFFSET);
    /* Set BT wake request bit in SOC_SW_WAKE_REQ field after wakeup */
    assoc_pwr_ctrl |= ASOC_PWR_CTRL_SOC_SW_WAKE_REQ_BT_MASK;
    hw_reg_write((MEMMAP_GLOBAL_SEC_BASE_ADDRESS + MCU_GBL_CFG_SEC_ASOC_PWR_CTRL_OFFSET), assoc_pwr_ctrl);
#ifdef CONFIG_BT_IPC_DEBUG
    LOG_INF("BT wake request restored (bit %d)", ASOC_PWR_CTRL_SOC_SW_WAKE_REQ_BT_POS);
#endif


/*
 * After wakeup, UART2 may not function correctly due to a clock frequency
 * mismatch between pre-sleep and post-wakeup states.
 * Re-register UART RX callback and reset RX task state to IDLE is required,
 * so the next byte can be received correctly.
 *
 * pt_restore_uart_callback_on_wakeup() performs recovery.
 * Invoked here, since pwr_mng module notifies MCU wakeup via this callback.
*/
#ifdef CONFIG_BT_HCI_PASSTHROUGH_ENABLED
    pt_restore_uart_callback_on_wakeup();
#endif

    pwr_mng_mcu_sleep_ctrl(PWR_MNG_CTRL_MODULE_BTSS, false);
    /* Start inactivity monitoring ONLY on actual wakeup from sleep, not during init */
    g_mcu_is_awake = true;
    if (g_inactivity_timer != NULL)
    {
      if (k_is_in_isr()())
      {
        xTimerStartFromISR(g_inactivity_timer, &xHigherPriorityTaskWoken);
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
      }
      else
      {
        xTimerStart(g_inactivity_timer, 0);
      }
#ifdef CONFIG_BT_IPC_DEBUG
      LOG_INF("Inactivity monitoring started (timeout: %d seconds)", INACTIVITY_TIMEOUT_SEC);
#endif
    }
  }
  else if (event == PWR_MNG_EVENT_PRE_SLEEP)
  {
    /* Stop inactivity monitoring before sleep */
    g_mcu_is_awake = false;
    if ((g_inactivity_timer != NULL) && (xTimerIsTimerActive(g_inactivity_timer) != pdFALSE))
    {
      if (k_is_in_isr()())
      {
        xTimerStopFromISR(g_inactivity_timer, &xHigherPriorityTaskWoken);
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
      }
      else
      {
        xTimerStop(g_inactivity_timer, 0);
      }
#ifdef CONFIG_BT_IPC_DEBUG
      LOG_INF("Inactivity monitoring stopped (MCU entering sleep)");
#endif
    }
  }
}

/*************************************************************************************************/
/*!
 *  \brief     Initialize BT sleep/wake callbacks for MCU power management
 *             Registers the BT power management callback with the MCU power manager
 *             MCU will call this callback before sleep and after wakeup
 */
/*************************************************************************************************/
void PalMcu2BtssInitSleepWakeCallbacks(void)
{
  /* Initialize inactivity monitoring timer */
  PalMcu2BtssInitInactivityMonitoring();

  /* Create the sleep worker task to handle blocking operations */
  BaseType_t xTaskCreateResult = xTaskCreate(
    PalMcu2BtssSleepWorkerTask,      /* Function pointer */
    "BtSleepWorker",                 /* Task name */
    256,                             /* Stack size (words) */
    NULL,                            /* Parameter */
    2,                               /* Priority (higher than idle, lower than timer) */
    &g_sleep_worker_task             /* Task handle */
  );

  if (xTaskCreateResult != pdPASS)
  {
#ifdef CONFIG_BT_IPC_DEBUG
    LOG_INF("ERROR: Failed to create BT sleep worker task");
#endif
  }
  else
  {
#ifdef CONFIG_BT_IPC_DEBUG
    LOG_INF("BT sleep worker task created successfully");
#endif
  }

  /* Register BT MCU callback with MCU power management system */
  pwr_mng_register_usr_cb(PalMcu2BtssPwrMngCallback);
#ifdef CONFIG_BT_IPC_DEBUG
  LOG_INF("BT MCU callbacks registered with MCU power management");
#endif
}
#endif
