

#include "../include/assistant/udp_server.h"


//测试函数，组装和解析CAPWAP消息
int capwap_DiscoveryReq_test(udp_server_t* server , struct sockaddr_in* client_addr, socklen_t client_addr_len,
                             CWEncodeBuffer *cwMsg)
{

    CWEncodeDiscoveryRequest(cwMsg, NULL);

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
        arg.ctrlWTPCount[0] = 3;
        arg.ctrlWTPCount[1] = 2;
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
    memcpy(arg.sessionID, "1234567812345678", 16);

    arg.ipAddr = 0xC0A80103; //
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

    arg.resultCode = 0; //成功
    arg.activeStations = 1680;
    arg.activeAPs = 52;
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
    strcpy(arg.acName, gCw.ac.acName);

    arg.statisticsTimer = 120; // 120秒发送一次统计信息

    arg.statistics.rebootCount = 100;
    arg.statistics.ACInitiatedCount = 200;
    arg.statistics.linkFailurerCount = 300;
    arg.statistics.SWFailureCount = 400;
    arg.statistics.HWFailuireCount = 500;
    arg.statistics.otherFailureCount = 600;
    arg.statistics.unknownFailureCount = 700;
    arg.statistics.lastFailureType = 1;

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
    CWEncodeConfigStatusResponse(cwMsg);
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

