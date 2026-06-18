/**
******************************************************************************
* @file    bsp_key.h
* @author  LQ
* @brief   Key BSP
*
*          Supports 3 independent keys with debounce, long-press (optional),
*          and auto-repeat. Key events are stored in a FIFO ring buffer.
*
*          Long-press feature is controlled by BSP_KEY_LONG_PRESS_EN.
*          When disabled, initialise LongTime = 0 in bsp_InitKeyVar() so
*          the driver never generates LONG events.
******************************************************************************
*/
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef _BSP_KEY_H_
#define _BSP_KEY_H_

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/* Exported constants --------------------------------------------------------*/

/* ---- [BEGIN REGION] bsp_key configure---- */

#define KEY_LONG_PRESS_ENABLE 0 /* long press enbale, comment out for disable*/
#define KEY_REPEAT_ENABLE 0     /* auto-repeat enable, comment out for disable */

/* Physical pin numbers – adjust to match the board schematic               */
#define PIN_KEY1 PA9

#define KEY_COUNT 1U

// Key scan period and derived timing constants
#define KEY_TICK_MS 2U /*!< Key scan period in milliseconds */

/* ---- [END REGION] bsp_key configure ---- */

#define KEY_FIFO_SIZE 4U /*!< Size of key event FIFO buffer (must be >= 2) */

// filter time constants for key press/release and long-press detection, in milliseconds
#define KEY_DOWN_FILTER_MS 50U
#define KEY_UP_FILTER_MS 20U
#define KEY_LONG_FILTER_MS 500U
#define KEY_REPEAT_FILTER_MS 20U

/* Exported types ------------------------------------------------------------*/
typedef enum
{
    KEY_NONE = 0, /*!< No event         */

    KEY_1_DOWN, /*!< Key 1 pressed    */
    KEY_1_UP,   /*!< Key 1 released   */
    KEY_1_LONG, /*!< Key 1 long-press */

    KEY_2_DOWN, /*!< Key 2 pressed    */
    KEY_2_UP,   /*!< Key 2 released   */
    KEY_2_LONG, /*!< Key 2 long-press */

    KEY_3_DOWN, /*!< Key 3 pressed    */
    KEY_3_UP,   /*!< Key 3 released   */
    KEY_3_LONG, /*!< Key 3 long-press */

    KEY_4_DOWN, /*!< Key 4 pressed    */
    KEY_4_UP,   /*!< Key 4 released   */
    KEY_4_LONG, /*!< Key 4 long-press */

    KEY_5_DOWN, /*!< Key 5 pressed    */
    KEY_5_UP,   /*!< Key 5 released   */
    KEY_5_LONG, /*!< Key 5 long-press */
} key_state_e;

/* Exported macro ------------------------------------------------------------*/
/*!< Application-level aliases for key events */
#define KEY_START_DOWN 0x01U
#define KEY_EVENT_START_DOWN KEY_1_DOWN
#define KEY_EVENT_START_UP KEY_1_UP
#define KEY_EVENT_START_LONG KEY_1_LONG

/* Exported functions --------------------------------------------------------*/
void bsp_key_init(void);
void bsp_key_polling(void);
void bsp_key_put(uint8_t key_event);
uint8_t bsp_key_get_event(void);
uint8_t bsp_key_read_state(void);
void bsp_key_clear(void);
uint8_t bsp_key_read_down_count(void);

#endif /* _BSP_KEY_H_ */
/********************************* END OF FILE ********************************/
