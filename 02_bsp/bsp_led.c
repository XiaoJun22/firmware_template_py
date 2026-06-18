/**
******************************************************************************
* @file    bsp_led.c
* @author  LQ
* @brief   Board-support LED driver (active-low, controlled via drv_gpio)
*
******************************************************************************
*/
/* Includes ------------------------------------------------------------------*/
#include "bsp.h"
#include "bsp_led.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/

#define STATIC static
STATIC uint8_t s_led_state; /* bit 0 = LED1 state, bit 1 = LED2 state */

/* Private function prototypes -----------------------------------------------*/

/**
 * @brief  Set LED output state according to a bitmask.
 * @param  LED_ID_x  Bit combination of LED_ID_RED / LED_ID_GREEN.
 *                   A set bit turns the corresponding LED ON;
 *                   a clear bit turns it OFF.
 * @note   LEDs are active-low: PIN_LOW = on, PIN_HIGH = off.
 */
void _led_on(uint8_t LED_ID_x)
{
    if (LED_ID_x & LED1_MASK)
    {
        LED1_ON();
    }
    else
    {
        LED1_OFF();
    }
}

/**
 * @brief  Toggle the output state of each LED selected by the mask.
 * @param  LED_ID_x  Bit combination of LED_ID_RED / LED_ID_GREEN.
 *                   Only LEDs whose bit is set are toggled; others are left unchanged.
 */
void _led_toggle(uint8_t LED_ID_x)
{
    if (LED_ID_x & LED1_MASK)
    {
        LED1_TOGGLE();
    }
}

/* Exported functions --------------------------------------------------------*/

/**
 * @brief  Initialize all LED GPIO pins and turn every LED off.
 *         Both LEDs are active-low, so driving the pin high = LED off.
 */
void bsp_led_init(void)
{
    pin_mode(PIN_LED1, PIN_MODE_OUT_PP);
    pin_write(PIN_LED1, 0);
}

void bsp_led_set(uint8_t LED_ID_x)
{
    s_led_state = LED_ID_x;
}

void bsp_led_polling(void)
{
    _led_on(s_led_state);
}

/* Private functions ---------------------------------------------------------*/

/********************************* END OF FILE ********************************/
