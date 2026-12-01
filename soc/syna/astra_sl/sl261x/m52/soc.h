/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef __SOC_H_
#define __SOC_H_

#include <cmsis_core_m_defaults.h>

#define GET_BIT_MASK(N_BIT)     ( (1<<N_BIT) - 1 )
#define GET_BIT(VALUE, BIT_POS, N_BIT)  ( (VALUE & (GET_BIT_MASK(N_BIT) << BIT_POS ) ) >> BIT_POS )
#define SET_BIT(VARIABLE, VALUE, BIT_POS, N_BIT)    ( VARIABLE = (VARIABLE & (~(GET_BIT_MASK(N_BIT) << BIT_POS) ) ) | ( (VALUE & GET_BIT_MASK(N_BIT)) << BIT_POS ) )

#define SOCREG_REGION(addr)		((addr-0xF0000000 + 0xD0000000))

#define GET_VALUE(a)			(*(volatile unsigned int*)((a)))
#define SET_VALUE(a, v)			((*(volatile unsigned int*)((a))) = (v))
#define SET_VALUE_MASK(a, v, m)		SET_VALUE(a, (GET_VALUE(a)&(~(m))) | ((v)&(m)))

#define MCU_PPU_S_BASE_ADDRESS		0x58012000
#define MCU_SECCTRL_S_BASE_ADDRESS	0x58020000
#define MCU_GBL_SEC_S_BASE_ADDRESS	0x58024000
#define MCU_GBL_S_BASE_ADDRESS		0x58025000
#define MCU_GBL_NS_BASE_ADDRESS		0x48025000

typedef enum {
	BOOT_SRC_USB_CDC  = 0x0,
	BOOT_SRC_SPI_NOR  = 0x1,
	BOOT_SRC_EMMC     = 0x2,
	BOOT_SRC_SPI_NAND = 0x3,
} boot_src_t;

/**
 * @brief Check the boot source configuration
 *
 * @details Reads the boot strap register to determine the configured boot source.
 *          The boot source determines whether the system should boot from flash,
 *          eMMC, or other configured sources.
 *
 * @return Boot source value from the boot strap register
 * @retval 0x0 Boot from USB-CDC
 * @retval 0x1 Boot from SPI_NOR
 * @retval 0x2 Boot from eMMC
 * @retval 0x3 Boot from SPI_NAND
 * @retval Other values for different boot sources
 */
boot_src_t read_boot_src(void);

#endif /* __SOC_H */
