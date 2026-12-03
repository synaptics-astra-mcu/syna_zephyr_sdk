/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef __MHD_CONSTANTS_H_INCLUDED__
#define __MHD_CONSTANTS_H_INCLUDED__

#include "mhd_types.h"

#include <string.h>
#include "mhd_wlioctl_ext.h"
#include "mhd_error.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define MEMCAT(destination, source, source_length) (void*)((mhd_uint8_t*)memcpy((destination), \
	(source), (source_length)) + (source_length))

/*
 * Constants
 */

#define DOT11_MGMT_HDR_LEN      24              /* d11 management header length */

#define NEVER_TIMEOUT    (0xFFFFFFFF)
#define HOST_NO_WAIT         (0)
#define WHILE_TIMEOUT(timeout) for (volatile mhd_uint32_t _start = host_rtos_get_time(); (host_rtos_get_time() - _start) < timeout; )

#ifndef MIN
/* LINT : This tells lint that  the parameter must be side-effect free.
 * i.e. evaluation does not change any values (since it is being evaulated more than once
 */
extern mhd_int32_t MIN(mhd_int32_t x, mhd_int32_t y);
#define MIN(x, y) ((x) < (y) ? (x) : (y))
#endif /* ifndef MIN */

#ifndef MAX
/* LINT : This tells lint that  the parameter must be side-effect free.
 * i.e. evaluation does not change any values (since it is being evaulated more than once
 */
extern mhd_int32_t MAX(mhd_int32_t x, mhd_int32_t y);
#define MAX(x, y)  ((x) > (y) ? (x) : (y))
#endif /* ifndef MAX */

#ifndef MHD_ROUND_UP
/* LINT : This tells lint that  the parameter must be side-effect free.
 * i.e. evaluation does not change any values (since it is being evaulated more than once
 */
extern mhd_int32_t MHD_ROUND_UP(mhd_int32_t x, mhd_int32_t y);
#define MHD_ROUND_UP(x, y)  ((x) % (y) ? (x) + (y)-((x)%(y)) : (x))
#endif /* ifndef MHD_ROUND_UP */

#ifndef MHD_DIV_ROUND_UP
/* LINT : This tells lint that  the parameter must be side-effect free.
 * i.e. evaluation does not change any values (since it is being evaulated more than once
 */
extern mhd_int32_t MHD_DIV_ROUND_UP(mhd_int32_t m, mhd_int32_t n);
#define MHD_DIV_ROUND_UP(m, n)      (((m) + (n) - 1) / (n))
#endif /* ifndef MHD_DIV_ROUND_UP */

#ifndef PLATFORM
#define PLATFORM "Unknown"
#endif /* ifndef PLATFORM */

#ifndef RTOS_VERSION
#define RTOS_VERSION "Unknown"
#endif /* ifndef RTOS_VERSION */

#ifndef TCPIP_VERSION
#define TCPIP_VERSION "Unknown"
#endif /* ifndef TCPIP_VERSION */

#ifndef HOST_VERSION
#define HOST_VERSION "Unknown"
#endif /* ifndef HOST_VERSION */

#define SCAN_LONGEST_WAIT_TIME (5000)
#define SCAN_REENTER_WAIT_TIME (500)

#ifndef MHD_IOCTL_TIMEOUT_MS
#define MHD_IOCTL_TIMEOUT_MS            (3000)
#endif /* MHD_IOCTL_TIMEOUT_MS */

#ifndef DEFAULT_JOIN_ATTEMPT_TIMEOUT
#define DEFAULT_JOIN_ATTEMPT_TIMEOUT     (20000) /* Overall join attempt timeout in milliseconds. */
#endif /* DEFAULT_JOIN_ATTEMPT_TIMEOUT */

#ifndef DEFAULT_DCONPOLL_INTERVAL
#define DEFAULT_DCONPOLL_INTERVAL (200)
#endif /* DEFAULT_DCONPOLL_INTERVAL */

#ifndef MHD_WIFI_PM_MODE_DEFAULT
#define MHD_WIFI_PM_MODE_DEFAULT PM2_POWERSAVE_MODE
#endif /* MHD_WIFI_PM_MODE_DEFAULT */

#ifndef MHD_WIFI_PM_TIME_DEFAULT
#define MHD_WIFI_PM_TIME_DEFAULT 200
#endif /* MHD_WIFI_PM_TIME_DEFAULT */

#ifndef MAX_PS_TIME
#define MAX_PS_TIME 2000
#endif /* MAX_PS_TIME */

#ifndef MIN_PS_TIME
#define MIN_PS_TIME 10
#endif /* MIN_PS_TIME */

#ifndef MHD_WIFI_MPC_MODE_DEFAULT
#define MHD_WIFI_MPC_MODE_DEFAULT 1
#endif /* MHD_WIFI_MPC_MODE_DEFAULT */


#define DSSS_PARAMETER_SET_LENGTH       (1)

#define HT_CAPABILITIES_IE_LENGTH       (26)
#define HT_OPERATION_IE_LENGTH          (22)


/* TLV defines */
#define TLV_TAG_OFF                     0 /* tag offset */
#define TLV_LEN_OFF                     1 /* length offset */
#define TLV_HDR_LEN                     2 /* header length */
#define TLV_BODY_OFF                    2 /* body offset */

#define DOT11_NEIGHBOR_REP_IE_FIXED_LEN 13
#define DOT11_MNG_NEIGHBOR_REP_ID       52 /* 11k & 11v Neighbor report id */

/* Bitmap definitions for cap ie */
#define DOT11_RRM_CAP_LINK              0
#define DOT11_RRM_CAP_NEIGHBOR_REPORT   1
#define DOT11_RRM_CAP_PARALLEL          2
#define DOT11_RRM_CAP_REPEATED          3
#define DOT11_RRM_CAP_BCN_PASSIVE       4
#define DOT11_RRM_CAP_BCN_ACTIVE        5
#define DOT11_RRM_CAP_BCN_TABLE         6
#define DOT11_RRM_CAP_BCN_REP_COND      7
#define DOT11_RRM_CAP_FM                8
#define DOT11_RRM_CAP_CLM               9
#define DOT11_RRM_CAP_NHM               10
#define DOT11_RRM_CAP_SM                11
#define DOT11_RRM_CAP_LCIM              12
#define DOT11_RRM_CAP_LCIA              13
#define DOT11_RRM_CAP_TSCM              14
#define DOT11_RRM_CAP_TTSCM             15
#define DOT11_RRM_CAP_AP_CHANREP        16
#define DOT11_RRM_CAP_RMMIB             17
/* bit18-bit26, not used for RRM_IOVAR */
#define DOT11_RRM_CAP_MPTI              27
#define DOT11_RRM_CAP_NBRTSFO           28
#define DOT11_RRM_CAP_RCPI              29
#define DOT11_RRM_CAP_RSNI              30
#define DOT11_RRM_CAP_BSSAAD            31
#define DOT11_RRM_CAP_BSSAAC            32
#define DOT11_RRM_CAP_AI                33
#define DOT11_RRM_CAP_LAST              34

