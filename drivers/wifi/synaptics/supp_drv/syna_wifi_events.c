/**
 * Copyright (c) 2026 Synaptics Incorporated
 * SPDX-License-Identifier: Apache-2.0
 *
 * @file syna_wifi_events.c
 * Events handling and processing.
 */

#include "includes.h"

#include "syna_wifi.h"
#include "syna_wifi_msg.h"
#include "supp_drv_platform_headers.h"
#include "common/ieee802_11_common.h"

__attribute__((weak)) void start_eapol(void) { /* no-op stub for QEMU build */ }

#ifndef SYNA_DRV_LOG
#define SYNA_DRV_LOG(level, fmt, ...) \
    wpa_printf(level, "DRV_SYNA [EVT]: " fmt, ##__VA_ARGS__)
#endif

int32_t handle_event_scan_result(struct driver_syna_data *drv, drv_syna_msg_t *drv_msg)
{
    SYNA_DRV_LOG(MSG_DEBUG, "scan_result evt entry");
    drv_scan_result_t *scan_res = drv_msg->data;
    struct scan_info *info;
    union wpa_event_data event;
    int freqs[16];

    if (!scan_res) {
        SYNA_DRV_LOG(MSG_ERROR, "SCAN null scan_res pointer");
        return -1;
    }
    /* Terminal marker: notify supplicant that scan results are ready.
     * Supplicant will call drv_syna_get_scan_results() to retrieve the list.
     */
    if (scan_res->scan_completed) {
#ifdef CONFIG_P2P
        /* Firmware operations run here, not in the MHD scan callback. */
        (void)syna_adapt_clear_scan_ies(drv_msg->ifidx);
#endif
    #ifdef ZEPHYR_OS
        if (drv->cbs.scan_done)
            drv->cbs.scan_done(drv->ctx, NULL);
    #else
        wpa_supplicant_event(drv->ctx, EVENT_SCAN_RESULTS, NULL);
    #endif
        if (scan_res->ssids.ssid)
            os_free((void *)scan_res->ssids.ssid);
        os_free(scan_res);
        return 0;
    }

    /* Partial result: enqueue into driver's result list */
    /* Create a minimal scan_info to notify supplicant about this AP.
     * We only populate SSID and frequency when available. Full results
     * are retrieved by supplicant via drv_syna_get_scan_results().
     */
    os_memset(&event, 0, sizeof(event));

    info = &event.scan_info;

    /* Populate frequency if present in the partial result (freq == 0 means unknown) */
    if (scan_res->freq) {
        /* single-entry freqs array on stack is fine for minimal notification */
        freqs[0] = scan_res->freq;
        info->freqs = freqs;
        info->num_freqs = 1;
    }

    /* Populate SSID if present */
    if (scan_res->ssids.ssid && scan_res->ssids.ssid_len > 0) {
        /* Copy into the first ssid slot (wpa_driver_scan_ssid expects pointer/len)
         * Note: we don't allocate here; we reference the buffer owned by scan_res
         * because supplicant will only look at this transient notification. The
         * authoritative copy remains in drv->scan_result_list.
         */
        info->ssids[0].ssid = scan_res->ssids.ssid;
        info->ssids[0].ssid_len = scan_res->ssids.ssid_len;
        info->num_ssids = 1;
    }

    /* Notify supplicant of this partial scan result (minimal). Full list
     * will be fetched on EVENT_SCAN_RESULTS terminal event.
     */
    /* Enqueue the result into driver's aggregated list for later retrieval */
    dl_list_add(&drv->scan_result_list, &scan_res->list);
    return 0;
}

extern void start_eapol(void);
int32_t handle_event_assoc(struct driver_syna_data *drv, drv_syna_msg_t *drv_msg)
{
     SYNA_DRV_LOG(MSG_DEBUG, "ASSOC evt entry");
    union wpa_event_data event;
    struct drv_assoc_info *drv_assoc_info = NULL;
    struct assoc_info *assoc_info = NULL;

    if (!drv || !drv_msg) {
         SYNA_DRV_LOG(MSG_ERROR, "ASSOC invalid drv or msg");
       return -1;
    }
     SYNA_DRV_LOG(MSG_INFO, "ASSOC received DRV_SYNA_EVENT_ASSOC");
    os_memset(&event, 0, sizeof(event));

    /* Update the drv fields immediately after receiving
     * assoc event from driver
     */
    drv->connect_reassoc = 0;
    drv->associated = 1;

    drv_assoc_info = drv_msg->data;
    assoc_info     = &event.assoc_info;

    assoc_info->reassoc = drv_assoc_info->reassoc;

    if (drv_assoc_info->addr) {
            /* For AP mode: addr is the STA MAC, copy to assoc_info for hostapd */
            assoc_info->addr = drv_assoc_info->addr;
            /* For STA mode: addr would be the AP BSSID */
            os_memcpy(drv->bssid, drv_assoc_info->addr, ETH_ALEN);
            os_memcpy(drv->prev_bssid, drv->bssid, ETH_ALEN);
    }

    if (drv_assoc_info->req_ies) {
            assoc_info->req_ies_len = drv_assoc_info->req_ies_len;
            assoc_info->req_ies = drv_assoc_info->req_ies;
    }

    if (drv_assoc_info->resp_ies) {
            assoc_info->resp_ies_len = drv_assoc_info->resp_ies_len;
            assoc_info->resp_ies = drv_assoc_info->resp_ies;
    }
    if (drv_assoc_info->beacon_ies) {
            assoc_info->beacon_ies_len = drv_assoc_info->beacon_ies_len;
            assoc_info->beacon_ies = drv_assoc_info->beacon_ies;
    }

    assoc_info->freq = drv_assoc_info->freq;
    if (drv_assoc_info->freq > 0)
        drv->assoc_freq = drv_assoc_info->freq;

#ifdef ZEPHYR_OS
#ifdef CONFIG_WIFI_NM_HOSTAPD_AP
    if (drv->hapd)
        hostapd_event_wrapper(drv->hapd, EVENT_ASSOC, &event);
    else
#endif
    if (drv->cbs.assoc_resp)
        drv->cbs.assoc_resp(drv->ctx, &event, WLAN_STATUS_SUCCESS);
#else
    wpa_supplicant_event(drv->ctx, EVENT_ASSOC, &event);
#endif

    os_free((void *)drv_assoc_info->addr);
    os_free((void *)drv_assoc_info->req_ies);
    drv_assoc_info->req_ies = NULL;
    os_free((void *)drv_assoc_info->resp_ies);
    drv_assoc_info->resp_ies = NULL;
    os_free((void *)drv_assoc_info->beacon_ies);
    os_free(drv_assoc_info);

    start_eapol();
    
    return 0;
}

#define MAC2STRDBG(ea)  ((const uint8_t *)(ea))[0], \
                        ((const uint8_t *)(ea))[1], \
                        ((const uint8_t *)(ea))[2], \
                        ((const uint8_t *)(ea))[3], \
                        ((const uint8_t *)(ea))[4], \
                        ((const uint8_t *)(ea))[5]
                        
int32_t handle_event_external_auth(struct driver_syna_data *drv, drv_syna_msg_t *drv_msg)
{
    SYNA_DRV_LOG(MSG_DEBUG, "JOIN_START evt entry");

    union wpa_event_data event;
    struct drv_external_auth *drv_external_auth = NULL;
    struct external_auth *external_auth = NULL;

    if (!drv || !drv_msg) {
         SYNA_DRV_LOG(MSG_ERROR, "JOIN_START invalid drv or msg");
       return -1;
    }
    SYNA_DRV_LOG(MSG_INFO, "JOIN_START received DRV_SYNA_EVENT_JOIN_START");
    os_memset(&event, 0, sizeof(event));

    /* Update the drv fields immediately after receiving
     * external_auth event from driver
     */
    drv_external_auth = drv_msg->data;
    external_auth     = &event.external_auth;
    switch (drv_external_auth->action) {
    case DRV_EXT_AUTH_START:
        external_auth->action = EXT_AUTH_START;
        break;
    case DRV_EXT_AUTH_ABORT:
        external_auth->action = EXT_AUTH_ABORT;
        break;
    default:
        return -1;
    }

    external_auth->key_mgmt_suite = drv_external_auth->key_mgmt_suite;
    external_auth->ssid_len = drv_external_auth->ssid_len;
    if (drv_external_auth->ssid)
        external_auth->ssid = drv_external_auth->ssid;
    if (drv_external_auth->bssid)
        external_auth->bssid = drv_external_auth->bssid;
    if (drv_external_auth->mld_addr)
        external_auth->mld_addr = drv_external_auth->mld_addr; /* MLO SAE: AP MLD address */

    SYNA_DRV_LOG(MSG_INFO, "External auth action: %u, AKM: 0x%x",
            event.external_auth.action,
            event.external_auth.key_mgmt_suite);
#ifdef ZEPHYR_OS
    if (drv->cbs.external_auth)
        drv->cbs.external_auth(drv->ctx, &event);
#else
    wpa_supplicant_event(drv->ctx, EVENT_EXTERNAL_AUTH, &event);
#endif

    os_free((void *)drv_external_auth->ssid);
    os_free((void *)drv_external_auth->bssid);
    os_free((void *)drv_external_auth->mld_addr);
    os_free(drv_external_auth);

    return 0;
}

int32_t handle_mlme_event_mgmt(struct driver_syna_data *drv, drv_syna_msg_t *drv_msg)
{
    SYNA_DRV_LOG(MSG_DEBUG, "AUTH evt entry");

    union wpa_event_data event;
    struct drv_rx_mgmt *drv_rx_mgmt = NULL;
    struct rx_mgmt *rx_mgmt = NULL;
    const struct ieee80211_mgmt *mgmt;
    u16 fc, stype;
    int rx_freq = 0, ssi_signal = 0;

    if (!drv || !drv_msg) {
         SYNA_DRV_LOG(MSG_ERROR, "AUTH invalid drv or msg");
       return -1;
    }
    SYNA_DRV_LOG(MSG_INFO, "AUTH received DRV_SYNA_EVENT_AUTH");
    os_memset(&event, 0, sizeof(event));

    drv_rx_mgmt = drv_msg->data;
    rx_mgmt     = &event.rx_mgmt;

    mgmt = (const struct ieee80211_mgmt *) drv_rx_mgmt->frame;
    if (drv_rx_mgmt->frame_len < 24) {
        SYNA_DRV_LOG(MSG_ERROR, "Too short management frame");
        return -1;
    }
    fc = le_to_host16(mgmt->frame_control);
    stype = WLAN_FC_GET_STYPE(fc);
    ssi_signal = drv_rx_mgmt->ssi_signal;
    if (drv_rx_mgmt->freq) {
        event.rx_mgmt.freq = drv_rx_mgmt->freq;
        rx_freq = drv->last_mgmt_freq = event.rx_mgmt.freq;
    }
    SYNA_DRV_LOG(MSG_INFO,
            "RX frame da=" MACSTR " sa=" MACSTR " bssid=" MACSTR
            " freq=%d ssi_signal=%d fc=0x%x seq_ctrl=0x%x stype=%u (%s) len=%u",
            MAC2STR(mgmt->da), MAC2STR(mgmt->sa), MAC2STR(mgmt->bssid),
            rx_freq, ssi_signal, fc,
            le_to_host16(mgmt->seq_ctrl), stype, fc2str(fc),
            (unsigned int) drv_rx_mgmt->frame_len);

    event.rx_mgmt.frame = drv_rx_mgmt->frame;
    event.rx_mgmt.frame_len = drv_rx_mgmt->frame_len;
    event.rx_mgmt.ssi_signal = drv_rx_mgmt->ssi_signal;
    event.rx_mgmt.drv_priv = drv;

#ifdef ZEPHYR_OS
    if (drv->cbs.mgmt_rx)
        drv->cbs.mgmt_rx(drv->ctx, (char *)drv_rx_mgmt->frame,
			  drv_rx_mgmt->frame_len, rx_freq, ssi_signal);
#else
    wpa_supplicant_event(drv->ctx, EVENT_RX_MGMT, &event);
#endif

    os_free((void *)drv_rx_mgmt->frame);
    os_free(drv_rx_mgmt);

    return 0;
}

int32_t handle_event_ch_switch(struct driver_syna_data *drv,
                drv_syna_msg_t *drv_msg)
{
    union wpa_event_data event;
    drv_ch_switch_info_t *csa_info = NULL;

    if (!drv || !drv_msg) {
        SYNA_DRV_LOG(MSG_ERROR, "handle_event_ch_switch: invalid drv or msg");
        return -1;
    }

    os_memset(&event, 0, sizeof(event));
    csa_info = drv_msg->data;

    if (csa_info) {
        event.ch_switch.freq         = csa_info->freq;
        event.ch_switch.ht_enabled   = csa_info->ht_enabled;
        event.ch_switch.ch_width     = csa_info->ch_width;
        event.ch_switch.cf1          = csa_info->cf1;
        event.ch_switch.cf2          = csa_info->cf2;
        event.ch_switch.ch_offset    = csa_info->ch_offset;
        event.ch_switch.link_id      = csa_info->link_id;
        event.ch_switch.punct_bitmap = csa_info->punct_bitmap;

        SYNA_DRV_LOG(MSG_DEBUG, "handle_event_ch_switch: freq=%d ht=%d width=%d link_id=%d punct=0x%x",
                     csa_info->freq, csa_info->ht_enabled, csa_info->ch_width,
                     csa_info->link_id, csa_info->punct_bitmap);
    }

#ifdef ZEPHYR_OS
    if (drv->cbs.ecsa_complete)
        drv->cbs.ecsa_complete(drv->ctx, &event);
#else
    wpa_supplicant_event(drv->ctx, EVENT_CH_SWITCH, &event);
#endif

    os_free(csa_info);
    return 0;
}

int32_t handle_event_disassoc(struct driver_syna_data *drv,
                drv_syna_msg_t *drv_msg)
{
    SYNA_DRV_LOG(MSG_DEBUG, "DISASSOC evt entry");
    union wpa_event_data event;
    drv_disassoc_info_t *drv_disassoc_info = NULL;
    struct disassoc_info *disassoc_info = NULL;

    if (!drv || !drv_msg) {
        SYNA_DRV_LOG(MSG_ERROR, "DISASSOC invalid drv or msg");
        return -1;
    }

    os_memset(&event, 0, sizeof(event));
    drv_disassoc_info = drv_msg->data;
    disassoc_info = &event.disassoc_info;

    if (drv_disassoc_info->addr) {
        u8 *addr_buf = os_zalloc(ETH_ALEN);
        if (addr_buf)
            os_memcpy(addr_buf, drv_disassoc_info->addr, ETH_ALEN);
        disassoc_info->addr = addr_buf;
    }

    if (drv_disassoc_info->ie) {
        disassoc_info->ie_len = drv_disassoc_info->ie_len;
        u8 *ie_buf = os_zalloc(disassoc_info->ie_len);
        if (ie_buf)
            os_memcpy(ie_buf, drv_disassoc_info->ie, disassoc_info->ie_len);
        disassoc_info->ie = ie_buf;
    }

    disassoc_info->reason_code = drv_disassoc_info->reason_code;
    disassoc_info->locally_generated = drv_disassoc_info->locally_generated;

    drv->associated = 0;

#ifdef ZEPHYR_OS
#ifdef CONFIG_WIFI_NM_HOSTAPD_AP
    if (drv->hapd)
        hostapd_event_wrapper(drv->hapd, EVENT_DISASSOC, &event);
    else
#endif
    if (drv->cbs.disassoc)
        drv->cbs.disassoc(drv->ctx, &event);
#else
    wpa_supplicant_event(drv->ctx, EVENT_DISASSOC, &event);
#endif
    /* disassoc_info->addr/ie are copies made above; wpa_supplicant_event()
     * only reads them synchronously and does not take ownership. */
    os_free((void *)disassoc_info->addr);
    os_free((void *)disassoc_info->ie);
    os_free((void *)drv_disassoc_info->addr);
    os_free((void *)drv_disassoc_info->ie);
    os_free(drv_disassoc_info);

    return 0;
}

int32_t handle_event_deauth(struct driver_syna_data *drv,
                drv_syna_msg_t *drv_msg)
{
    SYNA_DRV_LOG(MSG_DEBUG, "DEAUTH evt entry");
    union wpa_event_data event;
    drv_deauth_info_t *drv_deauth_info = NULL;
    struct deauth_info *deauth_info = NULL;

    if (!drv || !drv_msg) {
        SYNA_DRV_LOG(MSG_ERROR, "DEAUTH invalid drv or msg");
            return -1;
    }

    if (drv->ignore_next_local_deauth) {
        SYNA_DRV_LOG(MSG_INFO, "DEAUTH ignoring (local deauth triggered)");
        drv->ignore_next_local_deauth = 0;
        drv_deauth_info = drv_msg->data;
        if (drv_deauth_info) {
            os_free((void *)drv_deauth_info->ie);
            os_free((void *)drv_deauth_info->addr);
            os_free(drv_deauth_info);
        }
        return 0;
    }

    os_memset(&event, 0, sizeof(event));
    drv_deauth_info = drv_msg->data;
    deauth_info = &event.deauth_info;

    if (drv_deauth_info->addr) {
        u8 *addr_buf = os_zalloc(ETH_ALEN);
        if (addr_buf)
            os_memcpy(addr_buf, drv_deauth_info->addr, ETH_ALEN);
        deauth_info->addr = addr_buf; /* assign (may be NULL) */
    }

    if (drv_deauth_info->ie) {
        deauth_info->ie_len = drv_deauth_info->ie_len;
        u8 *ie_buf = os_zalloc(deauth_info->ie_len);
        if (ie_buf)
            os_memcpy(ie_buf, drv_deauth_info->ie, deauth_info->ie_len);
        deauth_info->ie = ie_buf;
    }

    deauth_info->reason_code = drv_deauth_info->reason_code;
    deauth_info->locally_generated = drv_deauth_info->locally_generated;

#ifdef ZEPHYR_OS
#ifdef CONFIG_WIFI_NM_HOSTAPD_AP
    if (drv->hapd)
        hostapd_event_wrapper(drv->hapd, EVENT_DEAUTH, &event);
    else
#endif
    if (drv->cbs.deauth)
        drv->cbs.deauth(drv->ctx, &event, NULL);
#else
    wpa_supplicant_event(drv->ctx, EVENT_DEAUTH, &event);
#endif
    /* deauth_info->addr/ie are copies made above; wpa_supplicant_event()
     * only reads them synchronously and does not take ownership. */
    os_free((void *)deauth_info->addr);
    os_free((void *)deauth_info->ie);
    os_free((void *)drv_deauth_info->addr);
    os_free((void *)drv_deauth_info->ie);
    os_free(drv_deauth_info);

    return 0;
}

#ifndef ZEPHYR_OS
static void drv_syna_free_unrouted_event(drv_syna_msg_t *drv_msg)
{
    if (!drv_msg || !drv_msg->data)
        return;

    switch (drv_msg->type) {
    case DRV_SYNA_EVENT_SCAN_RESULT:
    {
        drv_scan_result_t *scan_res = drv_msg->data;
        if (scan_res->scan_completed)
            sup_adap_scan_release(drv_msg->ifidx);
        os_free((void *)scan_res->ssids.ssid);
        os_free(scan_res);
        break;
    }
    case DRV_SYNA_EVENT_ASSOC:
        /* Pointer members can alias the interface-keyed adaptor state. */
        os_free(drv_msg->data);
        break;
    case DRV_SYNA_EVENT_DISASSOC:
    {
        drv_disassoc_info_t *disassoc = drv_msg->data;
        os_free((void *)disassoc->addr);
        os_free((void *)disassoc->ie);
        os_free(disassoc);
        break;
    }
    case DRV_SYNA_EVENT_DEAUTH:
    {
        drv_deauth_info_t *deauth = drv_msg->data;
        os_free((void *)deauth->addr);
        os_free((void *)deauth->ie);
        os_free(deauth);
        break;
    }
    case DRV_SYNA_EVENT_JOIN_START:
    {
        struct drv_external_auth *external_auth = drv_msg->data;
        os_free((void *)external_auth->ssid);
        os_free((void *)external_auth->bssid);
        os_free((void *)external_auth->mld_addr);
        os_free(external_auth);
        break;
    }
    case DRV_SYNA_EVENT_AUTH:
    {
        struct drv_rx_mgmt *rx_mgmt = drv_msg->data;
        os_free((void *)rx_mgmt->frame);
        os_free(rx_mgmt);
        break;
    }
    case DRV_SYNA_EVENT_CH_SWITCH:
        os_free(drv_msg->data);
        break;
    default:
#ifdef CONFIG_P2P
        if (drv_msg->type == DRV_SYNA_EVENT_P2P_PROBE_REQ ||
            drv_msg->type == DRV_SYNA_EVENT_P2P_ACTION_RX) {
            if (drv_msg->type == DRV_SYNA_EVENT_P2P_ACTION_RX) {
                drv_rx_mgmt_t *rx = drv_msg->data;
                os_free(rx->frame);
            }
            os_free(drv_msg->data);
        }
#endif
        break;
    }

    drv_msg->data = NULL;
}
#endif

#if defined(CONFIG_P2P) && !defined(ZEPHYR_OS)
static void handle_p2p_action_rx(struct driver_syna_data *drv,
                                  drv_syna_msg_t *drv_msg)
{
    drv_rx_mgmt_t *rx = drv_msg->data;
    union wpa_event_data event;

    if (!rx)
        return;
    if (!rx->frame || !drv->own_addr_valid || !drv->remain_on_channel_active ||
        !drv->remain_on_channel_freq)
        goto free_rx;

    /* Firmware supplies the body and source address only. The response
     * arrives during our remain-on-channel operation; use that channel and our P2P device address. */
    os_memcpy(rx->frame + 4, drv->own_addr, ETH_ALEN);
    os_memcpy(rx->frame + 16, rx->frame + 10, ETH_ALEN);
    os_memset(&event, 0, sizeof(event));
    event.rx_mgmt.frame = rx->frame;
    event.rx_mgmt.frame_len = rx->frame_len;
    event.rx_mgmt.freq = drv->remain_on_channel_freq;
    SYNA_DRV_LOG(MSG_DEBUG, "P2P Action RX -> supplicant sa=" MACSTR
                 " freq=%u len=%u", MAC2STR(rx->frame + 10),
                 drv->remain_on_channel_freq, (unsigned)rx->frame_len);
    wpa_supplicant_event(drv->ctx, EVENT_RX_MGMT, &event);

free_rx:
    os_free(rx->frame);
    os_free(rx);
}

static void handle_p2p_action_tx_status(struct driver_syna_data *drv,
                                         unsigned int status)
{
    union wpa_event_data event;
    u8 *frame = drv->p2p_action_tx_frame;

    if (!frame)
        return;
    os_memset(&event, 0, sizeof(event));
    event.tx_status.type = WLAN_FC_TYPE_MGMT;
    event.tx_status.stype = WLAN_FC_STYPE_ACTION;
    event.tx_status.dst = frame + 4;
    event.tx_status.data = frame;
    event.tx_status.data_len = drv->p2p_action_tx_frame_len;
    event.tx_status.ack = status == WLC_E_STATUS_SUCCESS;
    drv->p2p_action_tx_frame = NULL;
    drv->p2p_action_tx_frame_len = 0;
    wpa_supplicant_event(drv->ctx, EVENT_TX_STATUS, &event);
    SYNA_DRV_LOG(MSG_DEBUG, "P2P Action TX status=%u ack=%d",
                 status, event.tx_status.ack);
    os_free(frame);
}

static void handle_p2p_probe_req(struct driver_syna_data *drv,
                                 drv_syna_msg_t *drv_msg)
{
    drv_p2p_probe_req_t *probe = drv_msg->data;
    const struct ieee80211_mgmt *mgmt;
    union wpa_event_data event;
    struct os_reltime now;
    u32 now_ms;
    u16 seq;

    if (!probe)
        return;
    if (!drv->remain_on_channel_active) {
        os_free(probe);
        return;
    }

    mgmt = (const struct ieee80211_mgmt *)probe->frame;
    seq = le_to_host16(mgmt->seq_ctrl);
    if (os_get_reltime(&now) == 0) {
        now_ms = (u32)now.sec * 1000U + (u32)now.usec / 1000U;
        if (drv->last_probe_valid && drv->last_probe_seq == seq &&
            os_memcmp(drv->last_probe_sa, mgmt->sa, ETH_ALEN) == 0 &&
            now_ms - drv->last_probe_ms < 50U) {
            SYNA_DRV_LOG(MSG_DEBUG, "P2P duplicate Probe Request ignored");
            os_free(probe);
            return;
        }
        drv->last_probe_ms = now_ms;
        drv->last_probe_seq = seq;
        os_memcpy(drv->last_probe_sa, mgmt->sa, ETH_ALEN);
        drv->last_probe_valid = true;
    }

    os_memset(&event, 0, sizeof(event));
    event.rx_probe_req.sa = mgmt->sa;
    event.rx_probe_req.da = mgmt->da;
    event.rx_probe_req.bssid = mgmt->bssid;
    event.rx_probe_req.ie = probe->frame + IEEE80211_HDRLEN;
    event.rx_probe_req.ie_len = probe->frame_len - IEEE80211_HDRLEN;
    SYNA_DRV_LOG(MSG_INFO, "P2P Probe Request -> supplicant sa=" MACSTR
                 " seq=0x%x ie_len=%u", MAC2STR(mgmt->sa), seq,
                 (unsigned)event.rx_probe_req.ie_len);
    wpa_supplicant_event(drv->ctx, EVENT_RX_PROBE_REQ, &event);
    os_free(probe);
}

static void handle_remain_on_channel_event(struct driver_syna_data *drv,
                             drv_syna_message_type_t type)
{
    union wpa_event_data event;

    if (!drv->remain_on_channel_active)
        return;

    os_memset(&event, 0, sizeof(event));
    event.remain_on_channel.freq = drv->remain_on_channel_freq;
    event.remain_on_channel.duration = drv->remain_on_channel_duration;

    if (type == DRV_SYNA_EVENT_REMAIN_ON_CHANNEL_STARTED) {
        if (drv->remain_on_channel_started)
            return;
        drv->remain_on_channel_started = true;
        wpa_supplicant_event(drv->ctx, EVENT_REMAIN_ON_CHANNEL, &event);
        SYNA_DRV_LOG(MSG_DEBUG, "P2P Listen started freq=%u duration=%u",
                     drv->remain_on_channel_freq, drv->remain_on_channel_duration);
        if (!drv->remain_on_channel_expiry_pending)
            return;
    } else if (!drv->remain_on_channel_started) {
        /* Completion can arrive before the queued start notification. */
        drv->remain_on_channel_expiry_pending = true;
        return;
    }

    drv->remain_on_channel_active = false;
    drv->remain_on_channel_expiry_pending = false;
    wpa_supplicant_event(drv->ctx, EVENT_CANCEL_REMAIN_ON_CHANNEL, &event);
    SYNA_DRV_LOG(MSG_DEBUG, "P2P Listen complete freq=%u", event.remain_on_channel.freq);
}
#endif

int drv_syna_process_msg(struct driver_syna_data *drv, drv_syna_msg_t *drv_msg)
{
    switch (drv_msg->type) {
    case DRV_SYNA_EVENT_SCAN_RESULT:
        return handle_event_scan_result(drv, drv_msg);
    case DRV_SYNA_EVENT_ASSOC:
        return handle_event_assoc(drv, drv_msg);
    case DRV_SYNA_EVENT_DISASSOC:
        return handle_event_disassoc(drv, drv_msg);
    case DRV_SYNA_EVENT_DEAUTH:
        return handle_event_deauth(drv, drv_msg);
    case DRV_SYNA_EVENT_JOIN_START:
        return handle_event_external_auth(drv, drv_msg);
    case DRV_SYNA_EVENT_AUTH:
        return handle_mlme_event_mgmt(drv, drv_msg);
    case DRV_SYNA_EVENT_CH_SWITCH:
        return handle_event_ch_switch(drv, drv_msg);
#ifndef ZEPHYR_OS
    case DRV_SYNA_EVENT_INTERFACE_UNAVAILABLE:
        SYNA_DRV_LOG(MSG_INFO, "AP start failure -> Supplicant cleanup");
        wpa_supplicant_event(drv->ctx, EVENT_INTERFACE_UNAVAILABLE, NULL);
        SYNA_DRV_LOG(MSG_INFO, "AP start failure cleanup completed");
        return 0;
#endif
#if defined(CONFIG_P2P) && !defined(ZEPHYR_OS)
    case DRV_SYNA_EVENT_REMAIN_ON_CHANNEL_STARTED:
    case DRV_SYNA_EVENT_REMAIN_ON_CHANNEL_EXPIRED:
        handle_remain_on_channel_event(drv, drv_msg->type);
        return 0;
    case DRV_SYNA_EVENT_P2P_PROBE_REQ:
        handle_p2p_probe_req(drv, drv_msg);
        return 0;
    case DRV_SYNA_EVENT_P2P_ACTION_TX_STATUS:
        handle_p2p_action_tx_status(drv, drv_msg->len);
        return 0;
    case DRV_SYNA_EVENT_P2P_ACTION_RX:
        handle_p2p_action_rx(drv, drv_msg);
        return 0;
#endif
    default:
        SYNA_DRV_LOG(MSG_DEBUG, "RX unhandled type=%d", drv_msg->type);
        return -1;
    }
}

#ifndef ZEPHYR_OS
void drv_sup_adap_message_receiver(void *eloop_ctx, void *user_ctx)
{
    struct driver_syna_data *drv;
    drv_syna_msg_t drv_msg;
    osStatus_t status;

    (void)eloop_ctx;
    (void)user_ctx;
    SYNA_DRV_LOG(MSG_INFO, "RX thread loop start");

   while (1) {
        status = osMessageQueueGet(supp_queue, &drv_msg, NULL, 0);
        if (status != osOK)
            break;

        drv = drv_syna_get_event_owner(drv_msg.ifidx);
        if (!drv) {
            SYNA_DRV_LOG(MSG_ERROR,
                         "RX drop type=%d: no owner for ifidx=%d",
                         drv_msg.type, drv_msg.ifidx);
            drv_syna_free_unrouted_event(&drv_msg);
            continue;
        }

        SYNA_DRV_LOG(MSG_INFO,
                     "RX route type=%d ifidx=%d ifname=%s",
                     drv_msg.type, drv_msg.ifidx, drv->ifname);

        drv_syna_process_msg(drv, &drv_msg);
   }

   return;
}
#endif
