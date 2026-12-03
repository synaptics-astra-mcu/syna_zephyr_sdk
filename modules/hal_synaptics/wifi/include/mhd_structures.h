/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef __MHD_STRUCTURES_H_INCLUDED__
#define __MHD_STRUCTURES_H_INCLUDED__

#include "mhd_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "mhd_constants.h"

/* Management frame header */
BWL_PRE_PACKED_STRUCT struct dot11_management_header {
	mhd_uint16_t fc;                              /* frame control */
	mhd_uint16_t durid;                           /* duration/ID */
	struct ether_addr da;                   /* receiver address */
	struct ether_addr sa;                   /* transmitter address */
	struct ether_addr bssid;                /* BSS ID */
	mhd_uint16_t seq;                             /* sequence control */
} BWL_POST_PACKED_STRUCT;
typedef struct dot11_management_header dot11_management_header_t;

typedef volatile void*  host_semaphore_pointer_t;
typedef volatile void*  host_mutex_pointer_t;
typedef volatile void*  host_thread_pointer_t;

/* Decoded channel information shared by scan and channel-switch consumers. */
typedef enum {
	MHD_CHAN_NO_HT,
	MHD_CHAN_HT20,
	MHD_CHAN_HT40MINUS,
	MHD_CHAN_HT40PLUS
} mhd_channel_type_t;

typedef struct mhd_chandef_s
{
	mhd_uint8_t primary_chan;
	chanspec_bw_t bw;
	chanspec_band_t band;
	mhd_channel_type_t chan_type;
	mhd_uint32_t center_freq1;
	mhd_uint32_t center_freq2;
} mhd_chandef_t;

/**
 * Throughput statistics structure.
 * Collects host-side Tx/Rx counters, completion interrupt stats,
 * and Tx completion latency measurements.
 */
typedef struct mhd_wifi_tput_stats {
	/* --- Collection timestamps (ms) --- */
	mhd_uint32_t start_time_ms;           /* Time when stats collection started */
	mhd_uint32_t last_query_time_ms;      /* Time of last stats query */
	mhd_uint32_t tx_first_pkt_time_ms;    /* Time of first Tx packet (0 = no Tx traffic) */
	mhd_uint32_t tx_last_pkt_time_ms;     /* Time of most recent Tx packet */
	mhd_uint32_t rx_first_pkt_time_ms;    /* Time of first Rx packet (0 = no Rx traffic) */
	mhd_uint32_t rx_last_pkt_time_ms;     /* Time of most recent Rx packet */

	/* --- Basic Tx counters --- */
	mhd_uint64_t tx_bytes;                /* Total Tx data bytes submitted to driver */
	mhd_uint32_t tx_packets;              /* Total Tx data packets submitted to driver */
	mhd_uint32_t tx_total_packets;        /* Total Tx pkts entering send_ethernet_data */
	mhd_uint32_t tx_dropped;              /* Tx pkts dropped (flowid fail, queue overflow) */
	mhd_uint32_t tx_queue_overflow;       /* Tx drops: flow ring resource exhaustion */

	/* --- Basic Rx counters --- */
	mhd_uint64_t rx_bytes;                /* Total Rx data bytes delivered to network stack */
	mhd_uint32_t rx_packets;              /* Total Rx data packets delivered to network stack */

	/* --- Tx completion interrupt stats (msgs processed per interrupt) --- */
	mhd_uint32_t txcpl_interrupts;        /* Number of txcpl ring processing calls */
	mhd_uint32_t txcpl_total_freed;       /* Total packets freed across all txcpl interrupts */
	mhd_uint32_t txcpl_min_per_int;       /* Min messages per interrupt; UINT32_MAX before first sample */
	mhd_uint32_t txcpl_max_per_int;       /* Max txcpl messages processed in a single interrupt */

	/* --- Rx completion interrupt stats (msgs processed per interrupt) --- */
	mhd_uint32_t rxcpl_interrupts;        /* Number of rxcpl ring processing calls */
	mhd_uint32_t rxcpl_total_pkts;        /* Total packets received across all rxcpl interrupts */
	mhd_uint32_t rxcpl_min_per_int;       /* Min rxcpl messages processed in a single interrupt */
	mhd_uint32_t rxcpl_max_per_int;       /* Max rxcpl messages processed in a single interrupt */

	/* --- Flow queue stats --- */
	mhd_uint32_t flowq_enqueue;            /* Total packets enqueued to flow queue */
	mhd_uint32_t flowq_dequeue;            /* Total packets dequeued from flow queue */
	mhd_uint32_t flowq_max_depth;          /* Max flow queue depth observed */
	mhd_uint32_t flowq_cur_depth;          /* Current flow queue depth at last update */
	mhd_uint32_t flowq_throttle;           /* Times flow queue throttle triggered (queue full) */
	mhd_uint32_t flowq_max_size;           /* Configured max size (capacity) of flow queue */

	/* --- mhd_thread_notify stats (Tx direction) --- */
	mhd_uint32_t tx_thread_notify;         /* Times mhd_thread_notify called for Tx scheduling */

	/* --- Enqueue-to-txcpl latency (ms) --- */
	mhd_uint64_t tx_latency_sum_ms;       /* Sum of all enqueue-to-txcpl latencies in ms */
	mhd_uint32_t tx_latency_count;        /* Number of Tx latency samples */
	mhd_uint32_t tx_latency_min_ms;       /* Minimum latency in ms; UINT32_MAX before first sample */
	mhd_uint32_t tx_latency_max_ms;       /* Maximum enqueue-to-txcpl latency in ms */

} mhd_wifi_tput_stats_t;

