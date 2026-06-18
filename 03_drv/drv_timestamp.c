/**
******************************************************************************
* @file    drv_timestamp.c
* @author  LQ
* @brief   SysTick-based timestamp driver
******************************************************************************
*/
/* Includes ------------------------------------------------------------------*/

#include "drv.h"
#include "drv_timestamp.h"

/* Private define ------------------------------------------------------------*/

/* [PORTING BEGIN] Update this section when changing MCU or timer */

/* [PORTING END] */

/* Private variables ---------------------------------------------------------*/

volatile uint32_t s_timestamp_ms = 0U;
volatile uint16_t s_timestamp_delay_ms = 0U;

/* Exported functions --------------------------------------------------------*/

/*
 * @brief  Return milliseconds elapsed since timestamp_init().
 *         Wraps after ~49.7 days (32-bit unsigned).
 */
uint32_t timestamp_get_ms(void)
{
    uint32_t ms;

    /* Disable interrupts: Cortex-M0 has no atomic 32-bit load instruction. */
    __disable_irq();
    ms = s_timestamp_ms;
    __enable_irq();

    return ms;
}

/*
 * @brief  Return milliseconds elapsed since a recorded start time.
 * @param  start_ms  Start timestamp obtained from timestamp_get_ms().
 * @retval Elapsed milliseconds; unsigned subtraction handles 32-bit wraparound.
 */
uint32_t timestamp_get_elapsed_ms(uint32_t start_ms)
{
    uint32_t current_ms;

    __disable_irq();
    current_ms = s_timestamp_ms;
    __enable_irq();

    /* Unsigned subtraction: correct even when current_ms has wrapped below start_ms. */
    return current_ms - start_ms;
}

/*
 * @brief  Blocking delay (busy-wait).
 * @param  delay_ms  Milliseconds to wait (max 255, limited by uint8_t).
 * @note   The SysTick ISR decrements the counter in timestamp_on_tick();
 *         this function spins until the counter reaches zero.
 */
void timestamp_delay_ms(uint16_t delay_ms)
{
    /* Disable interrupts while writing to prevent a torn write by the SysTick IRQ. */
    __disable_irq();
    s_timestamp_delay_ms = delay_ms;
    __enable_irq();

    while (s_timestamp_delay_ms > 0U)
    {
        /* busy wait: SysTick ISR decrements the counter to 0 */
    }
}

/*
 * @brief  Reset a timer baseline to the current time (manual restart).
 * @param  prev_ms  [out] Updated with the current ms timestamp for subsequent
 *                        elapsed-time calculations.
 */
void timestamp_restart_ms(uint16_t *prev_ms)
{
    uint16_t current_ms;

    __disable_irq();
    current_ms = s_timestamp_ms;
    *prev_ms = (uint16_t)current_ms;
    __enable_irq();
}

/*
 * @brief  Periodic timer: check whether the period has elapsed and auto-reset.
 * @param  prev_ms   [in/out] Timestamp of the last trigger; updated on expiry.
 * @param  delay_ms  Timer period in milliseconds.
 * @retval 1: period elapsed; 0: not yet.
 * @note   Intended for main-loop polling without manual baseline management:
 *         if (timestamp_auto_restart_ms_u32(&t, 100)) { ... }
 */
uint8_t timestamp_auto_restart_ms_u32(uint32_t *prev_ms, uint32_t delay_ms)
{
    volatile uint32_t current_ms;

    __disable_irq();
    current_ms = s_timestamp_ms;
    __enable_irq();

    if (current_ms - *prev_ms >= delay_ms)
    {
        *prev_ms = current_ms; /* auto-reset baseline for the next period */
        return 1U;             /* period elapsed */
    }

    return 0U; /* not yet elapsed */
}

/*
 * @brief  Same as timestamp_auto_restart_ms_u32() but with 16-bit counter.
 *         Period range: 1 – 65535 ms; wraps after ~65.5 s.
 */
uint8_t timestamp_auto_restart_ms(uint16_t *prev_ms, uint16_t delay_ms)
{
    volatile uint16_t current_ms;

    __disable_irq();
    current_ms = (uint16_t)s_timestamp_ms;
    __enable_irq();

    if ((uint16_t)(current_ms - *prev_ms) >= delay_ms)
    {
        *prev_ms = current_ms; /* auto-reset baseline for the next period */
        return 1U;             /* period elapsed */
    }

    return 0U; /* not yet elapsed */
}

/* SysTick ISR callback ------------------------------------------------------ */

/*
 * @brief  Called once per 1 ms from SysTick_Handler.
 *         Updates the ms counter, tick base, and the delay countdown.
 * @note   Runs in interrupt context; must not call any API that disables
 *         interrupts or blocks.
 */
void timestamp_tick_poll(void)
{
    s_timestamp_ms++; /* increment millisecond counter */

    if (s_timestamp_delay_ms > 0U)
    {
        s_timestamp_delay_ms--; /* decrement timestamp_delay_ms() countdown */
    }
}

/********************************* END OF FILE ********************************/
