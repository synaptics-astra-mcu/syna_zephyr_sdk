/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef __FLASH_LAYOUT_H__
#define __FLASH_LAYOUT_H__

#include "syn765x_memmap.h"

/*
 * Flash layout on syn765x mcu :
 *
 * <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
 *
 *
    (FPGA Flash Layout)
    NOTE : Modify Below map as and when the sizes are changed

          MEMORY MAP
        1 MB (Flash)
  +-------------------------+  <- 0x38000000  ()
  | Reserved Area (Secure)  |
  | Flash Attributes ,      |
  | SPK Partition Indicator,|
  | MCU Partition Indicator,|       456 K
  | Keys, SPK, BL2( Par A), |
  | Keys, SPK, BL2( Par B)  |
  |                         |
  +-------------------------+  <- 0x38072000  ()
  |      TEE ( Secure )     |
  | TEE (Primary Image)     |
  | TEE Factory             |       384 K
  | TEE (Downloaded Image)  |
  +-------------------------+  <- 0x380D2000  ()
  | Reserved for            |
  | Secure Alignment        |       56 K
  |                         |
  +-------------------------+  <- 0x380E0000 / 0x280E0000  ()
  |                         |
  |          DAX            |       64 K
  |                         |
  +-------------------------+  <- 0x380F0000 / 0x280F0000 ()
  |  REE ( Non-Secure )     |
  | REE (Primary Image)     |
  | REE Factory             |       64 K
  | REE (Downloaded Image)  |
  +-------------------------+  <- 0x38100000 / 0x28100000 ()

 * <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<  *
 * <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
 *
 *
    (Veloce and ASIC Flash Layout)
    NOTE : Modify Below map as and when the sizes are changed

          MEMORY MAP
        12.5 MB (Flash)
  +-------------------------+  <- 0x38000000  ()
  | Reserved Area (Secure)  |
  | Flash Attributes ,      |
  | SPK Partition Indicator,|
  | MCU Partition Indicator,|       456 K
  | Keys, SPK, BL2( Par A), |
  | Keys, SPK, BL2( Par B)  |
  |                         |
  +-------------------------+  <- 0x38072000  ()
  |      TEE ( Secure )     |
  | TEE (Primary Image)     |
  |                         |       2.5 MB
  |                         |
  +-------------------------+  <- 0x382F2000  ()
  | Reserved for            |
  | Non secure Alignment    |       56 K
  |                         |
  +-------------------------+  <- 0x38300000 / 0x28300000 ()
  |                         |
  |          DAX            |       1.5 M
  |                         |
  +-------------------------+  <- 0x38480000 / 0x28480000  ()
  |                         |
  |       RAW WLAN          |       1.5 M
  |                         |
  +-------------------------+  <- 0x38600000 / 0x28600000 ()
  |                         |
  |         RAW BT          |       512 K
  |                         |
  +-------------------------+  <- 0x38680000 / 0x28680000 ()
  |  REE ( Non-Secure )     |
  | REE (Primary Image)     |
  |                         |       512 KB
  |                         |
  +-------------------------+  <- 0x38700000 / 0x28700000 ()
  |  TEE/ REE/ WLAN/ BT     |
  |       Download          |
  |      Crash Dump         |       4.5 M
  |                         |
  +-------------------------+  <- 0x38B80000 / 0x28B80000 ()
  |                         |
  |         NPU             |
  |                         |       1 M
  |                         |
  +-------------------------+  <- 0x38C80000 / 0x28C80000 ()
 * <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
 *
 */

/* This header file is included from linker scatter file as well, where only a
 * limited C constructs are allowed.
 */

/* Sector size of the external flash hardware */
#define FLASH_AREA_IMAGE_SECTOR_SIZE                (0x1000) /* 4KB*/

