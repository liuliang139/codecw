/*******************************************************************/
/* File Description: main                                         */
/* File Author: liuliang                                           */
/* File date: 2025.12                                              */
/*******************************************************************/

#include "../include/assistant/assistant.h"
#include "../include/assistant/timer_proc.h"
#include "../include/net/telnet_server.h"

#include "../include/main/main.h"
#include "../include/main/cmd.h"

#include "../include/capwap/cw.h"


struct root_data g_root;

//设置最大fd
int setMaxFd(int fd)
{
    if(fd>g_root.maxFd)
        g_root.maxFd=fd;

    return g_root.maxFd;
}

/*
* @brief 接收udp数据处理
*/
int udp_recv_proc(udp_server_t* udpServer)
{
    char buffer[BUFFER_SIZE];
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    
    // 接收数据
    ssize_t recv_len = recvfrom(udpServer->sockfd, buffer, BUFFER_SIZE - 1, 0,
                                (struct sockaddr*)&client_addr, &client_addr_len);
    
    if (recv_len > 0) 
    {
        // 确保字符串以空字符结尾
        buffer[recv_len] = '\0';
        
        // 处理接收到的数据
        udp_server_recv(udpServer, buffer, recv_len, &client_addr, client_addr_len);
    } 
    else if (recv_len < 0) 
    {
        // 非阻塞套接字上recvfrom返回-1且errno为EAGAIN或EWOULDBLOCK是正常的
        if (errno != EAGAIN && errno != EWOULDBLOCK) 
        {
            perror("接收数据错误");
        }
    }

    return 0;
}

/*
* @brief 选择线程函数，使用select监听UDP服务器套接字和标准输入
*/
void _selectThread()
{
    fd_set read_fds;
    struct timeval timeout;

    while (1) 
    {
        // 清空文件描述符集合
        FD_ZERO(&read_fds);
        
        // 将服务器套接字加入读集合
        FD_SET(g_root.udpServer->sockfd, &read_fds);

        //将标准输入加入读集合
        FD_SET(STDIN_FILENO, &read_fds);

        //将telnet服务器套接字加入读集合
        telnet_server_set_fd(g_telnet_server, &read_fds);

        // 设置超时时间
        timeout.tv_sec = TIMEOUT_SEC;
        timeout.tv_usec = TIMEOUT_USEC;
        
        // 使用select等待套接字可读
        int max_fd = g_root.maxFd + 1;
        int activity = select(max_fd, &read_fds, NULL, NULL, &timeout);

        if (activity < 0) 
        {
            if (errno == EINTR) 
            {
                // select被信号中断，继续循环
                continue;
            }
            perror("select error");
            break;
        }
        
        if (activity == 0) 
        {
            // 超时，清理不活跃的客户端
            udp_server_cleanup_inactive_clients(g_root.udpServer, 120); // 120秒无活动视为不活跃
            continue;
        }
        
        // 检查服务器套接字是否有数据可读
        if (FD_ISSET(g_root.udpServer->sockfd, &read_fds)) 
        {
            udp_recv_proc(g_root.udpServer);
        }

        // 检查标准输入是否有数据可读
        if (FD_ISSET(STDIN_FILENO, &read_fds)) 
        {
            stdin_proc();
        }

        // 检查telnet服务器套接字是否有数据可读
        if(g_telnet_server)
        {
            telnets_select_proc(g_telnet_server, &read_fds);
        }
    }

}

