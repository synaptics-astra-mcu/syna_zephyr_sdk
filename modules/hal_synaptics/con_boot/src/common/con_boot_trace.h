/*
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Copyright (c) 2026 Synaptics Incorporated
 */
#ifndef CON_BOOT_TRACE_H
#define CON_BOOT_TRACE_H

#if defined(CON_BOOT_TRACE_LOG) && CON_BOOT_TRACE_LOG
#include <stdint.h>
#include <stdio.h>
#include "con_boot_time.h"

#define CON_BOOT_TRACE(fmt, ...) \
	do { \
		const uint32_t trace_ms = con_boot_time_ms(); \
		printf("[%u.%03u] [ CON_BOOT ] " fmt "\n", \
		       (unsigned)(trace_ms / 1000U), \
		       (unsigned)(trace_ms % 1000U), ##__VA_ARGS__); \
	} while (0)
#define CON_BOOT_TRACE_TIME_START(name) \
	const uint32_t name = con_boot_time_ms()
#define CON_BOOT_TRACE_TIME_ELAPSED(name) \
	(con_boot_time_ms() - (name))
#else
#define CON_BOOT_TRACE(...) do { } while (0)
#define CON_BOOT_TRACE_TIME_START(name) do { } while (0)
#define CON_BOOT_TRACE_TIME_ELAPSED(name) 0U
#endif

#endif /* CON_BOOT_TRACE_H */
