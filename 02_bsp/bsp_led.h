/**
******************************************************************************
* @file    test.h
* @author  LQ
* @brief   &#&
*
******************************************************************************
*/
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef _BSP_LED_H_
#define _BSP_LED_H_

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/* Exported constants --------------------------------------------------------*/
#define LED1_MASK 0x01U
#define PIN_LED1 PA4

#define LED_NUMS 1

// Redefine LED naming to more intuitively indicate their position or function on the circuit board
#define LED_ID_NONE 0x00U
#define LED_ID_ALL 0xffU

/* Exported types ------------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/

#if 1
#define LED1_ON() pin_write(PIN_LED1, 0)
#define LED1_OFF() pin_write(PIN_LED1, 1)
#define LED1_TOGGLE() pin_toggle(PIN_LED1)

#define DEBUG_LED1_ON()
#define DEBUG_LED1_OFF()
#define DEBUG_LED1_TOGGLE()
#endif

/* Exported variables --------------------------------------------------------*/
/* Exported functions --------------------------------------------------------*/

void bsp_led_init(void);
void bsp_led_set(uint8_t LED_ID_x);
void bsp_led_polling(void);

#endif /* _BSP_LED_H_ */
/********************************* END OF FILE ********************************/
