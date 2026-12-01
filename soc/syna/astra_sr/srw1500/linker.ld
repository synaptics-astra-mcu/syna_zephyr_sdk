/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/**
 * @file
 * @brief Linker command/script file
 *
 * Linker script for the Cortex-M platforms.
 */

#include <zephyr/linker/sections.h>
#include <zephyr/devicetree.h>

#include <zephyr/linker/devicetree_regions.h>
#include <zephyr/linker/linker-defs.h>
#include <zephyr/linker/linker-tool.h>

#ifdef CONFIG_SRW1500_SRAM_RECOVERY
#undef GROUP_DATA_LINK_IN
#define GROUP_DATA_LINK_IN(vregion, lregion) > vregion AT > lregion
#define SRAM_HEAP RAM
#endif

#if defined(CONFIG_MCUBOOT) && !DT_NODE_EXISTS(DT_NODELABEL(sram_heap0))
#ifndef SRAM_HEAP
#define SRAM_HEAP RAM
#endif
#endif

/* physical address of RAM */
#ifdef CONFIG_XIP
#define ROMABLE_REGION FLASH
#else
#define ROMABLE_REGION SRAM_CODE
#endif
#define RAMABLE_REGION RAM

/* Region of the irq vectors and boot-vector SP/PC */
#if defined(CONFIG_ROMSTART_RELOCATION_ROM)
#define ROMSTART_ADDR CONFIG_ROMSTART_REGION_ADDRESS
#define ROMSTART_SIZE (CONFIG_ROMSTART_REGION_SIZE * 1K)
#else
#define ROMSTART_REGION ROMABLE_REGION
#endif

#if !defined(CONFIG_XIP) && (CONFIG_FLASH_SIZE == 0)
#define ROM_ADDR DT_REG_ADDR(DT_CHOSEN(zephyr_sram_code))
#else
#if defined(CONFIG_FLASH_LOAD_OFFSET)
#define FLASH_LOAD_OFFSET CONFIG_FLASH_LOAD_OFFSET
#else
#define FLASH_LOAD_OFFSET 0
#endif
#define ROM_ADDR (CONFIG_FLASH_BASE_ADDRESS + FLASH_LOAD_OFFSET)
#endif

#if defined(CONFIG_ROM_END_OFFSET)
#define ROM_END_OFFSET CONFIG_ROM_END_OFFSET
#else
#define ROM_END_OFFSET 0
#endif

#if CONFIG_FLASH_LOAD_SIZE > 0
#define ROM_SIZE (CONFIG_FLASH_LOAD_SIZE - ROM_END_OFFSET)
#elif !defined(CONFIG_XIP) && (CONFIG_FLASH_SIZE == 0)
#define ROM_SIZE (DT_REG_SIZE(DT_CHOSEN(zephyr_sram_code)) - ROM_END_OFFSET)
#else
#define ROM_SIZE (CONFIG_FLASH_SIZE * 1024 - FLASH_LOAD_OFFSET - ROM_END_OFFSET)
#endif

#define RAM_SIZE (CONFIG_SRAM_SIZE * 1K)
#define RAM_ADDR CONFIG_SRAM_BASE_ADDRESS

#if defined(CONFIG_CUSTOM_SECTION_ALIGN)
_region_min_align = CONFIG_CUSTOM_SECTION_MIN_ALIGN_SIZE;
#else
/* Set alignment to CONFIG_ARM_MPU_REGION_MIN_ALIGN_AND_SIZE
 * to make linker section alignment comply with MPU granularity.
 */
#if defined(CONFIG_ARM_MPU_REGION_MIN_ALIGN_AND_SIZE)
_region_min_align = CONFIG_ARM_MPU_REGION_MIN_ALIGN_AND_SIZE;
#else
/* If building without MPU support, use default 4-byte alignment. */
_region_min_align = 4;
#endif
#endif

#if !defined(CONFIG_CUSTOM_SECTION_ALIGN) && defined(CONFIG_MPU_REQUIRES_POWER_OF_TWO_ALIGNMENT)
#define MPU_ALIGN(region_size) \
    . = ALIGN(_region_min_align); \
    . = ALIGN( 1 << LOG2CEIL(region_size))
#else
#define MPU_ALIGN(region_size) \
    . = ALIGN(_region_min_align)
#endif

