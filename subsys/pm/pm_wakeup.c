/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */


/**
* \file    pm_wakeup.c
*
* \brief   Lightweight Wakeup Policy Manager.
*
* Tracks wakeup source configuration, policy state, and wakeup reason.
*
*/


/*******************************************************************************
*                              Include files
*******************************************************************************/

#include "pm_wakeup.h"

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/uart.h>
#include "sys_mng.h"
#include "sm_type.h"
#include <string.h>
#include <limits.h>
#include "pm_domain.h"
#include <zephyr/logging/log.h>

LOG_MODULE_DECLARE(sm_pm, CONFIG_SM_PM_LOG_LEVEL);

/*******************************************************************************
*                              Macro Definitions
*******************************************************************************/

/** \brief Static stack size for wakeup task. */
#define GPIO_STACK_SIZE_WORDS  ((uint16_t)512)
#define GPIO_STACK_SIZE_BYTES  (GPIO_STACK_SIZE_WORDS * sizeof(uint32_t))
#define PM_WAKEUP_TASK_PRIORITY K_PRIO_PREEMPT(8)
/** \brief Notification bit used for UART wake events. */
#define WAKEUP_NOTIFY_UART_RX  (1UL << 31)
/** \brief Notification bit used for timer wake events. */
#define WAKEUP_NOTIFY_TIMER    (1UL << 30)
/** \brief Notification mask for GPIO-based wake events. */
#define WAKEUP_NOTIFY_GPIO_MASK ((1UL << MV_SM_WAKEUP_SOURCE_WIFI) | \
                                 (1UL << MV_SM_WAKEUP_SOURCE_WOL)  | \
                                 (1UL << MV_SM_WAKEUP_SOURCE_BUTTON))

/*******************************************************************************
*                             Variable definitions
*******************************************************************************/

/** \brief Wakeup configuration table by wakeup type. */
static pm_wakeup_src_t s_wakeup_tbl[PM_WAKEUP_MAX];
/** \brief Last wakeup reason captured by PM wakeup manager. */
static pm_wakeup_reason_t s_wakeup_reason;

static k_tid_t s_gpio_wake_task_handle = NULL;
static char s_uart_rx_buf[1];
static bool s_uart_wakeup_armed = false;

K_THREAD_STACK_DEFINE(s_wakeup_task_stack, GPIO_STACK_SIZE_BYTES);
static struct k_thread s_wakeup_task_tcb;
static struct k_event s_wakeup_events;

static int32_t s_wmdn_timer_enable = 0;
static int32_t s_wmup_timer_enable = 0;
static uint32_t s_wmdn_timer_begin;
static uint32_t s_wmup_timer_begin;
static int32_t s_wmdn_timer_interval;
static int32_t s_wmup_timer_interval;
static struct k_timer s_wmup_timer;
static struct k_timer s_wmdn_timer;
static bool s_wmup_timer_started = false;
//static bool s_wmdn_timer_started = false;
static bool s_kernel_timers_initialized = false;
static int32_t s_wmup_timer_id = -1;
static bool s_wmup_timer_is_aon = false;
//static int32_t s_wakeup_time = INT_MAX;
static bool s_wakeup_tasks_created = false;
static int32_t (*s_aon_gpio_enable_fn)(void) = NULL;
static int32_t (*s_aon_gpio_disable_fn)(void) = NULL;

#if DT_NODE_EXISTS(DT_NODELABEL(uart0))
#define PM_WAKEUP_UART_NODE DT_NODELABEL(uart0)
#elif DT_HAS_CHOSEN(zephyr_console)
#define PM_WAKEUP_UART_NODE DT_CHOSEN(zephyr_console)
#endif

#ifdef PM_WAKEUP_UART_NODE
static const struct device *s_uart_dev = DEVICE_DT_GET(PM_WAKEUP_UART_NODE);
#else
static const struct device *s_uart_dev;
#endif

/*******************************************************************************
*                          Function declarations
*******************************************************************************/

