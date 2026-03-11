
/*
#include "../include/assistant/udp_server_block.h"
*/

/**
 * @file udp_server.h
 * @brief UDP服务器头文件
 * @date 2026-01-01
 * 
 * 本文件包含UDP服务器相关的函数声明和结构体定义
 */

#ifndef UDP_SERVER_BLOCK_H
#define UDP_SERVER_BLOCK_H

#include "dType.h"
#include "basic.h"

#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <time.h>
#include <pthread.h>

// 服务器线程句柄
extern pthread_t g_udp_block_server_thread;

// 服务器配置结构体
typedef struct {
    int port;                       // 监听端口
    char ip_addr[INET_ADDRSTRLEN];  // IP地址字符串
    int sockfd;                     // 套接字文件描述符
    struct sockaddr_in server_addr; // 服务器地址
} UDPServerConfig;

// 数据包信息结构体
typedef struct {
    struct sockaddr_in client_addr; // 客户端地址
    socklen_t addr_len;            // 地址长度
    char buffer[BUFFER_SIZE];      // 数据缓冲区
    ssize_t recv_len;              // 接收到的数据长度
    time_t recv_time;              // 接收时间
} PacketInfo;

// 函数声明
int udp_block_server_init(UDPServerConfig *config, int port);
int udp_block_server_start(UDPServerConfig *config);
void udp_block_server_cleanup(UDPServerConfig *config);

void print_udp_block_packet_info(const PacketInfo *pkt_info);
void print_hex_dump(const char *data, size_t length);
void print_ascii_dump(const char *data, size_t length);

#endif // UDP_SERVER_BLOCK_H