/* WLAN crash-dump status. Flash locations are offsets, in bytes. */
typedef struct mhd_wifi_dump_status {
	mhd_uint32_t chip_id;          /* Zero when flash metadata is erased */
	mhd_uint32_t chip_revision;
	mhd_uint32_t firmware_id;
	mhd_uint32_t memdump_count;
	mhd_uint32_t sssr_count;
	mhd_uint32_t flash_offset;
	mhd_uint32_t memdump_offset;
	mhd_uint32_t memdump_size;
	mhd_uint32_t sssr_offset;
	mhd_uint32_t sssr_size;
} mhd_wifi_dump_status_t;

/* Channel-switch event payload shared with external event consumers. */
typedef struct csa_event_data_s
{
	mhd_chandef_t chandef;
	mhd_uint8_t link_id;
	mhd_uint32_t punct_bitmap;
} csa_event_data_t;

typedef wl_bss_info_t host_bss_info_t;

typedef edcf_acparam_t mhd_edcf_ac_param_t;
typedef wl_action_frame_t host_action_frame_t;
typedef wl_ether_addr_t mhd_ether_addr_t;
typedef wl_ether_addr_t mhd_mac_t;

/* Shared event header and callback used by the public Wi-Fi API. */
#pragma pack(push, 1)
struct host_event_header_struct
{
	mhd_uint16_t reserved1;
	mhd_uint16_t flags;
	mhd_event_num_t event_type;
	mhd_event_status_t status;
	mhd_event_reason_t reason;
	mhd_uint32_t auth_type;
	mhd_uint32_t datalen;
	mhd_mac_t addr;
	mhd_ifidx_t interface;
};
#pragma pack(pop)

typedef struct host_event_header_struct mhd_event_header_t;

/*
 * Event handler prototype definition
 */
typedef void (*mhd_event_handler_t)(const mhd_event_header_t *event_header, const mhd_uint8_t *event_data, void *user_data);

/*
 * Structures
 */

typedef struct
{
	mhd_uint32_t length;                         /* SSID length */
	mhd_uint8_t value[SSID_NAME_SIZE];  /* SSID name (AP name) */
} mhd_ssid_t;

typedef struct
{
	mhd_uint8_t length;                         /* passwd length */
	mhd_uint8_t value[PASSWD_SIZE];             /* passwd */
} mhd_password_t;

typedef struct {
	mhd_uint8_t addr[4];
} mhd_ipv4_addr_t;

typedef struct {
	mhd_uint32_t type;
	mhd_uint32_t status;
	mhd_uint32_t reason;
} mhd_event_info_t;

typedef struct {
	mhd_uint8_t oui_data[256];
} mhd_vndr_oui_t;

typedef struct
{
	mhd_uint32_t success_count;  /* Number of 4-way handshake success */
	mhd_uint32_t failure_count;  /* Number of 4-way handshake failure */
} mhd_handshake_counter_t;

typedef struct {
	mhd_uint8_t wpa_ie_len;             /* wpa_ie_len - length of the wpa_ie */
	mhd_uint8_t wpa_ie[MAX_WPAIE_SIZE];         /* WPA information element for (Re)Association Request */
} mhd_wpa_ie_t;

