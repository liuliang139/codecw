/*
 * File Name: timer.c
    这是一个基于时间轮算法的C语言定时器实现。让我详细分析其实现原理和代码结构：

    核心设计原理
    1. 时间轮算法（Timing Wheel）
    使用分层时间轮结构，将时间分成多个"槽"（slot）
    每个槽对应一个时间间隔（由_step控制，默认20ms）
    定时器根据超时时间被分配到不同的槽中

    2. 数据结构层次

    TIMER_CTRL_T (控制结构)
        ↓
    TIMER_LINK_T[] (时间轮数组，每个元素管理一个时间槽)
        ↓
    TIMER_NODE_T[] (每个槽内的定时器节点链表)
   
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <assert.h>
#include <stdarg.h>
#include  <pthread.h>
#include "../include/assistant/timer.h"
#include "assistant/assistant.h"


int printTimer(TIMER_CTRL_T *pCtrl)
{
    unsigned int i, j;
    TIMER_LINK_T *pLink = NULL;
    TIMER_NODE_T *pNode = NULL;

    assert(pCtrl != NULL);

    for(i = 0; i < pCtrl->_span; i++)
    {
        pLink = pCtrl->_pTimerLink+i;
        printf("pTimerLink-%d(%p): \n", i, pLink);

        printf("FreeLink: ");
        pNode = pLink->pFreeHead;
        if(pNode != NULL)
        {
            j = 0;
            for(; pNode != NULL; pNode = pNode->pNext)
            {
                printf("Node%d(%p)->", j++, pNode);
                if(j > 100)
                    break;
            }
        }
        printf("NULL\n");

        printf("AssignedLink: ");
        pNode = pLink->pAssignHead;
        if(pNode != NULL)
        {
            j = 0;
            for(; pNode != NULL; pNode = pNode->pNext)
            {
                printf("Node%d(%p)->", j++, pNode);
                if(j > 100)
                    break;
            }
        }
        printf("NULL\n");

        printf("pLink->pFreeHead=%p, pLink->pFreeTail=%p\n", pLink->pFreeHead, pLink->pFreeTail);
        printf("pLink->pAssignHead=%p, pLink->pAssignTail=%p\n", pLink->pAssignHead, pLink->pAssignTail);
    }

    return 0;
}

/* Test validity of the timer node */
static int testNode(TIMER_CTRL_T *pCtrl, TIMER_LINK_T *pLink)
{
    unsigned int i, j;
    unsigned int ArraySize = 0;
    TIMER_NODE_T *pNode = NULL;
    char *pStart = NULL;
    char *pEnd = NULL;

    assert(pCtrl != NULL);
    assert(pLink != NULL);

    ArraySize = pCtrl->_depth*sizeof(TIMER_NODE_T);
    pStart = (char *)pLink->pNode;
    pEnd = pStart + ArraySize;

    if(pLink->pAssignHead != NULL && pLink->pAssignHead->pPrev != NULL)
    {
        mainPrintf("Assigned link head error, pLink = %p.", pLink);
#ifndef NDEBUG
        printTimer(pCtrl);
#endif
        return -1;
    }
    if(pLink->pAssignHead != NULL && pLink->pAssignTail->pNext != NULL)
    {
        mainPrintf("Assigned link tail error, pLink = %p.", pLink);
#ifndef NDEBUG
        printTimer(pCtrl);
#endif
        return -1;
    }

    /* Assigned link pointer not out of range */
    i = 0;
    for(pNode = pLink->pAssignHead; pNode != NULL; pNode=pNode->pNext)
    {
        if(++i > pCtrl->_depth)
        {
            mainPrintf("Assigned number error.");
            return -1;
        }
        if((char *)pNode < pStart || ((char *)pNode + sizeof(TIMER_NODE_T)) > pEnd)
        {
            mainPrintf("Assigned link error.");
            return -1;
        }
    }

    if(pLink->pFreeHead != NULL && pLink->pFreeHead->pPrev != NULL)
    {
        mainPrintf("Free link head  error, pLink = %p.", pLink);
#ifndef NDEBUG
        printTimer(pCtrl);
#endif
        return -1;
    }
    if(pLink->pFreeHead != NULL && pLink->pFreeTail->pNext != NULL)
    {
        mainPrintf("Free link tail error, pLink = %p.", pLink);
#ifndef NDEBUG
        printTimer(pCtrl);
#endif
        return -1;
    }

    /* Free link pointer not out of range */
    i = 0;
    for(pNode = pLink->pFreeHead; pNode != NULL; pNode=pNode->pNext)
    {
        if(++i > pCtrl->_depth)
        {
            mainPrintf("Free number error.");
            return -1;
        }
        if((char *)pNode < pStart || ((char *)pNode + sizeof(TIMER_NODE_T)) > pEnd)
        {
            mainPrintf("Free link error.");
            return -1;
        }
    }


    /* Timer ID not out of range */
    i=0;
    j = pCtrl->_depth*(pLink - pCtrl->_pTimerLink);
    for(pNode = pLink->pNode; i++ < pCtrl->_depth; pNode = pNode+1)
    {
        if(pNode->id != ++j)
        {
            mainPrintf("Free link error.");
            return -1;
        }
    }

    return 0;
}

