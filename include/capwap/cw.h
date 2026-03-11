/*******************************************************************/
/* File Description: CAPWAP数据区                                  */
/* File Author: liuliang                                           */
/* File date: 2026.3                                               */
/********************************************************************/

#ifndef __CW_H__
#define __CW_H__

/*
#include "../include/capwap/cw.h"
*/
#include "cw_encode_arg.h"
#include "cw_func.h"




struct cw_wtp
{
    u16 mtu;             //最大传输单元，单位是字节

    CwWtpDiscoveryType        discoveryType;   //发现类型   1
    char ECN;                //拥塞控制， 0 - Limited ECN Support          1 – Full 和Limited ECN Support

    //板卡信息
    u32 vendorIdentifier;      //供应商标识符
    u32 wtpModelNumber;        //0 - WTP Model Number
    u32 wtpSerialNumber;       //1 - WTP Serial Number
    u32 boardID;               //2 - Board ID
    u32 boardRevision;         //3 - Board Revision
    char macAddress[6];         //4 - Base MAC Address  WTP 的Base MAC 地址
    
    char WTPLocation[CW_Board_Data_Max_Len];        //WTPLocation 位置
    char WTPName[CW_Board_Data_Max_Len];            //WTP名称


    //版本信息
    char hardVer[CW_Board_Data_Max_Len];           //0 - Hardware Version：WTP 硬件版本号必须存在。
    char softVer[CW_Board_Data_Max_Len];           //1 - Active Software Version：WTP 运行的软件
    char bootVer[CW_Board_Data_Max_Len];           //2 - Boot Version：WTP 引导加载程序版本号必须存在。

    char macType;                //MAC Type, 0 - Local MAC, 1 - Split MAC, 2 - Both
    char frameTunnelMode;        //WTP Frame Tunnel Mode 隧道模式目前是L模式:2

    //无线射频能力
    char maxRadios;              //最大无线电数量,  2.4GHz和5GHz各一个无线电口的AP，这个值为2
    char radiosInUse;            //正在使用的无线电数量

    char wbid;                  //无线绑定ID,  IEEE 802.11 绑定（WBID = 1） 

    WirelessInfo wirelessInfo;          //无线信息，包含RSSI、SNR和数据速率等

    //Encryption Capabilities for IEEE 802.11
    /*
    bit 0: WEP-40 加密 (40位WEP)   bit 1: WEP-104 加密 (104位WEP)    
    bit 2: TKIP (临时密钥完整性协议，即WPA1使用的加密协议)   bit 3: CCMP (计数器模式密码块链消息完整码协议，即WPA2使用的AES加密)
    bit 4: WEP-40 广播加密   bit 5: WEP-104 广播加密   bit 6: TKIP 广播加密   bit 7: CCMP 广播加密

    填写示例：
    假设AP支持WPA1(TKIP)和WPA2(CCMP)两种加密：
    比特2(TKIP)设置为1
    比特3(CCMP)设置为1
    */
    u16 encrypCapability; //加密能力

    struct radio_info radios[CW_MAX_RADIO_NUM]; //每个无线电口的信息

    //预配置的AC信息
    char ACNameCFGCount;
    struct ac_name_list ACNameCFGs[CW_AC_MAX_BACKUP_COUNT]; 

};


struct cw_ac
{
    u16 mtu;                    //最大传输单元，单位是字节

    int ctrlIPCount;                            //AC控制IP地址数量
    u32 ctrlIP[CW_AC_MAX_CTRL_IP_COUNT];        //AC控制IP地址

    char ECN;                //拥塞控制， 0 - Limited ECN Support          1 – Full 和Limited ECN Support

    int maxStations; //AC支持的最大Station(手机终端)数量
    int maxAPs;      //AC支持的最大AP数量

    CWAuthSecurity security; //AC 支持的认证证书类型
    u8 rMACField;            //AC 支持CAPWAP 传输首部中可选的Radio MAC Address字段。  1 – 支持
    u8 DTLSPolicy;          //4 AC支持DTLS加密数据通道,  2 AC支持明文数据通道,  6都支持

    //板卡信息
    u32 vendorIdentifier;      //供应商标识符

    //版本信息
    char hardVer[CW_Board_Data_Max_Len];           //0 - Hardware Version： 硬件版本号必须存在。
    char softVer[CW_Board_Data_Max_Len];           //1 - Active Software Version：运行的软件

    char acName[CW_Board_Data_Max_Len];    //主AC名称
    u8   priority;                         //主AC优先级  1最高

    //备AC信息列表，包含备AC名称和优先级
    char backupAcCount;
    struct ac_name_list backupACs[CW_AC_MAX_BACKUP_COUNT]; 

    struct radio_info radios[CW_MAX_RADIO_NUM]; //每个无线电口的信息

    u16 discoveryTimer; //WTP发送Discovery消息的时间间隔，单位是秒
    u16 echoTimer;      //WTP发送Echo Request消息的时间间隔，单位是秒
    int idleTimeout;    //无线客户端（如手机、笔记本）超时时间，单位是秒

    char WTPFallback;   //主AC可用时，WTP是否自动断开它目前连接的AC， 并连接到它的主AC

};


struct cw_root_data 
{
    struct cw_wtp wtp;   
    struct cw_ac ac;

    cw_log_callback_t cwDebugLog;          //日志回调函数指针
    cw_log_callback_t cwErrorLog;          //日志回调函数指针


    CWPreBuffer *preBuf; //预分配编码内存块，初始化时分配一次，编码时直接使用，避免频繁分配内存

};

//调试日志
#define CWDebugLog(fmt, args...) do{\
	printf(fmt, ##args);\
    printf("\n");\
	if(gCw.cwDebugLog){\
		gCw.cwDebugLog(fmt, ##args);\
	}\
}while(0)

#define CWErrorLog(fmt, args...) do{\
	printf(fmt, ##args);\
    printf("\n");\
	if(gCw.cwErrorLog){\
		gCw.cwErrorLog(fmt, ##args);\
	}\
}while(0)

extern struct cw_root_data gCw;

//初始化
CWBool CWInit(cw_log_callback_t cwDebugLog, cw_log_callback_t cwErrorLog);
//初始化WTP
CWBool CWInitWTP(struct cw_wtp *wtp);
CWBool CWInitAC(struct cw_ac *ac);


int CWGetMessageType(char *msg, int len);



#endif /* __CW_H__ */
