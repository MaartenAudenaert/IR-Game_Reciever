/**
  ******************************************************************************
  * @file    rc5_decode.c
  * @author  MCD Application Team (adapted)
  * @brief   RC5 IR decoder implementation using TIM2 PWM Input mode
  ******************************************************************************
  * @attention
  *
  * This software component is licensed by ST under BSD 3-Clause license
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "rc5_decode.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

/* Private defines -----------------------------------------------------------*/
#define RC5_1T_TIME                 889  /* 889 us (half bit period) */
#define RC5_2T_TIME                 1778 /* 1778 us (full bit period) */
#define RC5_TIMEOUT_US              3700 /* 3.7 ms - reset if no edge detected */

#define RC5_HALF_BIT_MIN            640
#define RC5_HALF_BIT_MAX            1140
#define RC5_FULL_BIT_MIN            1340
#define RC5_FULL_BIT_MAX            2220

#define RC5_FRAME_BIT_COUNT         14   /* Total bits in RC5 frame */
#define RC5_VERBOSE_LOG             0

/* Private types -------------------------------------------------------------*/
typedef enum {
  RC5_STATE_IDLE = 0,
  RC5_STATE_MID1,
  RC5_STATE_MID0,
  RC5_STATE_START1,
  RC5_STATE_START0,
  RC5_STATE_ERROR
} RC5_StateTypeDef;

/* Private variables ---------------------------------------------------------*/
static __IO uint32_t RC5_TotalPulseLength = 0; /* Period between falling edges */
static __IO uint32_t RC5_LowPulseLength = 0;   /* Duration of low pulse */
static __IO uint16_t RC5_FrameData = 0;        /* Accumulated frame bits */
static __IO uint8_t  RC5_BitCount = 0;         /* Number of bits received */
static __IO RC5_StateTypeDef RC5_State = RC5_STATE_IDLE;

/* Global variables (used by application) ------------------------------------*/
__IO uint8_t RC5_FrameReceived = 0;            /* Flag: frame ready */
__IO uint32_t RC5_DebugCh1Edges = 0;
__IO uint32_t RC5_DebugCh2Edges = 0;
__IO uint32_t RC5_DebugOverflows = 0;

/* External variables --------------------------------------------------------*/
extern TIM_HandleTypeDef htim2;
extern UART_HandleTypeDef huart2;

/* Private function prototypes -----------------------------------------------*/
static void RC5_ResetPacket(void);
static void RC5_ResetPacketWithReason(const char *reason);
static void RC5_ProcessBit(uint8_t BitValue);
static void RC5_ManchesterDecode(uint32_t TotalTime, uint32_t LowTime);
static void RC5_Log(const char *fmt, ...);

static void RC5_Log(const char *fmt, ...)
{
#if (RC5_VERBOSE_LOG == 1)
  if (__get_IPSR() != 0U)
  {
    return; /* Avoid blocking UART in ISR context */
  }
  char msg[128];
  va_list args;
  va_start(args, fmt);
  (void)vsnprintf(msg, sizeof(msg), fmt, args);
  va_end(args);
  HAL_UART_Transmit(&huart2, (uint8_t *)msg, (uint16_t)strlen(msg), 10);
#else
  (void)fmt;
#endif
}

/* Public functions ----------------------------------------------------------*/

/**
  * @brief  Initialize RC5 decoder - start TIM2 in PWM Input mode
  * @param  None
  * @retval None
  */
