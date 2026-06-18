/**
******************************************************************************
* @file    bsp_key.c
* @author  LQ
* @brief   Key BSP for MM32SPIN0230
*
*          Three independent keys (K1, K2, K3) with software debounce,
*          optional long-press, and a FIFO event queue.
*          Call bsp_key_scan() every 10 ms from the SysTick handler.
******************************************************************************
*/
/* Includes ------------------------------------------------------------------*/
#include "bsp_key.h"
#include "bsp.h"

/* Private typedef -----------------------------------------------------------*/
typedef struct
{
    uint8_t count; /*!< Debounce counter                                     */
    uint8_t state; /*!< Current key state: 1 = pressed                       */

#if KEY_LONG_PRESS_ENABLE
    uint16_t long_count; /*!< Long-press counter                           */
    uint16_t long_time;  /*!< Long-press threshold, 0 = disabled           */

#if KEY_REPEAT_ENABLE
    uint8_t repeat_count; /*!< Auto-repeat counter                          */
    uint8_t repeat_speed; /*!< Auto-repeat period (ticks), 0 = disabled     */
#endif

#endif
} key_t;

typedef struct
{
    uint8_t buf[KEY_FIFO_SIZE]; /*!< Event buffer                            */
    uint8_t read;               /*!< Consumer read index                     */
    uint8_t write;              /*!< Producer write index                    */
} key_fifo_t;

/* Private define ------------------------------------------------------------*/


// don't change the following count, if you want to adjust the timing, change the above time constants instead
#define KEY_DOWN_TIME ((KEY_DOWN_FILTER_MS + KEY_UP_FILTER_MS) / KEY_TICK_MS - 1)   /*!< Debounce count threshold for key press    */
#define KEY_RELEASE_TIME (KEY_UP_FILTER_MS / KEY_TICK_MS - 1)                       /*!< Debounce count threshold for key release */
#define KEY_LONG_TIME ((KEY_LONG_FILTER_MS - KEY_DOWN_FILTER_MS) / KEY_TICK_MS - 1) /*!< Count threshold for long-press event       */
#define KEY_REPEAT_TIME (KEY_REPEAT_FILTER_MS / KEY_TICK_MS - 1)                    /*!< Count threshold for auto-repeat event      */

/* Private macro -------------------------------------------------------------*/

/* Event code for key i: DOWN = 3i+1, UP = 3i+2, LONG = 3i+3               */
#define KEY_CODE_DOWN(i) ((uint8_t)(3U * (i) + 1U))
#define KEY_CODE_UP(i) ((uint8_t)(3U * (i) + 2U))
#define KEY_CODE_LONG(i) ((uint8_t)(3U * (i) + 3U))

/* Private variables ---------------------------------------------------------*/

#define STATIC static
STATIC key_t s_key[KEY_COUNT];
STATIC key_fifo_t s_fifo;

/* Private function prototypes -----------------------------------------------*/
static void key_init_hard(void);
static void key_init_var(void);
static uint8_t key_detect(void);

/* Private functions ---------------------------------------------------------*/
static void key_init_hard(void)
{
    uint8_t i;

    for (i = 0U; i < KEY_COUNT; i++)
    {
#ifdef PIN_KEY1
        pin_mode(PIN_KEY1, PIN_MODE_IPD);
#endif
    }
}

static void key_init_var(void)
{
    uint8_t i;

    s_fifo.read = 0U;
    s_fifo.write = 0U;

    for (i = 0U; i < KEY_COUNT; i++)
    {
        s_key[i].count = KEY_RELEASE_TIME;
        s_key[i].state = 0U;

#if KEY_LONG_PRESS_ENABLE
        s_key[i].long_count = 0U;
        s_key[i].long_time = KEY_LONG_TIME;
#if KEY_REPEAT_ENABLE
        s_key[i].repeat_count = 0U;
        s_key[i].repeat_speed = KEY_REPEAT_TIME;
#endif
#endif
    }
}

