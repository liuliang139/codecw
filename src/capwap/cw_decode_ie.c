/*******************************************************************/
/* File Description: CAPWAP元素编解码                               */
/* File Author: liuliang                                           */
/* File date: 2026.3                                               */
/********************************************************************/

#include "../include/capwap/cw.h"


//4.6.21.  Discovery Type -Type:   20
CWBool CWDecodeDiscoveryType(CWProtocolMessage *msgPtr, int len, CWDiscoveryRequest *valPtr) 
{
	if(msgPtr == NULL || valPtr == NULL || len != 1)
	{
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);
	}

	valPtr->discoveryType = CWRetrieve8(msgPtr);
	CWDebugLog("CWDecodeDiscoveryType, discoveryType: %d", valPtr->discoveryType);
    return CW_TRUE;
}

//4.6.43.  WTP Frame Tunnel Mode- Type: 41
CWBool CWDecodeWTPFrameTunnelMode(CWProtocolMessage *msgPtr, int len, CWframeTunnelMode *valPtr) 
{	
	if(msgPtr == NULL || valPtr == NULL || len != 1)
	{
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);
	}

	*valPtr = CWRetrieve8(msgPtr);					
	CWDebugLog("CWDecodeWTPFrameTunnelMode, TunnelMode: %d", *valPtr);
    return CW_TRUE;
}

//4.6.44.  WTP MAC Type- Type: 44
CWBool CWDecodeWTPMACType(CWProtocolMessage *msgPtr, int len, CWMACType *valPtr) 
{	
	if(msgPtr == NULL || valPtr == NULL || len != 1)
	{
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);
	}

	*valPtr = CWRetrieve8(msgPtr);
	CWDebugLog("CWDecodeWTPMACType, MACType: %d", *valPtr);
	return CW_TRUE;
	
}


//4.6.40.  WTP Board Data -Type: 38
/*
      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |                       Vendor Identifier                       |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |        Board Data Type        |       Board Data Length       |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |                      Board Data Value...
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |        Board Data Type        |       Board Data Length       |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |                      Board Data Value...
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
CWBool CWDecodeWTPBoardData (CWProtocolMessage *msgPtr, int len, CWWTPBoardData *valPtr)
{
	int i = 0;
	int ptr = 0;

	if(msgPtr == NULL || valPtr == NULL )
	{
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);
	}

	//vendor ID
	valPtr->vendorId = CWRetrieve32(msgPtr);
	ptr += 4;

	valPtr->count = 0;
	while (ptr < len) 
	{
		if(i >= 4 || (ptr + 4) > len)
			return CWErrorRaise(CW_ERROR_INVALID_FORMAT, "Too many board data or invalid length");

		valPtr->boardData[i].elemtype = CWRetrieve16(msgPtr);
		ptr += 2;
		valPtr->boardData[i].length = CWRetrieve16(msgPtr);
		ptr += 2;

		if(valPtr->boardData[i].length > CW_Board_Data_Max_Len)
			return CWErrorRaise(CW_ERROR_INVALID_FORMAT, "Invalid board data length");

		CWRetrieveRawBytes(msgPtr, valPtr->boardData[i].length, valPtr->boardData[i].data);
		ptr += valPtr->boardData[i].length;

		valPtr->count++;
		i++;
	}

	if(ptr != len)
		return CWErrorRaise(CW_ERROR_INVALID_FORMAT, "Board data length mismatch");

	CWDebugLog("WTP Board Data: vendorId=%d, count=%d", valPtr->vendorId, valPtr->count);

	return CW_TRUE;
}


//4.6.41.  WTP Descriptor - Type:   39
/*
      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |   Max Radios  | Radios in use |  Num Encrypt  |Encryp Sub-Elmt|
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |     Encryption Sub-Element    |    Descriptor Sub-Element...
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+

	 Encryption Sub-Element:  3 bytes
      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |Resvd|  WBID   |  Encryption Capabilities      |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+

	 Descriptor Sub-Element:
      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |                  Descriptor Vendor Identifier                 |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |        Descriptor Type        |       Descriptor Length       |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |                       Descriptor Data...
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
CWBool CWDecodeWTPDescriptor(CWProtocolMessage *msgPtr, int len, CWWTPDescriptor *valPtr) 
{
	int ptr = 0;
	int i = 0;
	char wbid;
	u16  encCapabilities;

	if(msgPtr == NULL || valPtr == NULL )
	{
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);
	}

	valPtr->maxRadios = CWRetrieve8(msgPtr);
	valPtr->radiosInUse = CWRetrieve8(msgPtr);
	valPtr->encryptCount = CWRetrieve8(msgPtr);
	ptr += 3;

	for (i = 0; i < valPtr->encryptCount; i++) 
	{
		// Retrieve IEEE802.11 binding
		wbid = CWRetrieve8(msgPtr);
		encCapabilities  = CWRetrieve16(msgPtr);
		ptr += 3;

		if(i < CW_WTP_Descriptor_Encrypt_Count) 
		{
			valPtr->WBID[i] = wbid;
			valPtr->encryptCapabilities[i] = encCapabilities;
		}
		else 
		{
			CWErrorLog("Too many encryption sub-elements:%d, only the first %d are stored", 
						valPtr->encryptCount, CW_WTP_Descriptor_Encrypt_Count);
		}
	}
	
	i = 0;
	valPtr->descriptVendorCount = 0;
	while (ptr < len)
	{
		if(i >= 4 || (ptr + 4) > len)
			return CWErrorRaise(CW_ERROR_INVALID_FORMAT, "Too many descriptor vendor sub-elements or invalid length");

		valPtr->descriptVendor[i].vendorIdentifier = CWRetrieve32(msgPtr);
		ptr += 4;

		valPtr->descriptVendor[i].elemtype = CWRetrieve16(msgPtr);
		ptr += 2;

		valPtr->descriptVendor[i].length = CWRetrieve16(msgPtr);
		ptr += 2;

		if(valPtr->descriptVendor[i].length > CW_Board_Data_Max_Len)
			return CWErrorRaise(CW_ERROR_INVALID_FORMAT, "Invalid descriptor vendor sub-element length");

		CWRetrieveRawBytes(msgPtr, valPtr->descriptVendor[i].length, valPtr->descriptVendor[i].value);
		ptr += valPtr->descriptVendor[i].length;

		i++;
		valPtr->descriptVendorCount++;
	}

	if(ptr != len)
		return CWErrorRaise(CW_ERROR_INVALID_FORMAT, "Descriptor vendor sub-elements length mismatch");

	CWDebugLog("WTP Descriptor: maxRadios=%d, radiosInUse=%d, encryptCount=%d, descriptVendorCount=%d", 
				valPtr->maxRadios, valPtr->radiosInUse, valPtr->encryptCount, valPtr->descriptVendorCount);

	return CW_TRUE;
}




/* 
WTP Radio Info: nl80211 support 
在802.11绑定协议 (RFC 5416) 中：
6.25.  IEEE 802.11 WTP Radio Information
      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |   Radio ID    |                  Radio Type                   |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |  Radio Type   |
     +-+-+-+-+-+-+-+-+
*/
CWBool CWDecodeWTPRadioInformation(CWProtocolMessage *msgPtr, int len, struct radio_info *radio) 
{
	if(msgPtr == NULL || radio == NULL || len != 5)
	{
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);
	}

	radio->radioID = CWRetrieve8(msgPtr);

	CWRetrieve8(msgPtr);
	CWRetrieve8(msgPtr);
	CWRetrieve8(msgPtr);

	radio->radioType = CWRetrieve8(msgPtr);

	CWDebugLog("CWDecodeWTPRadioInformation, radioID: %d, radioType: %d", radio->radioID, radio->radioType);

	return CW_TRUE;
						
}