static void pm_wakeup_task(void *para, void *parb, void *parc);
static int32_t pm_wakeup_enable_uart_cb(void);
static int32_t pm_wakeup_disable_uart_cb(void);
static int32_t pm_wakeup_disable_timer_cb(void);
static int32_t pm_wakeup_setup_power_up_timer(int32_t msg, bool aon_timer);
static void pm_wakeup_init_default_sources(void);
static void pm_wakeup_timer_timeout_handler(void);
static void pm_wakeup_timer_cb(struct k_timer *timer);
static void pm_wakeup_powerdown_timer(struct k_timer *timer);
static void pm_wakeup_aon_timer_cb(struct k_timer *timer);

void pm_domain_register_aon_gpio_wakeup_fns(mcu_domain_aon_gpio_fn_t enable_fn,
                                          mcu_domain_aon_gpio_fn_t disable_fn)
{
    s_aon_gpio_enable_fn  = enable_fn;
    s_aon_gpio_disable_fn = disable_fn;
    LOG_DBG("pm_wakeup: registered AON GPIO wakeup functions");
}

int32_t pm_wakeup_enable_aon_gpio_wakeup(void)
{
    if (s_aon_gpio_enable_fn != NULL) {
        LOG_DBG("pm_wakeup: enabling AON GPIO wakeup");
        return s_aon_gpio_enable_fn();
    }
    return 0;
}

int32_t pm_wakeup_disable_aon_gpio_wakeup(void)
{
    if (s_aon_gpio_disable_fn != NULL) {
        return s_aon_gpio_disable_fn();
    }
    return 0;
}

/*******************************************************************************
*                         Board override weak hooks
*******************************************************************************/

/**
 * \brief Weak board hook to enable GPIO wakeup programming.
 *
 * Board-specific code may override this symbol.
 *
 * \return 0 on success.
 */
__attribute__((weak)) int32_t pm_board_enable_gpio_wakeup(void)
{
    return 0;
}

/**
 * \brief Weak board hook to disable GPIO wakeup programming.
 *
 * Board-specific code may override this symbol.
 *
 * \return 0 on success.
 */
__attribute__((weak)) int32_t pm_board_disable_gpio_wakeup(void)
{
    return 0;
}

/**
 * \brief Weak board hook to enable AON GPIO wakeup programming.
 *
 * Board-specific code may override this symbol.
 *
 * \return 0 on success.
 */
__attribute__((weak)) int32_t pm_board_enable_aon_gpio_wakeup(void)
{
    return 0;
}

/**
 * \brief Weak board hook to disable AON GPIO wakeup programming.
 *
 * Board-specific code may override this symbol.
 *
 * \return 0 on success.
 */
__attribute__((weak)) int32_t pm_board_disable_aon_gpio_wakeup(void)
{
    return 0;
}

/*******************************************************************************
*                             Local helper functions
*******************************************************************************/

/**
 * \brief Get wakeup table entry for a wakeup source type.
 *
 * \param type Wakeup source type.
 * \return Pointer to table entry, or NULL when type is out of range.
 */
static pm_wakeup_src_t* pm_wakeup_get_entry(pm_wakeup_type_t type)
{
    if (type >= PM_WAKEUP_MAX)
    {
        return NULL;
    }

    return &s_wakeup_tbl[type];
}

/**
 * \brief Check whether a wakeup source is currently enabled.
 *
 * \param src Wakeup source type.
 * \return true if enabled, false otherwise.
 */
static bool pm_wakeup_src_enabled(pm_wakeup_type_t src)
{
    const pm_wakeup_src_t *entry = pm_wakeup_get_entry(src);
    return (entry != NULL) ? entry->enabled : false;
}

static void pm_wakeup_init_default_sources(void)
{
#if 0
    s_wakeup_tbl[PM_WAKEUP_GPIO] = (pm_wakeup_src_t) {
        .type = PM_WAKEUP_GPIO,
        .enabled = true,
        .gpio = {
            .mode = PM_GPIO_WAKE_GROUP,
            .gpio_mask = GPIO_0 | GPIO_1 | GPIO_26,
        },
    };
#endif

    s_wakeup_tbl[PM_WAKEUP_UART] = (pm_wakeup_src_t) {
        .type = PM_WAKEUP_UART,
        .enabled = true,
        .uart = {
#if CONFIG_MODULE_UART_ENABLED
            .uart_id = UART0,
#else
            .uart_id = 0U,
#endif
            .rx_wakeup = true,
        },
    };

    s_wakeup_tbl[PM_WAKEUP_TIMER] = (pm_wakeup_src_t) {
        .type = PM_WAKEUP_TIMER,
        .enabled = true,
        .timer = {
            .timeout_ms = 0U,
            .aon_timer = (PM_WAKEUP_TIMER_AON != 0),
        },
    };
}

