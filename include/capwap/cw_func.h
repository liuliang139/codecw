/*******************************************************************/
/* File Description: CAPWAP函数                                    */
/* File Author: liuliang                                           */
/* File date: 2026.3                                               */
/********************************************************************/

#ifndef CW_FUNC_H
#define CW_FUNC_H

#include "cw_protocol.h"


CWBool _CWErrorRaise(CWErrorCode code, const char *msg, const char *fileName, int line);

unsigned int CWGetSeqNum();
int CWGetFragmentID();

int CWMappingPreBuf(CWProtocolMessage *transportHdr, 
	                CWProtocolMessage *controlHdr, 
					CWProtocolMessage *msg,
	                CWProtocolMessage msgElems[], int count);
void CWDeMapingPreBuf(int index);

CWBool CWEncodeTransportHeaderBinding(CWProtocolMessage *transportHdrPtr, WirelessInfo *valuesPtr);
CWBool CWDecodeTransportHeaderBinding(CWProtocolMessage *msgPtr, WirelessInfo *valuesPtr);

CWBool CWDecodeTransportHeaderMACAddress(CWProtocolMessage *msgPtr, char *mac_ptr);





int CWEncodeDiscoveryRequest(CWEncodeBuffer *buffer, WirelessInfo *wInfo);
CWBool CWDecodeDiscoveryRequestMessage(char *msg, int len, CWDiscoveryRequest *discoverReq);

int CWEncodeDiscoveryResponse(CWEncodeBuffer *buffer, CWDiscoveryResponseArg *arg);
CWBool CWDecodeDiscoveryResponseMessage(char *msg, int len, CWDiscoveryResponse *discoverResp);


int CWEncodeJoinRequest(CWEncodeBuffer *buffer, CWJoinRequestArg *arg);



int CWEncodeJoinResponse(CWEncodeBuffer *buffer, CWJoinResponseArg *arg);



int CWEncodeConfigStatusRequest(CWEncodeBuffer *buffer, CWConfigureStatusRequestArg *arg);



int CWEncodeConfigStatusResponse(CWEncodeBuffer *buffer, CWConfigureStatusResponseArg *arg);



int CWEncodeConfigUpdateRequest(CWEncodeBuffer *buffer, CWConfigUpdateRequestArg *arg);



int CWEncodeConfigUpdateResponse(CWEncodeBuffer *buffer, CWProtocolResultCode code);



int CWEncodeChangeStateEventRequest(CWEncodeBuffer *buffer, CWChangeStateEventRequestArg *arg);


int CWEncodeChangeStateEventResponse(CWEncodeBuffer *buffer, CWProtocolResultCode code);



int CWEncodeEchoRequest(CWEncodeBuffer *buffer);



int CWEncodeEchoResponse(CWEncodeBuffer *buffer);


int CWEncodeKeep_alive(CWEncodeBuffer *buffer, char * sessionID);



#endif /* CW_FUNC_H */
