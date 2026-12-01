/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/**
 * @file    sm_ipc.c
 * @brief   IPC Manager task for handling MB3 mailbox System Management commands
 */

/* ****************************** Include files ********************************* */
#include "sm_ipc.h"
#include "logger.h"
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/mbox.h>
#include <zephyr/logging/log.h>
#include "sys_mng.h"
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include "pm_core.h"

LOG_MODULE_DECLARE(sm_pm, CONFIG_SM_PM_LOG_LEVEL);

/* --------------------------- Local configuration --------------------------- */
/* Task sizing/priority (moved from header) */
#ifndef DEFAULT_TASK_STACK_DEPTH
#define DEFAULT_TASK_STACK_DEPTH           1024
#endif

#ifndef SM_IPC_STACK_DEPTH
#define SM_IPC_STACK_DEPTH                 (DEFAULT_TASK_STACK_DEPTH * 1)
#endif
#define SM_IPC_STACK_SIZE                  (SM_IPC_STACK_DEPTH * sizeof(uint32_t))

#ifndef SM_IPC_TASK_PRIORITY
#define SM_IPC_TASK_PRIORITY               K_PRIO_PREEMPT(8)
#endif

/* IPC mailbox channel index used by SM control plane. */
#ifndef SM_IPC_MBOX_CHANNEL
#define SM_IPC_MBOX_CHANNEL 3U
#endif

/* System Management Commands*/
#ifndef SM_SYSTEM_RESET
#define SM_SYSTEM_RESET                     0xAFF1500E
#endif
#ifndef SM_SYSTEM_OFF
#define SM_SYSTEM_OFF                       0xAFF2500D
#endif
#ifndef SM_SYSTEM_SUSPEND_POWEROFF
#define SM_SYSTEM_SUSPEND_POWEROFF          0xAFF3500C
#endif
#ifndef SM_SYSTEM_SUSPEND_WFI
#define SM_SYSTEM_SUSPEND_WFI               0xAFF4500B
#endif
#ifndef SM_SYSTEM_WARMUP
#define SM_SYSTEM_WARMUP                    0xAFF5500A
#endif

/**
 * Mailbox used for system management commands.
 * Adjust as needed per platform configuration.
 */
#if DT_NODE_EXISTS(DT_NODELABEL(ipc0))
#define SM_IPC_MBOX_DEV DEVICE_DT_GET(DT_NODELABEL(ipc0))
#endif


/*************************** Variable Definitions *****************************/
static const struct device *s_mbox_dev;

/*************************** Function definitions *****************************/

/**
 * \brief Validate a system management command value.
 *
 * \param value Command value to validate.
 * \return true if the value represents a supported command, false otherwise.
 */
static bool is_valid_sm_command(uint32_t value)
{
    return (value == SM_SYSTEM_RESET ||
            value == SM_SYSTEM_OFF ||
            value == SM_SYSTEM_SUSPEND_POWEROFF ||
            value == SM_SYSTEM_SUSPEND_WFI ||
            value == SM_SYSTEM_WARMUP);
}

static const char *sm_command_to_string(uint32_t value)
{
    switch (value) {
    case SM_SYSTEM_RESET:
        return "SM_SYSTEM_RESET";
    case SM_SYSTEM_OFF:
        return "SM_SYSTEM_OFF";
    case SM_SYSTEM_SUSPEND_POWEROFF:
        return "SM_SYSTEM_SUSPEND_POWEROFF";
    case SM_SYSTEM_SUSPEND_WFI:
        return "SM_SYSTEM_SUSPEND_WFI";
    case SM_SYSTEM_WARMUP:
        return "SM_SYSTEM_WARMUP";
    default:
        return "SM_SYSTEM_UNKNOWN";
    }
}

#if 0
int pm_domain_get_sleep_mode(void);
/**
 * \brief Process a validated system management command.
 *
 * Calls the corresponding weak hook for the command.
 *
 * \param cmd_value Validated command value.
 * \return          IPC_OK on success, IPC_ERROR_PARAMETER if unknown command.
 */