/**
 * \brief Lazily create wakeup task when any task-driven source is enabled.
 */
static void pm_wakeup_try_create_task(void)
{
    if (s_wakeup_tasks_created) {
        return;
    }

    if (!(pm_wakeup_src_enabled(PM_WAKEUP_GPIO) ||
          pm_wakeup_src_enabled(PM_WAKEUP_UART) ||
          pm_wakeup_src_enabled(PM_WAKEUP_TIMER))) {
        return;
    }

    LOG_DBG("pm_wakeup: creating wakeup task (gpio=%d uart=%d)",
            pm_wakeup_src_enabled(PM_WAKEUP_GPIO), pm_wakeup_src_enabled(PM_WAKEUP_UART));

    if (!s_kernel_timers_initialized) {
        k_event_init(&s_wakeup_events);
        k_timer_init(&s_wmup_timer, pm_wakeup_timer_cb, NULL);
        k_timer_init(&s_wmdn_timer, pm_wakeup_powerdown_timer, NULL);
        s_kernel_timers_initialized = true;
    }

    s_gpio_wake_task_handle = k_thread_create(&s_wakeup_task_tcb,
                                              s_wakeup_task_stack,
                                              K_THREAD_STACK_SIZEOF(s_wakeup_task_stack),
                                              pm_wakeup_task,
                                              NULL,
                                              NULL,
                                              NULL,
                                              PM_WAKEUP_TASK_PRIORITY,
                                              0,
                                              K_NO_WAIT);
    if (s_gpio_wake_task_handle != NULL) {
        k_thread_name_set(s_gpio_wake_task_handle, "wakeup");
        s_wakeup_tasks_created = true;
        LOG_DBG("pm_wakeup: wakeup task created");
    } else {
        LOG_ERR("pm_wakeup: wakeup task creation failed");
    }
}

/**
 * \brief Flush UART RX path used for wakeup reception.
 *
 * \param id UART instance identifier.
 */
static void uart_flush_rx(void)
{
    uint8_t ch;

    if (s_uart_dev == NULL) {
        return;
    }

    while (uart_poll_in(s_uart_dev, &ch) == 0) {
        ;
    }

    s_uart_rx_buf[0] = '\0';
}

/**
 * \brief UART RX ISR callback used to notify wakeup task.
 *
 * \param event_mask UART event bitmask (unused).
 * \param user_data User callback data (unused).
 */
static void uart_rx_callback(const struct device *dev, void *user_data)
{
    uint8_t ch;

    (void)dev;
    (void)user_data;

    if (s_uart_dev == NULL) {
        return;
    }

    if (uart_irq_update(s_uart_dev) == 0) {
        return;
    }

    while (uart_irq_rx_ready(s_uart_dev)) {
        int rd = uart_fifo_read(s_uart_dev, &ch, 1U);
        if (rd <= 0) {
            break;
        }

        s_uart_rx_buf[0] = (char)ch;
    }

    if (s_gpio_wake_task_handle != NULL) {
        k_event_post(&s_wakeup_events, WAKEUP_NOTIFY_UART_RX);
    }
}

#define TIMER_NO_ERROR 0

/**
 * \brief Stop and clear active wakeup timer resources.
 */
static void disable_timer_interrupts(void)
{
    // FIXME NVIC_DisableIRQ(SLOWCLK_TIMER_IRQn);

    if (s_wmup_timer_started) {
        k_timer_stop(&s_wmup_timer);
        s_wmup_timer_started = false;
    }

    /*if (s_wmup_timer_id >= 0) {
        if (timer_stop((uint32_t)s_wmup_timer_id) != TIMER_NO_ERROR) {
            LOG_INF("wake up timer can't be stopped!");
        }
    } else {
        LOG_DBG("no wake up timer to be stopped!");
    }*/

    s_wmup_timer_enable = 0;
    s_wmup_timer_interval = 0;
    s_wmup_timer_is_aon = false;
}

