/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#if PLATFORM != FVP
#include <stdint.h>
#include <stdio.h>
#include "xspic.h"
#include "memmap_registers.h"

#include "cdax0api.h"

/* File ID for BT subsystem on Sabre */
#define BT_FW_FILE_ID		0x1000	/* BT Firmware file ID */
#define BT_CERT_FILE_ID	0x1001	/* BT security cert file ID */

typedef enum
{
	FILE_INVALID_IND	= 0,  /**< Invalid event */
	FILE_MOUNT_IND		= 1,  /**< File system mounted successfully */
	FILE_OPEN_IND		= 2,  /**< File opened or created Successfully */
	FILE_WRITE_IND		= 3,  /**< File write operation completed successfully */
	FILE_SEEK_IND       = 4,  /**< File seek operation indication */
	FILE_READ_IND		= 5,  /**< File read operation completed successfully */
	FILE_NOT_FOUND_IND  = 6,  /**< File not fount */
	FILE_FORMAT_ERR_IND = 7,  /**< File format error encountered */
	FILE_ERASE_IND      = 8,  /**< File erase operation completed successfully */
	FILE_CLOSE_IND      = 9,  /**< File closed successfully */
	FILE_SIZE_IND       = 10, /**< File size read successfully */
} fs_cb_event_t;

fs_cb_event_t fs_cb_flag;

void fs_dax_cb(u8 u8_FileHdl, t_dax_CallBackEvent en_Event)
{
	printf("\n%s called, Event %x fs_cb_flag:%x \n", __func__, en_Event, fs_cb_flag);

	switch (en_Event)
	{
		case DAXEV_EMPTY:
		case DAXEV_EMPTY1:
		case DAXEV_MOUNT_IND:
			fs_cb_flag = FILE_MOUNT_IND;
			break;

		case DAXEV_OPEN_IND:
		case DAXEV_CREATE_IND:
			fs_cb_flag = FILE_OPEN_IND;
			break;

		case DAXEV_WRITE_IND:
			fs_cb_flag = FILE_WRITE_IND;
			break;

		case DAXEV_SEEK_IND:
			fs_cb_flag = FILE_SEEK_IND;
			break;

		case DAXEV_READ_IND:
			fs_cb_flag = FILE_READ_IND;
			break;

		case DAXEV_FILE_NOT_FOUND:
			fs_cb_flag = FILE_NOT_FOUND_IND;
			break;

		case DAXEV_FORMAT_ERR:
			fs_cb_flag = FILE_FORMAT_ERR_IND;
			break;

		case DAXEV_ERASE_IND:
			fs_cb_flag = FILE_ERASE_IND;
			break;

		case DAXEV_CLOSE_IND:
			fs_cb_flag = FILE_CLOSE_IND;
			break;

		case DAXEV_SIZE_IND:
			fs_cb_flag = FILE_SIZE_IND;
			break;

		default:
			fs_cb_flag = FILE_INVALID_IND;
			break;
	}
}

int file_mnt_open(uint32_t file_id)
{
	int res = 0, file_handle = 0;

	res = p_dax_GetFileHandle(fs_dax_cb);
	if (res < 0)
	{
		printf("Coudn't register file system callback [%x]\n", res);
		return res;
	}

	file_handle = res;

	res = p_dax_MountReq(file_handle);

	while(1)
	{
		if (fs_cb_flag == FILE_MOUNT_IND)
		{
			fs_cb_flag = FILE_INVALID_IND;
			res = p_dax_OpenReq(file_handle, file_id, 0xFFFF, DAX_NAVFIRST+DAX_ACCRW);
			if(res == DAXEV_FILE_NOT_FOUND)
			{
				printf("file not found %x\n", res);
			}
			else
				printf("\nfilesystem open success 0x%X", res);
		}
		else if (fs_cb_flag == FILE_OPEN_IND)
		{
			fs_cb_flag = FILE_INVALID_IND;
			printf("File open success %x\n", res);
			break;
		}
		else if (fs_cb_flag == FILE_NOT_FOUND_IND)
		{
			fs_cb_flag = FILE_INVALID_IND;
			printf("file not found %x\n", res);
		}
		else if (fs_cb_flag == FILE_FORMAT_ERR_IND)
		{
			fs_cb_flag = FILE_INVALID_IND;
			printf("File format error encountered%x\n", res);
		}
	}
	return file_handle;
}

int file_close(int file_handle)
{
	int res = 0;

	res = p_dax_CloseReq(file_handle);

	if (res < 0)
	{
		printf("File close failed %x\n", res);
	}
	while (1)
	{
		if (fs_cb_flag == FILE_CLOSE_IND)
		{
			fs_cb_flag = FILE_INVALID_IND;
			printf("File close success %x\n", res);
			p_dax_FreeFileHandle(file_handle);
			break;
		}
	}
	return res;
}

int file_size(int file_handle, int *size)
{
	int res = 0;

	res = p_dax_GetFileSizeReq(file_handle, (unsigned int*)size);

	if (res < 0)
	{
		printf("Couldn't get file size %x\n", res);
	}
	while (1)
	{
		if (fs_cb_flag == FILE_SIZE_IND)
		{
			fs_cb_flag = FILE_INVALID_IND;
			printf("File size : %d res : %x\n", *size, res) ;
			break;
		}
	}
	return res;
}

void file_read(int file_handle, void *buffer, uint32_t size)
{
	int res = 0;

	res = p_dax_ReadReq(file_handle, buffer, size);

	if (res < 0)
	{
		printf("File read failed size=%u res = %d\n",size, res);
		return;
	}

	while(1)
	{
		if(fs_cb_flag == FILE_READ_IND)
		{
			fs_cb_flag = FILE_INVALID_IND;
			break;
		}
	}
	return;
}

void file_seek_read(int file_handle, void *buffer, int offset, uint32_t size)
{
	int res = 0;

	res = p_dax_SeekReadReq(file_handle, buffer, size, offset);

	if (res < 0)
	{
		printf("File seek read failed size=%u res = %d\n",size, res);
		return;
	}

	while(1)
	{
		if(fs_cb_flag == FILE_READ_IND)
		{
			fs_cb_flag = FILE_INVALID_IND;
			break;
		}
	}
	return;
}
#endif