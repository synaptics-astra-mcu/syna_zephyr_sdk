/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef __SM_COMMON_H__
#define __SM_COMMON_H__

#include <zephyr/kernel.h>

/*******************************************************************************
*                               Macro definitions
*******************************************************************************/
#define CONFIG_SYS_CLOCK_TICKS_PER_SEC_FALLBACK 1000
#define SM_MSG_SIZE		32
#define SM_MSG_BODY_SIZE	(SM_MSG_SIZE - sizeof(short)*2)
#define SM_MSGQ_TOTAL_SIZE	512
#define SM_MSGQ_HEADER_SIZE	SM_MSG_SIZE
#define SM_MSGQ_SIZE		(SM_MSGQ_TOTAL_SIZE - SM_MSGQ_HEADER_SIZE)
#define SM_MSGQ_MSG_COUNT	(SM_MSGQ_SIZE/SM_MSG_SIZE)
/*
 * BOX_PRODUCT_RELEASE related
 * Decide whether we should enter standby or not after bootup.
 */
#define MV_SM_RSTFLAG_COLD		0xFFFF

/* power module message */
#define MV_SoC_STATE_SYSPOWERON		0x0
#define MV_SoC_STATE_COLDBOOT		0x21
#define MV_SM_POWER_FASTBOOT_ENABLE	0x0F
#define MV_SM_POWER_FASTBOOT_DISABLE	0x0E
#define MV_SM_POWER_INSPECT_REQUEST	0xED
#define MV_SM_GET_SUSPEND_RESUME_TIME	0xF2

#define MV_SM_POWER_WAKEUP_SOURCE_REQUEST 3
#define MV_SM_POWER_WARMDOWN_TIME       11
#define MV_SM_POWER_WARMUP_TIME         12
#define MV_SM_POWER_WARMUP_TIME_REQUEST 13
#define MV_SM_POWER_CURR_TIME_REQUEST	19

#define MV_SM_POWER_BOOTUP_FLAG_REQUEST 0xDD

#define MV_SM_POWER_SUSPEND_TYPE_WFI    0x0F1
#define MV_SM_POWER_SUSPEND_TYPE_PWROFF 0x0FF

/* sys module message */
#define MV_SM_GPIO_SET			0x6
#define MV_SM_GPIO_GET			0x7
#define MV_SM_BOARDVER_GET		0x8

/* ir module message */
#define MV_SM_IR_Linuxready		30

/* INPUT message, include IR and Key module */
#define MV_SM_INPUT_DISABLE		0x1
#define MV_SM_INPUT_ENABLE		0x2
#define MV_SM_INPUT_SEND_KEY		0x4

//for light weight standby mode
#ifdef LWSTANDBY_ENABLE
#define MV_SM_INPUT_POWERKEY_ONLY	0x5
#endif

/* watchdog module message */
#define MV_SM_WD_APP_START		0x12
#define MV_SM_WD_APP_EXIT		0x36
#define MV_SM_WD_APP_CONTINUE		0x63
#define MV_SM_WD_Kickoff		0x24
#define MV_SM_WD_FASTBOOT		0x48

/* temperature module message */
#define MV_SM_TEMP_SAMPLE		0xF0
#define MV_SM_TEMP_CPU_TYPE		0xCC
#define MV_SM_TEMP_CPU_TYPE_B0		0xB0
#define MV_SM_SOC_TSEN_ID		0xDD

/* cec module message */
#define MV_SM_CEC_APPREADY		0x1
#define MV_SM_CEC_INFO			0x2
#define MV_SM_CEC_OSD_INFO		0x3
#define MV_SM_CEC_HDMICTRL_ONOFF	0x4
#define MV_SM_CEC_APP_REQUESTED		0x5
#define MV_SM_CEC_NO_APP_REQUESTED	0x6
#define MV_SM_CEC_ACTIVE_SOURCE_EVENT	0x7
#define MV_SM_CEC_STREAM_PATH_EVENT	0x8
#define MV_SM_CEC_UC_PRESSED_EVENT	0x9
#define MV_SM_CEC_WAKEUP_MSG		0xA
#define MV_SM_CEC_COLD_BOOT		0xB

#define TASK_PRIORITY_1		K_PRIO_PREEMPT(11)
#define TASK_PRIORITY_2		K_PRIO_PREEMPT(10)
#define TASK_PRIORITY_3		K_PRIO_PREEMPT(9)
#define TASK_PRIORITY_4		K_PRIO_PREEMPT(8)

#define TICK_PER_MS		(CONFIG_SYS_CLOCK_TICKS_PER_SEC / 1000)

#define BROADCAST_MSG (-1)

#define MAX_MSG_TYPE (MV_SM_ID_MAX - 1)

/* SM driver ioctl cmd */
#define SM_READ			0x1
#define SM_WRITE		0x2
#define SM_RDWR			0x3
#define SM_Enable_WaitQueue	0x1234
#define SM_Disable_WaitQueue	0x3456

/**
 * \brief Structure representing a message in the SM system.
 */
typedef struct {
    short	m_iModuleID;          /**< Module ID of the message */
    short	m_iMsgLen;            /**< Length of the message body */
    char	m_pucMsgBody[SM_MSG_BODY_SIZE]; /**< Message body */
} MV_SM_Message;