/**
 * \brief Wakeup timer callback handler.
 */
static void pm_wakeup_timer_timeout_handler(void)
{
    if (s_wmup_timer_started) {
        k_timer_stop(&s_wmup_timer);
        s_wmup_timer_started = false;
    }

    if (s_wmup_timer_id >= 0) {
        k_timer_stop(&s_wmup_timer);
    } else {
        LOG_DBG("no wake up timer to be stopped!");
    }

    s_wmup_timer_enable = 0;
    s_wmup_timer_interval = 0;
    s_wmup_timer_is_aon = false;

    sys_mng_record_wakeup_time();
    if (pm_core_get_state() == PM_SLEEP_STATE_OFF ||
        pm_core_get_state() == PM_SLEEP_STATE_STANDBY) {
        sys_mng_resume_from_standby();
    } else {
        sys_mng_resume_from_suspend();
    }
}

/**
 * \brief Kernel software timer callback.
 *
 * \param timer Zephyr timer handle (unused).
 */
static void pm_wakeup_timer_cb(struct k_timer *timer)
{
    (void)timer;

    if (s_gpio_wake_task_handle != NULL) {
        k_event_post(&s_wakeup_events, WAKEUP_NOTIFY_TIMER);
    }
}

/**
 * \brief AON slow-clock timer callback (ISR context).
 *
 * \param timer_id Timer ID.
 * \param event Timer event.
 */
static void pm_wakeup_aon_timer_cb(struct k_timer *timer) //int32_t timer_id, int event)
{
    /* One-shot AON timer already disabled by timer driver in ISR path. */
    s_wmup_timer_enable = 0;
    s_wmup_timer_interval = 0;
    s_wmup_timer_is_aon = false;
    s_wmup_timer_id = -1;

    if (s_gpio_wake_task_handle != NULL) {
        k_event_post(&s_wakeup_events, WAKEUP_NOTIFY_TIMER);
    }
}

/**
 * \brief Power-down timer callback handler.
 *
 * \param timer Zephyr timer handle (unused).
 */
static void pm_wakeup_powerdown_timer(struct k_timer *timer)
{
    uint32_t cur;

    (void)timer;

    cur = k_uptime_get_32();
    s_wmdn_timer_enable = 0;
    s_wmdn_timer_begin = 0;
    s_wmdn_timer_interval = 0;

    LOG_DBG("power down time out. time begin is %d, interval is %d current is %d",
            s_wmdn_timer_begin, s_wmdn_timer_interval, cur);

    // FIXME: timer_stop/delete
}

/**
 * \brief Configure, start, or stop wakeup timer.
 *
 * When aon_timer is true, uses slow-clock one-shot timer for deep-sleep wake.
 * When aon_timer is false, uses FreeRTOS software timer.
 *
 * \param msg Wakeup interval in seconds; 0 stops active timer.
 * \param aon_timer Selects AON slow-clock timer path when true.
 * \return S_OK on success, S_FALSE on timer operation failure.
 */
