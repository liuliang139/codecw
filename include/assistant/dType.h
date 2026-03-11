/*
 * File Name: dType.h
 * Abstract:  dataType
#include "../include/assistant/dType.h"
 */
#ifndef DTYPE_H
#define DTYPE_H

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>

#include <unistd.h>
#include <errno.h>

typedef	unsigned char		U8;
typedef	unsigned short int	U16;
typedef	unsigned int		U32;

typedef	char				S8;
typedef	short int			S16;
typedef	int					S32;
typedef	long long			S64;

typedef	unsigned int		BOOL;
typedef	unsigned int		bool;
#ifndef	FALSE
#define	FALSE	(0)
#endif

#ifndef	TRUE
#define	TRUE	(!FALSE)
#endif

#ifndef NULL
#define NULL	(0)
#endif

//状态
typedef enum
{
    OFF,   //关
    ON,    //开
} ON_OFF_E;


#endif // DTYPE_H



