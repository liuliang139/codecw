/*******************************************************************/
/* File Description: CAPWAP协议元素                                */
/* File Author: liuliang                                           */
/* File date: 2026.3                                               */
/********************************************************************/

#ifndef CW_STRUCT_IE_H
#define CW_STRUCT_IE_H


#include "cw_enum.h"
#include "cw_macro.h"
#include "cw_binding.h"
#include "IEEEBinding.h"

struct ac_name_list
{
    char ACName[CW_Board_Data_Max_Len];    //AC名称
    u8   priority;                         //AC优先级
    u32  ipAddr;                           //AC控制IP地址
};


struct radio_info
{
    u8 radioID;   //1 2.4G    2 5G

    /*
        0 1 2 3 4 5 6 7
        +-+-+-+-+-+-+-+-+
        |R|E|X|C|N|G|A|B|
        +-+-+-+-+-+-+-+-+
		
	  E:   An IEEE 802.11be radio.   64   Wi-Fi 7
	  X:   An IEEE 802.11ax radio.   32   Wi-Fi 6
	  C:   An IEEE 802.11ac radio.   16   Wi-Fi 5
      N:   An IEEE 802.11n radio.    8    Wi-Fi 4
      G:   An IEEE 802.11g radio.    4
      A:   An IEEE 802.11a radio.    2
      B:   An IEEE 802.11b radio.    1
    */
    u8  radioType;
	u8  radioState;   //0 – 保留  1 – 开启 2 – 关闭

	//=================AP发送======================
    //6.17.  IEEE 802.11 Supported Rates  Type: 1040 支持的速率，单位是500kbps
    //第0-6位：表示速率值（单位：0.5 Mbps）  第7位：表示是否为基本速率（1=基本速率，0=可选速率）
    int numSupportedRate;
    char supportedRate[8]; //每个速率占用一个字节，最多支持8个速率。

    //6.18.  IEEE 802.11 Tx Power   Type:   1041
    u16 txPower;          //WTP的发射功率，单位是dBm。       100 mW 对应 20 dBm

    //6.19.  IEEE 802.11 Tx Power Level    Type:   1042
    int numTxPowerLevel;  
    u16 txPowerLevel[8];     //WTP支持的发射功率级别，单位是毫瓦 10mW、20mW、30mW、50mW、70mW、100mW.


	//=================AC发送======================
	//6.9.  IEEE 802.11 Multi-Domain Capability  信道信息和最大功率
	u16 firstChannel; //指某个特定频段子带中允许使用的最低信道编号
	u16 numChannels;  //指某个特定频段子带中允许使用的信道数量
	u16 maxTxPower;   //指某个特定频段子带中允许使用的最大发射功率，单位是dBm

	u16 reportInterval; //WTP发送解密错误报告的时间间隔，单位是秒

};


typedef struct {
	int type;
	int value;
} CWMsgElemData;

//Delete Station
typedef struct {
	int radioID;
	unsigned char staAddr[ETH_ALEN];
} CWMsgElemDataDeleteStation;



typedef struct {

	enum {
		CW_WTP_MODEL_NUMBER	= 0,
		CW_WTP_SERIAL_NUMBER	= 1,
		CW_BOARD_ID		= 2,
		CW_BOARD_REVISION	= 3,
	} elemtype;

	int length;
	char data[CW_Board_Data_Max_Len];
} CWWTPBoardDataValue;

//4.6.40.  WTP Board Data -Type: 38
//WTP Board Data 消息要素由WTP 发送给AC，包括目前硬件信息
typedef struct  {
	int vendorId;

	int count;
	CWWTPBoardDataValue boardData[4];
} CWWTPBoardData;



typedef struct {
	int vendorIdentifier;

	enum {
		CW_WTP_HARDWARE_VERSION	= 0,
		CW_WTP_SOFTWARE_VERSION	= 1,
		CW_BOOT_VERSION		= 2,
		CW_OTHER_VERSION		= 3
	} elemtype;

	int length;
	char value[CW_Board_Data_Max_Len];
} DescriptVendor;

//4.6.41.  WTP Descriptor - Type:   39
//WTP Descriptor 消息要素由WTP 发送给AC，包括目前无线电信息和可选的厂商信息
typedef struct {
	char maxRadios;
	char radiosInUse;

	char encryptCount;
	char WBID[CW_WTP_Descriptor_Encrypt_Count];
	u16  encryptCapabilities[CW_WTP_Descriptor_Encrypt_Count];

	char descriptVendorCount;
	DescriptVendor descriptVendor[4];

} CWWTPDescriptor;








typedef struct {
	int ACIPv4ListCount;
	int *ACIPv4List;	
}ACIPv4ListValues;

typedef struct {
	int ACIPv6ListCount;
	struct in6_addr *ACIPv6List;	
}ACIPv6ListValues;


typedef struct {
	CWNetworkLev4Address addr;
	struct sockaddr_in addrIPv4;

	int WTPCount;
} CWProtocolNetworkInterface;

typedef struct {
	int WTPCount;
	struct sockaddr_in addr;
} CWProtocolIPv4NetworkInterface;

typedef struct {
	int WTPCount;
	struct sockaddr_in6 addr;
} CWProtocolIPv6NetworkInterface;

