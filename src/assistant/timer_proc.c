#include <fcntl.h>
#include <sys/ioctl.h>
#include <pthread.h>

//#include "main/global.h"
#include "../include/assistant/timer_proc.h"
#include "../include/assistant/assistant.h"

struct timer_pro_t gTimer;


/*
*  20ms processing function
*/
static void _20msProc()
{
    //subSys20msProc();
}

/* 20ms Timer thread, generate by interrupt later */
static void * _timerThreadPolling(void *p)
{
    U32 mstimer = TIMER_BASE_MS * 1000;
    struct timeval timer;

    int i = 0;
    char timeBuff[32] = {0};

    //消除编译器警告
    if(p != NULL)
        p = NULL;

    while(!gTimer.TimerThreadCancel)
    {
        timer.tv_sec = 0;
        timer.tv_usec = mstimer;
        if(select(0, NULL, NULL, NULL, &timer) == -1)
            continue;

        //debug print
        i++;
        if(i==1 || (i%3000==0))  //每分钟打印一次
        {
            get_current_time_sting(timeBuff);
            printf("%s _timerThreadPolling %d...\n", timeBuff, i);
        }

        sem_wait(&gTimer._timerLock_);
        _20msProc(); // 20ms processing
        scanTimer();
        sem_post(&gTimer._timerLock_);
    }

    return NULL;
}


/* Start a timer */
TimerId startTimer(int timer, OverTime handler, ParaVal para)
{
    TimerId i=0;

    //精度20ms
    if(timer < 20)
    {
        printf("%s, timer %d too small, the minimum is 20 ms.\n", __func__, timer);
        timer = 20;
    }

    i=setTimer(&gTimer.TimerCtrl, timer, handler, para);
    return i;
}

/* Stop a timer */
int stopTimer(TimerId *id)
{
	int i=-1;
	if(*id!=0)
	{
	    i= cancelTimer(&gTimer.TimerCtrl, *id);
	    *id=0;
    }
    return i;
}

/* Scan all the timer */
int scanTimer()
{
    int i=0;
    i= checkTimer(&gTimer.TimerCtrl);
    return i;
}

/* Initialize the timer thread */
int initTimerThread()
{
    if(pthread_create(&gTimer.TimerThread, NULL, _timerThreadPolling, NULL) != 0)
    {
        perror("timer thread create failed.");
        return -1;
    }

    printf("Timer thread started.\n");
    return 0;
}

/*
 * 定时器初始化 
 */
int _init_timer()
{
    TimerAttr_T timeAttr;

    timeAttr.step = TIMER_BASE_MS;   //20ms
    timeAttr.span = 8;
    timeAttr.depth = 4;
    timeAttr.fuzzyHandle = 1;
    if(initTimer(&gTimer.TimerCtrl, &timeAttr) != 0)
    {
        printf("%s,initTimer: failure.", __func__);
        return -1;
    }

    if(sem_init(&gTimer._timerLock_, 0, 1) != 0)
        return -1;

    //启时间线程
    if(initTimerThread() != 0)
    {
        return -1;
    }

    return 0;
}



