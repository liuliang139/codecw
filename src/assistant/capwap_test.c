

#include "../include/assistant/udp_server.h"


//测试函数，组装和解析CAPWAP消息
int capwap_DiscoveryReq_test(udp_server_t* server , struct sockaddr_in* client_addr, socklen_t client_addr_len,
                             CWEncodeBuffer *cwMsg)
{

    WirelessInfo wInfo;
    memset(&wInfo, 0, sizeof(WirelessInfo));
    wInfo.RSSI = -70; //示例值，实际应用中应根据实际无线环境设置
    wInfo.SNR = 30;   //示例值，实际应用中应根据实际无线环境设置
    wInfo.dataRate = 150; //示例值，实际应用中应根据实际无线环境设置
    
    CWEncodeDiscoveryRequest(cwMsg, &wInfo);

    for(int i = 0; i < cwMsg->fragmentCount; i++)
    {
        CWDebugLog("Fragment %d: msgType=%d, resultCode=%d, dataLen=%d", 
                    i, cwMsg->data_msgType, cwMsg->resultCode, cwMsg->data[i].len);

        sendto(server->sockfd, cwMsg->data[i].msg, cwMsg->data[i].len, 0,
                                    (struct sockaddr*)client_addr, client_addr_len);
        
        //测试解码
        CWDiscoveryRequest discoverReq;
        memset(&discoverReq, 0, sizeof(CWDiscoveryRequest));

        int msgType = CWGetMessageType(cwMsg->data[i].msg, cwMsg->data[i].len);
        CWDebugLog("Decoded Message Type: %d", msgType);

        CWDecodeDiscoveryRequestMessage(cwMsg->data[i].msg, cwMsg->data[i].len, &discoverReq);
    }

    return 0;
}


int capwap_DiscoveryRep_test(udp_server_t* server , struct sockaddr_in* client_addr, socklen_t client_addr_len,
                             CWEncodeBuffer *cwMsg)
{
        CWDiscoveryResponseArg arg;
        arg.activeStations = 10;
        arg.activeAPs = 5;
        arg.radioID[0] = 1; // 2.4G
        arg.radioID[1] = 2; // 5G
        arg.radioType[0] = 1; //示例类型
        arg.radioType[1] = 2; //示例类型

        arg.ctrlIPCount = 2;
        arg.ctrlIP[0] = 0xC0A80101; //
        arg.ctrlIP[1] = 0xC0A80102; //
        arg.ctrlWTPCount[0] = 13;
        arg.ctrlWTPCount[1] = 22;

        strcpy(arg.acName, "WKAC one");
        arg.priority = 1; //最高优先级

        arg.wtpMacFlag = 1;
        memcpy(arg.wtpMac, "\x00\x11\x22\x33\x44\x55", 6);

        CWEncodeDiscoveryResponse(cwMsg, &arg);

        for(int i = 0; i < cwMsg->fragmentCount; i++)
        {
            CWDebugLog("Fragment %d: msgType=%d, resultCode=%d, dataLen=%d", 
                        i, cwMsg->data_msgType, cwMsg->resultCode, cwMsg->data[i].len);

            sendto(server->sockfd, cwMsg->data[i].msg, cwMsg->data[i].len, 0,
                                      (struct sockaddr*)client_addr, client_addr_len);

            //测试解码
            CWDiscoveryResponse discoverResp;
            memset(&discoverResp, 0, sizeof(CWDiscoveryResponse));

            int msgType = CWGetMessageType(cwMsg->data[i].msg, cwMsg->data[i].len);
            CWDebugLog("Decoded Message Type: %d", msgType);

            CWDecodeDiscoveryResponseMessage(cwMsg->data[i].msg, cwMsg->data[i].len, &discoverResp);
        }

    return 0;
}