typedef struct
{
	mhd_uint32_t intrcount;              /* Count of device interrupt callbacks */
	mhd_uint32_t tx_wake;                /* Count of tx wakeup mhd thread */
	mhd_uint32_t tx_queue;               /* Count of pkts in mhd_sdpcm_send_queue */
	mhd_uint32_t ioctl_queue;            /* Count of pkts in mhd_sdpcm_ioctl_queue */
	mhd_uint32_t tx_pass;                /* Count of tx pkt by sending successed */
	mhd_uint32_t tx_fail1;               /* Count of tx fail pkt by sending failed */
	mhd_uint32_t tx_fail2;               /* Count of tx fail pkt by bus not up */
	mhd_uint32_t tx_seq;                 /* next_tx_seq_num */
	mhd_uint32_t last_bus_data_credit;   /* last_bus_data_credit */
	mhd_uint32_t fc_xoff;                /* Number which turned on flow-control */
	mhd_uint32_t fc_xon;                 /* Number which turned off flow-control */
} mhd_bus_statistics_t;

#define IPV4_ADDR_LEN    4

typedef enum
{
	HOST_IPV4 = 4,
	HOST_IPV6 = 6
} host_ip_version_t;

typedef struct
{
	host_ip_version_t version;
	union
	{
		mhd_uint32_t v4;
		mhd_uint32_t v6[4];
	} ip;
} mhd_ip_address_t;

/*
 * mhd_wifi_channel_t - channel definition
 *
 * This structure describes a single channel for use.
 *
 * @center_freq: center frequency in MHz
 * @freq_offset: offset from @center_freq, in KHz
 * @hw_value: hardware-specific value for the channel
 * @flags: channel flags
 * @orig_flags: channel flags at registration time, used by regulatory
 *	code to support devices with additional restrictions
 * @band: band this channel belongs to.
 * @max_antenna_gain: maximum antenna gain in dBi
 * @max_power: maximum transmission power (in dBm)
 * @max_reg_power: maximum regulatory transmission power (in dBm)
 * @beacon_found: helper to regulatory code to indicate when a beacon
 *	has been found on this channel. Use regulatory_hint_found_beacon()
 *	to enable this, this is useful only on 5 GHz band.
 * @orig_mag: original max antenna gain (internal use)
 * @orig_mpwr: original max transmission power (internal use)
 * @dfs_state: current state of this channel. Only relevant if radar is required
 *	on this channel.
 * @dfs_state_entered: timestamp (jiffies) when the dfs state was entered.
 * @dfs_cac_ms: DFS CAC time in milliseconds, this is valid for DFS channels.
 */

typedef struct {
	chanspec_band_t band;
	mhd_uint32_t center_freq;
	mhd_uint16_t freq_offset;
	mhd_uint16_t hw_value;
	mhd_uint32_t flags;
	mhd_int32_t max_antenna_gain;
	mhd_int32_t max_power;
	mhd_int32_t max_reg_power;
	mhd_bool_t beacon_found;
	mhd_uint32_t orig_flags;
	mhd_int32_t orig_mag;
	mhd_int32_t orig_mpwr;
	mhd_dfs_state_t dfs_state;
	mhd_size_t dfs_state_entered;
	mhd_uint32_t dfs_cac_ms;
} mhd_wifi_channel_t;

/*
 * mhd_wifi_rate_t - bitrate definition
 *
 * This structure describes a bitrate that an 802.11 PHY can
 * operate with. The two values @hw_value and @hw_value_short
 * are only for driver use when pointers to this structure are
 * passed around.
 *
 * @flags: rate-specific flags
 * @bitrate: bitrate in units of 100 Kbps
 * @hw_value: driver/hardware value for this rate
 * @hw_value_short: driver/hardware value for this rate when
 *	short preamble is used
 */
typedef struct {
	mhd_uint32_t flags;
	mhd_uint16_t bitrate;
	mhd_uint16_t hw_value;
	mhd_uint16_t hw_value_short;
} mhd_wifi_rate_t;

typedef struct mhd_ht_mcs_info_s
{
	mhd_uint8_t rx_mask[MHD_HT_MCS_MASK_LEN];
	mhd_uint16_t rx_highest;
	mhd_uint8_t tx_params;
	mhd_uint8_t reserved[3];
} __attribute__ ((packed)) mhd_ht_mcs_info_t;

typedef struct mhd_wifi_ht_cap_s
{
	mhd_bool_t supported;
	mhd_uint16_t cap;
	mhd_uint8_t ampdu_factor;
	mhd_uint8_t ampdu_density;
	mhd_ht_mcs_info_t mcs;
} mhd_wifi_ht_cap_t;

typedef struct mhd_vht_mcs_info_s {
	mhd_uint16_t rx_mcs_map;
	mhd_uint16_t rx_highest;
	mhd_uint16_t tx_mcs_map;
	mhd_uint16_t tx_highest;
} __attribute__ ((packed)) mhd_vht_mcs_info_t;

