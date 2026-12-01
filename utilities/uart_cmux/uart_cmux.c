/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * Description:  UART CMUX adapter between SDK clients and Zephyr modem pipes.
 */

/**
 * 1. Scope and ownership
 * ----------------------
 * A DLCI (Data Link Connection Identifier) is a logical channel sharing one
 * physical UART. This utility owns UART1 while active and provides a small
 * callback/send API; it has no dependency on MHD or any channel application.
 * Zephyr modem_cmux owns framing, link handshakes and the negotiated link role.
 * The modem UART backend owns UART interrupts and raw byte movement.
 *
 * 2. Architecture
 * ---------------
 *
 * @verbatim
 *   INIT / REGISTER: client thread
 *   ------------------------------
 *   [         rwl_setup_cmux()         ]  rwl_uart_transport.c
 *                    |
 *                    v
 *   [    uart_cmux_register_dlci()     ]  Public API in uart_cmux.c
 *                    |
 *                    v
 *   [  Lock; check cached init result  ]  uart_cmux.c
 *                    |
 *                    v
 *   [   Check UART1 driver is ready    ]  uart_ns16550.c
 *                    |
 *                    v
 *   [     Initialize UART backend      ]  modem_backend_uart.c /
 *                                          modem_backend_uart_isr.c
 *                    |
 *                    v
 *   [         Start RX worker          ]  uart_cmux.c
 *                    |
 *                    v
 *   [ Initialize CMUX; attach backend  ]  modem_cmux.c
 *                    |
 *                    v
 *   [      Create DLCI 1..4 pipes      ]  uart_cmux.c / modem_cmux.c
 *                    |
 *                    v
 *   [   Open UART bus; cache result    ]  modem_pipe.c / uart_cmux.c
 *                    |
 *                    v
 *   [     Store client RX callback     ]  uart_cmux.c
 *
 *   TX: client -> peer
 *   ------------------
 *   [rwl_write_uart() in client thread ]  rwl_uart_transport.c
 *                    |
 *                    v
 *   [         uart_cmux_send()         ]  Public API in uart_cmux.c
 *                    |
 *                    v
 *   [ Lock TX; submit MTU-sized pieces ]  uart_cmux.c
 *                    |
 *                    v
 *   [  Frame data; queue for TX work   ]  modem_pipe.c / modem_cmux.c
 *                    |
 *                    v
 *   [ Queue raw bytes; service TX IRQ  ]  modem_backend_uart.c /
 *                                          modem_backend_uart_isr.c
 *                    |
 *                    v
 *   [       Write UART1 -> peer        ]  uart_ns16550.c
 *
 *   RX: peer -> client
 *   ------------------
 *   [     Read UART1 RX interrupt      ]  uart_ns16550.c
 *                    |
 *                    v
 *   [  Buffer bytes; notify readable   ]  modem_backend_uart_isr.c /
 *                                          modem_backend_uart.c
 *                    |
 *                    v
 *   [  Parse frames; notify DLCI pipe  ]  modem_cmux.c / modem_pipe.c
 *                    |
 *                    v
 *   [  Queue RX work; drain DLCI pipe  ]  uart_cmux.c
 *                    |
 *                    v
 *   [ RX worker calls rwl_cmux_rx_cb() ]  uart_cmux.c -> rwl_uart_transport.c
 *
 *   PM: retention wake
 *   ------------------
 *   [      Restore UART hardware       ]  Platform / UART driver
 *                    |
 *                    v
 *   [ RWL server thread: wake request  ]  rwl_server_exec() in
 *                                          rwl_uart_server.c
 *                    |
 *                    v
 *   [        uart_cmux_resume()        ]  Public API in uart_cmux.c
 *                    |
 *                    v
 *   [  Rearm RX; notify backend pipe   ]  uart_cmux.c / modem_pipe.c
 *                    |
 *                    v
 *   [  Continue normal RX flow above   ]  Existing backend and RX workers
 * @endverbatim
 *
 * Other clients use the same public APIs from their own threads.
 * First send also triggers lazy init. Later calls reuse the cached result.
 * uart_cmux_register_dlci(N, NULL, NULL) unregisters the client callback.
 * uart_cmux_suspend() has no caller; it returns -ENOTSUP.
 * Peer handshakes establish CMUX links.
 * TX success means local acceptance, not peer receipt. RX chunks may split
 * payloads.
 * PM recovery is caller-driven and preserves the session, channels and buffers.
 *
 * 3. Lifetime and concurrency
 * ---------------------------
 * The first register/send call initializes the transport. Channels 1..4 are
 * created before the bus opens so a peer can request supported links before
 * their clients register. Unregistered payload is drained and discarded.
 * Initialization success OR failure is cached until reboot; there is no
 * teardown/retry path for partially initialized modem work items.
 *
 * Pipe notifications execute under a Zephyr pipe spinlock. They only submit
 * work: receiving bytes and invoking clients happens on our dedicated worker.
 * One mutex per channel protects callback/user_data through delivery, allowing
 * unregister to wait for an active callback. Clients must not call this API
 * from a receive callback. The TX mutex serializes complete send() calls;
 * it does not make multiple send() calls one atomic application message.
 *
 * All buffers and the worker stack are statically reserved when this utility
 * is built. Configuration, baud-derived RX sizing and latency assumptions are
 * documented in uart_cmux.h. These assumptions still require load validation.
 *
 * 4. Power-management integration points
 * --------------------------------------
 * The PM caller restores UART hardware, then calls uart_cmux_resume() to
 * rearm reception. The CMUX session, channel bindings, buffers and parser
 * state survive retention unchanged. The IRQ backend retains its callback
 * in driver RAM. Resume rearms RX and signals existing modem receive work.
 * There is no CMUX-owned PM notifier, suspend sequence or hardware PM control.

 */