static int32_t pm_wakeup_setup_power_up_timer(int32_t msg, bool aon_timer)
{
    int32_t rc;

    if (!pm_wakeup_src_enabled(PM_WAKEUP_TIMER)) {
        return S_OK;
    }

    if (aon_timer) {
        rc = 0; // FIXME timer_init();
        if (rc != TIMER_NO_ERROR) {
            LOG_ERR("timer init failed: %d", rc);
            return S_FALSE;
        }
    }

    if ((msg != 0) && s_wmup_timer_enable && (s_wmup_timer_is_aon != aon_timer)) {
        /* Switch timer backend (SW <-> AON) by stopping the active timer first. */
        if (s_wmup_timer_started) {
            k_timer_stop(&s_wmup_timer);
            s_wmup_timer_started = false;
        }

        if (s_wmup_timer_id >= 0) {
            k_timer_stop(&s_wmup_timer);
            s_wmup_timer_id = -1;
        }

        s_wmup_timer_enable = 0;
        s_wmup_timer_begin = 0;
        s_wmup_timer_interval = 0;
        s_wmup_timer_is_aon = false;
    }

    if ((msg == 0) && s_wmup_timer_enable) {
        if (s_wmup_timer_started) {
            k_timer_stop(&s_wmup_timer);
            s_wmup_timer_started = false;
            s_wmup_timer_enable = 0;
            s_wmup_timer_begin = 0;
            s_wmup_timer_interval = 0;
        }

        if (s_wmup_timer_id >= 0) {
            k_timer_stop(&s_wmup_timer);
            s_wmup_timer_id = -1;
            s_wmup_timer_enable = 0;
            s_wmup_timer_begin = 0;
            s_wmup_timer_interval = 0;
        }
        s_wmup_timer_is_aon = false;
    } else if (msg != 0) {
        if ((s_wmup_timer_enable == 0) && !aon_timer) {
            s_wmup_timer_enable = 1;
            s_wmup_timer_is_aon = false;
            s_wmup_timer_begin = k_uptime_get_32();
            s_wmup_timer_interval = msg * 1000;
            k_timer_start(&s_wmup_timer,
                          K_MSEC((int64_t)s_wmup_timer_interval),
                          K_NO_WAIT);
            s_wmup_timer_started = true;
        } else if ((s_wmup_timer_enable == 0) && aon_timer) {
            struct k_timer slowclk_timer;
            s_wmup_timer_enable = 1;
            s_wmup_timer_is_aon = true;
            k_timer_init(&slowclk_timer, pm_wakeup_aon_timer_cb, NULL);
            k_timer_start(&slowclk_timer, K_MSEC((uint32_t)msg * 1000000U), K_NO_WAIT);
            if (rc != TIMER_NO_ERROR) {
                LOG_ERR("wake up timer can't be start! rc=%d", rc);
                s_wmup_timer_enable = 0;
                s_wmup_timer_begin = 0;
                s_wmup_timer_interval = 0;
                return S_FALSE;
            }
        }
    }

    return S_OK;
}

/**
 * \brief Decode UART wake command from single received character.
 *
 * \return 1 for wake request, 2 for power-status request, 0 otherwise.
 */
static int pm_wakeup_decode_uart_signal(void)
{
    if ((s_uart_rx_buf[0] == 'W') || (s_uart_rx_buf[0] == 'w') || (s_uart_rx_buf[0] == ' ')) {
        return 1;
    }

    if ((s_uart_rx_buf[0] == 'P') || (s_uart_rx_buf[0] == 'p')) {
        return 2;
    }

    return 0;
}

/**
 * \brief Arm non-blocking UART receive for wakeup command detection.
 */
static void pm_wakeup_arm_uart_wakeup_receive(void)
{
    int rc;

    if (s_uart_dev == NULL || !device_is_ready(s_uart_dev)) {
        LOG_ERR("pm_wakeup: UART device is not ready");
        return;
    }

    uart_flush_rx();

    rc = uart_irq_callback_user_data_set(s_uart_dev, uart_rx_callback, NULL);
    if (rc != 0) {
        LOG_ERR("pm_wakeup: failed to set UART IRQ callback (%d)", rc);
        return;
    }

    uart_irq_rx_enable(s_uart_dev);
    irq_enable(DT_IRQN(DT_NODELABEL(ns16550_uart0)));
    s_uart_wakeup_armed = true;
}

/**
 * \brief Abort UART wakeup receive operation.
 */
static void pm_wakeup_disable_uart_wakeup(void)
{
    if (s_uart_dev != NULL) {
        uart_irq_rx_disable(s_uart_dev);
        irq_disable(DT_IRQN(DT_NODELABEL(ns16550_uart0)));
    }
    s_uart_wakeup_armed = false;
}

/**
 * \brief Domain callback to enable UART wake support.
 *
 * \return 0 on success.
 */
static int32_t pm_wakeup_enable_uart_cb(void)
{
    if (s_uart_dev == NULL || !device_is_ready(s_uart_dev)) {
        LOG_ERR("pm_wakeup: UART device unavailable");
        return -ENODEV;
    }

    return 0;
}

/**
 * \brief Domain callback to disable UART wake support.
 *
 * \return 0 on success.
 */