typedef struct mhd_wifi_vht_cap_s
{
	mhd_bool_t supported;
	mhd_uint32_t cap;
	mhd_vht_mcs_info_t vht_mcs;
} mhd_wifi_vht_cap_t;

typedef struct mhd_he_mcs_nss_supp_s
{
	mhd_uint16_t rx_mcs_80;
	mhd_uint16_t tx_mcs_80;
	mhd_uint16_t rx_mcs_160;
	mhd_uint16_t tx_mcs_160;
} mhd_he_mcs_nss_supp_t;

typedef struct mhd_wifi_he_cap_s
{
	mhd_bool_t has_he;
	mhd_uint16_t types_mask;

	mhd_he_mac_cap_t mac_cap_info;
	mhd_he_phy_cap_t phy_cap_info;
	mhd_he_mcs_nss_supp_t he_mcs_nss_supp;
	mhd_uint8_t ppe_thres[MHD_HE_PPE_THRES_MAX_LEN];
	mhd_uint16_t cap_6ghz;
} mhd_wifi_he_cap_t;

struct mhd_eht_mcs_nss_supp_20mhz_only {
	union {
		struct {
			mhd_uint8_t rx_tx_mcs7_max_nss;
			mhd_uint8_t rx_tx_mcs9_max_nss;
			mhd_uint8_t rx_tx_mcs11_max_nss;
			mhd_uint8_t rx_tx_mcs13_max_nss;
		};
		mhd_uint8_t rx_tx_max_nss[4];
	};
};

struct mhd_eht_mcs_nss_supp_bw {
	union {
		struct {
			mhd_uint8_t rx_tx_mcs9_max_nss;
			mhd_uint8_t rx_tx_mcs11_max_nss;
			mhd_uint8_t rx_tx_mcs13_max_nss;
		};
		mhd_uint8_t rx_tx_max_nss[3];
	};
};

typedef struct mhd_eht_mcs_nss_supp_s
{
	union {
		struct mhd_eht_mcs_nss_supp_20mhz_only only_20mhz;
		struct {
			struct mhd_eht_mcs_nss_supp_bw _80;
			struct mhd_eht_mcs_nss_supp_bw _160;
			struct mhd_eht_mcs_nss_supp_bw _320;
		};
	};
} mhd_eht_mcs_nss_supp_t;

typedef struct mhd_wifi_eht_cap_s
{
	mhd_bool_t has_eht;
	mhd_uint16_t types_mask;
	mhd_uint16_t mac_cap_info;
	mhd_eht_phy_cap_t phy_cap_info;
	mhd_eht_mcs_nss_supp_t eht_mcs_nss_supp;
	mhd_uint8_t ppe_thres[MHD_EHT_PPE_THRES_MAX_LEN];
} mhd_wifi_eht_cap_t;

typedef struct {
	chanspec_band_t band;
	mhd_wifi_channel_t *channels;
	mhd_int32_t n_channels;
	mhd_wifi_rate_t *bitrates;
	mhd_int32_t n_bitrates;
	mhd_wifi_ht_cap_t ht_cap;
	mhd_wifi_vht_cap_t vht_cap;
	mhd_int32_t n_hecaps;
	mhd_wifi_he_cap_t *he_cap;
	mhd_int32_t n_ehtcaps;
	mhd_wifi_eht_cap_t *eht_cap;
} mhd_wifi_supported_band_t;

/*
 * The received packet formats are different when EXT_STA is enabled. In case
 * of EXT_STA the received packets are in 802.11 format, where as in other
 * case the received packets have Ethernet II format

 * 1. 802.11 frames
 * ----------------------------------------------------------------------------
 * | FC (2) | DID (2) |A1 (6) |A2 (6)|A3 (6) |SID (2) |SNAP (6) |type (2) |data (46 - 1500) |
 * ----------------------------------------------------------------------------

 * 2. Ethernet II frames
 * -------------------------------------------------
 * | DA (6) | SA (6) | type (2) | data (46 - 1500) |
 * -------------------------------------------------
 */

/*
 * Structure describing a packet filter list item
 */