#include "uart_cmux.h"

#include <errno.h>

#include <zephyr/device.h>
#include <zephyr/kernel.h>
#include <zephyr/modem/backend/uart.h>
#include <zephyr/modem/cmux.h>
#include <zephyr/modem/pipe.h>
#include <zephyr/sys/util.h>

BUILD_ASSERT(UART_CMUX_BAUD_RATE > 0,
	     "CMUX UART needs a nonzero current-speed");
BUILD_ASSERT((UART_CMUX_BUS_RX_BUF_SIZE % 2u) == 0,
	     "CMUX RX needs equal buffer halves");

/* One immutable pipe/work identity plus protected receiver binding per DLCI. */
struct uart_cmux_dlci_ctx {
	uint8_t dlci;
	struct modem_cmux_dlci dlci_inst;
	struct modem_pipe *pipe;
	struct k_work receive_work;
	struct k_mutex callback_lock;
	/* Lock protects the binding and remains held during delivery. */
	uart_cmux_rx_cb_t cb;
	void *cb_user_data;
	/* Queued payload and temporary storage borrowed by callbacks. */
	uint8_t pipe_receive_buf[UART_CMUX_DLCI_RX_BUF_SIZE];
	uint8_t tmp_buf[UART_CMUX_RX_SCRATCH_SIZE];
};

/* Opened on first API use; no raw UART client may share this active device. */
static const struct device *const uart_dev = DEVICE_DT_GET(UART_CMUX_UART_NODE);

/* Raw framed bytes exchanged with the physical UART backend. */
static uint8_t bus_rx_buf[UART_CMUX_BUS_RX_BUF_SIZE]
	__attribute__((section(".uncached_data")));
static uint8_t bus_tx_buf[UART_CMUX_BUS_TX_BUF_SIZE]
	__attribute__((section(".uncached_data")));
/* Work buffers owned by the Zephyr CMUX parser and transmit queue. */
static uint8_t cmux_rx_buf[UART_CMUX_RX_BUF_SIZE]
	__attribute__((section(".uncached_data")));
static uint8_t cmux_tx_buf[UART_CMUX_TX_BUF_SIZE]
	__attribute__((section(".uncached_data")));

static struct modem_backend_uart uart_backend;
static struct modem_cmux cmux;
static struct uart_cmux_dlci_ctx dlci_ctx[UART_CMUX_MAX_DLCI];
/* init_lock protects the attempt/result pair; tx_lock covers each send call. */
static K_MUTEX_DEFINE(init_lock);
static K_MUTEX_DEFINE(tx_lock);
static bool init_attempted;
static int init_result;
/* Pipe notifications run under a spinlock. Reads and application callbacks
 * belong in thread context, outside modem processing.
 */