/*
 * Initialize the memory that timer management module would used
 * size: total memory size
 */
static int _initMemPool(TIMER_CTRL_T *pCtrl, unsigned int size)
{
    if(pCtrl == NULL || size == 0)
    {
        assert(pCtrl != NULL);
        assert(size != 0);
        return 0;
    }

    if((pCtrl->_pMemStart =(char *)malloc(size)) == NULL)
    {
        mainPrintf("malloc failed.\n");
        return -1;
    }

    memset(pCtrl->_pMemStart, 0, size);
    pCtrl->_pMemEnd = pCtrl->_pMemStart+size;
    pCtrl->_pMemTemp = pCtrl->_pMemStart;
    return 0;
}

/*
 * Allocate memory from the pool.
 */
static char *_getMem(TIMER_CTRL_T *pCtrl, unsigned int size)
{
    char *p = NULL;

    if(pCtrl == NULL || size == 0)
    {
        assert(pCtrl != NULL);
        assert(size != 0);
        return 0;
    }

    assert(pCtrl->_pMemStart != NULL);
    assert(pCtrl->_pMemEnd != NULL);
    assert(pCtrl->_pMemTemp != NULL);

    p = pCtrl->_pMemTemp;

    pCtrl->_pMemTemp += size;
    if(pCtrl->_pMemTemp  > pCtrl->_pMemEnd)
        return NULL;

    return p;
}

/* Free all the memory in the pool */
static void _freeMemPool(TIMER_CTRL_T *pCtrl)
{
    if(pCtrl == NULL)
    {
        assert(pCtrl != NULL);
        return;
    }

    assert(pCtrl->_pMemStart != NULL);
    assert(pCtrl->_pMemEnd != NULL);
    assert(pCtrl->_pMemTemp != NULL);

    if(pCtrl->_pMemStart != NULL)
        free(pCtrl->_pMemStart);

    pCtrl->_pMemStart = NULL;
    pCtrl->_pMemEnd = NULL;
    pCtrl->_pMemTemp = NULL;
}


/*
 * Add timer node to the tail of the double link
 * pNode: timer node to be add
 * linkInd: 0: Assigned link; 1: Free link; others: error
 */
