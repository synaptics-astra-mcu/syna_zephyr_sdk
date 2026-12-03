/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef __MHD_TYPES_H_INCLUDED__
#define __MHD_TYPES_H_INCLUDED__

#if !defined(_LANGUAGE_ASSEMBLY) && !defined(__ASSEMBLY__) && !defined(__ASSEMBLER__)

#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>

#if CHAR_BIT != 8 || SHRT_MAX != 32767 || INT_MAX != 2147483647
#error "MHD requires 8-bit char, 16-bit short and 32-bit int"
#endif

typedef signed char mhd_int8_t;
typedef unsigned char mhd_uint8_t;
typedef signed short mhd_int16_t;
typedef unsigned short mhd_uint16_t;
typedef signed int mhd_int32_t;
typedef unsigned int mhd_uint32_t;
typedef size_t mhd_size_t;
typedef ssize_t mhd_ssize_t;
typedef signed long long mhd_int64_t;
typedef unsigned long long mhd_uint64_t;
typedef intptr_t mhd_intptr_t;
typedef uintptr_t mhd_uintptr_t;

typedef char mhd_primitive_width_check[
	(sizeof(mhd_int8_t) == 1 && sizeof(mhd_uint8_t) == 1 &&
	 sizeof(mhd_int16_t) == 2 && sizeof(mhd_uint16_t) == 2 &&
	 sizeof(mhd_int32_t) == 4 && sizeof(mhd_uint32_t) == 4 &&
	 sizeof(mhd_int64_t) == 8 && sizeof(mhd_uint64_t) == 8) ? 1 : -1];

typedef enum
{
	MHD_FALSE = 0,
	MHD_TRUE = 1
} mhd_bool_t;

/* Shared byte-width and member-offset helpers. */
#ifndef NBBY
#define NBBY CHAR_BIT
#endif

#ifndef OFFSETOF
#define OFFSETOF(type, member) offsetof(type, member)
#endif

#ifndef FALSE
#define FALSE 0
#endif

#ifndef TRUE
#define TRUE 1
#endif

#endif /* !assembly */

#endif /* __MHD_TYPES_H_INCLUDED__ */
