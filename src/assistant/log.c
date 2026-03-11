#include <stdarg.h>
#include "assistant/assistant.h"
#include "../include/main/main.h"


//#include "main/log.h"
#define MAX_LOG_LINE 500
#define LOG_DIR "/tmp/log/"


#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>
#include <string.h>


void writeLog(char *pFmt,...)
{
    static FILE *fp=0;
    static U8 day;
    static struct tm *tp=0;

    char fileName[128]={0};
    int len=0;
    char buff[MAX_LOG_LINE];
    va_list ap;

    char timeStr[32]={0};
    get_current_time_sting(timeStr);

    tp=getTimeNow();
    if(!tp)
        return;

    if(day!=tp->tm_mday)
    {
        day=tp->tm_mday;
        if(fp)
        {
            fclose(fp);
            fp=0;
        }
    }

    if(!fp)
    {
        snprintf(fileName, sizeof(fileName)-1, "%s%s-%04d-%02d-%02d.log", 
            LOG_DIR, 
            g_root.appName,
            tp->tm_year+1900, 
            (char)tp->tm_mon+1, 
            (char)tp->tm_mday);

        if((fp = fopen(fileName, "a+"))==NULL)
        {
            info("open file:%s Failure\n",fileName);
            return;
        }
    }

    
    va_start(ap, pFmt);
    len=vsnprintf(buff, sizeof(buff)-1,pFmt, ap);//vsprintf会溢出
    if (len >= MAX_LOG_LINE)
        buff[MAX_LOG_LINE-1] = '\0';
    else
        buff[len] = '\0';
    va_end(ap);
    
    fprintf(fp, "%s %s\n", timeStr, buff);
    fflush(fp);

//	fclose(fp);
}


int makeLogDir()
{
    char *dir = LOG_DIR;

    // 使用mkdir创建目录，设置权限为755(rwxr-xr-x)
    if (mkdir(dir, 0777) == -1) 
    {
        if (errno == EEXIST) 
        {
            printf("path %s already exists\n", dir);
        } else 
        {
            // 如果父目录不存在，尝试先创建父目录
            const char *parent_dir = "/tmp";
            if (mkdir(parent_dir, 0777) == -1 && errno != EEXIST) 
            {
                fprintf(stderr, "error:can not creat path: %s (%s)\n",
                        parent_dir, strerror(errno));
                return -1;
            }
            
            // 再次尝试创建目标目录
            if (mkdir(dir, 0777) == -1) 
            {
                fprintf(stderr, "error:can not creat path: %s (%s)\n", 
                        dir, strerror(errno));
                return -1;
            }

            printf("path %s created\n", dir);
        }
    } 
    else 
    {
        printf("path %s already exists\n", dir);
    }
    
    return 0;
}