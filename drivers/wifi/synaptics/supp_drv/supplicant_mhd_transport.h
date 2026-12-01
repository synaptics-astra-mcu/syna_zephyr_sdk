/*
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Copyright (c) 2026 Synaptics Incorporated
 */

#ifndef SUPPLICANT_MHD_TRANSPORT_H
#define SUPPLICANT_MHD_TRANSPORT_H

#include "sup_adap_msg.h"
#include "syna_wifi.h"

struct sup_adap_state {
};

struct sup_adap_assoc_state {
	struct dl_list list;
	mhd_interface_t interface;
	struct drv_assoc_info assoc_info;
	int assoc_indicated;
	int assoc_control_stage;
#if defined(CONFIG_AP) && defined(CONFIG_P2P)
	/* Firmware IE state outlives an individual supplicant driver context. */
	struct wpabuf *go_beacon_ies;
	struct wpabuf *go_probe_ies;
#endif
};

#ifdef CONFIG_P2P
int sup_adap_cleanup_assoc_ies(mhd_ifidx_t interface);
#ifndef ZEPHYR_OS
void sup_adap_complete_assoc_cleanup(sup_adap_msg_t *msg, int result);
#endif
#endif
int32_t sup_adap_process_msg(sup_adap_msg_t *msg);
struct sup_adap_state *sup_adap_transport_state(void);
struct sup_adap_assoc_state *sup_adap_assoc_state_get(mhd_interface_t interface);
const mhd_uint32_t *sup_adap_transport_sta_events(size_t *count);
const mhd_uint32_t *sup_adap_transport_ap_events(size_t *count);
int sup_adap_register_sta_event_handler(mhd_interface_t interface);
int sup_adap_register_ap_event_handler(mhd_interface_t ap_interface);
int sup_adap_register_interface_event_handler(mhd_interface_t interface);

#endif