static int _addNode(TIMER_LINK_T *pLink, TIMER_NODE_T *pNode, int linkInd)
{
    if(pLink== NULL || pNode == NULL)
    {
        assert(pLink != NULL);
        assert(pNode != NULL);
        return -1;
    }

    if(linkInd != LINK_ASSIGNED && linkInd != LINK_FREE)
    {
        assert(linkInd == LINK_ASSIGNED || linkInd == LINK_FREE);
        return -1;
    }

    if(linkInd == LINK_ASSIGNED)  /* Assigned link */
    {
        if(pNode->timer == 0 || pNode->handler == (OverTime)NULL)
        {
            mainPrintf("Add to assigned link: Invalid Node.");
            return 0;
        }
        if(pNode->linkFlag == LINK_ASSIGNED)
        {
//			error("Node(%x) has already in assigned link.", pNode);
            return 0;
        }

        pNode->pNext = NULL;
        if(pLink->pAssignHead == NULL)
        {
            if(pLink->pAssignTail != NULL)
            {
                mainPrintf("Head and tail of the link is not compatible, pAssignTail != NULL.");
                return -1;
            }
            pNode->pPrev = NULL;
            pLink->pAssignHead  = pNode;
        }
        else
        {
            if(pLink->pAssignTail == NULL)
            {
                mainPrintf("Head and tail of the link is not compatible, pAssignTail == NULL.");
                return -1;
            }
            pNode->pPrev = pLink->pAssignTail;
            pLink->pAssignTail->pNext = pNode;
        }
        pLink->pAssignTail = pNode;
        pNode->linkFlag = LINK_ASSIGNED;
        /*
        		printf("addNodeToAssigned: ");
        		pNode = pLink->pAssignHead;
        		if(pNode != NULL){
        			int j = 0;
        			for(;pNode != NULL; pNode = pNode->pNext){
        				printf("Node%d(%x)->", j++, pNode);
        				if(j > 8)
        					break;
        			}
        		}
        		printf("NULL\n");
        */
    }
    else  /* Free link */
    {
        if(pNode->timer != 0 || pNode->handler != (OverTime)NULL)
        {
            mainPrintf("Add to free link: Invalid Node.");
            return 0;
        }
        if(pNode->linkFlag == LINK_FREE)
        {
//			error("Node(%x) has already in free link.", pNode);
            return 0;
        }

        pNode->pNext = NULL;
        if(pLink->pFreeHead == NULL)
        {
            if(pLink->pFreeTail != NULL)
            {
                mainPrintf("Head and tail of the link is not compatible, pFreeTail != NULL.");
                return -1;
            }
            pNode->pPrev = NULL;
            pLink->pFreeHead = pNode;
        }
        else
        {
            if(pLink->pFreeTail == NULL)
            {
                mainPrintf("Head and tail of the link is not compatible, pFreeTail == NULL.");
                return -1;
            }
            pNode->pPrev = pLink->pFreeTail;
            pLink->pFreeTail->pNext = pNode;
        }
        pLink->pFreeTail = pNode;
        pNode->linkFlag = LINK_FREE;

//		printf("addNodeToFree: pLink=%x, pNode=%x, pFreeHead=%x, pFreeTail=%x.\n",
//			pLink, pNode, pLink->pFreeHead, pLink->pFreeTail);
        /*
        		printf("addNodeToFree: ");
        		pNode = pLink->pFreeHead;
        		if(pNode != NULL){
        			int j = 0;
        			for(;pNode != NULL; pNode = pNode->pNext){
        				printf("Node%d(%x)->", j++, pNode);
        				if(j > 8)
        					break;
        			}
        		}
        		printf("NULL\n");
        */
    }

    return 0;
}

