/*******************************************************************/
/* File Description: CAPWAP解码                                    */
/* File Author: liuliang                                           */
/* File date: 2026.3                                               */
/********************************************************************/

#include "../include/capwap/cw.h"



//传输头 mac地址解析,  8字节对齐
CWBool CWDecodeTransportHeaderMACAddress(CWProtocolMessage *msgPtr,  char *mac_ptr)
{
	int mac_len = 0;

	if(msgPtr == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	mac_len = CWRetrieve8(msgPtr);
	if(mac_len != 6) 
		return CWErrorRaise(CW_ERROR_INVALID_FORMAT, "Wrong MAC Address Length in Transport Header");

	CWRetrieveRawBytes(msgPtr,mac_len, mac_ptr);

    msgPtr->offset += 1; // skip the padding byte to align to 8 bytes

	return CW_TRUE;
}


//解析传输头部 Transport Header 
/*
        0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
       |CAPWAP Preamble|  HLEN   |   RID   | WBID    |T|F|L|W|M|K|Flags|
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
       |          Fragment ID          |     Frag Offset         |Rsvd |
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
       |                 (optional) Radio MAC Address                  |
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
       |            (optional) Wireless Specific Information           |
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
       |                        Payload ....                           |
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
CWBool CWDecodeTransportHeader(CWProtocolMessage *msgPtr, CWTransportHead *tHead, 
							   CWBool *dataFlagPtr) 
{
	int val = 0;

	if(msgPtr == NULL || tHead == NULL) 
        return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);
	
	memset(tHead, 0, sizeof(CWTransportHead));

    //========================取第一组4字节解析============================
	val = CWRetrieve32(msgPtr);
	tHead->version = CWGetField32(val, CW_TRANSPORT_HEADER_VERSION_START, CW_TRANSPORT_HEADER_VERSION_LEN);
	tHead->payloadType = CWGetField32(val, CW_TRANSPORT_HEADER_TYPE_START, CW_TRANSPORT_HEADER_TYPE_LEN);
	tHead->headlen = CWGetField32(val,	CW_TRANSPORT_HEADER_HLEN_START, CW_TRANSPORT_HEADER_HLEN_LEN);
	tHead->radioID = CWGetField32(val, CW_TRANSPORT_HEADER_RID_START, CW_TRANSPORT_HEADER_RID_LEN);
    tHead->wbid = CWGetField32(val, CW_TRANSPORT_HEADER_WBID_START, CW_TRANSPORT_HEADER_WBID_LEN);

    if(tHead->version != CW_PROTOCOL_VERSION || tHead->wbid != 1) 
    {
        CWErrorLog("Unsupported Protocol:%d, WBID:%d", tHead->version, tHead->wbid);
        return CWErrorRaise(CW_ERROR_INVALID_FORMAT, "Unsupported CAPWAP Protocol");
    }

    //|T|F|L|W|M|K|:
	tHead->frameType = CWGetField32(val, CW_TRANSPORT_HEADER_T_START, CW_TRANSPORT_HEADER_T_LEN);
	tHead->isFragment = CWGetField32(val, CW_TRANSPORT_HEADER_F_START, CW_TRANSPORT_HEADER_F_LEN);
	tHead->isLast = CWGetField32(val, CW_TRANSPORT_HEADER_L_START, CW_TRANSPORT_HEADER_L_LEN);
	tHead->hasWireless = CWGetField32(val, CW_TRANSPORT_HEADER_W_START, CW_TRANSPORT_HEADER_W_LEN);
	tHead->hasRadioMAC = CWGetField32(val, CW_TRANSPORT_HEADER_M_START, CW_TRANSPORT_HEADER_M_LEN);
	tHead->isKeepAlive = CWGetField32(val, CW_TRANSPORT_HEADER_K_START, CW_TRANSPORT_HEADER_K_LEN);

    //========================取第二组4字节解析============================
	val = CWRetrieve32(msgPtr);
	tHead->fragmentID = CWGetField32(val, CW_TRANSPORT_HEADER_FRAGMENT_ID_START, CW_TRANSPORT_HEADER_FRAGMENT_ID_LEN);
	tHead->fragmentOffset = CWGetField32(val, CW_TRANSPORT_HEADER_FRAGMENT_OFFSET_START, CW_TRANSPORT_HEADER_FRAGMENT_OFFSET_LEN);


	//数据包类型：Keep Alive packet、IEEE 802.3 frame、IEEE 802.11 frame
	if (*dataFlagPtr == CW_TRUE)
    {
        //mac地址在前面
		if(tHead->hasRadioMAC)
        {
			if (!CWDecodeTransportHeaderMACAddress(msgPtr, tHead->macAddress))
            {
				return CW_FALSE;
			}
		}

		if (tHead->isKeepAlive)
        {
			CWDebugLog("[KeepAlive packet]");
			msgPtr->data_msgType=CW_DATA_MSG_KEEP_ALIVE_TYPE;

			CWRetrieve16(msgPtr);  //int KeepAliveLen = 
		}
        else if (tHead->frameType==0)   //IEEE 802.3 frame
        {	
			CWDebugLog("802.3 frame");
			if (tHead->hasWireless)
            {
				if (!CWDecodeTransportHeaderBinding(msgPtr, &tHead->wireInfo))
                {
					return CW_FALSE;
				}
			}
			else
			{
				msgPtr->data_msgType=CW_IEEE_802_3_FRAME_TYPE;
			}
		}
        else if (tHead->frameType==1)    //IEEE 802.11 frame
        {	
		    CWDebugLog("802.11 frame");
			if (tHead->hasWireless)
            {
				if (!CWDecodeTransportHeaderBinding(msgPtr, &tHead->wireInfo))
                {
					return CW_FALSE;
				}
			}
			msgPtr->data_msgType=CW_IEEE_802_11_FRAME_TYPE;
		}
        else
        {
			CWDebugLog("Todo: This should be a keep-alive data packet!!!!");
		}
	}
	else  //控制消息
	{
        //mac地址在前面
        if(tHead->hasRadioMAC)
        {
			if (!CWDecodeTransportHeaderMACAddress(msgPtr, tHead->macAddress))
            {
				return CW_FALSE;
			}
		}

		if(tHead->hasWireless == 1)
        {
			*dataFlagPtr = CW_TRUE;   //这个值的作用?
			
			if (!CWDecodeTransportHeaderBinding(msgPtr, &tHead->wireInfo))
            {
				return CW_FALSE;
			}
 		}
 	}

    //长度判断
    if(msgPtr->offset != tHead->headlen * 4) 
    {
        return CWErrorRaise(CW_ERROR_INVALID_FORMAT, "Transport Header Length Mismatch");
    }

	CWDebugLog("Transport Header: version=%d, payloadType=%d, headlen=%d, radioID=%d, wbid=%d, frameType=%d, \
		        isFragment=%d, isLast=%d, hasRadioMAC=%d, hasWireless=%d, isKeepAlive=%d, fragmentID=%d, fragmentOffset=%d,\
				RSSI: %d,  SNR: %d,  dataRate: %d",
				tHead->version, tHead->payloadType, tHead->headlen, tHead->radioID, tHead->wbid,
				tHead->frameType, tHead->isFragment, tHead->isLast, tHead->hasRadioMAC,
				tHead->hasWireless, tHead->isKeepAlive, tHead->fragmentID, tHead->fragmentOffset,
				tHead->wireInfo.RSSI, tHead->wireInfo.SNR, tHead->wireInfo.dataRate);

	return CW_TRUE;
}


//解析控制头， Parse Control Header  8字节
CWBool CWDecodeControlHeader(CWProtocolMessage *msgPtr, CWControlHead *valPtr) 
{	
	if(msgPtr == NULL|| valPtr == NULL) 
        return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	valPtr->messageTypeValue = CWRetrieve32(msgPtr);
	valPtr->seqNum = CWRetrieve8(msgPtr);
	valPtr->msgElemsLen = CWRetrieve16(msgPtr);
	CWRetrieve8(msgPtr);

    CWDebugLog("Control Header: messageType: %d, seqNum: %d, msgLen: %d",
                valPtr->messageTypeValue, valPtr->seqNum, valPtr->msgElemsLen);

	return CW_TRUE;
}


/*
* 解码CAPWAP发现请求
* input : buffer len 
* return: true success, false failure
* 5.1.  Discovery Request Message（发现请求:1）
*/
CWBool CWDecodeDiscoveryRequestMessage(char *msg, int len, CWDiscoveryRequest *discoverReq) 
{		
	int offsetTillMessages;		
	CWProtocolMessage completeMsg;

	if(msg == NULL || discoverReq == NULL) 
		return CW_FALSE;

	CWDebugLog("---------------Parse Discovery Request-----------------");
	
	completeMsg.msg = msg;
	completeMsg.offset = 0;
	discoverReq->radioCount = 0;
	
	/* 解析CAPWAP传输头 */
	CWBool dataFlag = CW_FALSE;
	if(!(CWDecodeTransportHeader(&completeMsg, &discoverReq->transportHead, &dataFlag))) 
		return CW_FALSE;

	/* 解析CAPWAP控制头部 */  
	if(!(CWDecodeControlHeader(&completeMsg, &discoverReq->controlHead))) 
		return CW_FALSE;
	
	/* type check */
	if(discoverReq->controlHead.messageTypeValue != CW_MSG_DISCOVERY_REQUEST)
		return CWErrorRaise(CW_ERROR_INVALID_FORMAT, "Message is not Discovery Request as Expected");
	
	/* skip len and flags 3 bytes */
	discoverReq->controlHead.msgElemsLen -= CW_CONTROL_HEADER_OFFSET_FOR_MSG_ELEMS;
	offsetTillMessages = completeMsg.offset;
	
	/* ========== 循环解析所有消息元素 ========== */
	while((completeMsg.offset-offsetTillMessages) < discoverReq->controlHead.msgElemsLen) 
    {
		u16 elemType = CWRetrieve16(&completeMsg);
		u16 elemLen  = CWRetrieve16(&completeMsg);

		switch(elemType) 
        {
			case CW_IE_DISCOVERY_TYPE:
				if(!(CWDecodeDiscoveryType(&completeMsg, elemLen, discoverReq))) 
					return CW_FALSE;
				break;

			case CW_IE_WTP_BOARD_DATA:
				if(!(CWDecodeWTPBoardData(&completeMsg, elemLen, &discoverReq->wtpBoardData))) 
					return CW_FALSE;
				break; 
                
			case CW_IE_WTP_DESCRIPTOR:
				if(!(CWDecodeWTPDescriptor(&completeMsg, elemLen, &discoverReq->WTPDescriptor)))
					return CW_FALSE;
				break;

			case CW_IE_WTP_FRAME_TUNNEL_MODE:
				if(!(CWDecodeWTPFrameTunnelMode(&completeMsg, elemLen, &discoverReq->frameTunnelMode))) 
					return CW_FALSE;
				break;

			case CW_IE_WTP_MAC_TYPE:
				if(!(CWDecodeWTPMACType(&completeMsg, elemLen, &(discoverReq->MACType))))
					return CW_FALSE;
				break;

			case CW_IE_80211_WTP_RADIO_INFO:
				if(discoverReq->radioCount < CW_MAX_RADIO_NUM)
				{
					if(!(CWDecodeWTPRadioInformation(&completeMsg, elemLen, 
												    &discoverReq->radio[discoverReq->radioCount])))
						return CW_FALSE;

					discoverReq->radioCount++;
				}
				else
				{
					return CWErrorRaise(CW_ERROR_INVALID_FORMAT, "Too many 1048 radio information elements");
				}
				break;

			default:
				//不支持的消息，跳过tlv
				CWDebugLog("Unknown element type: %d, skip len: %d", elemType, elemLen);
				completeMsg.offset += elemLen;
				break;
		}
	}
	
	if(completeMsg.offset != len) 
        return CWErrorRaise(CW_ERROR_INVALID_FORMAT, "Garbage at the End of the Message");
	
	return CW_TRUE;
}




/*
* 解码CAPWAP发现响应
* input : buffer len 
* return: true success, false failure
* 5.2.  Discovery Response Message (发现响应:2)
*/
CWBool CWDecodeDiscoveryResponseMessage(char *msg, int len, CWDiscoveryResponse *discoverResp) 
{		
	int offsetTillMessages;		
	CWProtocolMessage completeMsg;

	if(msg == NULL || discoverResp == NULL) 
		return CW_FALSE;

	CWDebugLog("Parse Discovery Response");
	
	completeMsg.msg = msg;
	completeMsg.offset = 0;
	discoverResp->radioCount = 0;
	
	/* 解析CAPWAP传输头 */
	CWBool dataFlag = CW_FALSE;
	if(!(CWDecodeTransportHeader(&completeMsg, &discoverResp->transportHead, &dataFlag))) 
		return CW_FALSE;

	/* 解析CAPWAP控制头部 */  
	if(!(CWDecodeControlHeader(&completeMsg, &discoverResp->controlHead))) 
		return CW_FALSE;
	
	/* type check */
	if(discoverResp->controlHead.messageTypeValue != CW_MSG_DISCOVERY_RESPONSE)
		return CWErrorRaise(CW_ERROR_INVALID_FORMAT, "Message is not Discovery Response as Expected");
	
	/* skip len and flags 3 bytes */
	discoverResp->controlHead.msgElemsLen -= CW_CONTROL_HEADER_OFFSET_FOR_MSG_ELEMS;
	offsetTillMessages = completeMsg.offset;
	
	/* ========== 循环解析所有消息元素 ========== */
	while((completeMsg.offset-offsetTillMessages) < discoverResp->controlHead.msgElemsLen) 
    {
		u16 elemType = CWRetrieve16(&completeMsg);
		u16 elemLen  = CWRetrieve16(&completeMsg);

		switch(elemType) 
        {
			case CW_IE_AC_DESCRIPTOR:
				if(!(CWDecodeACDescriptor(&completeMsg, elemLen, discoverResp))) 
					return CW_FALSE;
				break;

			case CW_IE_AC_NAME:
				if(!(CWDecodeACName(&completeMsg, elemLen, discoverResp->ACname, CW_Board_Data_Max_Len))) 
					return CW_FALSE;
				break; 

			case CW_IE_80211_WTP_RADIO_INFO:
				if(discoverResp->radioCount < CW_MAX_RADIO_NUM)
				{
					if(!(CWDecodeWTPRadioInformation(&completeMsg, elemLen, 
												    &discoverResp->radio[discoverResp->radioCount])))
						return CW_FALSE;

					discoverResp->radioCount++;
				}
				else
				{
					return CWErrorRaise(CW_ERROR_INVALID_FORMAT, "Too many 1048 radio information elements");
				}
				break;

			case CW_IE_CW_CONTROL_IPV4_ADDR:
				if(discoverResp->ctrlIPCount < CW_AC_MAX_CTRL_IP_COUNT)
				{
					if(!(CWDecodeCWControlIPv4Addresses(&completeMsg, elemLen, 
													   &discoverResp->ctrlIP[discoverResp->ctrlIPCount], 
													   &discoverResp->ctrlIPWtps[discoverResp->ctrlIPCount]))) 
						return CW_FALSE;

					discoverResp->ctrlIPCount++;
				}
				else
				{
					return CWErrorRaise(CW_ERROR_INVALID_FORMAT, "Too many control IPv4 address elements");
				}
				break; 

			default:
				//不支持的消息，跳过tlv
				CWDebugLog("Unknown element type: %d, skip len: %d", elemType, elemLen);
				completeMsg.offset += elemLen;
				break;
		}
	}
	
	if(completeMsg.offset != len) 
        return CWErrorRaise(CW_ERROR_INVALID_FORMAT, "Garbage at the End of the Message");
	
	return CW_TRUE;
}

