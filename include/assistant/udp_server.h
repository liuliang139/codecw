/*
#include "../include/assistant/udp_server.h"
*/

/**
 * @file udp_server.h
 * @brief 非阻塞UDP服务器头文件
 * @details 定义UDP服务器结构体和相关函数声明
 */

#ifndef UDP_SERVER_H
#define UDP_SERVER_H

#include "dType.h"
#include "basic.h"

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/select.h>
#include <fcntl.h>
#include <time.h>


#include "capwap/cw.h"
/**
 * @brief 客户端信息结构体
 */
typedef struct {
    struct sockaddr_in addr;        // 客户端地址
    socklen_t addr_len;             // 地址长度
    time_t last_active_time;        // 最后活跃时间
    char client_ip[INET_ADDRSTRLEN]; // 客户端IP字符串
    int port;                       // 客户端端口号
} client_info_t;
    
/**
 * @brief UDP服务器结构体
 */
typedef struct {
    int sockfd;                     // 套接字文件描述符
    struct sockaddr_in server_addr; // 服务器地址信息
    int port;                       // 服务器端口号
    int is_running;                 // 服务器运行状态标志
    client_info_t clients[MAX_CLIENTS]; // 客户端信息数组
    int client_count;               // 当前客户端数量
    fd_set read_fds;                // 用于select的读文件描述符集合
} udp_server_t;

/**
 * @brief 初始化UDP服务器
 * @param port 服务器端口号，如果为0则使用默认端口
 * @return 成功返回指向udp_server_t结构体的指针，失败返回NULL
 */
udp_server_t* udp_server_init(int port);

/**
 * @brief 设置套接字为非阻塞模式
 * @param sockfd 套接字文件描述符
 * @return 成功返回0，失败返回-1
 */
int udp_server_set_socket_nonblocking(int sockfd);

/**
 * @brief 运行UDP服务器主循环
 * @param server 服务器结构体指针
 */
void udp_server_run(udp_server_t* server);

/**
 * @brief 处理接收到的数据
 * @param server 服务器结构体指针
 * @param buffer 接收缓冲区
 * @param recv_len 接收到的数据长度
 * @param client_addr 客户端地址
 * @param client_addr_len 客户端地址长度
 */
void udp_server_recv(udp_server_t* server, char* buffer, int recv_len, 
                         struct sockaddr_in* client_addr, socklen_t client_addr_len);

/**
 * @brief 添加或更新客户端信息
 * @param server 服务器结构体指针
 * @param client_addr 客户端地址
 * @param client_addr_len 客户端地址长度
 * @return 成功返回客户端索引，失败返回-1
 */
int udp_server_add_or_update_client(udp_server_t* server, struct sockaddr_in* client_addr, socklen_t client_addr_len);

/**
 * @brief 清理不活跃的客户端
 * @param server 服务器结构体指针
 * @param timeout_sec 超时时间（秒）
 */
void udp_server_cleanup_inactive_clients(udp_server_t* server, int timeout_sec);

/**
 * @brief 显示当前连接的客户端信息
 * @param server 服务器结构体指针
 */
void display_udp_server_clients(udp_server_t* server);

/**
 * @brief 停止并清理UDP服务器
 * @param server 服务器结构体指针
 */
void udp_server_cleanup(udp_server_t* server);




//test
int capwap_DiscoveryReq_test(udp_server_t* server , struct sockaddr_in* client_addr, socklen_t client_addr_len,
                             CWEncodeBuffer *cwMsg);
int capwap_DiscoveryRep_test(udp_server_t* server , struct sockaddr_in* client_addr, socklen_t client_addr_len,
                             CWEncodeBuffer *cwMsg);

int capwap_JoinReq_test(udp_server_t* server , struct sockaddr_in* client_addr, socklen_t client_addr_len,
                        CWEncodeBuffer *cwMsg);

int capwap_JoinResp_test(udp_server_t* server , struct sockaddr_in* client_addr, socklen_t client_addr_len,
                        CWEncodeBuffer *cwMsg);

int capwap_ConfigureStatusReq_test(udp_server_t* server , struct sockaddr_in* client_addr, 
                                   socklen_t client_addr_len, CWEncodeBuffer *cwMsg);

int capwap_ConfigureStatusResp_test(udp_server_t* server , struct sockaddr_in* client_addr, 
                                   socklen_t client_addr_len, CWEncodeBuffer *cwMsg);
                                   
int capwap_ConfigureUpdateReq_test(udp_server_t* server , struct sockaddr_in* client_addr, 
                                   socklen_t client_addr_len, CWEncodeBuffer *cwMsg);

int capwap_ConfigureUpdateResp_test(udp_server_t* server , struct sockaddr_in* client_addr, 
                                   socklen_t client_addr_len, CWEncodeBuffer *cwMsg);

int capwap_ChangeStateEventReq_test(udp_server_t* server , struct sockaddr_in* client_addr, 
                                    socklen_t client_addr_len, CWEncodeBuffer *cwMsg);

int capwap_ChangeStateEventResp_test(udp_server_t* server , struct sockaddr_in* client_addr, 
                                   socklen_t client_addr_len, CWEncodeBuffer *cwMsg);

int capwap_EchoReq_test(udp_server_t* server , struct sockaddr_in* client_addr, 
                                   socklen_t client_addr_len, CWEncodeBuffer *cwMsg);

int capwap_EchoResp_test(udp_server_t* server , struct sockaddr_in* client_addr, 
                                   socklen_t client_addr_len, CWEncodeBuffer *cwMsg);

int capwap_KeepAlive_test(udp_server_t* server , struct sockaddr_in* client_addr, 
                                   socklen_t client_addr_len, CWEncodeBuffer *cwMsg);







#endif /* UDP_SERVER_H */