int capwap_JoinReq_test(udp_server_t* server , struct sockaddr_in* client_addr, socklen_t client_addr_len,
                        CWEncodeBuffer *cwMsg)
{
    CWJoinRequestArg arg;
    memset(&arg, 0, sizeof(CWJoinRequestArg));

    arg.ipAddr = 0xC0A80103; //ip
    memcpy(arg.sessionID, "1234567812345678", 16);
    
    strcpy(arg.WTPLocation, "Building A, Floor 1");
    strcpy(arg.WTPName, "WTP-01");

    arg.wInfo.RSSI = -65; //示例值，实际应用中应根据实际无线环境设置
    arg.wInfo.SNR = 25;   //示例值，实际应用中应根据实际无线环境设置
    arg.wInfo.dataRate = 100; //示例值，实际应用中应根据实际无线环境设置

    arg.wtpMacFlag = 1;
    memcpy(arg.wtpMac, "\x00\x11\x22\x33\x44\x55", 6);

    CWEncodeJoinRequest(cwMsg, &arg);

    for(int i = 0; i < cwMsg->fragmentCount; i++)
    {
        CWDebugLog("Fragment %d: msgType=%d, resultCode=%d, dataLen=%d", 
                    i, cwMsg->data_msgType, cwMsg->resultCode, cwMsg->data[i].len);

        sendto(server->sockfd, cwMsg->data[i].msg, cwMsg->data[i].len, 0,
                                    (struct sockaddr*)client_addr, client_addr_len);

        //测试解码
        int msgType = CWGetMessageType(cwMsg->data[i].msg, cwMsg->data[i].len);
        CWDebugLog("Decoded Message Type: %d", msgType);

    }

    return 0;
}




int capwap_JoinResp_test(udp_server_t* server , struct sockaddr_in* client_addr, socklen_t client_addr_len,
                        CWEncodeBuffer *cwMsg)
{
    CWJoinResponseArg arg;
    memset(&arg, 0, sizeof(CWJoinResponseArg));

    strcpy(arg.acName, "WKAC one");

    arg.resultCode = 0; //成功
    arg.activeStations = 1680;
    arg.activeAPs = 52;

    arg.radioID[0] = 1; // 2.4G
    arg.radioID[1] = 2; // 5G
    arg.radioType[0] = 1; //示例类型
    arg.radioType[1] = 2; //示例类型
    arg.ctrlWTPCount[0] = 30; 
    arg.ctrlWTPCount[1] = 22; 

    arg.wtpMacFlag = 1;
    memcpy(arg.wtpMac, "\x00\x11\x22\x33\x44\x55", 6);

    CWEncodeJoinResponse(cwMsg, &arg);

    for(int i = 0; i < cwMsg->fragmentCount; i++)
    {
        CWDebugLog("Fragment %d: msgType=%d, resultCode=%d, dataLen=%d", 
                    i, cwMsg->data_msgType, cwMsg->resultCode, cwMsg->data[i].len);

        sendto(server->sockfd, cwMsg->data[i].msg, cwMsg->data[i].len, 0,
                                    (struct sockaddr*)client_addr, client_addr_len);

        //测试解码
        int msgType = CWGetMessageType(cwMsg->data[i].msg, cwMsg->data[i].len);
        CWDebugLog("Decoded Message Type: %d", msgType);

    }


    return 0;
}