typedef struct
{
	mhd_uint32_t id;                                    /* < Unique identifier for a packet filter item */
	host_packet_filter_rule_t rule;                 /* < Filter matches are either POSITIVE or NEGATIVE matching */
	mhd_uint16_t offset;                                /* < Offset in bytes to start filtering (referenced to the start of the ethernet packet) */
	mhd_uint16_t mask_size;                             /* < Size of the mask in bytes */
	mhd_uint8_t*                        mask;           /* < Pattern mask bytes to be ANDed with the pattern eg. "\xff00" (must be in network byte order) */
	mhd_uint8_t*                        pattern;        /* < Pattern bytes used to filter eg. "\x0800"  (must be in network byte order) */
	mhd_bool_t enabled_status;                      /* < When returned from mhd_wifi_get_packet_filters, indicates if the filter is enabled */
} host_packet_filter_t;

typedef wl_pkt_filter_stats_t host_packet_filter_stats_t;

/*
 * Structure describing a packet filter list item
 */
typedef struct
{
	mhd_uint8_t keep_alive_id;          /* < Unique identifier for the keep alive packet */
	mhd_uint32_t period_msec;           /* < Repeat interval in milliseconds */
	mhd_uint16_t packet_length;         /* < Length of the keep alive packet */
	mhd_uint8_t       *packet;         /* < Pointer to the keep alive packet */
} host_keep_alive_packet_t;

typedef struct {
	mhd_uint32_t host_ip_entries;
	mhd_uint32_t host_ip_overflow;
	mhd_uint32_t peer_request;
	mhd_uint32_t peer_request_drop;
	mhd_uint32_t peer_reply_drop;
	mhd_uint32_t peer_services;
} nd_ol_stats_t;

typedef struct {
	mhd_uint32_t ipv4_addr;
	mhd_uint8_t ipv6_addr[IPV6_ADDR_LEN];
	mhd_uint16_t port;   /* port number to match */
	mhd_uint8_t flags;   /* match on IPv4 or IPv6 */
} mdns_filter_ip_t;

typedef struct {
	mhd_uint16_t cnt_max;
	mhd_uint16_t cnt;
	char strbuf[MDNS_FILTER_MAX_ENTRIES][MDNS_FILTER_STR_BUFFER_LEN];    //data[idx][len]
} mdns_filter_str_list_t;

typedef struct netchk4_config {
	mhd_uint32_t ip_addr;
	mhd_uint32_t ip_mask;
	mhd_uint32_t gateway;
	mhd_uint32_t dns_server;
	mhd_uint16_t dns_server_port;
	mhd_uint32_t onlinechk_server;
	mhd_uint16_t onlinechk_server_port;
	mhd_uint32_t service_server;
	mhd_uint16_t service_server_port;
} netchk4_config_t;

/*
 * Structure for storing a Service Set Identifier (i.e. Name of Access Point)
 */
typedef mhd_ssid_t host_ssid_t;

/*
 * Structure for storing a null terminated network hostname
 */
typedef struct
{
	char value[ HOSTNAME_SIZE + 1 ];
} host_hostname_t;

/*
 * Structure for storing extended scan parameters
 */
typedef struct
{
	mhd_int32_t number_of_probes_per_channel;                           /* < Number of probes to send on each channel */
	mhd_int32_t scan_active_dwell_time_per_channel_ms;                  /* < Period of time to wait on each channel when active scanning */
	mhd_int32_t scan_passive_dwell_time_per_channel_ms;                 /* < Period of time to wait on each channel when passive scanning */
	mhd_int32_t scan_home_channel_dwell_time_between_channels_ms;       /* < Period of time to wait on the home channel when scanning. Only relevant if associated. */
} host_scan_extended_params_t;

/*
 * Structure for storing radio band list information
 */
typedef struct
{
	mhd_int32_t number_of_bands;        /* < Number of bands supported, currently 1 or 2 */
	mhd_int32_t current_band;           /* < Current band type : WLC_BAND_2G or WLC_BAND_5G */
	mhd_int32_t other_band;             /* < If number of bands is 2 then the other band type */
} host_band_list_t;

/*
 * Structure for storing AP information
 */
#pragma pack(1)
typedef struct host_ap_info
{
	host_ssid_t SSID;                               /* < Service Set Identification (i.e. Name of Access Point) */
	mhd_mac_t BSSID;                                /* < Basic Service Set Identification (i.e. MAC address of Access Point) */
	mhd_int16_t signal_strength;                        /* < Receive Signal Strength Indication in dBm. <-90=Very poor, >-30=Excellent */
	mhd_uint32_t max_data_rate;                         /* < Maximum data rate in kilobits/s */
	host_bss_type_t bss_type;                       /* < Network type */
	host_security_t security;                       /* < Security type */
	mhd_uint8_t channel;                                /* < Radio channel that the AP beacon was received on */
	chanspec_band_t band;                           /* < Radio band */
	struct host_ap_info*    next;                    /* < Pointer to the next scan result */
} host_ap_info_t;
#pragma pack()

