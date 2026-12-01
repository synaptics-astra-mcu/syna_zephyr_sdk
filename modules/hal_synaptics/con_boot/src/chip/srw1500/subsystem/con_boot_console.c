/*
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Copyright (c) 2026 Synaptics Incorporated
 */
/*
 * Shared bootloader console handoff for BT and WLAN.
 *
 * Bootloader (BL)                 Mailbox                  Host
 * ----------------              ---------                 ----
 * No console update             0x00000000                Poll
 * Publish console address       <address>  ------------>  Save mapped address
 *                               0xAAAAAAAA <------------  ACK console address
 * Append logs to console ring   0xAAAAAAAA                Poll ring write index
 *                                                         Copy unread bytes (*)
 * Publish end of logs           0xFFFFFFFF ------------>  Copy remaining bytes (*)
 * Close console RAM on ACK      0x00000000 <------------  ACK logs processed
 *                                                         Print host buffer (*)
 *
 * (*) CON_BOOT_TRACE_LOG enabled: capture up to 8 KB in a heap buffer;
 *     drop excess content and report truncation after handoff. If allocation
 *     fails, continue the handshake without capturing logs.
 *     Tracing disabled: skip console RAM reads, allocation, and output.
 *
 * Read console metadata only after the address ACK. Handle ring wrap by
 * copying the unread tail before the head. Finish all console RAM reads
 * before the logs-processed ACK; after it, access only the host buffer.
 */

#include <errno.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

#include "con_boot.h"
#include "con_boot_console.h"
#include "con_boot_time.h"
#include "con_boot_trace.h"
#include "con_boot_windows.h"

#define BL_CONSOLE_LOG_OFFSET       8U
#define BL_CONSOLE_TIMEOUT_MS       5000U
#define BL_CONSOLE_POLL_DELAY_MS    1U

#define BL_NO_UPDATE                0x00000000U
#define HOST_RXED_CONS_ADDR         0xAAAAAAAAU
#define END_OF_BL_LOGS              0xFFFFFFFFU
#define HOST_LOGS_PROCESSED         0x00000000U

struct bl_console_log {
	uint32_t buffer;
	uint32_t size;
	uint32_t index;
};

#if defined(CON_BOOT_TRACE_LOG) && CON_BOOT_TRACE_LOG

#define BL_CONSOLE_BUFFER_SIZE 8192U

struct bl_console_buffer {
	char *data;
	size_t size;
	bool allocation_failed;
	bool truncated;
	bool invalid_metadata;
};

static void buffer_console_range(struct bl_console_buffer *buffer,
                                 uint32_t address, uint32_t length)
{
	if (buffer->allocation_failed || length == 0U) {
		return;
	}
	if (length > BL_CONSOLE_BUFFER_SIZE - buffer->size) {
		buffer->truncated = true;
		length = BL_CONSOLE_BUFFER_SIZE - buffer->size;
	}
	if (length != 0U) {
		int32_t ret = con_boot_bus_read(address, buffer->data + buffer->size, length);

		if (ret == 0) {
			buffer->size += length;
		}
	}
}

/* Ring location/size are fixed by BL; validate them once after the address ACK. */
static bool init_console_ring(const con_boot_window *window,
                              volatile const struct bl_console_log *log,
                              uint32_t *ring, uint32_t *ring_size)
{
	uint32_t remote_ring = log->buffer;
	uint32_t size = log->size;
	uint64_t mapped_ring = con_boot_window_remote_to_host(window, remote_ring);

	if (size == 0U || remote_ring < window->target ||
	    (uint64_t)remote_ring + size > (uint64_t)window->target + window->size ||
	    (mapped_ring & ~3ULL) < window->aperture ||
	    ((mapped_ring + size + 3ULL) & ~3ULL) > (uint64_t)window->aperture + window->size) {

		return false;
	}

	*ring = (uint32_t)mapped_ring;
	*ring_size = size;

	return true;
}

static void print_console_buffer(const struct bl_console_buffer *buffer)
{
	bool line_start = true;

	for (size_t i = 0U; i < buffer->size; ++i) {
		unsigned char ch = (unsigned char)buffer->data[i];

		if (ch == '\r' || (ch != '\n' && ch != '\t' && (ch < 0x20U || ch > 0x7eU))) {
			continue;
		}
		if (line_start) {
			fputs("[BL] ", stdout);
		}
		putchar(ch);
		line_start = ch == '\n';
	}
	if (!line_start) {
		putchar('\n');
	}
	if (buffer->truncated) {
		CON_BOOT_TRACE("[BL_CONSOLE_LOG] BL log exceeds 8 KB; further content dropped");
	}
}
#endif //CON_BOOT_TRACE_LOG

