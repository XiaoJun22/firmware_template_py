/**
******************************************************************************
* @file    stm32f103_uart.c
* @author  LQ
* @brief   &#&
*
******************************************************************************
*/
/* Includes ------------------------------------------------------------------*/
#include "bsp_uart.h"
#include "bsp_uart_port.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
#if UART_CHL_1
#endif

#if UART_CHL_2
#define USART2_CLK_ENABLE() __HAL_RCC_USART2_CLK_ENABLE()

#define USART2_TX_GPIO_CLK_ENABLE() __HAL_RCC_GPIOA_CLK_ENABLE()
#define USART2_TX_GPIO_PORT GPIOA
#define USART2_TX_PIN GPIO_PIN_2
#define USART2_TX_AF GPIO_AF7_USART2

#define USART2_RX_GPIO_CLK_ENABLE() __HAL_RCC_GPIOA_CLK_ENABLE()
#define USART2_RX_GPIO_PORT GPIOA
#define USART2_RX_PIN GPIO_PIN_3
#define USART2_RX_AF GPIO_AF7_USART2
#endif

#if UART_CHL_3
#endif

/* Private macro -------------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Exported functions --------------------------------------------------------*/
void _uart_port_hardware_init(void)
{
#if UART_CHL_1
#endif

#if UART_CHL_2
    // clock, gpio, baudrate all configured in CubeMX-generated code; just need to enable the USART2 peripheral and its interrupts.
    LL_USART_EnableIT_RXNE(UART2_PORT);
    LL_USART_EnableIT_ERROR(UART2_PORT);
#endif

#if UART_CHL_3
#endif
}

// code for STM32F103
// te -------------------------------------------------------------------------
void _uart_port_enable_te_interrupt(USART_PORT *uart)
{
    uart->CR1 |= USART_CR1_TXEIE; /* Enable TXE interrupt. */
}

void _uart_port_disable_te_interrupt(USART_PORT *uart)
{
    uart->CR1 &= ~USART_CR1_TXEIE; /* Disable TXE interrupt. */
}

uint8_t _uart_port_te_is_active(USART_PORT *uart)
{
    return (uart->CR1 & USART_CR1_TXEIE) != 0 && (uart->SR & USART_SR_TXE) != 0;
}

// tc -------------------------------------------------------------------------
void _uart_port_enable_tc_interrupt(USART_PORT *uart)
{
    uart->CR1 |= USART_CR1_TCIE; /* Enable TC interrupt. */
}

void _uart_port_disable_tc_interrupt(USART_PORT *uart)
{
    uart->CR1 &= ~USART_CR1_TCIE; /* Disable TC interrupt. */
}

uint8_t _uart_port_tc_is_active(USART_PORT *uart)
{
    return (uart->CR1 & USART_CR1_TCIE) != 0 && (uart->SR & USART_SR_TC) != 0;
}

// rx -------------------------------------------------------------------------
void _uart_port_enable_rxne_interrupt(USART_PORT *uart)
{
    uart->CR1 |= USART_CR1_RXNEIE; /* Enable RXNE interrupt. */
}

uint8_t _uart_port_rxne_is_active(USART_PORT *uart)
{
    return (uart->SR & USART_SR_RXNE) != 0;
}

// rx -------------------------------------------------------------------------
uint8_t _uart_port_read_dr(USART_PORT *uart)
{
    return (uint8_t)uart->DR; /* Read byte from data register. */
}

void _uart_port_write_dr(USART_PORT *uart, uint8_t data)
{
    uart->DR = data; /* Write byte to data register. */
}

/* Private functions ---------------------------------------------------------*/

#if UART_PRINTF_ENABLE

#include "stdio.h"
/**
 * @brief Redirect printf() to COM1.
 */
int fputc(int ch, FILE *f)
{
    // bsp_uart_send_char(UART_CHL_2, (uint8_t)ch);
    bsp_uart_send(UART_CHL_2, (uint8_t *)&ch, 1);
    return ch;
}

#endif /* UART_PRINTF_ENABLE */

/********************************* END OF FILE ********************************/
