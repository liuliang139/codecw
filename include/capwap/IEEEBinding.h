/*******************************************************************/
/* File Description: 无线头                                         */
/*用于描述WTP上单个物理射频口（Radio）的完整配置和状态信息             */
/* File Author: liuliang                                           */
/* File date: 2026.3                                               */
/********************************************************************/
#ifndef IEEE_BINDING_H
#define IEEE_BINDING_H

 #include "cw_macro.h"

/* ********* DEFINE ********* */
#define ETH_ALEN 6
/*
* 80211.a = 2
* 80211.b = 1
* 80211.g = 4
* 80211.n = 8
*/
		
#define nl_handle nl_sock
#define nl80211_handle_alloc nl_socket_alloc_cb
#define nl80211_handle_destroy nl_socket_free
		 
#define PHY_NO_STANDARD 0
#define PHY_STANDARD_A 2
#define PHY_STANDARD_B 1
#define PHY_STANDARD_G 4
#define PHY_STANDARD_N 8
#define PHY_ALL_STANDARD 15

#ifndef IFF_LOWER_UP
#define IFF_LOWER_UP   0x10000         /* driver signals L1 up         */
#endif
#ifndef IFF_DORMANT
#define IFF_DORMANT    0x20000         /* driver signals dormant       */
#endif

#ifndef IF_OPER_DORMANT
#define IF_OPER_DORMANT 5
#endif
#ifndef IF_OPER_UP
#define IF_OPER_UP 6
#endif



//Netlink socket
typedef struct nl80211SocketUnit {
	struct nl_sock *nl_sock;
	int nl80211_id;
	
	struct nl_cb *nl_cb;
	struct nl_handle * nl;
	
	int sockNetlink;
	int ioctl_sock;
}nl80211SocketUnit;
extern struct nl80211SocketUnit globalNLSock;

//Max num WTP radio interface
#define WTP_RADIO_MAX 2
//Max num WTP interface for each radio
#define WTP_MAX_INTERFACES 1
//Max num STA for each interface
#define WTP_MAX_STA 3

#define WLAN_CAPABILITY_NUM_FIELDS 16
#define WLAN_KEY_LEN 4
#define WLAN_GROUP_TSC_LEN 6
#define CW_MSG_IEEE_ADD_WLAN_MIN_LEN 23
#define CW_MSG_IEEE_UPDATE_WLAN_MIN_LEN 23
#define CW_MSG_IEEE_STATION_LEN 13

#define MAC80211_BEACON_BODY_MANDATORY_MIN_LEN 12
#define MAC80211_MAX_PROBERESP_LEN 768

#define WTP_NAME_WLAN_PREFIX "WTPWLan"
#define WTP_NAME_WLAN_PREFIX_LEN 7
#define WTP_NAME_WLAN_SUFFIX_LEN 2

/* ++++++++ IE Frame Management ++++++++++ */
#define MGMT_FRAME_FIXED_LEN_BEACON 36
#define MGMT_FRAME_FIXED_LEN_PROBE_RESP 36
#define MGMT_FRAME_FIXED_LEN_AUTH 30
#define MGMT_FRAME_FIXED_LEN_ASSOCIATION 30
#define MGMT_FRAME_IE_FIXED_LEN 2

#define LEN_IE_FRAME_CONTROL 2
#define LEN_IE_DURATION 2
#define LEN_IE_BEACON_INT 2
#define LEN_IE_CAPABILITY 2
#define LEN_IE_LISTEN_INTERVAL 2
#define LEN_IE_SEQ_CTRL 2
#define LEN_IE_TIMESTAMP 8
#define LEN_IE_AUTH_ALG 2
#define LEN_IE_AUTH_TRANS 2
#define LEN_IE_STATUS_CODE 2
#define LEN_IE_REASON_CODE 2
#define LEN_IE_ASSOCIATION_ID 2

#define IE_TYPE_LEN 1
#define IE_SIZE_LEN 1

#define IE_TYPE_SSID 0
#define IE_TYPE_SUPP_RATES 1
#define IE_TYPE_DSSS 3
#define IE_TYPE_ERP 42
#define IE_TYPE_EXT_SUPP_RATES 50
#define IE_TYPE_BSS_MAX_IDLE_PERIOD 90

#define IE_AUTH_OPEN_SYSTEM 0

#define IE_STATUS_CODE_SUCCESS 0
#define IE_STATUS_CODE_FAILURE 1

#define CW_80211_MAX_SUPP_RATES 8

/* ++++++++ IE Frame Data ++++++++++ */
#define DATA_FRAME_FIXED_LEN_ACK 10


typedef enum {
	CW_80211_SUPP_RATES_CONVERT_VALUE_TO_FRAME,
	CW_80211_SUPP_RATES_CONVERT_FRAME_TO_VALUE
}CW80211ConversionRateType;

