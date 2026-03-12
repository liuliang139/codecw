/*******************************************************************/
/* File Description: CAPWAP                                        */
/* File Author: liuliang                                           */
/* File date: 2026.3                                               */
/********************************************************************/

#include "../include/capwap/cw.h"



struct cw_root_data gCw;


CWBool _CWErrorRaise(CWErrorCode code, const char *msg, const char *fileName, int line) 
{
	CWErrorLog("Error: %s (Code: %d) at %s:%d", msg ? msg : "Unknown error", code, fileName, line);
    return 0;
}



unsigned int CWGetSeqNum() 
{
	static unsigned int seqNum = 0;
	
	if (seqNum==CW_MAX_SEQ_NUM) 
		seqNum=0;
	else 
		seqNum++;

	return seqNum;
}

int CWGetFragmentID() 
{
	static int fragID = 0;
	int r;

	// if(!CWThreadMutexLock(&gCreateIDMutex)) 
    // {
	// 	CWDebugLog("Error Locking a mutex");
	// }
	
	r = fragID;
	
	if (fragID==CW_MAX_FRAGMENT_ID) 
		fragID=0;
	else 
		fragID++;

	// CWThreadMutexUnlock(&gCreateIDMutex);
	return r;
}

//映射预分配编码内存块, 返回index
int CWMappingPreBuf(CWProtocolMessage *transportHdr, 
	                CWProtocolMessage *controlHdr, 
					CWProtocolMessage *msg,
	                CWProtocolMessage msgElems[], int count)
{
	static u32 nextIndex = 0;  //static所有线程共享
    int retry = CW_PREBUF_COUNT;

	u32 index;

	if(count > CW_IE_MAX_NUM )
	{
		CWErrorLog("Requested preBuf failed: count=%d", count);
		return -1;
	}

	if(transportHdr == NULL || controlHdr == NULL || msg == NULL)
	{
		CWErrorLog("Invalid message header pointers");
		return -1;
	}

	if(msgElems == NULL && count > 0)
	{
		CWErrorLog("Invalid message element pointers");
		return -1;
	}

    // 原子递增获取索引
    do {
        index = __sync_fetch_and_add(&nextIndex, 1) % CW_PREBUF_COUNT;
        
        if(gCw.preBuf[index] == NULL)
        {
            CWErrorLog("CAPWAP encode need init first!");
            return -2;
        }

		if(gCw.preBuf[index]->using == 1)
		{
			CWErrorLog("Requested preBuf failed: index=%d, preBuf using=%d", index, gCw.preBuf[index]->using);
			// 如果buffer被占用，继续尝试下一个
		}
		else
		{
			gCw.preBuf[index]->using = 1;
			break;
		}

        retry--;

    } while (retry > 0);


	if (retry == 0) {
        CWErrorLog("All preBuf are busy!");
        return -3;
    }

	transportHdr->data_msgType = 0;
	transportHdr->offset = 0;
	transportHdr->msg = gCw.preBuf[index]->transHeadBuffer;

	controlHdr->data_msgType = 0;
	controlHdr->offset = 0;
	controlHdr->msg = gCw.preBuf[index]->ctrolHeadBuffer;

	msg->data_msgType = 0;
	msg->offset = 0;
	msg->msg = gCw.preBuf[index]->msgBuffer;

	for(int i=0; i<count; i++)
	{
		msgElems[i].data_msgType = 0;
		msgElems[i].offset = 0;
		msgElems[i].msg = gCw.preBuf[index]->ieBuffer[i];
	}

	CWDebugLog("Mapped preBuf index: %d", index);

	return index;
}


//去映射预分配编码内存块
void CWDeMapingPreBuf(int index)
{
	if(index < 0 || index >= CW_PREBUF_COUNT)
	{
		CWErrorLog("Invalid preBuf index: %d", index);
		return;
	}

	if(gCw.preBuf[index] == NULL)
	{
		CWErrorLog("CAPWAP encode need init first!");
		return;
	}

	gCw.preBuf[index]->using = 0;
}


//初始化
CWBool CWInit(cw_log_callback_t cwDebugLog, cw_log_callback_t cwErrorLog) 
{
	int i = 0;
	gCw.cwDebugLog = cwDebugLog;
	gCw.cwErrorLog = cwErrorLog;

	//预分配编码内存
	for(i = 0; i < CW_PREBUF_COUNT; i++)
	{
		gCw.preBuf[i] = (CWPreBuffer *)calloc(1, sizeof(CWPreBuffer));
		if(gCw.preBuf[i] == NULL)
		{
			CWErrorLog("Failed to allocate memory for preBuf[%d]", i);
			return CW_FALSE;
		}
	}

	return CW_TRUE;
}

//初始化WTP
CWBool CWInitWTP(struct cw_wtp *wtp) 
{
	if(wtp == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	memcpy(&gCw.wtp, wtp, sizeof(struct cw_wtp));

	return CW_TRUE;
}

//初始化AC
CWBool CWInitAC(struct cw_ac *ac) 
{
	if(ac == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	memcpy(&gCw.ac, ac, sizeof(struct cw_ac));

	return CW_TRUE;
}