/*
 * Delete timer node from the assigned timer link
 * pNode: timer node to be delete
*/
static int _deleteNode(TIMER_LINK_T *pLink, TIMER_NODE_T *pNode)
{
    if(pLink== NULL || pNode == NULL)
    {
        assert(pLink != NULL);
        assert(pNode != NULL);
        return -1;
    }

    if(pNode->timer == 0 || pNode->handler == (OverTime)NULL)
    {
//		info("Node had been deleted before.");
        return 0;
    }

    if(pLink->pAssignHead == pNode)
    {
        pLink->pAssignHead = pLink->pAssignHead->pNext;
        if(pLink->pAssignHead == NULL)
            pLink->pAssignTail = NULL;
        else
            pLink->pAssignHead->pPrev = NULL;
    }
    else if(pLink->pAssignTail == pNode)
    {
        pLink->pAssignTail = pLink->pAssignTail->pPrev;
        if(pLink->pAssignTail == NULL)
            pLink->pAssignHead = NULL;
        else
            pLink->pAssignTail->pNext = NULL;
    }
    else
    {
        pNode->pPrev->pNext = pNode->pNext;
        pNode->pNext->pPrev = pNode->pPrev;
    }

    pNode->timer = 0;
    pNode->counter = 0;
    pNode->handler = NULL;
    memset(&pNode->para, 0, sizeof(pNode->para));
    pNode->pNext = NULL;
    pNode->pPrev = NULL;
    pNode->linkFlag = LINK_UNDEFINED;
    return 0;
}

static int _isValid(TIMER_CTRL_T *pCtrl, TIMER_LINK_T *pLink)
{
    unsigned int i = 0;

    assert(pCtrl != NULL);

    if(pLink == NULL)
        return 0;

    for(i = 0; i < pCtrl->_span; i++)
    {
        if(pLink == ((TIMER_LINK_T *)pCtrl->_pMemStart + i))
            return 1;
    }
    return 0;
}

/*
 * Set/start a timer
 * pTimer: timer parameter include timevalue, overtime function and its parameter.
 */
TimerId setTimer(TIMER_CTRL_T *pCtrl, const int timer, OverTime overTime, ParaVal para)
{
    unsigned int col = 0;
    TIMER_NODE_T *pNode = NULL;
    TIMER_LINK_T *pLink = NULL;

    if(pCtrl == NULL)
    {
        assert(pCtrl != NULL);
        return 0;
    }

    assert(pCtrl->_pTimerLink != NULL);

    col = ((pCtrl->_currentTime+timer/pCtrl->_step)%(pCtrl->_span));
    pLink = pCtrl->_pTimerLink+col;
    if(_isValid(pCtrl, pLink) == 0)
    {
        mainPrintf("pLink is out of range.");
        return 0;
    }

    /* get a timer node from the head of the free link */
    if(pLink->pFreeHead == NULL)
    {
        int i = 0;
        assert(pLink->pFreeTail == NULL);
        if(pCtrl->_fuzzyHandle == 0)
        {
            mainPrintf("No free timer node.");
            return 0;
        }

        mainPrintf("Fuzzy handling for Timer");

        //Looking forward for 10 node, this maybe increase the timer value to 200ms maximumly.
        while(i++ < 10)
        {
            col = ((pCtrl->_currentTime+i)%(pCtrl->_span));
            pLink = pCtrl->_pTimerLink+col;
            if(_isValid(pCtrl, pLink) == 0)
            {
                mainPrintf("pLink is out of range.");
                return 0;
            }
            if(pLink->pFreeHead != NULL)
                break;
        }
        if(pLink == NULL)
        {
            mainPrintf("pLink is NULL");
            return 0;
        }
        if(pLink->pFreeHead == NULL)
        {
            mainPrintf("There is no free node in the forward link, go backward...");
        }

        //Looking backward for timer node, 10 node maximumly.
        i = 0;
        while(i++ < 10)
        {
            col = ((pCtrl->_currentTime+pCtrl->_span-i)%(pCtrl->_span));
            pLink = pCtrl->_pTimerLink+col;
            if(_isValid(pCtrl, pLink) == 0)
            {
                mainPrintf("pLink is out of range.");
                return 0;
            }
            if(pLink->pFreeHead != NULL)
                break;
        }

        if(pLink == NULL)
        {
            mainPrintf("pLink is NULL");
            return 0;
        }

        if(pLink->pFreeHead == NULL)
        {
            mainPrintf("There is no free node in the backward link either. Fail to get a free timer node!");
            return 0;
        }
    }

    pNode = pLink->pFreeHead;
    pLink->pFreeHead = pLink->pFreeHead->pNext;
    if(pLink->pFreeHead == NULL)
    {
        pLink->pFreeTail = NULL;
    }
    else
    {
        pLink->pFreeHead->pPrev = NULL;
    }

    /* Set value to the node */
    pNode->timer = timer;
    pNode->handler = overTime;
    pNode->para = para;
    pNode->counter = (timer-pCtrl->_step)/(pCtrl->_span*pCtrl->_step);
    pNode->linkFlag = LINK_UNDEFINED;

    /* Add the node to the tail of the assigned link */
    if(_addNode(pLink, pNode, LINK_ASSIGNED) != 0)
    {
        mainPrintf("Fail to add timer node.");
        return 0;
    }

//	pCtrl->_freeNum--;

//	printf("setTimer: pLink=%x, pNode=%x.\n", pLink, pNode);

#ifndef NDEBUG
    if(testNode(pCtrl, pLink) != 0)
    {
        mainPrintf("testNode error.");
//		return 0; /* Failure */
    }
#endif
    //printf("settimer:address=%p,id=%d,headAddress=%p\n",pNode,pNode->id,pLink->pFreeHead);
    return pNode->id;
}