#include <zephyr/linker/linker-devnull.h>

MEMORY
    {
#if defined(CONFIG_ROMSTART_RELOCATION_ROM)
    ROMSTART_REGION (rx) : ORIGIN = ROMSTART_ADDR, LENGTH = ROMSTART_SIZE
#endif
#if defined(CONFIG_XIP) && (CONFIG_FLASH_SIZE != 0)
    FLASH (rx) : ORIGIN = ROM_ADDR, LENGTH = ROM_SIZE
#else
	SRAM_CODE (rwx) : ORIGIN = ROM_ADDR, LENGTH = ROM_SIZE
#endif
    RAM   (wx) : ORIGIN = RAM_ADDR, LENGTH = RAM_SIZE
#if defined(CONFIG_LINKER_DEVNULL_MEMORY)
    DEVNULL_ROM (rx) : ORIGIN = DEVNULL_ADDR, LENGTH = DEVNULL_SIZE
#endif
    LINKER_DT_REGIONS()
    /* Used by and documented in include/linker/intlist.ld */
    IDT_LIST (wx) : ORIGIN = 0xFFFF7FFF, LENGTH = 32K
    }

ENTRY(CONFIG_KERNEL_ENTRY)

SECTIONS
    {

#include <zephyr/linker/rel-sections.ld>
#include <zephyr/linker/llext-sections.ld>

    /*
     * .plt and .iplt are here according to 'arm-zephyr-elf-ld --verbose',
     * before text section.
     */
    /DISCARD/ :
	{
	*(.plt)
	}

    /DISCARD/ :
	{
	*(.iplt)
	}

    GROUP_START(ROMABLE_REGION)

	__rom_region_start = ROM_ADDR;

    SECTION_PROLOGUE(rom_start,,)
	{

/* Located in generated directory. This file is populated by calling
 * zephyr_linker_sources(ROM_START ...). This typically contains the vector
 * table and debug information.
 */
#include <snippets-rom-start.ld>

	} GROUP_LINK_IN(ROMSTART_REGION)

#ifdef CONFIG_CODE_DATA_RELOCATION

#include <linker_relocate.ld>

#endif /* CONFIG_CODE_DATA_RELOCATION */

#if defined(CONFIG_XIP) && defined(CONFIG_TRUSTED_EXECUTION_NONSECURE) && \
	DT_NODE_HAS_STATUS(DT_CHOSEN(zephyr_sram_code), okay)
GROUP_START(SRAM_XIP_CODE)

	SECTION_PROLOGUE(.sram_xip_code,,SUBALIGN(4))
	{
		__sram_xip_code_start = .;
		KEEP(*(.itcm_text))
		KEEP(*(".itcm_text.*"))
		KEEP(*(.itcm))
		KEEP(*(".itcm.*"))
		. = ALIGN(4);
		__sram_xip_code_end = .;
	} GROUP_LINK_IN(SRAM_XIP_CODE AT> ROMABLE_REGION)

	__sram_xip_code_load_start = LOADADDR(.sram_xip_code);
	ASSERT(SIZEOF(.sram_xip_code) <= LENGTH(SRAM_XIP_CODE),
	       "SRW1500 XIP SRAM code overflow")
GROUP_END(SRAM_XIP_CODE)
#endif

#if DT_NODE_HAS_STATUS(DT_CHOSEN(zephyr_itcm), okay)
GROUP_START(LINKER_DT_NODE_REGION_NAME_TOKEN(DT_CHOSEN(zephyr_itcm)))

#if defined(CONFIG_SRAM_VECTOR_TABLE) && defined(CONFIG_ARM_VECTOR_TABLE_ITCM)
#include "../arch/arm/core/cortex_m/ram_vector_table.ld"
#endif

	SECTION_PROLOGUE(_ITCM_SECTION_NAME,,SUBALIGN(4))
	{
		__itcm_start = .;
		/* Optional scatter-style ITCM placement hook. */
		KEEP(*(.itcm_text))
		KEEP(*(".itcm_text.*"))
		KEEP(*(.itcm))

		KEEP(*soc.c.obj(.text .text.* .rodata .rodata.*))
#ifdef CONFIG_XIP
#ifdef CONFIG_TRUSTED_EXECUTION_SECURE
		/* In secure XIP mode, keep cache driver in FLASH to avoid stack issues */
#else
		KEEP(*cache_arm_ahb.c.obj(.text .text.* .rodata .rodata.*))
#endif
#endif
		__xspi_itcm_start = .;
		KEEP(*(.itcm.xspi_rww))
		KEEP(*(".itcm.xspi_rww.*"))
		KEEP(*flash_cadence_xspi.c.obj(.text .text.* .rodata .rodata.* ._device.static.3_50_*))
		__xspi_itcm_end = .;
		KEEP(*(".itcm.*"))
		KEEP(*timer_corstone.c.obj(.text .text.* .rodata .rodata.*))
		KEEP(*cortex_m_systick.c.obj(.text .text.* .rodata .rodata.*))
		KEEP(*libarch__arm__core__cortex_m.a:isr_wrapper.c.obj(.text.* .rodata.*))
		KEEP(*libarch__arm__core__cortex_m.a:irq_manage.c.obj(.text.* .rodata.*))
		KEEP(*libarch__arm__core__cortex_m.a:cpu_idle.c.obj(.text.* .rodata.*))
		KEEP(*libzephyr.a:pm.c.obj(.text.* .rodata.*))
		KEEP(*libzephyr.a:device.c.obj(.text.* .rodata.*))
		KEEP(*libzephyr.a:device_system_managed.c.obj(.text.* .rodata.*))
		KEEP(*libzephyr.a:state.c.obj(.text.* .rodata.*))
		KEEP(*libzephyr.a:policy_state_lock.c.obj(.text.* .rodata.*))
		KEEP(*libkernel.a:device.c.obj(.text.* .rodata.*))
		KEEP(*libgcc.a:_aeabi_uldivmod.o(.text .text.* .rodata .rodata.*))
		KEEP(*libgcc.a:_udivmoddi4.o(.text .text.* .rodata .rodata.*))
		KEEP(*power.c.obj(.text.* .rodata.*))
		KEEP(*libarch__arm__core__cortex_m.a:thread.c.obj(.text.z_arm_thread_is_in_user_mode))
		KEEP(*libarch__arm__core__cortex_m.a:cache.c.obj(.text.arch_dcache_flush_and_invd_all))
		KEEP(*libarch__arm__core__cortex_m.a:cache.c.obj(.text.arch_icache_invd_all))
		KEEP(*libarch__arm__core__cortex_m.a:cache.c.obj(.text.arch_dcache_disable))
		KEEP(*libarch__arm__core__cortex_m.a:cache.c.obj(.text.arch_icache_disable))
		KEEP(*libkernel.a:sched.c.obj(.text.k_sched_lock))
		KEEP(*libkernel.a:spinlock_validate.c.obj(.text.z_spin_lock_valid))
		KEEP(*libkernel.a:spinlock_validate.c.obj(.text.z_spin_unlock_valid))
		KEEP(*libkernel.a:spinlock_validate.c.obj(.text.z_spin_lock_set_owner))
		KEEP(*libkernel.a:timeout.c.obj(.text.sys_clock_lock))
		KEEP(*libkernel.a:timeout.c.obj(.text.sys_clock_unlock))
		KEEP(*clock_control_syna_srw1500.c.obj(.text.* .rodata.* ._device.static.1_30_*))
		KEEP(*reset_syna_srw1500.c.obj(.text.* .rodata.*))
		KEEP(*(SORT_BY_NAME(._reset_driver_api.static.*)))

#ifdef CONFIG_MCUBOOT
		KEEP(*uart_ns16550.c.obj(.text .text.* .rodata .rodata.* ._device.static.1_50_*))
		KEEP(*device.c.obj(.text .text.*))
		KEEP(*bootutil_public.c.obj(.text .text.* .rodata .rodata.*))
		KEEP(*cortex_m_systick.c.obj(.text*))
		KEEP(*cortex_m_systick.c.obj(.rodata*))
		KEEP(*pinctrl_syna_srw1500.c.obj(.text .text.* .rodata .rodata.*))
		KEEP(*clock_control_syna_srw1500.c.obj(.text .text.* .rodata .rodata.* ._device.static.1_30_*))
		KEEP(*clock_control_fixed_rate.c.obj(.text .text.* .rodata .rodata.* ._device.static.1_30_*))
		KEEP(*reset_syna_srw1500.c.obj(.text .text.* .rodata .rodata.* .z_init* ._reset* ._device.static.1_50_*))
		KEEP(*arm_sau.c.obj(.text .text.* .rodata .rodata.* .z_init* ._device.static.1_50_*))
		KEEP(*arm_mpc_sie300.c.obj(.text .text.* .rodata .rodata.* ._device.static.1_20_*))
		KEEP(*arm_ppc.c.obj(.text .text.* .rodata .rodata.* ._device.static.1_20_*))
		KEEP(*uart_console.c.obj(.text .text.* .rodata .rodata.*))
		KEEP(*entropy_dwc_trng.c.obj(.text .text.* .rodata .rodata.* .z_init* ._device.static.1_50_*))

#ifdef CONFIG_MCUBOOT_SERIAL
		/* Serial recovery erases/writes xSPI while XIP'ing from it, so the
		 * upload loop and its UART ISR cannot live in flash.
		 */
		KEEP(*boot_serial.c.obj(.text .text.* .rodata .rodata.*))
		KEEP(*serial_adapter.c.obj(.text .text.* .rodata .rodata.*))
		KEEP(*flash_map.c.obj(.text .text.* .rodata .rodata.*))
		KEEP(*flash_area.c.obj(.text .text.* .rodata .rodata.*))
		KEEP(*base64.c.obj(.text .text.* .rodata .rodata.*))
		KEEP(*crc16_sw.c.obj(.text .text.* .rodata .rodata.*))
		KEEP(*zcbor_*.c.obj(.text .text.* .rodata .rodata.*))
#endif /* CONFIG_MCUBOOT_SERIAL */
#endif /* CONFIG_MCUBOOT */

/* Located in generated directory. This file is populated by the
 * zephyr_linker_sources() Cmake function. */
#include <snippets-itcm-section.ld>

#ifdef CONFIG_DATAPATH_ITCM
		/* Native networking and kernel helpers shared by Wi-Fi TX/RX. */
		*libsubsys__net__ip.a:net_pkt.c.obj(.text .text.*)
		*libsubsys__net__ip.a:net_core.c.obj(.text .text.*)
		*libsubsys__net__ip.a:net_context.c.obj(.text .text.*)
		*libsubsys__net__ip.a:net_if.c.obj(.text .text.*)
		*libsubsys__net__ip.a:net_tc.c.obj(.text .text.*)
		*libsubsys__net__ip.a:ipv4.c.obj(.text .text.*)
		*libsubsys__net__ip.a:udp.c.obj(.text .text.*)
		*libsubsys__net__ip.a:utils.c.obj(.text .text.*)
		*libsubsys__net.a:sockets.c.obj(.text .text.*)
		*libsubsys__net.a:sockets_inet.c.obj(.text .text.*)
		*liblib__net_buf.a:buf.c.obj(.text .text.*)
		*liblib__net_buf.a:buf_simple.c.obj(.text .text.*)
		*libsubsys__net__l2__ethernet.a:ethernet.c.obj(.text .text.*)
		*libkernel.a:mutex.c.obj(.text .text.*)
		*libkernel.a:sem.c.obj(.text .text.*)
		*libkernel.a:queue.c.obj(.text .text.*)
		*libkernel.a:mem_slab.c.obj(.text .text.*)
		*libkernel.a:kheap.c.obj(.text .text.*)
		*libkernel.a:mempool.c.obj(.text .text.*)
#endif /* CONFIG_DATAPATH_ITCM */

		__itcm_end = .;
	} GROUP_LINK_IN(LINKER_DT_NODE_REGION_NAME_TOKEN(DT_CHOSEN(zephyr_itcm)) AT> ROMABLE_REGION)

	__itcm_size = __itcm_end - __itcm_start;
	__itcm_load_start = LOADADDR(_ITCM_SECTION_NAME);

GROUP_END(LINKER_DT_NODE_REGION_NAME_TOKEN(DT_CHOSEN(zephyr_itcm)))
#endif

    SECTION_PROLOGUE(_TEXT_SECTION_NAME,,)
	{
	__text_region_start = .;

#include <zephyr/linker/kobject-text.ld>

	*(.text)
	*(".text.*")
	*(.gnu.linkonce.t.*)
#if !DT_NODE_HAS_STATUS(DT_CHOSEN(zephyr_itcm), okay)
	/* Keep ITCM-tagged NS/XIP routines in their profile's SRAM/flash code region. */
	KEEP(*(.itcm_text))
	KEEP(*(".itcm_text.*"))
	KEEP(*(.itcm))
	KEEP(*(".itcm.*"))
#endif
	KEEP(*(.sram.boot))

	/*
	 * These are here according to 'arm-zephyr-elf-ld --verbose',
	 * after .gnu.linkonce.t.*
	 */
	*(.glue_7t) *(.glue_7) *(.vfp11_veneer) *(.v4_bx)
	. = ALIGN(4);

	} GROUP_LINK_IN(ROMABLE_REGION)

	__text_region_end = .;

#if defined (CONFIG_CPP) || defined(CONFIG_RUST) || defined(CONFIG_ARCH_STACKWALK)
	SECTION_PROLOGUE(.ARM.extab,,)
	{
	/*
	 * .ARM.extab section containing exception unwinding information.
	 */
	*(.ARM.extab* .gnu.linkonce.armextab.*)
	} GROUP_LINK_IN(ROMABLE_REGION)
#endif

	SECTION_PROLOGUE(.ARM.exidx,,)
	{
	/*
	 * This section, related to stack and exception unwinding, is placed
	 * explicitly to prevent it from being shared between multiple regions.
	 * It  must be defined for gcc to support 64-bit math and avoid
	 * section overlap.
	 */
	__exidx_start = .;
#if defined (__GCC_LINKER_CMD__) || defined (__LLD_LINKER_CMD__)
	*(.ARM.exidx* gnu.linkonce.armexidx.*)
#endif
	__exidx_end = .;
	} GROUP_LINK_IN(ROMABLE_REGION)

	__rodata_region_start = .;

#include <zephyr/linker/common-rom.ld>
/* Located in generated directory. This file is populated by calling
 * zephyr_linker_sources(ROM_SECTIONS ...). Useful for grouping iterable RO structs.
 */
#include <snippets-rom-sections.ld>
#include <zephyr/linker/thread-local-storage.ld>

    SECTION_PROLOGUE(_RODATA_SECTION_NAME,,)
	{
	*(.rodata)
	*(".rodata.*")
	*(.gnu.linkonce.r.*)

/* Located in generated directory. This file is populated by the
 * zephyr_linker_sources() Cmake function.
 */
#include <snippets-rodata.ld>
#include <zephyr/linker/kobject-rom.ld>

	/*
	 * For XIP images, in order to avoid the situation when __data_rom_start
	 * is 32-bit aligned, but the actual data is placed right after rodata
	 * section, which may not end exactly at 32-bit border, pad rodata
	 * section, so __data_rom_start points at data and it is 32-bit aligned.
	 *
	 * On non-XIP images this may enlarge image size up to 3 bytes. This
	 * generally is not an issue, since modern ROM and FLASH memory is
	 * usually 4k aligned.
	 */
	. = ALIGN(4);
	} GROUP_LINK_IN(ROMABLE_REGION)

#include <zephyr/linker/cplusplus-rom.ld>

#if defined(CONFIG_BUILD_ALIGN_LMA) || !defined(CONFIG_XIP)
    /*
     * Include a padding section here to make sure that the LMA address
     * of the sections in the RAMABLE_REGION are aligned with those
     * section's VMA alignment requirements.
     */
    SECTION_PROLOGUE(padding_section,,)
	{
	__rodata_region_end = .;
	MPU_ALIGN(__rodata_region_end - ADDR(rom_start));
	} GROUP_LINK_IN(ROMABLE_REGION)
#else
	__rodata_region_end = .;
	MPU_ALIGN(__rodata_region_end - ADDR(rom_start));
#endif
	__rom_region_end = __rom_region_start + . - ADDR(rom_start);
	__rom_region_size = __rom_region_end - __rom_region_start;

    GROUP_END(ROMABLE_REGION)

    /*
     * These are here according to 'arm-zephyr-elf-ld --verbose',
     * before data section.
     */
    /DISCARD/ : {
	*(.got.plt)
	*(.igot.plt)
	*(.got)
	*(.igot)
	}

    GROUP_START(RAMABLE_REGION)

#if ROM_ADDR != RAM_ADDR
	. = RAM_ADDR;
#endif
	/* Align the start of image RAM with the
	 * minimum granularity required by MPU.
	 */
	. = ALIGN(_region_min_align);
	_image_ram_start = .;

	/*
	 * Scatter-compatible SRAM executable section.
	 *
	 * Objects tagged into .sram_text* run from RAMABLE_REGION and are loaded
	 * from ROMABLE_REGION.
	 */
	SECTION_DATA_PROLOGUE(.sram_text,,ALIGN(4))
	{
		__sram_text_start = .;
		*(.sram_text)
		*(".sram_text.*")
		__sram_text_end = .;
	} GROUP_DATA_LINK_IN(RAMABLE_REGION, ROMABLE_REGION)
	__sram_text_size = __sram_text_end - __sram_text_start;
	__sram_text_load_start = LOADADDR(.sram_text);

#if defined(CONFIG_NET_L2_WIFI_SHELL)
/* Capture these stacks before the broad DTCM library placement below. */
SECTION_DATA_PROLOGUE(.wifi_shell_uart_stack, (NOLOAD),)
{
	KEEP(*libzephyr.a:shell_uart.c.obj(.noinit.*shell_uart.c.0))
}
#if defined(CONFIG_BUILD_WITH_TFM)
GROUP_NOLOAD_LINK_IN(RAMABLE_REGION, RAMABLE_REGION)
#else
GROUP_NOLOAD_LINK_IN(DATA_UC, DATA_UC)
#endif

SECTION_DATA_PROLOGUE(.wifi_supplicant_stacks, (NOLOAD),)
{
	KEEP(*libzephyr.a:supp_main.c.obj(.user_stacks .user_stacks.*))
} GROUP_NOLOAD_LINK_IN(RAMABLE_REGION, RAMABLE_REGION)

#endif /* CONFIG_NET_L2_WIFI_SHELL */

/* Located in generated directory. This file is populated by the
 * zephyr_linker_sources() Cmake function.
 */
#include <snippets-ram-sections.ld>

#if defined(CONFIG_USERSPACE)
#define APP_SHARED_ALIGN . = ALIGN(_region_min_align);
#define SMEM_PARTITION_ALIGN MPU_ALIGN

#if defined(CONFIG_COMMON_LIBC_MALLOC_ARENA_SIZE) && \
	(CONFIG_COMMON_LIBC_MALLOC_ARENA_SIZE > 0)
SECTION_DATA_PROLOGUE(.libc_malloc_heap, (NOLOAD),)
{
	. = ALIGN(CONFIG_COMMON_LIBC_MALLOC_ARENA_SIZE);
	__libc_malloc_heap_start = .;
	KEEP(*(data_smem_z_malloc_partition_data*))
	__libc_malloc_heap_end = .;
} GROUP_NOLOAD_LINK_IN(SRAM_HEAP, SRAM_HEAP)
#endif

#include <app_smem.ld>

#if defined(CONFIG_COMMON_LIBC_MALLOC_ARENA_SIZE) && \
	(CONFIG_COMMON_LIBC_MALLOC_ARENA_SIZE > 0)
/* Point the libc malloc partition descriptor at the
 * arena captured in SRAM_HEAP.
 */
z_data_smem_z_malloc_partition_part_start = __libc_malloc_heap_start;
z_data_smem_z_malloc_partition_part_end = __libc_malloc_heap_end;
z_data_smem_z_malloc_partition_part_size = \
	__libc_malloc_heap_end - __libc_malloc_heap_start;
#endif

	_app_smem_size = _app_smem_end - _app_smem_start;
	_app_smem_rom_start = LOADADDR(_APP_SMEM_SECTION_NAME);
#endif  /* CONFIG_USERSPACE */

    GROUP_START(DATA_REGION)

    SECTION_DATA_PROLOGUE(_DATA_SECTION_NAME,,)
	{
	__data_region_start = .;
	__data_start = .;
	*(.data)
	*(".data.*")
	*(".kernel.*")

/* Located in generated directory. This file is populated by the
 * zephyr_linker_sources() Cmake function.
 */
#include <snippets-rwdata.ld>

#ifdef CONFIG_CODE_DATA_RELOCATION
#include <linker_sram_data_relocate.ld>
#endif
	__data_end = .;

	} GROUP_DATA_LINK_IN(RAMABLE_REGION, ROMABLE_REGION)
    __data_size = __data_end - __data_start;
    __data_load_start = LOADADDR(_DATA_SECTION_NAME);

    __data_region_load_start = LOADADDR(_DATA_SECTION_NAME);

#include <zephyr/linker/common-ram.ld>
#include <zephyr/linker/kobject-data.ld>

#include <zephyr/linker/cplusplus-ram.ld>

/* Located in generated directory. This file is populated by the
 * zephyr_linker_sources() Cmake function.
 */
#include <snippets-data-sections.ld>

    __data_region_end = .;

#if DT_NODE_HAS_STATUS(DT_CHOSEN(zephyr_dtcm), okay) && !defined(CONFIG_SRW1500_SRAM_RECOVERY)
GROUP_START(DTCM)

	SECTION_PROLOGUE(_DTCM_BSS_SECTION_NAME, (NOLOAD),SUBALIGN(4))
	{
		__dtcm_start = .;
		__dtcm_bss_start = .;
		*(.dtcm_bss)
		*(".dtcm_bss.*")
		*libkernel.a:*(.bss .bss*)
		*libzephyr.a:*(.bss .bss*)
		KEEP(*aes.c.obj(.bss.*))
		. = ALIGN(4);
		__dtcm_bss_end = .;
	} GROUP_LINK_IN(DTCM)

	SECTION_PROLOGUE(_DTCM_NOINIT_SECTION_NAME, (NOLOAD),SUBALIGN(4))
	{
		__dtcm_noinit_start = .;
		*(.dtcm_noinit)
		*(".dtcm_noinit.*")
		/* Kernel work stacks can use DTCM and free SRAM for TX metadata. */
		*libkernel.a:system_work_q.c.obj(.noinit.*)
		__dtcm_noinit_end = .;
	} GROUP_LINK_IN(DTCM)

	SECTION_PROLOGUE(_DTCM_DATA_SECTION_NAME,,SUBALIGN(4))
	{
		__dtcm_data_start = .;
		*(.dtcm_data)
		*(".dtcm_data.*")
		*libkernel.a:*(.data .data*)
		*libzephyr.a:*(.data .data*)
/* Located in generated directory. This file is populated by the
 * zephyr_linker_sources() Cmake function. */
#include <snippets-dtcm-section.ld>

		__dtcm_data_end = .;
	} GROUP_LINK_IN(DTCM AT> ROMABLE_REGION)

	__dtcm_end = .;

	__dtcm_data_load_start = LOADADDR(_DTCM_DATA_SECTION_NAME);

GROUP_END(DTCM)
#endif

	/* Uncached region — NPU tensor arena and DMA buffers */
	SECTION_PROLOGUE(.uncached_data,(NOLOAD),SUBALIGN(4))
	{
		. = ALIGN(_region_min_align);
		__sram_data_start_uc__ = .;
		*(.uncached_data*)
		*libsubsys__net__ip.a:net_tc.c.obj(.noinit.*net_tc.c.0)
		/* Keep the kernel-only management stack and event queue out of main RAM. */
		*libsubsys__net__ip.a:net_mgmt.c.obj(.noinit.*)
		. = ALIGN(_region_min_align);
		__sram_data_end_uc__ = .;
	}
#if defined(CONFIG_BUILD_WITH_TFM)
	GROUP_NOLOAD_LINK_IN(RAMABLE_REGION, RAMABLE_REGION)
#else
	GROUP_NOLOAD_LINK_IN(DATA_UC, DATA_UC)
#endif

/* Located in generated directory. This file is populated by the
 * zephyr_linker_sources() Cmake function.
 */
#include <snippets-sections.ld>

/* Place the kernel system heap buffer in the dedicated SRAM_HEAP region. */
SECTION_DATA_PROLOGUE(.system_heap_noinit, (NOLOAD),)
{
	. = ALIGN(8);
	KEEP(*(.noinit.*mempool.c.kheap_buf__system_heap))
	KEEP(*(.noinit.*net_pkt.c.net_buf_data_rx_bufs))
	KEEP(*(.noinit.*net_pkt.c.net_buf_data_tx_bufs))
} GROUP_NOLOAD_LINK_IN(SRAM_HEAP, SRAM_HEAP)

#include <zephyr/linker/debug-sections.ld>

    /DISCARD/ : { *(.note.GNU-stack) }

    SECTION_PROLOGUE(.ARM.attributes, 0,)
	{
	KEEP(*(.ARM.attributes))
	KEEP(*(.gnu.attributes))
	}

/* Output section descriptions are needed for these sections to suppress
 * warnings when "--orphan-handling=warn" is set for lld.
 */
#if defined(CONFIG_LLVM_USE_LLD)
    SECTION_PROLOGUE(.symtab, 0,) { *(.symtab) }
    SECTION_PROLOGUE(.strtab, 0,) { *(.strtab) }
    SECTION_PROLOGUE(.shstrtab, 0,) { *(.shstrtab) }
#endif

#if !defined(CONFIG_BUILD_WITH_TFM) || defined(CONFIG_XIP)
/* Customer-owned allocations */
SECTION_PROLOGUE(.customer_data, (NOLOAD),)
{
    __customer_sram_start = .;
    KEEP(*(.customer_data))
    KEEP(*(.customer_data.*))
    __customer_sram_end = .;
} > SRAM_CUSTOMER

/* NPU-owned allocations */
SECTION_PROLOGUE(.npu_data, (NOLOAD),)
{
    __npu_sram_start = .;
    KEEP(*(.npu_data))
    KEEP(*(.npu_data.*))
    __npu_sram_end = .;
} > SRAM_NPU

/* Sections generated from 'zephyr,memory-region' nodes */
LINKER_DT_SECTIONS()

ASSERT(LENGTH(SRAM_CUSTOMER) == 0x30000,
       "Customer SRAM must be exactly 192 KB")

ASSERT(LENGTH(SRAM_NPU) == 0x40000,
       "NPU SRAM must be exactly 256 KB")

ASSERT(SIZEOF(.customer_data) <= LENGTH(SRAM_CUSTOMER),
       "Customer SRAM overflow")

ASSERT(SIZEOF(.npu_data) <= LENGTH(SRAM_NPU),
       "NPU SRAM overflow")
#endif

/* Must be last in romable region */
SECTION_PROLOGUE(.last_section,,)
{
  /* .last_section contains a fixed word to ensure location counter and actual
   * rom region data usage match when CONFIG_LINKER_LAST_SECTION_ID=y. */
  KEEP(*(.last_section))
} GROUP_LINK_IN(ROMABLE_REGION)

/* To provide the image size as a const expression,
 * calculate this value here. */
_flash_used = LOADADDR(.last_section) + SIZEOF(.last_section) - __rom_region_start;

    SECTION_DATA_PROLOGUE(_BSS_SECTION_NAME,(NOLOAD),)
	{
        /*
         * For performance, BSS section is assumed to be 4 byte aligned and
         * a multiple of 4 bytes
         */
        . = ALIGN(4);
	__bss_start = .; 
	__kernel_ram_start = .;

	*(.bss)
	*(".bss.*")
	*(COMMON)
	*(".kernel_bss.*")

#ifdef CONFIG_CODE_DATA_RELOCATION
#include <linker_sram_bss_relocate.ld>
#endif

		/*
			* As memory is cleared in words only, it is simpler to ensure the BSS
			* section ends on a 4 byte boundary. This wastes a maximum of 3 bytes.
			*/
	__bss_end = ALIGN(4);
	} GROUP_DATA_LINK_IN(RAMABLE_REGION, RAMABLE_REGION)

#include <zephyr/linker/common-noinit.ld>

    /* Define linker symbols */

    __kernel_ram_end = RAM_ADDR + RAM_SIZE;
    __kernel_ram_size = __kernel_ram_end - __kernel_ram_start;

#include <zephyr/linker/ram-end.ld>

    GROUP_END(RAMABLE_REGION)

#ifdef CONFIG_SRW1500_SRAM_RECOVERY
    ASSERT(__rom_region_start == 0x320F2000, "MCUboot SRAM origin changed")
    ASSERT(_flash_used <= 0xE000, "MCUboot load image exceeds its SRAM region")
    ASSERT(__data_region_start >= 0x30000000 && __data_region_end <= 0x30020000,
           "MCUboot initialised data exceeds DTCM")
    ASSERT(__bss_start >= 0x30000000 && __bss_end <= 0x30020000,
           "MCUboot BSS exceeds DTCM")
#endif
    }