static struct k_work_q rx_queue;
static Z_THREAD_STACK_DEFINE_IN(rx_stack, UART_CMUX_RX_STACK_SIZE,
				__attribute__((section(".uncached_data"))));

/* Receive processing and pipe notifications. */

/**
 * @brief Drain a channel pipe and deliver payload to its registered receiver.
 *
 * Holds the channel callback mutex through each delivery so unregister waits
 * for any active callback. Data without a receiver is drained and discarded.
 * Receiving stops when the pipe is empty, closed, or reports an error.
 *
 * @param[in] work Receive work item embedded in the channel context.
 *
 * @note Runs on the dedicated RX worker. Callback data borrows tmp_buf until
 *       callback return; read boundaries need not match frames or messages.
 */
static void uart_cmux_receive_work(struct k_work *work)
{
	struct uart_cmux_dlci_ctx *ctx =
		CONTAINER_OF(work, struct uart_cmux_dlci_ctx, receive_work);
	int received;

	while ((received = modem_pipe_receive(ctx->pipe, ctx->tmp_buf,
					      sizeof(ctx->tmp_buf))) > 0) {
		/* Unregister waits for delivery to finish before returning. */
		k_mutex_lock(&ctx->callback_lock, K_FOREVER);
		if (ctx->cb) {
			ctx->cb(ctx->dlci, ctx->tmp_buf, (uint16_t)received,
				ctx->cb_user_data);
		}
		k_mutex_unlock(&ctx->callback_lock);
		/* Drain and discard payload for unregistered channels. */
	}
}

/**
 * @brief Schedule channel receive work when its pipe becomes readable.
 *
 * Repeated readiness events may coalesce; the worker drains the pipe rather
 * than assuming that each notification represents one frame or one message.
 *
 * @param[in] pipe Pipe emitting the event; unused by this handler.
 * @param[in] event Pipe event reported by Zephyr.
 * @param[in] user_data Channel context attached during initialization.
 *
 * @note Runs under the pipe spinlock. Do not receive bytes, acquire a mutex,
 *       or invoke application callbacks in this context.
 */
static void uart_cmux_pipe_handler(struct modem_pipe *pipe,
				   enum modem_pipe_event event,
				   void *user_data)
{
	struct uart_cmux_dlci_ctx *ctx = user_data;

	ARG_UNUSED(pipe);
	if (event == MODEM_PIPE_EVENT_RECEIVE_READY) {
		k_work_submit_to_queue(&rx_queue, &ctx->receive_work);
	}
}

/* Channel setup and one-time transport initialization. */

/**
 * @brief Initialize one data-channel pipe and attach its event handler.
 *
 * Prepares callback synchronization, receive work and pipe backing storage.
 * Channel identities and pipe pointers remain unchanged after bus reception
 * is enabled.
 *
 * @param[in] dlci Data channel number, from 1 through UART_CMUX_MAX_DLCI.
 *
 * @retval 0 Channel initialized successfully.
 * @retval -EIO Pipe initialization returned no pipe.
 *
 * @pre Called only during transport initialization with a valid channel number.
 */
static int uart_cmux_init_dlci(uint8_t dlci)
{
	struct uart_cmux_dlci_ctx *ctx = &dlci_ctx[dlci - 1];
	const struct modem_cmux_dlci_config config = {
		.dlci_address = dlci,
		.receive_buf = ctx->pipe_receive_buf,
		.receive_buf_size = sizeof(ctx->pipe_receive_buf),
	};

	ctx->dlci = dlci;
	k_mutex_init(&ctx->callback_lock);
	k_work_init(&ctx->receive_work, uart_cmux_receive_work);
	ctx->pipe = modem_cmux_dlci_init(&cmux, &ctx->dlci_inst, &config);
	if (!ctx->pipe) {
		return -EIO;
	}

	modem_pipe_attach(ctx->pipe, uart_cmux_pipe_handler, ctx);
	return 0;
}

/**
 * @brief Create the UART backend, CMUX stack, RX worker and data-channel pipes.
 *
 * Attaches the protocol stack to the UART backend and configures all supported
 * channels before opening the physical bus. This permits peer handshakes before
 * individual applications register their receive callbacks.
 *
 * @retval 0 Local UART bus opened successfully.
 * @retval -ENODEV UART device is not ready.
 * @retval -EIO Backend or channel-pipe initialization returned no instance.
 * @return Other negative errors from CMUX attachment or bus opening.
 *
 * @pre Called once from uart_cmux_init_once() while init_lock is held.
 * @note Success does not imply that the peer has connected every data channel.
 */
