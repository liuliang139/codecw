/**
 * @file telnet_server.c
 * @brief Telnet服务器
 * @date liuliang 2026-01-25
 * 
 * 本文件包含Telnet服务器的实现
 */
#include "../include/assistant/assistant.h"
#include "../include/assistant/timer_proc.h"
#include "../include/net/telnet_server.h"


// 检查是否为十六进制数字字符
int is_hex_digit(char c) 
{
    return (c >= '0' && c <= '9') || 
           (c >= 'a' && c <= 'f') || 
           (c >= 'A' && c <= 'F');
}

//telent命令回显
void telnets_echo(telnet_client_t *client, char *data, int len) 
{
    if(!client || !data || len <= 0) 
    {
        errorLog("%s,Invalid client or data for echo\n", __func__);
        return;
    }

    //调试打印，后面去掉
    //debugLog("%s,Echoing back to client[len:%d]: '%.*s'\n", __func__, len, len, data);

    client->send_bytes += len;
    send(client->sockfd, data, len, 0);
}

/*
* telnet命令解析
*/
int telnet_cmd_parse(char *cmd_str, telnet_command_t *cmd)
{
    int str_len = 0;
    int offset = 0;
    char *token;
    char *saveptr;
    char str_copy[TELNET_CMD_MAX_LEN*2] = {0};

    if (cmd_str == NULL || cmd == NULL) 
    {
        return -1; // 参数错误
    }

    str_len = strlen(cmd_str);
    if (str_len == 0 || str_len >= TELNET_CMD_MAX_LEN*2) 
    {
        errorLog("%s,Invalid command string length: %d\n", __func__, str_len);
        return -1; 
    }

    // 初始化结构体
    memset(cmd, 0, sizeof(telnet_command_t));
    strncpy(str_copy, cmd_str, sizeof(str_copy) - 1);

    // 去除首尾空格
    char *start = str_copy;
    while (isspace(*start))
    {
        start++;
        offset++;
        if(offset >= str_len - 1) 
        {
            errorLog("%s,Command string is all whitespace\n", __func__);
            return -1; // 全是空格
        }
    }

    char *end = start + strlen(start) - 1;
    while (end > start && isspace(*end)) 
    {
        *end = '\0';
        end--;
    }

    int is_first_token = 1;

    // 第一次分割，处理命令部分
    token = strtok_r(start, " ", &saveptr);
    while (token != NULL) 
    {
        // 检查是否为参数（以"arg="开头）
        if (strncmp(token, "arg=", 4) == 0) 
		{
            if(cmd->arg_count >= TELNET_ARG_MAX_COUNT) 
            {
                // 参数过多
                return -2;
            }

            // 提取参数值
            char *arg_value = token + 4; // 跳过"arg="
            
            // 验证参数值是否为有效数字
            for (int i = 0; arg_value[i] != '\0'; i++) 
            {
                if (!isdigit(arg_value[i])) 
                {
                    errorLog("%s,Invalid argument value: %s\n", __func__, arg_value);
                    return -2; // 非法字符
                }
            }
            
            if (strlen(arg_value) > 0) 
            {
                cmd->arg[cmd->arg_count] = strtoul(arg_value, NULL, 10);
                cmd->arg_count++;
            } 
            else 
            {
                errorLog("%s,Empty argument value\n", __func__);
                return -2;
            }
        }
        else
        {
            // 这是命令的一部分
            if (is_first_token) 
            {
                strncpy(cmd->cmd, token, TELNET_CMD_MAX_LEN - 1);
                is_first_token = 0;
            } 
            else 
            {
                //拼接命令
                strncat(cmd->cmd, " ", TELNET_CMD_MAX_LEN - strlen(cmd->cmd) - 1);
                strncat(cmd->cmd, token, TELNET_CMD_MAX_LEN - strlen(cmd->cmd) - 1);
            }
        }

        token = strtok_r(NULL, " ", &saveptr);
    }

    if (strlen(cmd->cmd) == 0) 
    {
        errorLog("%s,No command str found in input string\n", __func__);
        return -3;
    }

    return 0;
}


