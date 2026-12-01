/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include "service_fw_update.h"

#include <string.h>

#include <zephyr/sys/byteorder.h>

#include <logger.h>

#include "fw_update.h"
#include "host_api.h"
#include "host_api_internal.h"
#include "host_api_utils.h"

#ifndef LOG_MOD_HOST_API
#define LOG_MOD_HOST_API "HOST_API"
#endif

#define RESET_DELAY_MS 100U

//************************************ Typedefs ********************************

typedef struct write_client_cmd
{
	h_api_header_t header;
	uint8_t	data[FW_UPDATE_PAGE_SIZE_IN_BYTES];
} st_write_client_cmd;


typedef struct app_ver_cmd
{
	h_api_header_t header;
	uint32_t ver;
} st_app_ver_cmd;


typedef uint32_t ImageTypeEnum;

typedef struct fw_upd_clinet_img_desc
{
	en_fw_update_image_type img_type; 	// Type of the image, adjusted to 32-bit
    uint32_t 				img_size;   // Size of the image data in bytes
    uint32_t 				img_enabled;// Enable (1) or disable (0) flag for the image
    uint32_t 				img_offset; // Offset from the beginning of the file to the start of image data
} st_fw_upd_clinet_img_desc;

typedef struct fw_upd_clinet_hdr
{
    uint32_t 					hdr_magic;      // Magic word to identify the start of the file header
    uint32_t 					hdr_ver; 		// Version of the file format, changed to 32-bit
    uint32_t 					hdr_num_images; // Number of images described in this header, changed to 32-bit
    st_fw_upd_clinet_img_desc 	hdr_images[4];   // Array of image descriptors
} st_fw_upd_clinet_hdr;

//**************************** Functions ****************************************

static int32_t 	p_handle_fw_upd_client_start(void);
static int32_t 	p_handle_fw_upd_client_write(void);
static int32_t 	p_handle_fw_upd_client_end(void);

static st_fw_upd_clinet_img_desc g_new_images[FW_UPDATE_IMG_TYPE_LAST];
static uint8_t g_num_images;
static uint8_t g_new_image_index;
static uint32_t g_num_bytes;
static uint8_t g_header_parsing_done;
volatile uint8_t g_fw_upd_client_buf[FW_UPD_CLIENT_PAGE_SIZE_IN_BYTES];


static void put_rc_response(uint8_t *p_output, int32_t rc)
{
	sys_put_le32(FW_UPDATE_RC_SIZE_IN_BYTES, &p_output[4]);
	sys_put_le32((uint32_t)rc, &p_output[sizeof(h_api_header_t)]);
}

static uint32_t get_u32_arg(const uint8_t *p_input)
{
	return sys_get_le32(&p_input[sizeof(h_api_header_t)]);
}

int service_fw_update_opcode_start(uint8_t id, uint8_t *p_input, uint8_t *p_output)
{
	int32_t rc = fw_update_start(get_u32_arg(p_input));

	ARG_UNUSED(id);
	put_rc_response(p_output, rc);
	if (rc != FW_UPDATE_RC_OK) {
		LOG_ERROR(LOG_MOD_HOST_API, "START ERROR! rc=%ld\n", (long)rc);
	}

	return HOST_API_RC_OK;
}

int service_fw_update_opcode_write(uint8_t id, uint8_t *p_input, uint8_t *p_output)
{
	uint32_t image_id = get_u32_arg(p_input);
	uint32_t num_bytes = sys_get_le32(&p_input[4]) - sizeof(uint32_t);
	uint8_t *data = &p_input[sizeof(h_api_header_t) + sizeof(uint32_t)];
	int32_t rc = fw_update_write(image_id, num_bytes, data);

	ARG_UNUSED(id);
	put_rc_response(p_output, rc);
	if (rc != FW_UPDATE_RC_OK) {
		LOG_ERROR(LOG_MOD_HOST_API, "WRITE ERROR! rc=%ld\n", (long)rc);
	}

	return HOST_API_RC_OK;
}

int service_fw_update_opcode_finish(uint8_t id, uint8_t *p_input, uint8_t *p_output)
{
	int32_t rc = fw_update_finish(get_u32_arg(p_input));

	ARG_UNUSED(id);
	put_rc_response(p_output, rc);
	if (rc != FW_UPDATE_RC_OK) {
		LOG_ERROR(LOG_MOD_HOST_API, "FINISH ERROR! rc=%ld\n", (long)rc);
	}

	return HOST_API_RC_OK;
}

