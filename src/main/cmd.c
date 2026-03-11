/*******************************************************************/
/* File Description: 交互命令                                       */
/* File Author: liuliang                                           */
/* File date: 2025.12                                              */
/*******************************************************************/
#include <pthread.h>

#include "../include/main/cmd.h"
#include "../include/main/main.h"
#include "../include/assistant/assistant.h"
#include "../include/assistant/timer_proc.h"



float  _app_version_= 1.2;
U8 gStartTime[7];

static void _sysExit()
{
    exit(0);
}

void print_sys_ver()
{
    printf("System Version Information:\n");
    printf("\t APP Version:           v%.1f\n", _app_version_);
    printf("\t Program Build Time Is: %s--%s\n",__TIME__,__DATE__);
}


int otTestfunc(ParaVal _var)
{
    char timeBuff[32] = {0};
    unsigned long tid = (unsigned long)_var.uLongPara;

    get_current_time_sting(timeBuff);
    printf("%s %s:Timer Test Timeout! TimerId=%lu\n", timeBuff, __func__, tid);

    return 0;
}

/*
timertest 1
timertest 10
timertest 19
timertest 20
timertest 50
timertest 3000
*/
void timer_test(U32 timeout_ms)
{
    TimerId tid = 0;
    char timeBuff[32] = {0};

    get_current_time_sting(timeBuff);

    tid = startTimer(timeout_ms, otTestfunc, (ParaVal)tid);
    printf("%s %s:Timer[%lu] Test Start! Timeout=%u ms\n", timeBuff, __func__, tid, timeout_ms);
}


/////////////////////////////////////////////////////////////////////////
//num:1-600
//806-821
int g_table_insert(S8 *_sym, Cmd_S*pCmd)
{
    if(sizeof(_sym) > MAX_FUNC_STR)
    {
        printf("cmd str too long\n");
        return -1;
    }

    if(g_root.cmd_data.qNum == MAX_QUE)
    {
        printf("str que too small\n");
        return -1;
    }

    strcpy(g_root.cmd_data.g_que[g_root.cmd_data.qNum].c,_sym);
    g_root.cmd_data.g_que[g_root.cmd_data.qNum].pCmd=pCmd;
    g_root.cmd_data.qNum++;

    printf("cmd table insert %s, cmd count %d\n",_sym, g_root.cmd_data.qNum);

    return 0;
}

/**
 * 设置命令符号
 */
int setSym(S8 *_sym, void* _func, U8 _paraLen)
{
    Cmd_S*pCmd;

    if(_paraLen>MAX_PARA)//最大支持的参数是5
        return -1;

    pCmd=(Cmd_S*)malloc(sizeof(Cmd_S));
    if(!pCmd)
        return -1;

    pCmd->paraLen=_paraLen;

    switch(_paraLen)
    {
    case 0:
        pCmd->func.func=_func;
        break;
    case 1:
        pCmd->func.func1=_func;
        break;
    case 2:
        pCmd->func.func2=_func;
        break;
    case 3:
        pCmd->func.func3=_func;
        break;
    case 4:
        pCmd->func.func4=_func;
        break;
    case 5:
        pCmd->func.func5=_func;
        break;
    }

    g_table_insert(_sym,pCmd);

    return 0;
}


Cmd_S* table_lookup(S8 *_sym)
{
    int i=0;
    int r=0;

    for(; i<MAX_QUE; i++)
    {
        if((r=strcmp(_sym,g_root.cmd_data.g_que[i].c))==0)
            return g_root.cmd_data.g_que[i].pCmd;
    }

    return 0;
}

static int proCmd(char *buff,U8 _len)
{
    char c[MAX_PARA+1][256],*p[MAX_PARA+1];//第一个是函数，5个参数
    int i = 0,j=0,k=0,num=0;
    U32 para[MAX_PARA];
    Cmd_S*pCmd=0;

    for(; k<=MAX_PARA; k++)
        p[k]=c[k];

    for(k=0; k<_len; k++)
    {
        c[i][j]=*(buff+k);
        if(c[i][j]==' '||c[i][j]==0x0a)//空格回车
        {
            c[i][j]='\0';
            if(++i>MAX_PARA)
            {
                printf("para num too much len=%d\n",i-1);
                return -1;
            }
            //break;
            j=0;
        }
        else j++;
    }

    for(; num<i-1; num++)
        para[num]=atoi(p[num+1]);

    pCmd=(Cmd_S*)table_lookup(p[0]);

    // info("paraNum=%d,Input paraNum=%d\n",pCmd->paraLen,i);
    //printf("func=%s,p1=%d,p2=%d,p3=%d,p4=%d,p5=%d\n",p[0],para[0],para[1],para[2],para[3],para[4]);
    if(!pCmd)
        return -1;

    if(pCmd->paraLen!=i-1)
    {
        printf("para num no Matching paraNum=%d,Input paraNum=%d\n",pCmd->paraLen,i-1);
        return -1;
    }

    switch(pCmd->paraLen)
    {
    case 0:
        pCmd->func.func();
        break;
    case 1:
        pCmd->func.func1(para[0]);
        break;
    case 2:
        pCmd->func.func2(para[0],para[1]);
        break;
    case 3:
        pCmd->func.func3(para[0],para[1],para[2]);
        break;
    case 4:
        pCmd->func.func4(para[0],para[1],para[2],para[3]);
        break;
    case 5:
        pCmd->func.func5(para[0],para[1],para[2],para[3],para[4]);
        break;
    }
    return 0;
}

/*
* @brief 处理标准输入命令
*/
void stdin_proc()
{
    char buff[256]={0};

    if(fgets(buff, sizeof(buff), stdin) == NULL)
    {
        if(strlen(buff) == sizeof(buff) - 1)
        {
            printf("Command buff is not enough\n");
        }
        return;
    }

    fprintf(stderr,SHELLPROMPT); //stderr not buffered
    
    if(buff[0]==10)
        return;
        
    if(proCmd(buff,strlen(buff)) != 0)
    {
        printf("Fail to proCmd\n");
        return;
    }
}


/*
* @brief 注册人机命令
*/
static int _initCmdSym()
{
    setSym("exit",_sysExit,0);
    setSym("ver", print_sys_ver,0);
    setSym("timertest", timer_test,1); //获取当前时间，返回14字节的十进制时间
    return 0;
}


/*
* @brief 初始化命令处理模块
*/
int initCmd()
{
    if(_initCmdSym() != 0)
    {
        printf("Fail to init command symbols\n");
        return -1;
    }
    
    //stdin文件描述符是0;
    g_root.stdin_fd = STDIN_FILENO;
    FD_SET(g_root.stdin_fd, &g_root.netFds);
    g_root.maxFd=MAX_B(g_root.maxFd,g_root.stdin_fd);

    return 0;
}