#define RSN_CAP_MFPR                    0x0040
#define RSN_CAP_MFPC                    0x0080

#define WEP40_KEY_SIZE          5   /* max size of any WEP40 key */
#define WEP40_HEX_KEY_SIZE      10  /* size of WEP40 key in hex. */

#define WEP104_KEY_SIZE         13   /* max size of any WEP104 key */
#define WEP104_HEX_KEY_SIZE     26  /* size of WEP104 key in hex. */

#define WEP152_KEY_SIZE         16   /* max size of any WEP152 key */
#define WEP152_HEX_KEY_SIZE     32  /* size of WEP152 key in hex. */

#ifndef true
#define true (1)
#endif

#ifndef false
#define false (0)
#endif

#ifndef BIT
#define BIT(x) (1 << (x))
#endif

#define ETHER_ISNULLADDR(ea)    ((((const mhd_uint8_t *)(ea))[0] |            \
				  ((const mhd_uint8_t *)(ea))[1] |            \
				  ((const mhd_uint8_t *)(ea))[2] |            \
				  ((const mhd_uint8_t *)(ea))[3] |            \
				  ((const mhd_uint8_t *)(ea))[4] |            \
				  ((const mhd_uint8_t *)(ea))[5]) == 0)

#define MHD_CHAN_DISABLED BIT(0)
#define MHD_CHAN_NO_IR	 BIT(1)
#define MHD_CHAN_RADAR	 BIT(3)
#define MHD_CHAN_NO_HT40PLUS   BIT(4)
#define MHD_CHAN_NO_HT40MINUS  BIT(5)
#define MHD_CHAN_NO_80MHZ BIT(7)
#define MHD_CHAN_NO_160MHZ BIT(8)
#define MHD_CHAN_NO_20MHZ BIT(11)

/* Frame control macros */
#define FC_TYPE_MASK            0xC             /* type mask */
#define FC_TYPE_SHIFT           2               /* type shift */
#define FC_SUBTYPE_MASK         0xF0    /* subtype mask */
#define FC_SUBTYPE_SHIFT        4               /* subtype shift */

/* FC Types */
#define FC_TYPE_MNG                     0               /* management type */
#define FC_TYPE_CTL                     1               /* control type */
#define FC_TYPE_DATA            2               /* data type */

/* Management Subtypes */
#define FC_SUBTYPE_AUTH         11              /* authentication */
#define FC_SUBTYPE_ACTION       13              /* action */

/* Type/Subtype Combos */
#define FC_KIND(t, s)   (((t) << FC_TYPE_SHIFT) | ((s) << FC_SUBTYPE_SHIFT))    /* FC kind */

#define FC_AUTH         FC_KIND(FC_TYPE_MNG, FC_SUBTYPE_AUTH)           /* authentication */
#define FC_ACTION       FC_KIND(FC_TYPE_MNG, FC_SUBTYPE_ACTION)         /* action */

/*
 * Macro for creating country codes according to endianness
 */

#ifdef IL_BIGENDIAN
#define MK_CNTRY(a, b, rev)  (((mhd_uint8_t)(b)) + (((mhd_uint8_t)(a))<<8) + (((mhd_uint16_t)(rev))<<16))
#else /* ifdef IL_BIGENDIAN */
#define MK_CNTRY(a, b, rev)  (((mhd_uint8_t)(a)) + (((mhd_uint8_t)(b))<<8) + (((mhd_uint16_t)(rev))<<16))
#endif /* ifdef IL_BIGENDIAN */

/* Suppress unused parameter warning */
#ifndef UNUSED_PARAMETER
#define UNUSED_PARAMETER(x) ((void)(x))
#endif

/* Suppress unused variable warning */
#ifndef UNUSED_VARIABLE
#define UNUSED_VARIABLE(x) ((void)(x))
#endif


/* Suppress unused variable warning occurring due to an assert which is disabled in release mode */
#ifndef REFERENCE_DEBUG_ONLY_VARIABLE
#define REFERENCE_DEBUG_ONLY_VARIABLE(x) ((void)(x))
#endif

/* Allow functions to be deprecated */
#ifdef __GNUC__
#define DEPRECATE(name)  name __attribute__ ((deprecated))
#else
#define DEPRECATE(name)  deprecated_ ## name
#endif

#ifndef SETBIT


#define  SETBIT(a, i)   (((mhd_uint8_t*)       a)[(mhd_int32_t)(i)/(mhd_int32_t)(NBBY)] |= (mhd_uint8_t)(1<<((i)%NBBY)))
#define  CLRBIT(a, i)   (((mhd_uint8_t*)       a)[(mhd_int32_t)(i)/(mhd_int32_t)(NBBY)] &= (mhd_uint8_t) ~(1<<((i)%NBBY)))
#define  ISSET(a, i)    (((const mhd_uint8_t*) a)[(mhd_int32_t)(i)/(mhd_int32_t)(NBBY)] & (1<<((i)%NBBY)))
#define  ISCLR(a, i)    ((((const mhd_uint8_t*)a)[(mhd_int32_t)(i)/(mhd_int32_t)(NBBY)] & (1<<((i)%NBBY))) == 0)
#endif /* SETBIT */

#define MHD_COUNTRY_DEFAULT     MHD_MK_CNTRY('U', 'S', 0)

#define MHD_MK_CNTRY(a, b, rev)                                 \
	(((mhd_uint8_t)(a)) + (((mhd_uint8_t)(b)) << 8) +        \
	 (((mhd_uint16_t)(rev)) << 16))

#define BUS_FUNCTION_MASK (0x3)  /* Update this if adding functions */

#define MHD_NUMCHANNELS (WL_NUMCHANNELS)


/*  802.11be EHT PHY capabilities */
#define MHD_EHT_PHY_CAP5_PPE_THRESHOLD_PRESENT		0x08

/*  802.11ax HE MAC capabilities */

#define MHD_HE_MAC_CAP0_HTC_HE                     0x01
#define MHD_HE_MAC_CAP0_TWT_REQ                    0x02
#define MHD_HE_MAC_CAP0_TWT_RES                    0x04
#define MHD_HE_MAC_CAP0_MAX_NUM_FRAG_MSDU_64        0xc0

#define MHD_HE_MAC_CAP1_TF_MAC_PAD_DUR_16US         0x08

#define MHD_HE_MAC_CAP2_BSR                        0x08
#define MHD_HE_MAC_CAP2_ACK_EN                     0x80

#define MHD_HE_MAC_CAP3_OMI_CONTROL                0x02
#define MHD_HE_MAC_CAP3_OFDMA_RA                   0x04

#define MHD_HE_MAC_CAP4_AMSDU_IN_AMPDU              0x40

#define MHD_HE_MAC_CAP5_HT_VHT_TRIG_FRAME_RX        0x80