int service_fw_update_opcode_install(uint8_t id, uint8_t *p_input, uint8_t *p_output)
{
	uint32_t auto_reset = get_u32_arg(p_input);
	int32_t rc = fw_update_install(auto_reset);

	ARG_UNUSED(id);
	put_rc_response(p_output, rc);
	if (rc != FW_UPDATE_RC_OK) {
		LOG_ERROR(LOG_MOD_HOST_API, "INSTALL ERROR! rc=%ld\n", (long)rc);
	} else if (auto_reset != 0U) {
		host_api_schedule_reset(RESET_DELAY_MS);
	}

	return HOST_API_RC_OK;
}

int service_fw_update_opcode_cancel(uint8_t id, uint8_t *p_input, uint8_t *p_output)
{
	int32_t rc = fw_update_cancel(get_u32_arg(p_input));

	ARG_UNUSED(id);
	put_rc_response(p_output, rc);
	if (rc != FW_UPDATE_RC_OK) {
		LOG_ERROR(LOG_MOD_HOST_API, "CANCEL ERROR! rc=%ld\n", (long)rc);
	}

	return HOST_API_RC_OK;
}

int service_fw_update_opcode_reboot(uint8_t id, uint8_t *p_input, uint8_t *p_output)
{
	int32_t rc;

	ARG_UNUSED(id);
	ARG_UNUSED(p_input);

	rc = fw_update_reboot();
	put_rc_response(p_output, rc);
	if (rc != FW_UPDATE_RC_OK) {
		LOG_ERROR(LOG_MOD_HOST_API, "REBOOT ERROR! rc=%ld\n", (long)rc);
	} else {
		host_api_schedule_reset(RESET_DELAY_MS);
	}

	return HOST_API_RC_OK;
}

int service_fw_update_opcode_accept(uint8_t id, uint8_t *p_input, uint8_t *p_output)
{
	int32_t rc;

	ARG_UNUSED(id);
	ARG_UNUSED(p_input);

	rc = fw_update_accept();
	put_rc_response(p_output, rc);
	if (rc != FW_UPDATE_RC_OK) {
		LOG_ERROR(LOG_MOD_HOST_API, "ACCEPT ERROR! rc=%ld\n", (long)rc);
	}

	return HOST_API_RC_OK;
}

int service_fw_update_opcode_reject(uint8_t id, uint8_t *p_input, uint8_t *p_output)
{
	uint32_t auto_reset = get_u32_arg(p_input);
	int32_t rc = fw_update_reject(auto_reset);

	ARG_UNUSED(id);
	put_rc_response(p_output, rc);
	if (rc != FW_UPDATE_RC_OK) {
		LOG_ERROR(LOG_MOD_HOST_API, "REJECT ERROR! rc=%ld\n", (long)rc);
	} else if (auto_reset != 0U) {
		host_api_schedule_reset(RESET_DELAY_MS);
	}

	return HOST_API_RC_OK;
}

int service_fw_update_opcode_clean(uint8_t id, uint8_t *p_input, uint8_t *p_output)
{
	int32_t rc = fw_update_clean(get_u32_arg(p_input));

	ARG_UNUSED(id);
	put_rc_response(p_output, rc);
	if (rc != FW_UPDATE_RC_OK) {
		LOG_ERROR(LOG_MOD_HOST_API, "CLEAN ERROR! rc=%ld\n", (long)rc);
	}

	return HOST_API_RC_OK;
}

int service_fw_update_opcode_get_info(uint8_t id, uint8_t *p_input, uint8_t *p_output)
{
	st_fw_update_info st_info = { 0 };
	int32_t rc;

	ARG_UNUSED(id);
	ARG_UNUSED(p_input);

	sys_put_le32(sizeof(st_fw_update_info), &p_output[4]);
	rc = fw_update_get_info(&st_info);
	if (rc != FW_UPDATE_RC_OK) {
		LOG_ERROR(LOG_MOD_HOST_API, "GET INFO ERROR! rc=%ld\n", (long)rc);
	}

	memcpy(&p_output[sizeof(h_api_header_t)], &st_info, sizeof(st_info));
	return HOST_API_RC_OK;
}

