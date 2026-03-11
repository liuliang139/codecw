
/**
 * @brief UDP服务器测试程序
 * 
 * 本文件包含UDP服务器的主函数
 */
//#include <signal.h>
#include "../include/assistant/udp_server_block.h"

/******************************************************************** 

./app 9001

测试连接:
在另一个终端中执行:
# 发送测试消息
echo "Hello World" | nc -u -w1 127.0.0.1 9001

# 或者使用交互模式
nc -u 127.0.0.1 9001
# 然后输入任意消息

********************************************************************/

// 全局变量，用于信号处理
static UDPServerConfig server_config;
static volatile int running = 1;

/**
 * @brief 信号处理函数
 * 
 * @param sig 信号编号
 */
// void signal_handler(int sig) 
// {
//     printf("\n收到信号 %d, 正在停止服务器...\n", sig);
//     running = 0;
// }

//线程处理函数，接收udp数据处理
void* udp_block_server_running_task(void* pport) 
{
    int port = *(int*)pport;
    
    printf("udp_block_server_running_task: port %d\n", port);
    // 设置信号处理
    //signal(SIGINT, signal_handler);
    //signal(SIGTERM, signal_handler);
    
    // 初始化服务器
    if (udp_block_server_init(&server_config, port) < 0) 
    {
        fprintf(stderr, "服务器初始化失败\n");
    }
    
    // 启动服务器
    printf("\n按Ctrl+C停止服务器\n");
    printf("========================================\n");
    
    // 运行服务器
    while (running) 
    {
        udp_block_server_start(&server_config);
    }
    
    // 清理资源
    udp_block_server_cleanup(&server_config);
    
    pthread_exit(NULL);
}

/**
 * @brief 测试UDP服务器
 * @param argc 命令行参数个数
 * @param argv 命令行参数数组
 * @return int 程序退出码
 */
int test_udp_server_block(int argc, char *argv[]) 
{
    static int port = DEFAULT_BLOCK_PORT;


    printf("========================================\n");
    printf("        UDP Block Server v1.0\n");
    printf("========================================\n");
    
    // 解析命令行参数
    if (argc == 2) 
    {
        port = atoi(argv[1]);
        if (port <= 0 || port > 65535) 
        {
            fprintf(stderr, "错误: 端口号必须在1-65535之间\n");
            return 1;
        }
    } 
    else if (argc > 2) 
    {
        fprintf(stderr, "用法: %s [端口号]\n", argv[0]);
        fprintf(stderr, "示例: %s 8888\n", argv[0]);
        return 1;
    }

    // 创建服务器线程
    if (pthread_create(&g_udp_block_server_thread, NULL, udp_block_server_running_task, &port) != 0) 
    {
        perror("pthread_create failed\n");
        return 1;
    }

    printf("udp block server thread create success: thread id %lu\n", 
            g_udp_block_server_thread);

    return 0;
}