
/*******************************************************************/
/* File Description: 小工具                                         */
/* File Author: liuliang                                           */
/* File date: 2025.12                                              */
/*******************************************************************/
#include <time.h>
#include <sys/time.h>
#include "../include/assistant/tools.h"



/**
 * 将IPv4整数(主机字节序)转换为点分十进制字符串
 * str至少16字节
 */
int ipv4_int_to_str(uint32_t ip, char* str, size_t str_len) 
{
    int n = 0;
    U8 bytes[4]={0};

    if (str == NULL || str_len < 16) 
    {
        return 0;
    }

    //提取4个字节0x04030201  1.2.3.4   
    bytes[0] = (ip >> 24)& 0xff;
    bytes[1] = (ip >> 16) & 0xFF;
    bytes[2] = (ip >> 8) & 0xFF;
    bytes[3] = (ip >> 0) & 0xFF;
    
    n = snprintf(str, str_len, "%u.%u.%u.%u", 
                 bytes[0], bytes[1], bytes[2], bytes[3]);
    
    return (n > 0 && n < (int)str_len);
}


/**
 * 将点分十进制IPv4字符串转换为32位整数(主机字节序)
 * @param str 点分十进制字符串，如"192.168.1.1"
 * @param ip 输出的32位无符号整数地址
 */
uint32_t ipv4_str_to_int(const char *str) 
{
    int count = 0;
    uint32_t ip = 0;
    unsigned int bytes[4] = {0};

    if (str == NULL || strlen(str) < 7)
    {
        return 0;
    }
    
    //1.2.3.4
    count = sscanf(str, "%u.%u.%u.%u", 
                   &bytes[0], &bytes[1], &bytes[2], &bytes[3]);
    
    if (count != 4) 
    {
        return 0;  // 格式错误
    }
    
    //验证每个字节是否在0-255范围内
    for (int i = 0; i < 4; i++) 
    {
        if (bytes[i] > 255) 
        {
            return 0;
        }
    }
    
    // 合并为32位整数  0x04030201
    ip = (bytes[3] << 24) | (bytes[2] << 16) | (bytes[1] << 8) | bytes[0];

    ip = ntohl(ip);  // 转换为主机字节序

    return ip;
}



/**
 * 将点码转换为点分十进制字符串 9.9.9
 * str至少6字节
 */
int pointCode_digit_to_str(U8 pointCode[3], char* str, size_t str_len) 
{
    if (str == NULL || str_len < 6) 
    {
        return 0;
    }

    snprintf(str, str_len, "%d.%d.%d", 
                 pointCode[0], pointCode[1], pointCode[2]);
    
    return 1;
}

/**
 * 将点分十进制点码字符串转换为32位整数(主机字节序)
 * @param str 点分十进制字符串，如"1.2.3"
 * @param ip 输出的32位无符号整数地址
 */
uint32_t pointCode_str_to_digit(const char *str, U8 pointCode[3]) 
{
    int i = 0;
    int count = 0;
    int tmp[3] = {0};

    if (str == NULL || strlen(str) < 5)
    {
        return 0;
    }
    
    count = sscanf(str, "%d.%d.%d", 
                   &tmp[0], &tmp[1], &tmp[2]);
    
    if (count != 3) 
    {
        return 0;  // 格式错误
    }

    for(i=0;i<3;i++)
    {
        pointCode[i] = (U8)(tmp[i]);
    }
    
    return 1;
}


/**
 * 字符串电话号码转成数字电话号码
 */
U32 strPhoneNumToDigit(char *strNum, U8 len, U8 digitNum[])
{
    U8 i=0;

    for(i=0;i<len;i++)
    {
        if(strNum[i]>='0'&&strNum[i]<='9')
        {
            digitNum[i]=strNum[i]-'0';
        }
        else
        {
            digitNum[i]= 0;
        }
    }
    
    return len;
}

/**
 * 数字电话号码 转成字符串电话号码
 */
U32 digitPhoneNumToStr(U8 digitNum[], U8 len, char *strNum)
{
    U8 i=0;

    for(i=0;i<len;i++)
    {
        strNum[i]= digitNum[i] + '0';
    }
    strNum[len]='\0';

    return len;
}


/**
 * 将float字符串"1234.5"转为整数和小数两个数字
 */
bool floatStr_to_intDec(char* str, int* intPart, int* decPart)
{
    char* dotPos = NULL;
    char *saveptr;  // 保存指针

    if (str == NULL || intPart == NULL || decPart == NULL)
    {
        return FALSE;
    }

    dotPos = strchr(str, '.');
    if (dotPos != NULL)
    {
        char *token = strtok_r(str, ".", &saveptr);
        while (token) 
        {
            printf("%s\n", token);
            if (token == str)  // 整数部分
            {
                printf("intPart token=%s\n", token);
                *intPart = atoi(token);
            }
            else  // 小数部分
            {
                printf("decPart token=%s\n", token);
                *decPart = atoi(token);
            }

            token = strtok_r(NULL, ".", &saveptr);
        }
    }
    else
    {
        *intPart = atoi(str);
        *decPart = 0;
    }

    return TRUE;
}





int getAppName(char *path, char *name) 
{
    char *last_slash = NULL;

    if (path == NULL || name == NULL) 
    {
        return -1;
    }
    
    // 查找最后一个 '/' 的位置
    last_slash = strrchr(path, '/');
    
    if (last_slash == NULL) 
    {
        // 如果没有 '/'，整个字符串就是程序名
        strcpy(name, path);
    } else 
    {
        // 复制 '/' 后面的部分
        strcpy(name, last_slash + 1);
    }
    
    return 0;
}



//获取app路径
int getAppPath(char *path, char *pathName)
{
    if (path == NULL || pathName == NULL) 
    {
        return -1;
    }
    
    //查找最后一个'/'的位置
    char *lastSlash = strrchr(path, '/');
    
    if (lastSlash == NULL) 
    {
        // 没有找到'/'，说明路径不包含目录
        pathName[0] = '\0';
        return 0;
    }
    
    int dirLen = lastSlash - path + 1; // 包含末尾的'/'
    
    // 确保不会超出缓冲区
    if (dirLen >= 255) 
    {
        return -2; 
    }
    
    // 复制目录部分到pathName
    strncpy(pathName, path, dirLen);
    pathName[dirLen] = '\0';
    
    return 0;
}


//创建log目录