/*  802.11ax HE PHY capabilities */

#define MHD_HE_PHY_CAP0_CHANNEL_WIDTH_SET_40MHZ_IN_2G        0x02
#define MHD_HE_PHY_CAP0_CHANNEL_WIDTH_SET_40MHZ_80MHZ_IN_5G  0x04
#define MHD_HE_PHY_CAP0_CHANNEL_WIDTH_SET_160MHZ_IN_5G       0x08
#define MHD_HE_PHY_CAP0_CHANNEL_WIDTH_SET_80PLUS80_MHZ_IN_5G	0x10

#define MHD_HE_PHY_CAP1_DEVICE_CLASS_A                       0x10
#define MHD_HE_PHY_CAP1_LDPC_CODING_IN_PAYLOAD                0x20

#define MHD_HE_PHY_CAP2_NDP_4x_LTF_AND_3_2US                  0x02

#define MHD_HE_PHY_CAP3_SU_BEAMFORMER                         0x80
#define MHD_HE_PHY_CAP3_DCM_MAX_TX_NSS_2                       0x04
#define MHD_HE_PHY_CAP3_DCM_MAX_RX_NSS_2                       0x20

#define MHD_HE_PHY_CAP4_SU_BEAMFORMEE                          0x01
#define MHD_HE_PHY_CAP4_BEAMFORMEE_MAX_STS_UNDER_80MHZ_8        0x1c
#define MHD_HE_PHY_CAP4_BEAMFORMEE_MAX_STS_ABOVE_80MHZ_8        0xe0

#define MHD_HE_PHY_CAP5_BEAMFORMEE_NUM_SND_DIM_UNDER_80MHZ_2    0x01
#define MHD_HE_PHY_CAP5_BEAMFORMEE_NUM_SND_DIM_ABOVE_80MHZ_2    0x08

#define MHD_HE_PHY_CAP6_CODEBOOK_SIZE_42_SU                    0x01
#define MHD_HE_PHY_CAP6_CODEBOOK_SIZE_75_MU                    0x02
#define MHD_HE_PHY_CAP6_TRIG_SU_BEAMFORMING_FB                 0x04
#define MHD_HE_PHY_CAP6_TRIG_MU_BEAMFORMING_PARTIAL_BW_FB      0x08
#define MHD_HE_PHY_CAP6_TRIG_CQI_FB                            0x10
#define MHD_HE_PHY_CAP6_PPE_THRESHOLD_PRESENT                  0x80

#define MHD_HE_PHY_CAP7_MAX_NC_7                               0x38
#define MHD_HE_PHY_CAP7_POWER_BOOST_FACTOR_SUPP                0x02
#define MHD_HE_PHY_CAP7_HE_SU_MU_PPDU_4XLTF_AND_08_US_GI        0x04

#define MHD_HE_PHY_CAP8_HE_ER_SU_PPDU_4XLTF_AND_08_US_GI        0x01
#define MHD_HE_PHY_CAP8_20MHZ_IN_40MHZ_HE_PPDU_IN_2G            0x02
#define MHD_HE_PHY_CAP8_20MHZ_IN_160MHZ_HE_PPDU                 0x04
#define MHD_HE_PHY_CAP8_80MHZ_IN_160MHZ_HE_PPDU                 0x08

#define MHD_HE_PHY_CAP9_TX_1024_QAM_LESS_THAN_242_TONE_RU        0x04
#define MHD_HE_PHY_CAP9_RX_1024_QAM_LESS_THAN_242_TONE_RU        0x08


#define MHD_HT_CAP_LDPC_CODING    0x0001
#define MHD_HT_CAP_SUP_WIDTH_20_40 0x0002
#define MHD_HT_CAP_SGI_20         0x0020
#define MHD_HT_CAP_SGI_40         0x0040
#define MHD_HT_CAP_TX_STBC        0x0080
#define MHD_HT_CAP_RX_STBC        0x0300
#define MHD_HT_CAP_DSSSCCK40      0x1000

#define MHD_VHT_CAP_MAX_MPDU_LENGTH_11454    0x00000002
#define MHD_VHT_CAP_SUPP_CHAN_WIDTH_160MHZ  0x00000004

#define MHD_VHT_CAP_SHORT_GI_80              0x00000020
#define MHD_VHT_CAP_SHORT_GI_160             0x00000040

#define MHD_VHT_CAP_RXLDPC                   0x00000010
#define MHD_VHT_CAP_TXSTBC                   0x00000080

#define MHD_VHT_CAP_SU_BEAMFORMER_CAPABLE    0x00000800
#define MHD_VHT_CAP_SU_BEAMFORMEE_CAPABLE    0x00001000

#define MHD_VHT_CAP_RX_ANTENNA_PATTERN       0x00010000
#define MHD_VHT_CAP_TX_ANTENNA_PATTERN       0x00020000

#define MHD_VHT_CAP_VHT_LINK_ADAPTATION_VHT_MRQ_MFB \
	0x0c000000

#define MHD_HT_MCS_MASK_LEN 10
#define MHD_HT_MCS_TX_DEFINED 0x01
#define MHD_HT_MAX_AMPDU_64K 3
#define MHD_HT_MPDU_DENSITY_4 5

#define HE_PHY_CAP_160MHZ_SUPPORTED(phy_cap) \
	((phy_cap[0] & MHD_HE_PHY_CAP0_CHANNEL_WIDTH_SET_160MHZ_IN_5G) || \
	(phy_cap[0] & MHD_HE_PHY_CAP0_CHANNEL_WIDTH_SET_80PLUS80_MHZ_IN_5G))

#define HE_PHY_CAP_80P80_SUPPORTED(phy_cap) \
	(phy_cap[0] & \
	MHD_HE_PHY_CAP0_CHANNEL_WIDTH_SET_80PLUS80_MHZ_IN_5G)

#define HE_PHY_CAP_PPE_PRESENT(phy_cap) \
	(phy_cap[6] & \
	MHD_HE_PHY_CAP6_PPE_THRESHOLD_PRESENT)

#define EHT_PHY_CAP_PPE_PRESENT(phy_cap) \
	(phy_cap[5] & \
	MHD_EHT_PHY_CAP5_PPE_THRESHOLD_PRESENT)

#define SSID_NAME_SIZE  (32)
#define HOSTNAME_SIZE   (32)
#define PASSWD_SIZE_MIN  (8)
#define PASSWD_SIZE  (64)
#define MAX_WPAIE_SIZE  (256)

#define WPA_SECURITY                    0x00200000
#define WPA2_SECURITY                   0x00400000
#define WPA3_SECURITY                   0x00800000

#define MHD_CHANSPEC_BAND_MAX 3
#define RRM_CAPABILITIES_LEN            (5)
#define SHA256_ENABLED                  0x0008
#define SHARED_ENABLED                  0x00008000
#define GCMP_256_ENABLED		        0x01000000
#define ENTERPRISE_ENABLED              0x02000000
#define WPS_ENABLED                     0x10000000
#define IBSS_ENABLED                    0x20000000
#define WPA3_OWE                        0x40000000
#define SAE_EXT_KEY_ENABLED             0x04000000

