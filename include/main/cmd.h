/*
#include "../include/main/cmd.h"
*/
#ifndef CMD_H
#define CMD_H

#include "../assistant/dType.h"

#include "../net/telnet_server.h"

#define SHELLPROMPT "liuliang#:"
#define MAX_PARA 5
#define MAX_QUE 100

#define MAX_FUNC_STR 15

extern float  _app_version_;

typedef union
{
    void (*func)();
    void (*func1)(U32);
    void (*func2)(U32,U32);
    void (*func3)(U32,U32,U32);
    void (*func4)(U32,U32,U32,U32);
    void (*func5)(U32,U32,U32,U32,U32);

} CmdFunc_U;

typedef struct _Cmd_
{
    U8 paraLen; //参数长度
    CmdFunc_U func;
} Cmd_S;

typedef struct
{
    char c[MAX_FUNC_STR];
    Cmd_S *pCmd;
} Que_S;



//cmd数据区
struct cmd_data_t
{
    Que_S g_que[MAX_QUE];
   int qNum;
};


int initCmd();
int setSym(S8 *_sym, void* _func,U8 _paraLen);
void print_sys_ver();

void stdin_proc();

int telnet_cmd_proc(telnet_command_t *cmd);

#endif // CMD_H

	