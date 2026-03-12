/*******************************************************************/
/* File Description: CAPWAP协议宏                                   */
/* File Author: liuliang                                           */
/* File date: 2026.3                                               */
/********************************************************************/
#ifndef CW_MACRO_H
#define CW_MACRO_H

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>

#include "cw_enum.h"


typedef unsigned long long u64;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef signed long long s64;
typedef signed int s32;
typedef signed short  s16;
typedef signed char s8;

typedef int 	CWTimerID;

typedef int     CWThreadId;
typedef pthread_t CWThread;
typedef pthread_mutex_t CWThreadMutex;
typedef pthread_cond_t CWThreadCondition;
typedef pthread_key_t CWThreadSpecific;
typedef pthread_once_t CWThreadOnce;


//net
typedef struct sockaddr_storage CWNetworkLev4Address;

#define	CW_THREAD_RETURN_TYPE			void*

/*  *******************___CONSTANTS___*******************  */

// 协议常量
#define		CW_CONTROL_PORT						5246
#define		CW_DATA_PORT						5247
#define		CW_PROTOCOL_VERSION					0
#define		CW_MAX_SEQ_NUM						255
#define 	CW_MAX_FRAGMENT_ID					65535

#define     CW_TL_BYTES                          4   //Type and Length of a TLV field is 4 byte long
#define     CW_MAX_RADIO_NUM					 2   //wtp最大无线电个数 

#define     MAX_UDP_PACKET_SIZE						65536
#define		CW_IANA_ENTERPRISE_NUMBER				13277	
#define		CW_IANA_ENTERPRISE_NUMBER_VENDOR_IANA	18357
#define 	CW_CONTROL_HEADER_OFFSET_FOR_MSG_ELEMS	3		//Offset "Seq Num" - "Message Elements"


#define CW_MAX_DTLS_HEADER_SIZE 25     // see http://crypto.stanford.edu/~nagendra/papers/dtls.pdf
#define CW_MAX_CAPWAP_HEADER_SIZE 24    // note: this include optional MAC and Wireless field

#define CW_Board_Data_Max_Len 128
#define CW_WTP_Descriptor_Encrypt_Count 16

#define CW_AC_MAX_CTRL_IP_COUNT 2

#define  CW_AC_MAX_VENDOR_INFOS 4
#define  CW_AC_MAX_BACKUP_COUNT 3


//编码
#define CW_MAX_FRAGMENT_NUM 3      //最大分片数，超过这个数则编码失败
#define CW_MAX_MSG_LEN 1400        //每个分片消息的最大长度，应该略小于MTU

//预分配编码内存块
#define CW_PREBUF_COUNT      5          //预分配编码内存块的个数
#define CW_HEAD_BUFFER_LEN   64        //消息头最大长度
#define CW_IE_MAX_NUM        32        //单个消息的最大元素数量
#define CW_IE_BUFFER_LEN     512       //单个元素的最大长度

#define CW_SUB_IE_MAX_NUM     4        //一个元素的最大子元素数量
#define CW_SUB_IE_BUFFER_LEN     256

#define CW_MSG_BUFFER_LEN   (CW_MAX_MSG_LEN * CW_MAX_FRAGMENT_NUM)


/*
 * DTLS_ENABLED DATA hasn't right value
 */
#define 	CLEAR_DATA						2
#define		DTLS_ENABLED_DATA					4
#define		CW_PACKET_PLAIN						0
#define		CW_PACKET_CRYPT						1
#define 	CW_DATA_MSG_FRAME_TYPE					1
#define		CW_DATA_MSG_STATS_TYPE					2
#define     CW_DATA_MSG_FREQ_STATS_TYPE             3 
#define     CW_IEEE_802_3_FRAME_TYPE				4
#define     CW_DATA_MSG_KEEP_ALIVE_TYPE				5
#define     CW_IEEE_802_11_FRAME_TYPE				6



// <TRANSPORT_HEADER_FIELDS>
// CAPWAP version (currently 0)
#define 	CW_TRANSPORT_HEADER_VERSION_START			0
#define 	CW_TRANSPORT_HEADER_VERSION_LEN				4

// Mauro
#define		CW_TRANSPORT_HEADER_TYPE_START				4
#define		CW_TRANSPORT_HEADER_TYPE_LEN				4

// Radio ID number (for WTPs with multiple radios)
#define 	CW_TRANSPORT_HEADER_RID_START				13
#define 	CW_TRANSPORT_HEADER_RID_LEN					5

// Length of CAPWAP tunnel header in 4 byte words 
#define 	CW_TRANSPORT_HEADER_HLEN_START				8
#define 	CW_TRANSPORT_HEADER_HLEN_LEN				5

// Wireless Binding ID
#define 	CW_TRANSPORT_HEADER_WBID_START				18
#define 	CW_TRANSPORT_HEADER_WBID_LEN				5

// Format of the frame
#define 	CW_TRANSPORT_HEADER_T_START				23
#define 	CW_TRANSPORT_HEADER_T_LEN				1