/*
 * Cancel/stop a timer
 * timerId: identify the timer to be cancel
 */
int cancelTimer(TIMER_CTRL_T *pCtrl, TimerId tId)
{
    unsigned int row = 0;
    unsigned int col = 0;
    TIMER_NODE_T *pNode = NULL;
    TIMER_LINK_T *pLink = NULL;

    if(pCtrl == NULL)
    {
        assert(pCtrl != NULL);
        return -1;
    }
    if(tId <= 0 || tId >  pCtrl->_totalNum)
    {
        mainPrintf("Invalid TimerId(%ld).", tId);
        return 0;
    }

    assert(pCtrl->_pTimerLink != NULL);

    /* Locate the timer */
    col = (tId-1) / pCtrl->_depth;
    row = (tId-1) % pCtrl->_depth;
    pLink = pCtrl->_pTimerLink + col;
    assert(pLink != NULL);

    if(pLink->pAssignHead == NULL || pLink->pAssignTail == NULL)
    {
//		info("Assignedlink is NULL, The timer does not exist.");
//		info(", pLink->pAssignHead=%x, pLink->pAssignTail=%x.",
//			pLink->pAssignHead, pLink->pAssignTail);
        assert(pLink->pAssignHead == pLink->pAssignTail);
        return 0;
    }

    pNode = pLink->pNode + row;
    assert(pNode != NULL);
    if(pNode->linkFlag != LINK_ASSIGNED)
    {
        mainPrintf("Node(%p) is not in the assigned link.", pNode);
        return 0;
    }

    if(pNode->timer == 0 || pNode->handler == (OverTime)NULL)
    {
//		info("The timer is already canceled.\n");
        return 0;
    }

    /* Delete timer node from the assigned timer link */
    if(_deleteNode(pLink, pNode) != 0)
    {
        mainPrintf("Fail to delete timer node.");
        return -1;
    }

    /* Add timer node to the free timer link */
    if(_addNode(pLink, pNode, LINK_FREE) != 0)
    {
        mainPrintf("Fail to add timer node.");
        return -1;
    }

//	pCtrl->_freeNum++;

#ifndef NDEBUG
    if(testNode(pCtrl, pLink) != 0)
    {
        mainPrintf("testNode error.");
        return -1;
    }
#endif
    //printf("canceltimer:address=%p,id=%d,headAddress=%p\n",pNode,tId,pLink->pFreeHead);
    return 0;
}