typedef enum {
	CW_OP_ADD_WLAN,
	CW_OP_DEL_WLAN,
	CW_OP_UPDATE_WLAN
} wlanOperationType;

typedef enum {
	CW_STA_MODE,
	CW_AP_MODE
} wlanModeType;

typedef struct ACInterfaceRequestInfo {
	int radioID;
	int realRadioID;
	//ID assigned by AC
	int wlanID;
		
	int operation;
	
	char * ifName;
	
	//Info Interface
	char capability[WLAN_CAPABILITY_NUM_FIELDS];
	unsigned short int capabilityBit;
	
	//key info not used
	char keyIndex;
	char keyStatus;
	short unsigned int keyLength;
	char key[WLAN_KEY_LEN];
	char groupTSC[WLAN_GROUP_TSC_LEN];
	
	char qos;
	char authType;
	char MACmode;
	char tunnelMode;
	//Elena Agostini: tunnel mode for add wlan
	int frameTunnelMode;
	char suppressSSID;
	char * SSID;

} ACInterfaceRequestInfo;

typedef struct WTPInterfaceInfo {
	//ID assigned by AC
	int wlanID;
	//Real ID assigned by mac80211
	int realWlanID;
	
	//AC or STA
	int typeInterface;
	
	char * ifName;
	
	//Info Interface
	char capability[WLAN_CAPABILITY_NUM_FIELDS];
	unsigned short int capabilityBit;
	
	//key info not used
	char keyIndex;
	char keyStatus;
	short unsigned int keyLength;
	char key[WLAN_KEY_LEN];
	char groupTSC[WLAN_GROUP_TSC_LEN];
	
	char qos;
	char authType;
	char MACmode;
	//Elena Agostini: tunnel mode for add wlan
	int frameTunnelMode;
	char suppressSSID;
	char * SSID;
	char * MACaddr;
	char * BSSID;
	
	//Netlink: Receive frames on each interface
	struct nl_handle *nl_mgmt;
	struct nl_cb *nl_cb;

} WTPInterfaceInfo;

//0,1,2,3,4 ...
#define CW_WTP_DEFAULT_RADIO_CHANNEL 0

typedef struct PhyFrequencyInfoList {
	int frequency;
	int channel;
	int maxTxPower;
} PhyFrequencyInfoList;

typedef struct PhyFrequencyInfo {
	int totChannels;
	PhyFrequencyInfoList * frequencyList;
} PhyFrequencyInfo;

typedef struct WTPSinglePhyInfo {	
	int radioID;
	int realRadioID;

	char * phyName;
	CWBool phyStandard2400MH; //802.11b/g
	CWBool phyStandard5000MH; //802.11a/n
	float * phyMbpsSet;
	char * supportedRates;
	int lenSupportedRates;
	
	CWBool phyHT20;
	CWBool phyHT40;
	//802.11a/b/g/n
	CWBool phyStandardA;
	CWBool phyStandardB;
	CWBool phyStandardG;
	CWBool phyStandardN;
	char phyStandardValue;

	//frequencies
	PhyFrequencyInfo phyFrequencyInfo;
	
	int fragmentationTreshold;
	int rtsThreshold;
	char shortRetry;
	char longRetry;
	int txMSDU;
	int rxMSDU;
	
	int numInterfaces;
	WTPInterfaceInfo interfaces[WTP_MAX_INTERFACES];
	
	WTPInterfaceInfo monitorInterface;
	//Netlink: Receive frames on each interface
	struct nl_handle *nl_beacons;
	struct nl_cb *nl_cb;
	
} WTPSinglePhyInfo;

typedef struct WTPglobalPhyInfo {
	int numPhyActive;
	WTPSinglePhyInfo * singlePhyInfo;
} WTPglobalPhyInfo;


//Only for configure ac message
typedef struct PhyFrequencyInfoConfigureMessage {
	int radioID;
	int firstChannel;
	int totChannels;
	int maxTxPower;
	char * supportedRates;
	int lenSupportedRates;
} PhyFrequencyInfoConfigureMessage;

typedef struct ACWTPSinglePhyInfo {	
	int radioID;
	char * phyName;
	CWBool phyStandard2400MH; //802.11b/g
	CWBool phyStandard5000MH; //802.11a/n
	float * phyMbpsSet;
	CWBool phyHT20;
	CWBool phyHT40;
	CWBool phyStandardA;
	CWBool phyStandardB;
	CWBool phyStandardG;
	CWBool phyStandardN;
	char phyStandardValue;
	
	int numInterfaces;
} ACWTPSinglePhyInfo;

typedef struct ACWTPglobalPhyInfo {
	int numPhyActive;
	ACWTPSinglePhyInfo * singlePhyInfo;
} ACWTPglobalPhyInfo;

