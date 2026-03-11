/*******************************************************************/
/* File Description: CAPWAP协议消息处理                             */
/* File Author: liuliang                                           */
/* File date: 2026.3                                               */
/********************************************************************/

#include "../include/capwap/cw.h"


//获取传输头的长度
int CWGetTransportHeaderLen(char *msg, int len) 
{
	int val = 0;
	int headLen = 0;

	if(msg == NULL || len < 4) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	CW_MEMCPY(&val, msg, 4);
	val = ntohl(val);

	headLen = CWGetField32(val,	CW_TRANSPORT_HEADER_HLEN_START, CW_TRANSPORT_HEADER_HLEN_LEN);

	return headLen;
}

//获取消息类型
int CWGetMessageType(char *msg, int len) 
{
	int ptr = 0;
	int headLen = 0;
	int messageType = 0;

	if(msg == NULL || len < 8) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	headLen = CWGetTransportHeaderLen(msg, len);
	ptr = headLen * 4; // Transport Header长度以4字节为单位

	ptr += 3; //跳过前3 个八位位组IANA Enterprise Numbe

	if(ptr >= len) 
		return CWErrorRaise(CW_ERROR_INVALID_FORMAT, "Message too short to contain Control Header");

	messageType = msg[ptr]; //消息类型在Control Header的第4个八位位组

	return messageType;
}


//填Tag
void CWProtocolFillTag(CWProtocolMessage *msgPtr, unsigned short tag) 
{
	tag = htons(tag);
	CW_MEMCPY(&((msgPtr->msg)[0]), &(tag), 2);
}

//填Len
void CWProtocolFillLen(CWProtocolMessage *msgPtr, unsigned short len) 
{
	len = htons(len);
	CW_MEMCPY(&((msgPtr->msg)[2]), &(len), 2);
}

// stores 8 bits in the message, increments the current offset in bytes
void CWStore8(CWProtocolMessage *msgPtr, unsigned char val) {
	CW_MEMCPY(&((msgPtr->msg)[(msgPtr->offset)]), &(val), 1);
	(msgPtr->offset) += 1;
}

// stores 16 bits in the message, increments the current offset in bytes
void CWStore16(CWProtocolMessage *msgPtr, unsigned short val) {
	val = htons(val);
	CW_MEMCPY(&((msgPtr->msg)[(msgPtr->offset)]), &(val), 2);
	(msgPtr->offset) += 2;
}

// stores 32 bits in the message, increments the current offset in bytes
void CWStore32(CWProtocolMessage *msgPtr, unsigned int val) {
	val = htonl(val);
	CW_MEMCPY(&((msgPtr->msg)[(msgPtr->offset)]), &(val), 4);
	(msgPtr->offset) += 4;
}

// stores a string in the message, increments the current offset in bytes. Doesn't store
// the '\0' final character.
void CWStoreStr(CWProtocolMessage *msgPtr, char *str) {
	int len = strlen(str);
	CW_MEMCPY(&((msgPtr->msg)[(msgPtr->offset)]), str, len);
	(msgPtr->offset) += len;
}

//编码数据拷贝
void CWDataCopy(struct CWData_t *data, CWProtocolMessage *msgToStorePtr) 
{
	CW_MEMCPY(&((data->msg)[(data->len)]), msgToStorePtr->msg, msgToStorePtr->offset);
	(data->len) += msgToStorePtr->offset;
}

// stores another message in the message, increments the current offset in bytes.
void CWStoreMessage(CWProtocolMessage *msgPtr, CWProtocolMessage *msgToStorePtr) 
{
	CW_MEMCPY(&((msgPtr->msg)[(msgPtr->offset)]), msgToStorePtr->msg, msgToStorePtr->offset);
	(msgPtr->offset) += msgToStorePtr->offset;
}

//-----------------------后面去掉=----------------------------
// stores len bytes in the message, increments the current offset in bytes.
void CWStoreRawBytes(CWProtocolMessage *msgPtr, char *bytes, int len) {
	CW_MEMCPY(&((msgPtr->msg)[(msgPtr->offset)]), bytes, len);
	(msgPtr->offset) += len;
}

//---------------------------------解码-------------------------------
// retrieves 8 bits from the message, increments the current offset in bytes.
unsigned char CWRetrieve8(CWProtocolMessage *msgPtr) {
	unsigned char val;
	
	CW_MEMCPY(&val, &((msgPtr->msg)[(msgPtr->offset)]), 1);
	(msgPtr->offset) += 1;
	
	return val;
}

// retrieves 16 bits from the message, increments the current offset in bytes.
unsigned short CWRetrieve16(CWProtocolMessage *msgPtr) {
	unsigned short val;
	
	CW_MEMCPY(&val, &((msgPtr->msg)[(msgPtr->offset)]), 2);
	(msgPtr->offset) += 2;
	
	return ntohs(val);
}

// retrieves 32 bits from the message, increments the current offset in bytes.
unsigned int CWRetrieve32(CWProtocolMessage *msgPtr) {
	unsigned int val;
	
	CW_MEMCPY(&val, &((msgPtr->msg)[(msgPtr->offset)]), 4);
	(msgPtr->offset) += 4;
	
	return ntohl(val);
}


// retrieves len bytes from the message, increments the current offset in bytes.
CWBool CWRetrieveRawBytes(CWProtocolMessage *msgPtr, int len, char *buf) 
{
	CW_MEMCPY(buf, &((msgPtr->msg)[(msgPtr->offset)]), len);
	(msgPtr->offset) += len;
	
	return CW_TRUE;
}




void CWWTPResetRadioStatistics(WTPRadioStatisticsInfo *radioStatistics)
{	
	radioStatistics->lastFailureType= UNKNOWN_TYPE;
	radioStatistics->resetCount= 0;
	radioStatistics->SWFailureCount= 0;
	radioStatistics->HWFailuireCount= 0;
	radioStatistics->otherFailureCount= 0;
	radioStatistics->unknownFailureCount= 0;
	radioStatistics->configUpdateCount= 0;
	radioStatistics->channelChangeCount= 0;
	radioStatistics->bandChangeCount= 0;
	radioStatistics->currentNoiseFloor= 0;
}





