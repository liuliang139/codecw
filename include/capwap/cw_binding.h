/*******************************************************************/
/* File Description: CAPWAP绑定协议                                 */
/* File Author: liuliang                                           */
/* File date: 2026.3                                               */
/********************************************************************/

#ifndef CW_BINDING_H
#define CW_BINDING_H


#define CW_BINDING_HLEN				4
#define CW_BINDING_WIRELESSID			1
#define CW_BINDING_DATALENGTH			4

#define NUM_QOS_PROFILES			4
#define UNUSED_QOS_VALUE			255

#define VOICE_QUEUE_INDEX			0
#define VIDEO_QUEUE_INDEX			1
#define BESTEFFORT_QUEUE_INDEX			2
#define BACKGROUND_QUEUE_INDEX			3

#define BINDING_MIN_ELEM_TYPE			1024
#define BINDING_MAX_ELEM_TYPE			2047

#define UNUSED_OFDM_VALUE			255

// Wireless ID viene preso dal campo WBID
//#define CW_TRANSPORT_HEADER_WIRELESS_ID_START	0
//#define CW_TRANSPORT_HEADER_WIRELESS_ID_LEN	8

//#define CW_TRANSPORT_HEADER_LENGTH_START	8
#define CW_TRANSPORT_HEADER_LENGTH_START	0
#define CW_TRANSPORT_HEADER_LENGTH_LEN		8

//#define CW_TRANSPORT_HEADER_RSSI_START		16
#define CW_TRANSPORT_HEADER_RSSI_START		8
#define CW_TRANSPORT_HEADER_RSSI_LEN		8

//#define CW_TRANSPORT_HEADER_SNR_START		24
#define CW_TRANSPORT_HEADER_SNR_START		16
#define CW_TRANSPORT_HEADER_SNR_LEN		8

// Poiche' nel draft 09 il campo del CAPWAP header Wireless Specific 
// Information e' stato privato del sottocampo Wireless ID con il
// conseguente shift a sx di 8 bit dei sottocampi successivi il sottocampo
// datarate del binding si trova a cavallo tra 2 word da 4 byte quindi
// vanno specificati due offset.
//#define CW_TRANSPORT_HEADER_DATARATE_START	0
//#define CW_TRANSPORT_HEADER_DATARATE_LEN	16

#define CW_TRANSPORT_HEADER_DATARATE_1_START	24
#define CW_TRANSPORT_HEADER_DATARATE_1_LEN	8

#define CW_TRANSPORT_HEADER_DATARATE_2_START	0
#define CW_TRANSPORT_HEADER_DATARATE_2_LEN	8

//#define CW_TRANSPORT_HEADER_PADDING_START	16
//#define CW_TRANSPORT_HEADER_PADDING_LEN		16
#define CW_TRANSPORT_HEADER_PADDING_START	8
#define CW_TRANSPORT_HEADER_PADDING_LEN		24

#define BINDING_MSG_ELEMENT_TYPE_OFDM_CONTROL	1033
#define BINDING_MSG_ELEMENT_TYPE_WTP_QOS	1045
#define BINDING_MSG_ELEMENT_TYPE_WTP_MULTIDOMAIN_CAPABILITY	1032

/****************************************************
 * 2009 Update:										*
 *				Lengths Messages Element Definition *
 *				Specified in the 802.11 binding		*
 ****************************************************/

#define BINDING_MSG_ELEMENT_TYPE_OFDM_CONTROL_LENGTH 8

/****************************************************
 * 2009 Update:										*
 *				Define Structure for OFDM contol	*
 *				Values Management					*
 ****************************************************/



typedef struct {
	char RSSI;
	char SNR;
	int dataRate;
} CWBindingTransportHead;



#endif /* CW_BINDING_H */
