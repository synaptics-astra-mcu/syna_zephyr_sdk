/**
 * Copyright (c) 2026 Synaptics Incorporated
 * SPDX-License-Identifier: Apache-2.0
 *
 * @file syna_wifi_zephyr.c
 * Zephyr wifi related linking with synaptics.
 */

#ifdef ZEPHYR_OS
#include <zephyr/device.h>
#include <zephyr/net/ethernet.h>
#include <zephyr/net/net_if.h>
#include <zephyr/net/net_pkt.h>
#include <zephyr/net/wifi_mgmt.h>
#include <zephyr/net/wifi_nm.h>
#include <zephyr/sys/byteorder.h>

#include "includes.h"
#include "drivers/driver_zephyr.h"
#include "driver_syna_platform.h"
#include "supplicant_mhd_transport_zephyr.h"
#include "syna_wifi.h"
#ifdef CONFIG_WIFI_NM_HOSTAPD_AP
#include "ap/hostapd.h"
#endif

#ifndef SYNA_DRV_LOG
#define SYNA_DRV_LOG(level, fmt, ...) \
	wpa_printf(level, "DRV_SYNA: " fmt, ##__VA_ARGS__)
#endif

/* Zephyr registers wlan0 statically; runtime paths use data->mhd_int. */
#define SYNA_WIFI0_MHD_INTERFACE MHD_STA_INTERFACE
#define MHD_STARTUP_TIMEOUT_MS 100000U
struct syna_zephyr_device_data
{
	struct net_if *iface;
	mhd_interface_t mhd_int;
	u8 mac_addr[ETH_ALEN];
	bool is_ap;
};

extern mhd_bool_t mhd_interface_is_ready_to_transceive(mhd_ifidx_t ifidx);
extern mhd_result_t mhd_wifi_get_rate(mhd_ifidx_t interface, uint32_t *rate);

mhd_interface_t drv_syna_zephyr_interface(void *ctx)
{
	struct zep_drv_if_ctx *if_ctx = ctx;
	struct syna_zephyr_device_data *data = if_ctx->dev_ctx->data;

	return data->mhd_int;
}

int drv_syna_store_platform_init(driver_syna_data_t *drv,
				 const void *platform_data)
{
	const struct zep_wpa_supp_dev_callbk_fns *cbs = platform_data;

	if (!cbs)
		return -EINVAL;

	os_memcpy(&drv->cbs, cbs, sizeof(drv->cbs));
	return 0;
}

void *driver_syna_zephyr_init(void *ctx, const char *ifname,
		       struct zep_wpa_supp_dev_callbk_fns *cbs)
{
	return driver_syna_init_common(ctx, ifname, cbs);
}

int drv_syna_register_transport(driver_syna_data_t *drv)
{
	return sup_adap_register_mhd_event_handler(drv, drv->mhd_int);
}

int drv_syna_post_init(driver_syna_data_t *drv)
{
	ARG_UNUSED(drv);
	return 0;
}

void drv_syna_pre_deinit(driver_syna_data_t *drv)
{
	(void)sup_adap_unregister_mhd_event_handler(drv, drv->mhd_int);
}

void drv_syna_notify_scan_started(driver_syna_data_t *drv)
{
	if (drv->cbs.scan_start) {
		drv->cbs.scan_start(drv->ctx);
	} else {
		SYNA_DRV_LOG(MSG_WARNING, "Scan start callback missing: ifname=%s mhd_ifidx=%d",
			drv->ifname, drv->mhd_int);
	}
}

void drv_syna_prepare_assoc_bandwidth(struct wpa_supplicant *wpa_s,
					      const u8 *target_bssid,
					      struct wpa_driver_associate_params *params)
{
	ARG_UNUSED(wpa_s);
	ARG_UNUSED(target_bssid);
	ARG_UNUSED(params);
}

int drv_syna_validate_key_install(int deleting, int is_pairwise,
					  struct wpa_driver_set_key_params *params)
{
	ARG_UNUSED(deleting);
	ARG_UNUSED(is_pairwise);
	ARG_UNUSED(params);
	return 0;
}

static int zep_syna_get_scan_results(void *priv)
{
	driver_syna_data_t *drv = priv;
	struct wpa_scan_results *results = drv_syna_get_scan_results(priv);
	size_t index;

	if (!results)
		return -ENOMEM;

	if (results->num == 0) {
		wpa_printf(MSG_INFO,
			   "DRV_SYNA: zep_syna_get_scan_results: zero results, completing scan fetch");
		if (drv->ctx) {
			struct zep_drv_if_ctx *if_ctx = drv->ctx;

			if_ctx->scan_res2_get_in_prog = false;
			k_sem_give(&if_ctx->drv_resp_sem);
		}
	}

	for (index = 0; index < results->num; index++)
	{
		if (drv->cbs.scan_res)
			drv->cbs.scan_res(drv->ctx, results->res[index], index + 1 < results->num);
		os_free(results->res[index]);
	}
	os_free(results->res);
	os_free(results);
	return 0;
}

static int zep_syna_set_key(void *priv, const unsigned char *ifname,
							enum wpa_alg alg, const unsigned char *addr,
							int key_idx, int set_tx, const unsigned char *seq,
							size_t seq_len, const unsigned char *key,
							size_t key_len, enum key_flag key_flag)
{
	struct wpa_driver_set_key_params params = {
		.ifname = ifname,
		.alg = alg,
		.addr = addr,
		.key_idx = key_idx,
		.set_tx = set_tx,
		.seq = seq,
		.seq_len = seq_len,
		.key = key,
		.key_len = key_len,
		.key_flag = key_flag,
	};
	return drv_syna_set_key(priv, &params);
}

static int zep_syna_deauthenticate(void *priv, const char *addr,
								   unsigned short reason_code)
{
	return drv_syna_deauth(priv, (const u8 *)addr, reason_code);
}

static int zep_syna_set_supp_port(void *priv, int authorized, char *bssid)
{
	driver_syna_data_t *drv = priv;
	if (bssid)
		os_memcpy(drv->bssid, bssid, ETH_ALEN);
	return drv_syna_set_supp_port(priv, authorized);
}

static int zep_syna_signal_poll(void *priv, struct wpa_signal_info *si,
				unsigned char *bssid)
{
	driver_syna_data_t *drv = priv;
	int32_t rssi;
	uint32_t rate;
	mhd_result_t result;

	ARG_UNUSED(bssid);
	if (!priv || !si)
		return -EINVAL;

	result = mhd_wifi_get_rssi(drv->mhd_int, &rssi);
	if (result != MHD_SUCCESS)
		return -EIO;

	os_memset(si, 0, sizeof(*si));
	si->data.signal = rssi;
	si->data.avg_signal = (s8)rssi;
	si->data.avg_beacon_signal = (s8)rssi;
	si->current_noise = WPA_INVALID_NOISE;
	si->frequency = drv->assoc_freq;
	if (mhd_wifi_get_rate(drv->mhd_int, &rate) == MHD_SUCCESS)
		si->data.current_tx_rate = rate * 500U;
	return 0;
}

static int zep_syna_get_conn_info(void *priv, struct wpa_conn_info *info)
{
	driver_syna_data_t *drv = priv;
	uint8_t ie_buf[1536];
	mhd_wifi_bss_info_update_t bss_info;
	mhd_result_t result;
	uint32_t offset;

	if (!drv || !info)
		return -EINVAL;

	os_memset(info, 0, sizeof(*info));
	os_memset(&bss_info, 0, sizeof(bss_info));
	bss_info.ies = ie_buf;
	bss_info.ies_buf_len = sizeof(ie_buf);
	result = mhd_wifi_api_update_bss_info(drv->mhd_int, &bss_info);
	if (result != MHD_SUCCESS)
		return -EIO;

	info->beacon_interval = bss_info.beacon_period;
	for (offset = 0; offset + 2U <= bss_info.ies_len;) {
		uint8_t element_id = ie_buf[offset];
		uint8_t element_len = ie_buf[offset + 1U];

		if (offset + 2U + element_len > bss_info.ies_len)
			break;
		if (element_id == WLAN_EID_TIM && element_len >= 2U) {
			info->dtim_period = ie_buf[offset + 3U];
			break;
		}
		offset += 2U + element_len;
	}

	return 0;
}

static int zep_syna_authenticate(void *priv, struct wpa_driver_auth_params *params,
								 struct wpa_bss *curr_bss)
{
	/* SAE uses firmware JOIN_START / EVENT_EXTERNAL_AUTH, not this OPEN path. */
	driver_syna_data_t *drv = priv;
	union wpa_event_data event;
	ARG_UNUSED(curr_bss);
	os_memset(&event, 0, sizeof(event));
	os_memcpy(event.auth.peer, params->bssid, ETH_ALEN);
	os_memcpy(event.auth.bssid, params->bssid, ETH_ALEN);
	event.auth.auth_type = WLAN_AUTH_OPEN;
	event.auth.auth_transaction = 2;
	event.auth.status_code = WLAN_STATUS_SUCCESS;
	if (drv->cbs.auth_resp)
		drv->cbs.auth_resp(drv->ctx, &event);
	return 0;
}

static int zep_syna_send_mlme(void *priv, const u8 *data, size_t data_len,
			      int noack, unsigned int freq, int no_cck,
			      int offchanok, unsigned int wait_time, int cookie)
{
	ARG_UNUSED(no_cck);
	ARG_UNUSED(offchanok);
	ARG_UNUSED(cookie);
	return drv_syna_send_mlme(priv, data, data_len, noack, freq, NULL, 0,
				  0, wait_time, -1);
}

static int zep_syna_register_frame(void *priv, u16 type, const u8 *match,
								   size_t match_len, bool multicast)
{
	ARG_UNUSED(priv);
	ARG_UNUSED(type);
	ARG_UNUSED(match);
	ARG_UNUSED(match_len);
	ARG_UNUSED(multicast);
	return 0;
}

#ifdef CONFIG_WIFI_NM_HOSTAPD_AP
static void *zep_syna_hapd_init(void *ctx, const char *ifname,
								struct zep_hostapd_dev_callbk_fns *cbs)
{
	struct zep_drv_if_ctx *if_ctx = ctx;
	struct wpa_init_params params = { .ifname = ifname };
	driver_syna_data_t *drv;

	if (!if_ctx || !if_ctx->hapd || !cbs)
		return NULL;

#ifndef CONFIG_WIFI_NM_HOSTAPD_WPS
	/* Shared CONFIG_WPS can be enabled for STA enrolment only. */
	if_ctx->hapd->conf->wps_state = 0;
#endif
	drv = drv_syna_hapd_init(if_ctx->hapd, &params);
	if (!drv)
		return NULL;

	drv->ctx = ctx;
	drv->mhd_int = drv_syna_zephyr_interface(ctx);
	drv->cbs.mgmt_rx = cbs->mgmt_rx;
	drv->cbs.mgmt_tx_status = cbs->mgmt_tx_status;
	drv->cbs.ecsa_complete = cbs->ecsa_complete;
	drv->cbs.chan_list_changed = cbs->chan_list_changed;
	if (drv_syna_register_transport(drv) != 0) {
		os_free(drv);
		return NULL;
	}
	return drv;
}

static int zep_syna_set_ap(void *priv, int beacon_set,
			   struct wpa_driver_ap_params *params)
{
	driver_syna_data_t *drv = priv;
	struct wpa_driver_ap_params ap;
	int ret;

	if (!drv || !params || (!params->freq && !drv->ap_freq.freq))
		return -EINVAL;
	/* MHD generates beacons itself. A hostapd TIM/ERP refresh must not stop
	 * the BSS and deauthenticate its clients. Reconfigure via disable/enable.
	 */
	if (beacon_set && drv->ap_started)
		return 0;

	ap = *params;
	if (params->freq)
		drv->ap_freq = *params->freq;
	ap.freq = &drv->ap_freq;
	ret = drv_syna_set_ap(drv, &ap);
	if (!ret && !drv->ap_started)
		ret = -EIO;
	if (!ret)
		net_if_dormant_off(mhd_interface_get_netif(drv->mhd_int));
	return ret;
}

static int zep_syna_sta_add(void *priv, struct hostapd_sta_add_params *params)
{
	/* Firmware creates the station entry before delivering ASSOC_IND. */
	return priv && params ? 0 : -EINVAL;
}

static int zep_syna_sta_set_flags(void *priv, const u8 *addr,
				 unsigned int total_flags, unsigned int flags_or,
				 unsigned int flags_and)
{
	driver_syna_data_t *drv = priv;
	mhd_mac_t mac;

	ARG_UNUSED(flags_or);
	ARG_UNUSED(flags_and);
	if (!drv || !addr)
		return -EINVAL;
	os_memcpy(mac.octet, addr, ETH_ALEN);
	return mhd_wifi_api_set_supp_port(drv->mhd_int, &mac, MHD_STA_AUTHORIZED,
		(total_flags & WPA_STA_AUTHORIZED) ? MHD_STA_AUTHORIZED : 0);
}

#endif /* CONFIG_WIFI_NM_HOSTAPD_AP */

static int syna_wifi_get_country(char alpha2[2])
{
	mhd_country_code_t country;

	/* Country is radio-wide. */
	if (mhd_wifi_api_get_country(mhd_interface_get_primary(), &country) != MHD_SUCCESS)
		return -EIO;

	alpha2[0] = country & 0xff;
	alpha2[1] = (country >> 8) & 0xff;
	if (alpha2[0] == 'W' && alpha2[1] == 'W')
		alpha2[0] = alpha2[1] = '0';

	return 0;
}

static int syna_wifi_set_country(const char alpha2[2], bool *changed)
{
	bool world = alpha2[0] == '0' && alpha2[1] == '0';
	mhd_ifidx_t interface = mhd_interface_get_primary();
	mhd_country_code_t country;
	mhd_result_t result;
	char current[2];

	*changed = false;
	if (!world && (alpha2[0] < 'A' || alpha2[0] > 'Z' ||
		       alpha2[1] < 'A' || alpha2[1] > 'Z'))
		return -EINVAL;

	if (!syna_wifi_get_country(current) && !os_memcmp(current, alpha2, 2))
		return 0;

	/* Match the firmware regulatory revision used at startup. */
	country = (mhd_country_code_t)MHD_MK_CNTRY(
		world ? 'W' : alpha2[0], world ? 'W' : alpha2[1],
		((uint32_t)MHD_COUNTRY_DEFAULT >> 16) & 0xffff);
	result = mhd_wifi_api_set_country(interface, country);
	if (result != MHD_SUCCESS) {
		SYNA_DRV_LOG(MSG_ERROR, "Firmware rejected country %c%c on MHD ifidx %d: %d",
			     alpha2[0], alpha2[1], interface, result);
		return -EIO;
	}

	/* Firmware can take a short time to apply the new country. */
	for (int attempt = 0; attempt < 3; attempt++) {
		if (attempt)
			k_msleep(10);
		if (!syna_wifi_get_country(current) && !os_memcmp(current, alpha2, 2)) {
			*changed = true;
			return 0;
		}
	}

	SYNA_DRV_LOG(MSG_ERROR, "Firmware did not confirm country %c%c", alpha2[0], alpha2[1]);
	return -EIO;
}

static int zep_syna_get_country(void *priv, char *alpha2)
{
	if (!priv || !alpha2)
		return -EINVAL;

	alpha2[2] = '\0';
	return syna_wifi_get_country(alpha2);
}

static int zep_syna_set_country(void *priv, const char *alpha2)
{
	driver_syna_data_t *drv = priv;
	bool changed;
	int ret;

	if (!drv || !alpha2 || !alpha2[0] || !alpha2[1])
		return -EINVAL;
#if defined(CONFIG_WIFI_NM_HOSTAPD_AP) && !defined(CONFIG_WIFI_NM_HOSTAPD_WPS)
	/* Startup calls set_country before WPS setup, also after config reload. */
	if (drv->hapd)
		drv->hapd->conf->wps_state = 0;
#endif

	ret = syna_wifi_set_country(alpha2, &changed);
	if (!ret && changed && drv->cbs.chan_list_changed)
		drv->cbs.chan_list_changed(drv->ctx, NULL);
	return ret;
}

static struct hostapd_hw_modes *zep_syna_get_hw_feature_data(void *priv,
					 u16 *num_modes, u16 *flags, u8 *dfs_domain)
{
	return drv_syna_get_hw_feature_data(priv, num_modes, flags, dfs_domain);
}

static const struct zep_wpa_supp_dev_ops syna_wifi_drv_ops = {
	.init = driver_syna_zephyr_init,
	.deinit = driver_syna_deinit,
	.scan2 = drv_syna_scan_req,
	.get_scan_results2 = zep_syna_get_scan_results,
	.deauthenticate = zep_syna_deauthenticate,
	.authenticate = zep_syna_authenticate,
	.associate = drv_syna_assoc,
	.signal_poll = zep_syna_signal_poll,
	.get_conn_info = zep_syna_get_conn_info,
	.send_mlme = zep_syna_send_mlme,
	.send_external_auth_status = drv_syna_sta_external_auth,
	.set_key = zep_syna_set_key,
	.set_supp_port = zep_syna_set_supp_port,
	.register_frame = zep_syna_register_frame,
	.get_capa = drv_syna_get_capa,
	.get_hw_feature_data = zep_syna_get_hw_feature_data,
#ifdef CONFIG_WIFI_NM_HOSTAPD_AP
	.hapd_init = zep_syna_hapd_init,
	.hapd_deinit = drv_syna_hapd_deinit,
	.set_ap = zep_syna_set_ap,
	.stop_ap = drv_syna_deinit_ap,
	.deinit_ap = drv_syna_deinit_ap,
	.sta_add = zep_syna_sta_add,
	.sta_remove = drv_syna_sta_remove,
	.sta_set_flags = zep_syna_sta_set_flags,
#endif
	.set_country = zep_syna_set_country,
	.get_country = zep_syna_get_country,
};

static int syna_wifi_version(const struct device *dev, struct wifi_version *version)
{
	ARG_UNUSED(dev);
	version->drv_version = "1.0";
	version->fw_version = "1.0";
	return 0;
}

static int syna_wifi_scan(const struct device *dev, struct wifi_scan_params *params,
			  scan_result_cb_t cb)
{
	struct syna_zephyr_device_data *data = dev->data;

	return syna_adapt_zephyr_scan(data->iface, data->mhd_int, params, cb);
}

static int syna_wifi_reg_domain(const struct device *dev, struct wifi_reg_domain *reg_domain)
{
	char country[2];
	int ret;

	ARG_UNUSED(dev);
	if (!reg_domain)
		return -EINVAL;

	/* The supplicant manager coordinates SET with Hostapd and calls
	 * zep_syna_set_country() through its existing country operation.
	 */
	if (reg_domain->oper != WIFI_MGMT_GET)
		return -ENOTSUP;

	reg_domain->num_channels = 0;
	ret = syna_wifi_get_country(country);
	if (!ret)
		os_memcpy(reg_domain->country_code, country, sizeof(country));
	return ret;
}

static const struct wifi_mgmt_ops syna_wifi_mgmt_ops = {
	.scan = syna_wifi_scan,
	.get_version = syna_wifi_version,
	.reg_domain = syna_wifi_reg_domain,
};

static void syna_wifi_iface_init(struct net_if *iface)
{
	const struct device *dev = net_if_get_device(iface);
	struct syna_zephyr_device_data *data = dev->data;
	struct ethernet_context *eth_ctx = net_if_l2_data(iface);
	const char *manager = data->is_ap ? "hostapd" : "wifi_supplicant";
	struct wifi_nm_instance *nm = wifi_nm_get_instance(manager);
	int ret;

	data->iface = iface;
	eth_ctx->eth_if_type = L2_ETH_IF_TYPE_WIFI;
	net_if_set_link_addr(iface, data->mac_addr, sizeof(data->mac_addr), NET_LINK_ETHERNET);
	ethernet_init(iface);
	ret = wifi_nm_register_mgd_type_iface(nm,
		data->is_ap ? WIFI_TYPE_SAP : WIFI_TYPE_STA, iface);
	if (ret || wifi_nm_get_instance_iface(iface) != nm ||
	    (data->is_ap ? !wifi_nm_iface_is_sap(iface) : !wifi_nm_iface_is_sta(iface))) {
		SYNA_DRV_LOG(MSG_ERROR, "Wi-Fi manager registration failed for %s: %d",
			dev->name, ret);
		return;
	}
	ret = mhd_wifi_api_bind_netif(data->mhd_int, iface);
	if (ret != MHD_SUCCESS || mhd_interface_get_netif(data->mhd_int) != iface) {
		SYNA_DRV_LOG(MSG_ERROR, "MHD interface binding failed for %s: %d",
			dev->name, ret);
		return;
	}
	SYNA_DRV_LOG(MSG_INFO, "SYNA Wi-Fi iface initialized, MAC: %02x:%02x:%02x:%02x:%02x:%02x",
		data->mac_addr[0], data->mac_addr[1], data->mac_addr[2],
		data->mac_addr[3], data->mac_addr[4], data->mac_addr[5]);
}

static int syna_wifi_get_config(const struct device *dev, enum ethernet_config_type type,
								struct ethernet_config *config)
{
	struct syna_zephyr_device_data *data = dev->data;
	if (type == ETHERNET_CONFIG_TYPE_MAC_ADDRESS)
	{
		memcpy(config->mac_address.addr, data->mac_addr, sizeof(data->mac_addr));
		return 0;
	}
	if (type == ETHERNET_CONFIG_TYPE_EXTRA_TX_PKT_HEADROOM)
	{
		config->extra_tx_pkt_headroom = mhd_databuf_headroom_size();
		return 0;
	}
	return -ENOTSUP;
}

static int syna_wifi_set_config(const struct device *dev, enum ethernet_config_type type,
								const struct ethernet_config *config)
{
	struct syna_zephyr_device_data *data = dev->data;
	if (type != ETHERNET_CONFIG_TYPE_MAC_ADDRESS)
		return -ENOTSUP;
	memcpy(data->mac_addr, config->mac_address.addr, sizeof(data->mac_addr));
	return 0;
}

#ifdef CONFIG_DATAPATH_ITCM
__attribute__ ((section(".itcm.syna_wifi_tx")))
#endif
static int syna_wifi_send(const struct device *dev, struct net_pkt *pkt)
{
	struct syna_zephyr_device_data *data = dev->data;
	struct net_pkt_cursor cursor;
	struct net_pkt *buffer = NULL;
	size_t len = net_pkt_get_len(pkt);
	/* Match the native driver's additional TX protocol headroom. */
	const unsigned short headroom = 128;
	const unsigned short alignment = 4;
	const k_timeout_t tx_timeout = K_MSEC(100);
	size_t buffer_size = len + headroom + alignment - 1;
	unsigned short padding;
	uint8_t *frame;
	int ret;

	if (!mhd_interface_is_ready_to_transceive(data->mhd_int))
		return -ENETDOWN;

	if (len < sizeof(struct net_eth_hdr) || len > NET_ETH_MAX_FRAME_SIZE)
		return -EMSGSIZE;
	/* MHD queues packets in their headroom and DMA-posts one fragment. */
	if (pkt->frags != NULL && pkt->frags->frags == NULL &&
	    atomic_get(&pkt->atomic_ref) == 1 && pkt->frags->ref == 1 &&
	    net_buf_headroom(pkt->frags) >= mhd_databuf_headroom_size() &&
	    (((uintptr_t)pkt->frags->data + sizeof(struct net_eth_hdr)) % alignment) == 0) {
		/* Keep the payload; completion drops MHD's extra reference. */
		buffer = net_pkt_ref(pkt);
	} else {
		/* Copy shared, fragmented, or unsuitable buffers using TX resources. */
		buffer = net_pkt_alloc(tx_timeout);
		if (buffer == NULL)
			return -ENOMEM;
		ret = net_pkt_alloc_buffer_with_reserve(buffer, buffer_size,
					mhd_databuf_headroom_size(), 0, tx_timeout);
		if (ret < 0 || buffer->frags == NULL || buffer->frags->frags != NULL ||
		    net_buf_tailroom(buffer->frags) < buffer_size) {
			net_pkt_unref(buffer);
			return -ENOMEM;
		}
		net_buf_add(buffer->frags, buffer_size);
		/* Align the firmware payload after the Ethernet header. */
		frame = mhd_databuf_data(buffer);
		padding = (alignment - (((uintptr_t)frame + headroom +
					 sizeof(struct net_eth_hdr)) % alignment)) % alignment;
		if (mhd_databuf_move(buffer, (mhd_int16_t)(headroom + padding)) != MHD_SUCCESS ||
		    mhd_databuf_set_size(buffer, (mhd_uint16_t)len) != MHD_SUCCESS) {
			mhd_databuf_release(buffer);
			return -EIO;
		}
		frame = mhd_databuf_data(buffer);
		net_pkt_cursor_backup(pkt, &cursor);
		net_pkt_cursor_init(pkt);
		ret = net_pkt_read(pkt, frame, len);
		net_pkt_cursor_restore(pkt, &cursor);
		if (ret < 0) {
			mhd_databuf_release(buffer);
			return ret;
		}
	}
	frame = mhd_databuf_data(buffer);
	if (sys_get_be16(frame + 12) == NET_ETH_PTYPE_EAPOL) {
		const uint8_t *eapol = frame + sizeof(struct net_eth_hdr);
		size_t eapol_len = len - sizeof(struct net_eth_hdr);

		if (eapol_len < 4 || sys_get_be16(eapol + 2) > eapol_len - 4) {
			SYNA_DRV_LOG(MSG_ERROR, "Invalid EAPOL TX length: mhd_ifidx=%d frame_len=%u",
				data->mhd_int, (unsigned int)len);
			mhd_databuf_release(buffer);
			return -EINVAL;
		}
	}
	/* MHD consumes buffer; the network stack retains ownership of pkt. */
	mhd_network_send_ethernet_data(buffer, data->mhd_int);
	return 0;
}

static const struct net_wifi_mgmt_offload syna_wifi_api = {
	.wifi_iface.iface_api.init = syna_wifi_iface_init,
	.wifi_iface.set_config = syna_wifi_set_config,
	.wifi_iface.get_config = syna_wifi_get_config,
	.wifi_iface.send = syna_wifi_send,
	.wifi_mgmt_api = &syna_wifi_mgmt_ops,
	.wifi_drv_ops = &syna_wifi_drv_ops,
};

static struct syna_zephyr_device_data syna_wifi_data = {
	.mhd_int = SYNA_WIFI0_MHD_INTERFACE,
};

static int syna_wifi_init(const struct device *dev)
{
	static bool mhd_started;
	struct syna_zephyr_device_data *data = dev->data;
	mhd_init_status_t status;
	mhd_result_t result;

	if (!mhd_started) {
		result = mhd_wifi_api_wifi_on();
		if (result != MHD_SUCCESS) {
			SYNA_DRV_LOG(MSG_ERROR, "MHD startup dispatch failed: %d", result);
			return result;
		}
		result = mhd_wifi_api_wait_for_ready(&status, MHD_STARTUP_TIMEOUT_MS);
		if (result != MHD_SUCCESS || status != MHD_INIT_SUCCESS) {
			SYNA_DRV_LOG(MSG_ERROR, "MHD startup did not complete: result=%d status=%d", result, status);
			return -EIO;
		}
		mhd_started = true;
	}
	data->mhd_int = data->is_ap ? mhd_interface_create("wlan1", MHD_IFTYPE_AP) :
		mhd_interface_get_primary();
	if (data->mhd_int == MHD_INVAL_INTERFACE_IDX) {
		SYNA_DRV_LOG(MSG_ERROR, "Failed to create %s MHD interface", data->is_ap ? "AP" : "STA");
		return -EIO;
	}
	return mhd_wifi_api_get_mac_address(data->mhd_int, (mhd_mac_t *)data->mac_addr);
}

NET_DEVICE_INIT_INSTANCE(SYNA_WIFI0_MHD_INTERFACE, "wlan0", 0, syna_wifi_init, NULL,
						 &syna_wifi_data, NULL, CONFIG_WIFI_INIT_PRIORITY, &syna_wifi_api,
						 ETHERNET_L2, NET_L2_GET_CTX_TYPE(ETHERNET_L2), NET_ETH_MTU);
#ifdef CONFIG_WIFI_NM_HOSTAPD_AP
static struct syna_zephyr_device_data syna_wifi_ap_data = {
	.mhd_int = MHD_AP_INTERFACE,
	.is_ap = true,
};

NET_DEVICE_INIT_INSTANCE(MHD_AP_INTERFACE, "wlan1", 0, syna_wifi_init, NULL,
			 &syna_wifi_ap_data, NULL, CONFIG_WIFI_INIT_PRIORITY, &syna_wifi_api,
			 ETHERNET_L2, NET_L2_GET_CTX_TYPE(ETHERNET_L2), NET_ETH_MTU);
#endif
#endif
