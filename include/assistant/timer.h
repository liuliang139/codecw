/*
 * File Name: timer.h

#include "../include/assistant/timer.h"

 *
 * This program is free software: you can redistribute it and/or modify it under the terms of the
 * GNU General Public License as published by the Free Software Foundation, either version 3 of
 * the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License along with this program.
 * If not, see <http://www.gnu.org/licenses/>.
 *
 *
 *
 */


#ifndef _TIMER_H_
#define _TIMER_H_
/*
#ifdef __cplusplus
extern "C" {
#endif
*/

#ifdef TRUE
#undef TRUE
#define TRUE			1
#endif

#ifdef FALSE
#undef FALSE
#define FALSE		0
#endif


//#define NDEBUG

#define LINK_FREE			0
#define LINK_ASSIGNED		1
#define LINK_UNDEFINED		2


#pragma pack(1)

typedef union _Para_Val_
{
    char	charPara;
    short	shortPara;
    int		intPara;
    long	longPara;
    unsigned char	uCharPara;
    unsigned short	uShortPara;
    unsigned int 	uIntPara;
    unsigned long	uLongPara;
    void	*voidPara;
} ParaVal;


//typedef unsigned int BOOL;
typedef unsigned long TimerId;
typedef int (*OverTime)(ParaVal);


/* attribute of timer management module */
typedef struct _Timer_Attr_
{
    unsigned int step;		/* precision of the timer, default: 20 ms */
    unsigned int span;		/* Inernal-Loop timer span, default: 1s */
    unsigned int depth;		/* depth of timer array, default: 1000 node */
    unsigned char fuzzyHandle;	/* Fuzzy handling option: 0: permitted; 1: not permitted */
} TimerAttr_T;

/* Timer node, managed by the timer module */
typedef struct _TimerNode_
{
    TimerId id;
    unsigned int timer;		/* ms */
    unsigned int counter;	/* current out-loop counter */
    OverTime handler;
    ParaVal para;
    int linkFlag;			/* 0: in free link; 1: in assigned link; others: illegal */
    struct _TimerNode_ *pNext;
    struct _TimerNode_ *pPrev;
} TIMER_NODE_T;

/* Timer link management structure, for one row */
typedef struct _TimerLink_
{
    TIMER_NODE_T *pNode;		/* start address of the timer node */
    TIMER_NODE_T *pAssignHead;	/* head of the assigned timer link */
    TIMER_NODE_T *pAssignTail;	/* tail of the assigned timer link */
    TIMER_NODE_T *pFreeHead;	/* head of the free timer link */
    TIMER_NODE_T *pFreeTail;	/* tail of the free timer link */
} TIMER_LINK_T;

/* Timer management module struct */
typedef struct _TimerCtrl_
{

    /* Attribute of timer module */
    unsigned int _step;	//
    unsigned int _span;	//
    unsigned int _depth;//
    unsigned char _fuzzyHandle; 

    /* For memory pool management */
    char *_pMemStart;
    char *_pMemEnd;
    char *_pMemTemp;

    /* Current time that should be checked */
    unsigned int _currentTime;

    /* Double link that manage a row of timer node */
    TIMER_LINK_T *_pTimerLink;

    /* Used for statistics */
    unsigned long _totalNum;
//	unsigned long _freeNum;

} TIMER_CTRL_T;

#pragma pack()



/*
 * Initialize the timer module
 * If pTimer == NULL, the default value will be used.
 */
extern int initTimer (TIMER_CTRL_T *pTimerCtrl, TimerAttr_T *pTimeAttr);

/*
 * Set/start a timer
 * the unit of parameter 'timer' is 'ms'
 */
//extern TimerId setTimer(struct _TimerCtrl_ *pCtrl, const int timer, OverTime overTime, ParaVal para);

/* Cancel/stop a timer with the timer ID */
//extern int cancelTimer(struct _TimerCtrl_ *pTimerCtrl, TimerId tId);

/* Check the overtime timer */
//extern int checkTimer(struct _TimerCtrl_ *pTimerCtrl);

/* Destroy the timer module */
//extern int destroyTimer (TIMER_CTRL_T *pTimerCtrl);

/* Getting how many timers are allocated */
//extern unsigned long busyTimer(TIMER_CTRL_T *pCtrl);

/* Getting how many timers are free */
//extern unsigned long freeTimer(TIMER_CTRL_T *pCtrl);

/* Getting total number of timer */
struct cmt_int_timeinfo
{
    unsigned long num20;
    unsigned long h_tod;
    unsigned long tod;
    unsigned char tenthsec;
    unsigned char curtod[7];
};

unsigned long totalTimer(TIMER_CTRL_T *pCtrl);
TimerId setTimer(TIMER_CTRL_T *pCtrl, const int timer, OverTime overTime, ParaVal para);
int cancelTimer(TIMER_CTRL_T *pCtrl, TimerId tId);
int checkTimer(TIMER_CTRL_T *pCtrl);

/*#ifdef __cplusplus
}
#endif
*/

#endif /* _TIMER_H_ */