/************************************************
 * Decide Sizes
************************************************ */
#if CONFIG_PLATFORM_VELOCE || CONFIG_PLATFORM_ASIC
    /* Reserved Area (Contains Flash Attirubutes , SPK Image , Kyes, External BL2 Image) */
    #define FLASH_S_RESERVED_AREA_SIZE              (0x72000)   /* 456 KB */

    /* TEE Area (Trusted Execution Environment) (Contains Secure Primary image, Secure Factory, Secure Download Image ) */
    #define FLASH_S_IMAGE_HEADER_SIZE               (0x274)   /* 628 Bytes */
    #define FLASH_S_IMAGE_AREA_SIZE                 (0x280000)  /* 2.5 MB */

    /* Reserved Area For Alignment to Secure Regions (This is require to align with MPC block configuration requirement(Alignment size (64K))) */
    #define FLASH_S_ALIGNMENT_AREA_SIZE             (0xE000)    /* 56 KB */

    /* DAX (File System) Area (Secure / Non secure) */
    #define FLASH_FILESYSTEM_AREA_SIZE              (0x180000)  /* 1.5 MB */

    /* RAW WLAN Area (Non secure)*/
    #define FLASH_NS_WLAN_AREA_SIZE                 (0x180000)  /* 1.5 MB */

    /* RAW BT Area (Non secure)*/
    #define FLASH_NS_BT_AREA_SIZE                   (0x80000)  /* 512 KB */

    /* REE Area (Rich Execution Environment) (Contains Non Secure Primary image, Non Secure Factory, Non Secure Download Image ) */
    #define FLASH_NS_IMAGE_AREA_SIZE                (0x80000)  /* 512 KB*/

    /* TEE/ REE/ WLAN/ BT Download and  Crash dump*/
    #define FLASH_NS_DOWNLOAD_AREA_SIZE             (0x480000)  /* 4.5 MB */

    /* NPU Area */
    #define FLASH_NS_NPU_AREA_SIZE                  (0x100000)  /* 1 MB */

    /* Total Flash Size (For Veloce and ASIC platform)*/
    #define FLASH_TOTAL_SIZE                        (MEMMAP_XSPI_XIP_END_ADDRESS - MEMMAP_XSPI_XIP_BASE_ADDRESS + 1)


#else /* CONFIG_PLATFORM_VELOCE || CONFIG_PLATFORM_ASIC */
    /* This sizes are for FPGA Platform */
    /* Reserved Area (Contains Flash Attirubutes , SPK Image , External BL2 Image) */
    #define FLASH_S_RESERVED_AREA_SIZE              (0x72000)   /* 456 KB */

    /* TEE Area (Trusted Execution Environment) (Contains Secure Primary image, Secure Factory, Secure Download Image ) */
    #define FLASH_S_IMAGE_HEADER_SIZE               (0)         /* 0 MB */
    #define FLASH_S_IMAGE_AREA_SIZE                 (0x60000)   /* 384 KB */

    /* Reserved Area For Alignment to Secure Regions (This is require to align with MPC block configuration requirement(Alignment size (64K))) */
    #define FLASH_S_ALIGNMENT_AREA_SIZE             (0xE000)    /* 56 KB */

    /* DAX (File System) Area (Secure / Non secure) */
    #define FLASH_FILESYSTEM_AREA_SIZE              (0x10000)   /* 64 KB */

    /* RAW WLAN Area (Non secure)*/
    #define FLASH_NS_WLAN_AREA_SIZE                 (0)         /* 0 KB */

    /* RAW BT Area (Non secure)*/
    #define FLASH_NS_BT_AREA_SIZE                   (0)         /* 0 KB */

    /* REE Area (Rich Execution Environment) (Contains Non Secure Primary image, Non Secure Factory, Non Secure Download Image ) */
    #define FLASH_NS_IMAGE_AREA_SIZE                (0x10000)   /* 64 KB */

    /* TEE/ REE/ WLAN/ BT Download and  Crash dump*/
    #define FLASH_NS_DOWNLOAD_AREA_SIZE             (0)  /* 4.5 MB */

    /* NPU Area */
    #define FLASH_NS_NPU_AREA_SIZE                  (0)  /* 1 MB */

    /* Total Flash Size (For FPGA platform)*/
    #define FLASH_TOTAL_SIZE                        (0x100000)  /* 1 MB */
