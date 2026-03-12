/**
 * @file udp_server.c
 * @brief 非阻塞UDP服务器实现
 * @details 实现UDP服务器的核心功能，包括初始化、运行、数据处理和清理
 */

#include "../include/assistant/udp_server.h"


/**
 * @brief 初始化UDP服务器
 */
udp_server_t* udp_server_init(int port) 
{
    udp_server_t* server = (udp_server_t*)malloc(sizeof(udp_server_t));
    if (!server) 
    {
        perror("内存分配失败");
        return NULL;
    }
    
    // 初始化服务器结构体
    memset(server, 0, sizeof(udp_server_t));
    
    // 设置端口号
    server->port = (port > 0) ? port : DEFAULT_UDP_PORT;
    server->is_running = 1;
    server->client_count = 0;
    
    // 创建UDP套接字
    server->sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (server->sockfd < 0) 
    {
        perror("套接字创建失败");
        free(server);
        return NULL;
    }
    printf("creat udp socket success, sockfd=%d\n", server->sockfd);
    
    // 设置套接字为非阻塞模式
    if (udp_server_set_socket_nonblocking(server->sockfd) < 0) 
    {
        close(server->sockfd);
        free(server);
        return NULL;
    }
    
    // 设置服务器地址结构
    memset(&server->server_addr, 0, sizeof(server->server_addr));
    server->server_addr.sin_family = AF_INET;
    server->server_addr.sin_addr.s_addr = htonl(INADDR_ANY); // 监听所有网络接口
    server->server_addr.sin_port = htons(server->port);
    
    // 绑定套接字到指定端口
    if (bind(server->sockfd, (struct sockaddr*)&server->server_addr, sizeof(server->server_addr)) < 0) 
    {
        perror("绑定失败");
        close(server->sockfd);
        free(server);
        return NULL;
    }
    
    printf("UDP Server Start, listening port: %d\n", server->port);
    
    return server;
}

/**
 * @brief 设置套接字为非阻塞模式
 */
int udp_server_set_socket_nonblocking(int sockfd) 
{
    int flags = fcntl(sockfd, F_GETFL, 0);

    if (flags < 0) 
    {
        perror("获取套接字标志失败");
        return -1;
    }
    
    if (fcntl(sockfd, F_SETFL, flags | O_NONBLOCK) < 0)
    {
        perror("设置非阻塞模式失败");
        return -1;
    }
    
    return 0;
}

/**
 * @brief 运行UDP服务器主循环
 */
// void udp_server_run(udp_server_t* server) 
// {
//     if (!server) {
//         fprintf(stderr, "服务器指针为空\n");
//         return;
//     }
    
//     fd_set read_fds;
//     struct timeval timeout;
//     char buffer[BUFFER_SIZE];
    
//     while (server->is_running) 
//     {
//         // 清空文件描述符集合
//         FD_ZERO(&read_fds);
        
//         // 将服务器套接字加入读集合
//         FD_SET(server->sockfd, &read_fds);
        
//         // 设置超时时间
//         timeout.tv_sec = TIMEOUT_SEC;
//         timeout.tv_usec = TIMEOUT_USEC;
        
//         // 使用select等待套接字可读
//         int max_fd = server->sockfd + 1;
//         int activity = select(max_fd, &read_fds, NULL, NULL, &timeout);

//         if (activity < 0) 
//         {
//             if (errno == EINTR) 
//             {
//                 // select被信号中断，继续循环
//                 continue;
//             }
//             perror("select error");
//             break;
//         }
        
//         if (activity == 0) 
//         {
//             // 超时，清理不活跃的客户端
//             udp_server_cleanup_inactive_clients(server, 120); // 120秒无活动视为不活跃
//             continue;
//         }
        
//         // 检查服务器套接字是否有数据可读
//         if (FD_ISSET(server->sockfd, &read_fds)) 
//         {
//             struct sockaddr_in client_addr;
//             socklen_t client_addr_len = sizeof(client_addr);
            
//             // 接收数据
//             ssize_t recv_len = recvfrom(server->sockfd, buffer, BUFFER_SIZE - 1, 0,
//                                        (struct sockaddr*)&client_addr, &client_addr_len);
            
//             if (recv_len > 0) 
//             {
//                 // 确保字符串以空字符结尾
//                 buffer[recv_len] = '\0';
                
//                 // 处理接收到的数据
//                 udp_server_recv(server, buffer, recv_len, &client_addr, client_addr_len);
//             } 
//             else if (recv_len < 0) 
//             {
//                 // 非阻塞套接字上recvfrom返回-1且errno为EAGAIN或EWOULDBLOCK是正常的
//                 if (errno != EAGAIN && errno != EWOULDBLOCK) 
//                 {
//                     perror("接收数据错误");
//                 }
//             }
//         }
//     }
// }