/**
 * \brief Structure representing a message queue in the SM system.
 */
typedef struct {
    int	m_iWrite;             /**< Write index */
    int	m_iRead;              /**< Read index */
    int	m_iWriteTotal;        /**< Total writes */
    int	m_iReadTotal;         /**< Total reads */
    char	m_Padding[SM_MSGQ_HEADER_SIZE - sizeof(int)*4]; /**< Padding */
    char	m_Queue[SM_MSGQ_SIZE]; /**< Queue data */
} MV_SM_MsgQ;

/**
 * \brief Enumeration of SM module IDs.
 */
typedef enum
{
    MV_SM_ID_POWER = 1,       /**< Power module */
    MV_SM_ID_COMM,            /**< Communication module */
    MV_SM_ID_IR,              /**< IR module */
    MV_SM_ID_KEY,             /**< Key module */
    MV_SM_ID_SYS,             /**< System module */
    MV_SM_ID_WDT,             /**< Watchdog module */
    MV_SM_ID_TEMP,            /**< Temperature module */
    MV_SM_ID_VFD,             /**< VFD module */
    MV_SM_ID_SPI,             /**< SPI module */
    MV_SM_ID_I2C,             /**< I2C module */
    MV_SM_ID_UART,            /**< UART module */
    MV_SM_ID_CEC,             /**< CEC module */
    MV_SM_ID_WOL,             /**< WOL module */
    MV_SM_ID_LED,             /**< LED module */
    MV_SM_ID_ETH,             /**< Ethernet module */
    MV_SM_ID_DDR,             /**< DDR module */
    MV_SM_ID_WIFIBT,          /**< WiFi/BT module */
    /* add new module id here */
    MV_SM_ID_DEBUG,           /**< Debug module */
    MV_SM_ID_CONSOLE,         /**< Console module */
    MV_SM_ID_PMIC,            /**< PMIC module */
    MV_SM_ID_AUDIO,           /**< Audio module */
    MV_SM_ID_GPIO,            /**< GPIO module */
    MV_SM_ID_GPIOBTN,         /**< GPIO button module */
    MV_SM_ID_ADCBTN,          /**< ADC button module */
    MV_SM_ID_IPC,             /**< IPC module */
    MV_SM_ID_TIMER,           /**< Timer module */
    MV_SM_ID_MAX,             /**< Maximum module ID */
} mv_sm_module_id_t;

/**
 * \brief Enumeration of wake-up source types.
 */
typedef enum _MV_SM_WAKEUP_SOURCE_TYPE
{
    MV_SM_WAKEUP_SOURCE_INVALID = -1, /**< Invalid wake-up source */
    MV_SM_WAKEUP_SOURCE_IR = 0,       /**< IR wake-up */
    MV_SM_WAKEUP_SOURCE_WIFI,         /**< WiFi wake-up */
    MV_SM_WAKEUP_SOURCE_WOL,          /**< WOL wake-up */
    MV_SM_WAKEUP_SOURCE_VGA,          /**< VGA wake-up */
    MV_SM_WAKEUP_SOURCE_CEC,          /**< CEC wake-up */
    MV_SM_WAKEUP_SOURCE_TIMER,        /**< Timer wake-up */
    MV_SM_WAKEUP_SOURCE_BUTTON,       /**< Button wake-up */
    MV_SM_WAKEUP_SOURCE_BT,           /**< BT wake-up */
    MV_SM_WAKEUP_SOURCE_NUM,          /**< Number of wake-up sources */
} mv_sm_wakeup_source_t;

/**
 * \brief Enumeration of messages from Linux to SM.
 */
typedef enum
{
    MV_SM_POWER_LOWPOWERSTANDBY_REQUEST = 0x10, /**< Low power standby request */
    MV_SM_POWER_NORMALSTANDBY_REQUEST = 0x11,   /**< Normal standby request */
    MV_SM_POWER_STANDBY_REQUEST = 1,            /**< Standby request */
    MV_SM_POWER_SUSPEND_REQUEST = 2,            /**< Suspend request */
    MV_SM_POWER_SYS_RESET = 0xFF,               /**< System reset */
} mv_sm_standby_type;

/**
 * \brief Enumeration of messages from bootloader to SM.
 */
typedef enum
{
    MV_SM_ACTIVE_2_LOWPOWERSTANDBY_RESP = 1,    /**< Response to low power standby */
    MV_SM_ACTIVE_2_NORMALSTANDBY_RESP = 4,      /**< Response to normal standby */
    MV_SM_ACTIVE_2_SUSPEND_RESP = 0xA0,         /**< Response to suspend */
    MV_SM_COLD_2_ACTIVE_RESP = 2,               /**< Response to cold boot */
    MV_SM_LOWPOWERSTANDBY_2_ACTIVE_RESP = 0x10, /**< Response to low power standby to active */
    MV_SM_NORMALSTANDBY_2_ACTIVE_RESP = 7,      /**< Response to normal standby to active */
    MV_SM_SUSPEND_2_ACTIVE_RESP = 6,            /**< Response to suspend to active */
} mv_sm_response_type;

#endif /* __SM_COMMON_H__ */
