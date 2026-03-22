/**
  ******************************************************************************
  * @file    rc5_decode.h
  * @author  MCD Application Team
  * @brief   This file contains all the functions prototypes for the RC5 
  *          decoder firmware library.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2018 STMicroelectronics. 
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the 
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __RC5_DECODE_H
#define __RC5_DECODE_H

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32l4xx_hal.h"

/* Exported types ------------------------------------------------------------*/
typedef struct
{
  uint8_t Address;        /* Device address */
  uint8_t Command;        /* Command */
  uint8_t ToggleBit;      /* Toggle bit */
} RC5_Frame_t;

/* Exported constants --------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
extern __IO uint8_t RC5_FrameReceived;  /* Flag: 1 when frame is ready */
extern __IO uint32_t RC5_DebugCh1Edges; /* Debug: number of CH1 captures */
extern __IO uint32_t RC5_DebugCh2Edges; /* Debug: number of CH2 captures */
extern __IO uint32_t RC5_DebugOverflows;/* Debug: number of TIM2 overflows */

/* Exported functions ------------------------------------------------------- */
void RC5_Decode_Init(void);
void RC5_Decode(RC5_Frame_t* pFrame);

#ifdef __cplusplus
}
#endif

#endif /* __RC5_DECODE_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE***/
