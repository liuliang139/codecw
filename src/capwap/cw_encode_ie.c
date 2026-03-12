/*******************************************************************/
/* File Description: CAPWAP元素编解码                               */
/* File Author: liuliang                                           */
/* File date: 2026.3                                               */
/********************************************************************/

#include "../include/capwap/cw.h"


/* 
4.6.39.  Vendor Specific Payload -Type: 37
      0                   1                   2                   3
      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |                       Vendor Identifier                       |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |          Element ID           |    Data...
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
CWBool CWEncodeElemVendorSpecificPayload(CWProtocolMessage *msgPtr, u32 vendorID, u16 elementID, char *data, int dataLen) 
{
	if(msgPtr == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充

	CWStore32(msgPtr, vendorID); 
	CWStore16(msgPtr, elementID); 
	CWStoreRawBytes(msgPtr, data, dataLen);

	return cw_assemble_element(msgPtr, CW_IE_VENDOR_SPEC_PAYLOAD_BW);
}



//4.6.21.  Discovery Type -Type:   20
CWBool CWEncodeElemDiscoveryType(CWProtocolMessage *msgPtr) 
{
	if(msgPtr == NULL) 
        return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);
	
	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充

	CWStore8(msgPtr, gCw.wtp.discoveryType); // discovery type: 0 - Broadcast, 1 - Configured

	return cw_assemble_element(msgPtr, CW_IE_DISCOVERY_TYPE);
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
CWBool CWEncodeElemWTPBoardData(CWProtocolMessage *msgPtr) 
{
	if(msgPtr == NULL) 
        return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充

	//Vendor Identifier 
	CWStore32(msgPtr, gCw.wtp.vendorIdentifier);

	//2个子tlv
    //0 - WTP Model Number
    CWStore16(msgPtr, 0);
    CWStore16(msgPtr, 4);
    CWStore32(msgPtr, gCw.wtp.wtpModelNumber);

    //1 - WTP Serial Number
    CWStore16(msgPtr, 1);
    CWStore16(msgPtr, 4);
    CWStore32(msgPtr, gCw.wtp.wtpSerialNumber);

	return cw_assemble_element(msgPtr, CW_IE_WTP_BOARD_DATA);
}


//4.6.41.  WTP Descriptor - Type:   39
/*
      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |   Max Radios  | Radios in use |  Num Encrypt  |Encryp Sub-Elmt|
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |     Encryption Sub-Element    |    Descriptor Sub-Element...
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+

      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |Resvd|  WBID   |  Encryption Capabilities      |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+

      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |                  Descriptor Vendor Identifier                 |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |        Descriptor Type        |       Descriptor Length       |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |                       Descriptor Data...
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
CWBool CWEncodeElemWTPDescriptor(CWProtocolMessage *msgPtr) 
{

	if(msgPtr == NULL) 
        return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充
	
	CWStore8(msgPtr, gCw.wtp.maxRadios); 	// number of radios supported by the WTP
	CWStore8(msgPtr, gCw.wtp.radiosInUse);  // number of radios present in the WTP
	CWStore8(msgPtr, 1);                    // Num Encrypt
	CWStore8(msgPtr, 1);	                // IEEE802.11 binding
	CWStore16(msgPtr, gCw.wtp.encrypCapability);     // encryption capabilities for IEEE 802.11
 
    //0 - Hardware Version：WTP 硬件版本号必须存在。
    CWStore32(msgPtr, gCw.wtp.vendorIdentifier);
    CWStore16(msgPtr, 0);
    CWStore16(msgPtr, strlen(gCw.wtp.hardVer));
	CWStoreRawBytes(msgPtr, gCw.wtp.hardVer, strlen(gCw.wtp.hardVer));

    //1 - Active Software Version：WTP软件版本号必须存在。
    CWStore32(msgPtr, gCw.wtp.vendorIdentifier);
    CWStore16(msgPtr, 1);
    CWStore16(msgPtr, strlen(gCw.wtp.softVer));
    CWStoreRawBytes(msgPtr, gCw.wtp.softVer, strlen(gCw.wtp.softVer));

    //2 - Boot Version：WTP 引导加载程序版本号必须存在。
    CWStore32(msgPtr, gCw.wtp.vendorIdentifier);
    CWStore16(msgPtr, 2);
    CWStore16(msgPtr, strlen(gCw.wtp.bootVer));
    CWStoreRawBytes(msgPtr, gCw.wtp.bootVer, strlen(gCw.wtp.bootVer));
	
	return cw_assemble_element(msgPtr, CW_IE_WTP_DESCRIPTOR);
}


//4.6.43.  WTP Frame Tunnel Mode- Type: 41
/*
      0 1 2 3 4 5 6 7
     +-+-+-+-+-+-+-+-+
     |Reservd|N|E|L|R|
     +-+-+-+-+-+-+-+-+
    N：Native Frame Tunnel 模式要求WTP和AC将所有用户净荷封装为本地无线帧。
    E：802.3 Frame Tunnel Mode 要求WTP和AC将所有用户净荷封装为本地IEEE 802.3 帧。所有用户流量被隧道化给AC。
        当WTP MAC Type 设置为Split MAC 时，必须不能使用这个值。
    L：Local Bridging，WTP 不将传给AC的用户流量隧道化；所有用户流量在本地桥接。
        当WTP MAC Type 设置为Split MAC 时，必须不能使用这个值。
*/
CWBool CWEncodeElemWTPFrameTunnelMode(CWProtocolMessage *msgPtr) 
{
	if(msgPtr == NULL) 
        return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充
	
	CWStore8(msgPtr, gCw.wtp.frameTunnelMode);

	return cw_assemble_element(msgPtr, CW_IE_WTP_FRAME_TUNNEL_MODE);
}