static int32_t console_handoff(uint32_t console_mailbox_addr,
                               const con_boot_window *mcu2css_window
#if defined(CON_BOOT_TRACE_LOG) && CON_BOOT_TRACE_LOG
                               , struct bl_console_buffer *buffer
#endif
                               )
{
	bool address_received = false;
	volatile const uint32_t *mailbox = (volatile const uint32_t *)(uintptr_t)console_mailbox_addr;

#if defined(CON_BOOT_TRACE_LOG) && CON_BOOT_TRACE_LOG
	volatile const struct bl_console_log *log = NULL;
	uint32_t ring = 0U, ring_size = 0U, last_index = 0U;
#endif

	uint32_t start_ms = con_boot_time_ms();
	uint64_t window_end;
	int32_t ret;

	if (mcu2css_window == NULL) {
		return -EINVAL;
	}
	window_end = (uint64_t)mcu2css_window->aperture + mcu2css_window->size;

	if ((console_mailbox_addr & 3U) != 0U ||
	    window_end > (uint64_t)UINT32_MAX + 1ULL ||
	    (uint64_t)mcu2css_window->target + mcu2css_window->size > (uint64_t)UINT32_MAX + 1ULL ||
	    console_mailbox_addr < mcu2css_window->aperture ||
	    (uint64_t)console_mailbox_addr + sizeof(*mailbox) > window_end) {

		return -EINVAL;
	}

	while ((uint32_t)(con_boot_time_ms() - start_ms) < BL_CONSOLE_TIMEOUT_MS) {
		uint32_t message = *mailbox;

		switch (message) {
		case BL_NO_UPDATE:
			break;

		case END_OF_BL_LOGS:
		case HOST_RXED_CONS_ADDR:
		{
#if defined(CON_BOOT_TRACE_LOG) && CON_BOOT_TRACE_LOG

			if (log != NULL) {
				if (ring_size == 0U && !init_console_ring(mcu2css_window, log, &ring, &ring_size)) {
					buffer->invalid_metadata = true;
					log = NULL;

				} else {
					uint32_t index = log->index;
					if (index > ring_size) {
						buffer->invalid_metadata = true;
						log = NULL;

					} else {
						if (index < last_index) {
							buffer_console_range(buffer, ring + last_index, ring_size - last_index);
							last_index = 0U;
						}
						buffer_console_range(buffer, ring + last_index, index - last_index);
						last_index = index;
					}
				}
			}

#endif //CON_BOOT_TRACE_LOG
			if (message == END_OF_BL_LOGS) {
				ret = con_boot_bus_write32(console_mailbox_addr, HOST_LOGS_PROCESSED);
				if (ret != 0) {
					CON_BOOT_TRACE("[BL_CONSOLE_LOG] handoff ACK failed: %d", ret);
				}
				return ret;
			}
			break;
		}

		default:
			if (!address_received) {
				address_received = true;

#if defined(CON_BOOT_TRACE_LOG) && CON_BOOT_TRACE_LOG

				uint64_t header = con_boot_window_remote_to_host(mcu2css_window, message) + BL_CONSOLE_LOG_OFFSET;
				if ((message & 3U) != 0U || message < mcu2css_window->target ||
				    (uint64_t)message + BL_CONSOLE_LOG_OFFSET + sizeof(*log) > (uint64_t)mcu2css_window->target + mcu2css_window->size ||
				    (header & 3U) != 0U ||
					header + sizeof(*log) > window_end) {

					buffer->invalid_metadata = true;

				} else if (!buffer->allocation_failed) {
					log = (volatile const struct bl_console_log *)(uintptr_t)header;
				}

#endif //CON_BOOT_TRACE_LOG

				/* ACK before accessing console metadata on the next poll. */
				ret = con_boot_bus_write32(console_mailbox_addr, HOST_RXED_CONS_ADDR);
				if (ret != 0) {
					CON_BOOT_TRACE("[BL_CONSOLE_LOG] console address ACK failed: %d", ret);
					return ret;
				}
			}
			break;
		}
		con_boot_delay_ms(BL_CONSOLE_POLL_DELAY_MS);
	}

	CON_BOOT_TRACE("[BL_CONSOLE_LOG] handoff timed out after %u ms", BL_CONSOLE_TIMEOUT_MS);
	return -ETIMEDOUT;
}

int32_t bl_console_read_and_handoff(uint32_t console_mailbox_addr,
                                    const con_boot_window *mcu2css_window)
{
#if defined(CON_BOOT_TRACE_LOG) && CON_BOOT_TRACE_LOG
	struct bl_console_buffer buffer = { 0 };
	int32_t ret;

	buffer.data = malloc(BL_CONSOLE_BUFFER_SIZE);
	buffer.allocation_failed = buffer.data == NULL;

	ret = console_handoff(console_mailbox_addr, mcu2css_window, &buffer);
	
	print_console_buffer(&buffer);

	if (buffer.invalid_metadata) {
		CON_BOOT_TRACE("[BL_CONSOLE_LOG] invalid console metadata; capture stopped");
	}
	if (buffer.allocation_failed) {
		CON_BOOT_TRACE("[BL_CONSOLE_LOG] allocation failed; some logs were skipped");
	}
	free(buffer.data);
	return ret;
#else
	return console_handoff(console_mailbox_addr, mcu2css_window);
#endif //CON_BOOT_TRACE_LOG
}