// 处理客户端命令
void telnets_command_proc(telnet_client_t *client, char *command) 
{
    int ret = 0;
    telnet_command_t cmd;

    memset(&cmd, 0, sizeof(cmd));
    
    // 解析命令和参数
    ret = telnet_cmd_parse(command, &cmd);
    if (ret != 0) 
    {
        char *error_msg = "\r\nInvalid command format. Type 'help' for available commands.\r\n";
        telnets_echo(client, error_msg, strlen(error_msg));
        return;
    }

    debugLog("%s,Parsed command: cmd='%s', arg_count=%d\n", __func__, cmd.cmd, cmd.arg_count);

    // 转换为小写以便比较
    for (int i = 0; cmd.cmd[i]; i++) 
    {
        cmd.cmd[i] = tolower(cmd.cmd[i]);
    }
    
    // 处理命令
    if (strcmp(cmd.cmd, "help") == 0) 
    {
        char *help_msg = 
            "\r\nAvailable commands:\r\n"
            "  ver          - Show version\r\n"
            "  flog on      - Open file log\r\n"
            "  flog off     - Close file log\r\n"
            "  flog arg=x   - Open flog with level\r\n"
            "  link         - Show manage link, ip link, com link stat\r\n"
            "  phone        - Show telephone, link, call history\r\n"
            "  channel      - Show channel status\r\n"
            "  telnet stat  - Show telnet status\r\n"
            "  route fdma   - Set FDMA route table\r\n"
            "  route tdma   - Set TDMA route table\r\n"
            "  test key     - Test key input\r\n"
            "  test led     - Test LED output\r\n"
            "  test lcd     - Test LCD display\r\n";

        telnets_echo(client, help_msg, strlen(help_msg));
    }
    else if (strcmp(cmd.cmd, "time") == 0 || strcmp(cmd.cmd, "date") == 0)
    {
        time_t now = time(NULL);
        struct tm *tm_info = localtime(&now);
        char time_str[64];
        strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", tm_info);
        
        char response[128];
        snprintf(response, sizeof(response), "\r\nCurrent time: %s\r\n", time_str);
        telnets_echo(client, response, strlen(response));
    }
    else if (strcmp(cmd.cmd, "clear") == 0) 
    {
        // 发送ANSI清屏序列
        char *clear_screen = "\033[2J\033[H";
        telnets_echo(client, clear_screen, strlen(clear_screen));
    }
    else if (strcmp(cmd.cmd, "quit") == 0 || strcmp(cmd.cmd, "exit") == 0) 
    {
        char *bye_msg = "\r\nGoodbye!\r\n";
        telnets_echo(client, bye_msg, strlen(bye_msg));

        //关闭标记，在外面处理关闭和资源释放
        client->closed = 1;
    }
    else 
    {
        //用户命令
        cmd.client = client;
        //memset(client->echo, 0, sizeof(client->echo));
        client->echo_len = 0;
        g_telnet_server->cmd_callback(&cmd);
    }
}