//4.6.44.  WTP MAC Type- Type: 44
/*
0 - Local MAC：Local MAC 是默认模式，所有WTPs 必须支持。
    开启隧道化时(参阅第4-6-43 节)，封装的帧必须采用802.3 格式(参阅第4-4-2 节)。
1 - Split MAC：支持Split MAC 是可选的，允许AC 接收和处理本地无线帧。
*/
CWBool CWEncodeElemWTPMACType(CWProtocolMessage *msgPtr) 
{
	if(msgPtr == NULL) 
        return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充
	
	CWStore8(msgPtr, gCw.wtp.macType); // mode of operation of the WTP (local, split, ...)

	return cw_assemble_element(msgPtr, CW_IE_WTP_MAC_TYPE);
}


/*
 *  IEEE 802.11 Radio Information - Type: 1040, 1041, 1042
*/
// CWBool CWEncode80211RadioInfo(CWProtocolMessage *msgPtr, u8 radioID) 
// {
//     int i = 0;

//     if(msgPtr == NULL || radioID == 0 || radioID > CW_MAX_RADIO_NUM)
//         return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

//     /*  
//         Type:1040 for IEEE 802.11 Supported Rates
//         0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
//        +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
//        |    Radio ID   |               Supported Rates...
//        +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
//     */
//     CWStore16(msgPtr, 1040);
//     CWStore16(msgPtr, 1 + gCw.wtp.radios[radioID-1].numSupportedRate); // length of the value part
//     CWStore8(msgPtr, radioID); // Radio ID
//     for(i = 0; i < gCw.wtp.radios[radioID-1].numSupportedRate; i++) 
//     {
//         CWStore8(msgPtr, gCw.wtp.radios[radioID-1].supportedRate[i]);
//     }

//     /*
//         Type:   1041 for IEEE 802.11 Tx Power
//         0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
//        +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
//        |    Radio ID   |    Reserved   |        Current Tx Power       |
//        +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
//     */
//     CWStore16(msgPtr, 1041);
//     CWStore16(msgPtr, 2); // length of the value part
//     CWStore8(msgPtr, radioID); // Radio ID
//     CWStore16(msgPtr, gCw.wtp.radios[radioID-1].txPower); // WTP的发射功率，单位是dBm。100 mW 对应 20 dBm

//     /*
//         Type:   1042 for IEEE 802.11 Tx Power Level
//         0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
//        +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
//        |    Radio ID   |   Num Levels  |        Power Level [n]        |
//        +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
//     */
//     CWStore16(msgPtr, 1042);
//     CWStore16(msgPtr, 2 + 2*gCw.wtp.radios[radioID-1].numTxPowerLevel); // length of the value part
//     CWStore8(msgPtr, radioID); // Radio ID
//     CWStore8(msgPtr, gCw.wtp.radios[radioID-1].numTxPowerLevel); // Num Levels
//     for(i = 0; i < gCw.wtp.radios[radioID-1].numTxPowerLevel; i++) 
//     {
//         CWStore16(msgPtr, gCw.wtp.radios[radioID-1].txPowerLevel[i]); // WTP支持的发射功率级别，单位是毫瓦 10mW、20mW、30mW、50mW、70mW、100mW.
//     }

//     return CW_TRUE;
// }


/* 
WTP Radio Info: nl80211 support 
在802.11绑定协议 (RFC 5416) 中：
6.25.  IEEE 802.11 WTP Radio Information
*/
// CWBool CWEncode80211WTPRadioInformation(CWProtocolMessage *msgPtr, int radioID, char radioType) 
// {
//     CWProtocolMessage *buffer;

// 	if(msgPtr == NULL) 
//         return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

// 	//子消息
//     buffer = CWMappingPreSubBufByIndex(0);
// 	if(buffer == NULL) 
// 		return CWErrorRaise(CW_ERROR_OUT_OF_MEMORY, NULL);

//     CWEncode80211RadioInfo(buffer, radioID);


