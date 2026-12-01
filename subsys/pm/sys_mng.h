/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/*
 * @file sys_mng.h
 *
 * @brief System manager
 */
#ifndef __SYS_MNG_H__
#define __SYS_MNG_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/*******************************************************************************
*                               Macro definitions
*******************************************************************************/
/* Used to define all tasks stack depth */
#define DEFAULT_TASK_STACK_DEPTH           1024
#define SYS_MNG_STACK_DEPTH                (DEFAULT_TASK_STACK_DEPTH * 3)
#define SYS_MNG_STACK_SIZE                 (SYS_MNG_STACK_DEPTH * sizeof(uint32_t))

#define SYS_MNG_TASK_PRIORITY              K_PRIO_PREEMPT(8)

/*******************************************************************************
* Function Name: sys_mng_task
****************************************************************************//**
*
* Creates the system management task and initializes PM core services.
*******************************************************************************/
void sys_mng_task(void);

/*******************************************************************************
* Function Name: warm_bootup
****************************************************************************//**
*
* Performs warm bootup sequence.
*******************************************************************************/
void sys_mng_resume_from_standby(void);
void sys_mng_resume_from_suspend(void);

void    sys_mng_record_wakeup_time(void);
int32_t sys_mng_get_resume_elapsed_ms(void);
int32_t sys_mng_enqueue_req(uint32_t cmd_value);
int32_t sys_mng_process_ipc_command(uint32_t cmd_value);

#ifdef __cplusplus
}
#endif
#endif /* __SYS_MNG_H__ */
