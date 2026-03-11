#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <pthread.h>
#include <sys/time.h>
#include "assistant/assistant.h"
#include "../include/assistant/timer.h"


SysTime_T SysTime;
U8 gDisplay=255;
int glogFileFlag;

/* This function should not be used by applications  */
int errPrint(char *pFile, int line, char *pFmt, ...)
{
    char c = 0;
    char *p1;
    char *p2;
    char preFmt[20];
    char buff[2048];
    va_list ap;

    va_start(ap, pFmt);
    vsprintf(buff, pFmt, ap);
    va_end(ap);

    p1 = preFmt;
    p2 = buff;
    while(*p2 == '\n' || *p2 == '\t')
        *p1++ = *p2++;
    *p1 = '\0';

#ifdef SYS_WINDOWS
    c = '\\';
#else		//Other OS, such as Unix/Linux, VxWorks
    c = '/';
#endif

    return fprintf(stderr, "\n%s*** Error<%s:%d>: %s\n\n", p1, strrchr(pFile, c)+1, line, p2);
}

struct tm * getTimeNow()
{
    time_t now;
    time(&now);
    //time函数读取现在的时间(国际标准时间非北京时间)，然后传值给now
    return localtime(&now);//本地时间
    //pTimeNow = gmtime(&now);//格林威治
}

U8 intToBcd(U8 in) //十进制转BCD
{
    return ((in/10)<<4)|(in%10);
}
U8 bcdToInt(U8 in) //十进制转BCD
{
    return ((in>>4)*10)+(in&0x0f);
}

//_time:返回时间,bcd码
U8 getTimeNowBcd(U8 _time[7])
{

    if(!_time)
        return 1;
    else
    {
        int i=0;
        struct tm *pTimeNow=getTimeNow();
        _time[0]=(pTimeNow->tm_year+1900)/100;//from   1900
        _time[1]=(pTimeNow->tm_year+1900)%100;
        _time[2]=pTimeNow->tm_mon+1;//since   jan   0-11
        _time[3]=pTimeNow->tm_mday;
        _time[4]=pTimeNow->tm_hour;
        _time[5]=pTimeNow->tm_min;
        _time[6]=pTimeNow->tm_sec;
        //换bcd
        for(; i<7; i++)
            _time[i]=intToBcd(_time[i]);
    }
    return 0;
}
int setTimeFromNow(struct tm *_tm)
{
    struct timeval tv;
    time_t timep;
    _tm->tm_year-=1900;
    _tm->tm_mon-=1;
    timep = mktime(_tm);
    tv.tv_sec = timep;
    tv.tv_usec = 0;
    if(settimeofday (&tv, (struct timezone *) 0) < 0)
    {
        //printf("Set system datatime error!/n");
        return -1;
    }
    if(system("hwclock --systohc")==-1)//同步到硬件
    {
        perror("system");
        return 1;
    }
    return 0;

}

int setTimeFromBcd(U8 _time[7])
{
    int i=0;
    struct tm tm;
    struct timeval tv;
    time_t timep;
    U8 time[7];
    //info("1:%x%02x.%02x.%02x %02x:%02x:%02x\n",_time[0],_time[1],_time[2],_time[3],_time[4],_time[5],_time[6]);
    for(; i<7; i++)
        time[i]=bcdToInt(_time[i]);
    //info("2:%d%02d.%02d.%02d %02d:%02d:%02d\n",_time[0],_time[1],_time[2],_time[3],_time[4],_time[5],_time[6]);
    tm.tm_year=time[0]*100+time[1]-1900;
    tm.tm_mon=time[2]-1;
    tm.tm_mday=time[3];
    tm.tm_hour=time[4];
    tm.tm_min=time[5];
    tm.tm_sec=time[6];
    timep = mktime(&tm);
    tv.tv_sec = timep;
    tv.tv_usec = 0;
    //info("2:%d.%02d.%02d %02d:%02d:%02d\n",tm.tm_year,tm.tm_mon,tm.tm_mday,tm.tm_hour,tm.tm_min, tm.tm_sec);
    if(settimeofday (&tv, (struct timezone *) 0) < 0)
    {
        perror("Set system datatime!");
        return -1;
    }
    if(system("hwclock --systohc")==-1)//同步到硬件
    {
        perror("system");
        return 1;
    }
    return 0;

}

