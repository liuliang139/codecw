/*******************************************************************/
/* File Description: CAPWAP协议枚举                                 */
/* File Author: liuliang                                           */
/* File date: 2026.3                                               */
/********************************************************************/

#ifndef CW_ENUM_H
#define CW_ENUM_H

typedef enum {
	CW_FALSE = 0,
	CW_TRUE = 1
} CWBool;

typedef enum {
	CW_ENTER_SULKING,
	CW_ENTER_DISCOVERY,
	CW_ENTER_JOIN,
	CW_ENTER_CONFIGURE,
	CW_ENTER_DATA_CHECK,
	CW_ENTER_RUN,
	CW_ENTER_RESET,
	CW_QUIT,
} CWStateTransition;

typedef enum {
	CW_RESERVE = 1,
	CW_LOCAL_BRIDGING = 2,
	CW_802_DOT_3_BRIDGING = 4,
	CW_NATIVE_BRIDGING = 8,
	CW_ALL_ENC = 15
} CWframeTunnelMode;

typedef enum {
	CW_LOCAL_MAC = 0,
	CW_SPLIT_MAC = 1,
	CW_BOTH = 2
} CWMACType;

/*
 * Correct values to save in Discovery Response and Join Response
 * flag Security as described in RFC 5415
 */
typedef enum {
	CW_PRESHARED = 4,
	CW_X509_CERTIFICATE = 2
} CWAuthSecurity;


typedef enum {
	CAPWAP_Header = 0,
	CAPWAP_DTLS_Header = 1
} CWPayloadType;

/*
      0 -   Unknown
      1 -   Static Configuration
      2 -   DHCP
      3 -   DNS
      4 -   AC Referral (used when the AC was configured either through
            the AC IPv4 List or AC IPv6 List message element)
*/
typedef enum {
	CW_WTP_DISCOVERY_TYPE_BROADCAST = 0,
	CW_WTP_DISCOVERY_TYPE_CONFIGURED = 1,
	CW_WTP_DISCOVERY_TYPE_DHCP = 2,
	CW_WTP_DISCOVERY_TYPE_DNS = 3,
	CW_WTP_DISCOVERY_TYPE_AC_REFERRAL = 4
} CwWtpDiscoveryType;


typedef enum {
	CW_SUCCESS = 0,
	CW_ERROR_OUT_OF_MEMORY,
	CW_ERROR_WRONG_ARG,
	CW_ERROR_INTERRUPTED,
	CW_ERROR_NEED_RESOURCE,
	CW_ERROR_COMUNICATING,
	CW_ERROR_CREATING,
	CW_ERROR_GENERAL,
	CW_ERROR_OPERATION_ABORTED,
	CW_ERROR_SENDING,
	CW_ERROR_RECEIVING,
	CW_ERROR_INVALID_FORMAT,
	CW_ERROR_TIME_EXPIRED,
	CW_ERROR_NONE
} CWErrorCode;


typedef enum {
	CW_PROTOCOL_SUCCESS					= 0, //	Success
	CW_PROTOCOL_FAILURE_AC_LIST			= 1, // AC List message MUST be present
	CW_PROTOCOL_SUCCESS_NAT				= 2, // NAT detected
	CW_PROTOCOL_FAILURE					= 3, // unspecified
	CW_PROTOCOL_FAILURE_RES_DEPLETION		= 4, // Resource Depletion
	CW_PROTOCOL_FAILURE_UNKNOWN_SRC			= 5, // Unknown Source
	CW_PROTOCOL_FAILURE_INCORRECT_DATA		= 6, // Incorrect Data
	CW_PROTOCOL_FAILURE_ID_IN_USE			= 7, // Session ID Alreadyin Use
	CW_PROTOCOL_FAILURE_WTP_HW_UNSUPP		= 8, // WTP Hardware not supported
	CW_PROTOCOL_FAILURE_BINDING_UNSUPP		= 9, // Binding not supported
	CW_PROTOCOL_FAILURE_UNABLE_TO_RESET		= 10, // Unable to reset
	CW_PROTOCOL_FAILURE_FIRM_WRT_ERROR		= 11, // Firmware write error
	CW_PROTOCOL_FAILURE_SERVICE_PROVIDED_ANYHOW	= 12, // Unable to apply requested configuration 
	CW_PROTOCOL_FAILURE_SERVICE_NOT_PROVIDED	= 13, // Unable to apply requested configuration
	CW_PROTOCOL_FAILURE_INVALID_CHECKSUM		= 14, // Image Data Error: invalid checksum
	CW_PROTOCOL_FAILURE_INVALID_DATA_LEN		= 15, // Image Data Error: invalid data length
	CW_PROTOCOL_FAILURE_OTHER_ERROR				= 16, // Image Data Error: other error
	CW_PROTOCOL_FAILURE_IMAGE_ALREADY_PRESENT	= 17, // Image Data Error: image already present
	CW_PROTOCOL_FAILURE_INVALID_STATE			= 18, // Message unexpected: invalid in current state
	CW_PROTOCOL_FAILURE_UNRECOGNIZED_REQ		= 19, // Message unexpected: unrecognized request
	CW_PROTOCOL_FAILURE_MISSING_MSG_ELEM		= 20, // Failure: missing mandatory message element
	CW_PROTOCOL_FAILURE_UNRECOGNIZED_MSG_ELEM	= 21  // Failure: unrecognized message element

} CWProtocolResultCode;

typedef enum {

	CW_VENDOR_AC_HARDWARE_VERSION = 4,
	CW_VENDOR_AC_SOFTWARE_VERSION = 5,

	//==============自定义消息从下面开始=================
	CW_VENDOR_SLIENCE_RADIO = 5000,        //无线电静默

	

} CWVendorType;


#endif /* CW_ENUM_H */
