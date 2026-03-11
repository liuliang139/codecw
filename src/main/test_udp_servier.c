/**
 * @file main.c
 * @brief UDP服务器主程序
 * @details 程序入口，处理命令行参数，启动服务器
 */

#include "../include/assistant/udp_server.h"
#include "../include/main/main.h"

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


/**
 * @brief 显示程序使用说明
 * @param program_name 程序名称
 */
void print_udp_server_usage(const char* program_name) 
{
    printf("用法: %s [选项]\n", program_name);
    printf("选项:\n");
    printf("  -p PORT     指定服务器端口（默认: %d）\n", DEFAULT_UDP_PORT);
    printf("  -h          显示此帮助信息\n");
    printf("\n示例:\n");
    printf("  %s -p 9999       启动服务器在端口9999\n", program_name);
    printf("  %s               启动服务器在默认端口%d\n", program_name, DEFAULT_UDP_PORT);
}

/**
 * @brief 信号处理函数，用于优雅地关闭服务器
 * @param sig 信号编号
 */
// void signal_handler(int sig) {
//     printf("\n接收到信号 %d，正在关闭服务器...\n", sig);
//     // 信号处理函数中不做复杂操作，只设置标志
// }

/**
 * @brief 主函数
 */
int start_udp_server(int argc, char* argv[]) 
{
    int port = DEFAULT_UDP_PORT;
    
    // 解析命令行参数
    int opt;
    while ((opt = getopt(argc, argv, "p:h")) != -1) 
    {
        switch (opt) {
            case 'p':
                port = atoi(optarg);
                if (port <= 0 || port > 65535) 
                {
                    fprintf(stderr, "错误: 端口号必须在1-65535之间\n");
                    return EXIT_FAILURE;
                }
                break;

            case 'h':
                print_udp_server_usage(argv[0]);
                return EXIT_SUCCESS;

            default:
                fprintf(stderr, "错误: 未知选项 '%c'\n", opt);
                print_udp_server_usage(argv[0]);
                return EXIT_FAILURE;
        }
    }
    
    // 注册信号处理函数
    // signal(SIGINT, signal_handler);  // Ctrl+C
    // signal(SIGTERM, signal_handler); // 终止信号
    
    printf("\nLinux非阻塞UDP服务器启动:\n");
    printf("====================\n");
    
    // 初始化服务器
    g_root.udpServer = udp_server_init(port);
    if (!g_root.udpServer) 
    {
        fprintf(stderr, "服务器初始化失败\n");
        return EXIT_FAILURE;
    }

    FD_SET(g_root.udpServer->sockfd, &g_root.netFds);
    g_root.maxFd = MAX_B(g_root.maxFd, g_root.udpServer->sockfd);
    
    // 运行服务器
    //udp_server_run(g_root.udpServer);
    
    // 清理服务器资源
    //udp_server_cleanup(server);
    
    return EXIT_SUCCESS;
}