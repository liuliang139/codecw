/*******************************************************************/
/* File Description: CAPWAP协议结构体                               */
/* File Author: liuliang                                           */
/* File date: 2026.3                                               */
/********************************************************************/

#ifndef __CW_STRUCT_H__
#define __CW_STRUCT_H__

#include "cw_struct_ie.h"


// 回调函数类型定义  void writeLog(char *pFmt,...)
typedef void (*cw_log_callback_t)(char *format, ...);


struct CWData_t
{
    int len;
	char msg[CW_MAX_MSG_LEN];
};

//编码消息入参, 调用者提供内存空间
//编码后返回的消息可能包含一个或多个分片数据
typedef struct {
    int data_msgType;     //消息类型
    int resultCode;       //结果码，0-成功，其他值表示失败的原因

    int fragmentCount;    //分片个数
    struct CWData_t data[CW_MAX_FRAGMENT_NUM]; //每个分片的数据

} CWEncodeBuffer;


typedef struct {
	char RSSI;      //接收信号强度指示，范围通常是 -65 dBm 到 -75 dBm 之间，数值越大（越接近0）表示信号越强。。
	char SNR;       //信噪比，范围通常是 20 dB 到 40 dB 之间，数值越大表示信号质量越好。
	int dataRate;   //数据速率，单位是Mbps，表示当前无线连接的数据传输速率。
} WirelessInfo;

/*
        0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
       |CAPWAP Preamble|  HLEN   |   RID   | WBID    |T|F|L|W|M|K|Flags|
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
       |          Fragment ID          |     Frag Offset         |Rsvd |
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
       |                 (optional) Radio MAC Address                  |
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
       |            (optional) Wireless Specific Information           |
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
       |                        Payload ....                           |
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
//传输头
typedef struct {
	int version;            // CAPWAP协议版本，当前版本为0
	int payloadType;        //0 - CAPWAP Header   1- CAPWAP DTLS Header
	int headlen;            //以4字节为单位的头部长度
	int radioID;            //无线电ID，Radio 1 (RID=1): 2.4GHz WiFi口  Radio 2 (RID=2): 5GHz WiFi口
	int wbid;               //无线绑定标识符，1- IEEE 802.11

	int frameType;              //T:  净荷中传送的帧的格式   0，净荷是IEEE 802.3 帧  1，净荷是IEEE 802.11帧
	int isFragment;			    //F:  Fragment分段，0-不是分段 1-是分段
	int isLast;				    //L:  Last 最后一个分段，0-不是最后一个分段 1-是最后一个分段
	int hasRadioMAC;			//M:  Radio MAC Address  如果存在Radio MAC Address，则设置为1，否则为0
	int hasWireless;			//W:  Wireless  如果存在无线特定信息，则设置为1，否则为0

	int isKeepAlive;			//K:  Keep Alive  如果消息是Keep Alive消息，则设置为1，否则为0
	
	int fragmentID;				//Fragment ID:  分段ID，标识同一消息的不同分段，值相同的分段属于同一消息
	int fragmentOffset;			//Fragment Offset:  分段偏移，值*8

	char macAddress[6];			//可选的Radio MAC地址，长度为6字节，仅当M=1时存在
	WirelessInfo     wireInfo;  //可选的无线特定信息，仅当W=1时存在

} CWTransportHead;

//控制头
typedef struct {
	u32 messageTypeValue;
	u8 seqNum;
	u16 msgElemsLen;
} CWControlHead;


//======================================================================

//通用控制消息指针
typedef struct {
	int data_msgType; 
	int offset;       //tlv总长度
	char *msg; 
} CWProtocolMessage;

//一个消息的编码内存块
typedef struct {
	int data_msgType;         //消息类型
	int offset;               //tlv总长度
	char msg[CW_MSG_BUFFER_LEN];
} CWMsgBuffer;

//一个元素IE的编码内存块
typedef struct {
	int data_msgType;         //消息类型
	int offset;               //tlv总长度
	char msg[CW_IE_BUFFER_LEN];
} CWIeBuffer;


//预分配编码内存块，初始化时分配一次，编码时直接使用，避免频繁分配内存
typedef struct 
{
	char using; //标记是否正在使用，0-未使用 1-正在使用

	//组装使用
	char transHeadBuffer[CW_HEAD_BUFFER_LEN];
	char ctrolHeadBuffer[CW_HEAD_BUFFER_LEN];
	char ieBuffer[CW_IE_MAX_NUM][CW_IE_BUFFER_LEN];     //元素编码使用
	char ieSubBuffer[CW_SUB_IE_MAX_NUM][CW_SUB_IE_BUFFER_LEN];  //子元素编码使用

	char msgBuffer[CW_MSG_BUFFER_LEN]; //消息最终打包使用

} CWPreBuffer;



//======================================================================

//5.1.  Discovery Request Message（发现请求:1）
typedef struct {

	CWTransportHead transportHead;
	CWControlHead controlHead;

	enum {
		CW_MSG_ELEMENT_DISCOVERY_TYPE_BROADCAST = 0,
		CW_MSG_ELEMENT_DISCOVERY_TYPE_CONFIGURED = 1
	} discoveryType;
	
	CWWTPBoardData wtpBoardData;
	CWWTPDescriptor WTPDescriptor;
	CWframeTunnelMode frameTunnelMode;
	CWMACType MACType;

	int radioCount;
	struct radio_info radio[CW_MAX_RADIO_NUM]; //每个无线电口的信息  //1 2.4G    2 5G

	//WTPglobalPhyInfo tmpPhyInfo;  //用于描述WTP上单个物理射频口（Radio）的完整配置和状态信息  
	
} CWDiscoveryRequest;


//5.2.  Discovery Response Message (发现响应:2)
typedef struct {

	CWTransportHead transportHead;
	CWControlHead controlHead;

	int stations;
	int limit;

	int activeWTPs;
	int maxWTPs;

	CWAuthSecurity security;

	int RMACField;
	int DTLSPolicy;

	int vendorInfosCount;
	CWACVendorInfoValue vendorInfo[CW_AC_MAX_VENDOR_INFOS];

	char ACname[CW_Board_Data_Max_Len];

	int ctrlIPCount;                            //AC控制IP地址数量
    u32 ctrlIP[CW_AC_MAX_CTRL_IP_COUNT];        //AC控制IP地址，IPv4格式，4字节
	u32 ctrlIPWtps[CW_AC_MAX_CTRL_IP_COUNT];    //当前ip下的WTP数量

	int radioCount;
	struct radio_info radio[CW_MAX_RADIO_NUM]; //每个无线电口的信息  //1 2.4G    2 5G

} CWDiscoveryResponse;



typedef struct {
	CWDiscoveryResponse ACInfoPtr;
	CWProtocolResultCode code;
	ACIPv4ListValues ACIPv4ListInfo;
	ACIPv6ListValues ACIPv6ListInfo;
	/*
	 * Elena Agostini - 02/2014
	 *
	 * ECN Support Msg Elem MUST be included in Join Request/Response Messages
	 */
	int ECNSupport;
} CWProtocolJoinResponseValues;


#endif /* CW_STRUCT_H */


