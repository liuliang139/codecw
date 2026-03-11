/**
 * @file telnet_cmd.c
 * @brief 处理Telnet命令
 * @date liuliang 2026-02-25
 * 
 */


#include "../include/assistant/assistant.h"
#include "../include/assistant/tools.h"
#include "../include/net/telnet_server.h"

#include "../include/main/main.h"
#include "../include/main/cmd.h"


/*
* 处理ver命令
*/
U32 telnet_cmd_ver(telnet_command_t *cmd)
{
    U32 offset = 0;
    int buf_size = TELNET_BUFFER_SIZE;
    char *buffer = cmd->client->echo;

    offset += snprintf(buffer + offset, buf_size - offset, 
                        "System Version Information:\r\n");
    offset += snprintf(buffer + offset, buf_size - offset, 
                        "APP Version           : v%.1f\r\n", _app_version_);
    offset += snprintf(buffer + offset, buf_size - offset, 
                        "Program Build Time Is : %s--%s\r\n\r\n", __TIME__, __DATE__);

    cmd->client->echo_len = offset;
    telnets_echo(cmd->client, buffer, offset);

    return 0;
}

/*
* 处理flog on命令
*/
U32 telnet_cmd_flog_on(telnet_command_t *cmd)
{
    U32 offset = 0;
    int buf_size = TELNET_BUFFER_SIZE;
    char *buffer = cmd->client->echo;

    glogFileFlag = 255;
    offset += snprintf(buffer + offset, buf_size - offset, 
                        "File logging enabled. glogFileFlag=%d\r\n", glogFileFlag);

    cmd->client->echo_len = offset;
    telnets_echo(cmd->client, buffer, offset);

    return 0;
}

/*
* 处理flog off命令
*/
U32 telnet_cmd_flog_off(telnet_command_t *cmd)
{
    U32 offset = 0;
    int buf_size = TELNET_BUFFER_SIZE;
    char *buffer = cmd->client->echo;
 
    glogFileFlag = 0;
    offset += snprintf(buffer + offset, buf_size - offset, 
                        "File logging disabled. glogFileFlag=%d\r\n", glogFileFlag);

    cmd->client->echo_len = offset;
    telnets_echo(cmd->client, buffer, offset);

    return 0;
}

/*
* 处理 flog arg=1 命令   ERR_PRINT=0x08,  DEBUG_PRINT=0x40,
*/
U32 telnet_cmd_flog_arg(telnet_command_t *cmd)
{
    U32 offset = 0;
    int buf_size = TELNET_BUFFER_SIZE;
    char *buffer = cmd->client->echo;

    if(cmd->arg_count != 1) 
    {
        offset += snprintf(buffer + offset, buf_size - offset, 
                            "Invalid argument count for flog command. Expected 1, but %d\r\n", cmd->arg_count);
    }
    else
    {
        glogFileFlag = cmd->arg[0];
        offset += snprintf(buffer + offset, buf_size - offset, 
                            "File logging set to %d. \r\n", cmd->arg[0]);
    }

    cmd->client->echo_len = offset;
    telnets_echo(cmd->client, buffer, offset);

    return 0;
}



/*
处理telnet stat命令

----------------------Telnet Server Info----------------------
Server ip: 1.1.1.1  Port: 23   ListenFD: 1234  start time: 2026.2.25 12:00:00

----------------------Telnet Client Info----------------------
Client FD:1111, IP: 1.2.3.4,  Port:5555,  State:0, recv:1111, send 2222, Login time:
*/
U32 telnet_cmd_tels_stat(telnet_command_t *cmd)
{
    int i = 0;
    U32 offset = 0;
    int buf_size = TELNET_BUFFER_SIZE;
    char *buffer = cmd->client->echo;
    telnet_client_t *client = NULL;

    offset += snprintf(buffer + offset, buf_size - offset, 
                        "---------------------------------Telnet Server Info---------------------------------\r\n");
    offset += snprintf(buffer + offset, buf_size - offset, 
                        "Server ip: any,  Port: %d,   Listen fd: %d,  start time: %s\r\n\r\n", 
                        g_telnet_server->port, g_telnet_server->listen_sockfd, g_telnet_server->start_time);


    offset += snprintf(buffer + offset, buf_size - offset, 
                        "---------------------------------Telnet Client Info---------------------------------\r\n");

    for(i = 0; i < TELNET_MAX_CLIENTS; i++)
    {
        client = g_telnet_server->clients[i];
        if(!client)
        {
            continue;
        }

        offset += snprintf(buffer + offset, buf_size - offset, 
                            "Client fd:%d, IP: %s,  Port:%d,  State:%d, recv:%u, send:%u, Login time:%s\r\n", 
                            client->sockfd, inet_ntoa(client->addr.sin_addr), ntohs(client->addr.sin_port), 
                            client->telnet_state, client->recv_bytes, client->send_bytes, client->login_time);
    }

    cmd->client->echo_len = offset;
    telnets_echo(cmd->client, buffer, offset);

    return 0;
}

/*
* 处理Telnet命令  
*/
int telnet_cmd_proc(telnet_command_t *cmd)
{
    char echo_buf[1024] = {0};

    if(!cmd || !cmd->client) 
    {
        errorLog("%s,Invalid command or client state\n", __func__);
        return -1;
    }

    //ver
    if(strcmp(cmd->cmd, "ver") == 0)
    {
        telnet_cmd_ver(cmd);
    }
    else if (strcmp(cmd->cmd, "flog on") == 0)
    {
        telnet_cmd_flog_on(cmd);
    }
    else if (strcmp(cmd->cmd, "flog off") == 0)
    {
        telnet_cmd_flog_off(cmd);
    }
    else if(strcmp(cmd->cmd, "flog") == 0)
    {
        telnet_cmd_flog_arg(cmd);
    }
    else if(strcmp(cmd->cmd, "telnet stat") == 0)
    {
        telnet_cmd_tels_stat(cmd);
    }
    else
    {
        //debugLog("%s,unknown command: cmd='%s', arg_count=%d\n", __func__, cmd->cmd, cmd->arg_count);
        snprintf(echo_buf, sizeof(echo_buf)-1, "unknown command: '%s' with %d arguments\r\n", cmd->cmd, cmd->arg_count);
        telnets_echo(cmd->client, echo_buf, strlen(echo_buf)); // 回显命令信息
    }

    return 0;

}