int service_fw_update_opcode_get_state(uint8_t id, uint8_t *p_input, uint8_t *p_output)
{
	uint32_t state = 0U;
	int32_t rc;

	ARG_UNUSED(id);
	ARG_UNUSED(p_input);

	sys_put_le32(FW_UPDATE_RC_SIZE_IN_BYTES, &p_output[4]);
	rc = fw_update_get_state(&state);
	if (rc != FW_UPDATE_RC_OK) {
		LOG_ERROR(LOG_MOD_HOST_API, "GET STATE ERROR! rc=%ld\n", (long)rc);
	}

	sys_put_le32(state, &p_output[sizeof(h_api_header_t)]);
	return HOST_API_RC_OK;
}

int service_fw_update_opcode_get_component_state(uint8_t id, uint8_t *p_input, uint8_t *p_output)
{
	uint32_t state = 0U;
	int32_t rc = fw_update_get_component_state(get_u32_arg(p_input), &state);

	ARG_UNUSED(id);
	sys_put_le32(FW_UPDATE_RC_SIZE_IN_BYTES, &p_output[4]);
	if (rc != FW_UPDATE_RC_OK) {
		LOG_ERROR(LOG_MOD_HOST_API, "GET COMPONENT STATE ERROR! rc=%ld\n", (long)rc);
	}

	sys_put_le32(state, &p_output[sizeof(h_api_header_t)]);
	return HOST_API_RC_OK;
}

int service_fw_update_opcode_get_failure(uint8_t id, uint8_t *p_input, uint8_t *p_output)
{
	uint32_t failure = 0U;
	int32_t rc;

	ARG_UNUSED(id);
	ARG_UNUSED(p_input);

	sys_put_le32(FW_UPDATE_RC_SIZE_IN_BYTES, &p_output[4]);
	rc = fw_update_get_failure(&failure);
	if (rc != FW_UPDATE_RC_OK) {
		LOG_ERROR(LOG_MOD_HOST_API, "GET FAILURE ERROR! rc=%ld\n", (long)rc);
	}

	sys_put_le32(failure, &p_output[sizeof(h_api_header_t)]);
	return HOST_API_RC_OK;
}

int service_fw_update_opcode_get_component_failure(uint8_t id, uint8_t *p_input, uint8_t *p_output)
{
	uint32_t failure = 0U;
	int32_t rc = fw_update_get_component_failure(get_u32_arg(p_input), &failure);

	ARG_UNUSED(id);
	sys_put_le32(FW_UPDATE_RC_SIZE_IN_BYTES, &p_output[4]);
	if (rc != FW_UPDATE_RC_OK) {
		LOG_ERROR(LOG_MOD_HOST_API, "GET COMPONENT FAILURE ERROR! rc=%ld\n", (long)rc);
	}

	sys_put_le32(failure, &p_output[sizeof(h_api_header_t)]);
	return HOST_API_RC_OK;
}


int	service_fw_update_opcode_client_start(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	int rc = FW_UPD_CLIENT_RC_OK;
	h_api_header_t* ret_header = (h_api_header_t*)p_output;

    rc = p_handle_fw_upd_client_start();
    if (FW_UPDATE_RC_OK != rc)
    {
        LOG_ERROR(LOG_MOD_HOST_API, "FW_UPD_CLIENT_START has failed. rc = %ld\n", (long)rc);
    }


	ret_header->data_length = FW_UPDATE_RC_SIZE_IN_BYTES; 							// set reply data length
	memcpy(p_output + sizeof(h_api_header_t), &rc, FW_UPDATE_RC_SIZE_IN_BYTES); 	// set reply data
	if (rc != FW_UPD_CLIENT_RC_OK) 													// check rc
	{
		LOG_ERROR(LOG_MOD_HOST_API, "FW_UPD_CLIENT_CMD_START ERROR! rc = %ld\n", (long)rc);
	}

	return HOST_API_RC_OK;
}


int	service_fw_update_opcode_client_write(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	int rc = FW_UPDATE_RC_OK;
	h_api_header_t* ret_header = (h_api_header_t*)p_output;
	st_write_client_cmd *input = (st_write_client_cmd*)p_input;


	memcpy((void *)g_fw_upd_client_buf, input->data, input->header.data_length);

	rc = p_handle_fw_upd_client_write();
	if (FW_UPDATE_RC_OK != rc)
	{
		LOG_ERROR(LOG_MOD_HOST_API, "FW_UPD_CLIENT_WRITE has failed. rc = %ld\n", (long)rc);
	}


	ret_header->data_length = FW_UPDATE_RC_SIZE_IN_BYTES; 							// set reply data length
	memcpy(p_output + sizeof(h_api_header_t), &rc, FW_UPDATE_RC_SIZE_IN_BYTES); 	// set reply data
	if (rc != FW_UPD_CLIENT_RC_OK) 													// check rc
	{
		LOG_ERROR(LOG_MOD_HOST_API, "FW_UPD_CLIENT_CMD_WRITE ERROR! rc = %ld\n", (long)rc);
	}
	
	return HOST_API_RC_OK;
}


