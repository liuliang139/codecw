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
	int ret = 0;
	int k = 0;
	int i = 0;
	
    const int msgElemCount = 5 + CW_MAX_RADIO_NUM;
	CWProtocolMessage msgElems[msgElemCount];

	if(buffer == NULL || wInfo == NULL) 
        return -1;
	
	ret = CWMappingPreBuf(msgElems, msgElemCount);
	if(ret != 0)
	{
		CWErrorLog("Failed to map preBuf");
		return -1;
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

	//更新wtp无线信息
	if(wInfo != NULL) 
	{
		memcpy(&gCw.wtp.wirelessInfo, wInfo, sizeof(WirelessInfo));
	}

	//组装完整的消息，包含Transport Header、Control Header和消息元素
	ret = cw_assemble_message(buffer,  0, CWGetSeqNum(), CW_MSG_DISCOVERY_REQUEST,
				      		msgElems, k, NULL, 0, CAPWAP_Header, gCw.wtp.macAddress);
	if(ret == CW_FALSE)
	{		
		CWErrorLog("Failed to assemble message");
		goto fail_return;
	}

	CWDeMapingPreBuf();
	return 0;

fail_return:
	CWDeMapingPreBuf();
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
	int ret = 0;
	int k = 0;
	int i = 0;
	
    const int msgElemCount = 2 + CW_MAX_RADIO_NUM + CW_AC_MAX_CTRL_IP_COUNT;
	CWProtocolMessage msgElems[msgElemCount];

	if(buffer == NULL || arg == NULL) 
        return -1;
	
	ret = CWMappingPreBuf(msgElems, msgElemCount);
	if(ret != 0)
	{
		CWErrorLog("Failed to map preBuf");
		return -1;
	}

	/* Assemble Message Elements */
	if((!(CWEncodeElemACDescriptor(&msgElems[k++], arg->activeStations, arg->activeAPs))) ||
	   (!(CWEncodeElemACName(&msgElems[k++], gCw.ac.acName))))
	{
		CWErrorLog("Failed to assemble message elements");
		goto fail_return;
	}

	//802.11射频信息元素
	for(i = 0; i<CW_MAX_RADIO_NUM; i++)
	{
		if(gCw.ac.radios[i].radioID > 0)
		{
			u8 radioID = gCw.ac.radios[i].radioID;
			u8 radioType = gCw.ac.radios[i].radioType;
			if(!CWEncode80211WTPRadioInformation(&msgElems[k++], radioID, radioType)) 
			{
				CWErrorLog("Failed to assemble WTP Radio Information message element for radio %d", i+1);
				goto fail_return;
			}
		}
	}

	//ipv4
	for(i=0; i<gCw.ac.ctrlIPCount; i++) 
	{
		if(!CWEncodeElemAcControlIPv4(&msgElems[k++], gCw.ac.ctrlIP[i], arg->ctrlWTPCount[i])) 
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
	ret = cw_assemble_message(buffer,  0, CWGetSeqNum(), CW_MSG_DISCOVERY_RESPONSE,
				      		msgElems, k, NULL, 0, CAPWAP_Header, arg->wtpMacFlag ? arg->wtpMac : NULL);
	if(ret == CW_FALSE)
	{		
		CWErrorLog("Failed to assemble message");
		goto fail_return;
	}

	CWDeMapingPreBuf();
	return 0;

fail_return:
	CWDeMapingPreBuf();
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
	int ret = 0;
	int k = 0;
	int i = 0;
	
    const int msgElemCount = 9+CW_MAX_RADIO_NUM;
	CWProtocolMessage msgElems[msgElemCount];

	if(buffer == NULL || arg == NULL) 
        return -1;
	
	ret = CWMappingPreBuf(msgElems, msgElemCount);
	if(ret != 0)
	{
		CWErrorLog("Failed to map preBuf");
		return -1;
	}

	/* Assemble Message Elements */
	if((!(CWEncodeElemLocationData(&msgElems[k++], gCw.wtp.WTPLocation))) ||
	   (!(CWEncodeElemWTPBoardData(&msgElems[k++]))) ||
	   (!(CWEncodeElemWTPDescriptor(&msgElems[k++]))) ||
	   (!(CWEncodeElemLocalIPv4Address(&msgElems[k++], arg->ipAddr))) ||
	   (!(CWEncodeElemWTPName(&msgElems[k++], gCw.wtp.WTPName))) ||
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
	ret = cw_assemble_message(buffer,  0, CWGetSeqNum(), CW_MSG_JOIN_REQUEST,
				      		msgElems, k, NULL, 0, CAPWAP_Header, arg->wtpMacFlag ? arg->wtpMac : NULL);
	if(ret == CW_FALSE)
	{		
		CWErrorLog("Failed to assemble message");
		goto fail_return;
	}

	CWDeMapingPreBuf();
	return 0;

fail_return:
	CWDeMapingPreBuf();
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
	int ret = 0;
	int k = 0;
	int i = 0;
	
    const int msgElemCount = 5+CW_AC_MAX_CTRL_IP_COUNT+CW_MAX_RADIO_NUM;
	CWProtocolMessage msgElems[msgElemCount];

	if(buffer == NULL || arg == NULL) 
        return -1;
	
	ret = CWMappingPreBuf(msgElems, msgElemCount);
	if(ret != 0)
	{
		CWErrorLog("Failed to map preBuf");
		return -1;
	}

	/* Assemble Message Elements */
	if((!(CWEncodeElemResultCode(&msgElems[k++], arg->resultCode))) ||
	   (!(CWEncodeElemACDescriptor(&msgElems[k++], arg->activeStations, arg->activeAPs))) ||
	   (!(CWEncodeElemACName(&msgElems[k++], gCw.ac.acName))) ||
	   (!(CWEncodeElemECNSupport(&msgElems[k++], gCw.ac.ECN))) ||
	   (!(CWEncodeElemLocalIPv4Address(&msgElems[k++], gCw.ac.ctrlIP[0]))))
	{
		CWErrorLog("Failed to assemble message elements");
		goto fail_return;
	}

	//ipv4
	for(i=0; i<gCw.ac.ctrlIPCount; i++) 
	{
		if(!CWEncodeElemAcControlIPv4(&msgElems[k++], gCw.ac.ctrlIP[i], arg->ctrlWTPCount[i])) 
		{
			CWErrorLog("Failed to assemble AC Control IPv4 message element for IP %d", i+1);
			goto fail_return;
		}
	}

	//802.11射频信息元素
	for(i = 0; i<CW_MAX_RADIO_NUM; i++)
	{
		if(gCw.ac.radios[i].radioID > 0)
		{
			u8 radioID = gCw.ac.radios[i].radioID;
			u8 radioType = gCw.ac.radios[i].radioType;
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
	ret = cw_assemble_message(buffer,  0, CWGetSeqNum(), CW_MSG_JOIN_RESPONSE,
				      		msgElems, k, NULL, 0, CAPWAP_Header, arg->wtpMacFlag ? arg->wtpMac : NULL);
	if(ret == CW_FALSE)
	{		
		CWErrorLog("Failed to assemble message");
		goto fail_return;
	}

	CWDeMapingPreBuf();
	return 0;

fail_return:
	CWDeMapingPreBuf();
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
	int ret = 0;
	int k = 0;
	int i = 0;
	
    const int msgElemCount = 3 + CW_MAX_RADIO_NUM*6 + CW_AC_MAX_BACKUP_COUNT;
	CWProtocolMessage msgElems[msgElemCount];

	if(buffer == NULL || arg == NULL) 
        return -1;
	
	ret = CWMappingPreBuf(msgElems, msgElemCount);
	if(ret != 0)
	{
		CWErrorLog("Failed to map preBuf");
		return -1;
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
	for(i=0; i<gCw.wtp.ACNameCFGCount; i++) 
	{
		if(!CWEncodeElemACNameWithIndex(&msgElems[k++], gCw.wtp.ACNameCFGs[i].priority, gCw.wtp.ACNameCFGs[i].ACName)) 
		{
			CWErrorLog("Failed to assemble AC Name with Index message element for backup AC %d", i+1);
			goto fail_return;
		}
	}

	//RadioAdminState
	for(i=0; i<CW_MAX_RADIO_NUM; i++) 
	{
		if(gCw.wtp.radios[i].radioID > 0)
		{
			if(!CWEncodeElemRadioAdminState(&msgElems[k++], gCw.wtp.radios[i].radioID, gCw.wtp.radios[i].radioState)) 
			{
				CWErrorLog("Failed to assemble AC Control IPv4 message element for IP %d", i+1);
				goto fail_return;
			}
		}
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

			u16 fchannel = gCw.wtp.radios[i].firstChannel;
			u16 numChannels = gCw.wtp.radios[i].numChannels;
			u16 maxTxPower = gCw.wtp.radios[i].maxTxPower;
			if(numChannels >0)
			{
				if(!CWEncode80211MultiDomainCapability(&msgElems[k++], radioID, fchannel, numChannels, maxTxPower)) 
				{
					CWErrorLog("Failed to assemble IEEE 802.11 Multi-Domain Capability message element for radio %d", i+1);
					goto fail_return;
				}
			}

			if(gCw.wtp.radios[i].numSupportedRate > 0)
			{
				if(!CWEncode80211SupportedRates(&msgElems[k++], radioID, gCw.wtp.radios[i].supportedRate, 
												gCw.wtp.radios[i].numSupportedRate)) 
				{
					CWErrorLog("Failed to assemble IEEE 802.11 Supported Rates message element for radio %d", i+1);
					goto fail_return;
				}
			}

			if(gCw.wtp.radios[i].numTxPowerLevel > 0)
			{
				if(!CWEncode80211SupportedTxPowerLevel(&msgElems[k++], radioID, gCw.wtp.radios[i].numTxPowerLevel, 
														gCw.wtp.radios[i].txPowerLevel)) 
				{
					CWErrorLog("Failed to assemble IEEE 802.11 Supported Tx Power Level message element for radio %d", i+1);
					goto fail_return;
				}
			}

			if(gCw.wtp.radios[i].txPower > 0)
			{
				if(!CWEncode80211TxPower(&msgElems[k++], radioID, gCw.wtp.radios[i].txPower)) 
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
	ret = cw_assemble_message(buffer,  0, CWGetSeqNum(), CW_MSG_CONFIG_STATUS_REQUEST,
				      		msgElems, k, NULL, 0, CAPWAP_Header, arg->wtpMacFlag ? arg->wtpMac : NULL);
	if(ret == CW_FALSE)
	{		
		CWErrorLog("Failed to assemble message");
		goto fail_return;
	}

	CWDeMapingPreBuf();
	return 0;

fail_return:
	CWDeMapingPreBuf();
	return -1;

}




/************************************************************************* 
* 描述  ： 组装Configuration Status Response消息
* 入参  :  CWEncodeBuffer 编码的存储空间，调用者提供 
* 返回值:  0 success, -1 failure
* 8.3.  Configuration Status Response (配置状态响应 6)
************************************************************************* */
int CWEncodeConfigStatusResponse(CWEncodeBuffer *buffer)
{
	int ret = 0;
	int k = 0;
	int i = 0;
	u32 backupIp[CW_AC_MAX_BACKUP_COUNT];
	
    const int msgElemCount = 4 + CW_MAX_RADIO_NUM;
	CWProtocolMessage msgElems[msgElemCount];

	if(buffer == NULL) 
        return -1;
	
	ret = CWMappingPreBuf(msgElems, msgElemCount);
	if(ret != 0)
	{
		CWErrorLog("Failed to map preBuf");
		return -1;
	}

	for(i=0; i<gCw.ac.backupAcCount; i++) 
	{
		backupIp[i] = gCw.ac.backupACs[i].ipAddr;
	}

	/* Assemble Message Elements */
	if((!(CWEncodeElemACIPv4List(&msgElems[k++], gCw.ac.backupAcCount, backupIp))) ||
	   (!(CWEncodeElemCWTimer(&msgElems[k++], gCw.ac.discoveryTimer, gCw.ac.echoTimer))) ||
	   (!(CWEncodeElemIdleTimeout(&msgElems[k++],gCw.ac.idleTimeout))) ||
	   (!(CWEncodeElemWTPFallback(&msgElems[k++], gCw.ac.WTPFallback))))
	{
		CWErrorLog("Failed to assemble message elements");
		goto fail_return;
	}

	for(i = 0; i<CW_MAX_RADIO_NUM; i++)
	{
		if(gCw.ac.radios[i].radioID > 0)
		{
			u8 radioID = gCw.ac.radios[i].radioID;
			u8 reportInterval = gCw.ac.radios[i].reportInterval;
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
	ret = cw_assemble_message(buffer,  0, CWGetSeqNum(), CW_MSG_CONFIG_STATUS_RESPONSE,
				      		  msgElems, k, NULL, 0, CAPWAP_Header, NULL);
	if(ret == CW_FALSE)
	{		
		CWErrorLog("Failed to assemble message");
		goto fail_return;
	}

	CWDeMapingPreBuf();
	return 0;

fail_return:
	CWDeMapingPreBuf();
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
	int ret = 0;
	int k = 0;
	int i = 0;
	
    const int msgElemCount = 8 + CW_AC_MAX_BACKUP_COUNT + CW_MAX_RADIO_NUM *2 + CW_AC_MAX_VENDOR_INFOS;
	CWProtocolMessage msgElems[msgElemCount];

	if(buffer == NULL || arg == NULL) 
        return -1;
	
	ret = CWMappingPreBuf(msgElems, msgElemCount);
	if(ret != 0)
	{
		CWErrorLog("Failed to map preBuf");
		return -1;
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
		if(gCw.ac.radios[i].radioID >0)
		{
			u8 radioID = gCw.ac.radios[i].radioID;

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
	ret = cw_assemble_message(buffer,  0, CWGetSeqNum(), CW_MSG_CONFIG_UPDATE_REQUEST,
				      		  msgElems, k, NULL, 0, CAPWAP_Header, NULL);
	if(ret == CW_FALSE)
	{		
		CWErrorLog("Failed to assemble message");
		goto fail_return;
	}

	CWDeMapingPreBuf();
	return 0;

fail_return:
	CWDeMapingPreBuf();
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
	int ret = 0;
	int k = 0;
	
    const int msgElemCount = 1;
	CWProtocolMessage msgElems[msgElemCount];

	if(buffer == NULL) 
        return -1;
	
	ret = CWMappingPreBuf(msgElems, msgElemCount);
	if(ret != 0)
	{
		CWErrorLog("Failed to map preBuf");
		return -1;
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
	ret = cw_assemble_message(buffer,  0, CWGetSeqNum(), CW_MSG_CONFIG_STATUS_RESPONSE,
				      		  msgElems, k, NULL, 0, CAPWAP_Header, NULL);
	if(ret == CW_FALSE)
	{		
		CWErrorLog("Failed to assemble message");
		goto fail_return;
	}

	CWDeMapingPreBuf();
	return 0;

fail_return:
	CWDeMapingPreBuf();
	return -1;

}










