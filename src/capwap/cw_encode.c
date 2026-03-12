/*******************************************************************/
/* File Description: CAPWAP编码                                    */
/* File Author: liuliang                                           */
/* File date: 2026.3                                               */
/********************************************************************/

#include "../include/capwap/cw.h"



/************************************************************************* 
* 描述  ： 组装Discovery Request消息, 这个消息只会有一个分片，超过1400字节会编码失败
* 入参  :  CWEncodeBuffer 编码的存储空间，调用者提供 
* 返回值:  0 success, -1 failure
* 5.1.  Discovery Request Message（发现请求:1）
************************************************************************* */
int CWEncodeDiscoveryRequest(CWEncodeBuffer *buffer, WirelessInfo *wInfo) 
{
	int index = 0;
	int ret = 0;
	int k = 0;
	int i = 0;

	CWProtocolMessage transportHdr;
	CWProtocolMessage controlHdr;
	CWProtocolMessage msg;
	
    const int msgElemCount = 5 + CW_MAX_RADIO_NUM;
	CWProtocolMessage msgElems[msgElemCount];

	if(buffer == NULL) 
        return -1;
	
	index = CWMappingPreBuf(&transportHdr, &controlHdr, &msg, msgElems, msgElemCount);
	if(index < 0)
	{
		CWErrorLog("Failed to map preBuf");
		return index;
	}

	/* Assemble Message Elements */
	if((!(CWEncodeElemDiscoveryType(&msgElems[k++]))) ||
	   (!(CWEncodeElemWTPBoardData(&msgElems[k++])))	 ||
	   (!(CWEncodeElemWTPDescriptor(&msgElems[k++]))) ||
	   (!(CWEncodeElemWTPFrameTunnelMode(&msgElems[k++]))) ||
	   (!(CWEncodeElemWTPMACType(&msgElems[k++]))))
	{
		CWErrorLog("Failed to assemble message elements");
		goto fail_return;
	}

	//802.11射频信息元素
	for(i = 0; i<CW_MAX_RADIO_NUM; i++)
	{
		if(gCw.wtp.radios[i].radioID > 0)
		{
			u8 radioID = gCw.wtp.radios[i].radioID;
			u8 radioType = gCw.wtp.radios[i].radioType;
			if(!CWEncode80211WTPRadioInformation(&msgElems[k++], radioID, radioType)) 
			{
				CWErrorLog("Failed to assemble WTP Radio Information message element for radio %d", i+1);
				goto fail_return;
			}
		}
	}

	if(k > msgElemCount)
	{
		CWErrorLog("Message element count exceeds pre-allocated buffer size");
		goto fail_return;
	}

	//组装完整的消息，包含Transport Header、Control Header和消息元素
	ret = cw_assemble_message(buffer, CWGetSeqNum(), CW_MSG_DISCOVERY_REQUEST,
	                          &msg, &transportHdr, &controlHdr, wInfo,
				      		  msgElems, k, NULL, 0, CAPWAP_Header, gCw.wtp.macAddress);
	if(ret == CW_FALSE)
	{		
		CWErrorLog("Failed to assemble message");
		goto fail_return;
	}

	CWDeMapingPreBuf(index);
	return 0;

fail_return:
	CWDeMapingPreBuf(index);
	return -1;

}

/************************************************************************* 
* 描述  ： 组装Discovery Response消息, 这个消息只会有一个分片，超过1400字节会编码失败
* 入参  :  CWEncodeBuffer 编码的存储空间，调用者提供 
* 返回值:  0 success, -1 failure
* 5.2.  Discovery Response Message (发现响应:2)
************************************************************************* */
int CWEncodeDiscoveryResponse(CWEncodeBuffer *buffer, CWDiscoveryResponseArg *arg) 
{
	int index = 0;
	int ret = 0;
	int k = 0;
	int i = 0;

	CWProtocolMessage transportHdr;
	CWProtocolMessage controlHdr;
	CWProtocolMessage msg;

    const int msgElemCount = 2 + CW_MAX_RADIO_NUM + CW_AC_MAX_CTRL_IP_COUNT;
	CWProtocolMessage msgElems[msgElemCount];

	if(buffer == NULL || arg == NULL) 
        return -1;
	
	index = CWMappingPreBuf(&transportHdr, &controlHdr, &msg, msgElems, msgElemCount);
	if(index < 0)
	{
		CWErrorLog("Failed to map preBuf");
		return index;
	}

	/* Assemble Message Elements */
	if((!(CWEncodeElemACDescriptor(&msgElems[k++], arg->activeStations, arg->activeAPs))) ||
	   (!(CWEncodeElemACName(&msgElems[k++], arg->acName))))
	{
		CWErrorLog("Failed to assemble message elements");
		goto fail_return;
	}

	//802.11射频信息元素
	for(i = 0; i<CW_MAX_RADIO_NUM; i++)
	{
		if(arg->radioID[i] > 0)
		{
			u8 radioID = arg->radioID[i];
			u8 radioType = arg->radioType[i];
			if(!CWEncode80211WTPRadioInformation(&msgElems[k++], radioID, radioType)) 
			{
				CWErrorLog("Failed to assemble WTP Radio Information message element for radio %d", i+1);
				goto fail_return;
			}
		}
	}

	//ipv4
	for(i=0; i<arg->ctrlIPCount; i++) 
	{
		if(!CWEncodeElemAcControlIPv4(&msgElems[k++], arg->ctrlIP[i], arg->ctrlWTPCount[i])) 
		{
			CWErrorLog("Failed to assemble AC Control IPv4 message element for IP %d", i+1);
			goto fail_return;
		}
	}

	if(k > msgElemCount)
	{
		CWErrorLog("Message element count exceeds pre-allocated buffer size");
		goto fail_return;
	}

	//组装完整的消息，包含Transport Header、Control Header和消息元素
	ret = cw_assemble_message(buffer, CWGetSeqNum(), CW_MSG_DISCOVERY_RESPONSE,
	                          &msg, &transportHdr, &controlHdr, NULL,
				      		  msgElems, k, NULL, 0, CAPWAP_Header, arg->wtpMacFlag ? arg->wtpMac : NULL);
	if(ret == CW_FALSE)
	{		
		CWErrorLog("Failed to assemble message");
		goto fail_return;
	}

	CWDeMapingPreBuf(index);
	return 0;

fail_return:
	CWDeMapingPreBuf(index);
	return -1;

}