typedef enum {
	CW_80211_STA_OFF,
	CW_80211_STA_PROBE,
	CW_80211_STA_AUTH,
	CW_80211_STA_ASSOCIATION,
	CW_80211_STA_DATA
} CW80211StateSTA;

#define CW_WTP_STA_ASSOCIATION_REQUEST_TIMER 10

typedef struct WTPSTAInfo {
	CW80211StateSTA state;
	unsigned char * address;
	short int staAID;
	short int capabilityBit;
	short int listenInterval;
	short int flags;
	
	CWBool radioAdd;
	
	//Phy Attr
	CWBool phyStandard2400MH; //802.11b/g
	CWBool phyStandard5000MH; //802.11a/n
	float * phyMbpsSet;
	char * supportedRates;
	int lenSupportedRates;
	char * extSupportedRates;
	int extSupportedRatesLen;
	
	CWBool phyHT20;
	CWBool phyHT40;
	//802.11a/b/g/n
	CWBool phyStandardA;
	CWBool phyStandardB;
	CWBool phyStandardG;
	CWBool phyStandardN;
	PhyFrequencyInfo phyFrequencyInfo;
	
	CWTimerID staAssociationRequestTimerID;

} WTPSTAInfo;


typedef struct WTPBSSInfo {
	CWBool active;
	
	CWThread threadBSS;
	
	nl80211SocketUnit BSSNLSock;
	
	WTPSinglePhyInfo * phyInfo;
	WTPInterfaceInfo * interfaceInfo;
	
	int numSTAActive;
	WTPSTAInfo * staList;
	
	CWThreadMutex bssMutex;
	CWBool destroyBSS;
	
} WTPBSSInfo;
extern struct WTPBSSInfo ** WTPGlobalBSSList;

/* WUM IEEE 802.11 */
typedef struct WUMWLANCmdParameters {
	int typeCmd;
	int radioID;
	int wlanID;
	int tunnelMode;
	char * ssid;
} WUMWLANCmdParameters;

typedef struct CWFrameProbeRequest {
	short int frameControl;
	short int duration;
	unsigned char DA[ETH_ALEN];
	unsigned char SA[ETH_ALEN];
	unsigned char BSSID[ETH_ALEN];
	short int seqCtrl;
	
	char * SSID;
	
	short int supportedRatesLen;
	char * supportedRates;
	short int extSupportedRatesLen;
	char * extSupportedRates;
	
} CWFrameProbeRequest;

typedef struct CWFrameAuthRequest {
	short int frameControl;
	short int duration;
	unsigned char DA[ETH_ALEN];
	unsigned char SA[ETH_ALEN];
	unsigned char BSSID[ETH_ALEN];
	short int seqCtrl;
	char * SSID;
	
	short int authAlg;
	short int authTransaction;
	short int statusCode;
} CWFrameAuthRequest;

typedef struct CWFrameAuthResponse {
	short int frameControl;
	short int duration;
	unsigned char DA[ETH_ALEN];
	unsigned char SA[ETH_ALEN];
	unsigned char BSSID[ETH_ALEN];
	short int seqCtrl;
	char * SSID;
	
	short int authAlg;
	short int authTransaction;
	short int statusCode;
} CWFrameAuthResponse;

typedef struct CWFrameAssociationRequest {
	short int frameControl;
	short int duration;
	unsigned char DA[ETH_ALEN];
	unsigned char SA[ETH_ALEN];
	unsigned char BSSID[ETH_ALEN];
	short int seqCtrl;
	
	short int capabilityBit;
	short int listenInterval;
	char * SSID;
	short int supportedRatesLen;
	char * supportedRates;
	short int extSupportedRatesLen;
	char * extSupportedRates;

} CWFrameAssociationRequest;

typedef struct CWFrameAssociationResponse {
	short int frameControl;
	short int duration;
	unsigned char DA[ETH_ALEN];
	unsigned char SA[ETH_ALEN];
	unsigned char BSSID[ETH_ALEN];
	short int seqCtrl;
	
	short int capabilityBit;
	short int statusCode;
	short int assID;
	
	short int supportedRatesLen;
	char * supportedRates;

} CWFrameAssociationResponse;

typedef struct CWFrameDeauthDisassociationRequest {
	short int frameControl;
	short int duration;
	unsigned char DA[ETH_ALEN];
	unsigned char SA[ETH_ALEN];
	unsigned char BSSID[ETH_ALEN];
	short int seqCtrl;
	
	short int reasonCode;
	
} CWFrameDeauthDisassociationRequest;

typedef struct CWFrameDataHdr {
	short int frameControl;
	short int duration;
	unsigned char BSSID[ETH_ALEN];
	unsigned char SA[ETH_ALEN];
	unsigned char DA[ETH_ALEN];
	short int seqCtrl; 
} CWFrameDataHdr;

extern int rawInjectSocket;





#endif /* IEEE_BINDING_H */


 