int	service_fw_update_opcode_client_end(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	int rc = FW_UPDATE_RC_OK;
	h_api_header_t* ret_header = (h_api_header_t*)p_output;

	LOG_DEBUG(LOG_MOD_HOST_API, "EM_TASK_EVENT_FW_UPD_CLIENT_END\n");
	
	rc = p_handle_fw_upd_client_end();
	if (FW_UPDATE_RC_OK != rc)
	{
		LOG_ERROR(LOG_MOD_HOST_API, "FW_UPD_CLIENT_END has failed. rc = %ld\n", (long)rc);
	}

	ret_header->data_length = FW_UPDATE_RC_SIZE_IN_BYTES; 							// set reply data length
	memcpy(p_output + sizeof(h_api_header_t), &rc, FW_UPDATE_RC_SIZE_IN_BYTES); 	// set reply data
	if (rc != FW_UPD_CLIENT_RC_OK) 													// check rc
	{
		LOG_ERROR(LOG_MOD_HOST_API, "FW_UPD_CLIENT_CMD_END ERROR! rc = %ld\n", (long)rc);
	}

	return HOST_API_RC_OK;
}

int	service_fw_update_opcode_client_get_app_ver(uint8_t id, uint8_t* p_input, uint8_t* p_output)
{
	st_app_ver_cmd* ret_msg = (st_app_ver_cmd*)p_output;
	uint8_t version[4];

	ret_msg->ver = 0; 																			// clear ver
	ret_msg->header.data_length = FW_UPDATE_RC_SIZE_IN_BYTES;									// set reply data length

	version[0] = 0;
	version[1] = CONFIG_HOST_API_SDK_VER_MAJOR;
	version[2] = CONFIG_HOST_API_SDK_VER_MINOR;
	version[3] = CONFIG_HOST_API_SDK_VER_REVISION;

	memcpy(&ret_msg->ver, version, FW_UPDATE_RC_SIZE_IN_BYTES);

	return HOST_API_RC_OK;
}



static int32_t p_handle_fw_upd_client_start(void)
{
	int32_t rc = FW_UPDATE_RC_OK;
	uint32_t component_state, global_state;

	// ensure all components are in READY state
	for (uint8_t i = 0; i < FW_UPDATE_IMG_TYPE_LAST; i++)
	{
		// get component state
		rc = fw_update_get_component_state(i, &component_state);
		if (FW_UPDATE_RC_OK != rc)
		{
			LOG_ERROR(LOG_MOD_HOST_API, "%s() - Error on fw_update_get_component_state() for image id %d\n",__func__, i);
			// get state went bad so lets change fw upd client inner state into error and lets get out of here
			goto exit_func;
		}

		LOG_ERROR(LOG_MOD_HOST_API, "component_state for image id #2 %d\n", component_state);
 
		// check state
		if ((FW_UPDATE_STATE_WRITING == component_state) 	||
			(FW_UPDATE_STATE_CANDIDATE == component_state))
		{
			// cancel current component update process
			rc = fw_update_cancel(i);
			if (FW_UPDATE_RC_OK != rc)
			{
				LOG_ERROR(LOG_MOD_HOST_API, "%s() - Error on fw_update_cancel() for image id %d\n",__func__, i);
				// cancel went bad so lets change fw upd client inner state into error and lets get out of here
				goto exit_func;
			}

			// clean current component update process
			rc = fw_update_clean(i);
			if (FW_UPDATE_RC_OK != rc)
			{
				LOG_ERROR(LOG_MOD_HOST_API, "%s() - Error on fw_update_clean() for image id %d\n",__func__, i);
				// clean went bad so lets change fw upd client inner state into error and lets get out of here
				goto exit_func;
			}
		}

		// continue checking state
		if ((FW_UPDATE_STATE_UPDATED 	== component_state) ||
			(FW_UPDATE_STATE_STAGED 	== component_state)	||
			(FW_UPDATE_STATE_READY 		== component_state)	||
			(FW_UPDATE_STATE_REJECTED 	== component_state)	||
			(FW_UPDATE_STATE_FAILED 	== component_state))
		{
			// clean current component update process
			rc = fw_update_clean(i);
			if (FW_UPDATE_RC_OK != rc)
			{
				LOG_ERROR(LOG_MOD_HOST_API, "%s() - Error on fw_update_clean() for image id %d\n",__func__, i);
				// clean went bad so lets change fw upd client inner state into error and lets get out of here
				goto exit_func;
			}
		}
	}

exit_func:
	// global variables that needs to be zero on Start event
	g_header_parsing_done = 0;
	g_num_bytes = 0;
	g_num_images = 0;
    g_new_image_index = 0;

	rc = fw_update_get_state(&global_state);
	if (FW_UPDATE_STATE_READY != global_state)
	{
		LOG_ERROR(LOG_MOD_HOST_API, "%s() - FW Update Global State is differ than FW_UPDATE_STATE_READY (got %d instead)\n",__func__, global_state);
		// global state isn't ready so lets change fw upd client inner state into error and lets get out of here
		rc = FW_UPD_CLIENT_RC_ERR;
	}


	return rc;
}