/************************************************************************* 
* 描述  ： 组装Join Request消息
* 入参  :  CWEncodeBuffer 编码的存储空间，调用者提供 
* 返回值:  0 success, -1 failure
* 6.1.  Join Request  (加入请求3)
************************************************************************* */
int CWEncodeJoinRequest(CWEncodeBuffer *buffer, CWJoinRequestArg *arg) 
{
	int index = 0;
	int ret = 0;
	int k = 0;
	int i = 0;

	CWProtocolMessage transportHdr;
	CWProtocolMessage controlHdr;
	CWProtocolMessage msg;

    const int msgElemCount = 9+CW_MAX_RADIO_NUM;
	CWProtocolMessage msgElems[msgElemCount];

	if(buffer == NULL || arg == NULL) 
        return -1;
	
	index = CWMappingPreBuf(&transportHdr, &controlHdr, &msg, msgElems, msgElemCount);
	if(index < 0)
	{
		CWErrorLog("Failed to map preBuf");
		return index;
	}

	/* Assemble Message Elements */
	if((!(CWEncodeElemLocationData(&msgElems[k++], arg->WTPLocation))) ||
	   (!(CWEncodeElemWTPBoardData(&msgElems[k++]))) ||
	   (!(CWEncodeElemWTPDescriptor(&msgElems[k++]))) ||
	   (!(CWEncodeElemLocalIPv4Address(&msgElems[k++], arg->ipAddr))) ||
	   (!(CWEncodeElemWTPName(&msgElems[k++], arg->WTPName))) ||
	   (!(CWEncodeElemSessionID(&msgElems[k++], arg->sessionID))) ||
	   (!(CWEncodeElemWTPFrameTunnelMode(&msgElems[k++]))) ||
	   (!(CWEncodeElemWTPMACType(&msgElems[k++]))) ||
	   (!(CWEncodeElemECNSupport(&msgElems[k++], gCw.wtp.ECN))))
	{
		CWErrorLog("Failed to assemble message elements");
		goto fail_return;
	}

	//802.11射频信息元素
	for(i = 0; i<CW_MAX_RADIO_NUM; i++)
	{
		if(gCw.wtp.radios[i].radioID > 0)
		{
			u8 radioID = gCw.wtp.radios[i].radioID;
			u8 radioType = gCw.wtp.radios[i].radioType;
			if(!CWEncode80211WTPRadioInformation(&msgElems[k++], radioID, radioType)) 
			{
				CWErrorLog("Failed to assemble WTP Radio Information message element for radio %d", i+1);
				goto fail_return;
			}
		}
	}

	if(k > msgElemCount)
	{
		CWErrorLog("Message element count exceeds pre-allocated buffer size");
		goto fail_return;
	}

	//组装完整的消息，包含Transport Header、Control Header和消息元素
	ret = cw_assemble_message(buffer, CWGetSeqNum(), CW_MSG_JOIN_REQUEST,
	                          &msg, &transportHdr, &controlHdr, &arg->wInfo,
				      		  msgElems, k, NULL, 0, CAPWAP_Header, arg->wtpMacFlag ? arg->wtpMac : NULL);
	if(ret == CW_FALSE)
	{		
		CWErrorLog("Failed to assemble message");
		goto fail_return;
	}

	CWDeMapingPreBuf(index);
	return 0;

fail_return:
	CWDeMapingPreBuf(index);
	return -1;

}