// Is a fragment
#define 	CW_TRANSPORT_HEADER_F_START				24
#define 	CW_TRANSPORT_HEADER_F_LEN				1

// Is NOT the last fragment
#define 	CW_TRANSPORT_HEADER_L_START				25
#define 	CW_TRANSPORT_HEADER_L_LEN				1

// Is the Wireless optional header present
#define 	CW_TRANSPORT_HEADER_W_START				26
#define 	CW_TRANSPORT_HEADER_W_LEN				1

// Is the Radio MAC Address optional field present
#define 	CW_TRANSPORT_HEADER_M_START				27
#define 	CW_TRANSPORT_HEADER_M_LEN				1

// Is the message a keep alive
#define 	CW_TRANSPORT_HEADER_K_START				28
#define 	CW_TRANSPORT_HEADER_K_LEN				1

// Set to 0 in this version of the protocol
#define 	CW_TRANSPORT_HEADER_FLAGS_START				29
#define 	CW_TRANSPORT_HEADER_FLAGS_LEN				3

// ID of the group of fragments
#define 	CW_TRANSPORT_HEADER_FRAGMENT_ID_START			0
#define 	CW_TRANSPORT_HEADER_FRAGMENT_ID_LEN			16

// Position of this fragment in the group 
#define 	CW_TRANSPORT_HEADER_FRAGMENT_OFFSET_START		16
#define 	CW_TRANSPORT_HEADER_FRAGMENT_OFFSET_LEN			13

// Set to 0 in this version of the protocol
#define 	CW_TRANSPORT_HEADER_RESERVED_START			29
#define 	CW_TRANSPORT_HEADER_RESERVED_LEN			3
// </TRANSPORT_HEADER_FIELDS>


/******************** Message Type ********************/
#define		CW_MSG_DISCOVERY_REQUEST			1               //ok
#define		CW_MSG_DISCOVERY_RESPONSE			2               //ok
#define		CW_MSG_JOIN_REQUEST				    3               //ok
#define		CW_MSG_JOIN_RESPONSE				4               //ok
#define		CW_MSG_CONFIG_STATUS_REQUEST		5               //ok
#define		CW_MSG_CONFIG_STATUS_RESPONSE		6               //ok
#define		CW_MSG_CONFIG_UPDATE_REQUEST		7               //ok
#define		CW_MSG_CONFIG_UPDATE_RESPONSE		8               //ok
#define 	CW_MSG_WTP_EVENT_REQUEST			9
#define 	CW_MSG_WTP_EVENT_RESPONSE			10
#define		CW_MSG_CHANGE_STATE_EVENT_REQUEST		11               //ok
#define		CW_MSG_CHANGE_STATE_EVENT_RESPONSE		12               //ok
#define		CW_MSG_ECHO_REQUEST				        13               //ok
#define		CW_MSG_ECHO_RESPONSE				    14               //ok
#define		CW_MSG_IMAGE_DATA_REQUEST			15
#define		CW_MSG_IMAGE_DATA_RESPONSE			16
#define		CW_MSG_RESET_REQUEST				17
#define		CW_MSG_RESET_RESPONSE			18
#define		CW_MSG_PRIMARY_DISCOVERY_REQUEST		19
#define		CW_MSG_PRIMARY_DISCOVERY_RESPONSE		20
#define		CW_MSG_DATA_TRANSFER_REQUEST			21
#define		CW_MSG_DATA_TRANSFER_RESPONSE		22
#define		CW_MSG_CLEAR_CONFIG_REQUEST		23
#define		CW_MSG_CLEAR_CONFIG_RESPONSE		24
#define		CW_MSG_STATION_CONFIG_REQUEST		25
#define		CW_MSG_STATION_CONFIG_RESPONSE	26

// IEEE 802.11 Binding Type
#define		CW_MSG_WLAN_CONFIG_REQUEST		3398913
#define		CW_MSG_WLAN_CONFIG_RESPONSE		3398914


/******************** Message Elements ********************/
#define 	CW_IE_AC_DESCRIPTOR			1
#define 	CW_IE_AC_IPV4_LIST			2
#define 	CW_IE_AC_IPV6_LIST			3
#define 	CW_IE_AC_NAME				4
#define 	CW_IE_AC_NAME_WITH_PRIORITY	5
#define		CW_IE_TIMESTAMP			6
#define		CW_IE_ADD_MAC_ACL			7
#define		CW_IE_ADD_STATION			8
#define 	CW_IE_CW_CONTROL_IPV4_ADDR		10
#define 	CW_IE_CW_CONTROL_IPV6_ADDR		11
#define		CW_IE_CW_TIMERS			12
#define		CW_IE_DATA_TRANSFER_DATA		13
#define		CW_IE_DATA_TRANSFER_MODE		14
#define 	CW_IE_CW_DECRYPT_ER_REPORT		15
#define 	CW_IE_CW_DECRYPT_ER_REPORT_PERIOD	16
#define 	CW_IE_DELETE_MAC_ACL			17
#define 	CW_IE_DELETE_STATION			18
#define 	CW_IE_DISCOVERY_TYPE			20
#define 	CW_IE_DUPLICATE_IPV4_ADDR		21
#define 	CW_IE_DUPLICATE_IPV6_ADDR		22
#define 	CW_IE_IDLE_TIMEOUT			23
#define 	CW_IE_IMAGE_DATA			24
#define 	CW_IE_IMAGE_IDENTIFIER			25
#define 	CW_IE_IMAGE_INFO			26
#define 	CW_IE_INITIATED_DOWNLOAD		27
#define 	CW_IE_LOCATION_DATA			28
#define 	CW_IE_MAX_MSG_LEN			29
/*
 * Add AC local IPv4 Address Msg. Elem.
 */
