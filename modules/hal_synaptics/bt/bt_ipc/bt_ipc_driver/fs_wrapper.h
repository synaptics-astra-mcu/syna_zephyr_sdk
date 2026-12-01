/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/*************************************************************************************************/
/*!
 *  \file
 *
 *  \brief      File system wrapper APIs.
 *
 *  $$LICENSE$$
 */
/*************************************************************************************************/

#ifndef FW_WRAPPER_H
#define FW_WRAPPER_H

#include "pal_types.h"

#ifdef __cplusplus
extern "C" {
#endif


/**************************************************************************************************
  Data Types
**************************************************************************************************/

/**************************************************************************************************
  Function Declarations
**************************************************************************************************/

/* Initialization */

/*************************************************************************************************/
/*!
 *  \brief      Mount the filesystem and open the file.
 *
 *  \param      file_id      file ID.
 */
/*************************************************************************************************/
int file_mnt_open(uint32_t file_id);

/*************************************************************************************************/
/*!
 *  \brief      close the file.
 *
 *  \param      file_handle      File Handle.
 *
 *  \return     close Req response.
 */
/*************************************************************************************************/
int file_close(int file_handle);

/*************************************************************************************************/
/*!
 *  \brief      Returns file size.
 *
 *  \param      file_handle      file handle.
 *  \param      *size   Read size. */
/*************************************************************************************************/
int file_size(int file_handle, int *size);

/*************************************************************************************************/
/*!
 *  \brief      Read data from a file starting at the current position.
 *
 *  \param      file_handle      File handle.
 *  \param      buffer   address for data.
 *  \param      size     Number of bytes to read.
 */
/*************************************************************************************************/
void file_read(int file_handle, void *buffer, uint32_t size);

/*************************************************************************************************/
/*!
 *  \brief      Read data from a certain position of a file.
 *
 *  \param      file_handle      File handle.
 *  \param      buffer   address for data.
 *  \param      offset   offset in bytes from BOF to read from.
 *  \param      size     Number of bytes to read.
 */
/*************************************************************************************************/
void file_seek_read(int file_handle, void *buffer, int offset, uint32_t size);

#ifdef __cplusplus
};
#endif

#endif /* FW_WRAPPER_H */