st_fw_upd_clinet_hdr fw_upd_client_hdr;
static int32_t p_handle_fw_upd_client_write(void)
{
	int32_t rc = FW_UPDATE_RC_OK;
	uint32_t global_state = 0;
	uint8_t i = 0;
#if FW_UPD_CLIENT_PAGE_REMAINDER_HANDLING
	uint32_t remainder_bytes = 0;
#endif
        memset(&fw_upd_client_hdr, 0, sizeof(fw_upd_client_hdr));
	// change fw upd client inner state into busy
	//client_state = FW_UPD_CLIENT_STATE_BUSY;

	// do we need to parse the the fw upd header that is being transmitted by the host on the 1st write request?
	if (!g_header_parsing_done)
	{

		// get global fw update state
		rc = fw_update_get_state(&global_state);
		if (FW_UPDATE_RC_OK != rc)
		{
			LOG_ERROR(LOG_MOD_HOST_API, "%s() - Error on fw_update_get_state()\n",__func__);
			// get state went bad so lets change fw upd client inner state into error and lets get out of here
			goto exit_func;
		}

		// in-case global state is READY, lets read and parse the fw update header
		if (FW_UPDATE_STATE_READY == global_state)
		{
			// extract the fw update header
			memcpy(&fw_upd_client_hdr, (uint8_t*)g_fw_upd_client_buf, sizeof(st_fw_upd_clinet_hdr));

			// magic num validity check
			if (fw_upd_client_hdr.hdr_magic != FW_UPDATE_HDR_MAGIC_NUM)
			{
				LOG_ERROR(LOG_MOD_HOST_API, "%s() - Invalid magic num of fw update header ! expecting 0x%08X while got 0x%08X\n",__func__, FW_UPDATE_HDR_MAGIC_NUM, fw_upd_client_hdr.hdr_magic);
				// wrong magic num, lets change fw upd client inner state into error and lets get out of here
				rc = FW_UPDATE_RC_NOT_SUPPORTED;
				//client_state = FW_UPD_CLIENT_STATE_ERR;
				goto exit_func;
			}

			if (fw_upd_client_hdr.hdr_num_images > FW_UPDATE_IMG_TYPE_LAST)
			{
				LOG_ERROR(LOG_MOD_HOST_API, "%s() - Invalid num of images %d\n",__func__, fw_upd_client_hdr.hdr_num_images);
				// invalid num of images, lets change fw upd client inner state into error and lets get out of here
				rc = FW_UPDATE_RC_NOT_SUPPORTED;
				//client_state = FW_UPD_CLIENT_STATE_ERR;
				goto exit_func;
			}

			// collect info for the images intended to be updated
			for (i = 0; i < fw_upd_client_hdr.hdr_num_images; i++)
			{
				if (fw_upd_client_hdr.hdr_images[i].img_enabled)
				{
					g_new_images[g_num_images++] = fw_upd_client_hdr.hdr_images[i];
				}
			}

			g_header_parsing_done = 1;

			// all went good so far, fw update header has been parsed successfully,
			// lets get out of here till next write event
			goto exit_func;
		}
	}

	// header parsing is over on 1st write event. from now on it is all about fw update write stage...
	if ((g_num_images) && (g_new_image_index < g_num_images))
	{

		// issue a fw update start for the image to be updated
		if (0 == g_num_bytes)
		{
			rc = fw_update_start(g_new_images[g_new_image_index].img_type);
			if (FW_UPDATE_RC_OK != rc)
			{
				LOG_ERROR(LOG_MOD_HOST_API, "%s() - Error on fw_update_start() for image id %d\n",__func__, g_new_images[g_new_image_index].img_type);
				// start went bad so lets change fw upd client inner state into error and lets get out of here
				//client_state = FW_UPD_CLIENT_STATE_ERR;
				goto exit_func;
			}
		}

		// write page data
		rc = fw_update_write(g_new_images[g_new_image_index].img_type, FW_UPD_CLIENT_PAGE_SIZE_IN_BYTES, (uint8_t*)g_fw_upd_client_buf);
		if (FW_UPDATE_RC_OK != rc)
		{
			LOG_ERROR(LOG_MOD_HOST_API, "%s() - Error on fw_update_write() for image id %d\n",__func__, g_new_images[g_new_image_index].img_type);
			// write went bad so lets change fw upd client inner state into error and lets get out of here
			//client_state = FW_UPD_CLIENT_STATE_ERR;
			goto exit_func;
		}
		// accumulate the the written page data
		g_num_bytes += FW_UPD_CLIENT_PAGE_SIZE_IN_BYTES;

		// check if the intended image has been fully written
		if (g_num_bytes >= g_new_images[g_new_image_index].img_size)
		{
#if FW_UPD_CLIENT_PAGE_REMAINDER_HANDLING
			// calc remainder
			remainder_bytes = (g_num_bytes - g_new_images[g_new_image_index].img_size);
#endif

			// write image stage is over, move into fw update finish stage
			rc = fw_update_finish(g_new_images[g_new_image_index].img_type);
			if (FW_UPDATE_RC_OK != rc)
			{
				LOG_ERROR(LOG_MOD_HOST_API, "%s() - Error on fw_update_finish() for image id %d\n",__func__, g_new_images[g_new_image_index].img_type);
				// finish went bad so lets change fw upd client inner state into error and lets get out of here
				//client_state = FW_UPD_CLIENT_STATE_ERR;
				goto exit_func;
			}

			// zero the num bytes counter and forward the image index get ready for the next image to be written
			g_num_bytes = 0;
			g_new_image_index++;

			if (g_new_image_index < g_num_images)
			{

#if FW_UPD_CLIENT_PAGE_REMAINDER_HANDLING
				// do we have a remainder ?
				if (remainder_bytes)
				{
					// issue a fw update start for the image to be updated
					if (0 == g_num_bytes)
					{
						rc = fw_update_start(g_new_images[g_new_image_index].img_type);
						if (FW_UPDATE_RC_OK != rc)
						{
							LOG_ERROR(LOG_MOD_HOST_API, "%s() - Error on fw_update_start() for image id %d\n",__func__, g_new_images[g_new_image_index].img_type);
							// start went bad so lets change fw upd client inner state into error and lets get out of here
							//client_state = FW_UPD_CLIENT_STATE_ERR;
							goto exit_func;
						}
					}

					// write the remainder as the very first data of the next image to be installed
					rc = fw_update_write(g_new_images[g_new_image_index].img_type, remainder_bytes, (uint8_t*)&g_fw_upd_client_buf[FW_UPD_CLIENT_PAGE_SIZE_IN_BYTES - remainder_bytes]);
					if (FW_UPDATE_RC_OK != rc)
					{
						LOG_ERROR(LOG_MOD_HOST_API, "%s() - Error on fw_update_write() for image id %d\n",__func__, g_new_images[g_new_image_index].img_type);
						// write went bad so lets change fw upd client inner state into error and lets get out of here
						//client_state = FW_UPD_CLIENT_STATE_ERR;
						goto exit_func;
					}
					g_num_bytes += remainder_bytes;
				}
#endif
			}
		}
	}

exit_func:

	return rc;
}


static int32_t p_handle_fw_upd_client_end(void)
{
	int32_t rc = FW_UPDATE_RC_OK, auto_reset = 1;


	rc = fw_update_install(auto_reset);
	if (FW_UPDATE_RC_OK != rc)
	{
		LOG_ERROR(LOG_MOD_HOST_API, "%s() - Error on fw_update_install()\n",__func__);
		// install went bad so lets change fw upd client inner state into error and lets get out of here
		//client_state = FW_UPD_CLIENT_STATE_ERR;
		goto exit_func;
	}

	if (auto_reset)
	{											// trigger chip reset
		host_api_schedule_reset(RESET_DELAY_MS);
	}


exit_func:

	return rc;
}



