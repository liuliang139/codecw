

#include "../include/capwap/cw.h"



CWBool CWEncodeTransportHeaderBinding(CWProtocolMessage *transportHdrPtr, WirelessInfo *valuesPtr)
{
	int val = 0;

	/* 
 		0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
       |    Length     |                Data...
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+

	*/
	CWSetField32(val,
		     CW_TRANSPORT_HEADER_LENGTH_START,
		     CW_TRANSPORT_HEADER_LENGTH_LEN,
		     CW_BINDING_DATALENGTH);

	CWSetField32(val,
		     CW_TRANSPORT_HEADER_RSSI_START,
		     CW_TRANSPORT_HEADER_RSSI_LEN,
		     valuesPtr->RSSI);

	CWSetField32(val,
		     CW_TRANSPORT_HEADER_SNR_START,
		     CW_TRANSPORT_HEADER_SNR_LEN,
		     valuesPtr->SNR);

	CWSetField32(val,
		     CW_TRANSPORT_HEADER_DATARATE_1_START,
		     CW_TRANSPORT_HEADER_DATARATE_1_LEN,
		     (valuesPtr->dataRate)>>8);

	CWStore32(transportHdrPtr, val);


	val = 0;

	CWSetField32(val,
		     CW_TRANSPORT_HEADER_DATARATE_2_START,
		     CW_TRANSPORT_HEADER_DATARATE_2_LEN,
		     (valuesPtr->dataRate) & 0x000000FF);

	CWSetField32(val,
		     CW_TRANSPORT_HEADER_PADDING_START,
		     CW_TRANSPORT_HEADER_PADDING_LEN,
		     0);

	CWStore32(transportHdrPtr, val);

	return CW_TRUE;
}



//传输头 绑定信息解析  4字节
CWBool CWDecodeTransportHeaderBinding(CWProtocolMessage *msgPtr, WirelessInfo *valuesPtr)
{
	unsigned int val = 0;

	u8  dataRateHigh = 0;
	u8  dataRateLow = 0;
	
	if(msgPtr == NULL || valuesPtr == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	val = CWRetrieve32(msgPtr);

	if(CWGetField32(val, CW_TRANSPORT_HEADER_LENGTH_START, CW_TRANSPORT_HEADER_LENGTH_LEN) != CW_BINDING_DATALENGTH)
		return CWErrorRaise(CW_ERROR_INVALID_FORMAT, "Wrong Binding Data Field Length");

	valuesPtr->RSSI = CWGetField32(val, CW_TRANSPORT_HEADER_RSSI_START, CW_TRANSPORT_HEADER_RSSI_LEN);
	valuesPtr->SNR = CWGetField32(val, CW_TRANSPORT_HEADER_SNR_START, CW_TRANSPORT_HEADER_SNR_LEN);
	dataRateHigh = CWGetField32(val, CW_TRANSPORT_HEADER_DATARATE_1_START, CW_TRANSPORT_HEADER_DATARATE_1_LEN);

	val = CWRetrieve32(msgPtr);  //8字节对齐的填充字段，值为3个字节0
	dataRateLow = CWGetField32(val, CW_TRANSPORT_HEADER_DATARATE_2_START, CW_TRANSPORT_HEADER_DATARATE_2_LEN);

	valuesPtr->dataRate = (dataRateHigh << 8) | (dataRateLow);

	/************************************************************************
	 *controlla se si tratta di un msg dati(statistiche) o di un msg contenete un wireless frame*
	 * For distinguish between the two types of "specials" data messages	*
	 * (QoS stats and Frequency Stats) we used the following values:		*
	 *		dataRate == 255 && SNR = 1 -> Frequency Stats Packet			*
	 *		dataRate == 255            -> QoS Stats Packet					*
	 ************************************************************************/
	if(valuesPtr->dataRate == 255) 
	{
	  if (valuesPtr->SNR == 1 )
		msgPtr->data_msgType=CW_DATA_MSG_FREQ_STATS_TYPE;
	  else
		msgPtr->data_msgType=CW_DATA_MSG_STATS_TYPE;
	}
	else if(valuesPtr->dataRate == 0) 
	  msgPtr->data_msgType=CW_DATA_MSG_FRAME_TYPE;


	CWDebugLog("RSSI: %d,  SNR: %d,  dataRate: %d", valuesPtr->RSSI, valuesPtr->SNR, valuesPtr->dataRate);

	return CW_TRUE;
}
