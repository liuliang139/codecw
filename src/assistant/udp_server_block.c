/**
 * @file udp_server.c
 * @brief UDP服务器实现文件
 * 
 * 本文件包含UDP服务器的具体实现
 */

#include "../include/assistant/udp_server_block.h"

pthread_t g_udp_block_server_thread;

/**
 * @brief 初始化UDP服务器
 * 
 * @param config 服务器配置结构体指针
 * @param port 监听的端口号
 * @return int 成功返回0，失败返回-1
 */
int udp_block_server_init(UDPServerConfig *config, int port) 
{
    printf("正在初始化UDP服务器...\n");
    
    // 创建UDP套接字
    config->sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (config->sockfd < 0) 
    {
        perror("创建套接字失败");
        return -1;
    }
    printf("套接字创建成功，文件描述符: %d\n", config->sockfd);
    
    // 设置套接字选项，允许地址重用
    int opt = 1;
    if (setsockopt(config->sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("设置套接字选项失败");
        close(config->sockfd);
        return -1;
    }
    
    // 配置服务器地址
    memset(&config->server_addr, 0, sizeof(config->server_addr));
    config->server_addr.sin_family = AF_INET;                 // IPv4地址族
    config->server_addr.sin_port = htons(port);               // 端口号，转换为网络字节序
    config->server_addr.sin_addr.s_addr = htonl(INADDR_ANY);  // 监听本机所有IP地址
    
    // 绑定套接字到地址
    if (bind(config->sockfd, (struct sockaddr*)&config->server_addr, 
             sizeof(config->server_addr)) < 0) 
    {
        perror("绑定地址失败");
        close(config->sockfd);
        return -1;
    }
    
    // 保存配置信息
    config->port = port;
    inet_ntop(AF_INET, &(config->server_addr.sin_addr), 
              config->ip_addr, INET_ADDRSTRLEN);
    
    printf("服务器初始化完成\n");
    printf("监听地址: 0.0.0.0:%d\n", port);
    printf("服务器已启动，等待客户端连接...\n");
    
    return 0;
}

/**
 * @brief 启动UDP服务器主循环
 * 
 * @param config 服务器配置结构体指针
 * @return int 成功返回0，失败返回-1
 */
int udp_block_server_start(UDPServerConfig *config) 
{
    PacketInfo pkt_info;
    
    printf("\n=== UDP Servier staring ===\n");
    printf("press Ctrl+C to stop the server\n");
    
    while (1) 
    {
        // 初始化数据包信息
        pkt_info.addr_len = sizeof(pkt_info.client_addr);
        memset(pkt_info.buffer, 0, BUFFER_SIZE);
        
        // 接收数据
        printf("server waiting receive...\n");
        pkt_info.recv_len = recvfrom(config->sockfd, pkt_info.buffer, 
                                     BUFFER_SIZE - 1, 0,
                                     (struct sockaddr*)&pkt_info.client_addr,
                                     &pkt_info.addr_len);
        
        if (pkt_info.recv_len < 0) {
            perror("接收数据失败");
            continue;
        }
        
        // 获取当前时间
        pkt_info.recv_time = time(NULL);
        
        // 打印数据包信息
        print_udp_block_packet_info(&pkt_info);
        
        // 向客户端发送回应
        char response[BUFFER_SIZE];
        snprintf(response, BUFFER_SIZE, 
                 "response: %.*s", 
                 (int)pkt_info.recv_len, pkt_info.buffer);
        
        ssize_t sent_len = sendto(config->sockfd, response, strlen(response), 0,
                                  (struct sockaddr*)&pkt_info.client_addr,
                                  pkt_info.addr_len);
        
        if (sent_len < 0) 
        {
            perror("发送回应失败");
        } 
        else 
        {
            printf("send response, len: %zd\n", sent_len);
        }
      
        printf("----------------------------------------\n");
    }
    
    return 0;
}

/**
 * @brief 打印数据包详细信息
 * 
 * @param pkt_info 数据包信息结构体指针
 */
void print_udp_block_packet_info(const PacketInfo *pkt_info) 
{
    char client_ip[INET_ADDRSTRLEN];
    char time_str[64];
    
    // 获取客户端IP地址字符串
    inet_ntop(AF_INET, &(pkt_info->client_addr.sin_addr), 
              client_ip, INET_ADDRSTRLEN);
    
    // 格式化时间
    struct tm *timeinfo = localtime(&pkt_info->recv_time);
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", timeinfo);
    
    printf("\n======= 数据包信息 =======\n");
    printf("接收时间: %s\n", time_str);
    printf("客户端地址: %s\n", client_ip);
    printf("客户端端口: %d\n", ntohs(pkt_info->client_addr.sin_port));
    printf("数据包大小: %zd字节\n", pkt_info->recv_len);
    
    // 十六进制和ASCII转储
    printf("\n--- 十六进制转储 ---\n");
    print_hex_dump(pkt_info->buffer, pkt_info->recv_len);
    
    printf("\n--- ASCII转储 ---\n");
    print_ascii_dump(pkt_info->buffer, pkt_info->recv_len);

}

/**
 * @brief 以十六进制格式打印数据
 * 
 * @param data 数据指针
 * @param length 数据长度
 */
void print_hex_dump(const char *data, size_t length) 
{
    for (size_t i = 0; i < length; i++) {
        printf("%02X ", (unsigned char)data[i]);
        
        // 每16个字节换行
        if ((i + 1) % 16 == 0) 
        {
            printf("\n");
        }
    }
    printf("\n");
}

/**
 * @brief 以ASCII格式打印数据
 * 
 * @param data 数据指针
 * @param length 数据长度
 */
void print_ascii_dump(const char *data, size_t length) {
    for (size_t i = 0; i < length; i++) {
        unsigned char c = data[i];
        
        // 可打印字符显示原字符，不可打印字符显示点
        if (c >= 32 && c <= 126) 
        {
            printf("%c", c);
        } else {
            printf(".");
        }
        
        // 每16个字节换行
        if ((i + 1) % 16 == 0) 
        {
            printf("\n");
        }
    }
    printf("\n");
}

/**
 * @brief 清理服务器资源
 * 
 * @param config 服务器配置结构体指针
 */
void udp_block_server_cleanup(UDPServerConfig *config) 
{
    if (config->sockfd >= 0) 
    {
        printf("\n正在关闭套接字...\n");
        close(config->sockfd);
        printf("服务器已停止\n");
    }
}