static uint8_t key_detect(void)
{
    uint8_t key_io = 0;

#ifdef PIN_KEY1
    if (pin_read(PIN_KEY1))
    {
        key_io |= KEY_START_DOWN;
    }
#endif

    return key_io;
}

/* Exported functions --------------------------------------------------------*/
void bsp_key_init(void)
{
    key_init_var();
    key_init_hard();

    for (uint8_t i = 0U; i < (KEY_DOWN_TIME << 1); i++)
    {
        bsp_key_polling(); /* pre-fill key state to avoid false events on startup */
    }

    bsp_key_clear(); /* clear any events generated during initialization */
}

void bsp_key_polling(void)
{
    uint8_t i;
    key_t *p;
    uint8_t key_io = key_detect();

    for (i = 0U; i < KEY_COUNT; i++)
    {
        p = &s_key[i];

        if (key_io & (uint8_t)(1U << i))
        {
            if (p->count < KEY_RELEASE_TIME)
            {
                p->count = KEY_RELEASE_TIME;
            }
            else if (p->count < KEY_DOWN_TIME)
            {
                p->count++;
            }
            else
            {
                if (p->state == 0U)
                {
                    p->state = 1U;
                    bsp_key_put(KEY_CODE_DOWN(i));
                }

#if KEY_LONG_PRESS_ENABLE
                if (p->long_time > 0U)
                {
                    if (p->long_count < p->long_time)
                    {
                        if (++p->long_count == p->long_time)
                        {
                            bsp_key_put(KEY_CODE_LONG(i));
                        }
                    }
#if KEY_REPEAT_ENABLE
                    else if (p->repeat_speed > 0U)
                    {
                        if (++p->repeat_count >= p->repeat_speed)
                        {
                            p->repeat_count = 0U;
                            bsp_key_put(KEY_CODE_DOWN(i)); /* auto-repeat */
                        }
                    }
#endif
                }
#endif
            }
        }
        else
        {
            if (p->count > KEY_RELEASE_TIME)
            {
                p->count = KEY_RELEASE_TIME;
            }
            else if (p->count != 0U)
            {
                p->count--;
            }
            else
            {
                if (p->state == 1U)
                {
                    p->state = 0U;
                    bsp_key_put(KEY_CODE_UP(i));
                }
            }

#if KEY_LONG_PRESS_ENABLE
            p->long_count = 0U;
#if KEY_REPEAT_ENABLE
            p->repeat_count = 0U;
#endif
#endif
        }
    }
}

void bsp_key_put(uint8_t key_event)
{
    s_fifo.buf[s_fifo.write] = key_event;

    if (++s_fifo.write >= (uint8_t)KEY_FIFO_SIZE)
    {
        s_fifo.write = 0U;
    }
}

uint8_t bsp_key_get_event(void)
{
    uint8_t event;

    if (s_fifo.read == s_fifo.write)
    {
        return KEY_NONE;
    }

    event = s_fifo.buf[s_fifo.read];

    if (++s_fifo.read >= (uint8_t)KEY_FIFO_SIZE)
    {
        s_fifo.read = 0U;
    }

    return event;
}

uint8_t bsp_key_read_state(void)
{
    uint8_t state = 0U;
    uint8_t i = 0;

    for (i = 0U; i < KEY_COUNT; i++)
    {
        if (s_key[i].state != 0U)
        {
            state |= (0x01U << i);
        }
    }

    return state;
}

void bsp_key_clear(void)
{
    s_fifo.read = s_fifo.write;
}

uint8_t bsp_key_read_down_count(void)
{
    uint8_t cnt = 0U;
    uint8_t i = 0;

    for (i = 0U; i < KEY_COUNT; i++)
    {
        if (s_key[i].state != 0U)
        {
            cnt++;
        }
    }

    return cnt;
}

/********************************* END OF FILE ********************************/
