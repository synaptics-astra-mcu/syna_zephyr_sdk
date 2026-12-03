/**
 * Copyright (c) 2026 Synaptics Incorporated
 * SPDX-License-Identifier: Apache-2.0
 *
 * @file syna_wifi.c
 * supplicant <--> driver 
 */

#include "includes.h"
#include "common.h"
#include "drivers/driver.h"

#include "supp_main.h"
#include "sup_adap_msg.h"
#include "syna_wifi.h"
#include "driver_syna_platform.h"
#include "syna_wifi_msg.h"
#include "supplicant_mhd_transport.h"
#include "common/ieee802_11_common.h"
#include "mhd_wifi_api.h" /* core Wi-Fi API */
#include "hostapd.h"
#include "common/hw_features_common.h"
#include "wpa_supplicant_i.h"
#include "bss.h"
#include "supplicant_mhd_event.h"
#if defined(CONFIG_AP) && defined(CONFIG_P2P) && !defined(ZEPHYR_OS)
#include "wifi_network.h"
#endif

#if defined(CONFIG_WIFI_NM_WPA_SUPPLICANT_WPS)
/* mhd_wifi.h also imports bus/RTOS internals not available to supp_drv. */
extern mhd_result_t mhd_wifi_manage_custom_ie(mhd_ifidx_t interface,
    host_custom_ie_action_t action, const uint8_t *oui, uint8_t subtype,
    const void *data, uint16_t length, uint16_t which_packets);

/* Reuse MHD's custom-IE API, also used by its existing WPS implementation. */
static int drv_syna_update_wps_ie(driver_syna_data_t *drv,
                                 struct wpabuf **saved, const u8 *ies,
                                 size_t ies_len, uint16_t frame_types)
{
    const u8 *ie = ies ? get_vendor_ie(ies, ies_len, WPS_IE_VENDOR_TYPE) : NULL;
    size_t len = ie ? (size_t)ie[1] + 2 : 0;
    struct wpabuf *next = NULL;
    mhd_result_t ret;

    if (ie && *saved && wpabuf_len(*saved) == len &&
        !os_memcmp(wpabuf_head(*saved), ie, len))
        return 0;
    if (ie) {
        next = wpabuf_alloc_copy(ie, len);
        if (!next)
            return -1;
    }
    if (*saved) {
        const u8 *old = wpabuf_head(*saved);
        ret = mhd_wifi_manage_custom_ie(drv->mhd_int, HOST_REMOVE_CUSTOM_IE,
                                        old + 2, old[5], old + 6,
                                        old[1] - 4, frame_types);
        if (ret != MHD_SUCCESS) {
            wpabuf_free(next);
            wpa_printf(MSG_ERROR, "DRV_SYNA: WPS IE removal failed: %d", ret);
            return -1;
        }
        wpabuf_free(*saved);
        *saved = NULL;
    }
    if (next) {
        ret = mhd_wifi_manage_custom_ie(drv->mhd_int, HOST_ADD_CUSTOM_IE,
                                        ie + 2, ie[5], ie + 6,
                                        ie[1] - 4, frame_types);
        if (ret != MHD_SUCCESS) {
            wpabuf_free(next);
            wpa_printf(MSG_ERROR, "DRV_SYNA: WPS IE installation failed: %d", ret);
            return -1;
        }
        *saved = next;
    }
    return 0;
}
#endif

void drv_sup_adap_message_receiver(void *eloop_ctx, void *user_ctx);
/* Forward declaration for the Zephyr driver ops table and init cleanup. */
void driver_syna_deinit(void *priv);
/* Forward declaration for capability fetch used by hapd_init before its definition */
static int driver_syna_capa(driver_syna_data_t *drv);
/* The adaptor code populates a global list of drv_scan_result_t entries which
 * should be consumed by drv_syna_get_scan_results(). Declare it here as
 * extern so this file can access and drain it.
 */
extern struct dl_list drv_scan_results_list;
extern mhd_iftype_t mhd_interface_get_type(mhd_ifidx_t interface);
extern mhd_bool_t mhd_interface_is_ready_to_transceive(mhd_ifidx_t interface);

