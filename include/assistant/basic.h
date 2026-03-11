/**
 * @file basic.h
 * @brief 基本配置头文件
 * @date 2026-01-01
 * 
 * 本文件包含基本配置相关的宏定义
 */

#ifndef BASIC_H
#define BASIC_H

// UDP默认配置
#define DEFAULT_BLOCK_PORT 9001      // UDP阻塞默认端口号  9001
#define DEFAULT_UDP_PORT 5246        // UDP非阻塞默认端口号  9002
#define BUFFER_SIZE 4096             // 缓冲区大小
#define MAX_CLIENTS 10               // 最大客户端数（用于显示目的）
#define TIMEOUT_SEC 0                // 超时时间（秒）
#define TIMEOUT_USEC 100*1000        // 超时时间（微秒）


#endif // BASIC_H