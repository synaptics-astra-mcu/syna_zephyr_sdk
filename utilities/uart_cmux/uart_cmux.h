/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * Description:  UART CMUX adapter between SDK clients and Zephyr modem pipes.
 */

/**
 * DLCIs 1..4 share UART1. Channel 0 is reserved for protocol control.
 * The transport starts lazily on first register/send use; applications are
 * not started automatically. See uart_cmux.c for architecture and data paths.
 */
#ifndef UART_CMUX_H
#define UART_CMUX_H

#include <stdint.h>
#include <zephyr/devicetree.h>
#include <zephyr/sys/util.h>

/* Zephyr adapter configuration. Buffer/stack sizes are bytes; delays are ms.
 * Channel 0 is protocol control. UART1 current-speed is the source of truth
 * for the hardware baud; RWL's UART_DEFAULT_BAUDRATE is not used here.
 */
#define UART_CMUX_MTU                    CONFIG_MODEM_CMUX_MTU
#define UART_CMUX_MAX_DLCI               4u
#define UART_CMUX_UART_NODE              DT_NODELABEL(uart1)
#define UART_CMUX_BAUD_RATE \
	DT_PROP(UART_CMUX_UART_NODE, current_speed)

/* UART ISR backend splits the allocation into two equal receive buffers.
 * Size EACH half for bytes arriving during its notification delay plus an
 * assumed 5-ms maximum service delay, then add one frame as margin. This is
 * a sizing budget to validate under load, not a scheduler latency guarantee.
 * Assume 8N1 (10 wire bits/byte). Keep the previous 512-byte minimum per half
 * and round up in 256-byte steps. uint64_t avoids baud*delay overflow.
 * At the default 20-ms notification delay and MTU 127:
 *   115200 baud -> 2 * 512 bytes; 1500000 baud -> 2 * 4096 bytes.
 * These are fixed compile-time allocations; runtime baud changes do not resize.
 */
#define UART_CMUX_BITS_PER_BYTE          10u
#define UART_CMUX_RX_SERVICE_BUDGET_MS   5u
#define UART_CMUX_FRAME_OVERHEAD_BYTES   7u
#define UART_CMUX_RX_HALF_MIN_SIZE       512u
#define UART_CMUX_RX_SIZE_GRANULARITY    256u
#define UART_CMUX_RX_ACCUMULATION_MS \
	(CONFIG_MODEM_BACKEND_UART_ISR_RECEIVE_IDLE_TIMEOUT_MS + \
	 UART_CMUX_RX_SERVICE_BUDGET_MS)
#define UART_CMUX_RX_BYTES_PER_BUDGET \
	DIV_ROUND_UP((uint64_t)UART_CMUX_BAUD_RATE * \
		     UART_CMUX_RX_ACCUMULATION_MS, \
		     UART_CMUX_BITS_PER_BYTE * 1000u)
#define UART_CMUX_RX_HALF_BUF_SIZE \
	ROUND_UP(MAX(UART_CMUX_RX_HALF_MIN_SIZE, \
		     UART_CMUX_RX_BYTES_PER_BUDGET + UART_CMUX_MTU + \
		     UART_CMUX_FRAME_OVERHEAD_BYTES), \
		 UART_CMUX_RX_SIZE_GRANULARITY)
#define UART_CMUX_BUS_RX_BUF_SIZE        (2u * UART_CMUX_RX_HALF_BUF_SIZE)

/* Frame queues, channel queues and scratch storage have independent purposes;
 * do not multiply these by baud. Kernel objects add to the array/stack totals.
 */
#define UART_CMUX_BUS_TX_BUF_SIZE        1024u
#define UART_CMUX_RX_BUF_SIZE            1024u
#define UART_CMUX_TX_BUF_SIZE            1024u
#define UART_CMUX_DLCI_RX_BUF_SIZE       256u
#define UART_CMUX_RX_SCRATCH_SIZE        256u

#define UART_CMUX_RX_STACK_SIZE          2048u
#define UART_CMUX_RX_PRIORITY            1