/* SAE password element derivation modes used by sae_pwe. */
#define MHD_SAE_PWE_BOTH                2

#define IPV6_ADDR_LEN 16

#define MDNS_IPV4 0x01
#define MDNS_IPV6 0x10

#define MDNS_FILTER_STR_BUFFER_LEN      64
#define MDNS_FILTER_MAX_ENTRIES         8

#define MHD_COUNTRY_CODE_MAXLEN 4

#define CHECK_BIT(var, pos) ((var) & (1 << (pos)))

enum netchk_return_result {
	NETCHK_R_AP_ACK = 0,
	NETCHK_R_GW_ACK,
	NETCHK_R_DNS_ACK,
	NETCHK_R_OLCHK_ACK,
	NETCHK_R_TCPKA_ACK,
	NETCHK_R_ONGOING = 16,
	NETCHK_R_IP_V6,
	NETCHK_R_HAS_TCPKA,
	NETCHK_R_MAX
};

enum netchk_stats {
	NETCHK_SUCCESS = 0,
	NETCHK_AP_FAIL,
	NETCHK_GW_FAIL,
	NETCHK_DNS_FAIL,
	NETCHK_OLCHK_FAIL,
	NETCHK_TCPKA_FAIL
};

typedef enum {
	MHD_IFTYPE_UNSPECIFIED,
	MHD_IFTYPE_ADHOC,
	MHD_IFTYPE_STATION,
	MHD_IFTYPE_AP,
	MHD_IFTYPE_AP_VLAN,
	MHD_IFTYPE_WDS,
	MHD_IFTYPE_MONITOR,
	MHD_IFTYPE_MESH_POINT,
	MHD_IFTYPE_P2P_CLIENT,
	MHD_IFTYPE_P2P_GO,
	MHD_IFTYPE_P2P_DEVICE,
	MHD_IFTYPE_OCB,
	MHD_IFTYPE_NAN,
	MHD_IFTYPE_MAX
} mhd_iftype_t;

typedef enum {
	NO_POWERSAVE_MODE = 0,
	PM1_POWERSAVE_MODE = 1,
	PM2_POWERSAVE_MODE = 2,
	PSMODE_FORCE_32BIT = 0x7FFFFFFF
} mhd_psmode_t;

typedef enum {
	MPC_MODE0 = 0,
	MPC_MODE1 = 1,
	MPC_MODE2 = 2,
	MPC_MODE_INVALID
} mhd_mpcmode_t;

typedef enum
{
	MHD_PHY_TYPE_11A = 0, // 802.11A PHY type
	MHD_PHY_TYPE_11B, // 802.11B PHY type
	MHD_PHY_TYPE_11G, // 802.11G PHY type
	MHD_PHY_TYPE_11N, // 802.11N PHY type
	MHD_PHY_TYPE_11AC, // 802.11AC PHY type
	MHD_PHY_TYPE_11AX, // 802.11AX PHY type
	MHD_PHY_TYPE_ERR, // Unknown PHY type

	MHD_PHY_TYPE_MAX        // Enum count, used for sanity check.
} mhd_phy_type_t;

/* HOST Radio Resource Management Report Types */
typedef enum
{
	HOST_RRM_CHLOAD_REPORT = 0,
	HOST_RRM_NBR_LIST_REPORT,
	HOST_RRM_BCN_REPORT,
	HOST_LM_REPORT
} mhd_rrm_report_type_t;

/*
 * enum mhd_dfs_state - DFS states for channels
 *
 * Channel states used by the DFS code.
 *
 * @MHD_DFS_USABLE: The channel can be used, but channel availability
 *	check (CAC) must be performed before using it for AP or IBSS.
 * @MHD_DFS_UNAVAILABLE: A radar has been detected on this channel, it
 *	is therefore marked as not available.
 * @MHD_DFS_AVAILABLE: The channel has been CAC checked and is available.
 */
typedef enum {
	MHD_DFS_USABLE,
	MHD_DFS_UNAVAILABLE,
	MHD_DFS_AVAILABLE
} mhd_dfs_state_t;

typedef enum
{
	MHD_MFP_DISABLE = 0,
	MHD_MFP_CAPABLE,
	MHD_MFP_REQUIRED
} mhd_mfp_capability_t;

typedef enum {
	MHD_CHANSPEC_CTL_SB_LLL = 0,
	MHD_CHANSPEC_CTL_SB_LL = MHD_CHANSPEC_CTL_SB_LLL,
	MHD_CHANSPEC_CTL_SB_L = MHD_CHANSPEC_CTL_SB_LLL,
	MHD_CHANSPEC_CTL_SB_LOWER = MHD_CHANSPEC_CTL_SB_LLL,
	MHD_CHANSPEC_CTL_SB_NONE = MHD_CHANSPEC_CTL_SB_LLL,
	MHD_CHANSPEC_CTL_SB_LLU = 1,
	MHD_CHANSPEC_CTL_SB_LU = MHD_CHANSPEC_CTL_SB_LLU,
	MHD_CHANSPEC_CTL_SB_U = MHD_CHANSPEC_CTL_SB_LLU,
	MHD_CHANSPEC_CTL_SB_UPPER = MHD_CHANSPEC_CTL_SB_LLU,
	MHD_CHANSPEC_CTL_SB_LUL = 2,
	MHD_CHANSPEC_CTL_SB_UL = MHD_CHANSPEC_CTL_SB_LUL,
	MHD_CHANSPEC_CTL_SB_LUU = 3,
	MHD_CHANSPEC_CTL_SB_UU = MHD_CHANSPEC_CTL_SB_LUU,
	MHD_CHANSPEC_CTL_SB_ULL = 4,
	MHD_CHANSPEC_CTL_SB_ULU = 5,
	MHD_CHANSPEC_CTL_SB_UUL = 6,
	MHD_CHANSPEC_CTL_SB_UUU = 7
} chanspec_sband_t;

/*
 * Enumeration of 802.11 radio bands
 */
typedef enum {
	MHD_CHANSPEC_BAND_2G = 0,
	MHD_CHANSPEC_BAND_6G = 1,
	MHD_CHANSPEC_BAND_5G = 3,
	MHD_CHANSPEC_BAND_UNKNOWN = 0xFF
} chanspec_band_t;

typedef enum {
	MHD_CHANSPEC_BW_5 = 0,
	MHD_CHANSPEC_BW_10 = 1,
	MHD_CHANSPEC_BW_20 = 2,
	MHD_CHANSPEC_BW_40 = 3,
	MHD_CHANSPEC_BW_80 = 4,
	MHD_CHANSPEC_BW_160 = 5,
	MHD_CHANSPEC_BW_8080 = 6,
	MHD_CHANSPEC_BW_2P5 = 7,
	MHD_CHANSPEC_BW_INVAL = 0xFFFF
} chanspec_bw_t;
typedef enum
{
	MHD_LINK_DOWN = 0,
	MHD_LINK_UP  = 1,
	MHD_LINK_RENEW = 2,
	MHD_LINK_HANDSHAKE_ERR = 3,
	MHD_LINK_MAX
} mhd_link_state_t;