/**
 * @brief 处理接收到的数据
 */
void udp_server_recv(udp_server_t* server, char* buffer, int recv_len, 
                         struct sockaddr_in* client_addr, socklen_t client_addr_len) 
{
    ssize_t send_len = 0;

    // 添加或更新客户端信息
    udp_server_add_or_update_client(server, client_addr, client_addr_len);
    
    // 获取客户端IP和端口
    char client_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &client_addr->sin_addr, client_ip, INET_ADDRSTRLEN);
    int client_port = ntohs(client_addr->sin_port);
    
    printf("接收到来自 %s:%d 的数据，长度: %d 字节\n", 
           client_ip, client_port, recv_len);
    printf("数据内容: %s\n", buffer);
    
    // 准备响应消息
    char response[BUFFER_SIZE];
    time_t now = time(NULL);
    struct tm* tm_info = localtime(&now);
    char time_str[64];
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", tm_info);
    
    snprintf(response, sizeof(response), 
             "server received msg: %s\ndate: %s\nyour IP: %s, port: %d\n",
             buffer, time_str, client_ip, client_port);


    //test capwap协议  nc -u 192.168.2.98 5246
    //发现请求  Discovery Request
    CWEncodeBuffer *cwMsg = (CWEncodeBuffer *)malloc(sizeof(CWEncodeBuffer));
    memset(cwMsg, 0, sizeof(CWEncodeBuffer));

    /*
    Discovery Request
    Discovery Response
    Join Request
    Join Response
    Configuration Status Request
    Configuration Status Response
    Configuration Update Request
    Configuration Update Response
    Echo Request
    Echo Response
    */
    
    if(strncmp(buffer, "Discovery Request", 17) == 0){
        capwap_DiscoveryReq_test(server, client_addr, client_addr_len, cwMsg);
    }
    else if(strncmp(buffer, "Discovery Response", 18) == 0){
        capwap_DiscoveryRep_test(server, client_addr, client_addr_len, cwMsg);
    }
    else if(strncmp(buffer, "Join Request", 12) == 0){
        capwap_JoinReq_test(server, client_addr, client_addr_len, cwMsg);
    }
    else if(strncmp(buffer, "Join Response", 13) == 0){
        capwap_JoinResp_test(server, client_addr, client_addr_len, cwMsg);
    }
    else if(strncmp(buffer, "Configuration Status Request", 28) == 0){
        capwap_ConfigureStatusReq_test(server, client_addr, client_addr_len, cwMsg);
    }
    else if(strncmp(buffer, "Configuration Status Response", 29) == 0){
        capwap_ConfigureStatusResp_test(server, client_addr, client_addr_len, cwMsg);
    }
    else if((strncmp(buffer, "Configuration Update Request", 28) == 0)){
        capwap_ConfigureUpdateReq_test(server, client_addr, client_addr_len, cwMsg);
    }
    else if(strncmp(buffer, "Configuration Update Response", 29) == 0){
        capwap_ConfigureUpdateResp_test(server, client_addr, client_addr_len, cwMsg);
    }
    else if(strncmp(buffer, "Change State Event Request", 26) == 0){
        capwap_ChangeStateEventReq_test(server, client_addr, client_addr_len, cwMsg);
    }
    else if(strncmp(buffer, "Change State Event Response", 27) == 0){
        capwap_ChangeStateEventResp_test(server, client_addr, client_addr_len, cwMsg);
    }
    else if(strncmp(buffer, "Echo Request", 12) == 0){
        capwap_EchoReq_test(server, client_addr, client_addr_len, cwMsg);
    }
    else if(strncmp(buffer, "Echo Response", 13) == 0){
        capwap_EchoResp_test(server, client_addr, client_addr_len, cwMsg);
    }
    else if(strncmp(buffer, "Keep Alive", 10) == 0){
        capwap_KeepAlive_test(server, client_addr, client_addr_len, cwMsg);
    }
    else
    {
        // 发送响应  CWEncodeJoinResponse(CWEncodeBuffer *buffer, CWJoinResponseArg *arg)
        send_len = sendto(server->sockfd, response, strlen(response), 0,
                                (struct sockaddr*)client_addr, client_addr_len);
    }

    if (send_len < 0) 
    {
        perror("sendto error");
    }

    free(cwMsg);
    
    //每处理5次请求显示一次客户端列表
    static int request_count = 0;
    request_count++;
    if (request_count % 5 == 0) 
    {
        display_udp_server_clients(server);
    }
}