/* Check the overtime timer */
int checkTimer(TIMER_CTRL_T *pCtrl)
{
    unsigned int i = 0;
    TIMER_NODE_T *pNode = NULL;
    TIMER_NODE_T *pPrevNode = NULL;
    TIMER_LINK_T *pLink = NULL;
//	OverTime overFun;
//	ParaVal para;

    if(pCtrl == NULL)
    {
        assert(pCtrl != NULL);
        return -1;
    }

    assert(pCtrl->_pTimerLink != NULL);
    assert(pCtrl->_currentTime < pCtrl->_span);

    pCtrl->_currentTime = (pCtrl->_currentTime+1) % (pCtrl->_span);
    pLink = pCtrl->_pTimerLink + pCtrl->_currentTime;

    assert(pLink != NULL);
    if(pLink->pAssignHead == NULL )
    {
        assert(pLink->pAssignTail == NULL);
        return 0;
    }

    //pNode = pLink->pAssignHead;
    pNode = pLink->pAssignTail;
    for(i = 0; i < pCtrl->_depth; i++)
    {
        if(pNode == NULL)
        {
            return 0;
        }
        /*
        		info("pNode: checking timerId=%d, para(pDev)=%p, timer=%d, pHandler=%p, counter=%d.\n",
        			pNode->id, pNode->para.voidPara, pNode->timer,pNode->handler, pNode->counter);
        		info("pNextNode: checking timerId=%d, para(pDev)=%p, timer=%d, pHandler=%p, counter=%d.\n",
        			pNextNode->id, pNextNode->para.voidPara, pNextNode->timer,pNextNode->handler, pNextNode->counter);
        */
        /* Overtime */
        pPrevNode = pNode->pPrev;
        if(pNode->counter == 0)
        {
            if(pNode->handler == NULL)
            {
                mainPrintf("pNode->handler == NULL, TimerId = %ld.", pNode->id);
                return -1;
            }
//			if(pNode->para.voidPara == NULL){
//				error("pNode->para.voidPara == NULL, TimerId = %d.", pNode->id);
//				return -1;
//			}
            //  mainPrintf("1*********checkTimer:pNode->id=%ld\n",pNode->id);
            pNode->handler(pNode->para);
            if(_deleteNode(pLink, pNode) != 0)
            {
                mainPrintf("Fail to delete timer node.");
                return -1;
            }
            if(_addNode(pLink, pNode, LINK_FREE) != 0)
            {
                mainPrintf("Fail to add timer node.");
                return -1;
            }
        }
        else
        {
            pNode->counter--;
        }

        pNode = pPrevNode;
    }

    return 0;
}

unsigned long freeTimer(TIMER_CTRL_T *pCtrl)
{
    unsigned int i = 0;
    unsigned int freeNum = 0;
    TIMER_LINK_T *pLink = NULL;
    TIMER_NODE_T *pNode = NULL;

    assert(pCtrl != NULL);
    assert(pCtrl->_pTimerLink != NULL);

    for(i = 0; i < pCtrl->_span; i++)
    {
        pLink = pCtrl->_pTimerLink+i;
        pNode = pLink->pFreeHead;
        if(pNode == NULL)
            continue;
        for(; pNode != NULL; pNode = pNode->pNext)
            freeNum++;
    }

#ifndef NDEBUG
    {
        unsigned int busyNum = 0;
        for(i = 0; i < pCtrl->_span; i++)
        {
            pLink = pCtrl->_pTimerLink+i;
            pNode = pLink->pAssignHead;
            if(pNode == NULL)
                continue;
            for(; pNode != NULL; pNode = pNode->pNext)
                busyNum++;
        }

        if(freeNum + busyNum != pCtrl->_totalNum)
        {
            mainPrintf("freeTimer(): ï¿½ï¿½Ê±ï¿½ï¿½Ò»ï¿½ï¿½ï¿½Ô¼ï¿½ï¿½ï¿½ï¿½ï¿½, freeNum = %d, busyNum = %d, totalNum = %ld.",
                       freeNum, busyNum, pCtrl->_totalNum);
            return 0;
        }
    }
#endif

    return freeNum;
}

