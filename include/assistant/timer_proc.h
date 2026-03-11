/*
 * File Name: timerProc.h
 * Abstract:  定时器处理函数头文件
 *
 * 
#include "../include/assistant/timer_proc.h"

 */

#ifndef _TIMERPROC_H_
#define _TIMERPROC_H_

#include <semaphore.h>
#include "assistant/dType.h"
#include "assistant/timer.h"

#define TIMER_BASE_MS 20     //20ms

/*
* 定时器处理结构
*/
struct timer_pro_t
{
    pthread_t		TimerThread;  //定时器线程

    TIMER_CTRL_T TimerCtrl;       //定时器控制结构

    unsigned int TimerThreadCancel;

    sem_t _timerLock_;
};

TimerId startTimer(int timer, OverTime handler, ParaVal para);
int stopTimer(TimerId *id);
int scanTimer();
int _init_timer();

extern struct timer_pro_t gTimer;

#endif
