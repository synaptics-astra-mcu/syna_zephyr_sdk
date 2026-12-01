/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef ZEPHYR_UTILITIES_HOST_API_SERVICE_FW_UPDATE_H_
#define ZEPHYR_UTILITIES_HOST_API_SERVICE_FW_UPDATE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>

#include "host_api_utils.h"
#include "service_fw_update_opcodes.h"


//****************************** Include files *********************************

//********************************** Definitions *******************************
#define FW_UPD_CLIENT_PAGE_SIZE_IN_BYTES	(256)	// page size in bytes
//#define FW_UPDATE_NVM_MAGIC_NUM 		(0x46574E56) 							// maqgic num (ASCII of "NVFW")
#define FW_UPDATE_HDR_MAGIC_NUM 		(0x46696C65) 							// Fw Update Header magic num (ASCII of "File")

//********************************** Typedefs *******************************
typedef enum fw_upd_client_cmd
{
	FW_UPD_CLIENT_CMD_NONE = 0, //
	FW_UPD_CLIENT_CMD_START, 	//
	FW_UPD_CLIENT_CMD_WRITE, 	//
	FW_UPD_EVENT_GET_STATUS_CLIENT,  // must be value 3
	FW_UPD_CLIENT_CMD_END 		//
} e_fw_upd_client_cmd;

typedef enum fw_upd_client_state
{
	FW_UPD_CLIENT_STATE_OFF = 0, 	//
	FW_UPD_CLIENT_STATE_IDLE, 		//
	FW_UPD_CLIENT_STATE_BUSY, 		//
	FW_UPD_CLIENT_STATE_ERR 		//
} e_fw_upd_client_state;

typedef enum fw_upd_client_rc 						// FW UPDATE Client Return Cause
{
	FW_UPD_CLIENT_RC_OK = 0,		// 0x00 - Success
	FW_UPD_CLIENT_RC_ERR			// 0x01 - Error
} en_fw_upd_client_rc;


void service_fw_update_task_create(void);
bool service_fw_update_is_ready(void);

#ifdef __cplusplus
}
#endif

#endif /* ZEPHYR_UTILITIES_HOST_API_SERVICE_FW_UPDATE_H_ */