unsigned long busyTimer(TIMER_CTRL_T *pCtrl)
{
    unsigned int i = 0;
    unsigned int busyNum = 0;
    TIMER_LINK_T *pLink = NULL;
    TIMER_NODE_T *pNode = NULL;

    assert(pCtrl != NULL);
    assert(pCtrl->_pTimerLink != NULL);

    for(i = 0; i < pCtrl->_span; i++)
    {
        pLink = pCtrl->_pTimerLink+i;
        pNode = pLink->pAssignHead;
        if(pNode == NULL)
            continue;
        for(; pNode != NULL; pNode = pNode->pNext)
            busyNum++;
    }

#ifndef NDEBUG
    {
        unsigned int freeNum = 0;
        for(i = 0; i < pCtrl->_span; i++)
        {
            pLink = pCtrl->_pTimerLink+i;
            pNode = pLink->pFreeHead;
            if(pNode == NULL)
                continue;
            for(; pNode != NULL; pNode = pNode->pNext)
                freeNum++;
        }

        if(freeNum + busyNum != pCtrl->_totalNum)
        {
            mainPrintf("busyTimer(): ï¿½ï¿½Ê±ï¿½ï¿½Ò»ï¿½ï¿½ï¿½Ô¼ï¿½ï¿½ï¿½ï¿½ï¿½, freeNum = %d, busyNum = %d, totalNum = %ld.",
                       freeNum, busyNum, pCtrl->_totalNum);
            return ULONG_MAX;
        }
    }
#endif

    return busyNum;
}

unsigned long totalTimer(TIMER_CTRL_T *pCtrl)
{
    assert(pCtrl != NULL);

#ifndef NDEBUG
    if(freeTimer(pCtrl)+busyTimer(pCtrl) != pCtrl->_totalNum)
    {
        mainPrintf("totalTimer(): ï¿½ï¿½Ê±ï¿½ï¿½Ò»ï¿½ï¿½ï¿½Ô¼ï¿½ï¿½ï¿½ï¿½ï¿½, freeNum = %ld, busyNum = %ld, totalNum = %ld.",
                   freeTimer(pCtrl), busyTimer(pCtrl), pCtrl->_totalNum);
        return 0;
    }
#endif

    return pCtrl->_totalNum;
}

