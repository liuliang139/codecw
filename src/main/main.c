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

    wtp.discoveryType = 1;          // cfg
    wtp.ECN = 0;

    //板卡信息
    wtp.vendorIdentifier = 0x09;
    wtp.wtpModelNumber = 0x5678;
    wtp.wtpSerialNumber = 0x7890;
    wtp.boardID = 0x1001;
    wtp.boardRevision = 0x1002;
    memcpy(wtp.macAddress, "\x00\x11\x22\x33\x44\x55", 6);

    //版本信息
    strcpy(wtp.hardVer, "HW1.0");
    strcpy(wtp.softVer, "SW1.1");
    strcpy(wtp.bootVer, "BW1.2");

    wtp.macType = 0;          // Local MAC
    wtp.frameTunnelMode = 2;  // Local Bridging
    wtp.maxRadios = 2;
    wtp.radiosInUse = 2;
    wtp.wbid = 1;
    wtp.encrypCapability = 0x0C; // 支持TKIP和CCMP加密

    wtp.radios[0].radioID = 1;
    wtp.radios[0].radioType = 16; 

    wtp.radios[1].radioID = 2;
    wtp.radios[1].radioType = 32;


    //===============AC=================
    ac.ECN = 0;
    ac.maxStations = 5000;
    ac.maxAPs = 500;

    ac.security = 2;
    ac.rMACField = 1;
    ac.DTLSPolicy = 6;
    ac.vendorIdentifier = 0x07DB;

    //版本信息
    strcpy(ac.hardVer, "HW1.001");
    strcpy(ac.softVer, "SW1.002");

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

    //capwap协议测试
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