static int uart_cmux_initialize(void)
{
	/* Transport: UART device and raw byte buffers. */
	const struct modem_backend_uart_config backend_config = {
		.uart = uart_dev,
		.receive_buf = bus_rx_buf,
		.receive_buf_size = sizeof(bus_rx_buf),
		.transmit_buf = bus_tx_buf,
		.transmit_buf_size = sizeof(bus_tx_buf),
	};
	/* Protocol framing and link policy; attached to the UART bus pipe. */
	const struct modem_cmux_config cmux_config = {
		.receive_buf = cmux_rx_buf,
		.receive_buf_size = sizeof(cmux_rx_buf),
		.transmit_buf = cmux_tx_buf,
		.transmit_buf_size = sizeof(cmux_tx_buf),
		.enable_runtime_power_management = false,
		.close_pipe_on_power_save = false,
		.idle_timeout = K_FOREVER,
	};
	struct modem_pipe *bus_pipe;
	int ret;

	if (!device_is_ready(uart_dev)) {
		return -ENODEV;
	}

	bus_pipe = modem_backend_uart_init(&uart_backend, &backend_config);
	if (!bus_pipe) {
		return -EIO;
	}

	k_work_queue_start(&rx_queue, rx_stack, K_THREAD_STACK_SIZEOF(rx_stack),
			   UART_CMUX_RX_PRIORITY, NULL);
	k_thread_name_set(&rx_queue.thread, "uart_cmux_rx");
	modem_cmux_init(&cmux, &cmux_config);

	ret = modem_cmux_attach(&cmux, bus_pipe);
	if (ret < 0) {
		return ret;
	}

	/* Linux can open any supported DLCI before its application registers.
	 * Create all pipes before opening the UART so those handshakes succeed.
	 */
	for (uint8_t dlci = 1; dlci <= UART_CMUX_MAX_DLCI; dlci++) {
		ret = uart_cmux_init_dlci(dlci);
		if (ret < 0) {
			return ret;
		}
	}

	return modem_pipe_open(bus_pipe, K_MSEC(UART_CMUX_BUS_OPEN_TIMEOUT_MS));
}

/**
 * @brief Initialize the transport once and return its cached setup result.
 *
 * Serializes concurrent callers and caches failures as well as success.
 * Resources live until reboot; retrying partial initialization could overwrite
 * work items still owned by Zephyr.
 *
 * @return 0 when initialization succeeded, otherwise the cached negative error.
 *
 * @note Application thread context only; may block on init_lock and bus open.
 */
static int uart_cmux_init_once(void)
{
	int ret;

	/* Cache failures; reinitializing live work items is unsafe. */
	k_mutex_lock(&init_lock, K_FOREVER);
	if (!init_attempted) {
		init_result = uart_cmux_initialize();
		init_attempted = true;
	}
	ret = init_result;
	k_mutex_unlock(&init_lock);
	return ret;
}

/* Public client API. */

/**
 * @brief Register, replace or unregister the receiver for a data channel.
 *
 * Initializes the transport on first use and updates the receiver binding
 * under the channel callback mutex. Unregister waits for active delivery;
 * pending payload is not flushed and the logical channel stays open.
 *
 * @param[in] dlci Data channel number, from 1 through UART_CMUX_MAX_DLCI.
 * @param[in] cb Receiver callback, or NULL to unregister.
 * @param[in] user_data Opaque callback context; unused when cb is NULL.
 *
 * @retval 0 Receiver binding updated successfully.
 * @retval -EINVAL Invalid data channel number.
 * @return Other negative errors from transport initialization.
 *
 * @note Application thread context only. Do not call from an RX callback.
 * @see uart_cmux.h for callback lifetime and receiver-replacement requirements.
 */