typedef struct {
	int vendorIdentifier;
	// enum {
	// 	CW_AC_HARDWARE_VERSION	= 4,
	// 	CW_AC_SOFTWARE_VERSION	= 5
	// } acVendorType;

	CWVendorType acVendorType;

	int length;
	char value[CW_Board_Data_Max_Len];
} CWACVendorInfoValue;


typedef struct {
	u16 rebootCount;
	u16 ACInitiatedCount;
	u16 linkFailurerCount;
	u16 SWFailureCount;
	u16 HWFailuireCount;
	u16 otherFailureCount;
	u16 unknownFailureCount;
	enum {
		NOT_SUPPORTED=0,
		AC_INITIATED=1,
		LINK_FAILURE=2,
		SW_FAILURE=3,
		HD_FAILURE=4,
		OTHER_FAILURE=5,
		UNKNOWN=255
	}lastFailureType;
}WTPRebootStatisticsInfo;

typedef struct
{
	int radioID;
	int reportInterval;
}WTPDecryptErrorReportValues;

typedef struct
{
	int radiosCount;
	WTPDecryptErrorReportValues *radios;
}WTPDecryptErrorReport;

typedef struct {
	int index;
	char *ACName;
}CWACNameWithIndexValues;

typedef struct {
	int count;
	CWACNameWithIndexValues *ACNameIndex;
}CWACNamesWithIndex;

typedef struct {
	int ID;
	enum {
		CW_802_DOT_11b = 1,
		CW_802_DOT_11a = 2,
		CW_802_DOT_11g = 4,
		CW_802_DOT_11n = 8,
		CW_ALL_RADIO_TYPES = 0x0F
	} type;
} CWRadioInformationValues;

typedef struct {
	int radiosCount;
	CWRadioInformationValues *radios;
} CWRadiosInformation;

typedef enum {
	ENABLED = 1,
	DISABLED = 2
} CWstate;

typedef enum {
	AD_NORMAL = 1,
	AD_RADIO_FAILURE = 2,
	AD_SOFTWARE_FAILURE = 3,
	AD_RADAR_DETECTION = 4
} CWAdminCause;

typedef enum {
	OP_NORMAL = 0,
	OP_RADIO_FAILURE = 1,
	OP_SOFTWARE_FAILURE = 2,
	OP_ADMINISTRATIVELY_SET = 3
} CWOperationalCause;

typedef struct {
	int ID;
	CWstate state;
	CWAdminCause cause;
} CWRadioAdminInfoValues;

typedef struct {
	int radiosCount;
	CWRadioAdminInfoValues *radios;
} CWRadiosAdminInfo;

typedef struct {
	int ID;
	CWstate state;
	CWOperationalCause cause;
} CWRadioOperationalInfoValues;

typedef struct {
	int radiosCount;
	CWRadioOperationalInfoValues *radios;
} CWRadiosOperationalInfo;

typedef struct {
	int ID;
	unsigned char numEntries;
	unsigned char length;
	//CWMACAddress *decryptErrorMACAddressList;
} CWDecryptErrorReportValues;

typedef struct {
	int radiosCount;
	CWDecryptErrorReportValues *radios;
} CWDecryptErrorReportInfo;

typedef struct {
	enum {
		STATISTICS_NOT_SUPPORTED=0,
		SW_FAILURE_TYPE=1,
		HD_FAILURE_TYPE=2,
		OTHER_TYPES=3,
		UNKNOWN_TYPE=255
	}lastFailureType;
	short int resetCount;
	short int SWFailureCount;
	short int HWFailuireCount;
	short int otherFailureCount;
	short int unknownFailureCount;
	short int configUpdateCount;
	short int channelChangeCount;
	short int bandChangeCount;
	short int currentNoiseFloor;
}WTPRadioStatisticsInfo;

typedef struct {
	unsigned int radioID;
	unsigned int radioType;

	//CWList decryptErrorMACAddressList;

	unsigned int reportInterval;
	
	CWstate adminState;
	CWAdminCause adminCause;

	CWstate operationalState;
	CWOperationalCause operationalCause;

	unsigned int TxQueueLevel;
	unsigned int wirelessLinkFramesPerSec;

	WTPRadioStatisticsInfo statistics;	
	
	void* bindingValuesPtr;
	
	WTPSinglePhyInfo gWTPPhyInfo;
	
} CWWTPRadioInfoValues;

typedef struct {
	int radioCount;
	CWWTPRadioInfoValues *radiosInfo;
} CWWTPRadiosInfo;

typedef struct {
	unsigned short vendorPayloadType;
	void *payload;
} CWProtocolVendorSpecificValues;



typedef struct {
	ACIPv4ListValues ACIPv4ListInfo;
	ACIPv6ListValues ACIPv6ListInfo;
	int discoveryTimer;
	int echoRequestTimer;
	int radioOperationalInfoCount;
	CWRadioOperationalInfoValues *radioOperationalInfo;
	WTPDecryptErrorReport radiosDecryptErrorPeriod;
	int idleTimeout;
	int fallback;
	void * bindingValues;
} CWProtocolConfigureResponseValues;

typedef struct {
	void * bindingValues;
	/*Update 2009:
		add new non-binding specific values*/
	void * protocolValues;
} CWProtocolConfigurationUpdateRequestValues;



#endif /* CW_STRUCT_IE_H */