static int32_t pm_wakeup_disable_uart_cb(void)
{
    pm_wakeup_disable_uart_wakeup();
    return 0;
}

/**
 * \brief Domain callback to disable timer wake support.
 *
 * \return 0 on success.
 */
static int32_t pm_wakeup_disable_timer_cb(void)
{
    disable_timer_interrupts();
    return 0;
}

/**
 * \brief Wakeup manager task handling GPIO/UART wake notifications.
 *
 * \param para Task parameter (unused).
 */
static void pm_wakeup_task(void *para, void *parb, void *parc)
{
    uint32_t wakeup_bits;
    uint32_t gpio_bits;
    pm_sleep_state_t state;
    int32_t val;
    bool in_low_power_state;

    (void)para;

    while (1) {
        wakeup_bits = k_event_wait(&s_wakeup_events,
                                   WAKEUP_NOTIFY_UART_RX |
                                   WAKEUP_NOTIFY_TIMER |
                                   WAKEUP_NOTIFY_GPIO_MASK,
                                   true,
                                   K_MSEC(1000));

        if ((wakeup_bits & WAKEUP_NOTIFY_TIMER) != 0U &&
            pm_wakeup_src_enabled(PM_WAKEUP_TIMER)) {
            pm_wakeup_timer_timeout_handler();
        }

        state = pm_core_get_state();
        in_low_power_state = ((PM_SLEEP_STATE_OFF == state) ||
                              (PM_SLEEP_STATE_STANDBY == state) ||
                              (PM_SLEEP_STATE_SUSPEND == state));

        if (pm_wakeup_src_enabled(PM_WAKEUP_UART)) {
            if (!in_low_power_state) {
                if (s_uart_wakeup_armed) {
                    pm_wakeup_disable_uart_wakeup();
                }
            } else if (!s_uart_wakeup_armed) {
                pm_wakeup_arm_uart_wakeup_receive();
            }
        }

        if (in_low_power_state) {

            if ((wakeup_bits & WAKEUP_NOTIFY_UART_RX) != 0U &&
                pm_wakeup_src_enabled(PM_WAKEUP_UART)) {
                s_uart_wakeup_armed = false;
                val = pm_wakeup_decode_uart_signal();
                if (val == 1) {
                    sys_mng_record_wakeup_time();
                    if (pm_core_get_state() == PM_SLEEP_STATE_OFF || 
                        pm_core_get_state() == PM_SLEEP_STATE_STANDBY) {
                        sys_mng_resume_from_standby();
                    } else {
                        sys_mng_resume_from_suspend();
                    }
                } else if (val == 2) {
                    //FIXME board_power_status();
                }
            }

            gpio_bits = (wakeup_bits & WAKEUP_NOTIFY_GPIO_MASK);
            if (gpio_bits != 0U) {
               sys_mng_record_wakeup_time();
                if (pm_core_get_state() == PM_SLEEP_STATE_OFF || 
                    pm_core_get_state() == PM_SLEEP_STATE_STANDBY) {
                    sys_mng_resume_from_standby();
                } else {
                    sys_mng_resume_from_suspend();
                }
            }

            if (pm_wakeup_src_enabled(PM_WAKEUP_UART) && !s_uart_wakeup_armed) {
                pm_wakeup_arm_uart_wakeup_receive();
            }
        }
    }
}

/* wakeup task is created by pm_wakeup_init() */

/*******************************************************************************
*                            Function Definitions
*******************************************************************************/

/**
 * \brief Initialize wakeup manager.
 *
 * Resets wakeup table and reason state, then registers wakeup callbacks
 * with power domain manager.
 */

void pm_wakeup_init(void)
{
    memset(s_wakeup_tbl,
           0,
           sizeof(s_wakeup_tbl));

    pm_wakeup_init_default_sources();

    memset(&s_wakeup_reason,
           0,
           sizeof(s_wakeup_reason));

    pm_domain_register_aon_gpio_wakeup_fns(pm_board_enable_aon_gpio_wakeup, 
                                            pm_board_disable_aon_gpio_wakeup);

    LOG_DBG("pm_wakeup_init: callbacks registered");

    pm_wakeup_try_create_task();
}