int uart_cmux_register_dlci(uint8_t dlci, uart_cmux_rx_cb_t cb, void *user_data)
{
	struct uart_cmux_dlci_ctx *ctx;
	int ret;

	if (dlci == 0 || dlci > UART_CMUX_MAX_DLCI) {
		return -EINVAL;
	}

	ret = uart_cmux_init_once();
	if (ret < 0) {
		return ret;
	}

	/* The lock also waits for any callback using the previous user_data.
	 * It does not flush pending bytes or open/close the logical channel.
	 */
	ctx = &dlci_ctx[dlci - 1];
	k_mutex_lock(&ctx->callback_lock, K_FOREVER);
	ctx->cb = cb;
	ctx->cb_user_data = user_data;
	k_mutex_unlock(&ctx->callback_lock);
	return 0;
}

/**
 * @brief Queue a byte buffer on a data channel using MTU-sized submissions.
 *
 * Holds tx_lock for the complete API write and retries short/zero pipe writes
 * within the TX progress budget. The lock wait has a separate timeout budget.
 * Zephyr transmits accepted bytes asynchronously.
 *
 * @param[in] dlci Data channel number, from 1 through UART_CMUX_MAX_DLCI.
 * @param[in] data Non-NULL buffer, valid and unchanged until this call returns.
 * @param[in] len Number of bytes to submit; must be greater than zero.
 *
 * @retval 0 All input bytes accepted by the local transport.
 * @retval -EINVAL Invalid channel, NULL data, or zero length.
 * @retval -ETIMEDOUT TX progress budget expired with bytes still unaccepted.
 * @return Other negative errors from initialization, locking or transmission.
 *
 * @note Application thread context only. Do not call from an RX callback.
 *       Success does not acknowledge peer receipt. Errors may follow partial
 *       acceptance; blindly retrying the whole buffer may duplicate data.
 */
int uart_cmux_send(uint8_t dlci, const uint8_t *data, uint16_t len)
{
	struct uart_cmux_dlci_ctx *ctx;
	size_t offset = 0;
	int64_t deadline;
	int ret;

	if (!data || len == 0 || dlci == 0 || dlci > UART_CMUX_MAX_DLCI) {
		return -EINVAL;
	}
	ret = uart_cmux_init_once();
	if (ret < 0) {
		return ret;
	}
	ctx = &dlci_ctx[dlci - 1];

	/* Serialize writes; modem_cmux manages the negotiated link role. */
	ret = k_mutex_lock(&tx_lock, K_MSEC(UART_CMUX_TX_LOCK_TIMEOUT_MS));
	if (ret < 0) {
		return ret;
	}
	/* TX progress has its own budget after acquiring the lock. A zero or
	 * short write can mean a closed pipe, flow control or limited TX space.
	 */
	deadline = k_uptime_get() + UART_CMUX_TX_TIMEOUT_MS;
	while (offset < len) {
		ret = modem_pipe_transmit(ctx->pipe, data + offset,
					  MIN(len - offset, UART_CMUX_MTU));
		if (ret < 0) {
			break;
		}
		/* Advance accepted bytes only; retries could duplicate data. */
		offset += (size_t)ret;
		if (offset == len) {
			ret = 0;
			break;
		}
		if (k_uptime_get() >= deadline) {
			ret = -ETIMEDOUT;
			break;
		}
		k_msleep(UART_CMUX_TX_RETRY_DELAY_MS);
	}
	k_mutex_unlock(&tx_lock);
	return ret;
}

/**
 * @brief Retention entry is managed by the platform.
 *
 * Keep this existing API unsupported; retention entry belongs to the platform.
 */
int uart_cmux_suspend(void)
{
	return -ENOTSUP;
}

/**
 * @brief Rearm reception after the PM caller restores UART hardware.
 *
 * The IRQ backend keeps its callback in retained driver data and has no
 * outstanding read request. Rearm its RX interrupt and
 * signal existing modem receive work without resetting the transport.
 */
int uart_cmux_resume(void)
{
	int ret;

	k_mutex_lock(&init_lock, K_FOREVER);
	if (!init_attempted || init_result < 0) {
		ret = init_attempted ? init_result : -ENODEV;
		goto unlock;
	}
	if (!IS_ENABLED(CONFIG_MODEM_BACKEND_UART_ISR)) {
		ret = -ENOTSUP;
		goto unlock;
	}
	uart_irq_rx_disable(uart_dev);
	uart_irq_rx_enable(uart_dev);
	modem_pipe_notify_receive_ready(&uart_backend.pipe);
	ret = 0;
unlock:
	k_mutex_unlock(&init_lock);
	return ret;
}
