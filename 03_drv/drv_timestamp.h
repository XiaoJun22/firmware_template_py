/**
******************************************************************************
* @file    drv_timestamp.h
* @author  LQ
* @brief   SysTick-based timestamp driver for MM32SPIN0230
*
*          SysTick period : 1 ms
*          Tick resolution: 1 / HCLK  (~16.7 ns @ 60 MHz)
******************************************************************************
*/
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef _DRV_TIMESTAMP_H_
#define _DRV_TIMESTAMP_H_

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
/* Exported constants --------------------------------------------------------*/
/* Exported types ------------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
/* Exported functions --------------------------------------------------------*/

void timestamp_tick_poll(void);

/** Return milliseconds elapsed since init. Wraps after ~49.7 days. */
uint32_t timestamp_get_ms(void);

/** Return milliseconds elapsed since start_ms; handles 32-bit wraparound. */
uint32_t timestamp_get_elapsed_ms(uint32_t start_ms);

/** Blocking busy-wait delay. Max 255 ms (uint8_t limit). */
void timestamp_delay_ms(uint16_t delay_ms);

/** Reset *prev_ms to the current ms timestamp (manual timer restart). */
void timestamp_restart_ms(uint16_t *prev_ms);

/** Periodic timer (32-bit): returns 1 and resets baseline when delay_ms has elapsed. */
uint8_t timestamp_auto_restart_ms_u32(uint32_t *prev_ms, uint32_t delay_ms);

/** Periodic timer (16-bit): returns 1 and resets baseline when delay_ms has elapsed. Max period 65535 ms. */
uint8_t timestamp_auto_restart_ms(uint16_t *prev_ms, uint16_t delay_ms);

#endif /* _DRV_TIMESTAMP_H_ */
/********************************* END OF FILE ********************************/