typedef enum
{
	MHD_SECURE_OPEN = 0, // 0 OPEN
	MHD_WPA_PSK_AES, // 1 WPA-PSK AES
	MHD_WPA2_PSK_AES, // 2 WPA2-PSK AES
	MHD_WEP_OPEN, // 3 WEP+OPEN
	MHD_WEP_SHARED, // 4 WEP+SHARE
	MHD_WPA_PSK_TKIP, // 5 WPA-PSK TKIP
	MHD_WPA_PSK_MIXED, // 6 WPA-PSK AES & TKIP MIXED
	MHD_WPA2_PSK_TKIP, // 7 WPA2-PSK TKIP
	MHD_WPA2_PSK_MIXED, // 8 WPA2-PSK AES & TKIP MIXED
	MHD_WPA2_PSK_SHA256, // 9 WPA2-PSK-SHA256
	MHD_WPA3_PSK_SAE, // 10 WPA3-PSK SAE
	MHD_WPA3_PSK_SAE_EXT_KEY, // 11 WPA3 SAE-EXT-KEY
	MHD_WPS_OPEN, // 12 WPS OPEN, NOT supported
	MHD_WPS_AES, // 13 WPS AES, NOT supported
	MHD_IBSS_OPEN, // 14 ADHOC, NOT supported
	MHD_WPA_ENT_AES, // 15 WPA-ENT AES, NOT supported
	MHD_WPA_ENT_TKIP, // 16 WPA-ENT TKIP, NOT supported
	MHD_WPA_ENT_MIXED, // 17 WPA-ENT AES & TKIP MIXED, NOT supported
	MHD_WPA2_ENT_AES, // 18 WPA2-ENT AES, NOT supported
	MHD_WPA2_ENT_TKIP, // 19 WPA2-ENT TKIP, NOT supported
	MHD_WPA2_ENT_MIXED, // 20 WPA2-ENT AES & TKIP MIXED, NOT supported

	MHD_STA_SECURITY_AUTO = 99, // MHD auto select security
	MHD_STA_SECURITY_MAX    // Enum count, used for sanity check.
} mhd_sta_security_t;

typedef enum
{
	MHD_AP_OPEN = 0, // 0 OPEN
	MHD_AP_WPA_AES_PSK, // 1 WPA-PSK AES
	MHD_AP_WPA2_AES_PSK, // 2 WPA2-PSK AES
	MHD_AP_WEP_OPEN, // 3 WEP+OPEN
	MHD_AP_WEP_SHARED, // 4 WEP+SHARE
	MHD_AP_WPA_TKIP_PSK, // 5 WPA-PSK TKIP
	MHD_AP_WPA_MIXED_PSK, // 6 WPA-PSK AES & TKIP MIXED
	MHD_AP_WPA2_TKIP_PSK, // 7 WPA2-PSK TKIP
	MHD_AP_WPA2_MIXED_PSK, // 8 WPA2-PSK AES & TKIP MIXED
	MHD_AP_WPA2_SHA256_PSK, // 9 WPA2-PSK-SHA256
	MHD_AP_WPA3_SAE_PSK, // 10 WPA3-PSK SAE
	MHD_AP_WPA_WPA2_MIXED_PSK, // 11 WPA1/WPA2 MIXED
	MHD_AP_WPA2_WPA3_MIXED_PSK, // 12 WPA2/WPA3 MIXED
	MHD_AP_WPS_OPEN, // 13 WPS OPEN, NOT supported
	MHD_AP_WPS_AES, // 14 WPS AES, NOT supported

	MHD_AP_SECURITY_MAX             // Enum count, used for sanity check.
} mhd_ap_security_t;

/*
 * Enumeration of Wi-Fi security modes
 */
typedef enum
{
	HOST_SECURITY_OPEN		= 0, /**< Open security */
	HOST_SECURITY_WEP_PSK		= WEP_ENABLED, /**< WEP Security with open authentication */
	HOST_SECURITY_WEP_SHARED	= (WEP_ENABLED | SHARED_ENABLED), /**< WEP Security with shared authentication */
	HOST_SECURITY_WPA_TKIP_PSK	= (WPA_SECURITY  | TKIP_ENABLED), /**< WPA Security with TKIP */
	HOST_SECURITY_WPA_AES_PSK	= (WPA_SECURITY  | AES_ENABLED), /**< WPA Security with AES */
	HOST_SECURITY_WPA_MIXED_PSK	= (WPA_SECURITY  | AES_ENABLED | TKIP_ENABLED), /**< WPA PSK Security with AES & TKIP */
	HOST_SECURITY_WPA2_AES_PSK	= (WPA2_SECURITY | AES_ENABLED), /**< WPA2 Security with AES */
	HOST_SECURITY_WPA2_TKIP_PSK	= (WPA2_SECURITY | TKIP_ENABLED), /**< WPA2 Security with TKIP */
	HOST_SECURITY_WPA2_MIXED_PSK	= (WPA2_SECURITY | AES_ENABLED | TKIP_ENABLED), /**< WPA2 Security with AES & TKIP */
	HOST_SECURITY_WPA2_SHA256_PSK	= (WPA2_SECURITY | AES_ENABLED | SHA256_ENABLED), /**< WPA2 Security with SHA256 */
	HOST_SECURITY_WPA2_GCMP_256_PSK = (WPA2_SECURITY | AES_ENABLED | GCMP_256_ENABLED), /**< WPA2 Security with GCMP-256 */
	HOST_SECURITY_WPA3_SAE_PSK	= (WPA3_SECURITY | AES_ENABLED), /**< WPA3 Security with SAE */
	HOST_SECURITY_WPA3_SAE_GCMP_256_PSK = (WPA3_SECURITY | AES_ENABLED | GCMP_256_ENABLED),	/**< WPA3 Security with SAE GCMP-256 */
	HOST_SECURITY_WPA3_OWE		= (WPA3_OWE | AES_ENABLED), /**< WPA3 OWE */
	HOST_SECURITY_WPA3_SAE_EXT_KEY_PSK = (WPA3_SECURITY | AES_ENABLED | SAE_EXT_KEY_ENABLED), /**< WPA3 SAE-EXT-KEY (H2E only, AKM 24) */
	HOST_SECURITY_WPA3_SAE_EXT_KEY_GCMP_256_PSK = (WPA3_SECURITY | AES_ENABLED | SAE_EXT_KEY_ENABLED | GCMP_256_ENABLED), /**< WPA3 SAE-EXT-KEY with GCMP-256 (H2E only, AKM 24) */

	HOST_SECURITY_WPA_WPA2_MIXED	= (WPA_SECURITY | WPA2_SECURITY | AES_ENABLED | TKIP_ENABLED),
	HOST_SECURITY_WPA2_WPA3_MIXED	= (WPA2_SECURITY | WPA3_SECURITY | AES_ENABLED),

	HOST_SECURITY_WPA_TKIP_ENT	= (ENTERPRISE_ENABLED | WPA_SECURITY  | TKIP_ENABLED), /**< WPA Enterprise Security with TKIP */
	HOST_SECURITY_WPA_AES_ENT	= (ENTERPRISE_ENABLED | WPA_SECURITY  | AES_ENABLED), /**< WPA Enterprise Security with AES */
	HOST_SECURITY_WPA_MIXED_ENT	= (ENTERPRISE_ENABLED | WPA_SECURITY  | AES_ENABLED | TKIP_ENABLED), /**< WPA Enterprise Security with AES & TKIP */
	HOST_SECURITY_WPA2_TKIP_ENT	= (ENTERPRISE_ENABLED | WPA2_SECURITY | TKIP_ENABLED), /**< WPA2 Enterprise Security with TKIP */
	HOST_SECURITY_WPA2_AES_ENT	= (ENTERPRISE_ENABLED | WPA2_SECURITY | AES_ENABLED), /**< WPA2 Enterprise Security with AES */
	HOST_SECURITY_WPA2_MIXED_ENT	= (ENTERPRISE_ENABLED | WPA2_SECURITY | AES_ENABLED | TKIP_ENABLED), /**< WPA2 Enterprise Security with AES & TKIP */

	HOST_SECURITY_IBSS_OPEN		= (IBSS_ENABLED), /**< Open security on IBSS ad-hoc network */
	HOST_SECURITY_WPS_OPEN		= (WPS_ENABLED), /**< WPS with open security */
	HOST_SECURITY_WPS_SECURE	= (WPS_ENABLED | AES_ENABLED), /**< WPS with AES security */

	HOST_SECURITY_UNKNOWN		= -1, /**< May be returned by scan function if security is unknown. Do not pass this to the join function! */

	HOST_SECURITY_FORCE_32_BIT	= 0x7fffffff	/**< Exists only to force host_security_t type to 32 bits */
} host_security_t;

