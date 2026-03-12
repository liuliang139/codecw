/*******************************************************************/
/* File Description: CAPWAP编码参数                               */
/* File Author: liuliang                                           */
/* File date: 2026.3                                               */
/********************************************************************/

#ifndef CW_ENCODE_ARG_H
#define CW_ENCODE_ARG_H

#include "cw_struct.h"


//Discovery Response
typedef struct 
{
    int activeStations;     //目前AC服务的站(手机终端)数目
    int activeAPs;          //目前AC服务的WTP数目

    u8 radioID[CW_MAX_RADIO_NUM]; //每个无线电口的ID，1:2.4G    2:5G
    u8 radioType[CW_MAX_RADIO_NUM]; //每个无线电口的类型

    int ctrlIPCount;                            //AC控制IP地址数量
    u32 ctrlIP[CW_AC_MAX_CTRL_IP_COUNT];        //AC控制IP地址
    int ctrlWTPCount[CW_AC_MAX_CTRL_IP_COUNT]; //每个控制IP对应的WTP数目

    char acName[CW_Board_Data_Max_Len];    //主AC名称
    u8   priority;                         //主AC优先级  1最高

    char wtpMacFlag; //是否携带WTP的MAC地址，0-不携带，1-携带
    char wtpMac[6]; // WTP的MAC地址

} CWDiscoveryResponseArg;


typedef struct 
{
    u32 ipAddr;          //IP地址
    char sessionID[16]; // sessionID

    char WTPLocation[CW_Board_Data_Max_Len];        //WTP位置
    char WTPName[CW_Board_Data_Max_Len];            //WTP名称

    WirelessInfo wInfo; //无线信息，包含RSSI、SNR和数据速率等

    char wtpMacFlag; //是否携带WTP的MAC地址，0-不携带，1-携带
    char wtpMac[6]; // WTP的MAC地址
}   CWJoinRequestArg;


typedef struct 
{
    char acName[CW_Board_Data_Max_Len];         //AC名称
    
    CWProtocolResultCode  resultCode;       //结果码，0-成功，其他值表示失败的原因

    int activeStations;     //目前AC服务的站(手机终端)数目
    int activeAPs;          //目前AC服务的WTP数目

    u8 radioID[CW_MAX_RADIO_NUM]; //每个无线电口的ID，1:2.4G    2:5G
    u8 radioType[CW_MAX_RADIO_NUM]; //每个无线电口的类型
    
    int ctrlIPCount;                            //AC控制IP地址数量
    u32 ctrlIP[CW_AC_MAX_CTRL_IP_COUNT];        //AC控制IP地址
    int ctrlWTPCount[CW_AC_MAX_CTRL_IP_COUNT]; //每个控制IP对应的WTP数目

    char wtpMacFlag; //是否携带WTP的MAC地址，0-不携带，1-携带
    char wtpMac[6]; // WTP的MAC地址
}CWJoinResponseArg;

typedef struct 
{
    char acName[CW_Board_Data_Max_Len];         //AC名称

    u16 statisticsTimer;                        //WTP 发送统计信息的时间间隔，单位是秒
    WTPRebootStatisticsInfo statistics;         //WTP统计信息

    //配置的AC信息
    char ACNameCFGCount;
    struct ac_name_list ACNameCFGs[CW_AC_MAX_BACKUP_COUNT];
    
    struct wtpRadioInfo radioInfo[CW_MAX_RADIO_NUM]; //每个无线电口的信息  //1:2.4G    2:5G

    WirelessInfo wInfo; //无线信息，包含RSSI、SNR和数据速率等
 
    char wtpMacFlag; //是否携带WTP的MAC地址，0-不携带，1-携带
    char wtpMac[6]; // WTP的MAC地址
}CWConfigureStatusRequestArg;