void test_capwap_protocol()
{
    struct cw_wtp wtp;
    struct cw_ac ac;

    wtp.mtu = 1400;
    wtp.ECN = 0;
    strcpy(wtp.WTPLocation, "Jiangsu Nanjing Xin Zhi");
    strcpy(wtp.WTPName, "WKAP Two");


    //板卡信息
    wtp.discoveryType = 1;          // cfg
    wtp.vendorIdentifier = 0x09;
    wtp.wtpModelNumber = 0x5678;
    wtp.wtpSerialNumber = 0x7890;
    wtp.boardID = 0x1001;
    wtp.boardRevision = 0x1002;
    wtp.macAddress[0] = 0x11;
    wtp.macAddress[1] = 0x12;
    wtp.macAddress[2] = 0x13;
    wtp.macAddress[3] = 0x14;
    wtp.macAddress[4] = 0x15;
    wtp.macAddress[5] = 0x16;

    //版本信息
    strcpy(wtp.hardVer, "HW1.0");
    strcpy(wtp.softVer, "SW1.1");
    strcpy(wtp.bootVer, "BW1.2");

    wtp.macType = 0; // Local MAC
    wtp.frameTunnelMode = 2; // Local Bridging
    wtp.maxRadios = 2;
    wtp.radiosInUse = 2;
    wtp.wbid = 1;
    wtp.encrypCapability = 0x0C; // 支持TKIP和CCMP加密

    wtp.wirelessInfo.RSSI = -50; // 示例RSSI值
    wtp.wirelessInfo.SNR = 30;   // 示例SNR值
    wtp.wirelessInfo.dataRate = 150; // 示例数据速率，单位Mbps

    wtp.radios[0].radioID = 1;
    wtp.radios[0].radioType = 16; 
    wtp.radios[0].radioState = 1; // 开启
    wtp.radios[0].numSupportedRate = 3;
    wtp.radios[0].supportedRate[0] = 0x82; // 1 Mbps
    wtp.radios[0].supportedRate[1] = 0x84; // 2 Mbps
    wtp.radios[0].supportedRate[2] = 0x8C; // 6 Mbps
    wtp.radios[0].txPower = 20;          // 20 dBm
    wtp.radios[0].numTxPowerLevel =2;
    wtp.radios[0].txPowerLevel[0] = 20; // Level 1: 20 dBm
    wtp.radios[0].txPowerLevel[1] = 30; // Level 2: 30 dBm
    wtp.radios[0].firstChannel = 1;
    wtp.radios[0].numChannels = 11;
    wtp.radios[0].maxTxPower = 20; // 20 dBm

    wtp.radios[1].radioID = 2;
    wtp.radios[1].radioType = 32;
    wtp.radios[1].radioState = 1; // 开启
    wtp.radios[1].numSupportedRate = 3;
    wtp.radios[1].supportedRate[0] = 0x98; // 30 Mbps
    wtp.radios[1].supportedRate[1] = 0xA4; // 40 Mbps
    wtp.radios[1].supportedRate[2] = 0xE0; // 50 Mbps
    wtp.radios[1].txPower = 40;          // 40 dBm
    wtp.radios[1].numTxPowerLevel =2;
    wtp.radios[1].txPowerLevel[0] = 40; // Level 1: 40 dBm
    wtp.radios[1].txPowerLevel[1] = 50; // Level 2: 50 dBm
    wtp.radios[1].firstChannel = 36;
    wtp.radios[1].numChannels = 8;
    wtp.radios[1].maxTxPower = 40; // 40 dBm

    wtp.ACNameCFGCount = 3;
    strcpy(wtp.ACNameCFGs[0].ACName, "WKAC One");
    wtp.ACNameCFGs[0].priority = 1; // 主AC
    strcpy(wtp.ACNameCFGs[1].ACName, "WKAC Two");
    wtp.ACNameCFGs[1].priority = 2; // 备1
    strcpy(wtp.ACNameCFGs[2].ACName, "WKAC Three");
    wtp.ACNameCFGs[2].priority = 3; // 备2


    //===============AC=================
    ac.mtu = 1400;
    ac.ctrlIPCount = 2;
    ac.ctrlIP[0] = 0xC0A80101; //
    ac.ctrlIP[1] = 0xC0A80102; //

    ac.maxStations = 5000;
    ac.maxAPs = 500;

    ac.security = 2;
    ac.rMACField = 1;
    ac.DTLSPolicy = 6;
    ac.vendorIdentifier = 0x07DB;

    ac.ECN = 0;

    //版本信息
    strcpy(ac.hardVer, "HW1.001");
    strcpy(ac.softVer, "SW1.002");
    strcpy(ac.acName, "WKAC one");
    ac.priority = 1; //主AC优先级

    ac.backupAcCount = 2; //备AC数量
    strcpy(ac.backupACs[0].ACName, "WKAC Two");
    ac.backupACs[0].priority = 2; //备AC优先级
    ac.backupACs[0].ipAddr = 0xC0A80102; //备AC控制IP地址

    strcpy(ac.backupACs[1].ACName, "WKAC Three");
    ac.backupACs[1].priority = 3; //备AC优先级
    ac.backupACs[1].ipAddr = 0xC0A80103; //备AC控制IP地址

    ac.radios[0].radioID = 1;
    ac.radios[0].radioType = 16; 
    ac.radios[0].numSupportedRate = 3;
    ac.radios[0].supportedRate[0] = 0x8B; // 5 Mbps
    ac.radios[0].supportedRate[1] = 0x8C; // 20 Mbps
    ac.radios[0].supportedRate[2] = 0x92; // 25 Mbps
    ac.radios[0].txPower = 20;          // 20 dBm
    ac.radios[0].numTxPowerLevel =2;
    ac.radios[0].txPowerLevel[0] = 20; // Level 1: 20 dBm
    ac.radios[0].txPowerLevel[1] = 30; // Level 2: 30 dBm
    ac.radios[0].reportInterval = 180;

    ac.radios[1].radioID = 2;
    ac.radios[1].radioType = 32;
    ac.radios[1].numSupportedRate = 3;
    ac.radios[1].supportedRate[0] = 0xA4; // 30 Mbps
    ac.radios[1].supportedRate[1] = 0xB0; // 40 Mbps
    ac.radios[1].supportedRate[2] = 0xEC; // 50 Mbps
    ac.radios[1].txPower = 40;          // 40 dBm
    ac.radios[1].numTxPowerLevel =2;
    ac.radios[1].txPowerLevel[0] = 40; // Level 1: 40 dBm
    ac.radios[1].txPowerLevel[1] = 50; // Level 2: 50 dBm
    ac.radios[1].reportInterval = 60;

    ac.discoveryTimer = 30; // WTP发送Discovery消息的时间间隔，单位是秒
    ac.echoTimer = 60;      // WTP发送Echo Request消息的时间间隔，单位是秒
    ac.idleTimeout = 300;   // 无线客户端（如手机、笔记本）超时时间，单位是秒
    ac.WTPFallback = 0;     


    CWInitWTP(&wtp);
    CWInitAC(&ac);
    CWInit(writeLog, writeLog);

}