// 	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充
// 	CWStoreMessage(msgPtr, buffer); //将子消息放入msgPtr中

// 	return cw_assemble_element(msgPtr, CW_IE_80211_WTP_RADIO_INFO);
// }


/* 
6.25.  IEEE 802.11 WTP Radio Information -- Type:   1048
      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |   Radio ID    |                  Radio Type                   |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |  Radio Type   |
     +-+-+-+-+-+-+-+-+
*/
CWBool CWEncode80211WTPRadioInformation(CWProtocolMessage *msgPtr, u8 radioID, u8 radioType) 
{
	if(msgPtr == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);
	
	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充

	//RadioID - 1 byte
	CWStore8(msgPtr, radioID);
	
	//Radio Type Reserved - 3 byte
	CWStore8(msgPtr, 0); 
	CWStore8(msgPtr, 0);
	CWStore8(msgPtr, 0);
	//Radio Type	 
	CWStore8(msgPtr, radioType);

	return cw_assemble_element(msgPtr, CW_IE_80211_WTP_RADIO_INFO);
}

/* 
6.17.  IEEE 802.11 Supported Rates -- Type:   1040
        0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
       |    Radio ID   |               Supported Rates...
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
CWBool CWEncode80211SupportedRates(CWProtocolMessage *msgPtr, u8 radioID, char *suppRates, int lenSuppRates) 
{
	int index = 0;

	if(msgPtr == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充

	CWStore8(msgPtr, radioID); 

	for(index=0; index<lenSuppRates; index++)
		CWStore8(msgPtr, suppRates[index]);
	
	return cw_assemble_element(msgPtr, CW_IE_80211_SUPPORTED_RATES);
}

/* 
6.18.  IEEE 802.11 Tx Power -- Type:   1041
        0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
       |    Radio ID   |    Reserved   |        Current Tx Power       |
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
CWBool CWEncode80211TxPower(CWProtocolMessage *msgPtr, u8 radioID, u16 txPower) 
{
	if(msgPtr == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充

	CWStore8(msgPtr, radioID); 
	CWStore8(msgPtr, 0); // Reserved
	CWStore16(msgPtr, txPower);

	return cw_assemble_element(msgPtr, CW_IE_80211_SUPPORTED_TX_POWER);
}

/* 
6.19.  IEEE 802.11 Tx Power Level -- Type:   1042
        0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
       |    Radio ID   |   Num Levels  |        Power Level [n]        |
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
CWBool CWEncode80211SupportedTxPowerLevel(CWProtocolMessage *msgPtr, u8 radioID, u8 numLevels, u16 *powerLevels) 
{
	int index = 0;

	if(msgPtr == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充

	CWStore8(msgPtr, radioID); 
	CWStore8(msgPtr, numLevels); 

	for(index=0; index<numLevels; index++)
		CWStore16(msgPtr, powerLevels[index]);
	
	return cw_assemble_element(msgPtr, CW_IE_80211_SUPPORTED_TX_POWER_LEVEL);
}


// CWBool CWEncodeElemSupportedRates(CWProtocolMessage *msgPtr, int radioID,char * suppRates, int lenSuppRates) {

// 	if(msgPtr == NULL) return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

// 	CW_CREATE_MESSAGE(*msgPtr, 9, return CWErrorRaise(CW_ERROR_OUT_OF_MEMORY, NULL););
		
// 	CWStore8(msgPtr, radioID); 
// 	int index;
// 	for(index=0; index<lenSuppRates; index++)
// 		CWStore8(msgPtr, suppRates[index]);
	
// 	return cw_assemble_element(msgPtr, CW_IE_80211_SUPPORTED_RATES);
// }


/* 
6.9.  IEEE 802.11 Multi-Domain Capability--Type:   1032
=================仅AC发送======================
         0                   1                   2                   3
         0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
       |    Radio ID   |    Reserved   |        First Channel #        |
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
       |       Number of Channels      |       Max Tx Power Level      |
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
CWBool CWEncode80211MultiDomainCapability(CWProtocolMessage *msgPtr, u8 radioID, 
										  u16 firstChannel, u16 numChannels, u16 maxTxPower) 
{
	if(msgPtr == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充
	
	CWStore8(msgPtr, radioID); 
	CWStore8(msgPtr, 0); 
	
	CWStore16(msgPtr, firstChannel);
	CWStore16(msgPtr, numChannels); 
	CWStore16(msgPtr, maxTxPower); 

	return cw_assemble_element(msgPtr, CW_IE_80211_MULTI_DOMAIN_CAPABILITY);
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
CWBool CWEncodeElemACDescriptor(CWProtocolMessage *msgPtr, int stations, int APs) 
{
	if(msgPtr == NULL) 
        return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充

	CWStore16(msgPtr, stations); 
	CWStore16(msgPtr, gCw.ac.maxStations); // Maximum number of mobile stations supported	
	CWStore16(msgPtr, APs); 	
	CWStore16(msgPtr, gCw.ac.maxAPs); 		// Maximum number of WTPs supported	
	CWStore8(msgPtr, gCw.ac.security); 		// Security capabilities of the AC
	CWStore8(msgPtr, gCw.ac.rMACField); 	// R-MAC field capabilities of the AC
	CWStore8(msgPtr, 0);
	CWStore8(msgPtr, gCw.ac.DTLSPolicy); 	// DTLS Policy
	
	/*
	4 - Hardware Version：AC 硬件版本号。
	5 - Software Version：AC 软件(固件)版本号。
	*/
	CWStore32(msgPtr, gCw.ac.vendorIdentifier);
	CWStore16(msgPtr, 4);
	CWStore16(msgPtr, strlen(gCw.ac.hardVer));
	CWStoreRawBytes(msgPtr, gCw.ac.hardVer, strlen(gCw.ac.hardVer));
	
	CWStore32(msgPtr, gCw.ac.vendorIdentifier);
	CWStore16(msgPtr, 5);
	CWStore16(msgPtr, strlen(gCw.ac.softVer));
	CWStoreRawBytes(msgPtr, gCw.ac.softVer, strlen(gCw.ac.softVer));

	return cw_assemble_element(msgPtr, CW_IE_AC_DESCRIPTOR);
}