/************************************************************************* 
* 描述  ： 组装Join Response消息
* 入参  :  CWEncodeBuffer 编码的存储空间，调用者提供 
* 返回值:  0 success, -1 failure
* 6.2.  Join Response (加入响应4)
************************************************************************* */
int CWEncodeJoinResponse(CWEncodeBuffer *buffer, CWJoinResponseArg *arg) 
{
	int index = 0;
	int ret = 0;
	int k = 0;
	int i = 0;

	CWProtocolMessage transportHdr;
	CWProtocolMessage controlHdr;
	CWProtocolMessage msg;

    const int msgElemCount = 5+CW_AC_MAX_CTRL_IP_COUNT+CW_MAX_RADIO_NUM;
	CWProtocolMessage msgElems[msgElemCount];

	if(buffer == NULL || arg == NULL) 
        return -1;
	
	index = CWMappingPreBuf(&transportHdr, &controlHdr, &msg, msgElems, msgElemCount);
	if(index < 0)
	{
		CWErrorLog("Failed to map preBuf");
		return index;
	}

	/* Assemble Message Elements */
	if((!(CWEncodeElemResultCode(&msgElems[k++], arg->resultCode))) ||
	   (!(CWEncodeElemACDescriptor(&msgElems[k++], arg->activeStations, arg->activeAPs))) ||
	   (!(CWEncodeElemACName(&msgElems[k++], arg->acName))) ||
	   (!(CWEncodeElemECNSupport(&msgElems[k++], gCw.ac.ECN))) ||
	   (!(CWEncodeElemLocalIPv4Address(&msgElems[k++], arg->ctrlIP[0]))))
	{
		CWErrorLog("Failed to assemble message elements");
		goto fail_return;
	}
	
	//ipv4
	for(i=0; i<arg->ctrlIPCount; i++) 
	{
		if(!CWEncodeElemAcControlIPv4(&msgElems[k++], arg->ctrlIP[i], arg->ctrlWTPCount[i])) 
		{
			CWErrorLog("Failed to assemble AC Control IPv4 message element for IP %d", i+1);
			goto fail_return;
		}
	}

	//802.11射频信息元素
	for(i = 0; i<CW_MAX_RADIO_NUM; i++)
	{
		if(arg->radioID[i] > 0)
		{
			u8 radioID = arg->radioID[i];
			u8 radioType = arg->radioType[i];
			if(!CWEncode80211WTPRadioInformation(&msgElems[k++], radioID, radioType)) 
			{
				CWErrorLog("Failed to assemble WTP Radio Information message element for radio %d", i+1);
				goto fail_return;
			}
		}
	}

	if(k > msgElemCount)
	{
		CWErrorLog("Message element count exceeds pre-allocated buffer size");
		goto fail_return;
	}

	//组装完整的消息，包含Transport Header、Control Header和消息元素
	ret = cw_assemble_message(buffer, CWGetSeqNum(), CW_MSG_JOIN_RESPONSE,
	                          &msg, &transportHdr, &controlHdr, NULL,
				      		  msgElems, k, NULL, 0, CAPWAP_Header, arg->wtpMacFlag ? arg->wtpMac : NULL);
	if(ret == CW_FALSE)
	{		
		CWErrorLog("Failed to assemble message");
		goto fail_return;
	}

	CWDeMapingPreBuf(index);
	return 0;

fail_return:
	CWDeMapingPreBuf(index);
	return -1;

}


