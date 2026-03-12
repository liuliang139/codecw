/*******************************************************************/
/* File Description: CAPWAP协议                                    */
/* File Author: liuliang                                           */
/* File date: 2026.3                                               */
/********************************************************************/

#ifndef CW_PROTOCOL_H
#define CW_PROTOCOL_H

#include "cw_struct.h"

void CWDataCopy(struct CWData_t *data, CWProtocolMessage *msgToStorePtr) ;

void CWProtocolFillTag(CWProtocolMessage *msgPtr, unsigned short tag);
void CWProtocolFillLen(CWProtocolMessage *msgPtr, unsigned short len);
void CWStore8(CWProtocolMessage *msgPtr, unsigned char val);
void CWStore16(CWProtocolMessage *msgPtr, unsigned short val);
void CWStore32(CWProtocolMessage *msgPtr, unsigned int val);
void CWStoreStr(CWProtocolMessage *msgPtr, char *str);
void CWStoreMessage(CWProtocolMessage *msgPtr, CWProtocolMessage *msgToStorePtr);
void CWStoreRawBytes(CWProtocolMessage *msgPtr, char *bytes, int len);

unsigned char CWRetrieve8(CWProtocolMessage *msgPtr);
unsigned short CWRetrieve16(CWProtocolMessage *msgPtr);
unsigned int CWRetrieve32(CWProtocolMessage *msgPtr);
CWBool CWRetrieveRawBytes(CWProtocolMessage *msgPtr, int len, char *buf) ;

CWBool CWEncodeTransportHeader(CWProtocolMessage *transportHdrPtr, CWTransportHead *valuesPtr);
CWBool CWEncodeControlHeader(CWProtocolMessage *controlHdrPtr, u32 messageType, u8 seqNum, u16 msgElemsLen);


CWBool CWDecodeTransportHeader(CWProtocolMessage *msgPtr, CWTransportHead *valuesPtr, CWBool *dataFlag);
CWBool CWDecodeControlHeader(CWProtocolMessage *msgPtr, CWControlHead *valPtr);



//----------------------Assemble-----------------------------------/
CWBool cw_assemble_message(CWEncodeBuffer *buffer, int seqNum, int msgType,
						   CWProtocolMessage *pmsg, CWProtocolMessage *ptransportHdr,
						   CWProtocolMessage *pcontrolHdr, WirelessInfo *wInfo,
						   CWProtocolMessage msgElems[], const int msgElemNum, 
						   CWProtocolMessage msgElemsBinding[], const int msgElemBindingNum, 
						   int is_crypted, char *mac);

CWBool cw_assemble_element(CWProtocolMessage *msgPtr, unsigned int type);
CWBool CWEncodeElemSessionID(CWProtocolMessage *msgPtr, char * sessionID);		//32

CWBool CWEncodeElemACDescriptor(CWProtocolMessage *msgPtr, int stations, int APs) ;				// 4
CWBool CWEncodeElemACName(CWProtocolMessage *msgPtr, char *acName) ;				// 4
CWBool CWEncodeElemAcControlIPv4(CWProtocolMessage *msgPtr, u32 ipAddr, int wtpCount) ;	// 10

CWBool CWEncodeElemDiscoveryType(CWProtocolMessage *msgPtr);			//20


CWBool CWEncodeElemWTPBoardData(CWProtocolMessage *msgPtr);			//35
CWBool CWEncodeElemWTPDescriptor(CWProtocolMessage *msgPtr);			//36
CWBool CWEncodeElemWTPFrameTunnelMode(CWProtocolMessage *msgPtr);			//38
CWBool CWEncodeElemWTPMACType(CWProtocolMessage *msgPtr);				//40

CWBool CWEncode80211WTPRadioInformation(CWProtocolMessage *msgPtr, u8 radioID, u8 radioType) ; //1048
CWBool CWEncode80211SupportedRates(CWProtocolMessage *msgPtr, u8 radioID, char *suppRates, int lenSuppRates);				//1040
CWBool CWEncode80211TxPower(CWProtocolMessage *msgPtr, u8 radioID, u16 txPower) ;				//1041
CWBool CWEncode80211SupportedTxPowerLevel(CWProtocolMessage *msgPtr, u8 radioID, u8 numLevels, u16 *powerLevels) ;	//1042
CWBool CWEncode80211MultiDomainCapability(CWProtocolMessage *msgPtr, u8 radioID, 
										  u16 firstChannel, u16 numChannels, u16 maxTxPower) ;	//1032



