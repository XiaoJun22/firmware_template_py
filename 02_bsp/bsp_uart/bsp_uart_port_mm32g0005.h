/**
******************************************************************************
* @file    test.h
* @author  LQ
* @brief   &#&
*
******************************************************************************
*/
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef _BSP_UART_PORT_H_
#define _BSP_UART_PORT_H_
/* Includes ------------------------------------------------------------------*/
#include "bsp_uart.h"
#include "hal_conf.h" // mm32g005

/* Exported constants --------------------------------------------------------*/
#define USART_PORT USART_TypeDef

#if UART_CHL1_ENABLE
#define UART1_PORT USART1
#define UART1_BAUD (115200U)
#define UART1_TX_BUF_SIZE (100U)
#define UART1_RX_BUF_SIZE (100)
#endif

#if UART_CHL2_ENABLE
#define UART2_PORT USART2
#define UART2_BAUD (115200U)
#define UART2_TX_BUF_SIZE (100U)
#define UART2_RX_BUF_SIZE (100)
#endif /* UART_CHL_2 */

#if UART_CHL3_ENABLE
#define UART3_PORT USART3
#define UART3_BAUD (115200U)
#define UART3_TX_BUF_SIZE (100U)
#define UART3_RX_BUF_SIZE (100)
#endif /* UART_CHL_3 */

/* Exported types ------------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/
#if UART_PRINTF_ENABLE
#define UART_PRINTF_PORT UART_CHL_1
#endif /* UART_PRINTF_ENABLE */

/* Exported variables --------------------------------------------------------*/
/* Exported functions --------------------------------------------------------*/

void _uart_port_hardware_init(void);
void _uart_port_enable_te_interrupt(USART_PORT *uart);
void _uart_port_disable_te_interrupt(USART_PORT *uart);
uint8_t _uart_port_te_is_active(USART_PORT *uart);

void _uart_port_enable_tc_interrupt(USART_PORT *uart);
void _uart_port_disable_tc_interrupt(USART_PORT *uart);
uint8_t _uart_port_tc_is_active(USART_PORT *uart);

void _uart_port_enable_rxne_interrupt(USART_PORT *uart);
uint8_t _uart_port_rxne_is_active(USART_PORT *uart);

uint8_t _uart_port_read_dr(USART_PORT *uart);
void _uart_port_write_dr(USART_PORT *uart, uint8_t data);

#endif /* _BSP_UART_PORT_H_ */
/********************************* END OF FILE ********************************/