#endif /* CONFIG_PLATFORM_VELOCE || CONFIG_PLATFORM_ASIC */


/************************************************
 * Calculate Secure and Non Secure Partition Sizes
************************************************ */
/* Secure Partition  (Includes Reserved Area , Alignment Reserved Area, Secure Image Area) */
/* Note : Secure partition must not add DAX area due to MPU attributes allocation to different areas.
    Refer mpu_create_region_table() definition for more information
*/
#define FLASH_S_PARTITION_SIZE                      (FLASH_S_RESERVED_AREA_SIZE  + FLASH_S_IMAGE_AREA_SIZE + FLASH_S_ALIGNMENT_AREA_SIZE)

#if CONFIG_DAX_FILESYSTEM_AS_NONSECURE
    /* NS Parition (Includes DAX File system , WLAN Area, BT Area, Non Secure Image Area) */
    #define FLASH_NS_PARTITION_SIZE                 (FLASH_FILESYSTEM_AREA_SIZE + FLASH_NS_WLAN_AREA_SIZE + FLASH_NS_BT_AREA_SIZE + FLASH_NS_IMAGE_AREA_SIZE + FLASH_NS_DOWNLOAD_AREA_SIZE + FLASH_NS_NPU_AREA_SIZE)
#else
    /* NS Parition (Includes WLAN Area, BT Area, Non Secure Image Area) */
    #define FLASH_NS_PARTITION_SIZE                 (FLASH_NS_WLAN_AREA_SIZE + FLASH_NS_BT_AREA_SIZE + FLASH_NS_IMAGE_AREA_SIZE + FLASH_NS_DOWNLOAD_AREA_SIZE + FLASH_NS_NPU_AREA_SIZE)
#endif


/************************************************
 * Calculate All Offsets , Take the Size from above
************************************************ */
/* Reserved Area (Contains Flash Attirubutes , SPK Image , Keys, External BL2 Image) */
#define FLASH_S_RESERVED_AREA_OFFSET                (0)

/* TEE Area (Trusted Execution Environment) (Contains Secure Primary image, Secure Factory, Secure Download Image ) */
#define FLASH_S_IMAGE_AREA_OFFSET                   (FLASH_S_RESERVED_AREA_OFFSET + FLASH_S_RESERVED_AREA_SIZE)

/* Reserved Area For Alignment to Secure Regions (This is require to align with MPC block configuration requirement(Alignment size (64K))) */
#define FLASH_S_ALIGNMENT_AREA_OFFSET               (FLASH_S_IMAGE_AREA_OFFSET + FLASH_S_IMAGE_AREA_SIZE)

/* DAX (File System) Area (Secure / Non secure) */
#define FLASH_FILESYSTEM_AREA_OFFSET                (FLASH_S_ALIGNMENT_AREA_OFFSET + FLASH_S_ALIGNMENT_AREA_SIZE)

/* RAW WLAN Area (Non secure)*/
#define FLASH_NS_WLAN_AREA_OFFSET                   (FLASH_FILESYSTEM_AREA_OFFSET + FLASH_FILESYSTEM_AREA_SIZE)

/* RAW BT Area (Non secure)*/
#define FLASH_NS_BT_AREA_OFFSET                     (FLASH_NS_WLAN_AREA_OFFSET + FLASH_NS_WLAN_AREA_SIZE)

/* REE Area (Rich Execution Environment) (Contains Non Secure Primary image, Non Secure Factory, Non Secure Download Image ) */
#define FLASH_NS_IMAGE_AREA_OFFSET                  (FLASH_NS_BT_AREA_OFFSET + FLASH_NS_BT_AREA_SIZE)

/* TEE/ REE/ WLAN/ BT Download and  Crash dump*/
#define FLASH_NS_DOWNLOAD_AREA_OFFSET               (FLASH_NS_IMAGE_AREA_OFFSET + FLASH_NS_IMAGE_AREA_SIZE)