/*
 * Structure for storing scan results
 */
#pragma pack(1)
typedef struct host_scan_result
{
	host_ssid_t SSID;                               /* < Service Set Identification (i.e. Name of Access Point) */
	mhd_mac_t BSSID;                                /* < Basic Service Set Identification (i.e. MAC address of Access Point) */
	mhd_int16_t signal_strength;                        /* < Receive Signal Strength Indication in dBm. <-90=Very poor, >-30=Excellent */
	mhd_uint32_t max_data_rate;                         /* < Maximum data rate in kilobits/s */
	host_bss_type_t bss_type;                       /* < Network type */
	host_security_t security;                       /* < Security type */
	wl_chanspec_t chanspec;
	mhd_uint8_t channel;                                /* < Radio channel that the AP beacon was received on */
	mhd_bool_t on_channel;                          /* < True if scan result was recorded on the channel advertised in the packet */
	char ccode[MHD_COUNTRY_CODE_MAXLEN];                                    /* < For country code */
	char vedr_ie[5];
	mhd_uint8_t group_suite_type;                       /* < Group cipher suite type */
	mhd_uint8_t mfp;                                    /* < For management frame protection */
	mhd_uint8_t wps_enabled;                            /* < WPS Enabled */
	struct host_scan_result* next;                  /* < Pointer to the next scan result */
	mhd_uint8_t sae_pwe;                                /* < SAE mechanism for PWE derivation */
	mhd_uint32_t ies_len;
	mhd_uint8_t                 *ies;
} host_scan_result_t;

typedef struct mhd_join_params_s
{
	mhd_ifidx_t ifidx;
	host_ssid_t SSID;                               /* < Service Set Identification (i.e. Name of Access Point) */
	mhd_mac_t BSSID;                                /* < Basic Service Set Identification (i.e. MAC address of Access Point) */
	host_bss_type_t bss_type;                       /* < Network type */
	host_security_t security;                       /* < Security type */
	wl_chanspec_t chanspec;                            /* < Channel specification (band, bandwidth, channel encoded per wl_chanspec_t) */
	char ccode[MHD_COUNTRY_CODE_MAXLEN];                                    /* < For country code */
	mhd_uint8_t group_suite_type;                       /* < Group cipher suite type */
	mhd_uint8_t mfp;                                    /* < For management frame protection */
	mhd_uint8_t wps_enabled;                            /* < WPS Enabled */
	mhd_uint8_t sae_pwe;                                /* < SAE mechanism for PWE derivation */
	mhd_uint32_t ies_len;
	const mhd_uint8_t           *ies;
} mhd_join_params_t;
#pragma pack()

/*
 * Structure for storing a WEP key
 */
typedef struct
{
	mhd_uint8_t index;          /* < WEP key index [0/1/2/3] */
	mhd_uint8_t length;         /* < WEP key length. Either 5 bytes (40-bits) or 13-bytes (104-bits) */
	mhd_uint8_t data[32];       /* < WEP key as values NOT chars */
} host_wep_key_t;

/** Structure for storing 802.11 powersave listen interval values \n
 * See @ref host_wifi_get_listen_interval for more information
 */
typedef struct
{
	mhd_uint8_t beacon;         /* < Listen interval in beacon periods */
	mhd_uint8_t dtim;           /* < Listen interval in DTIM periods */
	mhd_uint16_t assoc;         /* < Listen interval as sent to APs */
} host_listen_interval_t;

#pragma pack(1)

/*
 * Structure describing a list of associated softAP clients
 */
typedef struct
{
	mhd_uint32_t count;                 /* < Number of MAC addresses in the list */
	mhd_mac_t mac_list[1];  /* < Variable length array of MAC addresses */
} host_maclist_t;

typedef struct
{
	char abbrev[3];
	mhd_uint8_t rev;
	mhd_uint8_t data[64];
} host_country_info_t;

#pragma pack()

/* DSS Parameter Set */
typedef struct
{
	mhd_uint8_t type;
	mhd_uint8_t length;
	mhd_uint8_t current_channel;
} dsss_parameter_set_ie_t;

/* In dongle firmware this is defined as ht_add_ie_t in 802.11.h.
 * It has similar structure but different field names due to history.
 * Wireshark reports this element as the HT information element.
 */
typedef struct
{
	mhd_uint8_t type;
	mhd_uint8_t length;
	mhd_uint8_t primary_channel;
	mhd_uint8_t ht_operation_subset_1;
	mhd_uint16_t ht_operation_subset_2;
	mhd_uint16_t ht_operation_subset_3;
	mhd_uint8_t rx_supported_mcs_set[16];
} ht_operation_ie_t;