/* 
6.17.  IEEE 802.11 Supported Rates
        0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
       |    Radio ID   |               Supported Rates...
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
CWBool CWDecodeSupportedRates(CWProtocolMessage *msgPtr, int len, struct radio_info *radio) 
{
	int ptr = 0;
	char supportedRate = 0;

	if(msgPtr == NULL || radio == NULL || len < 2)
	{
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);
	}

	radio->numSupportedRate = 0;

	radio->radioID = CWRetrieve8(msgPtr);
	ptr ++;

	while (ptr < len && radio->numSupportedRate < 8) 
	{
		supportedRate = CWRetrieve8(msgPtr);
		if(radio->numSupportedRate < 8) 
		{
			radio->supportedRate[radio->numSupportedRate] = supportedRate;
		}

		ptr++;
		radio->numSupportedRate++;
	}

	CWDebugLog("CWDecodeSupportedRates, radioID: %d, numSupportedRate: %d", radio->radioID, radio->numSupportedRate);

	return CW_TRUE;
}

/* 
6.18.  IEEE 802.11 Tx Power
        0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
       |    Radio ID   |    Reserved   |        Current Tx Power       |
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
CWBool CWDecodeSupportedTxPower(CWProtocolMessage *msgPtr, int len, struct radio_info *radio) 
{
	if(msgPtr == NULL || radio == NULL || len != 4)
	{
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);
	}

	radio->radioID = CWRetrieve8(msgPtr);
	CWRetrieve8(msgPtr);
	radio->txPower = CWRetrieve16(msgPtr);

	CWDebugLog("CWDecodeSupportedTxPower, radioID: %d, txPower: %d", radio->radioID, radio->txPower);

	return CW_TRUE;
						
}

/* 
6.19.  IEEE 802.11 Tx Power Level
        0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
       |    Radio ID   |   Num Levels  |        Power Level [n]        |
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
CWBool CWDecodeSupportedTxPowerLevel(CWProtocolMessage *msgPtr, int len, struct radio_info *radio) 
{
	int ptr = 0;
	u16 txPowerLevel = 0;

	if(msgPtr == NULL || radio == NULL || len < 3)
	{
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);
	}

	radio->numTxPowerLevel = 0;

	radio->radioID = CWRetrieve8(msgPtr);
	ptr ++;

	radio->numTxPowerLevel = CWRetrieve8(msgPtr);
	ptr ++;

	while (ptr < len && radio->numTxPowerLevel < 8) 
	{
		txPowerLevel = CWRetrieve16(msgPtr);
		if(radio->numTxPowerLevel < 8) 
		{
			radio->txPowerLevel[radio->numTxPowerLevel] = txPowerLevel;
		}

		ptr += 2;
		radio->numTxPowerLevel++;
	}

	CWDebugLog("CWDecodeSupportedTxPowerLevel, radioID: %d, numTxPowerLevel: %d", radio->radioID, radio->numTxPowerLevel);

	return CW_TRUE;
						
}



/* 
4.6.1.  AC Descriptor - AC描述符 -Type: 1
      0                   1                   2                   3
      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |            Stations           |             Limit             |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |          Active WTPs          |            Max WTPs           |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |    Security   |  R-MAC Field  |   Reserved1   |  DTLS Policy  |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |                  AC Information Sub-Element...
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
CWBool CWDecodeACDescriptor(CWProtocolMessage *msgPtr, int len, CWDiscoveryResponse *valPtr) 
{
	int ptr = 0;
	int i= 0;

	if(msgPtr == NULL || valPtr == NULL)
	{
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);
	}

	valPtr->stations= CWRetrieve16(msgPtr);
	valPtr->limit	= CWRetrieve16(msgPtr);
	valPtr->activeWTPs= CWRetrieve16(msgPtr);
	valPtr->maxWTPs	= CWRetrieve16(msgPtr);
	
	valPtr->security= CWRetrieve8(msgPtr);
	valPtr->RMACField= CWRetrieve8(msgPtr);
	CWRetrieve8(msgPtr);			         //Reserved
	valPtr->DTLSPolicy= CWRetrieve8(msgPtr); // DTLS Policy

	ptr = 12;

	/*
	4 - Hardware Version：AC 硬件版本号。
	5 - Software Version：AC 软件(固件)版本号。
	*/
	valPtr->vendorInfosCount = 0;
	i = 0;
	while(ptr < len)
	{
		if(i >= CW_AC_MAX_VENDOR_INFOS || (ptr + 4) > len)
			return CWErrorRaise(CW_ERROR_INVALID_FORMAT, "Too many descriptor vendor sub-elements or invalid length");

		valPtr->vendorInfo[i].vendorIdentifier = CWRetrieve32(msgPtr);
		ptr += 4;

		valPtr->vendorInfo[i].acVendorType = CWRetrieve16(msgPtr);
		ptr += 2;

		valPtr->vendorInfo[i].length = CWRetrieve16(msgPtr);
		ptr += 2;

		if(valPtr->vendorInfo[i].length > CW_Board_Data_Max_Len)
			return CWErrorRaise(CW_ERROR_INVALID_FORMAT, "Invalid descriptor vendor sub-element length");

		CWRetrieveRawBytes(msgPtr, valPtr->vendorInfo[i].length, valPtr->vendorInfo[i].value);
		ptr += valPtr->vendorInfo[i].length;

		i++;
		valPtr->vendorInfosCount++;
	}

	if(ptr != len)
		return CWErrorRaise(CW_ERROR_INVALID_FORMAT, "AC Descriptor length mismatch");

	CWDebugLog("AC Descriptor: stations=%d, limit=%d, activeWTPs=%d, maxWTPs=%d, security=%d, RMACField=%d, DTLSPolicy=%d, vendorInfosCount=%d", 
				valPtr->stations, valPtr->limit, valPtr->activeWTPs, valPtr->maxWTPs, 
				valPtr->security, valPtr->RMACField, valPtr->DTLSPolicy, valPtr->vendorInfosCount);

	return CW_TRUE;
}