/**
 * @brief 主函数
 * 
 * @param argc 命令行参数个数
 * @param argv 命令行参数数组
 * @return int 程序退出码
 */
int main(int argc, char *argv[]) 
{
    int ret = 0;

    if(argc >= 1)
    {
        char appName[64] = {0};
        ret = getAppName(argv[0], appName);
        if(ret >= 0)
        {
            strncpy(g_root.appName, appName, 63);
            g_root.appName[sizeof(g_root.appName) - 1] = '\0'; 
        }
    }


    makeLogDir();

    //cmd初始化
    if(initCmd() != 0)
    {
        printf("Fail to initCmd\n");
        return -1;
    }

    //timer初始化
    if(_init_timer()!=0)
    {
        perror("Timer init failure!\n");
        return -1;
    }

    //udp server 阻塞模式
    //test_udp_server_block(argc, argv);

    test_capwap_protocol();

    //udp server 非阻塞模式
    start_udp_server(argc, argv);

    //开启telnet服务
    ret = telnet_server_start(TELNET_DEFAULT_PORT, telnet_cmd_proc);
    if (ret == 0)
    {
        ret = setMaxFd(g_telnet_server->max_fd);
        debugLog("telnet_server_start success, update g_MaxFd to %d\n", ret);
    }

    _selectThread();
    
    // 等待服务器线程结束
    if(g_udp_block_server_thread > 0)
        pthread_join(g_udp_block_server_thread, NULL);

    printf("UDP server stopped\n");

    return 0;
}