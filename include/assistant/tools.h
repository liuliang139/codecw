/*******************************************************************/
/* File Description: 小工具                                         */
/* File Author: liuliang                                           */
/* File date: 2025.12                                              */
/*******************************************************************/
/*
#include <../include/assistant/tools.h>
 */

#ifndef TOOLS_H
#define TOOLS_H

#include "dType.h"


#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <arpa/inet.h>

#include "assistant/dType.h"


//获取数组大小
#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

// 获取数组对应下标字符串
#define GET_STR(arr, idx) \
    ((idx) < 0 ? (arr)[0] : \
     (idx) >= (int)(sizeof(arr)/sizeof(arr[0])) ? \
     (arr)[sizeof(arr)/sizeof(arr[0])-1] : \
     (arr)[(idx)])

// 获取数组对应下标字符串
#define GET_STR_S(arr, idx, undef) \
    ((idx) < 0 ? (arr)[0] : \
     (idx) >= (int)(sizeof(arr)/sizeof(arr[0])) ? \
     undef : (arr)[(idx)])

int ipv4_int_to_str(uint32_t ip, char* str, size_t str_len);
uint32_t ipv4_str_to_int(const char *str);

int pointCode_digit_to_str(U8 pointCode[3], char* str, size_t str_len);
uint32_t pointCode_str_to_digit(const char *str, U8 pointCode[3]);

U32 strPhoneNumToDigit(char *strNum, U8 len, U8 digitNum[]);
U32 digitPhoneNumToStr(U8 digitNum[], U8 len, char *strNum);



int getAppName(char *path, char *name);

#endif // TOOLS_H


