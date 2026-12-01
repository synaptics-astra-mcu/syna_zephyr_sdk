/*
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Copyright (c) 2026 Synaptics Incorporated
 */

#ifndef SUPPLICANT_MHD_EVENT_H
#define SUPPLICANT_MHD_EVENT_H

#include "syna_wifi_msg.h"
#include "mhd_wifi_api.h"

extern mhd_iftype_t mhd_interface_get_type(mhd_ifidx_t interface);

static inline int supp_mhd_iftype_is_sta(mhd_iftype_t iftype)
{
    return iftype == MHD_IFTYPE_STATION ||
           iftype == MHD_IFTYPE_P2P_CLIENT ||
           iftype == MHD_IFTYPE_P2P_DEVICE;
}

static inline int supp_mhd_iftype_is_ap(mhd_iftype_t iftype)
{
    return iftype == MHD_IFTYPE_AP ||
           iftype == MHD_IFTYPE_P2P_GO;
}

extern struct dl_list drv_scan_results_list;

void mhd_wifi_common_events_handler(const mhd_event_header_t *event_header,
                                    const uint8_t *event_data,
                                    void *user_data);

#endif