/* 
4.6.4.  AC Name -Type: 4
      0 1 2 3 4 5 6 7
     +-+-+-+-+-+-+-+-+
     |   Name ...
     +-+-+-+-+-+-+-+-+
*/
CWBool CWEncodeElemACName(CWProtocolMessage *msgPtr, char *acName) 
{
	if(msgPtr == NULL) 
        return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充
	
	CWStoreStr(msgPtr, acName); // AC Name
	
	return cw_assemble_element(msgPtr, CW_IE_AC_NAME);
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
CWBool CWEncodeElemAcControlIPv4(CWProtocolMessage *msgPtr, u32 ipAddr, int wtpCount) 
{
	if(msgPtr == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充

	CWStore32(msgPtr, ipAddr);
	CWStore16(msgPtr, wtpCount);

	return cw_assemble_element(msgPtr, CW_IE_CW_CONTROL_IPV4_ADDR);
}



/* 
4.6.30.  Location Data  -Type: 28
      0 1 2 3 4 5 6 7
     +-+-+-+-+-+-+-+-+-
     | Location ...
     +-+-+-+-+-+-+-+-+-
*/
CWBool CWEncodeElemLocationData(CWProtocolMessage *msgPtr, char *WTPLocation) 
{
	if(msgPtr == NULL || WTPLocation == NULL) 
        return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充
	
	CWStoreStr(msgPtr, WTPLocation); // Location
	
	return cw_assemble_element(msgPtr, CW_IE_LOCATION_DATA);
}


/* 
4.6.11.  CAPWAP Local IPv4 Address - Type: 30
      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |                           IP Address                          |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
CWBool CWEncodeElemLocalIPv4Address(CWProtocolMessage *msgPtr, u32 ipAddr) 
{
	if(msgPtr == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充

	CWStore32(msgPtr, ipAddr);

	return cw_assemble_element(msgPtr, CW_IE_LOCAL_IPV4_ADDR);
}



/* 
4.6.45.  WTP Name-Type: 45
      0 1 2 3 4 5 6 7
     +-+-+-+-+-+-+-+-+-
     |  WTP Name ...
     +-+-+-+-+-+-+-+-+-
*/
CWBool CWEncodeElemWTPName(CWProtocolMessage *msgPtr, char *WTPName) 
{
	if(msgPtr == NULL || WTPName == NULL) 
        return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充
	
	CWStoreStr(msgPtr, WTPName); 
	
	return cw_assemble_element(msgPtr, CW_IE_WTP_NAME);
}

/* 
4.6.37.  Session ID - Type: 35
      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |                           Session ID                          |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |                           Session ID                          |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |                           Session ID                          |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |                           Session ID                          |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
CWBool CWEncodeElemSessionID(CWProtocolMessage *msgPtr, char * sessionID) 
{
	if(msgPtr == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);
	
	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充
	
	CWStoreRawBytes(msgPtr, sessionID, 16);
				
	return cw_assemble_element(msgPtr, CW_IE_SESSION_ID);
}


/* 
4.6.25.  ECN Support -Type: 53
      0 1 2 3 4 5 6 7
     +-+-+-+-+-+-+-+-+
     |  ECN Support  |
     +-+-+-+-+-+-+-+-+
*/
CWBool CWEncodeElemECNSupport(CWProtocolMessage *msgPtr, char ECN) 
{
	if(msgPtr == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);
	
	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充
	
	CWStore8(msgPtr, ECN);
				
	return cw_assemble_element(msgPtr, CW_IE_ECN_SUPPORT);
}


/* 
4.6.35.  Result Code -Type: 33
      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |                         Result Code                           |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
CWBool CWEncodeElemResultCode(CWProtocolMessage *msgPtr, CWProtocolResultCode code) 
{
	if(msgPtr == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充

	CWStore32(msgPtr, code);
				
	return cw_assemble_element(msgPtr, CW_IE_RESULT_CODE);
}



/* 
4.6.33.  Radio Administrative State -Type:   31
         0                   1
      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |   Radio ID    |  Admin State  |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
CWBool CWEncodeElemRadioAdminState(CWProtocolMessage *msgPtr, u8 radioID, u8 radioState) 
{
	if(msgPtr == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);
	
	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充

	CWStore8(msgPtr, radioID); // Radio ID
	CWStore8(msgPtr, radioState); // Radio State

	return cw_assemble_element(msgPtr, CW_IE_RADIO_ADMIN_STATE);
}


/* 
4.6.34.  Radio Operational State  -Type:   32
      0                   1                   2
      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |   Radio ID    |     State     |     Cause     |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
CWBool CWEncodeElemRadioOperationalState(CWProtocolMessage *msgPtr, u8 radioID, u8 state, u8 cause) 
{
	if(msgPtr == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);
	
	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充

	CWStore8(msgPtr, radioID); // Radio ID
	CWStore8(msgPtr, state); // Radio State
	CWStore8(msgPtr, cause); // Radio cause

	return cw_assemble_element(msgPtr, CW_IE_RADIO_OPERAT_STATE);
}




/* 
4.6.38.  Statistics Timer -  Type: 36
      0                   1
      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |        Statistics Timer       |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
CWBool CWEncodeElemStatisticsTimer(CWProtocolMessage *msgPtr, u16 statisticsTimer)
{	
	if(msgPtr == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);
	
	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充

	CWStore16(msgPtr, statisticsTimer); 
	
	return cw_assemble_element(msgPtr, CW_IE_STATISTICS_TIMER);	
}

/* 
4.6.47.  WTP Reboot Statistics-Type: 48
      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |         Reboot Count          |      AC Initiated Count       |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |      Link Failure Count       |       SW Failure Count        |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |       HW Failure Count        |      Other Failure Count      |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |     Unknown Failure Count     |Last Failure Type|
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
CWBool CWEncodeElemWTPRebootStatistics(CWProtocolMessage *msgPtr, WTPRebootStatisticsInfo *info)
{
	if(msgPtr == NULL || info == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);
	
	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充
	
	CWStore16(msgPtr, info->rebootCount);
	CWStore16(msgPtr, info->ACInitiatedCount);
	CWStore16(msgPtr, info->linkFailurerCount);
	CWStore16(msgPtr, info->SWFailureCount);
	CWStore16(msgPtr, info->HWFailuireCount);
	CWStore16(msgPtr, info->otherFailureCount);
	CWStore16(msgPtr, info->unknownFailureCount);
	CWStore8(msgPtr, info->lastFailureType);

	return cw_assemble_element(msgPtr, CW_IE_WTP_REBOOT_STATISTICS);
}


/* 
4.6.5.  AC Name with Priority -Type: 5
      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |   Priority  |   AC Name...
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
CWBool CWEncodeElemACNameWithIndex(CWProtocolMessage *msgPtr, u8 priority, char * acName) 
{
	if(msgPtr == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充
	
	CWStore8(msgPtr, priority);  // Priority
	CWStoreStr(msgPtr, acName);  // AC Name
	
	return cw_assemble_element(msgPtr, CW_IE_AC_NAME_WITH_PRIORITY);
}

/* 
4.6.2.  AC IPv4 List -Type: 2    AC候选列表
        0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
       |                       AC IP Address[]                         |
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
CWBool CWEncodeElemACIPv4List(CWProtocolMessage *msgPtr, int count, u32 *list)
{
	if(msgPtr == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充

	for(int i=0; i<count; i++) 
	{
		CWStore32(msgPtr, list[i]);
	}

	return cw_assemble_element(msgPtr, CW_IE_AC_IPV4_LIST);
}

/* 
4.6.6.  AC Timestamp  -Type: 6
      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |                           Timestamp                           |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
CWBool CWEncodeElemACTimestamp(CWProtocolMessage *msgPtr, u32 timestamp) 
{
	if(msgPtr == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充

	CWStore32(msgPtr, timestamp);
	
	return cw_assemble_element(msgPtr, CW_IE_TIMESTAMP);
}


/* 
4.6.13.  CAPWAP Timers  -Type: 12 
      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |   Discovery   | Echo Request  |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
CWBool CWEncodeElemCWTimer (CWProtocolMessage *msgPtr, u8 discoveryTimer, u8 echoTimer) 
{
	if(msgPtr == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充

	CWStore8(msgPtr, discoveryTimer);
	CWStore8(msgPtr, echoTimer);
	
	return cw_assemble_element(msgPtr, CW_IE_CW_TIMERS);
}



/* 
4.6.18.  Decryption Error Report Period -Type: 16
用于通知WTP，它应当多长时间发送一次解密错误报告消息
      0                   1                   2
      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |   Radio ID    |        Report Interval        |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
CWBool CWEncodeElemDecryptErrorReportPeriod (CWProtocolMessage *msgPtr, u8 radioID, u16 reportInterval)
{
	if(msgPtr == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充

	CWStore8(msgPtr, radioID);
	CWStore16(msgPtr, reportInterval);
	
	return cw_assemble_element(msgPtr, CW_IE_CW_DECRYPT_ER_REPORT_PERIOD);
}

/* 
4.6.24.  Idle Timeout -Type: 23
如果无线客户端（如手机、笔记本）在连续 Timeout 秒内没有发送或接收任何数据，
AP应该将该客户端断开连接（视为超时）。
      0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     |                            Timeout                            |
     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
*/
CWBool CWEncodeElemIdleTimeout (CWProtocolMessage *msgPtr, u32 idleTimeout)
{
	if(msgPtr == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充

	CWStore32(msgPtr, idleTimeout);
	
	return cw_assemble_element(msgPtr, CW_IE_IDLE_TIMEOUT);
}

/* 
4.6.42.  WTP Fallback - Type: 40
开启时，如果WTP 检测到它的主AC 可用，并且WTP 没有连接到主AC，WTP 应当自动断开它目前连接的AC 并重新连接到它的主AC。
      0 1 2 3 4 5 6 7
     +-+-+-+-+-+-+-+-+
     |     Mode      |
     +-+-+-+-+-+-+-+-+
*/
CWBool CWEncodeElemWTPFallback (CWProtocolMessage *msgPtr, char WTPFallback)
{
	if(msgPtr == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	msgPtr->offset = CW_TL_BYTES; //预留TL字段位置，后续填充

	CWStore8(msgPtr, WTPFallback);
	
	return cw_assemble_element(msgPtr, CW_IE_WTP_FALLBACK);
}






//=============================================================================


// Assembles the Transport Header
CWBool CWEncodeTransportHeader(CWProtocolMessage *transportHdrPtr, CWTransportHead *valuesPtr) 
{
	unsigned int val = 0;

	int headLEN = 2; // Base HLEN for Transport Header without optional fields

	if(transportHdrPtr == NULL || valuesPtr == NULL) 
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	/*
	    0                   1                   2                   3
        0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
       +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
       |Version| Type  |  HLEN   |   RID   | WBID    |T|F|L|W|M|K|Flags|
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
	
	//Version
	CWSetField32(val, 
		     CW_TRANSPORT_HEADER_VERSION_START,
		     CW_TRANSPORT_HEADER_VERSION_LEN,
		     CW_PROTOCOL_VERSION);

	//Type
	CWSetField32(val,
		     CW_TRANSPORT_HEADER_TYPE_START,
		     CW_TRANSPORT_HEADER_TYPE_LEN,
		     valuesPtr->payloadType);
	
	//HLEN
	if(valuesPtr->hasWireless)
		headLEN += 2; //如果存在绑定信息，HLEN增加2
	if(valuesPtr->hasRadioMAC)
		headLEN += 2; //如果存在Radio MAC地址，HLEN增加2
	
	CWSetField32(val,
				CW_TRANSPORT_HEADER_HLEN_START,
				CW_TRANSPORT_HEADER_HLEN_LEN,
				headLEN);

	//RID
	CWSetField32(val,
		     CW_TRANSPORT_HEADER_RID_START,
		     CW_TRANSPORT_HEADER_RID_LEN,
		     0); // 填0  - **WTP Radio Information message element(s)** ← 射频信息在这里！
	
	//WBID
	CWSetField32(val,
		     CW_TRANSPORT_HEADER_WBID_START,
		     CW_TRANSPORT_HEADER_WBID_LEN,
		     1); // Wireless Binding ID        1- IEEE 802.11
	
	//T:  净荷中传送的帧的格式
	CWSetField32(val,
		CW_TRANSPORT_HEADER_T_START,
		CW_TRANSPORT_HEADER_T_LEN,
		valuesPtr->frameType); // frame type: 0 - 802.3, 1 - 802.11

	//F:  Fragment分段
	CWSetField32(val,
		     CW_TRANSPORT_HEADER_F_START,
		     CW_TRANSPORT_HEADER_F_LEN,
		     valuesPtr->isFragment); // is fragment

	//L:  Last 最后一个分段
	CWSetField32(val,
		     CW_TRANSPORT_HEADER_L_START,
		     CW_TRANSPORT_HEADER_L_LEN,
		     valuesPtr->isLast); // last fragment
	
	//W:  Wireless  如果存在无线特定信息，则设置为1，否则为0
	CWSetField32(val,
				CW_TRANSPORT_HEADER_W_START,
				CW_TRANSPORT_HEADER_W_LEN,
				valuesPtr->hasWireless);

	//M:  Radio MAC Address  如果存在Radio MAC Address，则设置为1，否则为0
	CWSetField32(val,
				CW_TRANSPORT_HEADER_M_START,
				CW_TRANSPORT_HEADER_M_LEN,
				valuesPtr->hasRadioMAC);

	//K:  Keep-Alive  如果消息是Keep-Alive消息，则设置为1，否则为0
	CWSetField32(val,
		     CW_TRANSPORT_HEADER_K_START,
		     CW_TRANSPORT_HEADER_K_LEN,
		     valuesPtr->isKeepAlive);

	//Flags
	CWSetField32(val,
		     CW_TRANSPORT_HEADER_FLAGS_START,
		     CW_TRANSPORT_HEADER_FLAGS_LEN,
		     0);

	CWStore32(transportHdrPtr, val);
	// end of first 32 bits
	
	val = 0;

	//Fragment ID：分片标识符
	CWSetField32(val,
		     CW_TRANSPORT_HEADER_FRAGMENT_ID_START,
		     CW_TRANSPORT_HEADER_FRAGMENT_ID_LEN,
		     valuesPtr->fragmentID); // fragment ID
	
	//Fragment Offset:偏移的字节数
	CWSetField32(val,
		     CW_TRANSPORT_HEADER_FRAGMENT_OFFSET_START,
		     CW_TRANSPORT_HEADER_FRAGMENT_OFFSET_LEN,
		     valuesPtr->fragmentOffset); // fragment offset

	//Rsvd
	CWSetField32(val,
		     CW_TRANSPORT_HEADER_RESERVED_START,
		     CW_TRANSPORT_HEADER_RESERVED_LEN,
		     0);

	CWStore32(transportHdrPtr, val);
	// end of second 32 bits


	//(optional) Radio MAC Address 
	if(valuesPtr->hasRadioMAC)
    {
		CWStore8(transportHdrPtr,6);
		CWStoreRawBytes(transportHdrPtr,valuesPtr->macAddress,6);
		//为了填充对齐（Padding），确保整个CAPWAP头部长度是4字节的整数倍。
		CWStore8(transportHdrPtr,0);
	}

	//(optional) Wireless Specific Information  8字节
	if(valuesPtr->hasWireless)
    {
        if (!CWEncodeTransportHeaderBinding(transportHdrPtr, &valuesPtr->wireInfo))
            return CW_FALSE;
	}

	return CW_TRUE;
}

// Assembles the Control Header
CWBool CWEncodeControlHeader(CWProtocolMessage *controlHdrPtr, u32 messageType, u8 seqNum, u16 msgElemsLen) 
{
	if(controlHdrPtr == NULL) 
        return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);
	
	CWStore32(controlHdrPtr, messageType);
	CWStore8(controlHdrPtr, seqNum);
	CWStore16(controlHdrPtr, (CW_CONTROL_HEADER_OFFSET_FOR_MSG_ELEMS+msgElemsLen));
	CWStore8(controlHdrPtr, 0); // flags
	
	return CW_TRUE;
}


/*
* 组装一个元素
* input : buffer len 
* return: 0 success, -1 failure
* Assemble a Message Element creating the appropriate header and storing the message.
*/
CWBool cw_assemble_element(CWProtocolMessage *msgPtr, unsigned int type) 
{
	if(msgPtr == NULL) 
        return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

    CWProtocolFillTag(msgPtr, type);                         //tag
    CWProtocolFillLen(msgPtr, msgPtr->offset - CW_TL_BYTES); //len :  size of the v

	msgPtr->data_msgType = type;

	return CW_TRUE;
}


//获取分片个数
int CWGetFragmentCount(CWProtocolMessage *pmsg) 
{
	int count = 0;
	int PMTU = CW_MAX_MSG_LEN - CW_MAX_DTLS_HEADER_SIZE - CW_MAX_CAPWAP_HEADER_SIZE;

	if(pmsg == NULL || PMTU <= (CW_MAX_DTLS_HEADER_SIZE + CW_MAX_CAPWAP_HEADER_SIZE)) 
		return 0;

	// Discovery messages never fragmented
	if(pmsg->data_msgType == CW_MSG_DISCOVERY_REQUEST || pmsg->data_msgType == CW_MSG_DISCOVERY_RESPONSE) 
		return 1;
		
	if(pmsg->offset <= PMTU) 
		return 1;

	PMTU = (PMTU/8)*8; // CAPWAP fragments are made of groups of 8 bytes
	count = pmsg->offset / PMTU;
	if((pmsg->offset % PMTU) != 0) 
		count++;

	CWDebugLog("Fragments #: %d", count);

	return count;
}


/*
* 组装一个消息
*/
CWBool cw_assemble_message(CWEncodeBuffer *buffer, int seqNum, int msgType,
						   CWProtocolMessage *pmsg, CWProtocolMessage *ptransportHdr,
						   CWProtocolMessage *pcontrolHdr, WirelessInfo *wInfo,
						   CWProtocolMessage msgElems[], const int msgElemNum, 
						   CWProtocolMessage msgElemsBinding[], const int msgElemBindingNum, 
						   int is_crypted, char *mac) 
{
	int i;
	int msgElemsLen = 0;
	CWTransportHead tmp_transport_head;
	
	if(buffer == NULL || (msgElems == NULL && msgElemNum > 0) || 
	  (msgElemsBinding == NULL && msgElemBindingNum > 0))
		return CWErrorRaise(CW_ERROR_WRONG_ARG, NULL);

	buffer->data_msgType = msgType;
	pmsg->data_msgType = msgType;

	//Calculate the whole size of the Msg Elements	
	for(i = 0; i < msgElemNum; i++) 
        msgElemsLen += msgElems[i].offset;

	for(i = 0; i < msgElemBindingNum; i++) 
        msgElemsLen += msgElemsBinding[i].offset;

	//组装控制头
	if(!(CWEncodeControlHeader(pcontrolHdr, msgType, seqNum, msgElemsLen))) 
    {
		return CW_FALSE;
	}
	
    //将控制头和消息元素拼装成msg
	CWStoreMessage(pmsg, pcontrolHdr);
	for(i = 0; i < msgElemNum; i++) 
    { 
		CWStoreMessage(pmsg, &msgElems[i]);
	}

	for(i = 0; i < msgElemBindingNum; i++) 
    { 
		CWStoreMessage(pmsg, &msgElemsBinding[i]);
	}
	
	// handle fragmentation
	buffer->fragmentCount = CWGetFragmentCount(pmsg);
	if(buffer->fragmentCount <= 0)
	{
        return CWErrorRaise(CW_ERROR_WRONG_ARG, "Message size is invalid for fragmentation");
	}


	//单个分片
	if(buffer->fragmentCount == 1) 
    {
		memset(&tmp_transport_head, 0, sizeof(CWTransportHead));
		tmp_transport_head.payloadType = is_crypted;
		tmp_transport_head.frameType = 0;

		if(mac != NULL)
		{
			memcpy(tmp_transport_head.macAddress, mac, 6);
			tmp_transport_head.hasRadioMAC = 1;
		}

		if(wInfo != NULL && wInfo->SNR != 0) 
		{
			memcpy(&tmp_transport_head.wireInfo, wInfo, sizeof(WirelessInfo));
			tmp_transport_head.hasWireless = 1;
		}

		//组装传输头 Assemble Transport Header
		if (!(CWEncodeTransportHeader(ptransportHdr, &tmp_transport_head))) 
        {
			return CW_FALSE;
		}
	
		// assemble the message putting all the data consecutively
		CWDataCopy(&buffer->data[0], ptransportHdr);
		CWDataCopy(&buffer->data[0], pmsg);

		CWDebugLog("Message assembled in 1 fragment, msg size: %d bytes", pmsg->offset);
	} 
    else //多个分片
    {
		int fragID = CWGetFragmentID();
		int totalSize = pmsg->offset;
		int PMTU = CW_MAX_MSG_LEN - CW_MAX_DTLS_HEADER_SIZE - CW_MAX_CAPWAP_HEADER_SIZE;

		pmsg->offset = 0;
	
		for(i = 0; i < buffer->fragmentCount; i++) 
		{ 
			// for each fragment to assemble
			int fragSize;
			
			tmp_transport_head.isFragment = 1;
			tmp_transport_head.fragmentOffset = pmsg->offset / 8;
			tmp_transport_head.fragmentID = fragID;
			tmp_transport_head.payloadType = is_crypted;

			if(i < (buffer->fragmentCount - 1)) 
			{ 
				// not last fragment
				fragSize = PMTU;
				tmp_transport_head.isLast = 0;
			} 
			else 
			{ 
				// last fragment
				fragSize = totalSize - ((buffer->fragmentCount-1) * PMTU);
				tmp_transport_head.isLast = 1;
			}

			CWDebugLog("Fragment #:%d, offset:%d, bytes stored:%d/%d", i, tmp_transport_head.fragmentOffset, fragSize, totalSize);
			
			// Assemble Transport Header for this fragment
			if(!(CWEncodeTransportHeader(ptransportHdr, &tmp_transport_head))) 
			{
				return CW_FALSE;
			}

			CWDataCopy(&buffer->data[i], ptransportHdr);
			CWDataCopy(&buffer->data[i], pmsg);

			pmsg->offset += fragSize;
		}
	}
	
	return CW_TRUE;
}

