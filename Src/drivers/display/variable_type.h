/******************** (C) COPYRIGHT 2007 STMicroelectronics ******************** 
* File Name          : stm32f10x_type.h 
* Author             : MCD Application Team 
* Date First Issued  : 09/29/2006 
* Description        : This file contains all the common data types used for the 
*                      STM32F10x firmware library. 
******************************************************************************** 
* History: 
* 05/21/2007: V0.3 
* 04/02/2007: V0.2 
* 02/05/2007: V0.1 
* 09/29/2006: V0.01 
******************************************************************************** 
* THE PRESENT SOFTWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS 
* WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE TIME. 
* AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY DIRECT, 
* INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING FROM THE 
* CONTENT OF SUCH SOFTWARE AND/OR THE USE MADE BY CUSTOMERS OF THE CODING 
* INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS. 
*******************************************************************************/ 
 
/* Define to prevent recursive inclusion -------------------------------------*/ 
#ifndef __STM32F10x_TYPE_H 
#define __STM32F10x_TYPE_H 
 
/* Includes ------------------------------------------------------------------*/ 
/* Exported types ------------------------------------------------------------*/ 
typedef signed long  s32; 
typedef signed short s16; 
typedef signed char  s8; 
 
typedef volatile signed long  vs32; 
typedef volatile signed short vs16; 
typedef volatile signed char  vs8; 
 
typedef unsigned long  u32; 
typedef unsigned short u16; 
typedef unsigned char  u8; 
 
typedef unsigned long  const uc32;  /* Read Only */ 
typedef unsigned short const uc16;  /* Read Only */ 
typedef unsigned char  const uc8;   /* Read Only */ 
 
typedef volatile unsigned long  vu32; 
typedef volatile unsigned short vu16; 
typedef volatile unsigned char  vu8; 
 
typedef volatile unsigned long  const vuc32;  /* Read Only */ 
typedef volatile unsigned short const vuc16;  /* Read Only */ 
typedef volatile unsigned char  const vuc8;   /* Read Only */ 
 
typedef enum {FALSE = 0, TRUE = !FALSE} bool; 
 
/* Exported constants --------------------------------------------------------*/ 
/* Exported macro ------------------------------------------------------------*/ 
/* Exported functions ------------------------------------------------------- */ 
 
#endif /* __STM32F10x_TYPE_H */ 