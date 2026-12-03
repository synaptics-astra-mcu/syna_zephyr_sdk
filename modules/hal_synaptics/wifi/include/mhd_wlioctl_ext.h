/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef __MHD_WLIOCTL_EXT_H_INCLUDED__
#define __MHD_WLIOCTL_EXT_H_INCLUDED__

#include "mhd_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* IOCTL types and values shared with external MHD consumers. */
#define WPA_VERSION             1               /* WPA version */
#define WL_RRM_RPT_MAX_PAYLOAD          64
#define MHD_HE_MAC_CAP_LEN 6u
#define MHD_HE_PHY_CAP_LEN 11u
#define MHD_HE_PPE_THRES_MAX_LEN 25u
#define MHD_EHT_PHY_CAP_LEN 9u
#define MHD_EHT_PPE_THRES_MAX_LEN 32u
#define CH_MAX_2G_CHANNEL                14u    /* Max channel in 2G band */
#define CH_MAX_5G_CHANNEL               177u    /* Max channel in 5G band */
#define ACTION_FRAME_SIZE       1040
#define ETHER_ADDR_LEN          6
typedef struct ether_addr
{
	mhd_uint8_t octet[ETHER_ADDR_LEN];
} wl_ether_addr_t;
typedef mhd_uint16_t wl_chanspec_t;
typedef struct wl_action_frame
{
	wl_ether_addr_t da;
	mhd_uint16_t len;
	mhd_uint32_t packetId;
	mhd_uint8_t data[ACTION_FRAME_SIZE];
} wl_action_frame_t;
#define MCSSET_LEN                      16
#ifdef MHD_SCI_BUS
#define WL_BSS_INFO_VERSION     115     /* current version of wl_bss_info struct */
#else
#define WL_BSS_INFO_VERSION     109     /* current version of wl_bss_info struct */
#endif /* MHD_SCI_BUS */
typedef struct wl_bss_info {
	mhd_uint32_t version;               /* < version field */
	mhd_uint32_t length;                /**< byte length of data in this record,
	                                 * starting at version and including IEs
	                                 */
	struct ether_addr BSSID;
	mhd_uint16_t beacon_period;         /* < units are Kusec */
	mhd_uint16_t capability;            /* < Capability information */
	mhd_uint8_t SSID_len;
	mhd_uint8_t SSID[32];
	mhd_uint8_t bcnflags;               /* additional flags w.r.t. beacon */
	struct {
		mhd_uint32_t count;         /* < # rates in this set */
		mhd_uint8_t rates[16];      /* < rates in 500kbps units w/hi bit set if basic */
	} rateset;                      /* < supported rates */
	wl_chanspec_t chanspec;            /* < chanspec for bss */
	mhd_uint16_t atim_window;           /* < units are Kusec */
	mhd_uint8_t dtim_period;            /* < DTIM period */
	mhd_uint8_t accessnet;              /* from beacon interwork IE (if bcnflags) */
	mhd_int16_t RSSI;                           /* < receive signal strength (in dBm) */
	mhd_int8_t phy_noise;               /* < noise (in dBm) */
	mhd_uint8_t n_cap;                  /* < BSS is 802.11N Capable */
	mhd_uint8_t he_cap;                 /* < BSS is he capable */
	mhd_uint8_t load;                           /* < BSS Load from QBSS load IE if available */
	mhd_uint32_t nbss_cap;              /* < 802.11N+AC BSS Capabilities */
	mhd_uint8_t ctl_ch;                 /* < 802.11N BSS control channel number */
	mhd_uint8_t padding1[3];            /* < explicit struct alignment padding */
	mhd_uint16_t vht_rxmcsmap;                  /* < VHT rx mcs map (802.11ac IE, VHT_CAP_MCS_MAP_*) */
	mhd_uint16_t vht_txmcsmap;                  /* < VHT tx mcs map (802.11ac IE, VHT_CAP_MCS_MAP_*) */
	mhd_uint8_t flags;                  /* < flags */
	mhd_uint8_t vht_cap;                /* < BSS is vht capable */
	mhd_uint8_t reserved[2];            /* < Reserved for expansion of BSS properties */
	mhd_uint8_t basic_mcs[MCSSET_LEN];    /* < 802.11N BSS required MCS set */
	mhd_uint16_t ie_offset;             /* < offset at which IEs start, from beginning */
	mhd_uint16_t freespace2;            /* making implicit padding explicit */
	mhd_uint32_t ie_length;             /* < byte length of Information Elements */
	mhd_int16_t SNR;                    /* < average SNR of during frame reception */
	mhd_uint16_t vht_mcsmap;            /* < STA's Associated vhtmcsmap */
	mhd_uint16_t vht_mcsmap_prop;       /* < STA's Associated prop vhtmcsmap */
	mhd_uint16_t vht_txmcsmap_prop;     /* < prop VHT tx mcs prop */
	mhd_uint32_t he_mcsmap;             /* < STA's Associated hemcsmap */
	mhd_uint32_t he_rxmcsmap;           /* < HE rx mcs map (802.11ax IE, HE_CAP_MCS_MAP_*) */
	mhd_uint32_t he_txmcsmap;           /* < HE tx mcs map (802.11ax IE, HE_CAP_MCS_MAP_*) */
	mhd_uint32_t timestamp[2];                  /* Beacon Timestamp for FAKEAP req */
	/* Add new fields here */
	/* variable length Information Elements */
} wl_bss_info_t;
typedef struct wlc_ssid
{
	mhd_uint32_t SSID_len;
	mhd_uint8_t SSID[32];
} wlc_ssid_t;
#define WEP_ENABLED                     0x0001
#define TKIP_ENABLED                    0x0002
#define AES_ENABLED                     0x0004
#define WPA2_PMKID_LEN                  16
typedef struct _pmkid
{
	wl_ether_addr_t BSSID;
	mhd_uint8_t PMKID[WPA2_PMKID_LEN];
} pmkid_t;
#define FILS_CACHE_ID_LEN               2       /* FILS Cache Identifier */
typedef struct channel_info
{
	mhd_int32_t hw_channel;
	mhd_int32_t target_channel;
	mhd_int32_t scan_channel;
} channel_info_t;
struct mac_list
{
	mhd_uint32_t count;
	wl_ether_addr_t ea[1];
};
#define WLC_UP                                  ((mhd_uint32_t)   2)
#define WLC_DOWN                                ((mhd_uint32_t)   3)
#define WLC_GET_VAR                             ((mhd_uint32_t) 262)
#define WL_NUMCHANNELS                  64
#define VNDR_IE_PRBREQ_FLAG             0x10
#define VNDR_IE_ASSOCREQ_FLAG           0x20
typedef enum wl_pkt_filter_type {
	WL_PKT_FILTER_TYPE_PATTERN_MATCH = 0, /* Pattern matching filter */
	WL_PKT_FILTER_TYPE_MAGIC_PATTERN_MATCH = 1, /* Magic packet match */
	WL_PKT_FILTER_TYPE_PATTERN_LIST_MATCH = 2,  /* A pattern list (match all to match filter) */
	WL_PKT_FILTER_TYPE_ENCRYPTED_PATTERN_MATCH = 3, /* SECURE WOWL magic / net pattern match */
	WL_PKT_FILTER_TYPE_APF_MATCH = 4, /* Android packet filter match */
	WL_PKT_FILTER_TYPE_PATTERN_MATCH_TIMEOUT = 5, /* Pattern matching filter with timeout evt */
	WL_PKT_FILTER_TYPE_IMMEDIATE_PATTERN_MATCH = 6, /* Immediately pattern matching filter */
	WL_PKT_FILTER_TYPE_MAX = 7, /* Pkt filter type MAX */
} wl_pkt_filter_type_t;
typedef struct wl_pkt_filter_pattern {
	mhd_uint32_t offset;	/* Offset within received packet to start pattern matching.
				 * Offset '0' is the first byte of the ethernet header.
				 */
	mhd_uint32_t size_bytes;	/* Size of the pattern.  Bitmask must be the same size. */
	mhd_uint8_t mask_and_pattern[]; /* Variable length mask and pattern data.  mask starts
				      * at offset 0.  Pattern immediately follows mask. for
				      * secured pattern, put the decrypter pointer to the
				      * beginning, mask and pattern postponed correspondingly
				      */
} wl_pkt_filter_pattern_t;
typedef struct wl_pkt_filter_pattern_listel {
	mhd_uint16_t rel_offs;	/* Offset to begin match (relative to 'base' below) */
	mhd_uint16_t base_offs;	/* Base for offset (defined below) */
	mhd_uint16_t size_bytes;	/* Size of mask/pattern */
	mhd_uint16_t match_flags;	/* Additional flags controlling the match */
	mhd_uint8_t  mask_and_data[]; /* Variable length mask followed by data, each size_bytes */
} wl_pkt_filter_pattern_listel_t;
typedef struct wl_pkt_filter_pattern_list {
	mhd_uint8_t list_cnt;	/* Number of elements in the list */
	mhd_uint8_t PAD1[1];	/* Reserved (possible version: reserved) */
	mhd_uint16_t totsize;	/* Total size of this pattern list (includes this struct) */
	mhd_uint8_t patterns[]; /* Variable number of wl_pkt_filter_pattern_listel_t elements */
} wl_pkt_filter_pattern_list_t;
typedef struct wl_apf_program {
	mhd_uint16_t version;
	mhd_uint16_t instr_len;	/* number of instruction blocks */
	mhd_uint32_t inst_ts;	/* program installation timestamp */
	mhd_uint8_t instrs[];	/* variable length instructions */
} wl_apf_program_t;
typedef struct wl_pkt_filter_pattern_timeout {
	mhd_uint32_t offset;	/* Offset within received packet to start pattern matching.
				 * Offset '0' is the first byte of the ethernet header.
				 */
	mhd_uint32_t size_bytes;	/* Size of the pattern. Bitmask must be the same size. */
	mhd_uint32_t timeout;	/* Timeout(seconds) */
	mhd_uint8_t mask_and_pattern[];	/* Variable length mask and pattern data.
					 * mask starts at offset 0. Pattern
					 * immediately follows mask.
					 */
} wl_pkt_filter_pattern_timeout_t;
typedef struct wl_pkt_filter {
	mhd_uint32_t id;		/* Unique filter id, specified by app. */
	mhd_uint32_t type;		/* Filter type (WL_PKT_FILTER_TYPE_xxx). */
	mhd_uint32_t negate_match;	/* Negate the result of filter matches */
	union {			/* Filter definitions */
		wl_pkt_filter_pattern_t pattern;	/* Pattern matching filter */
		wl_pkt_filter_pattern_list_t patlist;	/* List of patterns to match */
		wl_apf_program_t apf_program;		/* apf program */
		wl_pkt_filter_pattern_timeout_t pattern_timeout; /* Pattern timeout event filter */
	} u;
	/* Do NOT add structure members after the filter definitions, since they
	 * may include variable length arrays.
	 */
} wl_pkt_filter_t;
#define WL_APF_INTERNAL_VERSION	1
typedef struct wl_pkt_filter_stats {
	mhd_uint32_t num_pkts_matched;	/* # filter matches for specified filter id */
	mhd_uint32_t num_pkts_forwarded;	/* # packets fwded from dongle to host for all filters */
	mhd_uint32_t num_pkts_discarded;	/* # packets discarded by dongle for all filters */
} wl_pkt_filter_stats_t;
#define WL_PKT_FILTER_BASE_PKT   0
#define WL_PKT_FILTER_BASE_END   1
#define WL_PKT_FILTER_BASE_D11_H 2 /* May be removed */
#define WL_PKT_FILTER_BASE_D11_D 3 /* May be removed */
#define WL_PKT_FILTER_BASE_ETH_H 4
#define WL_PKT_FILTER_BASE_ETH_D 5
#define WL_PKT_FILTER_BASE_ARP_H 6
#define WL_PKT_FILTER_BASE_ARP_D 7 /* May be removed */
#define WL_PKT_FILTER_BASE_IP4_H 8
#define WL_PKT_FILTER_BASE_IP4_D 9
#define WL_PKT_FILTER_BASE_IP6_H 10
#define WL_PKT_FILTER_BASE_IP6_D 11
#define WL_PKT_FILTER_BASE_TCP_H 12
#define WL_PKT_FILTER_BASE_TCP_D 13 /* May be removed */
#define WL_PKT_FILTER_BASE_UDP_H 14
#define WL_PKT_FILTER_BASE_UDP_D 15
#define WL_PKT_FILTER_BASE_IP6_P 16
#define WL_PKT_FILTER_MFLAG_NEG 0x0001
#pragma pack(push, 1)
struct edcf_acparam {
	mhd_uint8_t ACI;
	mhd_uint8_t ECW;
	mhd_uint16_t TXOP;          /* stored in network order (ls octet first) */
};
#pragma pack(pop)
#pragma pack(push, 1)
typedef struct edcf_acparam edcf_acparam_t;
#pragma pack(pop)
#define MHD_IF_NAME_LEN     (8)
#define MHD_MAX_INTERFACES  (5)
#define WL_ASSOC_MGR_CMD_PAUSE_ON_EVT           0 /* have assoc pause on certain events */
#define WL_ASSOC_MGR_PARAMS_EVENT_NONE                  0 /* use this to resume as well as clear */
#define WL_ASSOC_MGR_PARAMS_PAUSE_EVENT_AUTH_RESP       1
typedef struct wl_ext_auth_evt {
	wlc_ssid_t ssid;
	struct ether_addr bssid;
	mhd_uint32_t key_mgmt_suite;
	mhd_int32_t status;
} wl_ext_auth_evt_t;
typedef mhd_uint8_t mhd_he_mac_cap_t[MHD_HE_MAC_CAP_LEN];
typedef mhd_uint8_t mhd_he_phy_cap_t[MHD_HE_PHY_CAP_LEN];
typedef mhd_uint8_t mhd_eht_phy_cap_t[MHD_EHT_PHY_CAP_LEN];
#ifndef LINUX_POSTMOGRIFY_REMOVAL
#define WL_SCAN_PARAMS_SSID_MAX 	10
#define WL_SCAN_PARAMS_FREQ_MAX 	254
#endif /* LINUX_POSTMOGRIFY_REMOVAL */
#if defined(_MSC_VER)
#define BWL_PRE_PACKED_STRUCT
#define BWL_POST_PACKED_STRUCT
#elif defined(__GNUC__) || defined(__lint)
#define BWL_PRE_PACKED_STRUCT
#define BWL_POST_PACKED_STRUCT  __attribute__ ((packed))
#elif defined(__CC_ARM)
#define BWL_PRE_PACKED_STRUCT   __packed
#define BWL_POST_PACKED_STRUCT
#else
#define BWL_PRE_PACKED_STRUCT   __packed
#define BWL_POST_PACKED_STRUCT
#endif
typedef enum
{
	WLC_E_NONE                           =  -1,
	WLC_E_SET_SSID                       =   0 /* indicates status of set SSID */,
	WLC_E_JOIN                           =   1, /* differentiates join IBSS from found (WLC_E_START) IBSS */
	WLC_E_START                          =   2, /* STA founded an IBSS or AP started a BSS */
	WLC_E_AUTH                           =   3, /* 802.11 AUTH request */
	WLC_E_AUTH_IND                       =   4, /* 802.11 AUTH indication */
	WLC_E_DEAUTH                         =   5, /* 802.11 DEAUTH request */
	WLC_E_DEAUTH_IND                     =   6, /* 802.11 DEAUTH indication */
	WLC_E_ASSOC                          =   7, /* 802.11 ASSOC request */
	WLC_E_ASSOC_IND                      =   8, /* 802.11 ASSOC indication */
	WLC_E_REASSOC                        =   9, /* 802.11 REASSOC request */
	WLC_E_REASSOC_IND                    =  10, /* 802.11 REASSOC indication */
	WLC_E_DISASSOC                       =  11, /* 802.11 DISASSOC request */
	WLC_E_DISASSOC_IND                   =  12, /* 802.11 DISASSOC indication */
	WLC_E_QUIET_START                    =  13, /* 802.11h Quiet period started */
	WLC_E_QUIET_END                      =  14, /* 802.11h Quiet period ended */
	WLC_E_BEACON_RX                      =  15, /* BEACONS received/lost indication */
	WLC_E_LINK                           =  16, /* generic link indication */
	WLC_E_MIC_ERROR                      =  17, /* TKIP MIC error occurred */
	WLC_E_NDIS_LINK                      =  18, /* NDIS style link indication */
	WLC_E_ROAM                           =  19, /* roam attempt occurred: indicate status & reason */
	WLC_E_TXFAIL                         =  20, /* change in dot11FailedCount (txfail) */
	WLC_E_PMKID_CACHE                    =  21, /* WPA2 pmkid cache indication */
	WLC_E_RETROGRADE_TSF                 =  22, /* current AP's TSF value went backward */
	WLC_E_PRUNE                          =  23, /* AP was pruned from join list for reason */
	WLC_E_AUTOAUTH                       =  24, /* report AutoAuth table entry match for join attempt */
	WLC_E_EAPOL_MSG                      =  25, /* Event encapsulating an EAPOL message */
	WLC_E_SCAN_COMPLETE                  =  26, /* Scan results are ready or scan was aborted */
	WLC_E_ADDTS_IND                      =  27, /* indicate to host addts fail/success */
	WLC_E_DELTS_IND                      =  28, /* indicate to host delts fail/success */
	WLC_E_BCNSENT_IND                    =  29, /* indicate to host of beacon transmit */
	WLC_E_BCNRX_MSG                      =  30, /* Send the received beacon up to the host */
	WLC_E_BCNLOST_MSG                    =  31, /* indicate to host loss of beacon */
	WLC_E_ROAM_PREP                      =  32, /* before attempting to roam */
	WLC_E_PFN_NET_FOUND                  =  33, /* PFN network found event */
	WLC_E_PFN_NET_LOST                   =  34, /* PFN network lost event */
	WLC_E_RESET_COMPLETE                 =  35,
	WLC_E_JOIN_START                     =  36,
	WLC_E_ROAM_START                     =  37,
	WLC_E_ASSOC_START                    =  38,
	WLC_E_IBSS_ASSOC                     =  39,
	WLC_E_RADIO                          =  40,
	WLC_E_PSM_WATCHDOG                   =  41, /* PSM microcode watchdog fired */
	WLC_E_CCX_ASSOC_START                =  42, /* CCX association start */
	WLC_E_CCX_ASSOC_ABORT                =  43, /* CCX association abort */
	WLC_E_PROBREQ_MSG                    =  44, /* probe request received */
	WLC_E_SCAN_CONFIRM_IND               =  45,
	WLC_E_PSK_SUP                        =  46, /* WPA Handshake */
	WLC_E_COUNTRY_CODE_CHANGED           =  47,
	WLC_E_EXCEEDED_MEDIUM_TIME           =  48, /* WMMAC excedded medium time */
	WLC_E_ICV_ERROR                      =  49, /* WEP ICV error occurred */
	WLC_E_UNICAST_DECODE_ERROR           =  50, /* Unsupported unicast encrypted frame */
	WLC_E_MULTICAST_DECODE_ERROR         =  51, /* Unsupported multicast encrypted frame */
	WLC_E_TRACE                          =  52,
	WLC_E_BTA_HCI_EVENT                  =  53, /* BT-AMP HCI event */
	WLC_E_IF                             =  54, /* I/F change (for wlan host notification) */
	WLC_E_P2P_DISC_LISTEN_COMPLETE       =  55, /* P2P Discovery listen state expires */
	WLC_E_RSSI                           =  56, /* indicate RSSI change based on configured levels */
//WLC_E_PFN_SCAN_COMPLETE            =  57, /* PFN completed scan of network list */
	WLC_E_PFN_BEST_BATCHING          =  57, /* PFN best network batching event */
	WLC_E_EXTLOG_MSG                     =  58,
	WLC_E_ACTION_FRAME                   =  59, /* Action frame reception */
	WLC_E_ACTION_FRAME_COMPLETE          =  60, /* Action frame Tx complete */
	WLC_E_PRE_ASSOC_IND                  =  61, /* assoc request received */
	WLC_E_PRE_REASSOC_IND                =  62, /* re-assoc request received */
	WLC_E_CHANNEL_ADOPTED                =  63, /* channel adopted (xxx: obsoleted) */
	WLC_E_AP_STARTED                     =  64, /* AP started */
	WLC_E_DFS_AP_STOP                    =  65, /* AP stopped due to DFS */
	WLC_E_DFS_AP_RESUME                  =  66, /* AP resumed due to DFS */
	WLC_E_WAI_STA_EVENT                  =  67, /* WAI stations event */
	WLC_E_WAI_MSG                        =  68, /* event encapsulating an WAI message */
	WLC_E_ESCAN_RESULT                   =  69, /* escan result event */
	WLC_E_ACTION_FRAME_OFF_CHAN_COMPLETE =  70, /* action frame off channel complete */  /* NOTE - This used to be WLC_E_WAKE_EVENT */
	WLC_E_PROBRESP_MSG                   =  71, /* probe response received */
	WLC_E_P2P_PROBREQ_MSG                =  72, /* P2P Probe request received */
	WLC_E_DCS_REQUEST                    =  73,
	WLC_E_FIFO_CREDIT_MAP                =  74, /* credits for D11 FIFOs. [AC0, AC1, AC2, AC3, BC_MC, ATIM] */
	WLC_E_ACTION_FRAME_RX                =  75, /* Received action frame event WITH wl_event_rx_frame_data_t header */
	WLC_E_WAKE_EVENT                     =  76, /* Wake Event timer fired, used for wake WLAN test mode */
	WLC_E_RM_COMPLETE                    =  77, /* Radio measurement complete */
	WLC_E_HTSFSYNC                       =  78, /* Synchronize TSF with the host */
	WLC_E_OVERLAY_REQ                    =  79, /* request an overlay IOCTL/iovar from the host */
	WLC_E_CSA_COMPLETE_IND               =  80,
	WLC_E_EXCESS_PM_WAKE_EVENT           =  81, /* excess PM Wake Event to inform host */
	WLC_E_PFN_SCAN_NONE                  =  82, /* no PFN networks around */
	WLC_E_PFN_SCAN_ALLGONE               =  83, /* last found PFN network gets lost */
	WLC_E_GTK_PLUMBED                    =  84,
	WLC_E_ASSOC_IND_NDIS                 =  85, /* 802.11 ASSOC indication for NDIS only */
	WLC_E_REASSOC_IND_NDIS               =  86, /* 802.11 REASSOC indication for NDIS only */
	WLC_E_ASSOC_REQ_IE                   =  87,
	WLC_E_ASSOC_RESP_IE                  =  88,
	WLC_E_ASSOC_RECREATED                =  89, /* association recreated on resume */
	WLC_E_ACTION_FRAME_RX_NDIS           =  90, /* rx action frame event for NDIS only */
	WLC_E_AUTH_REQ                       =  91, /* authentication request received */
	WLC_E_TDLS_PEER_EVENT                =  92, /* discovered peer, connected/disconnected peer */
	WLC_E_SPEEDY_RECREATE_FAIL           =  93, /* fast assoc recreation failed */
	WLC_E_NATIVE                         =  94, /* port-specific event and payload (e.g. NDIS) */
	WLC_E_PKTDELAY_IND                   =  95, /* event for tx pkt delay suddently jump */
	WLC_E_AWDL_AW                        =  96, /* AWDL AW period starts */
	WLC_E_AWDL_ROLE                      =  97, /* AWDL Master/Slave/NE master role event */
	WLC_E_AWDL_EVENT                     =  98, /* Generic AWDL event */
	WLC_E_NIC_AF_TXS                     =  99, /* NIC AF txstatus */
	WLC_E_NIC_NIC_REPORT                 = 100, /* NIC period report */
	WLC_E_BEACON_FRAME_RX                = 101,
	WLC_E_SERVICE_FOUND                  = 102, /* desired service found */
	WLC_E_GAS_FRAGMENT_RX                = 103, /* GAS fragment received */
	WLC_E_GAS_COMPLETE                   = 104, /* GAS sessions all complete */
	WLC_E_P2PO_ADD_DEVICE                = 105, /* New device found by p2p offload */
	WLC_E_P2PO_DEL_DEVICE                = 106, /* device has been removed by p2p offload */
	WLC_E_WNM_STA_SLEEP                  = 107, /* WNM event to notify STA enter sleep mode */
	WLC_E_TXFAIL_THRESH                  = 108, /* Indication of MAC tx failures (exhaustion of 802.11 retries) exceeding threshold(s) */
	WLC_E_PROXD                          = 109, /* Proximity Detection event */
	WLC_E_IBSS_COALESCE                  = 110, /* IBSS Coalescing */
	WLC_E_AWDL_RX_PRB_RESP               = 111, /* AWDL RX Probe response */
	WLC_E_AWDL_RX_ACT_FRAME              = 112, /* AWDL RX Action Frames */
	WLC_E_AWDL_WOWL_NULLPKT              = 113, /* AWDL Wowl nulls */
	WLC_E_AWDL_PHYCAL_STATUS             = 114, /* AWDL Phycal status */
	WLC_E_AWDL_OOB_AF_STATUS             = 115, /* AWDL OOB AF status */
	WLC_E_AWDL_SCAN_STATUS               = 116, /* Interleaved Scan status */
	WLC_E_AWDL_AW_START                  = 117, /* AWDL AW Start */
	WLC_E_AWDL_AW_END                    = 118, /* AWDL AW End */
	WLC_E_AWDL_AW_EXT                    = 119, /* AWDL AW Extensions */
	WLC_E_AWDL_PEER_CACHE_CONTROL        = 120,
	WLC_E_CSA_START_IND                  = 121,
	WLC_E_CSA_DONE_IND                   = 122,
	WLC_E_CSA_FAILURE_IND                = 123,
	WLC_E_CCA_CHAN_QUAL                  = 124, /* CCA based channel quality report */
	WLC_E_BSSID                          = 125, /* to report change in BSSID while roaming */
	WLC_E_TX_STAT_ERROR                  = 126, /* tx error indication */
#ifdef MHD_DHCPC
	WLC_E_DHCPC_EVENT                    = 126, /* DHCP client event */
#endif
	WLC_E_BCMC_CREDIT_SUPPORT            = 127, /* credit check for BCMC supported */
	WLC_E_PSTA_PRIMARY_INTF_IND          = 128, /* psta primary interface indication */
	WLC_E_BT_WIFI_HANDOVER_REQ               = 130, /* Handover Request Initiated */
	WLC_E_SPW_TXINHIBIT                      = 131, /* Southpaw TxInhibit notification */
	WLC_E_FBT_AUTH_REQ_IND           = 132, /* FBT Authentication Request Indication */
	WLC_E_RSSI_LQM                   = 133, /* Enhancement addition for WLC_E_RSSI */
	WLC_E_PFN_GSCAN_FULL_RESULT              = 134, /* Full probe/beacon (IEs etc) results */
	WLC_E_PFN_SWC                    = 135, /* Significant change in rssi of bssids being tracked */
	WLC_E_AUTHORIZED                         = 136, /* a STA been authroized for traffic */
	WLC_E_PROBREQ_MSG_RX             = 137, /* probe req with wl_event_rx_frame_data_t header */
	WLC_E_PFN_SCAN_COMPLETE          = 138, /* PFN completed scan of network list */
	WLC_E_RMC_EVENT                  = 139, /* RMC Event */
	WLC_E_DPSTA_INTF_IND             = 140, /* DPSTA interface indication */
	WLC_E_RRM                                = 141, /* RRM Event */
	WLC_E_PFN_SSID_EXT                   = 142, /* SSID EXT event */
	WLC_E_ROAM_EXP_EVENT                 = 143, /* Expanded roam event */
	WLC_E_QUICK_REASSOC                  = 187, /* Expanded roam event */
	WLC_E_TWT                            = 195, /* TWT event */
	WLC_E_MLO_LINK_INFO                  = 203, /* 11be MLO link information */
#ifdef MHD_WLAN_CSI
	WLC_E_CSI                            = 207, /* CSI Event */
#endif /* MHD_WLAN_CSI */
	WLC_E_LAST                           = 208, /* highest val + 1 for range checking */
	WLC_E_FORCE_32_BIT                   = 0x7FFFFFFE  /* Force enum to be stored in 32 bit variable */
} mhd_event_num_t;
#define WLC_EVENT_MSG_LINK      (0x01)    /* link is up */
#define WLC_SUP_STATUS_OFFSET      (256)
#define WLC_DOT11_SC_STATUS_OFFSET (512)
typedef enum
{
	WLC_E_STATUS_SUCCESS                  =  0, /* operation was successful */
	WLC_E_STATUS_FAIL                     =  1, /* operation failed */
	WLC_E_STATUS_TIMEOUT                  =  2, /* operation timed out */
	WLC_E_STATUS_NO_NETWORKS              =  3, /* failed due to no matching network found */
	WLC_E_STATUS_ABORT                    =  4, /* operation was aborted */
	WLC_E_STATUS_NO_ACK                   =  5, /* protocol failure: packet not ack'd */
	WLC_E_STATUS_UNSOLICITED              =  6, /* AUTH or ASSOC packet was unsolicited */
	WLC_E_STATUS_ATTEMPT                  =  7, /* attempt to assoc to an auto auth configuration */
	WLC_E_STATUS_PARTIAL                  =  8, /* scan results are incomplete */
	WLC_E_STATUS_NEWSCAN                  =  9, /* scan aborted by another scan */
	WLC_E_STATUS_NEWASSOC                 = 10, /* scan aborted due to assoc in progress */
	WLC_E_STATUS_11HQUIET                 = 11, /* 802.11h quiet period started */
	WLC_E_STATUS_SUPPRESS                 = 12, /* user disabled scanning (WLC_SET_SCANSUPPRESS) */
	WLC_E_STATUS_NOCHANS                  = 13, /* no allowable channels to scan */
	WLC_E_STATUS_CCXFASTRM                = 14, /* scan aborted due to CCX fast roam */
	WLC_E_STATUS_CS_ABORT                 = 15, /* abort channel select */
	WLC_E_STATUS_WAIT_RXBCN_TIMEOUT       = 22, /* Time out happened waiting of beacon */
	WLC_E_STATUS_6G_NO_TPE                = 23, /* No tpe in the fw cache for 6g channels */
	WLC_E_STATUS_CHANNELSWITCH            = 24, /* scan aborted due to CSA event */
	WLC_E_STATUS_PREF_LINK_SWAP_FAIL      = 25, /* Failure happened during pref link swap */
	WLC_E_STATUS_MLO_ROAM_FAIL            = 26, /* Fall back handling when AP sends deauth */
	/* for WLC_SUP messages */
	WLC_SUP_DISCONNECTED                  = 0 + WLC_SUP_STATUS_OFFSET,
	WLC_SUP_CONNECTING                    = 1 + WLC_SUP_STATUS_OFFSET,
	WLC_SUP_IDREQUIRED                    = 2 + WLC_SUP_STATUS_OFFSET,
	WLC_SUP_AUTHENTICATING                = 3 + WLC_SUP_STATUS_OFFSET,
	WLC_SUP_AUTHENTICATED                 = 4 + WLC_SUP_STATUS_OFFSET,
	WLC_SUP_KEYXCHANGE                    = 5 + WLC_SUP_STATUS_OFFSET,
	WLC_SUP_KEYED                         = 6 + WLC_SUP_STATUS_OFFSET,
	WLC_SUP_TIMEOUT                       = 7 + WLC_SUP_STATUS_OFFSET,
	WLC_SUP_LAST_BASIC_STATE              = 8 + WLC_SUP_STATUS_OFFSET,
	/* Extended supplicant authentication states */
	WLC_SUP_KEYXCHANGE_WAIT_M1            = (mhd_int32_t) WLC_SUP_AUTHENTICATED, /* Waiting   to receive handshake msg M1 */
	WLC_SUP_KEYXCHANGE_PREP_M2            = (mhd_int32_t) WLC_SUP_KEYXCHANGE, /* Preparing to send    handshake msg M2 */
	WLC_SUP_KEYXCHANGE_WAIT_M3            = (mhd_int32_t) WLC_SUP_LAST_BASIC_STATE, /* Waiting   to receive handshake msg M3 */
	WLC_SUP_KEYXCHANGE_PREP_M4            = 9                              + WLC_SUP_STATUS_OFFSET, /* Preparing to send    handshake msg M4 */
	WLC_SUP_KEYXCHANGE_WAIT_G1            = 10                             + WLC_SUP_STATUS_OFFSET, /* Waiting   to receive handshake msg G1 */
	WLC_SUP_KEYXCHANGE_PREP_G2            = 11                             + WLC_SUP_STATUS_OFFSET, /* Preparing to send    handshake msg G2 */
	WLC_DOT11_SC_SUCCESS                  =  0 + WLC_DOT11_SC_STATUS_OFFSET, /* Successful */
	WLC_DOT11_SC_FAILURE                  =  1 + WLC_DOT11_SC_STATUS_OFFSET, /* Unspecified failure */
	WLC_DOT11_SC_CAP_MISMATCH             = 10 + WLC_DOT11_SC_STATUS_OFFSET, /* Cannot support all requested capabilities in the Capability Information field */
	WLC_DOT11_SC_REASSOC_FAIL             = 11 + WLC_DOT11_SC_STATUS_OFFSET, /* Reassociation denied due to inability to confirm that association exists */
	WLC_DOT11_SC_ASSOC_FAIL               = 12 + WLC_DOT11_SC_STATUS_OFFSET, /* Association denied due to reason outside the scope of this standard */
	WLC_DOT11_SC_AUTH_MISMATCH            = 13 + WLC_DOT11_SC_STATUS_OFFSET, /* Responding station does not support the specified authentication algorithm */
	WLC_DOT11_SC_AUTH_SEQ                 = 14 + WLC_DOT11_SC_STATUS_OFFSET, /* Received an Authentication frame with authentication transaction sequence number out of expected sequence */
	WLC_DOT11_SC_AUTH_CHALLENGE_FAIL      = 15 + WLC_DOT11_SC_STATUS_OFFSET, /* Authentication rejected because of challenge failure */
	WLC_DOT11_SC_AUTH_TIMEOUT             = 16 + WLC_DOT11_SC_STATUS_OFFSET, /* Authentication rejected due to timeout waiting for next frame in sequence */
	WLC_DOT11_SC_ASSOC_BUSY_FAIL          = 17 + WLC_DOT11_SC_STATUS_OFFSET, /* Association denied because AP is unable to handle additional associated stations */
	WLC_DOT11_SC_ASSOC_RATE_MISMATCH      = 18 + WLC_DOT11_SC_STATUS_OFFSET, /* Association denied due to requesting station not supporting all of the data rates in the BSSBasicRateSet parameter */
	WLC_DOT11_SC_ASSOC_SHORT_REQUIRED     = 19 + WLC_DOT11_SC_STATUS_OFFSET, /* Association denied due to requesting station not supporting the Short Preamble option */
	WLC_DOT11_SC_ASSOC_PBCC_REQUIRED      = 20 + WLC_DOT11_SC_STATUS_OFFSET, /* Association denied due to requesting  station not supporting the PBCC Modulation option */
	WLC_DOT11_SC_ASSOC_AGILITY_REQUIRED   = 21 + WLC_DOT11_SC_STATUS_OFFSET, /* Association denied due to requesting station not supporting the Channel Agility option */
	WLC_DOT11_SC_ASSOC_SPECTRUM_REQUIRED  = 22 + WLC_DOT11_SC_STATUS_OFFSET, /* Association denied because Spectrum Management capability is required. */
	WLC_DOT11_SC_ASSOC_BAD_POWER_CAP      = 23 + WLC_DOT11_SC_STATUS_OFFSET, /* Association denied because the info in the Power Cap element is unacceptable. */
	WLC_DOT11_SC_ASSOC_BAD_SUP_CHANNELS   = 24 + WLC_DOT11_SC_STATUS_OFFSET, /* Association denied because the info in the Supported Channel element is unacceptable */
	WLC_DOT11_SC_ASSOC_SHORTSLOT_REQUIRED = 25 + WLC_DOT11_SC_STATUS_OFFSET, /* Association denied due to requesting station not supporting the Short Slot Time option */
	WLC_DOT11_SC_ASSOC_ERPBCC_REQUIRED    = 26 + WLC_DOT11_SC_STATUS_OFFSET, /* Association denied due to requesting station not supporting the ER-PBCC Modulation option */
	WLC_DOT11_SC_ASSOC_DSSOFDM_REQUIRED   = 27 + WLC_DOT11_SC_STATUS_OFFSET, /* Association denied due to requesting station not supporting the DSS-OFDM option */
	WLC_DOT11_SC_DECLINED                 = 37 + WLC_DOT11_SC_STATUS_OFFSET, /* request declined */
	WLC_DOT11_SC_INVALID_PARAMS           = 38 + WLC_DOT11_SC_STATUS_OFFSET, /* One or more params have invalid values */
	WLC_DOT11_SC_INVALID_AKMP             = 43 + WLC_DOT11_SC_STATUS_OFFSET, /* Association denied due to invalid AKMP */
	WLC_DOT11_SC_INVALID_MDID             = 54 + WLC_DOT11_SC_STATUS_OFFSET, /* Association denied due to invalid MDID */
	WLC_DOT11_SC_INVALID_FTIE             = 55 + WLC_DOT11_SC_STATUS_OFFSET, /* Association denied due to invalid FTIE */
	WLC_E_STATUS_FORCE_32_BIT             = 0x7FFFFFFE                        /* Force enum to be stored in 32 bit variable */
} mhd_event_status_t;
#define WLC_E_PRUNE_REASON_OFFSET    (256)
#define WLC_E_SUP_REASON_OFFSET      (512)
#define WLC_E_DOT11_RC_REASON_OFFSET (768)
typedef enum
{
	/* roam reason codes */
	WLC_E_REASON_INITIAL_ASSOC    = 0, /* initial assoc */
	WLC_E_REASON_LOW_RSSI         = 1, /* roamed due to low RSSI */
	WLC_E_REASON_DEAUTH           = 2, /* roamed due to DEAUTH indication */
	WLC_E_REASON_DISASSOC         = 3, /* roamed due to DISASSOC indication */
	WLC_E_REASON_BCNS_LOST        = 4, /* roamed due to lost beacons */
	WLC_E_REASON_FAST_ROAM_FAILED = 5, /* roamed due to fast roam failure */
	WLC_E_REASON_DIRECTED_ROAM    = 6, /* roamed due to request by AP */
	WLC_E_REASON_TSPEC_REJECTED   = 7, /* roamed due to TSPEC rejection */
	WLC_E_REASON_BETTER_AP        = 8, /* roamed due to finding better AP */
	/* prune reason codes */
	WLC_E_PRUNE_ENCR_MISMATCH     = 1  + WLC_E_PRUNE_REASON_OFFSET, /* encryption mismatch */
	WLC_E_PRUNE_BCAST_BSSID       = 2  + WLC_E_PRUNE_REASON_OFFSET, /* AP uses a broadcast BSSID */
	WLC_E_PRUNE_MAC_DENY          = 3  + WLC_E_PRUNE_REASON_OFFSET, /* STA's MAC addr is in AP's MAC deny list */
	WLC_E_PRUNE_MAC_NA            = 4  + WLC_E_PRUNE_REASON_OFFSET, /* STA's MAC addr is not in AP's MAC allow list */
	WLC_E_PRUNE_REG_PASSV         = 5  + WLC_E_PRUNE_REASON_OFFSET, /* AP not allowed due to regulatory restriction */
	WLC_E_PRUNE_SPCT_MGMT         = 6  + WLC_E_PRUNE_REASON_OFFSET, /* AP does not support STA locale spectrum mgmt */
	WLC_E_PRUNE_RADAR             = 7  + WLC_E_PRUNE_REASON_OFFSET, /* AP is on a radar channel of STA locale */
	WLC_E_RSN_MISMATCH            = 8  + WLC_E_PRUNE_REASON_OFFSET, /* STA does not support AP's RSN */
	WLC_E_PRUNE_NO_COMMON_RATES   = 9  + WLC_E_PRUNE_REASON_OFFSET, /* No rates in common with AP */
	WLC_E_PRUNE_BASIC_RATES       = 10 + WLC_E_PRUNE_REASON_OFFSET, /* STA does not support all basic rates of BSS */
	WLC_E_PRUNE_CCXFAST_PREVAP    = 11 + WLC_E_PRUNE_REASON_OFFSET, /* CCX FAST ROAM: prune previous AP */
	WLC_E_PRUNE_CIPHER_NA         = 12 + WLC_E_PRUNE_REASON_OFFSET, /* BSS's cipher not supported */
	WLC_E_PRUNE_KNOWN_STA         = 13 + WLC_E_PRUNE_REASON_OFFSET, /* AP is already known to us as a STA */
	WLC_E_PRUNE_CCXFAST_DROAM     = 14 + WLC_E_PRUNE_REASON_OFFSET, /* CCX FAST ROAM: prune unqualified AP */
	WLC_E_PRUNE_WDS_PEER          = 15 + WLC_E_PRUNE_REASON_OFFSET, /* AP is already known to us as a WDS peer */
	WLC_E_PRUNE_QBSS_LOAD         = 16 + WLC_E_PRUNE_REASON_OFFSET, /* QBSS LOAD - AAC is too low */
	WLC_E_PRUNE_HOME_AP           = 17 + WLC_E_PRUNE_REASON_OFFSET, /* prune home AP */
	WLC_E_PRUNE_AP_BLOCKED        = 18 + WLC_E_PRUNE_REASON_OFFSET, /* prune blocked AP */
	WLC_E_PRUNE_NO_DIAG_SUPPORT   = 19 + WLC_E_PRUNE_REASON_OFFSET, /* prune due to diagnostic mode not supported */
	/* WPA failure reason codes carried in the WLC_E_PSK_SUP event */
	WLC_E_SUP_OTHER               = 0  + WLC_E_SUP_REASON_OFFSET, /* Other reason */
	WLC_E_SUP_DECRYPT_KEY_DATA    = 1  + WLC_E_SUP_REASON_OFFSET, /* Decryption of key data failed */
	WLC_E_SUP_BAD_UCAST_WEP128    = 2  + WLC_E_SUP_REASON_OFFSET, /* Illegal use of ucast WEP128 */
	WLC_E_SUP_BAD_UCAST_WEP40     = 3  + WLC_E_SUP_REASON_OFFSET, /* Illegal use of ucast WEP40 */
	WLC_E_SUP_UNSUP_KEY_LEN       = 4  + WLC_E_SUP_REASON_OFFSET, /* Unsupported key length */
	WLC_E_SUP_PW_KEY_CIPHER       = 5  + WLC_E_SUP_REASON_OFFSET, /* Unicast cipher mismatch in pairwise key */
	WLC_E_SUP_MSG3_TOO_MANY_IE    = 6  + WLC_E_SUP_REASON_OFFSET, /* WPA IE contains > 1 RSN IE in key msg 3 */
	WLC_E_SUP_MSG3_IE_MISMATCH    = 7  + WLC_E_SUP_REASON_OFFSET, /* WPA IE mismatch in key message 3 */
	WLC_E_SUP_NO_INSTALL_FLAG     = 8  + WLC_E_SUP_REASON_OFFSET, /* INSTALL flag unset in 4-way msg */
	WLC_E_SUP_MSG3_NO_GTK         = 9  + WLC_E_SUP_REASON_OFFSET, /* encapsulated GTK missing from msg 3 */
	WLC_E_SUP_GRP_KEY_CIPHER      = 10 + WLC_E_SUP_REASON_OFFSET, /* Multicast cipher mismatch in group key */
	WLC_E_SUP_GRP_MSG1_NO_GTK     = 11 + WLC_E_SUP_REASON_OFFSET, /* encapsulated GTK missing from group msg 1 */
	WLC_E_SUP_GTK_DECRYPT_FAIL    = 12 + WLC_E_SUP_REASON_OFFSET, /* GTK decrypt failure */
	WLC_E_SUP_SEND_FAIL           = 13 + WLC_E_SUP_REASON_OFFSET, /* message send failure */
	WLC_E_SUP_DEAUTH              = 14 + WLC_E_SUP_REASON_OFFSET, /* received FC_DEAUTH */
	WLC_E_SUP_WPA_PSK_TMO         = 15 + WLC_E_SUP_REASON_OFFSET, /* WPA PSK 4-way handshake timeout */
	WLC_E_SUP_GTK_UPDATE          = 23, /* GTK update */
	WLC_E_SUP_KDK_UPDATE_FAIL     = 24, /* KDK update failure */
	WLC_E_SUP_NO_MLO_GTK          = 25, /* Encapsulated MLO GTK missing */
	WLC_E_SUP_NO_IGTK             = 26, /* Encapsulated IGTK missing */
	WLC_E_SUP_NO_BIGTK            = 27, /* Encapsulated BIGTK missing */
	WLC_E_SUP_NO_MLO_IGTK         = 28, /* Encapsulated MLO IGTK missing */
	WLC_E_SUP_NO_MLO_BIGTK        = 29, /* Encapsulated MLO BIGTK missing */
	WLC_E_SUP_IGTK_DECRYPT_FAIL   = 30, /* IGTK decrypt failure */
	WLC_E_SUP_IGTK_UPDATE_FAIL    = 31, /* IGTK update failure */
	WLC_E_SUP_BIGTK_DECRYPT_FAIL  = 32, /* BIGTK decrypt failure */
	WLC_E_SUP_BIGTK_UPDATE_FAIL   = 33, /* BIGTK update failure */
	WLC_E_SUP_GTK_BAD_KEY_IDX     = 34, /* Bad GTK key index */
	WLC_E_SUP_IGTK_BAD_KEY_IDX    = 35, /* Bad IGTK key index */
	WLC_E_SUP_BIGTK_BAD_KEY_IDX   = 36, /* Bad BIGTK key index */
	WLC_E_SUP_BCN_PROT_DISABLED_AP = 37, /* Beacon Protection is disabled in the AP */
	WLC_E_SUP_GTK_BAD_LINK_ID      = 38, /* Bad GTK link id */
	WLC_E_SUP_IGTK_BAD_LINK_ID     = 39, /* Bad IGTK link id */
	WLC_E_SUP_BIGTK_BAD_LINK_ID    = 40, /* Bad BIGTK link id */
	WLC_E_SUP_FT_ELEM_CNT_MISMATCH = 41, /* Element cnt mismatch with num of elem in FTIE */
	WLC_E_SUP_M4_TX_NOACK          = 42, /* No ack to M4 TX */
	DOT11_RC_RESERVED             =  0 + WLC_E_DOT11_RC_REASON_OFFSET, /* d11 RC reserved */
	DOT11_RC_UNSPECIFIED          =  1 + WLC_E_DOT11_RC_REASON_OFFSET, /* Unspecified reason */
	DOT11_RC_AUTH_INVAL           =  2 + WLC_E_DOT11_RC_REASON_OFFSET, /* Previous authentication no longer valid */
	DOT11_RC_DEAUTH_LEAVING       =  3 + WLC_E_DOT11_RC_REASON_OFFSET, /* Deauthenticated because sending station is leaving (or has left) IBSS or ESS */
	DOT11_RC_INACTIVITY           =  4 + WLC_E_DOT11_RC_REASON_OFFSET, /* Disassociated due to inactivity */
	DOT11_RC_BUSY                 =  5 + WLC_E_DOT11_RC_REASON_OFFSET, /* Disassociated because AP is unable to handle all currently associated stations */
	DOT11_RC_INVAL_CLASS_2        =  6 + WLC_E_DOT11_RC_REASON_OFFSET, /* Class 2 frame received from nonauthenticated station */
	DOT11_RC_INVAL_CLASS_3        =  7 + WLC_E_DOT11_RC_REASON_OFFSET, /* Class 3 frame received from nonassociated station */
	DOT11_RC_DISASSOC_LEAVING     =  8 + WLC_E_DOT11_RC_REASON_OFFSET, /* Disassociated because sending station is leaving (or has left) BSS */
	DOT11_RC_NOT_AUTH             =  9 + WLC_E_DOT11_RC_REASON_OFFSET, /* Station requesting (re)association is not * authenticated with responding station */
	DOT11_RC_BAD_PC               = 10 + WLC_E_DOT11_RC_REASON_OFFSET, /* Unacceptable power capability element */
	DOT11_RC_BAD_CHANNELS         = 11 + WLC_E_DOT11_RC_REASON_OFFSET, /* Unacceptable supported channels element */
	/* 12 is unused */
	/* XXX 13-23 are WPA/802.11i reason codes defined in proto/wpa.h */
	/* 32-39 are QSTA specific reasons added in 11e */
	DOT11_RC_UNSPECIFIED_QOS      = 32 + WLC_E_DOT11_RC_REASON_OFFSET, /* unspecified QoS-related reason */
	DOT11_RC_INSUFFCIENT_BW       = 33 + WLC_E_DOT11_RC_REASON_OFFSET, /* QAP lacks sufficient bandwidth */
	DOT11_RC_EXCESSIVE_FRAMES     = 34 + WLC_E_DOT11_RC_REASON_OFFSET, /* excessive number of frames need ack */
	DOT11_RC_TX_OUTSIDE_TXOP      = 35 + WLC_E_DOT11_RC_REASON_OFFSET, /* transmitting outside the limits of txop */
	DOT11_RC_LEAVING_QBSS         = 36 + WLC_E_DOT11_RC_REASON_OFFSET, /* QSTA is leaving the QBSS (or restting) */
	DOT11_RC_BAD_MECHANISM        = 37 + WLC_E_DOT11_RC_REASON_OFFSET, /* does not want to use the mechanism */
	DOT11_RC_SETUP_NEEDED         = 38 + WLC_E_DOT11_RC_REASON_OFFSET, /* mechanism needs a setup */
	DOT11_RC_TIMEOUT              = 39 + WLC_E_DOT11_RC_REASON_OFFSET, /* timeout */
	DOT11_RC_MAX                  = 23 + WLC_E_DOT11_RC_REASON_OFFSET, /* Reason codes > 23 are reserved */
	WLC_E_REASON_FORCE_32_BIT     = 0x7FFFFFFE                         /* Force enum to be stored in 32 bit variable */
} mhd_event_reason_t;

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* __MHD_WLIOCTL_EXT_H_INCLUDED__ */