int capwap_ConfigureStatusReq_test(udp_server_t* server , struct sockaddr_in* client_addr, 
                                   socklen_t client_addr_len, CWEncodeBuffer *cwMsg)
{
    CWConfigureStatusRequestArg arg;
    memset(&arg, 0, sizeof(CWConfigureStatusRequestArg));
    strcpy(arg.acName, "WKAC one");

    arg.statisticsTimer = 120; // 120秒发送一次统计信息

    arg.statistics.rebootCount = 100;
    arg.statistics.ACInitiatedCount = 200;
    arg.statistics.linkFailurerCount = 300;
    arg.statistics.SWFailureCount = 400;
    arg.statistics.HWFailuireCount = 500;
    arg.statistics.otherFailureCount = 600;
    arg.statistics.unknownFailureCount = 700;
    arg.statistics.lastFailureType = 1;

    arg.ACNameCFGCount = 2;
    strcpy(arg.ACNameCFGs[0].ACName, "WKAC Backup One");
    arg.ACNameCFGs[0].priority = 11; // 备1
     arg.ACNameCFGs[0].ipAddr = 0xC0A80104; //备1的IP地址

    strcpy(arg.ACNameCFGs[1].ACName, "WKAC Backup Two");
    arg.ACNameCFGs[1].priority = 12; // 备2
    arg.ACNameCFGs[1].ipAddr = 0xC0A80105; //备2的IP地址

    arg.radioInfo[0].radioID = 1; // 2.4G
    arg.radioInfo[0].radioType = 1; //示例类型
    arg.radioInfo[0].radioState = 1; //启用
    arg.radioInfo[0].firstChannel = 1;
    arg.radioInfo[0].numChannels = 3;
    arg.radioInfo[0].maxTxPower = 20;

    arg.radioInfo[0].numSupportedRate = 3;
    arg.radioInfo[0].supportedRate[0] = 0x82; // 6
    arg.radioInfo[0].supportedRate[1] = 0x84; // 12
    arg.radioInfo[0].supportedRate[2] = 0x8B; // 24
    arg.radioInfo[0].txPower = 20;
    arg.radioInfo[0].numTxPowerLevel = 3;
    arg.radioInfo[0].txPowerLevel[0] = 10;
    arg.radioInfo[0].txPowerLevel[1] = 15;
    arg.radioInfo[0].txPowerLevel[2] = 20;

    arg.radioInfo[1].radioID = 2; // 5G
    arg.radioInfo[1].radioType = 2; //示例类型
    arg.radioInfo[1].radioState = 1; //启用
    arg.radioInfo[1].firstChannel = 1;
    arg.radioInfo[1].numChannels = 3;
    arg.radioInfo[1].maxTxPower = 20;

    arg.radioInfo[1].numSupportedRate = 3;
    arg.radioInfo[1].supportedRate[0] = 0x98; // 6
    arg.radioInfo[1].supportedRate[1] = 0xA4; // 12
    arg.radioInfo[1].supportedRate[2] = 0xB0; // 24
    arg.radioInfo[1].txPower = 20;
    arg.radioInfo[1].numTxPowerLevel = 3;
    arg.radioInfo[1].txPowerLevel[0] = 50;
    arg.radioInfo[1].txPowerLevel[1] = 70;
    arg.radioInfo[1].txPowerLevel[2] = 100;

    arg.wInfo.RSSI = -65; //示例值，实际应用中应根据实际无线环境设置
    arg.wInfo.SNR = 25;   //示例值，实际应用中应根据实际无线环境设置
    arg.wInfo.dataRate = 100; //示例值，实际应用中应根据实际无线环境设置

    arg.wtpMacFlag = 1;
    memcpy(arg.wtpMac, "\x00\x11\x22\x33\x44\x55", 6);

    CWEncodeConfigStatusRequest(cwMsg, &arg);

    for(int i = 0; i < cwMsg->fragmentCount; i++)
    {
        CWDebugLog("Fragment %d: msgType=%d, resultCode=%d, dataLen=%d", 
                    i, cwMsg->data_msgType, cwMsg->resultCode, cwMsg->data[i].len);

        sendto(server->sockfd, cwMsg->data[i].msg, cwMsg->data[i].len, 0,
                                    (struct sockaddr*)client_addr, client_addr_len);

        //测试解码
        int msgType = CWGetMessageType(cwMsg->data[i].msg, cwMsg->data[i].len);
        CWDebugLog("Decoded Message Type: %d", msgType);

    }

    return 0;
}


int capwap_ConfigureStatusResp_test(udp_server_t* server , struct sockaddr_in* client_addr, 
                                   socklen_t client_addr_len, CWEncodeBuffer *cwMsg)
{
    CWConfigureStatusResponseArg arg;
    memset(&arg, 0, sizeof(CWConfigureStatusResponseArg));
    arg.backupAcCount = 2;
    strcpy(arg.backupACs[0].ACName, "WKAC Backup One");
    arg.backupACs[0].priority = 11; // 备1
    arg.backupACs[0].ipAddr = 0xC0A80104; //备1的IP地址
    strcpy(arg.backupACs[1].ACName, "WKAC Backup Two");
    arg.backupACs[1].priority = 12; // 备2  
    arg.backupACs[1].ipAddr = 0xC0A80105; //备2的IP地址

    arg.discoveryTimer = 66;
    arg.echoTimer = 77;
    arg.idleTimeout = 111;

    arg.radioID[0] = 1; // 2.4G
    arg.radioID[1] = 2; // 5G

    arg.reportInterval[0] = 222; //示例状态
    arg.reportInterval[1] = 333; //示例状态

    arg.WTPFallback = 0;

    CWEncodeConfigStatusResponse(cwMsg, &arg);
    for(int i = 0; i < cwMsg->fragmentCount; i++)
    {
        CWDebugLog("Fragment %d: msgType=%d, resultCode=%d, dataLen=%d", 
                    i, cwMsg->data_msgType, cwMsg->resultCode, cwMsg->data[i].len);

        sendto(server->sockfd, cwMsg->data[i].msg, cwMsg->data[i].len, 0,
                                    (struct sockaddr*)client_addr, client_addr_len);

        //测试解码
        int msgType = CWGetMessageType(cwMsg->data[i].msg, cwMsg->data[i].len);
        CWDebugLog("Decoded Message Type: %d", msgType);

    }

    return 0;
}