/* Crash dump sub-regions within FLASH_NS_DOWNLOAD_AREA */
#define FLASH_CRASH_DUMP_MCU_SIZE                   (0x180000)  /* 1.5 MB */
/*
* WLAN crash region
+---------------------------+ 0x38880000
|   Metadata (4KB)          | 
+---------------------------+ 0x38881000
|   Memdump Data            |
+---------------------------+0x38971000
|   SSSR Dump Data          |
+---------------------------+0x389A9000
|   ... other dumps ...     |
+---------------------------+ 0x38A00000 (End)
*/
#define FLASH_CRASH_DUMP_WLAN_SIZE                  (0x180000)  /* 1.5 MB */
#define FLASH_CRASH_DUMP_BT_SIZE                    (0x100000)  /* 1 MB */

#define FLASH_CRASH_DUMP_MCU_OFFSET                 (FLASH_NS_DOWNLOAD_AREA_OFFSET)
#define FLASH_CRASH_DUMP_WLAN_OFFSET                (FLASH_CRASH_DUMP_MCU_OFFSET + FLASH_CRASH_DUMP_MCU_SIZE)
#define FLASH_CRASH_DUMP_BT_OFFSET                  (FLASH_CRASH_DUMP_WLAN_OFFSET + FLASH_CRASH_DUMP_WLAN_SIZE)

/* NPU Area */
#define FLASH_NS_NPU_AREA_OFFSET                    (FLASH_NS_DOWNLOAD_AREA_OFFSET + FLASH_NS_DOWNLOAD_AREA_SIZE)



/************************************************
 * MPC block size
************************************************ */
/* ARM MPC IP block size is 64KB*/
#define MPC_BLK_SIZE                    (0x10000)   /* 64 KB */

/* Check the configurations first */
#if ((FLASH_S_PARTITION_SIZE % FLASH_AREA_IMAGE_SECTOR_SIZE) != 0)
#error "Secure partition size should be a multiple of flash sector size!"
#endif

#if ((FLASH_NS_PARTITION_SIZE % FLASH_AREA_IMAGE_SECTOR_SIZE) != 0)
#error "Non-secure partition size should be a multiple of flash sector size!"
#endif

#if ((FLASH_S_PARTITION_SIZE % MPC_BLK_SIZE) != 0)
#error "Secure image size should be a multiple of MPC block size!"
#endif

#if ((FLASH_NS_PARTITION_SIZE % MPC_BLK_SIZE) != 0)
#error "Non-secure image size should be a multiple of MPC block size!"
#endif


#if ((FLASH_S_PARTITION_SIZE + FLASH_NS_PARTITION_SIZE ) > FLASH_TOTAL_SIZE)
#error "Sizes are NOT distributed according to Flash Total Size !!!"
#endif

/************************************************
 * Define Aliases
************************************************ */
/* Use xSPI 0 memory to store Code data */
#define S_FLASH_ALIAS(x)                        (MEMMAP_XSPI_XIP_BASE_ADDRESS + (x))
#define NS_FLASH_ALIAS(x)                       (MEMMAP_XSPI_XIP_NS_BASE_ADDRESS + (x))

/************************************************
 * Calculate Physical Addresses
************************************************ */
/* Calculate all Sub Section addresses */
/* Reserved Area (Contains Flash Attirubutes , SPK Image , Kyes, External BL2 Image) */
#define FLASH_S_RESERVED_AREA_START             (S_FLASH_ALIAS(FLASH_S_RESERVED_AREA_OFFSET))
#define FLASH_S_RESERVED_AREA_END               (FLASH_S_RESERVED_AREA_START + FLASH_S_RESERVED_AREA_SIZE - 1)

/* TEE Area (Trusted Execution Environment) (Contains Secure Primary image, Secure Factory, Secure Download Image ) */
#define FLASH_S_IMAGE_AREA_START                (S_FLASH_ALIAS(FLASH_S_IMAGE_AREA_OFFSET))
#define FLASH_S_IMAGE_AREA_END                  (FLASH_S_IMAGE_AREA_START + FLASH_S_IMAGE_AREA_SIZE - 1)