/************************************************************************* 
* 描述  ： 组装Configuration Status Request消息
* 入参  :  CWEncodeBuffer 编码的存储空间，调用者提供 
* 返回值:  0 success, -1 failure
* 8.2.  Configuration Status Request  (配置状态请求 5)
************************************************************************* */
int CWEncodeConfigStatusRequest(CWEncodeBuffer *buffer, CWConfigureStatusRequestArg *arg) 
{
	int index = 0;
	int ret = 0;
	int k = 0;
	int i = 0;

	CWProtocolMessage transportHdr;
	CWProtocolMessage controlHdr;
	CWProtocolMessage msg;
	
    const int msgElemCount = 3 + CW_MAX_RADIO_NUM*6 + CW_AC_MAX_BACKUP_COUNT;
	CWProtocolMessage msgElems[msgElemCount];

	if(buffer == NULL || arg == NULL) 
        return -1;
	
	index = CWMappingPreBuf(&transportHdr, &controlHdr, &msg, msgElems, msgElemCount);
	if(index < 0)
	{
		CWErrorLog("Failed to map preBuf");
		return index;
	}

	/* Assemble Message Elements */
	if((!(CWEncodeElemACName(&msgElems[k++], arg->acName))) ||
	   (!(CWEncodeElemStatisticsTimer(&msgElems[k++], arg->statisticsTimer))) ||
	   (!(CWEncodeElemWTPRebootStatistics(&msgElems[k++], &arg->statistics))))
	{
		CWErrorLog("Failed to assemble message elements");
		goto fail_return;
	}

	//AC名称和优先级
	for(i=0; i<arg->ACNameCFGCount; i++) 
	{
		if(!CWEncodeElemACNameWithIndex(&msgElems[k++], arg->ACNameCFGs[i].priority, arg->ACNameCFGs[i].ACName)) 
		{
			CWErrorLog("Failed to assemble AC Name with Index message element for backup AC %d", i+1);
			goto fail_return;
		}
	}

	//RadioAdminState
	for(i=0; i<CW_MAX_RADIO_NUM; i++) 
	{
		if(arg->radioInfo[i].radioID > 0)
		{
			if(!CWEncodeElemRadioAdminState(&msgElems[k++], arg->radioInfo[i].radioID, arg->radioInfo[i].radioState)) 
			{
				CWErrorLog("Failed to assemble AC Control IPv4 message element for IP %d", i+1);
				goto fail_return;
			}
		}
	}

	//802.11射频信息元素
	for(i = 0; i<CW_MAX_RADIO_NUM; i++)
	{
		if(arg->radioInfo[i].radioID > 0)
		{
			u8 radioID = arg->radioInfo[i].radioID;
			u8 radioType = arg->radioInfo[i].radioType;
			if(!CWEncode80211WTPRadioInformation(&msgElems[k++], radioID, radioType)) 
			{
				CWErrorLog("Failed to assemble WTP Radio Information message element for radio %d", i+1);
				goto fail_return;
			}

			if(!CWEncodeElemRadioAdminState(&msgElems[k++], radioID, arg->radioInfo[i].radioState)) 
			{
				CWErrorLog("Failed to assemble Radio Administrative State message element for radio %d", i+1);
				goto fail_return;
			}

			u16 fchannel = arg->radioInfo[i].firstChannel;
			u16 numChannels = arg->radioInfo[i].numChannels;
			u16 maxTxPower = arg->radioInfo[i].maxTxPower;
			if(numChannels >0)
			{
				if(!CWEncode80211MultiDomainCapability(&msgElems[k++], radioID, fchannel, numChannels, maxTxPower)) 
				{
					CWErrorLog("Failed to assemble IEEE 802.11 Multi-Domain Capability message element for radio %d", i+1);
					goto fail_return;
				}
			}

			if(arg->radioInfo[i].numSupportedRate > 0)
			{
				if(!CWEncode80211SupportedRates(&msgElems[k++], radioID, arg->radioInfo[i].supportedRate, 
												arg->radioInfo[i].numSupportedRate)) 
				{
					CWErrorLog("Failed to assemble IEEE 802.11 Supported Rates message element for radio %d", i+1);
					goto fail_return;
				}
			}

			if(arg->radioInfo[i].numTxPowerLevel > 0)
			{
				if(!CWEncode80211SupportedTxPowerLevel(&msgElems[k++], radioID, arg->radioInfo[i].numTxPowerLevel, 
														arg->radioInfo[i].txPowerLevel)) 
				{
					CWErrorLog("Failed to assemble IEEE 802.11 Supported Tx Power Level message element for radio %d", i+1);
					goto fail_return;
				}
			}

			if(arg->radioInfo[i].txPower > 0)
			{
				if(!CWEncode80211TxPower(&msgElems[k++], radioID, arg->radioInfo[i].txPower)) 
				{
					CWErrorLog("Failed to assemble IEEE 802.11 TxPower message element for radio %d", i+1);
					goto fail_return;
				}
			}
		}
	}

	if(k > msgElemCount)
	{
		CWErrorLog("Message element count exceeds pre-allocated buffer size");
		goto fail_return;
	}

	//组装完整的消息，包含Transport Header、Control Header和消息元素
	ret = cw_assemble_message(buffer, CWGetSeqNum(), CW_MSG_CONFIG_STATUS_REQUEST,
	                          &msg, &transportHdr, &controlHdr, &arg->wInfo,
				      		  msgElems, k, NULL, 0, CAPWAP_Header, arg->wtpMacFlag ? arg->wtpMac : NULL);
	if(ret == CW_FALSE)
	{		
		CWErrorLog("Failed to assemble message");
		goto fail_return;
	}

	CWDeMapingPreBuf(index);
	return 0;

fail_return:
	CWDeMapingPreBuf(index);
	return -1;

}