int capwap_ConfigureUpdateReq_test(udp_server_t* server , struct sockaddr_in* client_addr, 
                                   socklen_t client_addr_len, CWEncodeBuffer *cwMsg)
{
    CWConfigUpdateRequestArg arg;
    memset(&arg, 0, sizeof(CWConfigUpdateRequestArg));

    arg.change_ACName_count = 2;
    strcpy(arg.ACNames[0].ACName, "WKAC Backup One");
    arg.ACNames[0].priority = 11; // 备1
    strcpy(arg.ACNames[1].ACName, "WKAC Backup Two");
    arg.ACNames[1].priority = 12; // 备2

    arg.acTimestamp = 0x33445566;
    arg.discoveryTimer = 66;
    arg.echoTimer = 77;

    arg.DecryptionReportInterval[0] = 88;
    arg.DecryptionReportInterval[1] = 99;
    arg.idleTimeout = 111;

    strcpy(arg.locationData, "Nanjing Jiangsu China");

    arg.changeRadioStat[0] = 1; // 修改无线电1状态
    arg.radioState[0] = 2;
    arg.changeRadioStat[1] = 1; // 修改无线电2状态
    arg.radioState[1] = 2;

    arg.statisticsTimer = 2233;

    arg.changeWTPFallback = 1;
    arg.WTPFallback = 1;

    strcpy(arg.wtpName, "apple add banana");

    arg.vendorInfoCount = 2;
    arg.vendorInfos[0].acVendorType = 5000;
    arg.vendorInfos[0].length = strlen("selince");
    strcpy(arg.vendorInfos[0].value, "selince");

    arg.vendorInfos[1].acVendorType = 5001;
    arg.vendorInfos[1].length = strlen("come on baby!");
    strcpy(arg.vendorInfos[1].value, "come on baby!");

    CWEncodeConfigUpdateRequest(cwMsg, &arg);

    for(int i = 0; i < cwMsg->fragmentCount; i++)
    {
        CWDebugLog("Fragment %d: msgType=%d, resultCode=%d, dataLen=%d", 
                    i, cwMsg->data_msgType, cwMsg->resultCode, cwMsg->data[i].len);

        sendto(server->sockfd, cwMsg->data[i].msg, cwMsg->data[i].len, 0,
                                    (struct sockaddr*)client_addr, client_addr_len);

        //测试解码
        int msgType = CWGetMessageType(cwMsg->data[i].msg, cwMsg->data[i].len);
        CWDebugLog("Decoded Message Type: %d", msgType);
    }

    return 0;
}


int capwap_ConfigureUpdateResp_test(udp_server_t* server , struct sockaddr_in* client_addr, 
                                   socklen_t client_addr_len, CWEncodeBuffer *cwMsg)
{
    CWEncodeConfigUpdateResponse(cwMsg, CW_PROTOCOL_SUCCESS);

    for(int i = 0; i < cwMsg->fragmentCount; i++)
    {
        CWDebugLog("Fragment %d: msgType=%d, resultCode=%d, dataLen=%d", 
                    i, cwMsg->data_msgType, cwMsg->resultCode, cwMsg->data[i].len);

        sendto(server->sockfd, cwMsg->data[i].msg, cwMsg->data[i].len, 0,
                                    (struct sockaddr*)client_addr, client_addr_len);

        //测试解码
        int msgType = CWGetMessageType(cwMsg->data[i].msg, cwMsg->data[i].len);
        CWDebugLog("Decoded Message Type: %d", msgType);

    }

    return 0;
}

int capwap_ChangeStateEventReq_test(udp_server_t* server , struct sockaddr_in* client_addr, 
                                        socklen_t client_addr_len, CWEncodeBuffer *cwMsg)
{
    CWChangeStateEventRequestArg arg;
    memset(&arg, 0, sizeof(CWChangeStateEventRequestArg));

    arg.radioStat[0].radioID = 1; // 无线电1状态改变
    arg.radioStat[0].radioState = 2; // 新状态
    arg.radioStat[0].Cause = 2; // 状态改变原因

    arg.radioStat[1].radioID = 1; // 无线电2状态改变
    arg.radioStat[1].radioState = 2; // 新状态
    arg.radioStat[1].Cause = 3; // 状态改变原因

    arg.code = 0; //示例事件码

    arg.wInfo.RSSI = -65; //示例值，实际应用中应根据实际无线环境设置
    arg.wInfo.SNR = 25;   //示例值，实际应用中应根据实际无线环境设置
    arg.wInfo.dataRate = 100; //示例值，实际应用中应根据实际无线环境设置


    CWEncodeChangeStateEventRequest(cwMsg, &arg);

    for(int i = 0; i < cwMsg->fragmentCount; i++)
    {
        CWDebugLog("Fragment %d: msgType=%d, resultCode=%d, dataLen=%d", 
                    i, cwMsg->data_msgType, cwMsg->resultCode, cwMsg->data[i].len);

        sendto(server->sockfd, cwMsg->data[i].msg, cwMsg->data[i].len, 0,
                                    (struct sockaddr*)client_addr, client_addr_len);

        //测试解码
        int msgType = CWGetMessageType(cwMsg->data[i].msg, cwMsg->data[i].len);
        CWDebugLog("Decoded Message Type: %d", msgType);

    }

    return 0;
}