/**
 * \brief Enable a single GPIO wakeup source.
 *
 * \param gpio GPIO number to arm as wakeup source.
 */
void pm_wakeup_enable_gpio_single(uint32_t gpio)
{
    pm_wakeup_src_t *src = pm_wakeup_get_entry(PM_WAKEUP_GPIO);
    if (src == NULL) {
        LOG_ERR("pm_wakeup_enable_gpio_single: invalid GPIO source entry");
        return;
    }

    src->enabled = true;
    src->type = PM_WAKEUP_GPIO;
    src->gpio.mode = PM_GPIO_WAKE_SINGLE;
    src->gpio.gpio_num = gpio;

    LOG_DBG("pm_wakeup_enable_gpio_single: enabled gpio=%u", gpio);

    pm_board_enable_gpio_wakeup();

    pm_wakeup_try_create_task();
}

/**
 * \brief Enable a GPIO wakeup group by bitmask.
 *
 * \param gpio_mask Bitmask of GPIO wake sources.
 */
void pm_wakeup_enable_gpio_group(uint32_t gpio_mask)
{
    pm_wakeup_src_t *src = pm_wakeup_get_entry(PM_WAKEUP_GPIO);
    if (src == NULL) {
        LOG_ERR("pm_wakeup_enable_gpio_group: invalid GPIO source entry");
        return;
    }

    src->enabled = true;
    src->type = PM_WAKEUP_GPIO;
    src->gpio.mode = PM_GPIO_WAKE_GROUP;
    src->gpio.gpio_mask = gpio_mask;

    LOG_DBG("pm_wakeup_enable_gpio_group: enabled gpio_mask=0x%08x",
              gpio_mask);

    pm_board_enable_gpio_wakeup();

    pm_wakeup_try_create_task();
}

/**
 * \brief Enable UART wakeup source.
 *
 * \param uart_id UART instance id used for wakeup.
 */
void pm_wakeup_enable_uart(uint32_t uart_id)
{
    pm_wakeup_src_t *src = pm_wakeup_get_entry(PM_WAKEUP_UART);
    if (src == NULL) {
        LOG_ERR("pm_wakeup_enable_uart: invalid UART source entry");
        return;
    }

    src->enabled = true;
    src->type = PM_WAKEUP_UART;
    src->uart.uart_id = uart_id;
    src->uart.rx_wakeup = true;

    LOG_DBG("pm_wakeup_enable_uart: enabled uart_id=%u", uart_id);

    pm_wakeup_enable_uart_cb();
    pm_wakeup_try_create_task();
}

/**
 * \brief Set timer wakeup timeout (backend selected by compile-time macro).
 *
 * \param timeout_ms Timer wakeup timeout in milliseconds.
 */
void pm_wakeup_config_timer_timeout_s(uint32_t timeout_ms)
{
    pm_wakeup_src_t *src = pm_wakeup_get_entry(PM_WAKEUP_TIMER);
    if (src == NULL) {
        LOG_ERR("pm_wakeup_config_timer_timeout_s: invalid TIMER source entry");
        return;
    }

    src->enabled = true;
    src->type = PM_WAKEUP_TIMER;
    src->timer.timeout_ms = timeout_ms;
    src->timer.aon_timer = (PM_WAKEUP_TIMER_AON != 0);

    LOG_DBG("pm_wakeup_config_timer_timeout_s: set timeout_ms=%u aon_timer=%d",
            timeout_ms, src->timer.aon_timer);
}

/**
 * \brief Disable wakeup source by type.
 *
 * \param type Wakeup source type to disable.
 */