#define 	CW_IE_LOCAL_IPV4_ADDR			30
#define 	CW_IE_RADIO_ADMIN_STATE		31
#define 	CW_IE_RADIO_OPERAT_STATE		32
#define 	CW_IE_RESULT_CODE			33
#define 	CW_IE_RETURNED_MSG_ELEM		34
#define 	CW_IE_SESSION_ID			35
#define 	CW_IE_STATISTICS_TIMER			36
#define 	CW_IE_VENDOR_SPEC_PAYLOAD_BW		37
#define 	CW_IE_WTP_BOARD_DATA			38
#define 	CW_IE_WTP_DESCRIPTOR			39
#define 	CW_IE_WTP_FALLBACK			40
#define 	CW_IE_WTP_FRAME_TUNNEL_MODE		41
#define 	CW_IE_WTP_MAC_TYPE			44
#define 	CW_IE_WTP_NAME				45
#define 	CW_IE_WTP_OPERAT_STATISTICS		46
#define 	CW_IE_WTP_RADIO_STATISTICS		47
#define 	CW_IE_WTP_REBOOT_STATISTICS		48
#define 	CW_IE_WTP_STATIC_IP			49
/*
 * ECN Support Msg Elem MUST be included in Join Request/Response Messages
 */
#define 	CW_IE_ECN_SUPPORT			53

/*Message type to return a payload together with the configuration update response*/
#define 	CW_IE_VENDOR_SPEC_PAYLOAD		57
#define 	CW_IE_RESULT_CODE_WITH_PAYLOAD		58
#define 	CW_IE_MTU_DISCOVERY_PADDING		59

// IEEE 802.11 Message Element
#define 	CW_IE_80211_ADD_WLAN						1024
#define 	CW_IE_80211_ASSIGNED_WTP_BSSID				1026
#define 	CW_IE_80211_DELETE_WLAN					1027
#define 	CW_IE_80211_MAC_OPERATION					1030
#define 	CW_IE_80211_MULTI_DOMAIN_CAPABILITY		1032
#define 	CW_IE_80211_STATION								1036

#define 	CW_IE_80211_SUPPORTED_RATES				1040       //ok  6.17. IEEE 802.11 Supported Rates
#define 	CW_IE_80211_SUPPORTED_TX_POWER			1041       //ok  6.18.  IEEE 802.11 Tx Power
#define 	CW_IE_80211_SUPPORTED_TX_POWER_LEVEL	1042       //ok  6.19.  IEEE 802.11 Tx Power Level

#define 	CW_IE_80211_UPDATE_WLAN					1044
#define 	CW_IE_80211_WTP_RADIO_INFO			1048    //ok


#define		CW_BUFFER_SIZE					65536
#define     CW_MEMSET(ptr, size)  			memset(ptr, 0, size)
#define     CW_MEMCPY(dst, src, len)   		memcpy(dst, src, len)
#define		CW_REPEAT_FOREVER				while(1)

//malloc
#define	CW_MALLOC_ARRAY(ar_name, ar_size, ar_type, on_err)	{ar_name = (ar_type*) (malloc(sizeof(ar_type) * (ar_size))); if(!(ar_name)) {on_err}}
#define	CW_CALLOC_ARRAY(ar_name, ar_size, ar_type, on_err)	{ar_name = (ar_type*) (calloc((ar_size), sizeof(ar_type))); if(!(ar_name)) {on_err}}


#define CWErrorRaise(code, msg) 		_CWErrorRaise(code, msg, __FILE__, __LINE__)

#define CWSetField32(src,start,len,val)					src |= ((~(0xFFFFFFFF << (len))) & (val)) << (32 - (start) - (len))
#define CWGetField32(src,start,len)					    ((~(0xFFFFFFFF<<(len))) & ((src) >> (32 - (start) - (len))))

#define CW_REWIND_BYTES(buf, bytes, type)				(buf) = (type*)(((char*) (buf)) - bytes)
#define CW_SKIP_BYTES(buf, bytes, type)					(buf) = (type*)(((char*) (buf)) + bytes)
#define CW_SKIP_BITS(buf, bits, type)					(buf) = (type*)(((char*) (buf)) + ((bits) / 8))
#define CW_BYTES_TO_STORE_BITS(bits)					((((bits) % 8) == 0) ? ((bits) / 8) : (((bits) / 8)+1))



#endif /* CW_MACRO_H */