static int process_sm_command(uint32_t cmd_value)
{
    switch (cmd_value) {
        case SM_SYSTEM_RESET:
            LOG_INF("[IPC_MNG] Action: System Reset Requested");
            break;
        case SM_SYSTEM_OFF:
            LOG_INF("[IPC_MNG] Action: System Power Off Requested");
            mv_sm_set_boot_flag(MV_SOC_STATE_ACTIVE_2_LOWPOWERSTANDBY);
            /*
            if(pm_domain_get_sleep_mode() == 0)
                pm_wakeup_config_timer_timeout_s(10);
            */
            pm_core_suspend(PM_SLEEP_STATE_OFF);
            if (pm_domain_get_sleep_mode() != 0) {
                // FIXME warm_bootup();
            }
            break;
        case SM_SYSTEM_SUSPEND_POWEROFF:
            LOG_INF("[IPC_MNG] Action: System Suspend Poweroff Requested");
            /*
            if(pm_domain_get_sleep_mode() == 0)
                pm_wakeup_config_timer_timeout_s(10);
            */
            pm_core_suspend(PM_SLEEP_STATE_SUSPEND);
            if (pm_domain_get_sleep_mode() != 0) {
                // FIXME resume_from_suspend();
            }
            break;
        case SM_SYSTEM_SUSPEND_WFI:
            LOG_INF("[IPC_MNG] Action: System Suspend WFI (SL1620 mode)");
            break;
        case SM_SYSTEM_WARMUP:
            LOG_INF("[IPC_MNG] Action: System Warmup Requested");
            break;
        default:
            LOG_WRN("[IPC_MNG] Unknown command received: 0x%08X", cmd_value);
            return -EINVAL;
    }

    return 0;
}
#endif

/* *************************** MBOX Callback ******************************* */
static void sm_ipc_mbox_callback(const struct device *dev,
                                 mbox_channel_id_t channel_id,
                                 void *user_data,
                                 struct mbox_msg *data)
{
    uint32_t value = 0U;

    (void)dev;
    (void)channel_id;
    (void)user_data;

    if ((data == NULL) || (data->data == NULL) || (data->size < sizeof(uint32_t))) {
        LOG_ERR("[sm_ipc] invalid mailbox payload (data=%p size=%u)",
                data != NULL ? data->data : NULL,
                data != NULL ? (unsigned int)data->size : 0U);
        return;
    }

    memcpy(&value, data->data, sizeof(value));

    bool valid = is_valid_sm_command(value);

    if (valid) {
        /* Forward the raw command to the sys_mng task queue; all processing
         * happens in vTask_SysMng, not here. */
        if (sys_mng_enqueue_req(value) != 0) {
            LOG_INF("[sm_ipc] ERROR: failed to queue command: 0x%08X", value);
        }

        //int rc = process_sm_command(value);
    } else {
        LOG_INF("[sm_ipc] invalid command received: %s (0x%08X)",
                sm_command_to_string(value),
                value);
    }
}


int sm_ipc_configure(void)
{
#if DT_NODE_EXISTS(DT_NODELABEL(ipc0))
    int rc;

    s_mbox_dev = SM_IPC_MBOX_DEV;
    if (s_mbox_dev == NULL || !device_is_ready(s_mbox_dev)) {
        LOG_ERR("[sm_ipc] mbox device ipc0 not ready");
        return -1;
    }

    rc = mbox_register_callback(s_mbox_dev, (mbox_channel_id_t)SM_IPC_MBOX_CHANNEL,
                                sm_ipc_mbox_callback, NULL);
    if (rc != 0) {
        LOG_ERR("[sm_ipc] failed to register mailbox callback: %d", rc);
        return -1;
    }

    rc = mbox_set_enabled(s_mbox_dev, (mbox_channel_id_t)SM_IPC_MBOX_CHANNEL, true);
    if (rc != 0) {
        LOG_ERR("[sm_ipc] failed to enable mailbox channel %u: %d",
                (unsigned int)SM_IPC_MBOX_CHANNEL,
                rc);
        return -1;
    }

    return 0;
#else
    LOG_ERR("[sm_ipc] no ipc0 devicetree node found for Zephyr mbox API");
    return -1;
#endif
}

void SmIpcInit(void)
{
    if (sm_ipc_configure() != 0) {
        LOG_ERR( "[sm_ipc] ERROR: IPC initialization failed");
    }
}

int SmIpcReinit(void)
{
    s_mbox_dev = SM_IPC_MBOX_DEV;
    /*
     * Dedicated IPC re-initialization for the resume path.
     *
     * ipc_init() is idempotent and returns early once the instance is already
     * marked initialized, so it will NOT re-establish hardware/NVIC state that
     * was lost across suspend/standby. Deinitialize first to force a clean
     * re-initialization, and return status instead of deleting the caller task.
     */
    int rc = mbox_set_enabled(s_mbox_dev, (mbox_channel_id_t)SM_IPC_MBOX_CHANNEL, false);
    rc |= mbox_set_enabled(s_mbox_dev, (mbox_channel_id_t)SM_IPC_MBOX_CHANNEL, true);
    if (rc != 0) {
        LOG_ERR("[sm_ipc] failed to enable mailbox channel %u: %d",
                (unsigned int)SM_IPC_MBOX_CHANNEL,
                rc);
        return -1;
    }

    return 0;
}


/* *************************** Main Task Function ******************************** */

void __attribute__((used)) sm_ipc_task(void)
{
    SmIpcInit();
}