/**
 * @brief 添加或更新客户端信息
 */
int udp_server_add_or_update_client(udp_server_t* server, struct sockaddr_in* client_addr, 
                        socklen_t client_addr_len) 
{
    if (!server || !client_addr) 
    {
        return -1;
    }
    
    char client_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &client_addr->sin_addr, client_ip, INET_ADDRSTRLEN);
    int client_port = ntohs(client_addr->sin_port);
    
    time_t now = time(NULL);
    
    // 查找是否已存在该客户端
    for (int i = 0; i < server->client_count; i++) 
    {
        if (strcmp(server->clients[i].client_ip, client_ip) == 0 &&
            server->clients[i].port == client_port) 
        {
            // 更新现有客户端的最后活跃时间
            server->clients[i].last_active_time = now;
            return i;
        }
    }
    
    // 如果客户端数量已达上限，清理不活跃的客户端后再尝试添加
    if (server->client_count >= MAX_CLIENTS) 
    {
        udp_server_cleanup_inactive_clients(server, 60); // 60秒无活动视为不活跃
    }
    
    // 如果仍有空间，添加新客户端
    if (server->client_count < MAX_CLIENTS) 
    {
        int index = server->client_count;
        
        memcpy(&server->clients[index].addr, client_addr, sizeof(struct sockaddr_in));
        server->clients[index].addr_len = client_addr_len;
        server->clients[index].last_active_time = now;
        server->clients[index].port = client_port;
        strncpy(server->clients[index].client_ip, client_ip, INET_ADDRSTRLEN);
        server->clients[index].client_ip[INET_ADDRSTRLEN - 1] = '\0';
        
        server->client_count++;
        
        printf("新客户端连接: %s:%d (客户端总数: %d)\n", 
               client_ip, client_port, server->client_count);
        
        return index;
    }
    
    return -1;
}

/**
 * @brief 清理不活跃的客户端
 */
void udp_server_cleanup_inactive_clients(udp_server_t* server, int timeout_sec) 
{
    if (!server || server->client_count == 0) 
    {
        return;
    }
    
    time_t now = time(NULL);
    int removed_count = 0;
    
    for (int i = 0; i < server->client_count; i++) 
    {
        if (difftime(now, server->clients[i].last_active_time) > timeout_sec) 
        {
            printf("移除不活跃客户端: %s:%d\n", 
                   server->clients[i].client_ip, server->clients[i].port);
            
            // 将最后一个客户端移到当前位置
            if (i < server->client_count - 1) 
            {
                memcpy(&server->clients[i], &server->clients[server->client_count - 1],
                       sizeof(client_info_t));
            }
            
            server->client_count--;
            i--; // 重新检查当前位置
            removed_count++;
        }
    }
    
    if (removed_count > 0) {
        printf("清理完成，移除了 %d 个不活跃客户端，剩余客户端数: %d\n", 
               removed_count, server->client_count);
    }
}

/**
 * @brief 显示当前连接的客户端信息
 */
void display_udp_server_clients(udp_server_t* server) 
{
    if (!server) {
        return;
    }
    
    printf("\n========== 客户端列表 ==========\n");
    printf("当前客户端数量: %d\n", server->client_count);
    
    if (server->client_count == 0) {
        printf("暂无客户端连接\n");
    } else {
        printf("编号\tIP地址\t\t端口\t最后活跃时间\n");
        printf("------------------------------------------------\n");
        
        time_t now = time(NULL);
        for (int i = 0; i < server->client_count; i++) {
            char time_str[64];
            struct tm* tm_info = localtime(&server->clients[i].last_active_time);
            strftime(time_str, sizeof(time_str), "%H:%M:%S", tm_info);
            
            int inactive_seconds = (int)difftime(now, server->clients[i].last_active_time);
            
            printf("%d\t%s\t%d\t%s (%d秒前)\n", 
                   i + 1,
                   server->clients[i].client_ip,
                   server->clients[i].port,
                   time_str,
                   inactive_seconds);
        }
    }
    
    printf("================================\n\n");
}

/**
 * @brief 停止并清理UDP服务器
 */
void udp_server_cleanup(udp_server_t* server) 
{
    if (!server) 
    {
        return;
    }
    
    printf("\n正在停止UDP服务器...\n");
    
    if (server->sockfd >= 0) 
    {
        close(server->sockfd);
        printf("套接字已关闭\n");
    }
    
    display_udp_server_clients(server);
    
    free(server);
    printf("服务器已停止\n");
}