typedef mhd_int32_t mhd_ifidx_t;
#define MHD_INVAL_INTERFACE_IDX -1
#define MHD_P2P_INTERFACE_IDX 2

/*
 * Enumeration of methods of scanning
 */
typedef enum
{
	HOST_SCAN_TYPE_ACTIVE                   = 0x00, /* < Actively scan a network by sending 802.11 probe(s) */
	HOST_SCAN_TYPE_PASSIVE                  = 0x01, /* < Passively scan a network by listening for beacons from APs */
	HOST_SCAN_TYPE_PROHIBITED_CHANNELS      = 0x04  /* < Passively scan on channels not enabled by the country code */
} host_scan_type_t;

/*
 * Enumeration of network types
 */
typedef enum
{
	HOST_BSS_TYPE_INFRASTRUCTURE    = 0, /* < Denotes infrastructure network */
	HOST_BSS_TYPE_ADHOC             = 1, /* < Denotes an 802.11 ad-hoc IBSS network */
	HOST_BSS_TYPE_ANY               = 2, /* < Denotes either infrastructure or ad-hoc network */

	HOST_BSS_TYPE_UNKNOWN           = -1 /* < May be returned by scan function if BSS type is unknown. Do not pass this to the Join function */
} host_bss_type_t;

/*
 * Enumeration of antenna selection options
 */
typedef enum
{
	HOST_ANTENNA_1          = 0, /* < Denotes antenna 1 */
	HOST_ANTENNA_2          = 1, /* < Denotes antenna 2 */
	HOST_ANTENNA_AUTO       = 3  /* < Denotes auto diversity, the best antenna is automatically selected */
} host_antenna_t;

/*
 * Enumeration of applicable packet mask bits for custom Information Elements (IEs)
 */
typedef enum
{
	VENDOR_IE_BEACON                = 0x1, /* < Denotes beacon packet */
	VENDOR_IE_PROBE_RESPONSE        = 0x2, /* < Denotes probe response packet */
	VENDOR_IE_ASSOC_RESPONSE        = 0x4, /* < Denotes association response packet */
	VENDOR_IE_AUTH_RESPONSE         = 0x8, /* < Denotes authentication response packet */
	VENDOR_IE_PROBE_REQUEST         = 0x10, /* < Denotes probe request packet */
	VENDOR_IE_ASSOC_REQUEST         = 0x20, /* < Denotes association request packet */
	VENDOR_IE_CUSTOM                = 0x100 /* < Denotes a custom IE identifier */
} host_ie_packet_flag_t;

/*
 * Enumeration of custom IE management actions
 */
typedef enum
{
	HOST_ADD_CUSTOM_IE, /* < Add a custom IE */
	HOST_REMOVE_CUSTOM_IE   /* < Remove a custom IE */
} host_custom_ie_action_t;

typedef enum mhd_wmm_ac
{
	MHD_WMM_AC_BE = 0, /* < Best Effort */
	MHD_WMM_AC_BK = 1, /* < Background */
	MHD_WMM_AC_VI = 2, /* < Video */
	MHD_WMM_AC_VO = 3, /* < Voice */
	MHD_WMM_AC_MAX = 4
} host_qos_access_category_t;

/*
 * Enumeration of IP header Type of Service (TOS) values, which map to 802.11 QoS traffic classes
 */
typedef enum
{
	TOS_VO7 = 7, /* < 0xE0, 111 0  0000 (7)  AC_VO tos/dscp values */
	TOS_VO  = 6, /* < 0xD0, 110 0  0000 (6)  AC_VO */
	TOS_VI  = 5, /* < 0xA0, 101 0  0000 (5)  AC_VI */
	TOS_VI4 = 4, /* < 0x80, 100 0  0000 (4)  AC_VI */
	TOS_BE  = 0, /* < 0x00, 000 0  0000 (0)  AC_BE */
	TOS_EE  = 3, /* < 0x60, 011 0  0000 (3)  AC_BE */
	TOS_BK  = 1, /* < 0x20, 001 0  0000 (1)  AC_BK */
	TOS_LE  = 2, /* < 0x40, 010 0  0000 (2)  AC_BK */
} host_ip_header_tos_t;

/*
 * Enumeration of listen interval time unit types
 */
typedef enum
{
	HOST_LISTEN_INTERVAL_TIME_UNIT_BEACON, /* < Time units specified in beacon periods */
	HOST_LISTEN_INTERVAL_TIME_UNIT_DTIM     /* < Time units specified in DTIM periods */
} host_listen_interval_time_unit_t;

/*
 * Enumeration of packet filter modes
 */