/* 11k Radio resource capabilities bit information */
typedef struct radio_resource_management_capability_debug_msg
{
	mhd_uint32_t value;
	const char* string;
} radio_resource_management_capability_debug_msg_t;

/* 11k Radio resource capabilities */
typedef struct
{
	mhd_uint8_t radio_resource_management[RRM_CAPABILITIES_LEN];
} radio_resource_management_capability_ie_t;

/* 11k Radio resource beacon request */
typedef struct radio_resource_management_beacon_req
{
	mhd_uint8_t bcn_mode;
	mhd_int32_t duration;
	mhd_int32_t channel;
	mhd_mac_t da;
	mhd_uint16_t random_int;
	wlc_ssid_t ssid;
	mhd_uint16_t repetitions;
} radio_resource_management_beacon_req_t;

/* 11k Radio resource management request */
typedef struct radio_resource_management_req
{
	mhd_mac_t da;
	mhd_uint8_t regulatory;
	mhd_uint8_t channel;
	mhd_uint16_t random_int;
	mhd_uint16_t duration;
	mhd_uint16_t repetitions;
} radio_resource_management_req_t;

/* 11k Radio resource management frame request */
typedef struct radio_resource_management_framereq
{
	mhd_mac_t da;
	mhd_uint8_t regulatory;
	mhd_uint8_t channel;
	mhd_uint16_t random_int;
	mhd_uint16_t duration;
	mhd_mac_t ta;
	mhd_uint16_t repetitions;
} radio_resource_management_framereq_t;

/* 11k Radio resource management statistics request */
typedef struct radio_resource_management_statreq
{
	mhd_mac_t da;
	mhd_mac_t peer;
	mhd_uint16_t random_int;
	mhd_uint16_t duration;
	mhd_uint8_t group_id;
	mhd_uint16_t repetitions;
} radio_resource_management_statreq_t;

/* 11k Radio resource statistics report */
typedef struct
{
	mhd_uint16_t version;
	mhd_mac_t sta_address;
	mhd_uint32_t timestamp;
	mhd_uint16_t flag;
	mhd_uint16_t length_of_payload;
	mhd_uint8_t data[WL_RRM_RPT_MAX_PAYLOAD];
} radio_resource_management_statrpt_t;

/* 11k Neighbor Report element */
typedef struct rrm_nbr_element
{
	mhd_uint8_t id;
	mhd_uint8_t length;
	mhd_mac_t bssid;
	mhd_uint32_t bssid_info;
	mhd_uint8_t regulatory;
	mhd_uint8_t channel;
	mhd_uint8_t phytype;
	mhd_uint8_t pad;
} radio_resource_management_nbr_element_t;

typedef struct
{
	mhd_uint8_t mode;           /* 1 == target must not tx between recieving CSA and actually switching */
	                        /* 0 == target may tx between recieving CSA and actually switching */
	mhd_uint8_t count;          /* count number of beacons before switching */
	mhd_uint16_t chspec;        /* target chanspec */
} host_chan_switch_t;

typedef struct radio_resource_management_neight_report
{
	struct radio_resource_management_neight_report *link;
	radio_resource_management_nbr_element_t nbr_elm;
} radio_resource_management_neighbor_report_t;

typedef struct mhd_rrm_report
{
	mhd_rrm_report_type_t type;
	mhd_uint32_t report_len;
	mhd_uint8_t *report;
} mhd_rrm_report_t;

typedef struct mhd_ext_auth_evt {
	wl_ext_auth_evt_t *wl_ext_auth;
	struct ether_addr mld_addr;
} mhd_ext_auth_evt_t;

// The RSSI seen on rx frames since the last stat reset, expressed as a histogram.
// Histogram should have 8 bins as follows. Each bin is uint32_t.
typedef struct
{
	mhd_uint32_t rssi_8x;  // (min, -80)
	mhd_uint32_t rssi_7x;  // (-79, -70)
	mhd_uint32_t rssi_6x;  // (-69, -60)
	mhd_uint32_t rssi_5x;  // (-59, -50)
	mhd_uint32_t rssi_4x;  // (-49, -40)
	mhd_uint32_t rssi_3x;  // (-39, -30)
	mhd_uint32_t rssi_2x;  // (-29, -20)
	mhd_uint32_t rssi_1x;  // (-19, -10)
} rx_rssi_hist_t;