/* Reserved Area For Alignment to Secure Regions (This is require to align with MPC block configuration requirement(Alignment size (64K))) */
#define FLASH_S_ALIGNMENT_AREA_START            (S_FLASH_ALIAS(FLASH_S_ALIGNMENT_AREA_OFFSET))
#define FLASH_S_ALIGNMENT_AREA_END              (FLASH_S_ALIGNMENT_AREA_START + FLASH_S_ALIGNMENT_AREA_SIZE - 1 )

/* RAW WLAN Area (Non secure)*/
#define FLASH_NS_WLAN_AREA_START                (NS_FLASH_ALIAS(FLASH_NS_WLAN_AREA_OFFSET))
#define FLASH_NS_WLAN_AREA_END                  (FLASH_NS_WLAN_AREA_START + FLASH_NS_WLAN_AREA_SIZE - 1)

/* RAW BT Area (Non secure)*/
#define FLASH_NS_BT_AREA_START                  (NS_FLASH_ALIAS(FLASH_NS_BT_AREA_OFFSET))
#define FLASH_NS_BT_AREA_END                    (FLASH_NS_BT_AREA_START + FLASH_NS_BT_AREA_SIZE - 1 )

/* REE Area (Rich Execution Environment) (Contains Non Secure Primary image, Non Secure Factory, Non Secure Download Image ) */
#define FLASH_NS_IMAGE_AREA_START               (NS_FLASH_ALIAS(FLASH_NS_IMAGE_AREA_OFFSET))
#define FLASH_NS_IMAGE_AREA_END                 (FLASH_NS_IMAGE_AREA_START + FLASH_NS_IMAGE_AREA_SIZE - 1)

/* TEE/ REE/ WLAN/ BT Download and  Crash dump*/
#define FLASH_NS_DOWNLOAD_AREA_START            (NS_FLASH_ALIAS(FLASH_NS_DOWNLOAD_AREA_OFFSET))
#define FLASH_NS_DOWNLOAD_AREA_END              (FLASH_NS_DOWNLOAD_AREA_START + FLASH_NS_DOWNLOAD_AREA_SIZE - 1 )

/* NPU Area */
#define FLASH_NS_NPU_AREA_START                 (NS_FLASH_ALIAS(FLASH_NS_NPU_AREA_OFFSET))
#define FLASH_NS_NPU_AREA_END                   (FLASH_NS_NPU_AREA_START + FLASH_NS_NPU_AREA_SIZE - 1 )

/* S Flash parition addresses */
#define FLASH_S_PARTITION_START                 (S_FLASH_ALIAS(FLASH_S_RESERVED_AREA_OFFSET))
#define FLASH_S_PARTITION_END                   (FLASH_S_PARTITION_START + FLASH_S_PARTITION_SIZE - 1)

/* NS Flash parition addresses */
#if CONFIG_DAX_FILESYSTEM_AS_NONSECURE
    #define FLASH_NS_PARTITION_START            (NS_FLASH_ALIAS(FLASH_FILESYSTEM_AREA_OFFSET))
#else
    #define FLASH_NS_PARTITION_START            (NS_FLASH_ALIAS(FLASH_NS_WLAN_AREA_OFFSET))
#endif

#define FLASH_NS_PARTITION_END                  (FLASH_NS_PARTITION_START + FLASH_NS_PARTITION_SIZE - 1)

// /* Filesystem */
/* DAX (File System) Area  */
#if CONFIG_DAX_FILESYSTEM_AS_NONSECURE
    #define FLASH_FILESYSTEM_AREA_START         (NS_FLASH_ALIAS(FLASH_FILESYSTEM_AREA_OFFSET))
#else
    #define FLASH_FILESYSTEM_AREA_START         (S_FLASH_ALIAS(FLASH_FILESYSTEM_AREA_OFFSET))
#endif
#define FLASH_FILESYSTEM_AREA_END               (FLASH_FILESYSTEM_AREA_START + FLASH_FILESYSTEM_AREA_SIZE - 1)

#endif /* __FLASH_LAYOUT_H__ */
