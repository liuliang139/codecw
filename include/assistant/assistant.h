/*
#include "../include/assistant/assistant.h"
 */

#ifndef ASSISTANT_H
#define ASSISTANT_H

#include <pthread.h>
#include <time.h>
#include "assistant/dType.h"

typedef enum
{
    STATE_PRINT=0x1,
    MAIN_PRINT=0x02,
    NET_PRINT=0x04,
    ERR_PRINT=0x08,
    OP_PRINT=0x10,
    SI_PRINT=0x20,
    DEBUG_PRINT=0x40,
    WARN_PRINT=0x80,
} PRINT_E;

//系统时间的宏
typedef struct
{
    U16 year;
    //U8	month;
    U8	day;
    U8	hour;
    U8	minute;
    U8	second;
    U8  u20ms;//20ms
    //U8	second_s; //
} SysTime_T;


//////////////////////////////////////////////
int errPrint(char *pFile, int line, char *pFmt, ...);
void writeLog(char *pFmt,...);
//////////////////////////////////////////////
extern U8 gDisplay;
extern SysTime_T SysTime;
extern int glogFileFlag;//写文件标识



//-------------即屏幕输出又写文件----------------
//默认日志
#define defaultLog(fmt, args...) do{\
	if(gDisplay){\
		printf(fmt, ##args);\
	}\
	if(glogFileFlag){\
		writeLog(fmt, ##args);\
	}\
}while(0)

//调试日志
#define debugLog(fmt, args...) do{\
	if(gDisplay & DEBUG_PRINT){\
		printf(fmt, ##args);\
	}\
	if(glogFileFlag & DEBUG_PRINT){\
		writeLog(fmt, ##args);\
	}\
}while(0)

//错误日志
#define errorLog(fmt, args...) do{\
	if(gDisplay & ERR_PRINT){\
		printf(fmt, ##args);\
	}\
	if(glogFileFlag & ERR_PRINT){\
		writeLog(fmt, ##args);\
	}\
}while(0)





/*subsys Log*/
#define statePrintf(fmt, args...) do{\
	if((gDisplay&STATE_PRINT)==STATE_PRINT){\
		if(!glogFileFlag) printf(fmt, ##args);\
		else writeLog(fmt, ##args);\
	}\
}while(0)
#define mainPrintf(fmt, args...) do{\
	if((gDisplay&MAIN_PRINT)==MAIN_PRINT){\
		if(!glogFileFlag) printf(fmt, ##args);\
		else writeLog(fmt, ##args);\
	}\
}while(0)

#define netPrintf(fmt, args...) do{\
	if((gDisplay&NET_PRINT)==NET_PRINT){\
		if(!glogFileFlag) printf(fmt, ##args);\
		else writeLog(fmt, ##args);\
	}\
}while(0)
#define errPrintf(fmt, args...) do{\
	if((gDisplay&ERR_PRINT)==ERR_PRINT){\
		if(!glogFileFlag) printf(fmt, ##args);\
		else writeLog(fmt, ##args);\
	}\
}while(0)
#define ifPrintf(fmt, args...) do{\
	if((gDisplay&OP_PRINT)==OP_PRINT) {\
		if(!glogFileFlag) printf(fmt, ##args);\
		else writeLog(fmt, ##args);\
	}\
}while(0)
#define siPrintf(fmt, args...) do{\
	if((gDisplay&SI_PRINT)==SI_PRINT){\
		if(!glogFileFlag) printf(fmt, ##args);\
		else writeLog(fmt, ##args);\
	}\
}while(0)

#define debugPrintf(fmt, args...) do{\
	if((gDisplay&DEBUG_PRINT)==DEBUG_PRINT) {\
		if(!glogFileFlag) printf(fmt, ##args);\
		else writeLog(fmt, ##args);\
	}\
}while(0)

/* Warning log */
#define warnPrintf(fmt, args...) do{\
	if((gDisplay&WARN_PRINT)==WARN_PRINT){\
		if(!glogFileFlag) printf(fmt, ##args);\
		else writeLog(fmt, ##args);\
	}\
}while(0)



/* Error log */
#define error(fmt, args...) do{ \
	 if(gDisplay) \
	 	errPrint(__FILE__, __LINE__, fmt,  ##args); \
} while(0)



/* Normal log */
#define info(fmt, args...) do{\
	if(gDisplay) {\
		if(!glogFileFlag) printf(fmt, ##args);\
		else writeLog(fmt, ##args);\
		}\
}while(0)
//#define writeLog(fmt, args...) write_log(fmt, ##args);
#define MOD_8(num) ((num)-((num) >> 3 << 3))
#define MAX_B(a,b) ((a)>(b)?(a):(b))
#define MIN_B(a,b) ((a)<(b)?(a):(b))

//_time:返回时间
struct tm * getTimeNow();
U8 getTimeNowBcd(U8 _time[7]);
int getTimeNowDec(U8 _time_dec[14]) ;
void setTimeFromDec(U8 _time_dec[14]);
int setTimeFromNow(struct tm *tm);
int setTimeFromBcd(U8 _time[7]);
//void updateSysTime();
void updataRunTime20ms();
//递归锁
void strPrint(U8 *buf, U16 length);
U8 intToBcd(U8 in); //十进制转BCD
U8 bcdToInt(U8 in);//十进制转BCD


void get_current_time_sting(char *buffer);
int makeLogDir();

#endif

