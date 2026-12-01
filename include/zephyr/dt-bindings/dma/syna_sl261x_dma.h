/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/**
 * @file
 * @brief Vendor-specific DMA peripheral triggering sources.
 *
 * A valid triggering source should be provided when DMA
 * is configured for peripheral to peripheral or memory to peripheral
 * transactions.
 */

#ifndef SYNA_SL261X_DMA_H_
#define SYNA_SL261X_DMA_H_

/** @brief id for UART 0 - RX */
#define DMA_SYNA_TRIG_UART0_RX		0
/** @brief id for UART 1 - RX */
#define DMA_SYNA_TRIG_UART1_RX		1
/** @brief id for UART 2 - RX */
#define DMA_SYNA_TRIG_UART2_RX		2
/** @brief id for UART 3 - RX */
#define DMA_SYNA_TRIG_UART3_RX		3
/** @brief id for I2C 0 - RX */
#define DMA_SYNA_TRIG_I2C0_RX		4
/** @brief id for I2C 1 - RX */
#define DMA_SYNA_TRIG_I2C1_RX		5
/** @brief id for SPI 0 - RX */
#define DMA_SYNA_TRIG_SPI0_RX		6
/** @brief id for I3C - RX */
#define DMA_SYNA_TRIG_I3C_RX		7
/** @brief id for PDM - RX */
#define DMA_SYNA_TRIG_PDM_RX		8
/** @brief id for SPI slave - RX */
#define DMA_SYNA_TRIG_SPI_S_RX		9

/** @brief id for UART 0 - TX */
#define DMA_SYNA_TRIG_UART0_TX		10
/** @brief id for UART 1 - TX */
#define DMA_SYNA_TRIG_UART1_TX		11
/** @brief id for UART 2 - TX */
#define DMA_SYNA_TRIG_UART2_TX		12
/** @brief id for UART 3 - TX */
#define DMA_SYNA_TRIG_UART3_TX		13
/** @brief id for I2C 0 - TX */
#define DMA_SYNA_TRIG_I2C0_TX		14
/** @brief id for I2C 1 - TX */
#define DMA_SYNA_TRIG_I2C1_TX		15
/** @brief id for SPI 0 - TX */
#define DMA_SYNA_TRIG_SPI0_TX		16
/** @brief id for I3C - TX */
#define DMA_SYNA_TRIG_I3C_TX		17
/** @brief id for SPI slave - TX */
#define DMA_SYNA_TRIG_SPI_S_TX		18

/** @brief id for UART 0 - TX */
#define DMA_SYNA_TRIG_UART0_TX_B	19
/** @brief id for UART 1 - TX */
#define DMA_SYNA_TRIG_UART1_TX_B	20
/** @brief id for UART 2 - TX */
#define DMA_SYNA_TRIG_UART2_TX_B	21
/** @brief id for UART 3 - TX */
#define DMA_SYNA_TRIG_UART3_TX_B	22
/** @brief id for I2C 0 - TX */
#define DMA_SYNA_TRIG_I2C0_TX_B		23
/** @brief id for I2C 1 - TX */
#define DMA_SYNA_TRIG_I2C1_TX_B		24
/** @brief id for SPI 0 - TX */
#define DMA_SYNA_TRIG_SPI0_TX_B		25
/** @brief id for I3C - TX */
#define DMA_SYNA_TRIG_I3C_TX_B		26

#endif /* SYNA_SL261X_DMA_H_ */