#define UART_CMUX_BUS_OPEN_TIMEOUT_MS    5000u
#define UART_CMUX_TX_LOCK_TIMEOUT_MS     5000u
#define UART_CMUX_TX_TIMEOUT_MS          5000u
#define UART_CMUX_TX_RETRY_DELAY_MS      1u

/**
 * @brief Receive a chunk of bytes from a registered data channel.
 *
 * Runs on the dedicated RX worker with the channel callback mutex held.
 * The data pointer is borrowed scratch storage valid only during this call;
 * copy it before returning if it must be retained. Keep processing short and
 * nonblocking: one worker serves all channels. Do not call transport APIs
 * from this callback. Chunk boundaries need not match frames or messages.
 *
 * @param dlci Data channel number (1..4).
 * @param data Non-NULL payload pointer, valid until callback return.
 * @param len Number of received bytes, greater than zero.
 * @param user_data Opaque pointer supplied at registration.
 */
typedef void (*uart_cmux_rx_cb_t)(uint8_t dlci, const uint8_t *data,
				  uint16_t len,
				  void *user_data);

/**
 * @brief Install, replace or unregister a channel receiver.
 *
 * Call from an application thread. First use initializes the persistent bus;
 * setup errors remain cached until reboot. Passing NULL as cb unregisters and
 * waits for any active delivery on this channel to finish. The former user_data
 * can then be released, provided it has no other users.
 *
 * This operation neither flushes pending bytes nor opens/closes a DLCI. Stop
 * the remote producer first if replacing a receiver must not mix old/new data.
 * Bytes drained while no receiver is installed are discarded.
 *
 * @param dlci Data channel number (1..4).
 * @param cb Receiver callback, or NULL to unregister.
 * @param user_data Opaque callback context; unused when cb is NULL.
 * @return 0 on success, negative error for an invalid channel or setup failure.
 */
int uart_cmux_register_dlci(uint8_t dlci, uart_cmux_rx_cb_t cb,
			    void *user_data);

/**
 * @brief Submit a complete byte buffer to a data channel.
 *
 * Call from an application thread. Input must be non-NULL and nonempty.
 * Writes are serialized per API call and split into MTU-sized submissions.
 * The caller retains the buffer and must keep it valid/unchanged until return.
 * UART transmission continues asynchronously after local queue acceptance.
 *
 * Lock acquisition and TX progress have separate timeout budgets. A zero return
 * means all bytes were accepted locally, not that the peer received them. An
 * error can follow partial acceptance; whole-message retries may duplicate
 * data. Multi-call application messages need client-layer serialization.
 *
 * @param dlci Data channel number (1..4).
 * @param data Bytes to submit.
 * @param len Number of bytes to submit, greater than zero.
 * @return 0 on complete acceptance, negative error on invalid input, setup,
 *         lock acquisition, pipe transmission or TX progress timeout.
 */
int uart_cmux_send(uint8_t dlci, const uint8_t *data, uint16_t len);

/**
 * @brief Prepare the CMUX transport for a platform-controlled sleep transition.
 *
 * Integration stub: returns -ENOTSUP and leaves transport state unchanged.
 * A future PM coordinator must call this before suspending UART hardware and
 * cancel a state-losing sleep if it fails. There is no automatic PM hook here.
 * Implement peer/client quiescing, TX handling and RX/work synchronization in
 * uart_cmux.c before returning success. Device power control belongs below it.
 *
 * @retval -ENOTSUP Suspend coordination is not implemented.
 * @note PM coordinator thread context only; not an ISR/locked PM notifier API.
 */
int uart_cmux_suspend(void);

/**
 * @brief Restore the CMUX transport after platform-controlled wake.
 *
 * Call after the platform restores UART hardware. Rearms backend reception
 * while retaining CMUX links, buffers, parser and client callbacks.
 * Recovery is caller-driven; no automatic PM hook is installed.
 *
 * @return 0 on success, negative error if uninitialized or unsupported.
 * @note PM coordinator thread context only; not an ISR/locked PM notifier API.
 */
int uart_cmux_resume(void);

#endif /* UART_CMUX_H */