/* Unified logging macro so all driver messages share prefix and get timestamps */
#ifndef SYNA_DRV_LOG
#define SYNA_DRV_LOG(level, fmt, ...) \
    wpa_printf(level, "DRV_SYNA: " fmt, ##__VA_ARGS__)
#endif

static bool drv_syna_uses_ap_interface(driver_syna_data_t *drv)
{
    mhd_iftype_t type = mhd_interface_get_type(drv->mhd_int);

    return type == MHD_IFTYPE_AP || type == MHD_IFTYPE_P2P_GO;
}

#ifndef ZEPHYR_OS
static driver_syna_data_t
    *drv_syna_event_owners[SYNA_MAX_INTERFACES];
static unsigned int drv_syna_event_instance_count;
static bool drv_syna_event_reader_registered;

static bool drv_syna_valid_mhd_interface(mhd_interface_t interface)
{
    return (int)interface >= 0 &&
           (int)interface < (int)SYNA_MAX_INTERFACES;
}

driver_syna_data_t *drv_syna_get_event_owner(mhd_interface_t interface)
{
    if (!drv_syna_valid_mhd_interface(interface))
        return NULL;

    return drv_syna_event_owners[(int)interface];
}

/* Bind or release a route only for the requesting driver. Discovery aliases
 * use the same helper but do not change the registered instance count.
 */
static int drv_syna_set_event_owner(mhd_interface_t interface,
                                     driver_syna_data_t *drv, bool bind)
{
    driver_syna_data_t *owner;

    if (!drv || !drv_syna_valid_mhd_interface(interface))
        return -1;

    owner = drv_syna_get_event_owner(interface);
    if (owner && owner != drv) {
        SYNA_DRV_LOG(MSG_ERROR,
                     "event owner collision ifidx=%d current=%s requested=%s",
                     interface, owner->ifname, drv->ifname);
        return -1;
    }

    drv_syna_event_owners[(int)interface] = bind ? drv : NULL;
    return 0;
}

static int drv_syna_register_event_instance(driver_syna_data_t *drv)
{
    driver_syna_data_t *owner;

    if (!drv || !drv_syna_valid_mhd_interface(drv->mhd_int))
        return -1;

    owner = drv_syna_get_event_owner(drv->mhd_int);
    if (owner && owner != drv) {
        SYNA_DRV_LOG(MSG_ERROR,
                     "event owner collision ifidx=%d current=%s requested=%s",
                     drv->mhd_int, owner->ifname, drv->ifname);
        return -1;
    }

    if (!drv_syna_event_reader_registered) {
        if (eloop_register_read_event(SUPP_SUP_ADAP_MASK,
                                      drv_sup_adap_message_receiver,
                                      NULL, NULL) < 0) {
            SYNA_DRV_LOG(MSG_ERROR,
                         "failed to register global supp adaptor reader");
            return -1;
        }
        drv_syna_event_reader_registered = true;
    }

    if (drv_syna_set_event_owner(drv->mhd_int, drv, true) != 0) {
        if (drv_syna_event_instance_count == 0) {
            eloop_unregister_read_event(SUPP_SUP_ADAP_MASK);
            drv_syna_event_reader_registered = false;
        }
        return -1;
    }
    drv_syna_event_instance_count++;
    SYNA_DRV_LOG(MSG_INFO,
                 "event owner bind ifidx=%d ifname=%s instances=%u",
                 drv->mhd_int, drv->ifname,
                 drv_syna_event_instance_count);
    return 0;
}

static void drv_syna_unregister_event_instance(driver_syna_data_t *drv)
{
	bool owner_removed = false;
    int i;

    if (!drv)
        return;

    for (i = 0; i < (int)SYNA_MAX_INTERFACES; i++) {
        if (drv_syna_get_event_owner(i) == drv &&
            drv_syna_set_event_owner(i, drv, false) == 0)
            owner_removed = true;
    }

    if (!owner_removed)
        return;

    if (drv_syna_event_instance_count > 0)
        drv_syna_event_instance_count--;

    if (drv_syna_event_instance_count == 0 &&
        drv_syna_event_reader_registered) {
        eloop_unregister_read_event(SUPP_SUP_ADAP_MASK);
        drv_syna_event_reader_registered = false;
    }

    SYNA_DRV_LOG(MSG_INFO,
                 "event owner unbind ifname=%s instances=%u",
                 drv->ifname, drv_syna_event_instance_count);
}

static mhd_interface_t drv_syna_resolve_mhd_interface(const char *ifname)
{
    mhd_ifidx_t interface;

    if (!ifname || !ifname[0])
        return MHD_INVAL_INTERFACE_IDX;

    if (mhd_wifi_api_get_interface_by_name(ifname, &interface) == MHD_SUCCESS)
        return (mhd_interface_t)interface;

    return MHD_INVAL_INTERFACE_IDX;
}

static int drv_syna_set_l2_eapol_interface(driver_syna_data_t *drv,
                                           mhd_interface_t interface)
{
    struct wpa_supplicant *wpa_s;
    mhd_interface_t old_interface;

    if (!drv || !drv->ctx)
        return 0;

    wpa_s = drv->ctx;
    old_interface = drv->mhd_int;
    if (wpa_s->l2 &&
        l2_packet_set_mhd_interface(wpa_s->l2, interface) != 0)
        return -1;

    if (wpa_s->l2_br &&
        l2_packet_set_mhd_interface(wpa_s->l2_br, interface) != 0) {
        if (wpa_s->l2)
            (void) l2_packet_set_mhd_interface(wpa_s->l2,
                                               old_interface);
        return -1;
    }

    return 0;
}

static int drv_syna_read_own_addr(mhd_interface_t interface, u8 *own_addr,
                                  const char *reason)
{
    mhd_mac_t mac;

    if (!own_addr ||
        mhd_wifi_api_get_mac_address(interface, &mac) != MHD_SUCCESS) {
        SYNA_DRV_LOG(MSG_ERROR, "%s failed to get MAC for mhd_ifidx=%d",
                     reason ? reason : "role", interface);
        return -1;
    }

    if (is_zero_ether_addr(mac.octet) ||
        is_multicast_ether_addr(mac.octet)) {
        SYNA_DRV_LOG(MSG_ERROR, "%s invalid MAC " MACSTR " for mhd_ifidx=%d",
                     reason ? reason : "role", MAC2STR(mac.octet), interface);
        return -1;
    }

    os_memcpy(own_addr, mac.octet, ETH_ALEN);
    return 0;
}

static void drv_syna_apply_own_addr(driver_syna_data_t *drv,
                                    const u8 *own_addr,
                                    const char *reason)
{
    struct wpa_supplicant *wpa_s;
    bool changed;

    if (!drv || !own_addr)
        return;

    changed = !drv->own_addr_valid ||
              os_memcmp(drv->own_addr, own_addr, ETH_ALEN) != 0;
    os_memcpy(drv->own_addr, own_addr, ETH_ALEN);
    drv->own_addr_valid = true;

    if (drv->ctx) {
        wpa_s = drv->ctx;
        os_memcpy(wpa_s->own_addr, own_addr, ETH_ALEN);
        if (wpa_s->wpa)
            wpa_sm_set_own_addr(wpa_s->wpa, wpa_s->own_addr);
    }

    if (drv->hapd)
        os_memcpy(drv->hapd->own_addr, own_addr, ETH_ALEN);

    if (changed) {
        SYNA_DRV_LOG(MSG_INFO, "%s own_addr=" MACSTR " ifname=%s ifidx=%d",
                     reason ? reason : "role", MAC2STR(drv->own_addr),
                     drv->ifname, drv->mhd_int);
    }
}

static int drv_syna_refresh_own_addr(driver_syna_data_t *drv,
                                     mhd_interface_t interface,
                                     const char *reason)
{
    u8 own_addr[ETH_ALEN];

    if (drv_syna_read_own_addr(interface, own_addr, reason) != 0)
        return -1;

    drv_syna_apply_own_addr(drv, own_addr, reason);
    return 0;
}

static int drv_syna_set_mhd_interface(driver_syna_data_t *drv,
                                      mhd_interface_t interface,
                                      const char *reason)
{
    char mhd_ifname[WIFI_INTERFACE_NAME_MAX_LEN];
    u8 own_addr[ETH_ALEN];
    driver_syna_data_t *owner;
    mhd_interface_t old_interface;

    if (!drv || !drv_syna_valid_mhd_interface(interface))
    {
        SYNA_DRV_LOG(MSG_ERROR, "%s invalid mhd_ifidx=%d",
                     reason ? reason : "role", interface);
        return -1;
    }

    if (mhd_wifi_api_get_ifname(interface, mhd_ifname,
                                sizeof(mhd_ifname)) != MHD_SUCCESS) {
        SYNA_DRV_LOG(MSG_ERROR,
                     "%s MHD interface %d was not created by an application",
                     reason ? reason : "role", interface);
        return -1;
    }

    if (drv_syna_read_own_addr(interface, own_addr, reason) != 0)
        return -1;

    old_interface = drv->mhd_int;
    if (old_interface == interface) {
        drv_syna_apply_own_addr(drv, own_addr, reason);
        return 0;
    }

    owner = drv_syna_get_event_owner(interface);
    if (drv->initialized && owner && owner != drv) {
        SYNA_DRV_LOG(MSG_ERROR,
                     "%s mhd_ifidx=%d owned by %s, requested by %s",
                     reason ? reason : "role", interface,
                     owner->ifname, drv->ifname);
        return -1;
    }

    if (drv->initialized &&
        sup_adap_register_interface_event_handler(interface) != 0) {
        SYNA_DRV_LOG(MSG_ERROR,
                     "%s failed to register MHD event handler for ifidx=%d",
                     reason ? reason : "role", interface);
        return -1;
    }

    if (drv_syna_set_l2_eapol_interface(drv, interface) != 0) {
        if (drv->initialized)
            (void)mhd_wifi_api_unset_event_handler(interface);
        SYNA_DRV_LOG(MSG_ERROR,
                     "%s failed to switch mhd_ifidx %d -> %d ifname=%s",
                     reason ? reason : "role", old_interface, interface,
                     drv->ifname);
        return -1;
    }

    if (drv->initialized) {
        if (mhd_wifi_api_unset_event_handler(old_interface) != MHD_SUCCESS) {
            (void)mhd_wifi_api_unset_event_handler(interface);
            (void)sup_adap_register_interface_event_handler(old_interface);
            (void)drv_syna_set_l2_eapol_interface(drv, old_interface);
            SYNA_DRV_LOG(MSG_ERROR,
                         "%s failed to unregister MHD event handler for ifidx=%d",
                         reason ? reason : "role", old_interface);
            return -1;
        }
        if (drv_syna_set_event_owner(interface, drv, true) != 0) {
            (void)mhd_wifi_api_unset_event_handler(interface);
            (void)sup_adap_register_interface_event_handler(old_interface);
            (void)drv_syna_set_l2_eapol_interface(drv, old_interface);
            return -1;
        }
        if (drv_syna_get_event_owner(old_interface) == drv)
            (void)drv_syna_set_event_owner(old_interface, drv, false);
    }

    drv->mhd_int = interface;
    drv_syna_apply_own_addr(drv, own_addr, reason);
    SYNA_DRV_LOG(MSG_INFO,
                 "%s switch mhd_ifidx %d -> %d ifname=%s mhd_name=%s",
                 reason ? reason : "role", old_interface, interface,
                 drv->ifname, mhd_ifname);

    return 0;
}
#else
static int drv_syna_set_mhd_interface(driver_syna_data_t *drv,
                                      mhd_interface_t interface,
                                      const char *reason)
{
    mhd_interface_t old_interface;

    if (!drv || !mhd_interface_get_netif(interface)) {
        SYNA_DRV_LOG(MSG_ERROR, "%s invalid mhd_ifidx=%d",
                     reason ? reason : "role", interface);
        return -1;
    }

    old_interface = drv->mhd_int;
    drv->mhd_int = interface;
    if (old_interface != interface)
        SYNA_DRV_LOG(MSG_INFO,
                     "%s switch mhd_ifidx %d -> %d ifname=%s",
                     reason ? reason : "role", old_interface, interface,
                     drv->ifname);

    return 0;
}
#endif

#if defined(CONFIG_AP) && defined(CONFIG_P2P) && !defined(ZEPHYR_OS)
static bool drv_syna_is_go(driver_syna_data_t *drv)
{
    struct wpa_supplicant *wpa_s = drv->hapd ? NULL : drv->ctx;
    struct wpa_ssid *ssid = wpa_s ? wpa_s->current_ssid : NULL;

    return ssid && (ssid->mode == WPAS_MODE_P2P_GO ||
                    ssid->mode == WPAS_MODE_P2P_GROUP_FORMATION);
}

static int drv_syna_restore_go_addr(driver_syna_data_t *drv)
{
    if (!drv->go_addr_saved)
        return 0;
    if (mhd_wifi_api_set_mac_address(drv->go_interface,
                                    &drv->go_original_addr) != MHD_SUCCESS) {
        SYNA_DRV_LOG(MSG_ERROR, "GO AP address restore failed ifidx=%d",
                     drv->go_interface);
        return -1;
    }
    drv->go_addr_saved = false;
    return 0;
}

static int drv_syna_prepare_go(driver_syna_data_t *drv)
{
    mhd_interface_t ap = MHD_INVAL_INTERFACE_IDX;
    mhd_mac_t original, negotiated;
    driver_syna_data_t *owner;

    if (drv->go_addr_saved) {
        if (drv->mhd_int != drv->go_interface)
            SYNA_DRV_LOG(MSG_ERROR,
                         "GO prepare: saved AP ifidx=%d differs from current ifidx=%d",
                         drv->go_interface, drv->mhd_int);
        return drv->mhd_int == drv->go_interface ? 0 : -1;
    }
    /* This port reuses wlan0 for P2P. Do not steal an active STA/AP. */
    if (drv->associated || !drv->own_addr_valid) {
        SYNA_DRV_LOG(MSG_ERROR,
                     "GO prepare: rejected ifname=%s ifidx=%d associated=%d own_addr_valid=%d",
                     drv->ifname, drv->mhd_int, drv->associated,
                     drv->own_addr_valid);
        return -1;
    }
    /* The platform reserves wl1 for AP/GO; never allocate another AP BSS.
     * wl1 may already have its own supplicant context. Reject that ownership
     * conflict before changing its MAC, events or EAPOL registration. */
    ap = drv_syna_resolve_mhd_interface("wl1");
    if (!drv_syna_valid_mhd_interface(ap) ||
        (mhd_interface_get_type(ap) != MHD_IFTYPE_AP &&
         mhd_interface_get_type(ap) != MHD_IFTYPE_P2P_GO)) {
        SYNA_DRV_LOG(MSG_ERROR, "GO prepare: wl1 is not a prepared AP interface");
        return -1;
    }
    if (mhd_interface_is_ready_to_transceive(ap)) {
        SYNA_DRV_LOG(MSG_ERROR, "GO prepare: wl1 is already active");
        return -1;
    }
    owner = drv_syna_get_event_owner(ap);
    if (owner && owner != drv) {
        SYNA_DRV_LOG(MSG_ERROR,
                     "GO prepare: wl1 is owned by %s; group context handoff required",
                     owner->ifname);
        return -1;
    }
    if (sup_adap_cleanup_assoc_ies(drv->mhd_int) != 0) {
        SYNA_DRV_LOG(MSG_ERROR,
                     "GO prepare: STA association IE cleanup incomplete");
        return -1;
    }
    if (mhd_wifi_api_get_mac_address(ap, &original) != MHD_SUCCESS) {
        SYNA_DRV_LOG(MSG_ERROR, "GO prepare: cannot read AP MAC ifidx=%d", ap);
        goto fail;
    }
    /* Negotiation already advertised wlan0's group address. Preserve it
     * on the separate hardware AP BSS; never change the STA's address. */
    os_memcpy(negotiated.octet, drv->own_addr, ETH_ALEN);
    drv->go_interface = ap;
    drv->go_original_addr = original;
    drv->go_addr_saved = true;
    if (mhd_wifi_api_set_mac_address(ap, &negotiated) != MHD_SUCCESS) {
        SYNA_DRV_LOG(MSG_ERROR, "GO cannot bind negotiated MAC on AP ifidx=%d", ap);
        goto fail;
    }
    if (drv_syna_set_mhd_interface(drv, ap, "prepare-go") != 0)
        goto fail;
    SYNA_DRV_LOG(MSG_INFO, "GO bound to AP ifidx=%d addr=" MACSTR,
                 ap, MAC2STR(drv->own_addr));
    return 0;
fail:
    if (drv_syna_restore_go_addr(drv) != 0)
        SYNA_DRV_LOG(MSG_ERROR, "GO prepare: cleanup incomplete; retry or reboot required");
    return -1;
}
#endif

#ifndef ZEPHYR_OS
int drv_syna_register_transport(driver_syna_data_t *drv)
{
    return sup_adap_register_mhd_event_handler(drv->mhd_int);
}

int drv_syna_post_init(driver_syna_data_t *drv)
{
    if (drv_syna_refresh_own_addr(drv, drv->mhd_int, "init") != 0) {
        wpa_printf(MSG_ERROR,
                   "Failed to get own address for interface %s",
                   drv->ifname);
        return -1;
    }

    if (eloop_register_read_event(SUPP_SUP_ADAP_MASK,
                                  drv_sup_adap_message_receiver,
                                  drv, NULL) < 0) {
        wpa_printf(MSG_ERROR, "Failed to register supp adaptor read event");
        return -1;
    }

    return 0;
}

void drv_syna_pre_deinit(driver_syna_data_t *drv)
{
    drv_syna_unregister_event_instance(drv);
}

void drv_syna_notify_scan_started(driver_syna_data_t *drv)
{
    (void)drv;
}

void drv_syna_prepare_assoc_bandwidth(struct wpa_supplicant *wpa_s,
                                      const u8 *target_bssid,
                                      struct wpa_driver_associate_params *params)
{
    if (wpa_s && target_bssid) {
        struct wpa_bss *bss = wpa_bss_get_bssid_latest(wpa_s, target_bssid);

        if (bss) {
            params->freq.bandwidth = chan_width_to_mhz(bss->max_cw);
            SYNA_DRV_LOG(MSG_DEBUG,
                         "assoc bw derived from bss " MACSTR " (%s) = %d",
                         MAC2STR(target_bssid),
                         params->bssid ? "bssid" : "hint",
                         params->freq.bandwidth);
        } else {
            SYNA_DRV_LOG(MSG_DEBUG,
                         "assoc bss lookup failed for " MACSTR ", continue with default bw",
                         MAC2STR(target_bssid));
        }
    } else {
        SYNA_DRV_LOG(MSG_DEBUG,
                     "assoc no bssid/hint (FW BSS selection), continue with default bw");
    }
}

int drv_syna_validate_key_install(int deleting, int is_pairwise,
                                  struct wpa_driver_set_key_params *params)
{
    if (!deleting && is_pairwise && (params->key_flag & KEY_FLAG_NEXT)) {
        SYNA_DRV_LOG(MSG_DEBUG,
                     "set_key skip unsupported NEXT key (idx=%d flags=0x%x)",
                     params->key_idx, params->key_flag);
        return -1;
    }

    return 0;
}
#endif

#ifdef CONFIG_AP
/* Hostapd (AP mode) initializer: mirrors driver_syna_init but tailored for AP context. */
void * drv_syna_hapd_init(struct hostapd_data *hapd, struct wpa_init_params *params)
{
    struct driver_syna_data *drv;
    mhd_init_status_t init_status;
#ifndef ZEPHYR_OS
    mhd_interface_t ap_interface;
#endif
    drv = os_zalloc(sizeof(struct driver_syna_data));
    if (!drv) {
        SYNA_DRV_LOG(MSG_ERROR, "hapd_init alloc failed");
        return NULL;
    }
    if (!params || !params->ifname || !params->ifname[0]) {
        SYNA_DRV_LOG(MSG_ERROR, "hapd_init requires an application interface name");
        os_free(drv);
        return NULL;
    }
    drv->hapd = hapd;
    drv->ctx = NULL; /* hostapd uses hapd pointer path instead of wpa_s ctx */
    os_strlcpy(drv->ifname, params->ifname, sizeof(drv->ifname));

    mhd_wifi_api_wait_for_ready(&init_status, osWaitForever);
    if (init_status != MHD_INIT_SUCCESS) {
        SYNA_DRV_LOG(MSG_ERROR, "hapd_init MHD not ready status=%d",
                     init_status);
        os_free(drv);
        return NULL;
    }
#ifndef ZEPHYR_OS
    ap_interface = drv_syna_resolve_mhd_interface(drv->ifname);
    if (!drv_syna_valid_mhd_interface(ap_interface) ||
        (mhd_interface_get_type(ap_interface) != MHD_IFTYPE_AP &&
         mhd_interface_get_type(ap_interface) != MHD_IFTYPE_P2P_GO)) {
        SYNA_DRV_LOG(MSG_ERROR,
                     "hapd_init interface %s is not a valid AP MHD interface",
                     drv->ifname);
        os_free(drv);
        return NULL;
    }
    drv->mhd_int = ap_interface;
    if (drv_syna_set_mhd_interface(drv, ap_interface,
                                   "hapd_init") != 0) {
        SYNA_DRV_LOG(MSG_ERROR,
                     "hapd_init no existing MHD interface for %s",
                     drv->ifname);
        os_free(drv);
        return NULL;
    }
#else
    drv->mhd_int = MHD_AP_INTERFACE;
#endif
    dl_list_init(&drv->scan_result_list);
    drv->initialized = 0;

    /* Fetch / cache capabilities for AP decisions (cipher/AKM exposure). */
    if (driver_syna_capa(drv) != 0) {
        SYNA_DRV_LOG(MSG_ERROR, "hapd_init capabilities fetch failed");
        os_free(drv);
        return NULL;
    }

#ifndef ZEPHYR_OS
    if (drv_syna_register_event_instance(drv) < 0) {
        SYNA_DRV_LOG(MSG_ERROR, "hapd_init eloop register failed");
        os_free(drv);
        return NULL;
    }
#endif

    drv->initialized = 1;
    SYNA_DRV_LOG(MSG_INFO, "hapd_init ifname=%s mhd_ifidx=%d", drv->ifname,
                 drv->mhd_int);
    return drv;
}

void drv_syna_hapd_deinit(void *priv)
{
    struct driver_syna_data *drv = priv;
    if (!drv) return;
    SYNA_DRV_LOG(MSG_INFO, "hapd_deinit ifname=%s ap_started=%d", drv->ifname, drv->ap_started);
    if (drv->ap_started) {
        int32_t rc = mhd_wifi_api_stop_ap(drv->mhd_int, MHD_TRUE);
        SYNA_DRV_LOG(MSG_INFO, "stop_ap invoked rc=%ld", (long)rc);
        drv->ap_started = 0;
    }
    /* Reuse generic deinit logic for list cleanup & eloop unregister */
    driver_syna_deinit(drv);
}

int drv_syna_deinit_ap(void *priv)
{
    struct driver_syna_data *drv = priv;
#ifndef ZEPHYR_OS
    driver_syna_data_t *primary_owner;
    mhd_interface_t primary_interface;
#endif
    mhd_result_t rc = MHD_SUCCESS;
    if (!drv)
        return -1;
    SYNA_DRV_LOG(MSG_INFO, "deinit_ap ifname=%s ap_started=%d",
                 drv->ifname, drv->ap_started);
    if (drv->ap_started
#if defined(CONFIG_P2P) && !defined(ZEPHYR_OS)
        || drv->go_addr_saved /* startup may have raised BSS before failing */
#endif
        ) {
        rc = mhd_wifi_api_stop_ap(drv->mhd_int, MHD_TRUE);
        SYNA_DRV_LOG(MSG_INFO, "stop_ap rc=%ld", (long)rc);
#ifndef CONFIG_P2P
        if (rc != MHD_SUCCESS)
            return rc;
#endif
        if (rc == MHD_SUCCESS)
            drv->ap_started = 0;
    }
#ifdef CONFIG_P2P
    mhd_interface_t ie_interface = drv->mhd_int;
    int restore_rc = 0;
#ifndef ZEPHYR_OS
    if (drv->go_addr_saved)
        ie_interface = drv->go_interface;
#endif
    int ie_rc = syna_adapt_clear_go_ies(ie_interface);
#ifndef ZEPHYR_OS
    restore_rc = drv_syna_restore_go_addr(drv);
#endif
    if (rc != MHD_SUCCESS || ie_rc != 0 || restore_rc != 0)
        return -1;
#endif

#ifndef ZEPHYR_OS
    primary_interface = mhd_interface_get_primary();
    primary_owner = drv_syna_get_event_owner(primary_interface);
    if (primary_owner && primary_owner != drv)
        return rc;

    if (drv_syna_set_mhd_interface(drv, primary_interface,
                                   "deinit_ap") != 0)
        return -1;
#endif

    return rc;
}

#endif

/* Map firmware capability struct into wpa_driver_capa.
 * For now we set a conservative baseline plus specific AKMs/flags inferred from tokens.
 */
static int driver_syna_build_capa_from_fw(driver_syna_data_t *drv, const mhd_wifi_fw_cap_t *fw)
{
    struct wpa_driver_capa *c = &drv->capa;
    int i;
    os_memset(c, 0, sizeof(*c));

    /* Base auth: limit to OPEN only (per current requirement) */
    c->auth = WPA_DRIVER_AUTH_OPEN;

    /* Key management: start with WPA/WPA2 (PSK + 802.1X) and add SAE/FT/OWE if advertised. */
    c->key_mgmt = WPA_DRIVER_CAPA_KEY_MGMT_WPA |
                  WPA_DRIVER_CAPA_KEY_MGMT_WPA_PSK |
                  WPA_DRIVER_CAPA_KEY_MGMT_WPA2 |
                  WPA_DRIVER_CAPA_KEY_MGMT_WPA2_PSK |
                  WPA_DRIVER_CAPA_KEY_MGMT_PSK_SHA256 |
                  WPA_DRIVER_CAPA_KEY_MGMT_SUITE_B |
                  WPA_DRIVER_CAPA_KEY_MGMT_DPP;
    if (fw->akm & MHD_FW_CAP_AKM_SAE) {
        c->key_mgmt |= WPA_DRIVER_CAPA_KEY_MGMT_SAE; /* SAE */
        c->key_mgmt |= WPA_DRIVER_CAPA_KEY_MGMT_SAE_EXT_KEY; /* SAE-EXT-KEY */
    }
    if ((fw->akm & MHD_FW_CAP_AKM_FT) && (fw->akm & MHD_FW_CAP_AKM_SAE))
        c->key_mgmt |= WPA_DRIVER_CAPA_KEY_MGMT_FT_SAE; /* FT+SAE */
    if (fw->akm & MHD_FW_CAP_AKM_FT)
        c->key_mgmt |= WPA_DRIVER_CAPA_KEY_MGMT_FT | WPA_DRIVER_CAPA_KEY_MGMT_FT_PSK; /* generic FT support */
    if (fw->flags & MHD_FW_CAP_FLAG_OWE_AP)   c->key_mgmt |= WPA_DRIVER_CAPA_KEY_MGMT_OWE;

    for (i = 0; i < WPA_IF_MAX; i++)
        c->key_mgmt_iftype[i] = c->key_mgmt;

    /* Cipher suites: assume modern AES-GCMP/CCMP baseline; add BIP variants if mfp present. */
    c->enc = WPA_DRIVER_CAPA_ENC_CCMP | WPA_DRIVER_CAPA_ENC_GCMP |
             WPA_DRIVER_CAPA_ENC_GCMP_256 | WPA_DRIVER_CAPA_ENC_CCMP_256;
    if (fw->mfp) {
        c->enc |= WPA_DRIVER_CAPA_ENC_BIP | WPA_DRIVER_CAPA_ENC_BIP_GMAC_128 |
                  WPA_DRIVER_CAPA_ENC_BIP_GMAC_256 | WPA_DRIVER_CAPA_ENC_BIP_CMAC_256;
    }

    /* Flags: enable AP/P2P if tokens present; multi-band/MBSS approximate mapping.
     * For fake AP enablement in simulation/QEMU builds we unconditionally expose
     * WPA_DRIVER_FLAGS_AP so that the wpa_supplicant AP state machine proceeds
     * even if the underlying stub firmware capability struct reports ap=0.
     * If real firmware capability gating is desired later, guard the following
     * line with a build option (e.g. CONFIG_FAKE_AP_CAP) and fall back to fw->ap.
     */
    c->flags |= WPA_DRIVER_FLAGS_AP; /* fake AP support always advertised */
    if (fw->ap)  c->flags |= WPA_DRIVER_FLAGS_AP; /* retain original condition for clarity */
    if (fw->flags & MHD_FW_CAP_FLAG_P2P) c->flags |= WPA_DRIVER_FLAGS_P2P_CAPABLE;
    if (fw->flags & MHD_FW_CAP_FLAG_DUALBAND) c->flags |= WPA_DRIVER_FLAGS_HT_IBSS; /* placeholder for dualband */
    c->flags |= WPA_DRIVER_FLAGS_BSS_SELECTION; /* allow supplicant FT roam BSS refresh path */
    if (fw->akm & MHD_FW_CAP_AKM_SAE) {
        c->flags |= WPA_DRIVER_FLAGS_SAE; /* Host-side SAE via external authentication */
        c->flags2 |= WPA_DRIVER_FLAGS2_SAE_OFFLOAD_STA;
    }
#ifdef WPA_DRIVER_FLAGS2_6GHz
    if (fw->flags & MHD_FW_CAP_FLAG_6G)   c->flags2 |= WPA_DRIVER_FLAGS2_6GHz;
#endif
#ifdef WPA_DRIVER_FLAGS2_TWT_RESPONDER
    if (fw->flags & MHD_FW_CAP_FLAG_TWT)      c->flags2 |= WPA_DRIVER_FLAGS2_TWT_RESPONDER;
#endif

    if (fw->flags & MHD_FW_CAP_FLAG_MLO)    c->flags2 |= WPA_DRIVER_FLAGS2_MLO;
    if (fw->flags & MHD_FW_CAP_FLAG_BEACON_PROT)
        c->flags |= WPA_DRIVER_FLAGS_BEACON_PROTECTION;

    /* Conservative scan/ remain-on-channel defaults */
    c->max_scan_ssids = 4;
#ifndef ZEPHYR_OS
    /* Zephyr's hostap capability structure does not expose this field. */
    c->max_probe_req_ie_len = 256; /* WPS/P2P IEs are installed through bsscfg:vndr_ie. */
#endif
    c->max_sched_scan_ssids = 0;
    c->max_sched_scan_plans = 0;
    c->max_sched_scan_plan_interval = 0;
    c->max_sched_scan_plan_iterations = 0;
    c->sched_scan_supported = 0;
    c->max_match_sets = 0;
    c->num_multichan_concurrent = fw->rsdb ? 2 : 1;
    c->max_remain_on_chan = 30000; /* MHD P2P Listen dwell is a 16-bit ms value. */

    drv->has_capability = 1;

    SYNA_DRV_LOG(MSG_DEBUG, "fw caps mapped key_mgmt=0x%x enc=0x%x flags=0x%llx flags2=0x%llx",
                 c->key_mgmt, c->enc, (unsigned long long)c->flags, (unsigned long long)c->flags2);
    return 0;
}

static int driver_syna_capa(driver_syna_data_t *drv)
{
    mhd_wifi_fw_cap_t fwcap;
    mhd_result_t rc = mhd_wifi_api_get_cap(&fwcap);
    if (rc != MHD_SUCCESS) {
        SYNA_DRV_LOG(MSG_ERROR, "mhd_wifi_api_get_cap failed rc=%ld", (long)rc);
        return -1;
    }
    driver_syna_build_capa_from_fw(drv, &fwcap);
    SYNA_DRV_LOG(MSG_DEBUG, "capabilities cached (key_mgmt=0x%x enc=0x%x)", drv->capa.key_mgmt, drv->capa.enc);
    return 0;
}

static const char *drv_syna_hwmode_str(enum hostapd_hw_mode mode)
{
    switch (mode) {
    case HOSTAPD_MODE_IEEE80211B:
        return "802.11b";
    case HOSTAPD_MODE_IEEE80211G:
        return "802.11g";
    case HOSTAPD_MODE_IEEE80211A:
        return "802.11a";
    case HOSTAPD_MODE_IEEE80211AD:
        return "802.11ad";
    default:
        return "?";
    }
}

static const char *drv_syna_opmode_str(unsigned int opmode)
{
    switch (opmode) {
    case IEEE80211_MODE_INFRA:
        return "INFRA";
    case IEEE80211_MODE_IBSS:
        return "IBSS";
    case IEEE80211_MODE_AP:
        return "AP";
    case IEEE80211_MODE_MESH:
        return "MESH";
    default:
        return "UNUSED";
    }
}

static size_t drv_syna_min_size(size_t a, size_t b)
{
    return a < b ? a : b;
}

static void drv_syna_copy_he_cap(struct he_capabilities *dst_he,
                                 const mhd_wifi_he_cap_t *src_he)
{
    if (!dst_he || !src_he)
        return;

    dst_he->he_supported = 1;
    os_memcpy(dst_he->mac_cap, src_he->mac_cap_info,
              drv_syna_min_size(sizeof(dst_he->mac_cap),
                                sizeof(src_he->mac_cap_info)));
    os_memcpy(dst_he->phy_cap, src_he->phy_cap_info,
              drv_syna_min_size(sizeof(dst_he->phy_cap),
                                sizeof(src_he->phy_cap_info)));
    os_memcpy(dst_he->mcs, &src_he->he_mcs_nss_supp,
              drv_syna_min_size(sizeof(dst_he->mcs),
                                sizeof(src_he->he_mcs_nss_supp)));
    os_memcpy(dst_he->ppet, src_he->ppe_thres,
              drv_syna_min_size(sizeof(dst_he->ppet),
                                sizeof(src_he->ppe_thres)));
                          
    dst_he->he_6ghz_capa = src_he->cap_6ghz;

    /* Issue: hostapd_check_he_6ghz_capab() compares these 6 GHz capability
     * fields against hostapd's defaults (max_mpdu=2, max_ampdu_len_exp=7,
     * rx_ant_pat=1, tx_ant_pat=1) and returns -1 if firmware reports lower,
     * blocking 6 GHz SoftAP startup.
     *
     * Why done here: These fields are normally settable via hostapd.conf, but
     * the current platform uses wpa_supplicant with CONFIG_AP which does not
     * expose he_6ghz_* config knobs. There is no way to override the defaults
     * without modifying open source code. So we set them as a minimum floor
     * in this port layer. OR is used so any higher firmware value is preserved.
     *
     * When to remove: Once wpa_supplicant AP mode exposes he_6ghz_* config
     * keys (open source change), or hostapd_check_he_6ghz_capab() is updated
     * to warn instead of hard-fail, this workaround can be dropped.
     */
    dst_he->he_6ghz_capa |= (7 << HE_6GHZ_BAND_CAP_MAX_AMPDU_LEN_EXP_SHIFT) &
                              HE_6GHZ_BAND_CAP_MAX_AMPDU_LEN_EXP_MASK;
    dst_he->he_6ghz_capa |= (2 << HE_6GHZ_BAND_CAP_MAX_MPDU_LEN_SHIFT) &
                              HE_6GHZ_BAND_CAP_MAX_MPDU_LEN_MASK;
    dst_he->he_6ghz_capa |= HE_6GHZ_BAND_CAP_RX_ANTPAT_CONS;
    dst_he->he_6ghz_capa |= HE_6GHZ_BAND_CAP_TX_ANTPAT_CONS;
    
}

static void drv_syna_copy_eht_cap(struct eht_capabilities *dst_eht,
                                  const mhd_wifi_eht_cap_t *src_eht)
{
    if (!dst_eht || !src_eht)
        return;

    dst_eht->eht_supported = true;
    dst_eht->mac_cap = src_eht->mac_cap_info;
    os_memcpy(dst_eht->phy_cap, src_eht->phy_cap_info,
              drv_syna_min_size(sizeof(dst_eht->phy_cap),
                                sizeof(src_eht->phy_cap_info)));
    os_memcpy(dst_eht->mcs, &src_eht->eht_mcs_nss_supp,
              drv_syna_min_size(sizeof(dst_eht->mcs),
                                sizeof(src_eht->eht_mcs_nss_supp)));
    os_memset(dst_eht->ppet, 0, sizeof(dst_eht->ppet));
    os_memcpy(dst_eht->ppet, src_eht->ppe_thres,
              drv_syna_min_size(sizeof(dst_eht->ppet),
                                sizeof(src_eht->ppe_thres)));
}

/* Map one types_mask to one hostap opmode by fixed priority. */
static unsigned int drv_syna_type_mask_to_ieee_idx(uint16_t types_mask)
{
    if (types_mask & (uint16_t)(1U << MHD_IFTYPE_STATION))
        return IEEE80211_MODE_INFRA;

    if (types_mask & (uint16_t)(1U << MHD_IFTYPE_ADHOC))
        return IEEE80211_MODE_IBSS;

    if (types_mask & (uint16_t)(1U << MHD_IFTYPE_AP))
        return IEEE80211_MODE_AP;

    if (types_mask & (uint16_t)(1U << MHD_IFTYPE_MESH_POINT))
        return IEEE80211_MODE_MESH;

    return IEEE80211_MODE_NUM;
}
static void drv_syna_fill_he_capab(struct hostapd_hw_modes *dst,
                                   const mhd_wifi_supported_band_t *src,
                                   unsigned int band_idx)
{
    int he_found = 0;
    const mhd_wifi_he_cap_t *mhd_he = NULL;

    if (!dst || !src)
        return;

    if (src->n_hecaps > 0 && !src->he_cap)
        return;

    os_memset(dst->he_capab, 0, sizeof(dst->he_capab));
    dst->flags |= HOSTAPD_MODE_FLAG_HE_INFO_KNOWN;

    for (int i = 0; i < src->n_hecaps; i++) {
        unsigned int target_idx;
        struct he_capabilities *he;

        mhd_he = &src->he_cap[i];
        target_idx = drv_syna_type_mask_to_ieee_idx(mhd_he->types_mask);

        if (target_idx == IEEE80211_MODE_NUM) {
            SYNA_DRV_LOG(MSG_DEBUG,
                         "band[%u] HE[%d]: unsupported types_mask=0x%04x, skip",
                         band_idx, i, (unsigned int)mhd_he->types_mask);
            continue;
        }

        if (!mhd_he->has_he) {
            SYNA_DRV_LOG(MSG_DEBUG,
                         "band[%u] HE[%d] skip: source reports has_he=0 (types_mask=0x%04x)",
                         band_idx, i, (unsigned int)mhd_he->types_mask);
            continue;
        }

        he = &dst->he_capab[target_idx];
        if (he->he_supported) {
            SYNA_DRV_LOG(MSG_DEBUG,
                         "band[%u] HE[%u:%s]: already filled, keep first match",
                         band_idx, target_idx, drv_syna_opmode_str(target_idx));
            continue;
        }

        drv_syna_copy_he_cap(he, mhd_he);

        he_found = 1;
        SYNA_DRV_LOG(MSG_DEBUG,
                     "band[%u] HE[%u:%s]: mapped from types_mask=0x%04x",
                     band_idx, target_idx, drv_syna_opmode_str(target_idx),
                     (unsigned int)mhd_he->types_mask);
    }

    if (!he_found) {
        SYNA_DRV_LOG(MSG_DEBUG,
                     "band[%u] HE: no matching HE entry for any opmode",
                     band_idx);
    }
}

/* ETH/EHT capability fill hook. */
static void drv_syna_fill_eht_capab(struct hostapd_hw_modes *dst,
                                    const mhd_wifi_supported_band_t *src,
                                    unsigned int band_idx)
{
    int eht_found = 0;
    const mhd_wifi_eht_cap_t *mhd_eht = NULL;

    if (!dst || !src)
        return;

    if (src->n_ehtcaps > 0 && !src->eht_cap)
        return;

    os_memset(dst->eht_capab, 0, sizeof(dst->eht_capab));
#ifndef ZEPHYR_OS
    dst->flags |= HOSTAPD_MODE_FLAG_EHT_INFO_KNOWN;
#endif

    for (int i = 0; i < src->n_ehtcaps; i++) {
        unsigned int target_idx;
        struct eht_capabilities *eht;

        mhd_eht = &src->eht_cap[i];
        target_idx = drv_syna_type_mask_to_ieee_idx(mhd_eht->types_mask);

        if (target_idx == IEEE80211_MODE_NUM) {
            SYNA_DRV_LOG(MSG_DEBUG,
                         "band[%u] EHT[%d]: unsupported types_mask=0x%04x, skip",
                         band_idx, i, (unsigned int)mhd_eht->types_mask);
            continue;
        }

        if (!mhd_eht->has_eht) {
            SYNA_DRV_LOG(MSG_DEBUG,
                         "band[%u] EHT[%d] skip: source reports has_eht=0 (types_mask=0x%04x)",
                         band_idx, i, (unsigned int)mhd_eht->types_mask);
            continue;
        }

        eht = &dst->eht_capab[target_idx];

        if (eht->eht_supported) {
            SYNA_DRV_LOG(MSG_DEBUG,
                         "band[%u] EHT[%u:%s]: already filled, keep first match",
                         band_idx, target_idx, drv_syna_opmode_str(target_idx));
            continue;
        }

        drv_syna_copy_eht_cap(eht, mhd_eht);

        eht_found = 1;
        SYNA_DRV_LOG(MSG_DEBUG,
                     "band[%u] EHT[%u:%s]: mapped from types_mask=0x%04x",
                     band_idx, target_idx, drv_syna_opmode_str(target_idx),
                     (unsigned int)mhd_eht->types_mask);
    }

    if (!eht_found) {
        SYNA_DRV_LOG(MSG_DEBUG,
                     "band[%u] EHT: no matching EHT entry for any opmode",
                     band_idx);
    }
}

static void drv_syna_dump_chan_list(struct hostapd_hw_modes *modes, u16 num_modes)
{
    int i;

    if (!modes)
        return;

    for (i = 0; i < num_modes; i++) {
        struct hostapd_hw_modes *mode = &modes[i];
        char str[1000];
        char *pos = str;
        char *end = pos + sizeof(str);
        int j, res;

        for (j = 0; j < mode->num_channels; j++) {
            struct hostapd_channel_data *chan = &mode->channels[j];
            res = os_snprintf(pos, end - pos, " %d%s%s%s",
                              chan->freq,
                              (chan->flag & HOSTAPD_CHAN_DISABLED) ?
                              "[DISABLED]" : "",
                              (chan->flag & HOSTAPD_CHAN_NO_IR) ?
                              "[NO_IR]" : "",
                              (chan->flag & HOSTAPD_CHAN_RADAR) ?
                              "[RADAR]" : "");
            if (os_snprintf_error(end - pos, res))
                break;
            pos += res;
        }

        *pos = '\0';
        SYNA_DRV_LOG(MSG_DEBUG, "Mode IEEE %s%s:%s",
                     drv_syna_hwmode_str(mode->mode),
                     mode->is_6ghz ? "(6GHz)" : "",
                     str);
    }
}

/* Hostap frees each context's modes array independently. */
#if defined(ZEPHYR_OS) && defined(HW_FEATURE_CACHE)
#undef HW_FEATURE_CACHE
#endif

/* Limit fixed-channel AP capabilities to its band; retain all bands for STA/ACS. */
static int drv_syna_ap_capability_band(driver_syna_data_t *drv)
{
#if defined(ZEPHYR_OS) && defined(CONFIG_AP)
    const struct hostapd_config *conf;

    if (!drv || !drv->hapd || !drv->hapd->iconf)
        return -1;
    conf = drv->hapd->iconf;
    if (!conf->channel || conf->acs ||
        conf->hw_mode == HOSTAPD_MODE_IEEE80211ANY)
        return -1;
    /* Channel numbers overlap between bands; use the operating class for 6G. */
    if (is_6ghz_op_class(conf->op_class))
        return conf->hw_mode == HOSTAPD_MODE_IEEE80211A ?
            MHD_CHANSPEC_BAND_6G : -1;
    if (conf->hw_mode == HOSTAPD_MODE_IEEE80211G ||
        conf->hw_mode == HOSTAPD_MODE_IEEE80211B)
        return MHD_CHANSPEC_BAND_2G;
    if (conf->hw_mode == HOSTAPD_MODE_IEEE80211A)
        return MHD_CHANSPEC_BAND_5G;
#else
    (void)drv;
#endif
    return -1;
}

/* Sabre platform could not execute multiple times ioctl query for current band info */
#ifdef HW_FEATURE_CACHE
uint32_t g_num_bands = 0;
struct hostapd_hw_modes *g_hw_mode = NULL;
#endif
struct hostapd_hw_modes *
drv_syna_get_hw_feature_data(void *priv, u16 *num_modes, u16 *flags,
                             u8 *dfs_domain)
{
    uint16_t num_bands = 0;
    uint16_t selected[MHD_CHANSPEC_BAND_MAX];
    uint16_t num_selected = 0;
    int required_band = drv_syna_ap_capability_band(priv);
    mhd_wifi_supported_band_t mhd_bands[MHD_CHANSPEC_BAND_MAX];

    if (num_modes) *num_modes = 0;
    if (flags) *flags = 0;
    if (dfs_domain) *dfs_domain = 0;
#ifdef HW_FEATURE_CACHE
    if (g_hw_mode && g_num_bands) {
	    int i;
	    struct hostapd_hw_modes *pmode = g_hw_mode;
	    *num_modes = g_num_bands;
	    return g_hw_mode;
    }
#endif
    int32_t rc = mhd_wifi_api_get_band_capabilities(mhd_bands, &num_bands);
    if (rc != 0 || num_bands == 0 || num_bands > MHD_CHANSPEC_BAND_MAX) {
        SYNA_DRV_LOG(MSG_ERROR, "get_hw_feature_data API failed rc=%d num=%u", (int)rc, (unsigned)num_bands);
        return NULL;
    }

    SYNA_DRV_LOG(MSG_DEBUG, "get_hw_feature_data returned %u bands. mhd_band %p", (unsigned)num_bands, mhd_bands);

    for (uint16_t i = 0; i < num_bands; i++) {
        if (required_band >= 0 && mhd_bands[i].band != required_band)
            continue;
        for (int c = 0; c < mhd_bands[i].n_channels; c++) {
            if (!(mhd_bands[i].channels[c].flags &
                  (MHD_CHAN_DISABLED | MHD_CHAN_NO_20MHZ))) {
                selected[num_selected++] = i;
                break;
            }
        }
    }
    if (!num_selected) {
        SYNA_DRV_LOG(MSG_ERROR, "configured AP band=%d unavailable", required_band);
        return NULL;
    }
    /* Allocate hostapd modes array */
    struct hostapd_hw_modes *modes = os_zalloc(sizeof(struct hostapd_hw_modes) * num_selected);
    if (!modes) {
        SYNA_DRV_LOG(MSG_ERROR, "get_hw_feature_data modes alloc failed");
        return NULL;
    }
#ifdef HW_FEATURE_CACHE
    g_hw_mode = modes;
    g_num_bands = num_selected;
#endif

    /* Translate each band from mhd format to hostapd format */
    for (uint16_t i = 0; i < num_selected; i++) {
        mhd_wifi_supported_band_t *src = &mhd_bands[selected[i]];
        struct hostapd_hw_modes *dst = &modes[i];

        /* Map band enum to hostapd mode */
        switch (src->band) {
            case MHD_CHANSPEC_BAND_2G:
                dst->mode = HOSTAPD_MODE_IEEE80211G;
                dst->is_6ghz = false;
                break;
            case MHD_CHANSPEC_BAND_5G:
                dst->mode = HOSTAPD_MODE_IEEE80211A;
                dst->is_6ghz = false;
                break;
            case MHD_CHANSPEC_BAND_6G:
                dst->mode = HOSTAPD_MODE_IEEE80211A;
                dst->is_6ghz = true;
                break;
            default:
                dst->mode = HOSTAPD_MODE_IEEE80211A;
                dst->is_6ghz = false;
                break;
        }

        SYNA_DRV_LOG(MSG_DEBUG,
                     "band[%u] src_band=%u -> mode=%s%s (mode_id=%d)",
                     i, (unsigned int)src->band,
                     drv_syna_hwmode_str(dst->mode),
                     dst->is_6ghz ? " (6GHz)" : "",
                     (int)dst->mode);
        dst->flags |= HOSTAPD_MODE_FLAG_HT_INFO_KNOWN |
                      HOSTAPD_MODE_FLAG_VHT_INFO_KNOWN;

        /* Band-only connect uses every exported frequency for a 20 MHz scan.
         * Keep disabled/non-20-MHz entries in MHD's generic capability table,
         * but do not advertise them as usable scan channels to the supplicant.
         */
        dst->num_channels = 0;
        for (int c = 0; c < src->n_channels; c++) {
            if (!(src->channels[c].flags & (MHD_CHAN_DISABLED | MHD_CHAN_NO_20MHZ)))
                dst->num_channels++;
        }
        if (dst->num_channels > 0) {
            dst->channels = os_calloc(dst->num_channels, sizeof(struct hostapd_channel_data));
            if (!dst->channels) {
                SYNA_DRV_LOG(MSG_ERROR, "get_hw_feature_data channels alloc failed band=%u count=%d bytes=%zu",
                             (unsigned)src->band, dst->num_channels,
                             (size_t)dst->num_channels * sizeof(struct hostapd_channel_data));
                goto fail;
            }
            int channel_index = 0;

            for (int c = 0; c < src->n_channels; c++) {
                mhd_wifi_channel_t *src_ch = &src->channels[c];
                struct hostapd_channel_data *dst_ch;

                if (src_ch->flags & (MHD_CHAN_DISABLED | MHD_CHAN_NO_20MHZ))
                    continue;
                dst_ch = &dst->channels[channel_index++];

                dst_ch->chan = (int)src_ch->hw_value;
                dst_ch->freq = (int)src_ch->center_freq;
                dst_ch->flag        = 0;
                dst_ch->allowed_bw  = ~0u; /* initially all widths allowed, masking done below */
                dst_ch->max_tx_power = (int)src_ch->max_power;
                dst_ch->dfs_cac_ms  = src_ch->dfs_cac_ms;

                if (src_ch->flags & MHD_CHAN_DISABLED)
                    dst_ch->flag |= HOSTAPD_CHAN_DISABLED;

                if (src_ch->flags & MHD_CHAN_NO_IR)
                    dst_ch->flag |= HOSTAPD_CHAN_NO_IR;

                if (src_ch->flags & MHD_CHAN_RADAR)
                    dst_ch->flag |= HOSTAPD_CHAN_RADAR; /* DFS required on channel */

                /* bandwidth restrictions */
                if (src_ch->flags & MHD_CHAN_NO_20MHZ)
                    dst_ch->allowed_bw &= ~HOSTAPD_CHAN_WIDTH_20;
                if (src_ch->flags & MHD_CHAN_NO_HT40PLUS)
                    dst_ch->allowed_bw &= ~HOSTAPD_CHAN_WIDTH_40P;
                if (src_ch->flags & MHD_CHAN_NO_HT40MINUS)
                    dst_ch->allowed_bw &= ~HOSTAPD_CHAN_WIDTH_40M;
                if (src_ch->flags & MHD_CHAN_NO_80MHZ)
                    dst_ch->allowed_bw &= ~HOSTAPD_CHAN_WIDTH_80;
                if (src_ch->flags & MHD_CHAN_NO_160MHZ)
                    dst_ch->allowed_bw &= ~HOSTAPD_CHAN_WIDTH_160;

                /* DFS state */
                switch (src_ch->dfs_state) {
                case MHD_DFS_USABLE:
                    dst_ch->flag |= HOSTAPD_CHAN_DFS_USABLE;
                    break;
                case MHD_DFS_AVAILABLE:
                    dst_ch->flag |= HOSTAPD_CHAN_DFS_AVAILABLE;
                    break;
                case MHD_DFS_UNAVAILABLE:
                    dst_ch->flag |= HOSTAPD_CHAN_DFS_UNAVAILABLE;
                    break;
                default:
                    break;
                }
            }
        }

        /* Translate bitrates */
        dst->num_rates = src->n_bitrates;
        if (dst->num_rates > 0) {
            dst->rates = os_calloc(dst->num_rates, sizeof(int));
            if (!dst->rates) {
                SYNA_DRV_LOG(MSG_ERROR, "get_hw_feature_data rates alloc failed band=%u", i);
                goto fail;
            }
            for (int r = 0; r < dst->num_rates; r++) {
                dst->rates[r] = (int)src->bitrates[r].bitrate; /* already in 100 Kbps units */
            }
        }

        /* Translate HT capabilities */
        if (src->ht_cap.supported) {
            dst->ht_capab = (int)src->ht_cap.cap;
            os_memcpy(&dst->mcs_set, &src->ht_cap.mcs, sizeof(dst->mcs_set));
            dst->a_mpdu_params = src->ht_cap.ampdu_factor |
                                 (src->ht_cap.ampdu_density << 2);
        }

        /* Translate VHT capabilities */
        if (src->vht_cap.supported) {
            dst->vht_capab = src->vht_cap.cap;
            os_memcpy(&dst->vht_mcs_set, &src->vht_cap.vht_mcs, sizeof(dst->vht_mcs_set));
        }

        drv_syna_fill_he_capab(dst, src, i);
        drv_syna_fill_eht_capab(dst, src, i);
    #ifndef ZEPHYR_OS
        supplicant_dump_ht_capab("DRV_SYNA", dst, i);
        supplicant_dump_vht_capab("DRV_SYNA", dst, i);
        supplicant_dump_he_capab("DRV_SYNA", dst, i);
        supplicant_dump_eht_capab("DRV_SYNA", dst, i);
    #endif

    }

    /* Set output parameters */
    if (num_modes) *num_modes = num_selected;
    if (flags) *flags = 0; /* No special flags for now */
    if (dfs_domain) *dfs_domain = 0; /* No DFS domain info */

    SYNA_DRV_LOG(MSG_INFO, "get_hw_feature_data success: %u bands", (unsigned)num_selected);
    drv_syna_dump_chan_list(modes, num_selected);

    /* MHD tables are borrowed; hostap owns the translated copies. */
    return modes;

fail:
    /* Clean up partially allocated hostapd modes */
    if (modes) {
        for (uint16_t m = 0; m < num_selected; m++) {
            if (modes[m].channels) os_free(modes[m].channels);
            if (modes[m].rates) os_free(modes[m].rates);
        }
        os_free(modes);
    }
    return NULL;
}

void *driver_syna_init_common(void *ctx, const char *ifname,
                              const void *platform_data)
{
    struct driver_syna_data *drv;
    mhd_init_status_t init_status;

    drv = os_zalloc(sizeof(struct driver_syna_data));
    if (drv == NULL) {
        wpa_printf(MSG_ERROR, "Could not allocate memory for none "
               "driver data");
        return NULL;
    }

    drv->ctx = ctx;

    if (drv_syna_store_platform_init(drv, platform_data) != 0) {
        os_free(drv);
        return NULL;
    }

    if (ifname)
        os_strlcpy(drv->ifname, ifname, sizeof(drv->ifname));
    else
        os_strlcpy(drv->ifname, "wlan0", sizeof(drv->ifname));
    /* Determine initial role by name heuristics (minimal P2P detection). */
    if (ifname && os_strncmp(ifname, "p2p-dev-", 8) == 0) {
        drv->mhd_int = MHD_P2P_INTERFACE; /* management */
    } else if (ifname && os_strncmp(ifname, "p2p-", 4) == 0) {
        drv->mhd_int = MHD_P2P_INTERFACE; /* treat as group for now */
        drv->is_p2p_group = 1;
    } else {
        drv->mhd_int = MHD_STA_INTERFACE;
    }
#ifdef ZEPHYR_OS
    drv->mhd_int = drv_syna_zephyr_interface(ctx);
#endif
#ifndef ZEPHYR_OS
    if (!ifname || !ifname[0]) {
        wpa_printf(MSG_ERROR,
                   "Driver initialization requires an application interface name");
        os_free(drv);
        return NULL;
    }
    os_strlcpy(drv->ifname, ifname, sizeof(drv->ifname));
    /* Determine initial P2P role by name heuristics. */
    if (ifname && os_strncmp(ifname, "p2p-dev-", 8) != 0 &&
        os_strncmp(ifname, "p2p-", 4) == 0)
        drv->is_p2p_group = 1;
#endif
    drv->initialized = 0;

    dl_list_init(&drv->scan_result_list);

    /* Supplicant task should wait until MHD (including WLAN FW) is initialized */
    mhd_wifi_api_wait_for_ready(&init_status, osWaitForever);
    if (init_status != MHD_INIT_SUCCESS) {
        wpa_printf(MSG_ERROR, "MHD failed to initialize. Status: %d", init_status);
        os_free(drv);
        return NULL;
    }

#ifndef ZEPHYR_OS
    drv->mhd_int = drv_syna_resolve_mhd_interface(drv->ifname);
    if (!drv_syna_valid_mhd_interface(drv->mhd_int)) {
        wpa_printf(MSG_ERROR,
                   "No existing MHD interface for supplicant interface %s",
                   drv->ifname);
        os_free(drv);
        return NULL;
    }

    if (drv_syna_refresh_own_addr(drv, drv->mhd_int, "init") != 0) {
        wpa_printf(MSG_ERROR,
                   "Failed to get own address for interface %s",
                   drv->ifname);
        os_free(drv);
        return NULL;
    }

    if (drv_syna_set_l2_eapol_interface(drv, drv->mhd_int) != 0) {
        wpa_printf(MSG_ERROR, "Failed to bind L2 EAPOL to interface %d", drv->mhd_int);
        os_free(drv);
        return NULL;
    }
#endif
    /* Request driver capabilities from driver
     * and update them to the supplicant's
     * driver interface data (driver_syna_data).
     */
    if (driver_syna_capa(drv)) {
        wpa_printf(MSG_ERROR, "Failed to update driver capabilities");
        os_free(drv);
        return NULL;
    }

    if (drv_syna_register_transport(drv) != 0) {
        wpa_printf(MSG_ERROR, "Failed to register MHD event handler for interface %d", drv->mhd_int);
        os_free(drv);
        return NULL;
    }

#ifndef ZEPHYR_OS
    if (drv_syna_register_event_instance(drv) < 0)
#else
    if (drv_syna_post_init(drv) != 0)
#endif
    {
        wpa_printf(MSG_ERROR, "Failed to register supp adaptor read event");
        driver_syna_deinit(drv);
        return NULL;
    }

    drv->initialized = 1;
    SYNA_DRV_LOG(MSG_INFO, "init ifname=%s mhd_ifidx=%d", drv->ifname,
                 drv->mhd_int);
    return drv;
}

#ifndef ZEPHYR_OS
void *driver_syna_init(void *ctx, const char *ifname)
{
    return driver_syna_init_common(ctx, ifname, NULL);
}
#endif

void driver_syna_deinit(void *priv)
{
    struct driver_syna_data *drv = priv;
        drv_scan_result_t *cur, *tmp;

    if (!drv)
        return;

    SYNA_DRV_LOG(MSG_INFO, "deinit ifname=%s initialized=%d ap_started=%d", drv->ifname, drv->initialized, drv->ap_started);
    sup_adap_scan_release(drv->mhd_int);
#if defined(CONFIG_WIFI_NM_WPA_SUPPLICANT_WPS)
    drv_syna_update_wps_ie(drv, &drv->wps_probe_ie, NULL, 0,
                           VNDR_IE_PRBREQ_FLAG);
    drv_syna_update_wps_ie(drv, &drv->wps_assoc_ie, NULL, 0,
                           VNDR_IE_ASSOCREQ_FLAG);
    wpabuf_free(drv->wps_probe_ie);
    wpabuf_free(drv->wps_assoc_ie);
#endif
#ifdef CONFIG_P2P
    if (drv->initialized && !drv->hapd
#ifndef ZEPHYR_OS
        && drv_syna_get_event_owner(drv->mhd_int) == drv
#endif
        && sup_adap_cleanup_assoc_ies(drv->mhd_int) != 0)
        SYNA_DRV_LOG(MSG_ERROR,
                     "driver deinit: Association IEs retained for cleanup retry");
    (void)syna_adapt_clear_scan_ies(drv->mhd_int);
    os_free(drv->p2p_action_tx_frame);
    drv->p2p_action_tx_frame = NULL;
#ifndef ZEPHYR_OS
    if (drv->p2p_discovery_enabled) {
        if (drv->remain_on_channel_active)
            (void)mhd_wifi_api_p2p_stop_listen(drv->p2p_device_ifidx);
        drv->remain_on_channel_active = false;
        (void)mhd_wifi_api_unset_event_handler(drv->p2p_device_ifidx);
        if (drv->p2p_device_ifidx != drv->mhd_int &&
            drv_syna_get_event_owner(drv->p2p_device_ifidx) == drv)
            (void)drv_syna_set_event_owner(drv->p2p_device_ifidx,
                                            drv, false);
        (void)mhd_wifi_api_p2p_set_discovery(MHD_FALSE, NULL);
        drv->p2p_discovery_enabled = false;
    }
#endif
#endif
#ifdef CONFIG_AP
    if (drv->ap_started
#if defined(CONFIG_P2P) && !defined(ZEPHYR_OS)
        || drv->go_addr_saved
#endif
        ) {
        int32_t rc = mhd_wifi_api_stop_ap(drv->mhd_int, MHD_TRUE);
        SYNA_DRV_LOG(MSG_INFO, "stop_ap (driver_deinit) rc=%ld", (long)rc);
        drv->ap_started = 0;
    }
#endif
#if defined(CONFIG_AP) && defined(CONFIG_P2P)
    mhd_interface_t ie_interface = drv->mhd_int;
#ifndef ZEPHYR_OS
    if (drv->go_addr_saved)
        ie_interface = drv->go_interface;
#endif
    if (syna_adapt_clear_go_ies(ie_interface) != 0)
        SYNA_DRV_LOG(MSG_ERROR,
                     "driver deinit: GO IEs retained for cleanup before AP reuse");
#ifndef ZEPHYR_OS
    if (drv_syna_restore_go_addr(drv) != 0)
        SYNA_DRV_LOG(MSG_ERROR, "driver deinit: GO interface cleanup incomplete");
#endif
#endif

    drv_syna_pre_deinit(drv);

    if (!drv->initialized) {
        /* Already deinitialized or never fully initialized */
        goto free_drv;
    }

    drv->initialized = 0;

    /* Safe traversal: capture next before freeing current */
        #ifdef dl_list_for_each_safe
        dl_list_for_each_safe(cur, tmp, &drv->scan_result_list, drv_scan_result_t, list) {
            dl_list_del(&cur->list);
            if (cur->ssids.ssid)
                os_free((void*)cur->ssids.ssid);
            os_free(cur);
        }
        #else
        while ((cur = dl_list_first(&drv->scan_result_list, drv_scan_result_t, list)) != NULL) {
            dl_list_del(&cur->list);
            if (cur->ssids.ssid)
                os_free((void*)cur->ssids.ssid);
            os_free(cur);
        }
        #endif
    /* Release deep-copied extended capability buffers if present */
    if (drv->capa.extended_capa)
        os_free((void*)drv->capa.extended_capa);
    if (drv->capa.extended_capa_mask)
        os_free((void*)drv->capa.extended_capa_mask);
free_drv:
    /* Best-effort zero of sensitive association identifiers */
    os_memset(drv->bssid, 0, sizeof(drv->bssid));
    os_memset(drv->prev_bssid, 0, sizeof(drv->prev_bssid));
    os_memset(drv->ssid, 0, sizeof(drv->ssid));
    drv->ssid_len = 0;
    drv->initialized = 0;
    os_free(drv);
}

int drv_syna_scan_req(void *priv, struct wpa_driver_scan_params *params)
{
    //To notify the upper layer that the scan has started
    struct driver_syna_data *drv = priv;

    if (!drv) {
        SYNA_DRV_LOG(MSG_ERROR, "drv_syna_scan_req: NULL drv");
        return -1;
    }
    if (!params) {
        SYNA_DRV_LOG(MSG_ERROR, "drv_syna_scan_req: NULL params");
        return -1;
    }

#if defined(CONFIG_WIFI_NM_WPA_SUPPLICANT_WPS)
    if (drv_syna_update_wps_ie(drv, &drv->wps_probe_ie, params->extra_ies,
                               params->extra_ies_len, VNDR_IE_PRBREQ_FLAG))
        return -1;
#endif
    int32_t ret = (int32_t)syna_adapt_scan(params, drv->mhd_int);
    if (ret != 0) {
        SYNA_DRV_LOG(MSG_ERROR, "drv_syna_scan_req: syna_adapt_scan failed (ret=%d)", (int)ret);
        return -1;
    }

    /* The platform helper is the sole scan-start notifier. A duplicate makes
     * supplicant track a nonexistent external scan and block connect work.
     */
    drv_syna_notify_scan_started(drv);

    SYNA_DRV_LOG(MSG_DEBUG,
                 "drv_syna_scan_req: scan request sent successfully ifname=%s mhd_ifidx=%d",
                 drv->ifname, drv->mhd_int);
    return 0;
}

/* Stop/abort a scheduled scan or request an ongoing scan to be aborted.
 * This sends a SUP_ADAP_CMD_SCAN_ABORT message to the adaptor/MHD task.
 */
int drv_syna_stop_sched_scan(void *priv)
{
    struct driver_syna_data *drv = priv;
    sup_adap_msg_t msg;
    union wpa_event_data event;

    os_memset(&msg, 0, sizeof(sup_adap_msg_t));
    msg.type = SUP_ADAP_CMD_SCAN_ABORT;
    msg.msg = NULL;
    msg.drv_priv = drv;
    msg.ifidx = drv->mhd_int;

    SYNA_DRV_LOG(MSG_DEBUG, "stop_sched_scan -> SUP_ADAP_CMD_SCAN_ABORT");
    if (send_msg_to_sup_adap(&msg) != 0)
        sup_adap_scan_release(drv->mhd_int);

    os_memset(&event, 0, sizeof(event));
    event.scan_info.aborted = 1;
    SYNA_DRV_LOG(MSG_DEBUG, "abort_sched_scan: injecting EVENT_SCAN_RESULTS "
                            "(aborted=1) to unblock wpa_supplicant");
    wpa_supplicant_event(drv->ctx, EVENT_SCAN_RESULTS, &event);

    return 0;
}

/* Stop/abort a scheduled scan or request an ongoing scan to be aborted.
 * This sends a SUP_ADAP_CMD_SCAN_ABORT message to the adaptor/MHD task.
 */
int drv_syna_abort_sched_scan(void *priv, u64 scan_cookie)
{
    struct driver_syna_data *drv = priv;
    union wpa_event_data event;
    sup_adap_msg_t msg;

    (void)scan_cookie;

    /* 1. Tell the firmware to stop scanning */
    os_memset(&msg, 0, sizeof(sup_adap_msg_t));
    msg.type = SUP_ADAP_CMD_SCAN_ABORT;
    msg.msg = NULL;
    msg.drv_priv = drv;
    msg.ifidx = drv->mhd_int;

    SYNA_DRV_LOG(MSG_DEBUG, "abort_sched_scan -> SUP_ADAP_CMD_SCAN_ABORT");
    if (send_msg_to_sup_adap(&msg) != 0)
        sup_adap_scan_release(drv->mhd_int);

    /* 3. Inject EVENT_SCAN_RESULTS with aborted=1
     *    (nl80211: send_scan_event(bss, aborted=1, ...)
     *     which sets info->aborted=1 then calls wpa_supplicant_event)
     */
    os_memset(&event, 0, sizeof(event));
    event.scan_info.aborted = 1;
    SYNA_DRV_LOG(MSG_DEBUG, "abort_sched_scan: injecting EVENT_SCAN_RESULTS "
                            "(aborted=1) to unblock wpa_supplicant");
    wpa_supplicant_event(drv->ctx, EVENT_SCAN_RESULTS, &event);

    return 0;
}

/* Build an array of scan results by consuming entries from the global
 * drv_scan_results_list. Caller (wpa_supplicant) will free the returned
 * structure; driver entries are freed here after their contents are copied.
 */
struct wpa_scan_results *drv_syna_get_scan_results(void *priv)
{
    struct wpa_scan_results *wpa_results;
    struct driver_syna_data *drv = priv;
    drv_scan_result_t *drv_scan_res;
    struct wpa_scan_res **tmp;
    struct wpa_scan_res *r;
    u8 *pos, *ies;
    size_t alloc_size;
    unsigned int total_count = 0;
    drv_scan_result_t *c;

    if (!drv || !sup_adap_scan_is_owner(drv->mhd_int)) {
        SYNA_DRV_LOG(MSG_DEBUG,
                     "get_scan_results: scan results owned by another interface");
        return NULL;
    }

    /* Count total available in global list (where results are actually added) */
    dl_list_for_each(c, &drv_scan_results_list, drv_scan_result_t, list) total_count++;

    tmp = os_zalloc(sizeof(struct wpa_scan_res *) * total_count);
    if (!tmp) {
        sup_adap_scan_release(drv->mhd_int);
        return NULL;
    }

    wpa_results = os_zalloc(sizeof(*wpa_results));
    if (!wpa_results) {
        os_free(tmp);
        sup_adap_scan_release(drv->mhd_int);
        return NULL;
    }
    os_memset(wpa_results, 0, sizeof(*wpa_results));

    wpa_results->num = 0;

    /* First, consume entries from the per-driver list (preferred). This
     * matches the path where driver_syna_events.c enqueues partial results
     * into drv->scan_result_list. If that list is empty, fall back to the
     * global adaptor-populated list drv_scan_results_list which some code
     * paths may use.
     */
    while ((drv_scan_res = dl_list_first(&drv->scan_result_list, drv_scan_result_t, list)) != NULL) {
        /* Remove from driver's list */
        dl_list_del(&drv_scan_res->list);

        if (wpa_results->num >= MAX_SCAN_RESULTS) {
            /* Too many results; drop the rest. Free this entry safely once. */
            if (drv_scan_res->ssids.ssid)
                os_free((void *) drv_scan_res->ssids.ssid);
            os_free(drv_scan_res);
            continue;
        }

        /* Allocate wpa_scan_res with space for IEs (ie_len + beacon_ie_len)
         * Note: beacon_ie_len may be zero in many implementations.
         */
        alloc_size = sizeof(*r) + drv_scan_res->ie_len + drv_scan_res->beacon_ie_len;
        r = os_zalloc(alloc_size);
        if (!r) {
            /* Allocation failure: free remaining driver entry and stop */
            if (drv_scan_res->ssids.ssid)
                os_free((void *) drv_scan_res->ssids.ssid);
            os_free(drv_scan_res);
            break;
        }

        /* Copy basic fields */
        r->flags = drv_scan_res->flags;
        memcpy(r->bssid, drv_scan_res->bssid, ETH_ALEN);
        r->freq = drv_scan_res->freq;
        r->max_cw = drv_scan_res->max_cw;
        r->beacon_int = drv_scan_res->beacon_int;
        r->caps = drv_scan_res->caps;
        r->qual = drv_scan_res->qual;
        r->noise = drv_scan_res->noise;
        r->level = drv_scan_res->level;
        r->tsf = drv_scan_res->tsf;
        r->age = drv_scan_res->age;
        r->est_throughput = drv_scan_res->est_throughput;
        r->snr = drv_scan_res->snr;
        r->parent_tsf = drv_scan_res->parent_tsf;
        memcpy(r->tsf_bssid, drv_scan_res->tsf_bssid, ETH_ALEN);
        r->beacon_newer = drv_scan_res->beacon_newer;
        r->ie_len = drv_scan_res->ie_len;
        r->beacon_ie_len = drv_scan_res->beacon_ie_len;

        /* Copy the IE data that follows drv_scan_result_t */
        pos = (u8 *)(drv_scan_res + 1);
        ies = (u8 *)((char *)r + sizeof(*r));
        if (r->ie_len)
            memcpy(ies, pos, r->ie_len);
        if (r->beacon_ie_len && drv_scan_res->ie_len + r->beacon_ie_len > 0)
            memcpy(ies + r->ie_len, pos + drv_scan_res->ie_len, r->beacon_ie_len);

        tmp[wpa_results->num++] = r;

        /* Free driver-side allocations for this entry */
        if (drv_scan_res->ssids.ssid)
            os_free((void *) drv_scan_res->ssids.ssid);
        os_free(drv_scan_res);
    }

    /* If no entries taken from per-driver list, try the global list. */
    if (wpa_results->num == 0) {
        while ((drv_scan_res = dl_list_first(&drv_scan_results_list, drv_scan_result_t, list)) != NULL) {
            dl_list_del(&drv_scan_res->list);

            if (wpa_results->num >= MAX_SCAN_RESULTS) {
                if (drv_scan_res->ssids.ssid)
                    os_free((void *) drv_scan_res->ssids.ssid);
                os_free(drv_scan_res);
                continue;
            }

            alloc_size = sizeof(*r) + drv_scan_res->ie_len + drv_scan_res->beacon_ie_len;
            r = os_zalloc(alloc_size);
            if (!r) {
                if (drv_scan_res->ssids.ssid)
                    os_free((void *) drv_scan_res->ssids.ssid);
                os_free(drv_scan_res);
                break;
            }

            r->flags = drv_scan_res->flags;
            memcpy(r->bssid, drv_scan_res->bssid, ETH_ALEN);
            r->freq = drv_scan_res->freq;
            r->max_cw = drv_scan_res->max_cw;
            r->beacon_int = drv_scan_res->beacon_int;
            r->caps = drv_scan_res->caps;
            r->qual = drv_scan_res->qual;
            r->noise = drv_scan_res->noise;
            r->level = drv_scan_res->level;
            r->tsf = drv_scan_res->tsf;
            r->age = drv_scan_res->age;
            r->est_throughput = drv_scan_res->est_throughput;
            r->snr = drv_scan_res->snr;
            r->parent_tsf = drv_scan_res->parent_tsf;
            memcpy(r->tsf_bssid, drv_scan_res->tsf_bssid, ETH_ALEN);
            r->beacon_newer = drv_scan_res->beacon_newer;
            r->ie_len = drv_scan_res->ie_len;
            r->beacon_ie_len = drv_scan_res->beacon_ie_len;

            pos = (u8 *)(drv_scan_res + 1);
            ies = (u8 *)((char *)r + sizeof(*r));
            if (r->ie_len)
                memcpy(ies, pos, r->ie_len);
            if (r->beacon_ie_len && drv_scan_res->ie_len + r->beacon_ie_len > 0)
                memcpy(ies + r->ie_len, pos + drv_scan_res->ie_len, r->beacon_ie_len);

            tmp[wpa_results->num++] = r;

            if (drv_scan_res->ssids.ssid)
                os_free((void *) drv_scan_res->ssids.ssid);
            os_free(drv_scan_res);
        }
    }

    wpa_results->res = tmp;
    /* wpa_results->num is size_t; use %zu */
    SYNA_DRV_LOG(MSG_INFO, "get_scan_results returning %zu entries", wpa_results->num);
    sup_adap_scan_release(drv->mhd_int);
    return wpa_results;
}

static u32 wpa_cipher_to_cipher_suite(unsigned int cipher)
{
	switch (cipher) {
	case WPA_CIPHER_CCMP_256:
		return RSN_CIPHER_SUITE_CCMP_256;
	case WPA_CIPHER_GCMP_256:
		return RSN_CIPHER_SUITE_GCMP_256;
	case WPA_CIPHER_CCMP:
		return RSN_CIPHER_SUITE_CCMP;
	case WPA_CIPHER_GCMP:
		return RSN_CIPHER_SUITE_GCMP;
	case WPA_CIPHER_TKIP:
		return RSN_CIPHER_SUITE_TKIP;
	case WPA_CIPHER_WEP104:
		return RSN_CIPHER_SUITE_WEP104;
	case WPA_CIPHER_WEP40:
		return RSN_CIPHER_SUITE_WEP40;
	case WPA_CIPHER_GTK_NOT_USED:
		return RSN_CIPHER_SUITE_NO_GROUP_ADDRESSED;
	}

	return 0;
}

int drv_syna_assoc(void *priv, struct wpa_driver_associate_params *params)
{
    driver_syna_data_t *drv;
    struct wpa_supplicant *wpa_s;
    sup_adap_msg_t msg;


    if (!priv || !params) {
        SYNA_DRV_LOG(MSG_ERROR, "%s invalid args", __func__);
        return -1;
    }
    drv = priv;
    wpa_s = drv->ctx;

    /* Ignore Assoc request from supplicant when operating in AP mode,
     * since AP mode configs are handled in .set_ap driver API
     */
    if (params->mode == IEEE80211_MODE_AP) {
#if defined(CONFIG_AP) && defined(CONFIG_P2P) && !defined(ZEPHYR_OS)
        /* current_ssid is assigned after this callback; use the role
         * supplied by supplicant in the association parameters. */
        if (params->p2p && drv_syna_prepare_go(drv) != 0) {
            SYNA_DRV_LOG(MSG_ERROR, "associate-ap: GO interface preparation failed");
            return -1;
        }
#endif
        if (drv_syna_set_mhd_interface(drv, drv->mhd_int,
                                       "associate-ap") != 0) {
            SYNA_DRV_LOG(MSG_ERROR,
                         "failed to select AP MHD interface; ifname=%s ifidx=%d",
                         drv->ifname, drv->mhd_int);
            return -1;
        }

        params->uapsd = 1;
        SYNA_DRV_LOG(MSG_DEBUG,
                     "associate-ap: enable WMM/U-APSD for RSN capability alignment");

        if (params->freq.freq)
            drv->assoc_freq = params->freq.freq;
        return 0;
    }

#if defined(CONFIG_WIFI_NM_WPA_SUPPLICANT_WPS)
    if (drv_syna_update_wps_ie(drv, &drv->wps_assoc_ie,
                               params->wps != WPS_MODE_NONE ? params->wpa_ie : NULL,
                               params->wps != WPS_MODE_NONE ? params->wpa_ie_len : 0,
                               VNDR_IE_ASSOCREQ_FLAG))
        return -1;
    /* Provisioning has ended once normal credential-based association starts. */
    if (params->wps == WPS_MODE_NONE &&
        drv_syna_update_wps_ie(drv, &drv->wps_probe_ie, NULL, 0,
                               VNDR_IE_PRBREQ_FLAG))
        return -1;
#endif
    if (params->freq.freq) {
        drv->assoc_freq = params->freq.freq;
        SYNA_DRV_LOG(MSG_DEBUG, "assoc freq=%d (freq)", drv->assoc_freq);
    } else if (params->freq_hint) {
        drv->assoc_freq = params->freq_hint;
        SYNA_DRV_LOG(MSG_DEBUG, "assoc freq=%d (freq_hint)", drv->assoc_freq);
    } else {
        drv->assoc_freq = 0;
    SYNA_DRV_LOG(MSG_DEBUG, "assoc freq=%d", drv->assoc_freq);
    }
        
    /* Fill bandwidth from BSS cache when available; do not block association if unavailable.
     * When WPA_DRIVER_FLAGS_BSS_SELECTION is advertised, supplicant leaves params->bssid NULL
     * on initial association and only provides params->bssid_hint (firmware is expected to do
     * the final BSS pick / roaming). Fall back to the hint so we can still derive bandwidth.
     */
    {
        const u8 *target_bssid = params->bssid ? params->bssid : params->bssid_hint;

        drv_syna_prepare_assoc_bandwidth(wpa_s, target_bssid, params);
    }

    if (params->ssid && params->ssid_len) {
        os_memcpy(drv->ssid, params->ssid, params->ssid_len);
        drv->ssid_len = params->ssid_len;
    }
    if (params->pairwise_suite != WPA_CIPHER_NONE) {
        u32 cipher = wpa_cipher_to_cipher_suite(params->pairwise_suite);
        SYNA_DRV_LOG(MSG_DEBUG, "  * pairwise=0x%x", cipher);
    }
    if (params->group_suite != WPA_CIPHER_NONE) {
        u32 cipher = wpa_cipher_to_cipher_suite(params->group_suite);
        SYNA_DRV_LOG(MSG_DEBUG, "  * group=0x%x", cipher);
    }
    SYNA_DRV_LOG(MSG_INFO, "associate ssid=%s len=%zu freq=%d", wpa_ssid_txt(drv->ssid, drv->ssid_len), drv->ssid_len, drv->assoc_freq);

    /* A P2P client on wlan0 joins through its existing STA interface.
     * The P2P discovery interface is not a connected group interface. */
    if (params->p2p) {
        drv->is_p2p_group = 1;
    }

    os_memset(&msg, 0, sizeof(msg));
    msg.type = SUP_ADAP_CMD_ASSOC_REQ;
    msg.drv_priv = drv;
    msg.ifidx = drv->mhd_int;
    msg.msg = os_zalloc(sizeof(struct wpa_driver_associate_params));
    if (msg.msg != NULL) {
        struct wpa_driver_associate_params *assoc = msg.msg;
        os_memcpy(msg.msg, params, sizeof(struct wpa_driver_associate_params));
        /* NULL out heap-pointer fields so cleanup doesn't free caller's buffers */
        assoc->ssid = NULL;
        assoc->psk = NULL;
        assoc->passphrase = NULL;
        assoc->sae_password = NULL;
        assoc->wpa_ie = NULL;

        if (params->ssid && params->ssid_len) {
            assoc->ssid = os_zalloc(params->ssid_len);
            if (!assoc->ssid)
                goto assoc_alloc_fail;
            os_memcpy((void *)assoc->ssid, params->ssid, params->ssid_len);
            assoc->ssid_len = params->ssid_len;
        } else {
            assoc->ssid = NULL;
            assoc->ssid_len = 0;
        }
        assoc->group_suite = params->group_suite;
        assoc->pairwise_suite = params->pairwise_suite;
        if (params->psk) {
            assoc->psk = os_zalloc(PMK_LEN);
            if (!assoc->psk)
                goto assoc_alloc_fail;
            os_memcpy((void *)assoc->psk, params->psk, PMK_LEN);
        }
        if (params->passphrase) {
            assoc->passphrase = os_strdup(params->passphrase);
            if (!assoc->passphrase)
                goto assoc_alloc_fail;
        }
        if (params->sae_password) {
            assoc->sae_password = os_strdup(params->sae_password);
            if (!assoc->sae_password)
                goto assoc_alloc_fail;
            assoc->sae_pwe = params->sae_pwe;
        }
        if (params->wpa_ie_len) {
            if (!params->wpa_ie || params->wpa_ie_len > UINT8_MAX)
                goto assoc_alloc_fail;
            assoc->wpa_ie = os_memdup(params->wpa_ie, params->wpa_ie_len);
            if (!assoc->wpa_ie)
                goto assoc_alloc_fail;
        }
        SYNA_DRV_LOG(MSG_DEBUG, "assoc request dispatched to adaptor");
    #ifdef ZEPHYR_OS
        /* Synchronous processing consumes the message and nested buffers,
         * even when processing returns an error.
         */
        return send_msg_to_sup_adap(&msg);
    #else
        /* On queue failure, ownership stays here for local cleanup. */
        if (send_msg_to_sup_adap(&msg) != 0)
            goto assoc_alloc_fail;
    #endif
    }
    else {
        SYNA_DRV_LOG(MSG_ERROR, "%s alloc failed for assoc msg", __func__);
        return -1;
    }

    return 0;

assoc_alloc_fail:
    {
        struct wpa_driver_associate_params *a = msg.msg;
        os_free((void *)a->wpa_ie);
        if (a->sae_password) os_free((void *)a->sae_password);
        if (a->passphrase) os_free((void *)a->passphrase);
        if (a->psk) os_free((void *)a->psk);
        if (a->ssid) os_free((void *)a->ssid);
    }
    os_free(msg.msg);
    SYNA_DRV_LOG(MSG_ERROR, "%s failed to prepare/send assoc params", __func__);
    return -1;
}

static void drv_syna_log_key_flags(enum key_flag key_flag)
{
    SYNA_DRV_LOG(MSG_DEBUG,
                 "set_key flag bits: MOD=%d DEF=%d RX=%d TX=%d GRP=%d PAIR=%d PMK=%d",
                 !!(key_flag & KEY_FLAG_MODIFY),
                 !!(key_flag & KEY_FLAG_DEFAULT),
                 !!(key_flag & KEY_FLAG_RX),
                 !!(key_flag & KEY_FLAG_TX),
                 !!(key_flag & KEY_FLAG_GROUP),
                 !!(key_flag & KEY_FLAG_PAIRWISE),
                 !!(key_flag & KEY_FLAG_PMK));
}

int drv_syna_set_key(void *priv, struct wpa_driver_set_key_params *params)
{
    driver_syna_data_t *drv = priv;
    sup_adap_msg_t msg;
    mhd_wifi_key_params_t *kparams;
    u8 *extra;
    if (!drv || !params)
        return -1;
    int deleting = (params->alg == WPA_ALG_NONE);

    if (!deleting && (params->seq_len > UINT8_MAX ||
                     (params->seq_len && !params->seq))) {
        SYNA_DRV_LOG(MSG_ERROR, "set_key invalid sequence");
        return -1;
    }

    int is_pairwise = 0;
    const u8 *addr = params->addr;
    if (addr && !is_broadcast_ether_addr(addr))
        is_pairwise = 1;

    if (!deleting) {
        if (check_key_flag(params->key_flag)) {
            SYNA_DRV_LOG(MSG_ERROR, "set_key invalid key_flag");
            return -1;
        }
        if (!is_pairwise) {
            if ((params->key_flag & KEY_FLAG_PAIRWISE) ||
                !(params->key_flag & KEY_FLAG_GROUP)) {
                SYNA_DRV_LOG(MSG_ERROR, "set_key invalid key_flag combination for group key");
                return -1;
            }
        } else if (!(params->key_flag & KEY_FLAG_PAIRWISE)) {
            SYNA_DRV_LOG(MSG_ERROR, "set_key pairwise addr but missing KEY_FLAG_PAIRWISE");
            return -1;
        }
    }

    SYNA_DRV_LOG(MSG_DEBUG,
        "set_key %s ifname=%s alg=%d pairwise=%d idx=%d tx=%d seq_len=%u key_len=%u flags=0x%x",
        deleting ? "delete" : "install",
        params->ifname ? params->ifname : "(null)", params->alg,
        is_pairwise, params->key_idx, params->set_tx, (unsigned)params->seq_len,
        (unsigned)params->key_len, params->key_flag);
    drv_syna_log_key_flags(params->key_flag);
    if (drv_syna_validate_key_install(deleting, is_pairwise, params) != 0)
        return -1;

    os_memset(&msg, 0, sizeof(msg));
    msg.type = SUP_ADAP_CMD_NEW_KEY;
    msg.drv_priv = drv;
    msg.ifidx = drv->mhd_int;
    msg.msg = os_zalloc(sizeof(mhd_wifi_key_params_t) + sizeof(mhd_mac_t) +
                       (deleting ? 0 : params->seq_len));
    if (!msg.msg) {
        SYNA_DRV_LOG(MSG_ERROR, "%s alloc failed", __func__);
        return -1;
    }
    kparams = msg.msg;
    extra = (u8 *)(kparams + 1);
    if (!deleting) {
        kparams->key = os_zalloc(params->key_len);
        if (!kparams->key) {
            SYNA_DRV_LOG(MSG_ERROR, "%s key alloc failed", __func__);
            os_free(msg.msg);
            return -1;
        }
        kparams->wpa_alg = params->alg;
        os_memcpy((void *)kparams->key, params->key, params->key_len);
        kparams->key_len = (uint16_t) params->key_len;
    } else {
        kparams->wpa_alg = WPA_ALG_NONE;
        kparams->key = NULL;
        kparams->key_len = 0; /* deletion */
    }
    kparams->key_index = (uint8_t) params->key_idx;
    kparams->set_tx = (uint8_t) params->set_tx;
    kparams->is_pairwise = (uint8_t) is_pairwise;
    if (is_pairwise && addr) {
        os_memcpy(extra, addr, ETH_ALEN);
        kparams->peer_mac = (const mhd_mac_t *)extra;
        extra += sizeof(mhd_mac_t);
    }
    if (!deleting && params->seq && params->seq_len) {
        os_memcpy(extra, params->seq, params->seq_len);
        kparams->seq = extra;
        kparams->seq_len = (uint8_t) params->seq_len;
    }
    kparams->interface = drv->mhd_int;
    kparams->link_id  = params->link_id;

    if (send_msg_to_sup_adap(&msg) != 0) {
        SYNA_DRV_LOG(MSG_ERROR, "%s failed to enqueue set_key msg", __func__);
        os_free((void *)kparams->key); /* safe even when key==NULL (delete case) */
        os_free(msg.msg);
        return -1;
    }

    return 0;
}

int drv_syna_deauth(void *priv, const u8 *addr, u16 reason_code)
{
    driver_syna_data_t *drv = (driver_syna_data_t *) priv;
    sup_adap_msg_t msg;

    if (!drv) {
        SYNA_DRV_LOG(MSG_ERROR, "deauth invalid args");
        return -1;
    }

    SYNA_DRV_LOG(MSG_INFO, "deauth reason=%u iface=%d", reason_code, drv->mhd_int);

    /* Send disconnect request to adaptor task which will call mhd_wifi_api_disconnect */
    os_memset(&msg, 0, sizeof(msg));
    msg.type = SUP_ADAP_CMD_DEAUTHENTICATE;
    msg.drv_priv = drv;
    msg.ifidx = drv->mhd_int;
    msg.msg = os_zalloc(sizeof(mhd_interface_t));
    if (msg.msg != NULL) {
        mhd_interface_t *iface = msg.msg;
        *iface = drv->mhd_int;

        SYNA_DRV_LOG(MSG_DEBUG, "deauth request dispatched to adaptor");
        send_msg_to_sup_adap(&msg);
    } else {
        SYNA_DRV_LOG(MSG_ERROR, "deauth alloc failed for disconnect msg");
        return -1;
    }

    /* Since it is locally generated disconnect, supplicant has already
     * generated DEAUTH event.
     */
    drv->ignore_next_local_deauth = 1;

    return 0;
}

int drv_syna_get_ssid (void *priv, u8 *ssid)
{
    struct driver_syna_data *drv = priv;
    mhd_interface_t iface = drv ? drv->mhd_int : MHD_STA_INTERFACE;
    mhd_ssid_t ssid_struct;
    mhd_result_t rc;

    if (!drv || !ssid)
        return -1;

    /* TODO: Currently this is a WAR */
    if (drv->ssid_len) {
        os_memcpy(ssid, drv->ssid, drv->ssid_len);
        return drv->ssid_len;
    }

    os_memset(&ssid_struct, 0, sizeof(ssid_struct));
    rc = mhd_wifi_api_get_ssid(iface, &ssid_struct);
    if (rc == MHD_SUCCESS) {
        /* Cache latest SSID in driver state */
        if (ssid_struct.length > 0) {
            os_memcpy(drv->ssid, ssid_struct.value, ssid_struct.length);
            os_memcpy(ssid, ssid_struct.value, ssid_struct.length);
        }
        drv->ssid_len = ssid_struct.length;
    SYNA_DRV_LOG(MSG_DEBUG, "get_ssid -> len=%d", (int)ssid_struct.length);
    return ssid_struct.length; /* length per wpa_supplicant contract */
    }

    if (rc == MHD_NOTASSOCIATED) { /* Not associated */
        drv->ssid_len = 0;
        /* Optional: zero out caller buffer to be explicit */
        os_memset(ssid, 0, 32); /* supplicant alloc is 32 bytes */
    SYNA_DRV_LOG(MSG_DEBUG, "get_ssid not-associated -> len=0");
    return 0; /* zero length indicates no association */
    }

    /* Underlying failure */
    SYNA_DRV_LOG(MSG_ERROR, "get_ssid underlying error rc=%d", (int)rc);
    return -1;
}

int drv_syna_get_capa(void *priv, struct wpa_driver_capa *capa)
{
    driver_syna_data_t *drv = priv;
    if (!drv)
        return -1;
    if (!drv->has_capability) {
        /* Lazy fetch if not already populated */
        if (driver_syna_capa(drv) != 0)
            return -1;
    }
    os_memcpy(capa, &drv->capa, sizeof(*capa));
    SYNA_DRV_LOG(MSG_DEBUG, "get_capa copy out success");
    return 0;
}

int drv_syna_get_bssid(void *priv, u8 *bssid)
{
    struct driver_syna_data *drv = priv;
    mhd_mac_t mac;
    mhd_result_t rc;
    mhd_interface_t iface = drv ? drv->mhd_int : MHD_STA_INTERFACE;
    uint8_t zero_addr[ETH_ALEN];

    if (!drv || !bssid)
        return -1;

    /* In fake AP mode always present zero BSSID so supplicant doesn't emit CONNECTED as STA */
    if (drv_syna_uses_ap_interface(drv)) {
        os_memset(bssid, 0, ETH_ALEN);
        return 0;
    }

    os_memset(zero_addr, 0, ETH_ALEN);
    if (os_memcmp(zero_addr, drv->bssid, ETH_ALEN)) {
        os_memcpy(bssid, drv->bssid, ETH_ALEN);
        return 0;
    }

    rc = mhd_wifi_api_get_bssid(iface, &mac);
    SYNA_DRV_LOG(MSG_DEBUG, "get_bssid iface=%d rc=%d prev_assoc=%d", iface, (int)rc, drv?drv->associated: -1);
    if (rc == MHD_SUCCESS) {
        os_memcpy(drv->bssid, mac.octet, ETH_ALEN);
        os_memcpy(bssid, mac.octet, ETH_ALEN);
        drv->associated = 1;
        SYNA_DRV_LOG(MSG_DEBUG, "get_bssid -> %02x:%02x:%02x:%02x:%02x:%02x",
                     bssid[0],bssid[1],bssid[2],bssid[3],bssid[4],bssid[5]);
        return 0;
    }
    if (rc == MHD_NOTASSOCIATED) {
        os_memset(drv->bssid, 0, ETH_ALEN);
        os_memset(bssid, 0, ETH_ALEN);
        drv->associated = 0;
        SYNA_DRV_LOG(MSG_DEBUG, "get_bssid not-associated -> zero MAC");
        return 0;
    }
    os_memset(bssid, 0, ETH_ALEN);
    SYNA_DRV_LOG(MSG_DEBUG, "get_bssid error rc=%d -> zero MAC", (int)rc);
    return -1;
}

const char * drv_syna_get_ifname(void *priv)
{
    struct driver_syna_data *drv = priv;
    if (!drv || drv->ifname[0] == '\0') {
        SYNA_DRV_LOG(MSG_ERROR, "get_ifname without an assigned interface");
        return NULL;
    }
    SYNA_DRV_LOG(MSG_DEBUG, "get_ifname -> %s", drv->ifname);
    return drv->ifname;
}
const u8 *drv_syna_get_mac_addr(void *priv)
{
    driver_syna_data_t *drv = priv;

    if (!drv || !drv->own_addr_valid)
        return NULL;

    return drv->own_addr;
}

/**
 * send_mlme - Send management frame from MLME
 * Generic MLME TX path (management frame injection)
 */
int drv_syna_send_mlme(void *priv, const u8 *data, size_t data_len,
                              int noack, unsigned int freq, const u16 *csa_offs,
                              size_t csa_offs_len, int no_encrypt,
                              unsigned int wait, int link_id)
{
    (void)csa_offs; (void)csa_offs_len; (void)wait; (void)link_id; /* not mapped presently */
    driver_syna_data_t *drv;
    struct ieee80211_mgmt *mgmt;
    u16 fc;
    uint16_t flags = 0;
    uint8_t channel = 0;
    mhd_result_t rc;

    if (!priv || !data ||
        data_len < offsetof(struct ieee80211_mgmt, u.probe_resp)) {
        SYNA_DRV_LOG(MSG_ERROR, "send_mlme invalid args");
        return -1;
    }
    drv = priv;
    mgmt = (struct ieee80211_mgmt *) data;

    fc = le_to_host16(mgmt->frame_control);
    SYNA_DRV_LOG(MSG_DEBUG, "drv_syna_send_mlme: send_mlme - da=" MACSTR
        " noack=%d freq=%u no_encrypt=%d fc=0x%x (%s) iface=%d",
        MAC2STR(mgmt->da), noack, freq, no_encrypt, fc, fc2str(fc), drv->mhd_int);

    if (noack)
        flags |= MHD_WIFI_AP_MLME_FLAG_NOACK;

    SYNA_DRV_LOG(MSG_DEBUG, "drv_syna_send_mlme: CMD_FRAME freq=%u noack=%d",
        freq, noack);

    if (WLAN_FC_GET_TYPE(fc) == WLAN_FC_TYPE_MGMT) {
        if (WLAN_FC_GET_STYPE(fc) == WLAN_FC_STYPE_AUTH) {
            mhd_wifi_mlme_tx_params_t tx = {0};
            tx.frame = data;
            if (data_len > UINT16_MAX)
                return -1;
            tx.frame_len = (uint16_t)data_len;
            tx.channel = channel;
            tx.dwell_tu = 0;
            tx.flags = flags;
            tx.interface = drv->mhd_int;
            rc = mhd_wifi_api_send_auth(&tx);
            if (rc != 0) {
                SYNA_DRV_LOG(MSG_ERROR, "send_mlme hw rc=%d len=%u", (int)rc, (unsigned)data_len);
                return -1; /* propagate failure */
            }
            SYNA_DRV_LOG(MSG_DEBUG, "send_mlme len=%u flags=0x%x", (unsigned)data_len, flags);
        } else {
            SYNA_DRV_LOG(MSG_ERROR, "send_mlme: unsupported management frame subtype");
            return -1;
        }
    } else {
        SYNA_DRV_LOG(MSG_ERROR, "Driver only allows MGMT packet type");
        return -1;
    }

    return 0;
}

#if defined(CONFIG_P2P) && !defined(ZEPHYR_OS)
static int drv_syna_remain_on_channel(void *priv, unsigned int freq,
                                      unsigned int duration)
{
    driver_syna_data_t *drv = priv;
    drv_syna_msg_t msg = { .type = DRV_SYNA_EVENT_REMAIN_ON_CHANNEL_STARTED };
    mhd_result_t rc;

    if (!drv || !drv->p2p_discovery_enabled || drv->remain_on_channel_active ||
        !duration || duration > 65535U)
        return -1;

    rc = mhd_wifi_api_p2p_listen(drv->p2p_device_ifidx, freq, duration);
    if (rc != MHD_SUCCESS) {
        SYNA_DRV_LOG(MSG_ERROR, "P2P Listen request failed freq=%u duration=%u rc=%ld",
                     freq, duration, (long)rc);
        return -1;
    }

    drv->remain_on_channel_freq = freq;
    drv->remain_on_channel_duration = duration;
    drv->remain_on_channel_active = true;
    drv->remain_on_channel_started = false;
    drv->remain_on_channel_expiry_pending = false;
    msg.ifidx = drv->mhd_int;
    if (sup_adap_send_supp_msg(&msg) != 0) {
        (void)mhd_wifi_api_p2p_stop_listen(drv->p2p_device_ifidx);
        drv->remain_on_channel_active = false;
        return -1;
    }

    SYNA_DRV_LOG(MSG_DEBUG, "P2P Listen accepted freq=%u duration=%u",
                 freq, duration);
    return 0;
}

/* MHD does not support an additional receive address during remain-on-channel operation. */
static int drv_syna_remain_on_channel_filter(void *priv, unsigned int freq,
                                            unsigned int duration,
                                            const u8 *filter_addr)
{
    if (filter_addr)
        return -1;

    return drv_syna_remain_on_channel(priv, freq, duration);
}

static int drv_syna_cancel_remain_on_channel(void *priv)
{
    driver_syna_data_t *drv = priv;
    drv_syna_msg_t msg = { .type = DRV_SYNA_EVENT_REMAIN_ON_CHANNEL_EXPIRED };
    mhd_result_t rc;

    if (!drv)
        return -1;
    if (!drv->remain_on_channel_active)
        return 0;

    rc = mhd_wifi_api_p2p_stop_listen(drv->p2p_device_ifidx);
    if (rc != MHD_SUCCESS) {
        SYNA_DRV_LOG(MSG_ERROR, "P2P Listen cancel failed rc=%ld", (long)rc);
        return -1;
    }
    msg.ifidx = drv->mhd_int;
    return sup_adap_send_supp_msg(&msg);
}

static int drv_syna_probe_req_report(void *priv, int report)
{
    static const uint32_t listen_events[] = {
        WLC_E_P2P_DISC_LISTEN_COMPLETE, WLC_E_P2P_PROBREQ_MSG,
        WLC_E_ACTION_FRAME_RX, WLC_E_ACTION_FRAME_COMPLETE
    };
    static const uint32_t completion_event[] = {
        WLC_E_P2P_DISC_LISTEN_COMPLETE,
        WLC_E_ACTION_FRAME_RX, WLC_E_ACTION_FRAME_COMPLETE
    };
    driver_syna_data_t *drv = priv;
    mhd_wifi_event_handler_params_t params;
    mhd_ifidx_t p2p_ifidx;
    bool enabled_now = false;
    bool owner_added = false;
    driver_syna_data_t *owner;
    mhd_result_t rc;

    mhd_iftype_t type;

    if (!drv)
        return -1;

    type = mhd_interface_get_type(drv->mhd_int);
    if (type != MHD_IFTYPE_STATION && type != MHD_IFTYPE_P2P_DEVICE) {
        SYNA_DRV_LOG(MSG_ERROR,
                     "P2P discovery unsupported ifidx=%d type=%d",
                     drv->mhd_int, type);
        return -1;
    }

    if (report && !drv->p2p_discovery_enabled) {
        rc = mhd_wifi_api_p2p_set_discovery(MHD_TRUE, &p2p_ifidx);
        if (rc != MHD_SUCCESS) {
            SYNA_DRV_LOG(MSG_ERROR, "P2P discovery enable failed rc=%ld", (long)rc);
            return -1;
        }
        drv->p2p_device_ifidx = p2p_ifidx;
        drv->p2p_discovery_enabled = true;
        enabled_now = true;
        SYNA_DRV_LOG(MSG_INFO, "P2P discovery device ifidx=%ld", (long)p2p_ifidx);
    }

    if (!drv->p2p_discovery_enabled)
        return 0;

    if (!drv_syna_valid_mhd_interface(drv->p2p_device_ifidx)) {
        SYNA_DRV_LOG(MSG_ERROR, "P2P discovery returned invalid ifidx=%ld",
                     (long)drv->p2p_device_ifidx);
        if (enabled_now) {
            (void)mhd_wifi_api_p2p_set_discovery(MHD_FALSE, NULL);
            drv->p2p_discovery_enabled = false;
        }
        return -1;
    }
    owner = drv_syna_get_event_owner(drv->p2p_device_ifidx);
    if (owner && owner != drv) {
        SYNA_DRV_LOG(MSG_ERROR,
                     "P2P discovery ifidx=%ld already owned by %s",
                     (long)drv->p2p_device_ifidx, owner->ifname);
        /* Do not disable discovery belonging to the existing owner. */
        if (enabled_now)
            drv->p2p_discovery_enabled = false;
        return -1;
    }
    if (!owner) {
        /* Discovery is another route to this instance, not a new instance. */
        if (drv_syna_set_event_owner(drv->p2p_device_ifidx, drv, true) != 0) {
            if (enabled_now)
                drv->p2p_discovery_enabled = false;
            return -1;
        }
        owner_added = true;
    }

    os_memset(&params, 0, sizeof(params));
    params.interface = drv->p2p_device_ifidx;
    params.event_list = report ? listen_events : completion_event;
    params.event_count = report ? ARRAY_SIZE(listen_events) :
                                  ARRAY_SIZE(completion_event);
    params.event_cb = mhd_wifi_common_events_handler;
    params.user_ctx = sup_adap_transport_state();
    rc = mhd_wifi_api_set_event_handler(&params);
    if (rc != MHD_SUCCESS) {
        SYNA_DRV_LOG(MSG_ERROR, "P2P Probe Request reporting failed rc=%ld",
                     (long)rc);
        if (owner_added)
            (void)drv_syna_set_event_owner(drv->p2p_device_ifidx,
                                            drv, false);
        if (enabled_now) {
            (void)mhd_wifi_api_p2p_set_discovery(MHD_FALSE, NULL);
            drv->p2p_discovery_enabled = false;
        }
        return -1;
    }

    drv->p2p_probe_req_reporting = report != 0;
    SYNA_DRV_LOG(MSG_INFO, "P2P Probe Request reporting %s (ifidx=%ld)",
                 report ? "enabled" : "disabled", (long)drv->p2p_device_ifidx);
    return 0;
}
#endif

/**
 * Called by the framework - Indicate the status of external
 * authentication processing to the host driver.
 */
int drv_syna_sta_external_auth(void *priv, struct external_auth *params)
{
    driver_syna_data_t *drv = priv;
    mhd_result_t rc = MHD_SUCCESS;

    if (!drv || !params) {
        SYNA_DRV_LOG(MSG_ERROR, "invalid args");
        return -1;
    }
    /* Do not send the status to drivers which do not support AP SME or use wpa_supplicant/hostapd SME. */
    if (drv_syna_uses_ap_interface(drv)) {
        return 0;
    }

    SYNA_DRV_LOG(MSG_DEBUG, "drv_syna_sta_external_auth: External auth status: %u", params->status);
    /* Issue disassoc on Auth failure */
    if (params->status) {
        /* Auth response status is not OK - nothing to send to driver */
        return 0;
    }

    rc = mhd_wifi_api_assoc_mgr_cmd(WL_ASSOC_MGR_CMD_PAUSE_ON_EVT,
        WL_ASSOC_MGR_PARAMS_EVENT_NONE);
    if (rc) {
        SYNA_DRV_LOG(MSG_ERROR, "External Auth status update failed: ret=%d", (int)rc);
    }

    return rc;
}

#ifndef ZEPHYR_OS
static int drv_syna_send_action(void *priv, unsigned int freq,
                                unsigned int wait, const u8 *dst,
                                const u8 *src, const u8 *bssid,
                                const u8 *data, size_t data_len,
                                int no_cck, int link_id)
{
    driver_syna_data_t *drv = priv;
    mhd_mac_t da;
    mhd_result_t rc;
#ifdef CONFIG_P2P
    u8 *frame;
#endif

    (void)no_cck;
    (void)link_id;

    // data_len > 0xFFFF: guard against silent truncation when casting
    if (!drv || !dst || !src || !bssid || !data || data_len == 0 || data_len > 0xFFFF) {
        SYNA_DRV_LOG(MSG_ERROR, "send_action invalid args");
        return -1;
    }

    os_memcpy(da.octet, dst, ETH_ALEN);

#ifdef CONFIG_P2P
    if (drv->p2p_action_tx_frame)
        return -1; /* One outstanding Action frame per supplicant interface. */
    frame = os_zalloc(IEEE80211_HDRLEN + data_len);
    if (!frame)
        return -1;
    WPA_PUT_LE16(frame, 0x00d0); /* Management / Action frame. */
    os_memcpy(frame + 4, dst, ETH_ALEN);
    os_memcpy(frame + 10, src, ETH_ALEN);
    os_memcpy(frame + 16, bssid, ETH_ALEN);
    os_memcpy(frame + IEEE80211_HDRLEN, data, data_len);
    drv->p2p_action_tx_frame = frame;
    drv->p2p_action_tx_frame_len = IEEE80211_HDRLEN + data_len;
#endif

    wpa_printf(MSG_DEBUG, "DRV_SYNA: send_action dst=" MACSTR
               " src=" MACSTR " bssid=" MACSTR
               " freq=%u wait=%u iface=%d len=%u",
               MAC2STR(dst), MAC2STR(src), MAC2STR(bssid),
               freq, wait, drv->mhd_int, (unsigned)data_len);
    wpa_hexdump(MSG_DEBUG, "DRV_SYNA: send_action frame body", data, data_len);

#ifdef CONFIG_P2P
    rc = mhd_wifi_api_send_action_frame_on_channel(drv->mhd_int, &da, data,
                                                   (uint16_t)data_len, 0, freq);
#else
    rc = mhd_wifi_api_send_action_frame(drv->mhd_int, &da, data,
                                        (uint16_t)data_len, 0);
#endif
    if (rc != (mhd_result_t) MHD_ACTION_FRAME_STATUS_OK) {
#ifdef CONFIG_P2P
        os_free(drv->p2p_action_tx_frame);
        drv->p2p_action_tx_frame = NULL;
        drv->p2p_action_tx_frame_len = 0;
#endif
        SYNA_DRV_LOG(MSG_ERROR, "send_action failed rc=%d len=%u",
                     (int)rc, (unsigned)data_len);
        return -1;
    }

    wpa_printf(MSG_DEBUG, "DRV_SYNA: send_action OK rc=%d", (int)rc);
    SYNA_DRV_LOG(MSG_DEBUG, "send_action dst=" MACSTR " len=%u iface=%d",
                 MAC2STR(dst), (unsigned)data_len, drv->mhd_int);
    return 0;
}

static int drv_syna_add_pmkid(void *priv, struct wpa_pmkid_params *params)
{
    driver_syna_data_t *drv = priv;
    mhd_result_t rc = MHD_SUCCESS;

    if (!drv) {
        SYNA_DRV_LOG(MSG_ERROR, "invalid args");
        return -1;
    }

    if (params->bssid)
        SYNA_DRV_LOG(MSG_DEBUG, "drv_syna_sta_add_pmkid: Add PMKID for " MACSTR,
                MAC2STR(params->bssid));
    else if (params->fils_cache_id && params->ssid_len) {
        SYNA_DRV_LOG(MSG_DEBUG,
                "drv_syna_sta_add_pmkid: Add PMKSA for cache id %02x%02x SSID %s",
                params->fils_cache_id[0], params->fils_cache_id[1],
                wpa_ssid_txt(params->ssid, params->ssid_len));
    }
    mhd_wifi_pmksa_t pmksa = {0};
    pmksa.bssid = params->bssid;
    pmksa.pmkid = params->pmkid;
    pmksa.pmk = params->pmk;
    pmksa.pmk_len = params->pmk_len;
    pmksa.ssid_len = params->ssid_len;
    pmksa.ssid = params->ssid;
    pmksa.cache_id = params->fils_cache_id;
    pmksa.pmk_lifetime = params->pmk_lifetime;
    pmksa.pmk_reauth_threshold = params->pmk_reauth_threshold;
    rc = mhd_wifi_api_update_pmksa(&pmksa, TRUE);
    if (rc) {
        SYNA_DRV_LOG(MSG_ERROR, "Add pmksa failed: ret=%d", (int)rc);
    }

    return rc;
}

static int drv_syna_remove_pmkid(void *priv, struct wpa_pmkid_params *params)
{
    driver_syna_data_t *drv = priv;
    mhd_result_t rc = MHD_SUCCESS;

    if (!drv) {
        SYNA_DRV_LOG(MSG_ERROR, "invalid args");
        return -1;
    }

    if (params->bssid)
        SYNA_DRV_LOG(MSG_DEBUG, "drv_syna_remove_pmkid: Delete PMKID for " MACSTR,
               MAC2STR(params->bssid));
    else if (params->fils_cache_id && params->ssid_len) {
        SYNA_DRV_LOG(MSG_DEBUG,
                "drv_syna_remove_pmkid: Delete PMKSA for cache id %02x%02x SSID %s",
                params->fils_cache_id[0], params->fils_cache_id[1],
                wpa_ssid_txt(params->ssid, params->ssid_len));
    }
    mhd_wifi_pmksa_t pmksa = {0};
    pmksa.bssid = params->bssid;
    pmksa.pmkid = params->pmkid;
    pmksa.pmk = params->pmk;
    pmksa.pmk_len = params->pmk_len;
    pmksa.ssid_len = params->ssid_len;
    pmksa.ssid = params->ssid;
    pmksa.cache_id = params->fils_cache_id;
    pmksa.pmk_lifetime = params->pmk_lifetime;
    pmksa.pmk_reauth_threshold = params->pmk_reauth_threshold;
    rc = mhd_wifi_api_update_pmksa(&pmksa, FALSE);
    if (rc) {
        SYNA_DRV_LOG(MSG_ERROR, "Delete pmksa failed: ret=%d", (int)rc);
    }

    return rc;
}

static int drv_syna_flush_pmkid(void *priv)
{
    driver_syna_data_t *drv = priv;
    mhd_result_t rc = MHD_SUCCESS;

    if (!drv) {
        SYNA_DRV_LOG(MSG_ERROR, "invalid args");
        return -1;
    }
    SYNA_DRV_LOG(MSG_DEBUG, "drv_syna_flush_pmkid: Flush PMKIDs");

    rc = mhd_wifi_api_update_pmksa(NULL, FALSE);
    if (rc) {
        SYNA_DRV_LOG(MSG_ERROR, "Flush pmksa failed: ret=%d", (int)rc);
    }

    return rc;
}
#endif

#ifdef CONFIG_AP
/* Minimal translation of AP params -> firmware start API. */
int drv_syna_set_ap(void *priv, struct wpa_driver_ap_params *params)
{
    driver_syna_data_t *drv = priv;
    bool go_sync = false;
#if defined(CONFIG_P2P) && !defined(ZEPHYR_OS)
    go_sync = drv && drv_syna_is_go(drv);
#endif
    if (!drv || !params) {
        SYNA_DRV_LOG(MSG_ERROR, "set_ap invalid args");
        return -1;
    }
#ifdef ZEPHYR_OS
    if (!params->freq)
        return -1;
#endif
    if (drv_syna_set_mhd_interface(drv, drv->mhd_int, "set_ap") != 0) {
        SYNA_DRV_LOG(MSG_ERROR,
                     "failed to select AP MHD interface for ifname=%s ifidx=%d",
                     drv->ifname, drv->mhd_int);
        return -1;
    }

#ifdef CONFIG_P2P
    /* Retry old firmware IE cleanup before starting any new AP/GO. */
    if (!drv->ap_started && syna_adapt_clear_go_ies(drv->mhd_int) != 0) {
        SYNA_DRV_LOG(MSG_ERROR,
                     "set_ap blocked: previous GO IE removal is incomplete");
        return -1;
    }
#endif

    /* Log basic parameters */
    const u8 *ssid = params->ssid;
    size_t ssid_len = params->ssid_len;
    SYNA_DRV_LOG(MSG_INFO, "set_ap entry ssid=%s len=%u privacy=%d beacon_int=%d hw_start=%s",
                 ssid_len ? wpa_ssid_txt(ssid, ssid_len) : "(none)", (unsigned)ssid_len,
                 params->privacy, params->beacon_int, drv->ap_started?"already":"pending");

    if (params->pairwise_ciphers != WPA_CIPHER_NONE) {
        u32 cipher = wpa_cipher_to_cipher_suite(params->pairwise_ciphers);
        SYNA_DRV_LOG(MSG_DEBUG, "  * pairwise=0x%x", cipher);
    }
    if (params->group_cipher != WPA_CIPHER_NONE) {
        u32 cipher = wpa_cipher_to_cipher_suite(params->group_cipher);
        SYNA_DRV_LOG(MSG_DEBUG, "  * group=0x%x", cipher);
    }

    /* If already started, treat as reconfiguration: stop then start fresh */
    if (drv->ap_started && !go_sync) {
        int32_t rc_stop = mhd_wifi_api_stop_ap(drv->mhd_int, MHD_TRUE);
        SYNA_DRV_LOG(MSG_INFO, "set_ap reconfig: stop_ap rc=%ld", (long)rc_stop);
        if (rc_stop != MHD_SUCCESS)
            return -1;
        drv->ap_started = 0;
    }

    /* Package AP params in sup_adap_msg_t and post to adaptor task */
    sup_adap_msg_t msg;
    os_memset(&msg, 0, sizeof(msg));
    msg.type = SUP_ADAP_CMD_SET_AP;
    msg.cb_ctx = drv->ctx;
    msg.drv_priv = drv;
    msg.ifidx = drv->mhd_int;
    msg.ap_sync = go_sync;
    msg.msg = os_zalloc(sizeof(struct wpa_driver_ap_params));
    struct hostapd_freq_params *freq_param = params->freq ?
        os_memdup(params->freq, sizeof(*params->freq)) : NULL;
    if (msg.msg != NULL && (!params->freq || freq_param != NULL)) {
        os_memcpy(msg.msg, params, sizeof(struct wpa_driver_ap_params));
        /* Deep copy frequency struct to avoid dangling pointer */
        ((struct wpa_driver_ap_params *)msg.msg)->freq = freq_param;
#ifdef CONFIG_P2P
        /* set_ap is queued; hostap frees these IE buffers on return. */
        struct wpa_driver_ap_params *queued = msg.msg;
        queued->beacon_ies = params->beacon_ies ?
            wpabuf_dup(params->beacon_ies) : NULL;
        queued->proberesp_ies = params->proberesp_ies ?
            wpabuf_dup(params->proberesp_ies) : NULL;
        if ((params->beacon_ies && !queued->beacon_ies) ||
            (params->proberesp_ies && !queued->proberesp_ies)) {
            SYNA_DRV_LOG(MSG_ERROR, "set_ap IE copy failed");
            wpabuf_free((struct wpabuf *)queued->beacon_ies);
            wpabuf_free((struct wpabuf *)queued->proberesp_ies);
            os_free(freq_param);
            os_free(msg.msg);
            return -1;
        }
#endif

        /* GO startup must finish before Hostap reports AP-ENABLED or
         * issues WPS IE updates. MHD's internal link event is independent
         * of the Supplicant task. The helper consumes the copied params. */
        if (go_sync) {
            int32_t rc = sup_adap_process_msg(&msg);
            return rc == 0 ? 0 : -1;
        }

        SYNA_DRV_LOG(MSG_DEBUG, "set_ap request dispatched to adaptor");
    #ifdef ZEPHYR_OS
        /* The synchronous adaptor consumes both allocations, also on error. */
        return send_msg_to_sup_adap(&msg);
    #else
        if (send_msg_to_sup_adap(&msg) != 0) {
#ifdef CONFIG_P2P
            wpabuf_free((struct wpabuf *)((struct wpa_driver_ap_params *)msg.msg)->beacon_ies);
            wpabuf_free((struct wpabuf *)((struct wpa_driver_ap_params *)msg.msg)->proberesp_ies);
#endif
            os_free(freq_param);
            os_free(msg.msg);
            return -1;
        }
    #endif
    } else {
        SYNA_DRV_LOG(MSG_ERROR, "%s alloc failed for set_ap msg", __func__);
        os_free(freq_param);
        os_free(msg.msg);
        return -1;
    }
    return 0;
}

/* Station deauthentication */
extern mhd_result_t mhd_wifi_deauth_sta(const mhd_mac_t* mac, mhd_dot11_reason_code_t reason, mhd_interface_t interface);
static int drv_syna_sta_deauth(void *priv, const u8 *own_addr, const u8 *addr,
                               u16 reason, int link_id)
{
    (void)own_addr; (void)link_id; /* Unused in current mapping */
    driver_syna_data_t *drv = priv;
    if (!drv || !addr) {
        SYNA_DRV_LOG(MSG_ERROR, "sta_deauth invalid args");
        return -1;
    }
    mhd_mac_t mac; os_memset(&mac, 0, sizeof(mac)); os_memcpy(mac.octet, addr, ETH_ALEN);
    int32_t rc = mhd_wifi_deauth_sta(&mac, reason, drv->mhd_int);
    SYNA_DRV_LOG(rc==0?MSG_INFO:MSG_ERROR, "sta_deauth %02x:%02x:%02x:%02x:%02x:%02x reason=%u rc=%ld",
                 addr[0],addr[1],addr[2],addr[3],addr[4],addr[5], reason, (long)rc);
    return rc==0?0:-1;
}

/* Station disassociation */
static int drv_syna_sta_disassoc(void *priv, const u8 *own_addr, const u8 *addr,
                                 u16 reason,
                                 int link_id)
{
    (void)own_addr; /* Unused */
    (void)link_id; /* Unused in current mapping */
    driver_syna_data_t *drv = priv;
    if (!drv || !addr) {
        SYNA_DRV_LOG(MSG_ERROR, "sta_disassoc invalid args");
        return -1;
    }
    mhd_mac_t mac; os_memset(&mac, 0, sizeof(mac)); os_memcpy(mac.octet, addr, ETH_ALEN);
#if 0 // TODO: mhd API
    int32_t rc = mhd_wifi_api_ap_disassoc_sta(drv->mhd_int, &mac, reason);
#else
    int32_t rc = 0;
#endif
    SYNA_DRV_LOG(rc==0?MSG_INFO:MSG_ERROR, "sta_disassoc %02x:%02x:%02x:%02x:%02x:%02x reason=%u rc=%ld",
                 addr[0],addr[1],addr[2],addr[3],addr[4],addr[5], reason, (long)rc);
    return rc==0?0:-1;
}

/* Remove station entry by deauth (reason 2) */
int drv_syna_sta_remove(void *priv, const u8 *addr)
{
    driver_syna_data_t *drv = priv;
    if (!drv || !addr) {
        SYNA_DRV_LOG(MSG_ERROR, "sta_remove invalid args");
        return -1;
    }
    mhd_mac_t mac; os_memset(&mac, 0, sizeof(mac)); os_memcpy(mac.octet, addr, ETH_ALEN);
    const uint16_t reason = 2; /* WLAN_REASON_PREV_AUTH_NOT_VALID (common generic) */
    int32_t rc = mhd_wifi_deauth_sta(&mac, reason, drv->mhd_int);
    int success = (rc == 0);
    SYNA_DRV_LOG(success?MSG_INFO:MSG_ERROR, "sta_remove %02x:%02x:%02x:%02x:%02x:%02x rc=%ld",
                 addr[0],addr[1],addr[2],addr[3],addr[4],addr[5], (long)rc);
    return success?0:-1;
}
static int drv_syna_hapd_send_eapol(void *priv, const u8 *addr, const u8 *data,
                               size_t data_len, int encrypt,
                               const u8 *own_addr, u32 flags, int link_id)
{
    driver_syna_data_t *drv = priv;
    mhd_mac_t src_mac_local, dest_mac_local;
    int32_t rc;
    u16 key_info = 0;
    if (!drv || !addr) {
        SYNA_DRV_LOG(MSG_ERROR, "send_eapol invalid args");
        return -1;
    }
    SYNA_DRV_LOG(MSG_INFO, "From %02x:%02x:%02x:%02x:%02x:%02x\n",
        own_addr[0], own_addr[1], own_addr[2], own_addr[3], own_addr[4], own_addr[5]);
    SYNA_DRV_LOG(MSG_INFO, "To %02x:%02x:%02x:%02x:%02x:%02x\n",
        addr[0], addr[1], addr[2], addr[3], addr[4], addr[5]);
    if (data && data_len >= 7)
        key_info = (u16) (((u16) data[5] << 8) | data[6]);
    SYNA_DRV_LOG(MSG_DEBUG,
                 "send_eapol len=%zu encrypt=%d flags=0x%x link_id=%d key_info=0x%04x",
                 data_len, encrypt, flags, link_id, key_info);
    os_memcpy(src_mac_local.octet, own_addr, ETH_ALEN);
    os_memcpy(dest_mac_local.octet, addr, ETH_ALEN);
    rc = mhd_wifi_api_send_eapol(drv->mhd_int, &dest_mac_local,
                                 &src_mac_local, data, data_len);
    if (rc != 0) {
        SYNA_DRV_LOG(MSG_ERROR, "send_eapol tx failed rc=%ld key_info=0x%04x",
                     (long) rc, key_info);
        return -1;
    }
    return 0;
}
static int drv_syna_hapd_sta_set_flags(void *priv, const u8 *addr,
				       unsigned int total_flags,
				       unsigned int flags_or,
				       unsigned int flags_and)
{
    driver_syna_data_t *drv = priv;
    sup_adap_msg_t msg;
    uint32_t *flags;
    if (!drv || !addr) {
        SYNA_DRV_LOG(MSG_ERROR, "send_eapol invalid args");
        return -1;
    }
    SYNA_DRV_LOG(MSG_INFO, "Set STA flags - addr=" MACSTR
              " total_flags=0x%x flags_or=0x%x flags_and=0x%x authorized=%d",
               MAC2STR(addr), total_flags, flags_or, flags_and,
               !!(total_flags & WPA_STA_AUTHORIZED));
    if (total_flags & WPA_STA_AUTHORIZED)
        SYNA_DRV_LOG(MSG_INFO, "STA_AUTHORIZED\n");
    if (total_flags & WPA_STA_WMM)
        SYNA_DRV_LOG(MSG_INFO, "STA_WMM\n");
    if (total_flags & WPA_STA_SHORT_PREAMBLE)
        SYNA_DRV_LOG(MSG_INFO, "STA_SHORT_PREAMBLE\n");
    if (total_flags & WPA_STA_MFP)
        SYNA_DRV_LOG(MSG_INFO, "STA_MFP\n");
    if (total_flags & WPA_STA_TDLS_PEER)
        SYNA_DRV_LOG(MSG_INFO, "STA_TDLS_PEER\n");

    os_memset(&msg, 0, sizeof(msg));
    msg.type = SUP_ADAP_CMD_SET_STA_FLAG;
    msg.drv_priv = drv;
    msg.ifidx = drv->mhd_int;
    msg.msg = os_zalloc(sizeof(total_flags) + ETH_ALEN);
    os_memcpy(msg.msg, addr, ETH_ALEN);
    flags = (uint32_t *)(msg.msg + ETH_ALEN);
    *flags = total_flags;
    SYNA_DRV_LOG(MSG_DEBUG, "set_sta_flag request dispatched to adaptor");
    // TODO: local verify can't identify the flags is working
    //send_msg_to_sup_adap(&msg);
    /* send disabled above, so msg.msg is never handed off for the adaptor to free */
    os_free(msg.msg);

    return 0;
}

#endif /* CONFIG_AP */

int drv_syna_set_supp_port(void *priv, int authorized)
{
       driver_syna_data_t *drv = (driver_syna_data_t*) priv;
       sup_adap_msg_t msg;
       mhd_mac_t mac_addr;
       uint32_t *mask;
       uint32_t *flags_set;
       uint8_t *msg_ptr = NULL;
       mhd_interface_t *iface = NULL;
           static const u8 zero_bssid[ETH_ALEN];

           if (!drv || os_memcmp(drv->bssid, zero_bssid, ETH_ALEN) == 0) {
               return -1;
       }

       os_memset(&mac_addr, 0, sizeof(mhd_mac_t));
       os_memcpy(mac_addr.octet, drv->bssid, ETH_ALEN);

       os_memset(&msg, 0, sizeof(msg));
       msg.type = SUP_ADAP_CMD_SET_SUPP_PORT;
       msg.drv_priv = drv;
       msg.ifidx = drv->mhd_int;
       msg.msg  = os_zalloc(sizeof(mhd_interface_t) + sizeof(mhd_mac_t) + (2 * sizeof(uint32_t)));

       if (msg.msg != NULL) {

           iface    = (mhd_interface_t *)msg.msg;
           *iface   =  drv->mhd_int;

           msg_ptr  = (uint8_t*)(msg.msg) + sizeof(mhd_interface_t);

           os_memcpy(msg_ptr, (uint8_t*)&mac_addr, sizeof(mhd_mac_t));
           msg_ptr += sizeof(mhd_mac_t);

           mask = (uint32_t *)(msg_ptr);
           *mask = MHD_STA_AUTHORIZED;
           msg_ptr += sizeof(uint32_t);

           if(authorized) {
               flags_set = (uint32_t *)(msg_ptr);
               *flags_set = MHD_STA_AUTHORIZED;
           }

           SYNA_DRV_LOG(MSG_DEBUG, "set_supp_port request dispatched to adaptor");
           send_msg_to_sup_adap(&msg);

       } else {
           SYNA_DRV_LOG(MSG_ERROR, "%s alloc failed for set_supp_port msg", __func__);
       }
       return 0;
}

int drv_syna_get_sta_mlo_info(void *priv, struct driver_sta_mlo_info *mlo_info)
{
    driver_syna_data_t *drv = priv;
    mhd_sta_mlo_info_t info;
    mhd_result_t rc;
    int i;
    int assoc_link_id = -1;

    if (!drv || !mlo_info) {
        SYNA_DRV_LOG(MSG_ERROR, "%s invalid arguments", __func__);
        return -1;
    }

    os_memset(mlo_info, 0, sizeof(*mlo_info));
    if (!(drv->capa.flags2 & WPA_DRIVER_FLAGS2_MLO))
        return 0;

    rc = mhd_wifi_api_get_sta_mlo_info(drv->mhd_int, &info);
    if (rc != MHD_SUCCESS) {
        SYNA_DRV_LOG(MSG_ERROR, "%s query failed (rc=%d)", __func__, (int)rc);
        return -1;
    }

    if (!info.valid_links) {
        SYNA_DRV_LOG(MSG_DEBUG, "drv_syna_get_sta_mlo_info: valid_links=0, non-MLO association");
        return 0;
    }

    if (is_zero_ether_addr(info.ap_mld_addr.octet) ||
        is_multicast_ether_addr(info.ap_mld_addr.octet)) {
        SYNA_DRV_LOG(MSG_ERROR, "%s invalid AP MLD address", __func__);
        return -1;
    }
    for_each_link(info.valid_links, i) {
        if (i >= ARRAY_SIZE(info.links) ||
            i >= ARRAY_SIZE(mlo_info->links) ||
            is_zero_ether_addr(info.links[i].bssid.octet) ||
            is_multicast_ether_addr(info.links[i].bssid.octet) ||
            is_zero_ether_addr(info.links[i].addr.octet) ||
            is_multicast_ether_addr(info.links[i].addr.octet)) {
            SYNA_DRV_LOG(MSG_ERROR, "%s invalid MLO link %d", __func__, i);
            return -1;
        }
        if (ether_addr_equal(drv->bssid, info.links[i].bssid.octet))
            assoc_link_id = i;
    }
    if (assoc_link_id < 0) {
        SYNA_DRV_LOG(MSG_ERROR, "%s association BSSID not in MLO links", __func__);
        return -1;
    }

    mlo_info->valid_links   = info.valid_links;
    mlo_info->req_links     = info.valid_links; /* Firmware reports accepted links only. */
    mlo_info->assoc_link_id = assoc_link_id;
    os_memcpy(mlo_info->ap_mld_addr, info.ap_mld_addr.octet, ETH_ALEN);

    for_each_link(info.valid_links, i) {
        os_memcpy(mlo_info->links[i].bssid, info.links[i].bssid.octet, ETH_ALEN);
        os_memcpy(mlo_info->links[i].addr,  info.links[i].addr.octet,  ETH_ALEN);
        mlo_info->links[i].freq = info.links[i].freq;
        SYNA_DRV_LOG(MSG_DEBUG,
            "drv_syna_get_sta_mlo_info: link[%d] bssid=" MACSTR " addr=" MACSTR " freq=%u",
            i, MAC2STR(mlo_info->links[i].bssid),
            MAC2STR(mlo_info->links[i].addr),
            mlo_info->links[i].freq);
    }

    SYNA_DRV_LOG(MSG_DEBUG,
        "drv_syna_get_sta_mlo_info: valid_links=0x%x assoc_link_id=%u ap_mld=" MACSTR,
        mlo_info->valid_links, mlo_info->assoc_link_id,
        MAC2STR(mlo_info->ap_mld_addr));
    return 0;
}

#ifndef ZEPHYR_OS
/* Newer hostap revisions also request a country-code output. */
static struct hostapd_hw_modes *
drv_syna_get_hw_feature_data_country(void *priv, u16 *num_modes, u16 *flags,
                                    u8 *dfs_domain, char *alpha2,
                                    size_t alpha2_len)
{
    if (alpha2 && alpha2_len)
        alpha2[0] = '\0';
    return drv_syna_get_hw_feature_data(priv, num_modes, flags, dfs_domain);
}

const struct wpa_driver_ops wpa_driver_syna_ops = {
    .name = "Drv Syna",
    .desc = "Driver Synaptics Wifi Chips",

    .init = driver_syna_init,
    .deinit = driver_syna_deinit,

    .scan2 = drv_syna_scan_req,
    .get_scan_results2 = drv_syna_get_scan_results,

    .get_bssid = drv_syna_get_bssid,
    .get_ssid = drv_syna_get_ssid,

    .set_key = drv_syna_set_key,

    .associate = drv_syna_assoc,
    .deauthenticate = drv_syna_deauth,

    .get_capa = drv_syna_get_capa,
    /* Match the actual hostap declaration without version guesses or casts. */
    .get_hw_feature_data = _Generic(
        ((struct wpa_driver_ops *)0)->get_hw_feature_data,
        struct hostapd_hw_modes *(*)(void *, u16 *, u16 *, u8 *):
            drv_syna_get_hw_feature_data,
        struct hostapd_hw_modes *(*)(void *, u16 *, u16 *, u8 *, char *, size_t):
            drv_syna_get_hw_feature_data_country),

    .send_action = drv_syna_send_action,
    .send_mlme = drv_syna_send_mlme,
#ifdef CONFIG_P2P
    .remain_on_channel = _Generic(
        ((struct wpa_driver_ops *)0)->remain_on_channel,
        int (*)(void *, unsigned int, unsigned int):
            drv_syna_remain_on_channel,
        int (*)(void *, unsigned int, unsigned int, const u8 *):
            drv_syna_remain_on_channel_filter),
    .cancel_remain_on_channel = drv_syna_cancel_remain_on_channel,
    .probe_req_report = drv_syna_probe_req_report,
#endif
    .send_external_auth_status = drv_syna_sta_external_auth,
    .get_sta_mlo_info = drv_syna_get_sta_mlo_info,
    .add_pmkid = drv_syna_add_pmkid,
    .remove_pmkid = drv_syna_remove_pmkid,
    .flush_pmkid = drv_syna_flush_pmkid,

    .get_ifname = drv_syna_get_ifname,
    .get_mac_addr = drv_syna_get_mac_addr,

    /* Allow supplicant to request stopping scheduled scans / abort scans */
    .stop_sched_scan = drv_syna_stop_sched_scan,
    .abort_scan      = drv_syna_abort_sched_scan,
    .set_supp_port   = drv_syna_set_supp_port,

#ifdef CONFIG_AP
    .hapd_init = drv_syna_hapd_init,
    .hapd_deinit = drv_syna_hapd_deinit,
    .set_ap = drv_syna_set_ap,
    .sta_deauth = drv_syna_sta_deauth,
    .sta_disassoc = drv_syna_sta_disassoc,
    .sta_remove = drv_syna_sta_remove,
    .hapd_send_eapol = drv_syna_hapd_send_eapol,
    .sta_set_flags = drv_syna_hapd_sta_set_flags,
    .deinit_ap = drv_syna_deinit_ap,
#endif
};

/* Register the Syna driver ops struct to Supplicant supported drivers' list */
const struct wpa_driver_ops *const wpa_drivers[] = {
    &wpa_driver_syna_ops,
    NULL
};
#endif