typedef enum
{
	HOST_PACKET_FILTER_MODE_FORWARD = 1, /* < Packet filter engine forwards matching packets, discards non-matching packets */
	HOST_PACKET_FILTER_MODE_DISCARD = 0, /* < Packet filter engine discards matching packets, forwards non-matching packets */
} host_packet_filter_mode_t;

/*
 * Enumeration of packet filter rules
 */
typedef enum
{
	HOST_PACKET_FILTER_RULE_POSITIVE_MATCHING = 0, /* < Specifies that a filter should match a given pattern */
	HOST_PACKET_FILTER_RULE_NEGATIVE_MATCHING = 1   /* < Specifies that a filter should NOT match a given pattern */
} host_packet_filter_rule_t;

typedef enum
{
	HOST_SCAN_INCOMPLETE,
	HOST_SCAN_COMPLETED,
	HOST_SCAN_ABORTED
} host_scan_status_t;

/* List of HT modes supported */
typedef enum
{
	HOST_HT_MODE_HT20       = 0, /* < HT20 mode is set on the band */
	HOST_HT_MODE_HT40       = 1, /* < HT40 mode is set on the band */
	HOST_HT_MODE_HT_MIX     = 2     /* < HT20 mode is set for 2.4 band and HT40 is set for 5 GHz band */
} host_ht_mode_t;

typedef enum
{
	HOST_11N_SUPPORT_DISABLED = 0,
	HOST_11N_SUPPORT_ENABLED  = 1
} host_11n_support_t;

/* 802.11 Information Element Identification Numbers (as per section 8.4.2.1 of 802.11-2012) */
typedef enum
{
	DOT11_IE_ID_SSID                                        = 0,
	DOT11_IE_ID_SUPPORTED_RATES                             = 1,
	DOT11_IE_ID_FH_PARAMETER_SET                            = 2,
	DOT11_IE_ID_DSSS_PARAMETER_SET                          = 3,
	DOT11_IE_ID_CF_PARAMETER_SET                            = 4,
	DOT11_IE_ID_TIM                                         = 5,
	DOT11_IE_ID_IBSS_PARAMETER_SET                          = 6,
	DOT11_IE_ID_COUNTRY                                     = 7,
	DOT11_IE_ID_HOPPING_PATTERN_PARAMETERS                  = 8,
	DOT11_IE_ID_HOPPING_PATTERN_TABLE                       = 9,
	DOT11_IE_ID_REQUEST                                     = 10,
	DOT11_IE_ID_BSS_LOAD                                    = 11,
	DOT11_IE_ID_EDCA_PARAMETER_SET                          = 12,
	DOT11_IE_ID_TSPEC                                       = 13,
	DOT11_IE_ID_TCLAS                                       = 14,
	DOT11_IE_ID_SCHEDULE                                    = 15,
	DOT11_IE_ID_CHALLENGE_TEXT                              = 16,
	/* 17-31 Reserved */
	DOT11_IE_ID_POWER_CONSTRAINT                            = 32,
	DOT11_IE_ID_POWER_CAPABILITY                            = 33,
	DOT11_IE_ID_TPC_REQUEST                                 = 34,
	DOT11_IE_ID_TPC_REPORT                                  = 35,
	DOT11_IE_ID_SUPPORTED_CHANNELS                          = 36,
	DOT11_IE_ID_CHANNEL_SWITCH_ANNOUNCEMENT                 = 37,
	DOT11_IE_ID_MEASUREMENT_REQUEST                         = 38,
	DOT11_IE_ID_MEASUREMENT_REPORT                          = 39,
	DOT11_IE_ID_QUIET                                       = 40,
	DOT11_IE_ID_IBSS_DFS                                    = 41,
	DOT11_IE_ID_ERP                                         = 42,
	DOT11_IE_ID_TS_DELAY                                    = 43,
	DOT11_IE_ID_TCLAS_PROCESSING                            = 44,
	DOT11_IE_ID_HT_CAPABILITIES                             = 45,
	DOT11_IE_ID_QOS_CAPABILITY                              = 46,
	/* 47 Reserved */
	DOT11_IE_ID_RSN                                         = 48,
	/* 49 Reserved */
	DOT11_IE_ID_EXTENDED_SUPPORTED_RATES                    = 50,
	DOT11_IE_ID_AP_CHANNEL_REPORT                           = 51,
	DOT11_IE_ID_NEIGHBOR_REPORT                             = 52,
	DOT11_IE_ID_RCPI                                        = 53,
	DOT11_IE_ID_MOBILITY_DOMAIN                             = 54,
	DOT11_IE_ID_FAST_BSS_TRANSITION                         = 55,
	DOT11_IE_ID_TIMEOUT_INTERVAL                            = 56,
	DOT11_IE_ID_RIC_DATA                                    = 57,
	DOT11_IE_ID_DSE_REGISTERED_LOCATION                     = 58,
	DOT11_IE_ID_SUPPORTED_OPERATING_CLASSES                 = 59,
	DOT11_IE_ID_EXTENDED_CHANNEL_SWITCH_ANNOUNCEMENT        = 60,
	DOT11_IE_ID_HT_OPERATION                                = 61,
	DOT11_IE_ID_SECONDARY_CHANNEL_OFFSET                    = 62,
	DOT11_IE_ID_BSS_AVERAGE_ACCESS_DELAY                    = 63,
	DOT11_IE_ID_ANTENNA                                     = 64,
	DOT11_IE_ID_RSNI                                        = 65,
	DOT11_IE_ID_MEASUREMENT_PILOT_TRANSMISSION              = 66,
	DOT11_IE_ID_BSS_AVAILABLE_ADMISSION_CAPACITY            = 67,
	DOT11_IE_ID_BSS_AC_ACCESS_DELAY                         = 68,
	DOT11_IE_ID_TIME_ADVERTISEMENT                          = 69,
	DOT11_IE_ID_RM_ENABLED_CAPABILITIES                     = 70,
	DOT11_IE_ID_MULTIPLE_BSSID                              = 71,
	DOT11_IE_ID_20_40_BSS_COEXISTENCE                       = 72,
	DOT11_IE_ID_20_40_BSS_INTOLERANT_CHANNEL_REPORT         = 73,
	DOT11_IE_ID_OVERLAPPING_BSS_SCAN_PARAMETERS             = 74,
	DOT11_IE_ID_RIC_DESCRIPTOR                              = 75,
	DOT11_IE_ID_MANAGEMENT_MIC                              = 76,
	DOT11_IE_ID_EVENT_REQUEST                               = 78,
	DOT11_IE_ID_EVENT_REPORT                                = 79,
	DOT11_IE_ID_DIAGNOSTIC_REQUEST                          = 80,
	DOT11_IE_ID_DIAGNOSTIC_REPORT                           = 81,
	DOT11_IE_ID_LOCATION_PARAMETERS                         = 82,
	DOT11_IE_ID_NONTRANSMITTED_BSSID_CAPABILITY             = 83,
	DOT11_IE_ID_SSID_LIST                                   = 84,
	DOT11_IE_ID_MULTIPLE_BSSID_INDEX                        = 85,
	DOT11_IE_ID_FMS_DESCRIPTOR                              = 86,
	DOT11_IE_ID_FMS_REQUEST                                 = 87,
	DOT11_IE_ID_FMS_RESPONSE                                = 88,
	DOT11_IE_ID_QOS_TRAFFIC_CAPABILITY                      = 89,
	DOT11_IE_ID_BSS_MAX_IDLE_PERIOD                         = 90,
	DOT11_IE_ID_TFS_REQUEST                                 = 91,
	DOT11_IE_ID_TFS_RESPONSE                                = 92,
	DOT11_IE_ID_WNM_SLEEP_MODE                              = 93,
	DOT11_IE_ID_TIM_BROADCAST_REQUEST                       = 94,
	DOT11_IE_ID_TIM_BROADCAST_RESPONSE                      = 95,
	DOT11_IE_ID_COLLOCATED_INTERFERENCE_REPORT              = 96,
	DOT11_IE_ID_CHANNEL_USAGE                               = 97,
	DOT11_IE_ID_TIME_ZONE                                   = 98,
	DOT11_IE_ID_DMS_REQUEST                                 = 99,
	DOT11_IE_ID_DMS_RESPONSE                                = 100,
	DOT11_IE_ID_LINK_IDENTIFIER                             = 101,
	DOT11_IE_ID_WAKEUP_SCHEDULE                             = 102,
	/* 103 Reserved */
	DOT11_IE_ID_CHANNEL_SWITCH_TIMING                       = 104,
	DOT11_IE_ID_PTI_CONTROL                                 = 105,
	DOT11_IE_ID_TPU_BUFFER_STATUS                           = 106,
	DOT11_IE_ID_INTERWORKING                                = 107,
	DOT11_IE_ID_ADVERTISMENT_PROTOCOL                       = 108,
	DOT11_IE_ID_EXPEDITED_BANDWIDTH_REQUEST                 = 109,
	DOT11_IE_ID_QOS_MAP_SET                                 = 110,
	DOT11_IE_ID_ROAMING_CONSORTIUM                          = 111,
	DOT11_IE_ID_EMERGENCY_ALERT_IDENTIFIER                  = 112,
	DOT11_IE_ID_MESH_CONFIGURATION                          = 113,
	DOT11_IE_ID_MESH_ID                                     = 114,
	DOT11_IE_ID_MESH_LINK_METRIC_REPORT                     = 115,
	DOT11_IE_ID_CONGESTION_NOTIFICATION                     = 116,
	DOT11_IE_ID_MESH_PEERING_MANAGEMENT                     = 117,
	DOT11_IE_ID_MESH_CHANNEL_SWITCH_PARAMETERS              = 118,
	DOT11_IE_ID_MESH_AWAKE_WINDOW                           = 119,
	DOT11_IE_ID_BEACON_TIMING                               = 120,
	DOT11_IE_ID_MCCAOP_SETUP_REQUEST                        = 121,
	DOT11_IE_ID_MCCAOP_SETUP_REPLY                          = 122,
	DOT11_IE_ID_MCCAOP_ADVERTISMENT                         = 123,
	DOT11_IE_ID_MCCAOP_TEARDOWN                             = 124,
	DOT11_IE_ID_GANN                                        = 125,
	DOT11_IE_ID_RANN                                        = 126,
	DOT11_IE_ID_EXTENDED_CAPABILITIES                       = 127,
	/* 128-129 Reserved */
	DOT11_IE_ID_PREQ                                        = 130,
	DOT11_IE_ID_PREP                                        = 131,
	DOT11_IE_ID_PERR                                        = 132,
	/* 133-136 Reserved */
	DOT11_IE_ID_PXU                                         = 137,
	DOT11_IE_ID_PXUC                                        = 138,
	DOT11_IE_ID_AUTHENTICATED_MESH_PEERING_EXCHANGE         = 139,
	DOT11_IE_ID_MIC                                         = 140,
	DOT11_IE_ID_DESTINATION_URI                             = 141,
	DOT11_IE_ID_U_APSD_COEXISTENCE                          = 142,
	/* 143-173 Reserved */
	DOT11_IE_ID_MCCAOP_ADVERTISMENT_OVERVIEW                = 174,
	/* 175-220 Reserved */
	DOT11_IE_ID_VENDOR_SPECIFIC                             = 221,
	/* 222-255 Reserved */
} dot11_ie_id_t;

