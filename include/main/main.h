/*
#include "../include/main/main.h"
*/
#ifndef MAIN_H
#define MAIN_H


#include "../assistant/tools.h"
#include "../assistant/udp_server_block.h"
#include "../assistant/udp_server.h"
#include "cmd.h"

#define MAX_DEV_C_NUM 6//监控的设备数目

#define MOD_8(num) ((num)-((num) >> 3 << 3))
#define MAX_B(a,b) ((a)>(b)?(a):(b))
#define MIN_B(a,b) ((a)<(b)?(a):(b))

//根数据区
struct root_data
{
    char appName[64];
    
    //fd集合
    fd_set netFds;
    int maxFd;

    //udp server
    udp_server_t* udpServer;

    //stdin fd
    int stdin_fd;

    //cmd
    struct cmd_data_t cmd_data;

};

extern struct root_data g_root;


int test_udp_server_block(int argc, char *argv[]);
int start_udp_server(int argc, char* argv[]);
int setMaxFd(int fd);

#endif // MAIN_H