void pm_wakeup_enable(pm_wakeup_type_t type)
{
    if ((uint32_t)type == (uint32_t)(PM_WAKEUP_GPIO | PM_WAKEUP_UART | PM_WAKEUP_TIMER)) {
        pm_wakeup_init_default_sources();
        pm_wakeup_enable(PM_WAKEUP_GPIO);
        pm_wakeup_enable(PM_WAKEUP_UART);
        pm_wakeup_enable(PM_WAKEUP_TIMER);
        return;
    }

    {
        pm_wakeup_src_t *src = pm_wakeup_get_entry(type);
        if (src == NULL) {
            LOG_ERR("pm_wakeup_enable: invalid source type=%d", type);
            return;
        }

        if (!src->enabled) {
            pm_wakeup_src_t timer_backup = s_wakeup_tbl[PM_WAKEUP_TIMER];

            pm_wakeup_init_default_sources();

            if ((type != PM_WAKEUP_TIMER) && timer_backup.enabled) {
                s_wakeup_tbl[PM_WAKEUP_TIMER] = timer_backup;
            }

            src = pm_wakeup_get_entry(type);
            if ((src == NULL) || !src->enabled) {
                return;
            }
        }

        switch (type) {
        case PM_WAKEUP_GPIO:
            if (src->gpio.mode == PM_GPIO_WAKE_SINGLE) {
                pm_wakeup_enable_gpio_single(src->gpio.gpio_num);
            } else {
                pm_wakeup_enable_gpio_group(src->gpio.gpio_mask);
            }
            break;

        case PM_WAKEUP_UART:
            pm_wakeup_enable_uart(src->uart.uart_id);
            break;

        case PM_WAKEUP_TIMER:
            LOG_DBG("pm_wakeup_enable: start timer timeout_ms=%u aon_timer=%d",
                    src->timer.timeout_ms, src->timer.aon_timer);

            if (src->timer.timeout_ms > 0U) {
                (void)pm_wakeup_setup_power_up_timer((int32_t)src->timer.timeout_ms,
                                                     src->timer.aon_timer);
            } else {
                LOG_DBG("skip timer start (timeout_ms=%u)", src->timer.timeout_ms);
            }
            break;

        default:
            break;
        }
    }
}

/**
 * \brief Disable wakeup source by type.
 *
 * \param type Wakeup source type to disable.
 */
void pm_wakeup_disable(pm_wakeup_type_t type)
{
    pm_wakeup_src_t *src = pm_wakeup_get_entry(type);
    if (src == NULL) {
        LOG_ERR("pm_wakeup_disable: invalid source type=%d", type);
        return;
    }

    (void)pm_board_disable_gpio_wakeup();
    (void)pm_wakeup_disable_uart_cb();
    (void)pm_wakeup_disable_timer_cb();

    memset(src, 0, sizeof(pm_wakeup_src_t));

    LOG_DBG("pm_wakeup_disable: disabled source type=%d", type);
}

/**
 * \brief Get wakeup source configuration by type.
 *
 * \param type Wakeup source type.
 * \return Pointer to wakeup source configuration, or NULL if out of range.
 */

const pm_wakeup_src_t* pm_wakeup_get(pm_wakeup_type_t type)
{
    return pm_wakeup_get_entry(type);
}

/**
 * \brief Record wakeup reason for later query.
 *
 * \param type Wakeup source type.
 * \param data Source-specific wakeup data.
 */
void pm_wakeup_set_reason(pm_wakeup_type_t type, uint32_t data)
{
    s_wakeup_reason.type = type;
    s_wakeup_reason.data = data;
}

/**
 * \brief Get last recorded wakeup reason.
 *
 * \return Last wakeup reason snapshot.
 */
pm_wakeup_reason_t pm_wakeup_get_reason(void)
{
    return s_wakeup_reason;
}

/**
 * \brief Notify wakeup module from GPIO ISR context.
 *
 * \param port GPIO port index.
 * \param pin GPIO pin index.
 * \param source Mapped wakeup source.
 */
void pm_wakeup_gpio_notify_from_isr(uint32_t port,
                                    uint32_t pin,
                                    pm_wakeup_source_t source)
{
    if (!pm_wakeup_src_enabled(PM_WAKEUP_GPIO)) {
        LOG_DBG("pm_wakeup_signal_from_isr: GPIO wake disabled (port=%u pin=%u src=%d)",
                port, pin, source);
        return;
    }

    if (s_gpio_wake_task_handle != NULL) {
        LOG_DBG("pm_wakeup_signal_from_isr: notify (port=%u pin=%u src=%d)", port, pin, source);
        k_event_post(&s_wakeup_events, 1UL << source);
    } else {
        LOG_ERR("pm_wakeup_signal_from_isr: wakeup task handle is NULL");
    }
}
