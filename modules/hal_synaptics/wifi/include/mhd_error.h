/*
 * Copyright (c) 2025-2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/* Common header file for all error codes. */
#ifndef __MHD_ERROR_H_INCLUDED__
#define __MHD_ERROR_H_INCLUDED__

#include "mhd_types.h"

#define WLAN_ENUM_OFFSET  (2000)

/*
 * Common result type for HOST functions
 */
typedef enum
{
	/* These Enum result values are returned directly from the WLAN during an ioctl or iovar call.
	 * Values: 2000 - 2099
	 */
	MHD_WLAN_ERROR = 2001, /* < Generic Error */
	MHD_WLAN_BADARG = 2002, /* < Bad Argument */
	MHD_WLAN_BADOPTION = 2003, /* < Bad option */
	MHD_WLAN_NOTUP = 2004, /* < Not up */
	MHD_WLAN_NOTDOWN = 2005, /* < Not down */
	MHD_WLAN_NOTAP = 2006, /* < Not AP */
	MHD_WLAN_NOTSTA = 2007, /* < Not STA */
	MHD_WLAN_BADKEYIDX = 2008, /* < BAD Key Index */
	MHD_WLAN_RADIOOFF = 2009, /* < Radio Off */
	MHD_WLAN_NOTBANDLOCKED = 2010, /* < Not  band locked */
	MHD_WLAN_NOCLK = 2011, /* < No Clock */
	MHD_WLAN_BADRATESET = 2012, /* < BAD Rate valueset */
	MHD_WLAN_BADBAND = 2013, /* < BAD Band */
	MHD_WLAN_BUFTOOSHORT = 2014, /* < Buffer too short */
	MHD_WLAN_BUFTOOLONG = 2015, /* < Buffer too long */
	MHD_WLAN_BUSY = 2016, /* < Busy */
	MHD_WLAN_NOTASSOCIATED = 2017, /* < Not Associated */
	MHD_WLAN_BADSSIDLEN = 2018, /* < Bad SSID len */
	MHD_WLAN_OUTOFRANGECHAN = 2019, /* < Out of Range Channel */
	MHD_WLAN_BADCHAN = 2020, /* < Bad Channel */
	MHD_WLAN_BADADDR = 2021, /* < Bad Address */
	MHD_WLAN_NORESOURCE = 2022, /* < Not Enough Resources */
	MHD_WLAN_UNSUPPORTED = 2023, /* < Unsupported */
	MHD_WLAN_BADLEN = 2024, /* < Bad length */
	MHD_WLAN_NOTREADY = 2025, /* < Not Ready */
	MHD_WLAN_EPERM = 2026, /* < Not Permitted */
	MHD_WLAN_NOMEM = 2027, /* < No Memory */
	MHD_WLAN_ASSOCIATED = 2028, /* < Associated */
	MHD_WLAN_RANGE = 2029, /* < Not In Range */
	MHD_WLAN_NOTFOUND = 2030, /* < Not Found */
	MHD_WLAN_WME_NOT_ENABLED = 2031, /* < WME Not Enabled */
	MHD_WLAN_TSPEC_NOTFOUND = 2032, /* < TSPEC Not Found */
	MHD_WLAN_ACM_NOTSUPPORTED = 2033, /* < ACM Not Supported */
	MHD_WLAN_NOT_WME_ASSOCIATION = 2034, /* < Not WME Association */
	MHD_WLAN_SDIO_ERROR = 2035, /* < SDIO Bus Error */
	MHD_WLAN_WLAN_DOWN = 2036, /* < WLAN Not Accessible */
	MHD_WLAN_BAD_VERSION = 2037, /* < Incorrect version */
	MHD_WLAN_TXFAIL = 2038, /* < TX failure */
	MHD_WLAN_RXFAIL = 2039, /* < RX failure */
	MHD_WLAN_NODEVICE = 2040, /* < Device not present */

#ifdef MHD_SCI_BUS
	/* uses some duplicated values */
	MHD_WLAN_UNFINISHED = 2041, /* < To be finished */
	MHD_WLAN_NONRESIDENT = 2042, /* < access to nonresident overlay */
	MHD_WLAN_DISABLED = 2043, /* < Disabled in this build */
	MHD_SCI_ERROR = 2044,
	MHD_SCI_WAKE_ACK_TIMEOUT = 2045, /* < SOC_WAKE_ACK poll timeout */
	MHD_SCI_HT_AVAIL_TIMEOUT = 2046, /* < HT_AVAIL poll timeout */
#else
	MHD_WLAN_DISABLED = 2047,     /* Disabled in this build */
#endif /* MHD_SCI_BUS */

	MHD_WLAN_NMODE_DISABLED = 2041,     /* NMODE disabled */
	MHD_WLAN_MSCH_DUP_REG = 2042,    /* Duplicate slot registration */
	MHD_WLAN_SCANREJECT = 2043,     /* reject scan request */
	MHD_WLAN_USAGE_ERROR = 2044,     /* WLCMD usage error */
	MHD_WLAN_IOCTL_ERROR = 2045,     /* WLCMD ioctl error */
	MHD_WLAN_SERIAL_PORT_ERR = 2046,     /* RWL serial port error */
	MHD_WLAN_DECERR = 2048,     /* Decrypt error */
	MHD_WLAN_ENCERR = 2049,     /* Encrypt error */
	MHD_WLAN_MICERR = 2050,     /* Integrity/MIC error */
	MHD_WLAN_REPLAY = 2051,     /* Replay */
	MHD_WLAN_IE_NOTFOUND = 2052,     /* IE not found */
	MHD_WLAN_DATA_NOTFOUND = 2053,     /* Complete data not found in buffer */
	MHD_WLAN_NOT_GC = 2054,     /* expecting a group client */
	MHD_WLAN_PRS_REQ_FAILED = 2055,     /* GC presence req failed to sent */
	MHD_WLAN_NO_P2P_SE = 2056,     /* Could not find P2P-Subelement */
	MHD_WLAN_NOA_PND = 2057,     /* NoA pending, CB shuld be NULL */
	MHD_WLAN_FRAG_Q_FAILED = 2058,     /* queueing 80211 frag failedi */
	MHD_WLAN_GET_AF_FAILED = 2059,     /* Get p2p AF pkt failed */
	MHD_WLAN_MSCH_NOTREADY = 2060,     /* scheduler not ready */
	MHD_WLAN_IOV_LAST_CMD = 2061,     /* last batched iov sub-command */
	MHD_WLAN_MINIPMU_CAL_FAIL = 2062,     /* MiniPMU cal failed */
	MHD_WLAN_RCAL_FAIL = 2063,     /* Rcal failed */
	MHD_WLAN_LPF_RCCAL_FAIL = 2064,     /* RCCAL failed */
	MHD_WLAN_DACBUF_RCCAL_FAIL = 2065,     /* RCCAL failed */
	MHD_WLAN_VCOCAL_FAIL = 2066,     /* VCOCAL failed */
	MHD_WLAN_BANDLOCKED = 2067,     /* interface is restricted to a band */
	MHD_WLAN_BAD_IE_DATA = 2068,     /* Recieved ie with invalid/bad data */
	MHD_WLAN_REG_FAILED = 2069,     /* Generic registration failed */
	MHD_WLAN_NOCHAN = 2070,     /* Registration with 0 chans in list */
	MHD_WLAN_PKTTOSS = 2071,     /* Pkt tossed */
	MHD_WLAN_DNGL_DEVRESET = 2072,     /* dongle re-attach during DEVRESET */
	MHD_WLAN_ROAM = 2073,     /* Roam related failures */
	MHD_WLAN_NO_SIG_FILE = 2074,     /* Signature file is missing */

	MHD_SUCCESS = 0, /* < Success */
	MHD_ERROR = -1, /* < Error */
	MHD_TIMEOUT = -2, /* < Timeout */
	MHD_PARTIAL_RESULTS = -3, /* < Partial results */
	MHD_PENDING = -4, /* < Pending */
	MHD_BADARG = -5, /* < Bad Arguments */
	MHD_BADOPTION = -6, /* < Mode not supported */
	MHD_NOMEM = -7, /* < No Memory */
	MHD_UNSUPPORTED = -8, /* < Unsupported function */
	MHD_NOTUP = -9, /* < Interface is not currently Up */
	MHD_UNFINISHED = -10, /* < Operation not finished yet */
	MHD_CONNECTION_LOST = -11, /* < Connection to server lost */
	MHD_NOTFOUND = -12, /* < Item not found */
	MHD_PACKET_BUFFER_CORRUPT = -13, /* < Packet buffer corrupted */
	MHD_ROUTING_ERROR = -14, /* < Routing error */
	MHD_BADVALUE = -15, /* < Bad value */
	MHD_WOULD_BLOCK = -16, /* < Function would block */
	MHD_ABORTED = -17, /* < Operation aborted */
	MHD_CONNECTION_RESET = -18, /* < Connection has been reset */
	MHD_CONNECTION_CLOSED = -19, /* < Connection is closed */
	MHD_NOT_CONNECTED = -20, /* < Connection is not connected */
	MHD_ADDRESS_IN_USE = -21, /* < Address is in use */
	MHD_NORESOURCE = -(MHD_WLAN_NORESOURCE - WLAN_ENUM_OFFSET), /* -22 */
	MHD_ALREADY_CONNECTED = -23, /* < Socket is already connected */
	MHD_BADLEN = -(MHD_WLAN_BADLEN - WLAN_ENUM_OFFSET),                    /* -24 < Bad length */
	MHD_SOCKET_CREATE_FAIL = -25, /* < Socket creation failed */
	MHD_INVALID_SOCKET = -26, /* < Socket is invalid */
	MHD_MEMORY_CORRUPT = -27, /* < Memory is corrupted */
	MHD_UNKNOWN_NETWORK_STACK_ERROR = -28, /* < Unknown network stack error */
	MHD_RANGE = -(MHD_WLAN_RANGE - WLAN_ENUM_OFFSET), /* -29 */
	MHD_STA_JOIN_FAILED = -30, /* < Join failed */
	MHD_INVALID_ADDR = -31, /* < Invalid Addr */
	MHD_BUFTOOSHORT = -32, /* < Buffer too short */
	MHD_BUFTOOLONG = -33, /* < Buffer too long */
	MHD_NOTASSOCIATED = -34, /* < Not Associated */
	MHD_VERSION = -(MHD_WLAN_BAD_VERSION - WLAN_ENUM_OFFSET), /* -37 */
	MHD_USAGE_ERROR = -(MHD_WLAN_USAGE_ERROR - WLAN_ENUM_OFFSET),             /* -44 Usage error */
	MHD_INVALID_INTERFACE = -36, /* < Interface specified in invalid */
	MHD_IOCTL_ERROR = -(MHD_WLAN_IOCTL_ERROR - WLAN_ENUM_OFFSET),         /* -45 WLCMD ioctl error */
	MHD_NO_STORED_AP_IN_DCT = -46, /* < DCT contains no AP credentials */
	MHD_NETWORK_INTERFACE_ERROR = -47, /* < Network interface error */
	MHD_INVALID_KEY = -48, /* < Invalid key */
	MHD_DOES_NOT_EXIST = -49, /* < Does not exist */
	MHD_NOT_AUTHENTICATED = -50, /* < Not authenticated */
	MHD_NOT_KEYED = -51, /* < Not keyed */
	MHD_IOCTL_FAIL = -52, /* < IOCTL fail */
	MHD_BUFFER_UNAVAILABLE_TEMPORARY = -53, /* < Buffer unavailable temporarily */
	MHD_BUFFER_UNAVAILABLE_PERMANENT = -54, /* < Buffer unavailable permanently */
	MHD_WPS_PBC_OVERLAP = -55, /* < WPS PBC overlap */
	MHD_OUT_OF_EVENT_HANDLER_SPACE = -56, /* < Cannot add extra event handler */
	MHD_SEMAPHORE_ERROR = -57, /* < Error manipulating a semaphore */
	MHD_FLOW_CONTROLLED = -58, /* < Packet retrieval cancelled due to flow control */
	MHD_NO_CREDITS = -59, /* < Packet retrieval cancelled due to lack of bus credits */
	MHD_NO_PACKET_TO_SEND = -60, /* < Packet retrieval cancelled due to no pending packets */
	MHD_CORE_CLOCK_NOT_ENABLED = -61, /* < Core disabled due to no clock */
	MHD_CORE_IN_RESET = -62, /* < Core disabled - in reset */
	MHD_BUS_WRITE_REGISTER_ERROR = -63, /* < Error writing to WLAN register */
	MHD_SDIO_BUS_UP_FAIL = -64, /* < SDIO bus failed to come up */
	MHD_JOIN_IN_PROGRESS = -65, /* < Join not finished yet */
	MHD_NETWORK_NOT_FOUND = -66, /* < Specified network was not found */
	MHD_INVALID_JOIN_STATUS = -67, /* < Join status error */
	MHD_UNKNOWN_INTERFACE = -68, /* < Unknown interface specified */
	MHD_SDIO_RX_FAIL = -69, /* < Error during SDIO receive */
	MHD_HWTAG_MISMATCH = -70, /* < Hardware tag header corrupt */
	MHD_RX_BUFFER_ALLOC_FAIL = -71, /* < Failed to allocate a buffer to receive into */
	MHD_BUS_READ_REGISTER_ERROR = -72, /* < Error reading a bus hardware register */
	MHD_THREAD_CREATE_FAILED = -73, /* < Failed to create a new thread */
	MHD_QUEUE_ERROR = -74, /* < Error manipulating a queue */
	MHD_BUFFER_POINTER_MOVE_ERROR = -75, /* < Error moving the current pointer of a packet buffer */
	MHD_BUFFER_SIZE_SET_ERROR = -76, /* < Error setting size of packet buffer */
	MHD_THREAD_STACK_NULL = -77, /* < Null stack pointer passed when non null was required */
	MHD_THREAD_DELETE_FAIL = -78, /* < Error deleting a thread */
	MHD_SLEEP_ERROR = -79, /* < Error sleeping a thread */
	MHD_BUFFER_ALLOC_FAIL = -80, /* < Failed to allocate a packet buffer */
	MHD_NO_PACKET_TO_RECEIVE = -81, /* < No Packets waiting to be received */
	MHD_INTERFACE_NOT_UP = -82, /* < Requested interface is not active */
	MHD_DELAY_TOO_LONG = -83, /* < Requested delay is too long */
	MHD_INVALID_DUTY_CYCLE = -84, /* < Duty cycle is outside limit 0 to 100 */
	MHD_PMK_WRONG_LENGTH = -85, /* < Returned pmk was the wrong length */
	MHD_UNKNOWN_SECURITY_TYPE = -86, /* < AP security type was unknown */
	MHD_WEP_NOT_ALLOWED = -87, /* < AP not allowed to use WEP - it is not secure - use Open instead */
	MHD_WPA_KEYLEN_BAD = -88, /* < WPA / WPA2 key length must be between 8 & 64 bytes */
	MHD_FILTER_NOT_FOUND = -89, /* < Specified filter id not found */
	MHD_SPI_ID_READ_FAIL = -90, /* < Failed to read 0xfeedbead SPI id from chip */
	MHD_SPI_SIZE_MISMATCH = -91, /* < Mismatch in sizes between SPI header and SDPCM header */
	MHD_ADDRESS_ALREADY_REGISTERED = -92, /* < Attempt to register a multicast address twice */
	MHD_SDIO_RETRIES_EXCEEDED = -93, /* < SDIO transfer failed too many times. */
	MHD_NULL_PTR_ARG = -94, /* < Null Pointer argument passed to function. */
	MHD_THREAD_FINISH_FAIL = -95, /* < Error deleting a thread */
	MHD_WAIT_ABORTED = -96, /* < Semaphore/mutex wait has been aborted */
	MHD_SET_BLOCK_ACK_WINDOW_FAIL = -97, /* < Failed to set block ack window */
	MHD_DELAY_TOO_SHORT = -98, /* < Requested delay is too short */
	MHD_WEP_KEYLEN_BAD = -99, /* < WEP / WEP_SHARED key length must be 5 or 13 bytes */
	MHD_HANDLER_ALREADY_REGISTERED = -100, /* < EAPOL handler already registered */
	MHD_AP_ALREADY_UP = -101, /* < Soft AP or P2P group owner already up */
	MHD_EAPOL_KEY_PACKET_M1_TIMEOUT = -102, /* < Timeout occurred while waiting for EAPOL packet M1 from AP */
	MHD_EAPOL_KEY_PACKET_M3_TIMEOUT = -103, /* < Timeout occurred while waiting for EAPOL packet M3 from AP, which may indicate incorrect WPA2/WPA passphrase */
	MHD_EAPOL_KEY_PACKET_G1_TIMEOUT = -104, /* < Timeout occurred while waiting for EAPOL packet G1 from AP */
	MHD_EAPOL_KEY_FAILURE = -105, /* < Unknown failure occurred during the EAPOL key handshake */
	MHD_MALLOC_FAILURE = -106, /* < Memory allocation failure */
	MHD_ACCESS_POINT_NOT_FOUND = -107, /* < Access point not found */
	MHD_RESOURCE_OFFSET_TOO_BIG = -108, /* < Offset past end of resource */
	MHD_RESOURCE_FILE_OPEN_FAIL = -109, /* < Failed to open resource file */
	MHD_RESOURCE_FILE_SEEK_FAIL = -110, /* < Failed to seek to requested offset in resource file */
	MHD_RESOURCE_FILE_READ_FAIL = -111, /* < Failed to read resource file */
	MHD_PLATFORM_UNINITLIASED = -112, /* < Unitialised */
	MHD_PLATFORM_INIT_FAIL = -113, /* < Initialisation failed */
	MHD_PLATFORM_NO_EFFECT = -114, /* < No effect */
	MHD_PLATFORM_FEATURE_DISABLED = -115, /* < Feature disabled */
	MHD_PLATFORM_NO_WLAN_POWER = -116, /* < WLAN core is not powered */
	MHD_PLATFORM_SPI_SLAVE_INVALID_COMMAND = -117, /* < Command is invalid */
	MHD_PLATFORM_SPI_SLAVE_ADDRESS_UNAVAILABLE = -118, /* < Address specified in the command is unavailable */
	MHD_PLATFORM_SPI_SLAVE_LENGTH_MISMATCH = -119, /* < Length specified in the command doesn't match with the actual data length */
	MHD_PLATFORM_SPI_SLAVE_READ_NOT_ALLOWED = -120, /* < Read operation is not allowed for the address specified */
	MHD_PLATFORM_SPI_SLAVE_WRITE_NOT_ALLOWED = -121, /* < Write operation is not allowed for the address specified */
	MHD_PLATFORM_SPI_SLAVE_HARDWARE_ERROR = -122, /* < Hardware error occurred during transfer */
	MHD_TCPIP_INVALID_PACKET = -123, /* < Invalid packet */
	MHD_TCPIP_INVALID_SOCKET = -124, /* < Invalid socket */
	MHD_TCPIP_WAIT_ABORTED = -125, /* < Wait aborted */
	MHD_TCPIP_PORT_UNAVAILABLE = -126, /* < Port unavailable */
	MHD_TCPIP_IN_PROGRESS = -127, /* < Action in progress */
	MHD_TCPIP_IP_ADDRESS_IS_NOT_READY = -128, /* < IP_ADDRESS_IS_NOT_READY */
	MHD_TCPIP_SOCKET_CLOSED = -129, /* < Socket closed */
	MHD_RESULT_FORCE_32_BIT = 0x7FFFFFFE  /* Force enum to be stored in 32 bit variable */
} mhd_result_t;
#endif /* __MHD_ERROR_H_INCLUDED__ */
