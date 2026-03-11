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

//”≥…‰‘§∑÷≈‰±‡¬Îƒ⁄¥ÊøÈ
int CWMappingPreBuf(CWProtocolMessage msgElems[], int count)
{
	if(gCw.preBuf == NULL)
	{
		CWErrorLog("CAPWAP encode need init first!");
		return -1;
	}

	if(count > CW_IE_MAX_NUM || gCw.preBuf->using == 1)
	{
		CWErrorLog("Requested preBuf failed: count=%d, preBuf using=%d", count, gCw.preBuf->using);
		return -1;
	}

	gCw.preBuf->using = 1;

	for(int i=0; i<count; i++)
	{
		msgElems[i].data_msgType = 0;
		msgElems[i].offset = 0;
		msgElems[i].msg = gCw.preBuf->ieBuffer[i];
	}

	return 0;
}


//»•”≥…‰‘§∑÷≈‰±‡¬Îƒ⁄¥ÊøÈ
void CWDeMapingPreBuf()
{
	if(gCw.preBuf != NULL)
	{
		gCw.preBuf->using = 0;
	}
}


//≥ı ºªØ
CWBool CWInit(cw_log_callback_t cwDebugLog, cw_log_callback_t cwErrorLog) 
{
	gCw.cwDebugLog = cwDebugLog;
	gCw.cwErrorLog = cwErrorLog;

	//‘§∑÷≈‰±‡¬Îƒ⁄¥Ê
	gCw.preBuf = (CWPreBuffer *)calloc(1, sizeof(CWPreBuffer));
	if(gCw.preBuf == NULL)
	{
		CWErrorLog("Failed to allocate memory for preBuf");
		return CW_FALSE;
	}

	return CW_TRUE;
}

//≥ı ºªØWTP
CWBool CWInitWTP(struct cw_wtp *wtp) 
{
	if(wtp == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	memcpy(&gCw.wtp, wtp, sizeof(struct cw_wtp));

	return CW_TRUE;
}

//≥ı ºªØAC
CWBool CWInitAC(struct cw_ac *ac) 
{
	if(ac == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	memcpy(&gCw.ac, ac, sizeof(struct cw_ac));

	return CW_TRUE;
}