// 处理Telnet命令
void telnets_handle_commands(telnet_client_t *client, const char *data, int len) 
{
    for (int i = 0; i < len; i++) 
    {
        unsigned char c = data[i];
        
        switch (client->telnet_state) 
        {
            case 0:  // 正常状态
                if (c == TELNET_IAC) 
                {
                    client->telnet_state = 1;  // 进入命令状态
                }
                break;
                
            case 1:  // 接收到IAC
                if (c == TELNET_WILL || c == TELNET_WONT || 
                    c == TELNET_DO || c == TELNET_DONT) 
                {
                    client->telnet_state = 2;  // 需要读取选项
                } 
                else if (c == TELNET_SB) 
                {
                    client->telnet_state = 3;  // 子协商开始
                } 
                else if (c == TELNET_IAC) 
                {
                    // 双IAC，表示数据0xFF
                    client->telnet_state = 0;
                } 
                else 
                {
                    client->telnet_state = 0;  // 其他命令，返回正常状态
                }
                break;
                
            case 2:  // 读取选项
                // 这里可以添加选项处理逻辑
                client->telnet_state = 0;
                break;
                
            case 3:  // 子协商
                if (c == TELNET_IAC) 
                {
                    client->telnet_state = 4;  // 可能子协商结束
                }
                break;
                
            case 4:  // 子协商中的IAC
                if (c == TELNET_SE) 
                {
                    client->telnet_state = 0;  // 子协商结束
                } 
                else if (c == TELNET_IAC)
                {
                    client->telnet_state = 3;  // 双IAC，继续子协商
                } 
                else 
                {
                    client->telnet_state = 3;  // 其他情况
                }
                break;
        }
    }
}


/*
* telents 处理客户端数据
*/
void telnets_recv_data_proc(telnet_server_t *server, int client_index) 
{
    static char buffer[TELNET_BUFFER_SIZE];

    telnet_client_t *client = server->clients[client_index];
    if (!client) 
    {
        return;
    }
    
    memset(buffer, 0, sizeof(buffer));
    
    // 接收数据
    int bytes_received = recv(client->sockfd, buffer, sizeof(buffer) - 1, 0);

    if (bytes_received <= 0) 
    {
        // 连接关闭或错误
        if (bytes_received == 0) 
        {
            debugLog("%s,Client %s:%d disconnected (slot %d)\n", __func__,
                     inet_ntoa(client->addr.sin_addr),
                     ntohs(client->addr.sin_port),
                     client_index);
        } 
        else 
        {
            debugLog("%s, Recv error on client %s:%d (slot %d)", __func__,
                     inet_ntoa(client->addr.sin_addr),
                     ntohs(client->addr.sin_port),
                     client_index);
        }
        
        telnets_remove_client(server, client_index);
        return;
    }

    client->recv_bytes += bytes_received;
    
    // 更新最后活动时间
    client->last_active = get_current_time();
    
    // 处理Telnet命令
    telnets_handle_commands(client, buffer, bytes_received);
    
    // 处理实际数据
    for (int i = 0; i < bytes_received; i++) 
    {
        // 忽略Telnet命令序列
        if (client->telnet_state != 0) 
        {
            continue;
        }
        
        char c = buffer[i];
        
        // 处理回退键
        if (c == 127 || c == 8) 
        {  
            // Backspace or Delete
            if (client->buffer_len > 0) 
            {
                client->buffer_len--;

                // 发送退格序列
                char *backspace = "\b \b";
                telnets_echo(client, backspace, strlen(backspace));
                
            }
            continue;
        }
        
        // 处理回车换行
        if (c == '\r' || c == '\n') 
        {
            if (client->buffer_len > 0) 
            {
                client->buffer[client->buffer_len] = '\0';
                
                // 回显命令
                telnets_echo(client, "\r\n", 2);
                
                sem_wait(&gTimer._timerLock_);
                // 处理命令
                telnets_command_proc(client, client->buffer);
                sem_post(&gTimer._timerLock_);
                
                // 重置缓冲区
                memset(client->buffer, 0, sizeof(client->buffer));
                client->buffer_len = 0;
            } 
            else 
            {
                // 空行，只发送新提示符
                telnets_send_prompt(client);
            }

            if(client->closed) 
            {
                telnets_remove_client(server, client_index);
                return;
            }
            continue;
        }
        
        // 处理普通字符
        if (client->buffer_len < (int)sizeof(client->buffer) - 1 && isprint(c)) 
        {
            client->buffer[client->buffer_len++] = c;
            
            // 回显字符--crt自动回显了
            //send(client->sockfd, &c, 1, 0);
        }
    }
}