/* Initialize the timer module */
int initTimer (TIMER_CTRL_T *pCtrl, TimerAttr_T *pAttr)
{
    unsigned int i = 0;
    unsigned int j = 0;
    unsigned long timerId = 0;
    unsigned int timerLinkSize = 0;	/* Size of timer array management structure */
    unsigned int eachArraySize = 0;	/* Size of each timer array */
    unsigned int memSize = 0;		/* Total memory size */
    TIMER_LINK_T *pLink = NULL;
    TIMER_NODE_T *pNode = NULL;

    if(pCtrl == NULL)
    {
        assert(pCtrl != NULL);
        return -1;
    }

    if(pAttr == NULL)
    {
        pCtrl->_step = 20;
        pCtrl->_span = 500;
        pCtrl->_depth = 100;
        pCtrl->_fuzzyHandle = 1;
    }
    else if(pAttr->step == 0 || pAttr->span == 0 || pAttr->depth == 0)
    {
        mainPrintf("Invalid parameter.");
        return -1;
    }
    else
    {
        if(pAttr->span * pAttr->depth > 0xffffffffl - 1)
        {
            mainPrintf("Too large timer capacity.");
            return -1;
        }
        if(pAttr->fuzzyHandle != 0 && pAttr->fuzzyHandle != 1)
        {
            mainPrintf("Wrong Timer attribution: fuzzyHandle option.");
            return -1;
        }
        pCtrl->_step = pAttr->step;
        pCtrl->_span = pAttr->span;
        pCtrl->_depth = pAttr->depth;
        pCtrl->_fuzzyHandle = pAttr->fuzzyHandle;
    }

    timerLinkSize = pCtrl->_span * sizeof(TIMER_LINK_T);
    eachArraySize = pCtrl->_depth * sizeof(TIMER_NODE_T);
    memSize = timerLinkSize + eachArraySize * pCtrl->_span;

    if(_initMemPool(pCtrl, memSize) != 0)
    {
        mainPrintf("Fail to initialize memory pool.");
        return -1;
    }

    if((pCtrl->_pTimerLink=(TIMER_LINK_T *)_getMem(pCtrl, timerLinkSize)) == NULL)
    {
        mainPrintf("No memory for the timer management array.");
        return -1;
    }

    for(i = 0; i < pCtrl->_span; i++)
    {
        pLink = pCtrl->_pTimerLink+i;
        if((pLink->pNode=(TIMER_NODE_T *)_getMem(pCtrl, eachArraySize)) == NULL)
        {
            mainPrintf("No memory for the timer node array %d.", i);
            return -1;
        }

        /* Build the free timer link and set the timer ID */
        pLink->pFreeHead = pLink->pNode;
        pLink->pFreeTail = pLink->pNode+pCtrl->_depth-1;

        /* First node */
        pNode = pLink->pNode;
        pNode->id = ++timerId;	/* 0 is error */
        pNode->pNext = pNode + 1;
        pNode->pPrev = NULL;

        /* Others node */
        for(j = 1; j < pCtrl->_depth-1; j++)
        {
            pNode += 1;
            pNode->id = ++timerId;
            pNode->pNext = pNode + 1;
            pNode->pPrev = pNode - 1;
        }

        /* Last node */
        pNode += 1;
        pNode->id = ++timerId;
        pNode->pNext = NULL;
        pNode->pPrev = pNode - 1;
        pNode->linkFlag = LINK_UNDEFINED;

#ifndef NDEBUG
        if(pNode != pLink->pFreeTail)
        {
            mainPrintf("Init timer node array %d error.", i);
            return -1;
        }
#endif

        /* The assigned timer link is empty */
        pLink->pAssignHead = NULL;
        pLink->pAssignTail = NULL;
    }

    pCtrl->_currentTime = 0;
    pCtrl->_totalNum = pCtrl->_span * pCtrl->_depth;
//	pCtrl->_freeNum = pCtrl->_totalNum;

#ifndef NDEBUG
//	printTimer(pCtrl);
#endif
    return 0;
}

/* Destroy the timer module */
int destroyTimer (TIMER_CTRL_T *pCtrl)
{
    if(pCtrl == NULL)
    {
        assert(pCtrl != NULL);
        return -1;
    }
    _freeMemPool(pCtrl);
    memset(pCtrl, 0, sizeof(TIMER_CTRL_T));
    return 0;
}

/*
int testTimerNum(TIMER_CTRL_T *pCtrl)
{
	int i = 0;
	int num = 0;
	TIMER_LINK_T *pLink = NULL;
	TIMER_NODE_T *pNode = NULL;

	assert(pCtrl != NULL);
	assert(pCtrl->_pTimerLink != NULL);

	for(i = 0; i < pCtrl->_span; i++){
		pLink = pCtrl->_pTimerLink+i;
		pNode = pLink->pFreeHead;
		if(pNode == NULL)
			continue;
		for(;pNode != NULL; pNode = pNode->pNext)
			num++;
	}
	if(num != pCtrl->_freeNum){
		error("Invalid free number of timer. Free timer = %d, num = %d.", pCtrl->_freeNum, num);
		return -1;
	}

	num = 0;
	for(i = 0; i < pCtrl->_span; i++){
		pLink = pCtrl->_pTimerLink+i;
		pNode = pLink->pAssignHead;
		if(pNode == NULL)
			continue;
		for(;pNode != NULL; pNode = pNode->pNext)
			num++;
	}
	if(num != pCtrl->_totalNum - pCtrl->_freeNum){
		error("Invalid busy number of timer. Busy timer = %d, num = %d.", pCtrl->_totalNum - pCtrl->_freeNum, num);
		return -1;
	}

	return 0;
}
*/