/************************************************************************* 
* 描述  ： 组装Configuration Status Response消息
* 入参  :  CWEncodeBuffer 编码的存储空间，调用者提供 
* 返回值:  0 success, -1 failure
* 8.3.  Configuration Status Response (配置状态响应 6)
************************************************************************* */
int CWEncodeConfigStatusResponse(CWEncodeBuffer *buffer, CWConfigureStatusResponseArg *arg)
{
	int index = 0;
	int ret = 0;
	int k = 0;
	int i = 0;
	u32 backupIp[CW_AC_MAX_BACKUP_COUNT];

	CWProtocolMessage transportHdr;
	CWProtocolMessage controlHdr;
	CWProtocolMessage msg;
	
    const int msgElemCount = 4 + CW_MAX_RADIO_NUM;
	CWProtocolMessage msgElems[msgElemCount];

	if(buffer == NULL) 
        return -1;
	
	index = CWMappingPreBuf(&transportHdr, &controlHdr, &msg, msgElems, msgElemCount);
	if(index < 0)
	{
		CWErrorLog("Failed to map preBuf");
		return index;
	}

	for(i=0; i < arg->backupAcCount; i++) 
	{
		backupIp[i] = arg->backupACs[i].ipAddr;
	}

	/* Assemble Message Elements */
	if((!(CWEncodeElemACIPv4List(&msgElems[k++], arg->backupAcCount, backupIp))) ||
	   (!(CWEncodeElemCWTimer(&msgElems[k++], arg->discoveryTimer, arg->echoTimer))) ||
	   (!(CWEncodeElemIdleTimeout(&msgElems[k++],arg->idleTimeout))) ||
	   (!(CWEncodeElemWTPFallback(&msgElems[k++], arg->WTPFallback))))
	{
		CWErrorLog("Failed to assemble message elements");
		goto fail_return;
	}

	for(i = 0; i<CW_MAX_RADIO_NUM; i++)
	{
		if(arg->radioID[i] > 0)
		{
			u8 radioID = arg->radioID[i];
			u8 reportInterval = arg->reportInterval[i];
			if(!CWEncodeElemDecryptErrorReportPeriod(&msgElems[k++], radioID, reportInterval)) 
			{
				CWErrorLog("Failed to assemble Decrypt Error Report element for radio %d", i+1);
				goto fail_return;
			}
		}
	}

    if(k > msgElemCount)
	{
		CWErrorLog("Message element count exceeds pre-allocated buffer size");
		goto fail_return;
	}

	//组装完整的消息，包含Transport Header、Control Header和消息元素
	ret = cw_assemble_message(buffer, CWGetSeqNum(), CW_MSG_CONFIG_STATUS_RESPONSE,
	                          &msg, &transportHdr, &controlHdr, NULL,
				      		  msgElems, k, NULL, 0, CAPWAP_Header, NULL);
	if(ret == CW_FALSE)
	{		
		CWErrorLog("Failed to assemble message");
		goto fail_return;
	}

	CWDeMapingPreBuf(index);
	return 0;

fail_return:
	CWDeMapingPreBuf(index);
	return -1;

}