//简单的时间,20ms更新
// void updataRunTime20ms()
// {
//     if(++SysTime.u20ms>=50)
//     {
//         SysTime.u20ms=0;
//         if(++SysTime.second>=60)
//         {
//             SysTime.second=0;
//             if(++SysTime.minute>=60)
//             {
//                 SysTime.minute=0;
//                 if(++SysTime.hour>=24)
//                 {
//                     SysTime.hour=0;
//                     if(++SysTime.day>=365)
//                     {
//                         SysTime.day=0;
//                         SysTime.year++;
//                     }
//                 }
//             }
//         }
//     }
// }

/*
void rLockInit(pthread_mutex_t *_pMutex)
{
    //初始化锁的属性
    pthread_mutexattr_t attr;
    pthread_mutexattr_init(&attr);
    pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE_NP);//设置锁的属性为可递归

    //设置锁的属性
    pthread_mutex_init(_pMutex, &attr);

    //销毁
    pthread_mutexattr_destroy(&attr);
}

void rLock(pthread_mutex_t *_pMutex)
{
    if(pthread_mutex_lock(_pMutex) != 0)
    {
        perror("RecvThread: mutex_lock(&g_mutex)");
    }
}
void rUnlock(pthread_mutex_t *_pMutex)
{
    if(pthread_mutex_unlock(_pMutex) != 0)
    {
        perror("RecvThread: mutex_unlock(&g_mutex)");
    }
}
*/

void strPrint(U8 *buf, U16 length)
{
    U16 		i = 0;

    if(buf == NULL)
        return;

    for(i = 0; i < length; i++)
    {
        if( i % 22 == 0)
            info( "\n");
        info("%.2x ",*buf);
        buf++;

    }
    info( "\n\n");
}

// 将BCD的一个字节转换为两位十进制数，并填充到两个U8元素中
void bcdByteToDec(U8 bcd, U8 *dec) {
    dec[0] = (bcd & 0xF0) >> 4; // 高位
    dec[1] = bcd & 0x0F;        // 低位
}

int getTimeNowDec(U8 _time_dec[14]) 
{
    U8 _time_bcd[7];
    getTimeNowBcd(_time_bcd);

    // 转换年月、日、小时、分钟、秒
    for (int i = 0; i < 7; ++i) {
        bcdByteToDec(_time_bcd[i], &_time_dec[i * 2]);
    }

    return 0;
}

// 将两位十进制数转换为BCD的一个字节
U8 decToBcd(U8 dec_high, U8 dec_low) {
    return ((dec_high << 4) | dec_low);
}

// 将十进制时间转换为BCD时间
void setTimeFromDec(U8 _time_dec[14]) 
{
    U8 _time_bcd[7];
    // 转换年月、日、小时、分钟、秒
    for (int i = 0; i < 7; ++i) {
        _time_bcd[i] = decToBcd(_time_dec[i * 2], _time_dec[i * 2 + 1]);
    }

    setTimeFromBcd(_time_bcd);
}




/*
* @brief 打印时间字符串，格式为YYYY-MM-DD HH:MM:SS.mmm
* @param buffer 用于存储时间字符串的缓冲区，建议大小至少为32字节
*/
void get_current_time_sting(char *buffer) 
{
    struct timeval tv;
    struct tm *tm_info;
    
    gettimeofday(&tv, NULL);
    tm_info = localtime(&tv.tv_sec);
    
    // 格式化为包含毫秒的字符串：YYYY-MM-DD HH:MM:SS.mmm
    strftime(buffer, 32, "%Y-%m-%d %H:%M:%S", tm_info);
    sprintf(buffer + strlen(buffer), ".%03ld", tv.tv_usec / 1000);
}