CWBool CWEncodeElemLocationData(CWProtocolMessage *msgPtr, char *WTPLocation) ; 
CWBool CWEncodeElemLocalIPv4Address(CWProtocolMessage *msgPtr, u32 ipAddr) ;
CWBool CWEncodeElemWTPName(CWProtocolMessage *msgPtr, char *WTPName) ;
CWBool CWEncodeElemECNSupport(CWProtocolMessage *msgPtr, char ECN) ;

CWBool CWEncodeElemResultCode(CWProtocolMessage *msgPtr, CWProtocolResultCode code) ;
CWBool CWEncodeElemRadioAdminState(CWProtocolMessage *msgPtr, u8 radioID, u8  radioState);
CWBool CWEncodeElemWTPRebootStatistics(CWProtocolMessage *msgPtr, WTPRebootStatisticsInfo *info);
CWBool CWEncodeElemStatisticsTimer(CWProtocolMessage *msgPtr, u16 statisticsTimer);
CWBool CWEncodeElemACNameWithIndex(CWProtocolMessage *msgPtr, u8 priority, char * acName) ;


CWBool CWEncodeElemACIPv4List(CWProtocolMessage *msgPtr, int count, u32 *list) ;
CWBool CWEncodeElemIdleTimeout (CWProtocolMessage *msgPtr, u32 idleTimeout) ;
CWBool CWEncodeElemDecryptErrorReportPeriod (CWProtocolMessage *msgPtr, u8 radioID, u16 reportInterval) ;
CWBool CWEncodeElemCWTimer (CWProtocolMessage *msgPtr, u8 discoveryTimer, u8 echoTimer) ;
CWBool CWEncodeElemWTPFallback (CWProtocolMessage *msgPtr, char WTPFallback) ;
CWBool CWEncodeElemVendorSpecificPayload(CWProtocolMessage *msgPtr, u32 vendorID, u16 elementID, char *data, int dataLen) ;
CWBool CWEncodeElemACTimestamp(CWProtocolMessage *msgPtr, u32 timestamp) ;

CWBool CWEncodeElemRadioOperationalState(CWProtocolMessage *msgPtr, u8 radioID, u8 state, u8 cause) ;



//----------------------Parse-----------------------------------/

CWBool CWDecodeACDescriptor(CWProtocolMessage *msgPtr, int len, CWDiscoveryResponse *valPtr);	
CWBool CWDecodeACName(CWProtocolMessage *msgPtr, int len, char *ACname, int nameMaxLen);

CWBool CWDecodeDiscoveryType(CWProtocolMessage *msgPtr, int len, CWDiscoveryRequest *valPtr);			//20
CWBool CWDecodeWTPBoardData(CWProtocolMessage *msgPtr, int len, CWWTPBoardData *valPtr);				//35 
CWBool CWDecodeWTPDescriptor(CWProtocolMessage *msgPtr, int len, CWWTPDescriptor *valPtr);				//37 
CWBool CWDecodeWTPFrameTunnelMode(CWProtocolMessage *msgPtr, int len, CWframeTunnelMode *valPtr);			//38

CWBool CWDecodeWTPMACType(CWProtocolMessage *msgPtr, int len, CWMACType *valPtr);				//40
CWBool CWDecodeWTPRadioInformation(CWProtocolMessage *msgPtr, int len, struct wtpRadioInfo *radio);	//1048
CWBool CWDecodeSupportedRates(CWProtocolMessage *msgPtr, int len, struct wtpRadioInfo *radio) ;				//1040

CWBool CWDecodeCWControlIPv4Addresses(CWProtocolMessage *msgPtr, int len, u32 *ip, u32 *wtpCount) ;	//10

#endif /* CW_PROTOCOL_H */