typedef struct 
{

    //备AC信息列表，包含备AC名称和优先级
    char backupAcCount;
    struct ac_name_list backupACs[CW_AC_MAX_BACKUP_COUNT]; 

    u16 discoveryTimer; //WTP发送Discovery消息的时间间隔，单位是秒
    u16 echoTimer;      //WTP发送Echo Request消息的时间间隔，单位是秒
    int idleTimeout;    //无线客户端（如手机、笔记本）超时时间，单位是秒


    u8 radioID[CW_MAX_RADIO_NUM];
    u16 reportInterval[CW_MAX_RADIO_NUM]; //WTP发送解密错误报告的时间间隔，单位是秒

    char WTPFallback;   //主AC可用时，WTP是否自动断开它目前连接的AC， 并连接到它的主AC
 
    char wtpMacFlag; //是否携带WTP的MAC地址，0-不携带，1-携带
    char wtpMac[6]; // WTP的MAC地址
}CWConfigureStatusResponseArg;

    

//8.4.  Configuration Update Request (配置更新请求 7)
typedef struct 
{
    //4.6.5.  AC Name with Priority -Type: 5
    int change_ACName_count;                //大于0有效
    struct ac_name_list ACNames[CW_AC_MAX_BACKUP_COUNT]; 

    //4.6.6.  AC Timestamp  -Type: 6
    u32 acTimestamp;                        //大于0有效,    从1900年开始的秒数

    //4.6.13.  CAPWAP Timers  -Type: 12     //都大于0有效
    u16 discoveryTimer;                     //WTP发送Discovery消息的时间间隔，单位是秒
    u16 echoTimer;                          //WTP发送Echo Request消息的时间间隔，单位是秒

    //4.6.18.  Decryption Error Report Period -Type: 16
    u8 radioID[CW_MAX_RADIO_NUM];
    u16 DecryptionReportInterval[CW_MAX_RADIO_NUM]; //大于0有效,  WTP发送解密错误报告的时间间隔，单位是秒

    //4.6.24.  Idle Timeout -Type: 23
    int idleTimeout;    //大于0有效,  无线客户端（如手机、笔记本）超时时间，单位是秒

    //4.6.30.  Location Data  -Type: 28
    char locationData[CW_Board_Data_Max_Len];   //大于0有效, 位置信息

    //4.6.33.  Radio Administrative State -Type:   31
    char changeRadioStat[CW_MAX_RADIO_NUM];
    u8  radioState[CW_MAX_RADIO_NUM];           //大于0有效,    0 – 保留  1 – 开启 2 – 关闭

    //4.6.38.  Statistics Timer -  Type: 36
    u16 statisticsTimer;                      //大于0有效,  WTP发送统计信息的时间间隔，单位是秒

    //4.6.42.  WTP Fallback - Type: 40
    char changeWTPFallback;
    char WTPFallback;          //主AC可用时，WTP是否自动断开它目前连接的AC， 并连接到它的主AC， 0-不自动切换，1-自动切换

    //4.6.45.  WTP Name-Type: 45
    char wtpName[CW_Board_Data_Max_Len];     //大于0有效,  WTP名称

    //4.6.39.  Vendor Specific Payload -Type: 37
    int vendorInfoCount;                                      //大于0有效
    CWACVendorInfoValue vendorInfos[CW_AC_MAX_VENDOR_INFOS];  // Vendor Specific

    char wtpMacFlag; //是否携带WTP的MAC地址，0-不携带，1-携带
    char wtpMac[6]; // WTP的MAC地址
}CWConfigUpdateRequestArg;




struct wtpRadioState
{
    u8 radioID;       //1:2.4G    2:5G
    u8 radioState;    //1 – 开启 2 – 关闭    0 – 保留

    enum {
        CW_RADIO_OPERAT_STATE_NORMAL = 0,
        CW_RADIO_OPERAT_STATE_RADIO_FAIL = 1, //无线电设备故障
        CW_RADIO_OPERAT_STATE_SOFT_FAIL = 2,  //软件故障
        CW_RADIO_OPERAT_STATE_ADMIN = 3       //管理设置
    }Cause;
};


//8.6.  Change State Event Request (改变状态事件请求 11)
typedef struct 
{
    struct wtpRadioState radioStat[CW_MAX_RADIO_NUM]; //每个无线电口的状态
    CWProtocolResultCode code; //结果码，0-成功，其他值表示失败的原因

    WirelessInfo wInfo; //无线信息，包含RSSI、SNR和数据速率等
    
}CWChangeStateEventRequestArg;


#endif /* CW_ENCODE_ARG_H */