/* 
4.6.4.  AC Name -Type: 4
      0 1 2 3 4 5 6 7
     +-+-+-+-+-+-+-+-+
     |   Name ...
     +-+-+-+-+-+-+-+-+
*/
CWBool CWDecodeACName(CWProtocolMessage *msgPtr, int len, char *ACname, int nameMaxLen) 
{	
	if(msgPtr == NULL || ACname == NULL || len <= 0 || len >= nameMaxLen)
	{
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);
	}

	CWRetrieveRawBytes(msgPtr, len, ACname);
	ACname[len] = '\0'; 

	CWDebugLog("CWDecodeACName, AC Name: %s", ACname);
	return CW_TRUE;
}

/* 
4.6.9.  CAPWAP Control IPv4 Address  -Type:10
      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |                           IP Address                          |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |           WTP Count           |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
CWBool CWDecodeCWControlIPv4Addresses(CWProtocolMessage *msgPtr, int len, u32 *ip, u32 *wtpCount) 
{
	if(msgPtr == NULL || ip == NULL || wtpCount == NULL || len != 6)
	{
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);
	}

	*ip = htonl(CWRetrieve32(msgPtr));
	*wtpCount = CWRetrieve16(msgPtr);

	CWDebugLog("CWDecodeCWControlIPv4Addresses, IP: %x, WTP Count: %d", *ip, *wtpCount);
	return CW_TRUE;
}



















//=======================未整改=========================================