// The MCS rate and channel bandwidth used for the tx frames successfully
// transmitted since the last stat reset, expressed as a histogram.
// The histogram should have 30 bins as follows. Each bin is uint32_t.
typedef struct
{
	mhd_uint32_t mcs0_bw20;  // mcs index 0, bandwidth 20 Mbps
	mhd_uint32_t mcs0_bw40;  // mcs index 0, bandwidth 40 Mbps
	mhd_uint32_t mcs0_bw80;  // mcs index 0, bandwidth 80 Mbps
	mhd_uint32_t mcs1_bw20;  // mcs index 1, bandwidth 20 Mbps
	mhd_uint32_t mcs1_bw40;  // mcs index 1, bandwidth 40 Mbps
	mhd_uint32_t mcs1_bw80;  // mcs index 1, bandwidth 80 Mbps
	mhd_uint32_t mcs2_bw20;  // mcs index 2, bandwidth 20 Mbps
	mhd_uint32_t mcs2_bw40;  // mcs index 2, bandwidth 40 Mbps
	mhd_uint32_t mcs2_bw80;  // mcs index 2, bandwidth 80 Mbps
	mhd_uint32_t mcs3_bw20;  // mcs index 3, bandwidth 20 Mbps
	mhd_uint32_t mcs3_bw40;  // mcs index 3, bandwidth 40 Mbps
	mhd_uint32_t mcs3_bw80;  // mcs index 3, bandwidth 80 Mbps
	mhd_uint32_t mcs4_bw20;  // mcs index 4, bandwidth 20 Mbps
	mhd_uint32_t mcs4_bw40;  // mcs index 4, bandwidth 40 Mbps
	mhd_uint32_t mcs4_bw80;  // mcs index 4, bandwidth 80 Mbps
	mhd_uint32_t mcs5_bw20;  // mcs index 5, bandwidth 20 Mbps
	mhd_uint32_t mcs5_bw40;  // mcs index 5, bandwidth 40 Mbps
	mhd_uint32_t mcs5_bw80;  // mcs index 5, bandwidth 80 Mbps
	mhd_uint32_t mcs6_bw20;  // mcs index 6, bandwidth 20 Mbps
	mhd_uint32_t mcs6_bw40;  // mcs index 6, bandwidth 40 Mbps
	mhd_uint32_t mcs6_bw80;  // mcs index 6, bandwidth 80 Mbps
	mhd_uint32_t mcs7_bw20;  // mcs index 7, bandwidth 20 Mbps
	mhd_uint32_t mcs7_bw40;  // mcs index 7, bandwidth 40 Mbps
	mhd_uint32_t mcs7_bw80;  // mcs index 7, bandwidth 80 Mbps
	mhd_uint32_t mcs8_bw20;  // mcs index 8, bandwidth 20 Mbps
	mhd_uint32_t mcs8_bw40;  // mcs index 8, bandwidth 40 Mbps
	mhd_uint32_t mcs8_bw80;  // mcs index 8, bandwidth 80 Mbps
	mhd_uint32_t mcs9_bw20;  // mcs index 9, bandwidth 20 Mbps
	mhd_uint32_t mcs9_bw40;  // mcs index 9, bandwidth 40 Mbps
	mhd_uint32_t mcs9_bw80;  // mcs index 9, bandwidth 80 Mbps
} tx_mcs_hist_t;

// The average of the number of MPDUs in each AMPDU since the last stat reset.
// This is a running average.
typedef struct
{
	mhd_uint32_t avg;  // average number of MPDUs
	mhd_uint32_t sum;  // total number of MPDUs
	mhd_uint32_t cnt;  // transmit times
} tx_aggr_avg_t;

// The number of transmit retries for a given frame, expressed as a histogram.
// The histogram should have 5 bins as follows. Each bin is uint32_t.
typedef struct
{
	mhd_uint32_t retries_0;  // 0 retries
	mhd_uint32_t retries_1;  // 1 retries
	mhd_uint32_t retries_2;  // 2 retries
	mhd_uint32_t retries_3;  // 3 retries
	mhd_uint32_t retries_4;  // 4 or more retries
} tx_retry_hist_t;

// Histogram for rx rssi, tx rate/bandwidth, tx retry times, tx aggr average.
typedef struct
{
	rx_rssi_hist_t rx_rssi_hist;
	tx_mcs_hist_t tx_mcs_hist;
	tx_retry_hist_t tx_retry_hist;
	tx_aggr_avg_t tx_aggr_avg;
} mhd_cust_stats_t;

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* __MHD_STRUCTURES_H_INCLUDED__ */
