/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef __SM_IPC_H__
#define __SM_IPC_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

/**************************** System Management Commands ************************ */
#define SM_SYSTEM_RESET                     0xAFF1500E
#define SM_SYSTEM_OFF                       0xAFF2500D
#define SM_SYSTEM_SUSPEND_POWEROFF          0xAFF3500C
#define SM_SYSTEM_SUSPEND_WFI               0xAFF4500B
#define SM_SYSTEM_WARMUP                    0xAFF5500A

/* IPC Manager task API */
void sm_ipc_task(void);
void SmIpcInit(void);
int  SmIpcReinit(void);

#ifdef __cplusplus
}
#endif

#endif /* __SM_IPC_H__ */