int capwap_ChangeStateEventResp_test(udp_server_t* server , struct sockaddr_in* client_addr, 
                                   socklen_t client_addr_len, CWEncodeBuffer *cwMsg)
{
    CWEncodeChangeStateEventResponse(cwMsg, CW_PROTOCOL_SUCCESS);

    for(int i = 0; i < cwMsg->fragmentCount; i++)
    {
        CWDebugLog("Fragment %d: msgType=%d, resultCode=%d, dataLen=%d", 
                    i, cwMsg->data_msgType, cwMsg->resultCode, cwMsg->data[i].len);

        sendto(server->sockfd, cwMsg->data[i].msg, cwMsg->data[i].len, 0,
                                    (struct sockaddr*)client_addr, client_addr_len);

        //测试解码
        int msgType = CWGetMessageType(cwMsg->data[i].msg, cwMsg->data[i].len);
        CWDebugLog("Decoded Message Type: %d", msgType);

    }

    return 0;
}


int capwap_EchoReq_test(udp_server_t* server , struct sockaddr_in* client_addr, 
                                   socklen_t client_addr_len, CWEncodeBuffer *cwMsg)
{
    CWEncodeEchoRequest(cwMsg);

    for(int i = 0; i < cwMsg->fragmentCount; i++)
    {
        CWDebugLog("Fragment %d: msgType=%d, resultCode=%d, dataLen=%d", 
                    i, cwMsg->data_msgType, cwMsg->resultCode, cwMsg->data[i].len);

        sendto(server->sockfd, cwMsg->data[i].msg, cwMsg->data[i].len, 0,
                                    (struct sockaddr*)client_addr, client_addr_len);

        //测试解码
        int msgType = CWGetMessageType(cwMsg->data[i].msg, cwMsg->data[i].len);
        CWDebugLog("Decoded Message Type: %d", msgType);

    }

    return 0;
}


int capwap_EchoResp_test(udp_server_t* server , struct sockaddr_in* client_addr, 
                                   socklen_t client_addr_len, CWEncodeBuffer *cwMsg)
{
    CWEncodeEchoResponse(cwMsg);

    for(int i = 0; i < cwMsg->fragmentCount; i++)
    {
        CWDebugLog("Fragment %d: msgType=%d, resultCode=%d, dataLen=%d", 
                    i, cwMsg->data_msgType, cwMsg->resultCode, cwMsg->data[i].len);

        sendto(server->sockfd, cwMsg->data[i].msg, cwMsg->data[i].len, 0,
                                    (struct sockaddr*)client_addr, client_addr_len);

        //测试解码
        int msgType = CWGetMessageType(cwMsg->data[i].msg, cwMsg->data[i].len);
        CWDebugLog("Decoded Message Type: %d", msgType);

    }

    return 0;
}
  

int capwap_KeepAlive_test(udp_server_t* server , struct sockaddr_in* client_addr, 
                                   socklen_t client_addr_len, CWEncodeBuffer *cwMsg)
{
    CWEncodeKeep_alive(cwMsg, "1122334455667788");
    
    for(int i = 0; i < cwMsg->fragmentCount; i++)
    {
        CWDebugLog("Fragment %d: msgType=%d, resultCode=%d, dataLen=%d", 
                    i, cwMsg->data_msgType, cwMsg->resultCode, cwMsg->data[i].len);

        sendto(server->sockfd, cwMsg->data[i].msg, cwMsg->data[i].len, 0,
                                    (struct sockaddr*)client_addr, client_addr_len);

        //测试解码
        int msgType = CWGetMessageType(cwMsg->data[i].msg, cwMsg->data[i].len);
        CWDebugLog("Decoded Message Type: %d", msgType);

    }

    return 0;
}
  