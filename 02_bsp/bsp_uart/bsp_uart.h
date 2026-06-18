
/********************************************************************************
 * @file    drv_uart_fifo.h
 * @author  LQ
 * @brief   UART interrupt + FIFO driver header.
 *******************************************************************************
 */

#ifndef _DRV_UART_FIFO_H_
#define _DRV_UART_FIFO_H_

#include <stdint.h>

/* Exported constants --------------------------------------------------------*/

#define UART_CHL0_ENABLE 0 // 0: disable ; 1: enable UART0
#define UART_CHL1_ENABLE 1 // 0: disable ; 1: enable UART1
#define UART_CHL2_ENABLE 0 // 0: disable ; 1: enable UART2
#define UART_CHL3_ENABLE 0 // 0: disable ; 1: enable UART3

#define UART_PRINTF_ENABLE 0 /* 0: disable ; 1: enable printf() */

#define UART_STATE_IDLE 0x01
#define UART_STATE_RX 0x02
#define UART_STATE_TX 0x04

/* Exported types ------------------------------------------------------------*/
typedef enum
{
    UART_CHL_0 = 0,
    UART_CHL_1,
    UART_CHL_2,
    UART_CHL_3,
} uart_chl_n;

/* Exported functions --------------------------------------------------------*/

void bsp_uart_init(void);

void bsp_uart_send(uart_chl_n UART_CHL_x, const uint8_t *src, uint8_t len);

// return received bytes
uint8_t bsp_uart_receive(uart_chl_n UART_CHL_x, uint8_t *dest, uint8_t len);

// return received bytes
uint8_t bsp_uart_receive_timeout(uart_chl_n UART_CHL_x, uint8_t *dest, uint8_t len, uint8_t timeout_ticks);

uint8_t bsp_uart_read_state(uart_chl_n UART_CHL_x);

#endif /* _DRV_UART_FIFO_H_ */

/********************************* END OF FILE ********************************/