/************************************************************************* 
* 描述  ： 组装Configuration Update Request消息
* 入参  :  CWEncodeBuffer 编码的存储空间，调用者提供 
* 返回值:  0 success, -1 failure
* 8.4.  Configuration Update Request (配置更新请求 7)
************************************************************************* */
int CWEncodeConfigUpdateRequest(CWEncodeBuffer *buffer, CWConfigUpdateRequestArg *arg)
{
	int index = 0;
	int ret = 0;
	int k = 0;
	int i = 0;

	CWProtocolMessage transportHdr;
	CWProtocolMessage controlHdr;
	CWProtocolMessage msg;
	
    const int msgElemCount = 8 + CW_AC_MAX_BACKUP_COUNT + CW_MAX_RADIO_NUM *2 + CW_AC_MAX_VENDOR_INFOS;
	CWProtocolMessage msgElems[msgElemCount];

	if(buffer == NULL || arg == NULL) 
        return -1;
	
	index = CWMappingPreBuf(&transportHdr, &controlHdr, &msg, msgElems, msgElemCount);
	if(index < 0)
	{
		CWErrorLog("Failed to map preBuf");
		return index;
	}

	/* Assemble Message Elements */
	for(i=0; i<arg->change_ACName_count; i++) 
	{
		if(!CWEncodeElemACNameWithIndex(&msgElems[k++], arg->ACNames[i].priority, arg->ACNames[i].ACName)) 
		{
			CWErrorLog("Failed to assemble AC Name with Index message element for backup AC %d", i+1);
			goto fail_return;
		}
	}

	if(arg->acTimestamp != 0)
	{
		if(!CWEncodeElemACTimestamp(&msgElems[k++], arg->acTimestamp))
		{
			CWErrorLog("Failed to assemble AC Timestamp message element");
			goto fail_return;
		}
	}

	if(arg->discoveryTimer != 0 && arg->echoTimer != 0)
	{
		if(!CWEncodeElemCWTimer(&msgElems[k++], arg->discoveryTimer, arg->echoTimer)) 
		{
			CWErrorLog("Failed to assemble CW Timer message element");
			goto fail_return;
		}
	}

	for(i=0; i< CW_MAX_RADIO_NUM; i++)
	{
		if(arg->radioID[i] >0)
		{
			u8 radioID = arg->radioID[i];

			if(arg->DecryptionReportInterval[i] != 0)
			{
				if(!CWEncodeElemDecryptErrorReportPeriod(&msgElems[k++], radioID, arg->DecryptionReportInterval[i])) 
				{
					CWErrorLog("Failed to assemble Decrypt Error Report element for radio %d", i+1);
					goto fail_return;
				}
			}

			if(arg->changeRadioStat[i] > 0)
			{
				if(!CWEncodeElemRadioAdminState(&msgElems[k++], radioID, arg->radioState[i])) 
				{
					CWErrorLog("Failed to assemble Radio Admin State element for radio %d", i+1);
					goto fail_return;
				}
			}
		}

	}

	if(arg->idleTimeout != 0)
	{
		if(!CWEncodeElemIdleTimeout(&msgElems[k++], arg->idleTimeout)) 
		{
			CWErrorLog("Failed to assemble Idle Timeout message element");
			goto fail_return;
		}
	}

	if(strlen(arg->locationData) > 0)
	{
		if(!CWEncodeElemLocationData(&msgElems[k++], arg->locationData)) 
		{
			CWErrorLog("Failed to assemble Location Data message element");
			goto fail_return;
		}
	}

	if(arg->statisticsTimer !=0)
	{
		if(!CWEncodeElemStatisticsTimer(&msgElems[k++], arg->statisticsTimer)) 
		{
			CWErrorLog("Failed to assemble Statistics Timer message element");
			goto fail_return;
		}
	}

	if(arg->changeWTPFallback)
	{
		if(!CWEncodeElemWTPFallback(&msgElems[k++], arg->WTPFallback)) 
		{
			CWErrorLog("Failed to assemble WTP Fallback message element");
			goto fail_return;
		}
	}

	if(strlen(arg->wtpName) > 0)
	{
		if(!CWEncodeElemWTPName(&msgElems[k++], arg->wtpName)) 
		{
			CWErrorLog("Failed to assemble WTP Name message element");
			goto fail_return;
		}
	}

	for(i=0; i< arg->vendorInfoCount; i++)
	{
		u32 vendorID = gCw.ac.vendorIdentifier;
		if(!CWEncodeElemVendorSpecificPayload(&msgElems[k++], vendorID, 
											  arg->vendorInfos[i].acVendorType, 
											  arg->vendorInfos[i].value, 
											  arg->vendorInfos[i].length)) 
		{
			CWErrorLog("Failed to assemble Vendor Info message element for vendor %d", i+1);
			goto fail_return;
		}
	}

	if(k > msgElemCount)
	{
		CWErrorLog("Message element count exceeds pre-allocated buffer size");
		goto fail_return;
	}

	//组装完整的消息，包含Transport Header、Control Header和消息元素
	ret = cw_assemble_message(buffer, CWGetSeqNum(), CW_MSG_CONFIG_UPDATE_REQUEST,
	                          &msg, &transportHdr, &controlHdr, NULL,
				      		  msgElems, k, NULL, 0, CAPWAP_Header, arg->wtpMacFlag ? arg->wtpMac : NULL);
	if(ret == CW_FALSE)
	{		
		CWErrorLog("Failed to assemble message");
		goto fail_return;
	}

	CWDeMapingPreBuf(index);
	return 0;

fail_return:
	CWDeMapingPreBuf(index);
	return -1;

}


/************************************************************************* 
* 描述  ： 组装Configuration Status Response消息
* 入参  :  CWEncodeBuffer 编码的存储空间，调用者提供 
* 返回值:  0 success, -1 failure
* 8.5.  Configuration Update Response (配置更新响应 8)
************************************************************************* */
int CWEncodeConfigUpdateResponse(CWEncodeBuffer *buffer, CWProtocolResultCode code)
{
	int index = 0;
	int ret = 0;
	int k = 0;

	CWProtocolMessage transportHdr;
	CWProtocolMessage controlHdr;
	CWProtocolMessage msg;

    const int msgElemCount = 1;
	CWProtocolMessage msgElems[msgElemCount];

	if(buffer == NULL) 
        return -1;
	
	index = CWMappingPreBuf(&transportHdr, &controlHdr, &msg, msgElems, msgElemCount);
	if(index < 0)
	{
		CWErrorLog("Failed to map preBuf");
		return index;
	}

	/* Assemble Message Elements */
	if(!CWEncodeElemResultCode(&msgElems[k++], code))
	{
		CWErrorLog("Failed to assemble message elements");
		goto fail_return;
	}

    if(k > msgElemCount)
	{
		CWErrorLog("Message element count exceeds pre-allocated buffer size");
		goto fail_return;
	}

	//组装完整的消息，包含Transport Header、Control Header和消息元素
	ret = cw_assemble_message(buffer, CWGetSeqNum(), CW_MSG_CONFIG_UPDATE_RESPONSE,
	                          &msg, &transportHdr, &controlHdr, NULL,
				      		  msgElems, k, NULL, 0, CAPWAP_Header, NULL);
	if(ret == CW_FALSE)
	{		
		CWErrorLog("Failed to assemble message");
		goto fail_return;
	}

	CWDeMapingPreBuf(index);
	return 0;

fail_return:
	CWDeMapingPreBuf(index);
	return -1;

}