/* Protected Management Frame Capability */
typedef enum
{
	MFP_NONE = 0,
	MFP_CAPABLE,
	MFP_REQUIRED
} mfp_capability_t;

/*
 * I/O State Values
 */
typedef enum
{
	MHD_ACTIVE_LOW = 0,
	MHD_ACTIVE_HIGH = 1
} mhd_io_state_t;

/*
 * Enumeration of Dot11 Reason Codes
 */
typedef enum
{
	MHD_DOT11_RC_RESERVED           = 0, /* < Reserved */
	MHD_DOT11_RC_UNSPECIFIED        = 1  /* < Unspecified */
} mhd_dot11_reason_code_t;

/*
 * Transfer direction for the HOST platform bus interface
 */
typedef enum
{
	/* If updating this enum, the bus_direction_mapping variable will also need to be updated */
	BUS_READ,
	BUS_WRITE
} mhd_bus_transfer_direction_t;


typedef enum
{
	MHD_COUNTRY_UNITED_STATES = MHD_MK_CNTRY('U', 'S', 999), /* US United_States */
	MHD_COUNTRY_EUROPE        = MHD_MK_CNTRY('E', 'U', 999), /* EU Europe */
	MHD_COUNTRY_AUSTRALIA     = MHD_MK_CNTRY('A', 'U', 999), /* AU Australia */
	MHD_COUNTRY_WORLD_WIDE    = MHD_MK_CNTRY('W', 'W', 999), /* WW World_Wide */
} mhd_country_code_t;


//mhd_bus_function_t was moved from mhd_bus_common.h
typedef enum
{
	BUS_FUNCTION       = 0,
	BACKPLANE_FUNCTION = 1,
	WLAN_FUNCTION      = 2
} mhd_bus_function_t;


typedef enum {
	SCAN_STATE_STARTED   = 0,
	SCAN_STATE_RUNNING   = 1,
	SCAN_STATE_COMPLETED = 2,
	SCAN_STATE_ABORTED   = 3,
	SCAN_STATE_INVALID   = 4
} mhd_scan_state_t;

#define MHD_INTERNAL_EVLOG_EVENT_DESC_NAME "mhd-evlog-events"
#define MHD_INTERNAL_AP_EVENT_DESC_NAME "mhd-ap-events"
#define MHD_INTERNAL_STA_EVENT_DESC_NAME "mhd-sta-events"

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* __MHD_CONSTANTS_H_INCLUDED__ */
