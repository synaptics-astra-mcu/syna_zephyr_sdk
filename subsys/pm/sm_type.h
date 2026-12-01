/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */


#ifndef __COMMON_TYPE_H__
#define __COMMON_TYPE_H__

/*******************************************************************************
*                              Include files
*******************************************************************************/
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

typedef int32_t hresult;

/*******************************************************************************
*                               Macro definitions
*******************************************************************************/
#define E_SUC           (0x00000000)
#define E_ERR           (0x80000000)

#define E_GENERIC_BASE  (0x0000 << 16)

#define E_GEN_SUC(code) (E_SUC | E_GENERIC_BASE | (code&0x0000FFFF))
#define E_GEN_ERR(code) (E_ERR | E_GENERIC_BASE | (code&0x0000FFFF))

#define S_OK            E_GEN_SUC(0x0000)
#define S_FALSE         E_GEN_SUC(0x0001)

#define UNUSED(var) do { (void)(var); } while(0)

#endif  // #ifndef __COMMON_TYPE__