/************************************************************************* 
* 描述  ： 组装Change State Event Request消息
* 入参  :  CWEncodeBuffer 编码的存储空间，调用者提供 
* 返回值:  0 success, -1 failure
* 8.6.  Change State Event Request (改变状态事件请求 11)
************************************************************************* */
int CWEncodeChangeStateEventRequest(CWEncodeBuffer *buffer, CWChangeStateEventRequestArg *arg)
{
	int index = 0;
	int ret = 0;
	int k = 0;

	CWProtocolMessage transportHdr;
	CWProtocolMessage controlHdr;
	CWProtocolMessage msg;

    const int msgElemCount = 1 + CW_MAX_RADIO_NUM;
	CWProtocolMessage msgElems[msgElemCount];

	if(buffer == NULL) 
        return -1;
	
	index = CWMappingPreBuf(&transportHdr, &controlHdr, &msg, msgElems, msgElemCount);
	if(index < 0)
	{
		CWErrorLog("Failed to map preBuf");
		return index;
	}

	/* Assemble Message Elements */
	//无线状态
	for(int i = 0; i<CW_MAX_RADIO_NUM; i++)
	{
		if(arg->radioStat[i].radioID > 0)
		{
			if(!CWEncodeElemRadioOperationalState(&msgElems[k++], arg->radioStat[i].radioID, 
				                                   arg->radioStat[i].radioState, arg->radioStat[i].Cause))
			{
				CWErrorLog("Failed to assemble message elements");
				goto fail_return;
			}
		}
	}

	if(!CWEncodeElemResultCode(&msgElems[k++], arg->code))
	{
		CWErrorLog("Failed to assemble message elements");
		goto fail_return;
	}

    if(k > msgElemCount)
	{
		CWErrorLog("Message element count exceeds pre-allocated buffer size");
		goto fail_return;
	}

	//组装完整的消息，包含Transport Header、Control Header和消息元素
	ret = cw_assemble_message(buffer, CWGetSeqNum(), CW_MSG_CHANGE_STATE_EVENT_REQUEST,
	                          &msg, &transportHdr, &controlHdr, &arg->wInfo,
				      		  msgElems, k, NULL, 0, CAPWAP_Header, NULL);
	if(ret == CW_FALSE)
	{		
		CWErrorLog("Failed to assemble message");
		goto fail_return;
	}

	CWDeMapingPreBuf(index);
	return 0;

fail_return:
	CWDeMapingPreBuf(index);
	return -1;

}





/************************************************************************* 
* 描述  ： 组装Change State Event Response消息
* 入参  :  CWEncodeBuffer 编码的存储空间，调用者提供 
* 返回值:  0 success, -1 failure
* 8.7.  Change State Event Response (改变状态事件响应 12)
************************************************************************* */
int CWEncodeChangeStateEventResponse(CWEncodeBuffer *buffer, CWProtocolResultCode code)
{
	int index = 0;
	int ret = 0;
	int k = 0;

	CWProtocolMessage transportHdr;
	CWProtocolMessage controlHdr;
	CWProtocolMessage msg;

    const int msgElemCount = 1;
	CWProtocolMessage msgElems[msgElemCount];

	if(buffer == NULL) 
        return -1;
	
	index = CWMappingPreBuf(&transportHdr, &controlHdr, &msg, msgElems, msgElemCount);
	if(index < 0)
	{
		CWErrorLog("Failed to map preBuf");
		return index;
	}

	/* Assemble Message Elements */
	if(!CWEncodeElemResultCode(&msgElems[k++], code))
	{
		CWErrorLog("Failed to assemble message elements");
		goto fail_return;
	}

    if(k > msgElemCount)
	{
		CWErrorLog("Message element count exceeds pre-allocated buffer size");
		goto fail_return;
	}

	//组装完整的消息，包含Transport Header、Control Header和消息元素
	ret = cw_assemble_message(buffer, CWGetSeqNum(), CW_MSG_CHANGE_STATE_EVENT_RESPONSE,
	                          &msg, &transportHdr, &controlHdr, NULL,
				      		  msgElems, k, NULL, 0, CAPWAP_Header, NULL);
	if(ret == CW_FALSE)
	{		
		CWErrorLog("Failed to assemble message");
		goto fail_return;
	}

	CWDeMapingPreBuf(index);
	return 0;

fail_return:
	CWDeMapingPreBuf(index);
	return -1;

}



