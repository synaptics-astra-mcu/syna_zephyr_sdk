/**
 * Copyright (c) 2026 Synaptics Incorporated
 * SPDX-License-Identifier: Apache-2.0
 *
 * @file syna_wifi.h
 * contains Synaptics Wi-Fi driver definitions, API (Linkers) and structures
 */

#include "includes.h"
#include "common.h"
#include "drivers/driver.h"
#include "mhd_wifi_api.h"

#ifndef DRIVER_SYNA_H_
#define DRIVER_SYNA_H_

#include "syna_wifi_msg.h"

#ifdef ZEPHYR_OS
#include "drivers/driver_zephyr.h"
#endif

/* MHD logical interface table capacity, also used by prebuilt builds. */
#define SYNA_MAX_INTERFACES 5U

#define MAX_SCAN_RESULTS 32
#define MAX_BAND_SCAN_RESULTS 32

typedef struct driver_syna_data {
	struct hostapd_data *hapd;
	void *ctx;
	/* Interface identity */
	char ifname[32];
	mhd_interface_t mhd_int; /* MHD interface index */

	/* Lifecycle flag */
	int initialized;

	/* Driver capabilities info */
	struct wpa_driver_capa capa;
	int has_capability;

	/* Scan related info */
	int aborted;
	u64 scan_start_tsf;
	u8 scan_start_tsf_bssid[ETH_ALEN];
	u64 scan_cookie;
	struct dl_list scan_result_list; /* list of drv_scan_result_t */

	/* Assoc realted info */
	u8 bssid[ETH_ALEN];
	u8 prev_bssid[ETH_ALEN];
	int associated;
	u8 ssid[SSID_MAX_LEN];
	size_t ssid_len;
	unsigned int assoc_freq;
    unsigned int connect_reassoc:1;

	/* P2P role indicators (minimal detection) */
	int is_p2p_group; /* 1 if this interface is a P2P group (client or GO) */

	/* Deauth/Disconnect info */
	u32 ignore_next_local_deauth;

	/* AP mode lifecycle */
	int ap_started; /* 1 if mhd_wifi_api_start_ap succeeded */

	unsigned int last_mgmt_freq;
#ifdef ZEPHYR_OS
	struct zep_wpa_supp_dev_callbk_fns cbs;
#ifdef CONFIG_WIFI_NM_HOSTAPD_AP
	struct hostapd_freq_params ap_freq;
#endif
#endif

	/* Appended to preserve the layout expected by existing Zephyr objects. */
	u8 own_addr[ETH_ALEN];
	bool own_addr_valid;
#if defined(CONFIG_WIFI_NM_WPA_SUPPLICANT_WPS)
	struct wpabuf *wps_probe_ie;
	struct wpabuf *wps_assoc_ie;
#endif
#ifdef CONFIG_P2P
	mhd_ifidx_t p2p_device_ifidx;
	bool p2p_discovery_enabled;
	bool p2p_probe_req_reporting;
	bool remain_on_channel_active;
	bool remain_on_channel_started;
	bool remain_on_channel_expiry_pending;
	unsigned int remain_on_channel_freq;
	unsigned int remain_on_channel_duration;
	u8 *p2p_action_tx_frame;
	size_t p2p_action_tx_frame_len;
	u8 last_probe_sa[ETH_ALEN];
	u16 last_probe_seq;
	u32 last_probe_ms;
	bool last_probe_valid;
#ifndef ZEPHYR_OS
    bool go_addr_saved;
    mhd_interface_t go_interface;
    mhd_mac_t go_original_addr;
#endif
#endif
} driver_syna_data_t;

#ifndef ZEPHYR_OS
driver_syna_data_t *drv_syna_get_event_owner(mhd_interface_t interface);
#endif

uint32_t syna_adapt_scan(struct wpa_driver_scan_params *scan,
                         mhd_interface_t interface);
int sup_adap_scan_acquire(mhd_interface_t interface);
int sup_adap_scan_is_owner(mhd_interface_t interface);
void sup_adap_scan_release(mhd_interface_t interface);
#ifdef CONFIG_P2P
int syna_adapt_clear_scan_ies(mhd_ifidx_t ifidx);
#ifdef CONFIG_AP
int syna_adapt_clear_go_ies(mhd_interface_t interface);
#endif
#endif
int drv_syna_scan_req(void *priv, struct wpa_driver_scan_params *params);
struct wpa_scan_results *drv_syna_get_scan_results(void *priv);
int drv_syna_assoc(void *priv, struct wpa_driver_associate_params *params);
int drv_syna_set_key(void *priv, struct wpa_driver_set_key_params *params);
int drv_syna_deauth(void *priv, const u8 *addr, u16 reason_code);
int drv_syna_get_capa(void *priv, struct wpa_driver_capa *capa);
int drv_syna_get_sta_mlo_info(void *priv, struct driver_sta_mlo_info *mlo_info);
int drv_syna_set_supp_port(void *priv, int authorized);
int drv_syna_process_msg(struct driver_syna_data *drv, drv_syna_msg_t *drv_msg);
int drv_syna_send_mlme(void *priv, const u8 *data, size_t data_len,
					   int noack, unsigned int freq, const u16 *csa_offs,
					   size_t csa_offs_len, int no_encrypt,
					   unsigned int wait, int link_id);
int drv_syna_sta_external_auth(void *priv, struct external_auth *params);

#ifdef CONFIG_AP
void *drv_syna_hapd_init(struct hostapd_data *hapd, struct wpa_init_params *params);
void drv_syna_hapd_deinit(void *priv);
int drv_syna_set_ap(void *priv, struct wpa_driver_ap_params *params);
int drv_syna_deinit_ap(void *priv);
int drv_syna_sta_remove(void *priv, const u8 *addr);
#endif
struct hostapd_hw_modes *drv_syna_get_hw_feature_data(void *priv,
						 u16 *num_modes, u16 *flags, u8 *dfs_domain);

#endif