void RC5_Decode_Init(void)
{
  /* Reset decoder state */
  RC5_ResetPacket();
  RC5_DebugCh1Edges = 0;
  RC5_DebugCh2Edges = 0;
  RC5_DebugOverflows = 0;
  RC5_TotalPulseLength = 0;
  RC5_LowPulseLength = 0;

  __HAL_TIM_SET_COUNTER(&htim2, 0);
  __HAL_TIM_CLEAR_FLAG(&htim2, TIM_FLAG_UPDATE);
  
  /* Start TIM2 in Input Capture mode on Channel 1 and 2 */
  if (HAL_TIM_IC_Start_IT(&htim2, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_IC_Start_IT(&htim2, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }

  /* Start base update interrupt for timeout handling */
  if (HAL_TIM_Base_Start_IT(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  
  RC5_Log("[RC5] Decoder initialized and ready\r\n");
}

/**
  * @brief  Decode received RC5 frame into address, command and toggle bit
  * @param  pFrame: Pointer to RC5_Frame_t structure to store decoded data
  * @retval None
  */
void RC5_Decode(RC5_Frame_t* pFrame)
{
  if (pFrame == NULL)
  {
    return;
  }
  
  /* RC5 frame format (14 bits):
   * Bit 13: Start bit (S) - always 1
   * Bit 12: Field bit (F) - 0 or 1
   * Bit 11: Toggle bit (C) - toggles on new key press
   * Bit 10-6: Address (5 bits)
   * Bit 5-0: Command (6 bits)
   */
  
  pFrame->ToggleBit = (RC5_FrameData >> 11) & 0x01;
  pFrame->Address = (RC5_FrameData >> 6) & 0x1F;
  pFrame->Command = RC5_FrameData & 0x3F;
  
  /* Extended RC5: If field bit = 0, add 64 to command */
  uint8_t field_bit = (RC5_FrameData >> 12) & 0x01;
  if (field_bit == 0)
  {
    pFrame->Command |= 0x40; /* Add 64 for extended commands */
  }
}

/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Reset RC5 packet state machine
  * @param  None
  * @retval None
  */
static void RC5_ResetPacketWithReason(const char *reason)
{
  uint8_t prevBitCount = RC5_BitCount;
  RC5_State = RC5_STATE_IDLE;
  RC5_FrameData = 0;
  RC5_BitCount = 0;
  RC5_FrameReceived = 0;

  if (prevBitCount > 0U)
  {
    if (reason != NULL)
    {
      RC5_Log("[RC5] packet reset (%s), bits=%u\r\n", reason, prevBitCount);
    }
    else
    {
      RC5_Log("[RC5] packet reset, bits=%u\r\n", prevBitCount);
    }
  }
}

static void RC5_ResetPacket(void)
{
  RC5_ResetPacketWithReason("timeout/noise");
}

/**
  * @brief  Process one decoded bit and add to frame buffer
  * @param  BitValue: 0 or 1
  * @retval None
  */
static void RC5_ProcessBit(uint8_t BitValue)
{
  if (RC5_BitCount < RC5_FRAME_BIT_COUNT)
  {
    /* Shift frame data left and add new bit */
    RC5_FrameData = (RC5_FrameData << 1) | (BitValue & 0x01);
    RC5_BitCount++;

    if ((RC5_BitCount == 1U) || (RC5_BitCount == 7U) || (RC5_BitCount == 14U))
    {
      RC5_Log("[RC5] bit %u = %u, raw=0x%04X\r\n",
              RC5_BitCount,
              BitValue,
              RC5_FrameData);
    }
    
    /* Check if complete frame received */
    if (RC5_BitCount >= RC5_FRAME_BIT_COUNT)
    {
      /* Verify start bit (MSB should be 1) */
      if (RC5_FrameData & 0x2000)  /* Bit 13 = start bit */
      {
        RC5_FrameReceived = 1;
        RC5_State = RC5_STATE_IDLE;
        RC5_Log("[RC5] frame complete raw=0x%04X\r\n", RC5_FrameData);
      }
      else
      {
        /* Invalid start bit - reset */
        RC5_ResetPacketWithReason("startbit");
      }
    }
  }
}

/**
  * @brief  Manchester decode state machine
  * @param  TotalTime: Period between falling edges (in us)
  * @param  LowTime: Duration of low pulse (in us)
  * @retval None
  */
static void RC5_ManchesterDecode(uint32_t TotalTime, uint32_t LowTime)
{
  /* Determine if pulse is half-bit (1T) or full-bit (2T) period */
  uint8_t is_half_bit = (TotalTime >= RC5_HALF_BIT_MIN && TotalTime <= RC5_HALF_BIT_MAX);
  uint8_t is_full_bit = (TotalTime >= RC5_FULL_BIT_MIN && TotalTime <= RC5_FULL_BIT_MAX);
  
  if (!is_half_bit && !is_full_bit)
  {
    /* Timing error - reset */
    RC5_ResetPacketWithReason("timing");
    return;
  }
  
  /* Manchester decoding based on TSOP4838 inverted output:
   * - IR burst = LOW on TSOP output
   * - No IR = HIGH on TSOP output
   * 
   * RC5 Manchester encoding (after TSOP inversion):
   * Logic '1': transition LOW->HIGH in middle of bit time (short low, long high)
   * Logic '0': transition HIGH->LOW in middle of bit time (long low, short high)
   */
  
  /* Determine bit value from duty cycle */
  uint8_t bit_value;
  if (LowTime < (TotalTime / 2))
  {
    bit_value = 1; /* Short low pulse = logic '1' */
  }
  else
  {
    bit_value = 0; /* Long low pulse = logic '0' */
  }
  
  /* State machine */
  switch (RC5_State)
  {
    case RC5_STATE_IDLE:
      /* First edge detected - start of frame */
      if (is_half_bit)
      {
        RC5_Log("[RC5] burst detected (1T): total=%lu low=%lu\r\n",
                (unsigned long)TotalTime,
                (unsigned long)LowTime);
        RC5_State = (bit_value == 1) ? RC5_STATE_MID1 : RC5_STATE_MID0;
      }
      else if (is_full_bit)
      {
        RC5_Log("[RC5] burst detected (2T): total=%lu low=%lu\r\n",
                (unsigned long)TotalTime,
                (unsigned long)LowTime);
        /* First bit is a full period */
        RC5_ProcessBit(bit_value);
        RC5_State = (bit_value == 1) ? RC5_STATE_START1 : RC5_STATE_START0;
      }
      break;
      
    case RC5_STATE_MID1:
      if (is_half_bit)
      {
        RC5_ProcessBit(1);
        RC5_State = (bit_value == 1) ? RC5_STATE_MID1 : RC5_STATE_MID0;
      }
      else if (is_full_bit)
      {
        RC5_ProcessBit(bit_value);
        RC5_State = (bit_value == 1) ? RC5_STATE_START1 : RC5_STATE_START0;
      }
      else
      {
        RC5_ResetPacketWithReason("timing"); /* Timing error */
      }
      break;
      
    case RC5_STATE_MID0:
      if (is_half_bit)
      {
        RC5_ProcessBit(0);
        RC5_State = (bit_value == 1) ? RC5_STATE_MID1 : RC5_STATE_MID0;
      }
      else if (is_full_bit)
      {
        RC5_ProcessBit(bit_value);
        RC5_State = (bit_value == 1) ? RC5_STATE_START1 : RC5_STATE_START0;
      }
      else
      {
        RC5_ResetPacketWithReason("timing"); /* Timing error */
      }
      break;
      
    case RC5_STATE_START1:
      if (is_half_bit)
      {
        if (bit_value == 0)
        {
          RC5_State = RC5_STATE_MID0;
        }
        else
        {
          RC5_ResetPacketWithReason("state"); /* Error: two consecutive '1' half-bits */
        }
      }
      else if (is_full_bit)
      {
        RC5_ProcessBit(bit_value);
        RC5_State = (bit_value == 1) ? RC5_STATE_START1 : RC5_STATE_START0;
      }
      break;
      
    case RC5_STATE_START0:
      if (is_half_bit)
      {
        if (bit_value == 1)
        {
          RC5_State = RC5_STATE_MID1;
        }
        else
        {
          RC5_ResetPacketWithReason("state"); /* Error: two consecutive '0' half-bits */
        }
      }
      else if (is_full_bit)
      {
        RC5_ProcessBit(bit_value);
        RC5_State = (bit_value == 1) ? RC5_STATE_START1 : RC5_STATE_START0;
      }
      break;
      
    default:
      RC5_ResetPacketWithReason("state");
      break;
  }
}

/* Interrupt Callbacks -------------------------------------------------------*/

/**
  * @brief  Timer Input Capture callback - called on each edge
  * @param  htim: Timer handle
  * @retval None
  */
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
  if (htim->Instance == TIM2)
  {
    if (htim->Channel == HAL_TIM_ACTIVE_CHANNEL_1)
    {
      RC5_DebugCh1Edges++;
      /* Channel 1: Falling edge - captures total pulse length */
      RC5_TotalPulseLength = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_1);

      /* Channel 2 capture belongs to same PWM input pair */
      RC5_LowPulseLength = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_2);

      if ((RC5_TotalPulseLength > 0U) && (RC5_LowPulseLength > 0U))
      {
        RC5_ManchesterDecode(RC5_TotalPulseLength, RC5_LowPulseLength);
      }

      if ((RC5_DebugCh1Edges % 64U) == 0U)
      {
        RC5_Log("[RC5] edge stats CH1=%lu CH2=%lu OVF=%lu\r\n",
                (unsigned long)RC5_DebugCh1Edges,
                (unsigned long)RC5_DebugCh2Edges,
                (unsigned long)RC5_DebugOverflows);
      }
    }
    else if (htim->Channel == HAL_TIM_ACTIVE_CHANNEL_2)
    {
      RC5_DebugCh2Edges++;
    }
  }
}

/**
  * @brief  Timer Period Elapsed callback - timeout detection
  * @param  htim: Timer handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim->Instance == TIM2)
  {
    RC5_DebugOverflows++;
    /* Timeout: no edge detected for too long - reset packet */
    if (RC5_State != RC5_STATE_IDLE)
    {
      RC5_ResetPacketWithReason("timeout");
    }
  }
}

/************************ END OF FILE *****************************************/