/************************************************************************* 
* 描述  ： 组装Echo Request消息
* 入参  :  CWEncodeBuffer 编码的存储空间，调用者提供 
* 返回值:  0 success, -1 failure
* 7.1.  Echo Request  (回显请求13)
************************************************************************* */
int CWEncodeEchoRequest(CWEncodeBuffer *buffer)
{
	int index = 0;
	int ret = 0;

	CWProtocolMessage transportHdr;
	CWProtocolMessage controlHdr;
	CWProtocolMessage msg;

	if(buffer == NULL) 
        return -1;
	
	index = CWMappingPreBuf(&transportHdr, &controlHdr, &msg, NULL, 0);
	if(index < 0)
	{
		CWErrorLog("Failed to map preBuf");
		return index;
	}

	//组装完整的消息，包含Transport Header、Control Header和消息元素
	ret = cw_assemble_message(buffer, CWGetSeqNum(), CW_MSG_ECHO_REQUEST,
	                          &msg, &transportHdr, &controlHdr, NULL,
				      		  NULL, 0, NULL, 0, CAPWAP_Header, NULL);
	if(ret == CW_FALSE)
	{		
		CWErrorLog("Failed to assemble message");
		goto fail_return;
	}

	CWDeMapingPreBuf(index);
	return 0;

fail_return:
	CWDeMapingPreBuf(index);
	return -1;

}


/************************************************************************* 
* 描述  ： 组装Echo Response消息
* 入参  :  CWEncodeBuffer 编码的存储空间，调用者提供 
* 返回值:  0 success, -1 failure
* 7.2.  Echo Response  (回显响应14)
************************************************************************* */
int CWEncodeEchoResponse(CWEncodeBuffer *buffer)
{
	int index = 0;
	int ret = 0;

	CWProtocolMessage transportHdr;
	CWProtocolMessage controlHdr;
	CWProtocolMessage msg;

	if(buffer == NULL) 
        return -1;
	
	index = CWMappingPreBuf(&transportHdr, &controlHdr, &msg, NULL, 0);
	if(index < 0)
	{
		CWErrorLog("Failed to map preBuf");
		return index;
	}

	//组装完整的消息，包含Transport Header、Control Header和消息元素
	ret = cw_assemble_message(buffer, CWGetSeqNum(), CW_MSG_ECHO_RESPONSE,
	                          &msg, &transportHdr, &controlHdr, NULL,
				      		  NULL, 0, NULL, 0, CAPWAP_Header, NULL);
	if(ret == CW_FALSE)
	{		
		CWErrorLog("Failed to assemble message");
		goto fail_return;
	}

	CWDeMapingPreBuf(index);
	return 0;

fail_return:
	CWDeMapingPreBuf(index);
	return -1;

}


/************************************************************************* 
* 描述  ： 组装Keep-alive消息
* 入参  :  CWEncodeBuffer 编码的存储空间，调用者提供 
* 返回值:  0 success, -1 failure
* Keep-alive

CWEncodeElemSessionID(CWProtocolMessage *msgPtr, char * sessionID)
************************************************************************* */
int CWEncodeKeep_alive(CWEncodeBuffer *buffer, char * sessionID)
{
	int index = 0;
	int k = 0;

	CWProtocolMessage transportHdr;
	CWProtocolMessage controlHdr;
	CWProtocolMessage msg;

    const int msgElemCount = 1;
	CWProtocolMessage msgElems[msgElemCount];

	if(buffer == NULL || sessionID == NULL) 
        return -1;
	
	index = CWMappingPreBuf(&transportHdr, &controlHdr, &msg, msgElems, msgElemCount);
	if(index < 0)
	{
		CWErrorLog("Failed to map preBuf");
		return index;
	}

	/* Assemble Message Elements */
	if(!CWEncodeElemSessionID(&msgElems[k++], sessionID))
	{
		CWErrorLog("Failed to assemble message elements");
		goto fail_return;
	}

    if(k > msgElemCount)
	{
		CWErrorLog("Message element count exceeds pre-allocated buffer size");
		goto fail_return;
	}

	//组装完整的消息，包含Transport Header和消息元素
	u16 msgElemsLen = 2 + msgElems[0].offset;

	//组装传输头 Assemble Transport Header
	CWTransportHead tmp_transport_head;
	memset(&tmp_transport_head, 0, sizeof(CWTransportHead));
	tmp_transport_head.isKeepAlive = 1;
	if (!(CWEncodeTransportHeader(&transportHdr, &tmp_transport_head))) 
	{
		return CW_FALSE;
	}

	//填充头
	CWDataCopy(&buffer->data[0], &transportHdr);

	//填充长度
	struct CWData_t *pdata = (struct CWData_t *)&buffer->data[0];
	u16 val = htons(msgElemsLen);
	CW_MEMCPY(&(pdata->msg[pdata->len]), &(val), sizeof(u16));
	pdata->len += sizeof(u16);

	//填充元素
	CWDataCopy(&buffer->data[0], &msgElems[0]);

	buffer->fragmentCount = 1;

	CWDebugLog("Assembled Keep-alive message len: %d", pdata->len);

	CWDeMapingPreBuf(index);
	return 0;

fail_return:
	CWDeMapingPreBuf(index);
	return -1;

}

