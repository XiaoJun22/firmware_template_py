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
#include "bsp_uart_port_mm32g0005.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
#if UART_CHL1_ENABLE
#define USART1_CLK_ENABLE()         //__HAL_RCC_USART1_CLK_ENABLE()
#define USART1_TX_GPIO_CLK_ENABLE() //__HAL_RCC_GPIOA_CLK_ENABLE()
#define USART1_TX_GPIO_PORT GPIOA
#define USART1_TX_PIN GPIO_Pin_12
#define USART1_TX_AF GPIO_AF_1
#define USART1_TX_SRC GPIO_PinSource12

#define USART1_RX_GPIO_CLK_ENABLE() //__HAL_RCC_GPIOA_CLK_ENABLE()
#define USART1_RX_GPIO_PORT GPIOA
#define USART1_RX_PIN GPIO_Pin_3
#define USART1_RX_AF GPIO_AF_1
#define USART1_RX_SRC GPIO_PinSource3

#endif

#if UART_CHL2_ENABLE

#endif

#if UART_CHL3_ENABLE
#endif

/* Private macro -------------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
void USART1_Configure(uint32_t Baudrate)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    NVIC_InitTypeDef NVIC_InitStruct;
    USART_InitTypeDef USART_InitStruct;

    NVIC_InitStruct.NVIC_IRQChannel = USART1_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPriority = 3;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);

    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOA, ENABLE);
    // RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOB, ENABLE);

    GPIO_PinAFConfig(USART1_TX_GPIO_PORT, USART1_TX_SRC, USART1_TX_AF); // TX
    GPIO_PinAFConfig(USART1_RX_GPIO_PORT, USART1_RX_SRC, USART1_RX_AF); // TX

    GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.GPIO_Pin = USART1_TX_PIN;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_High;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(USART1_TX_GPIO_PORT, &GPIO_InitStruct);

    GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.GPIO_Pin = USART1_RX_PIN;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_High;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(USART1_RX_GPIO_PORT, &GPIO_InitStruct);

    RCC_APB1PeriphClockCmd(RCC_APB1ENR_USART1, ENABLE);

    USART_StructInit(&USART_InitStruct);
    USART_InitStruct.USART_BaudRate = Baudrate;
    USART_InitStruct.USART_WordLength = USART_WordLength_8b;
    USART_InitStruct.USART_StopBits = USART_StopBits_1;
    USART_InitStruct.USART_Parity = USART_Parity_No;
    USART_InitStruct.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(USART1, &USART_InitStruct);

    // USART_ITConfig(USART1, USART_IT_PE, ENABLE);
    // USART_ITConfig(USART1, USART_IT_ERR, ENABLE);
    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);

    USART_Cmd(USART1, ENABLE);
}

/* Exported functions --------------------------------------------------------*/
void _uart_port_hardware_init(void)
{
#if UART_CHL1_ENABLE
    USART1_Configure(UART1_BAUD);
#endif

#if UART_CHL2_ENABLE
#endif

#if UART_CHL3_ENABLE
#endif
}

// code for STM32F103
// te -------------------------------------------------------------------------
void _uart_port_enable_te_interrupt(USART_PORT *uart)
{
    // uart->CR1 |= USART_CR1_TXEIE; /* Enable TXE interrupt. */
    uart->CR1 |= USART_IT_TXE;
}

void _uart_port_disable_te_interrupt(USART_PORT *uart)
{
    // uart->CR1 &= ~USART_CR1_TXEIE; /* Disable TXE interrupt. */
    // USART_ITConfig(uart, USART_IT_TXE, DISABLE);
    uart->CR1 &= ~USART_IT_TXE;
}

uint8_t _uart_port_te_is_active(USART_PORT *uart)
{
    // return (uart->CR1 & USART_CR1_TXEIE) != 0 && (uart->SR & USART_SR_TXE) != 0;
    return ((uart->CR1 & USART_IT_TXE) && (uart->SR & USART_SR_TXE));
}

// tc -------------------------------------------------------------------------
void _uart_port_enable_tc_interrupt(USART_PORT *uart)
{
    // uart->CR1 |= USART_CR1_TCIE; /* Enable TC interrupt. */
    uart->CR1 |= USART_IT_TC;
}

void _uart_port_disable_tc_interrupt(USART_PORT *uart)
{
    // uart->CR1 &= ~USART_CR1_TCIE; /* Disable TC interrupt. */
    uart->CR1 &= ~USART_IT_TC;
}
uint8_t _uart_port_tc_is_active(USART_PORT *uart)
{
    // return (uart->CR1 & USART_CR1_TCIE) != 0 && (uart->SR & USART_SR_TC) != 0;
    return ((uart->CR1 & USART_IT_TC) && (uart->SR & USART_SR_TC));
}
// rx -------------------------------------------------------------------------
void _uart_port_enable_rxne_interrupt(USART_PORT *uart)
{
    // uart->CR1 |= USART_CR1_RXNEIE; /* Enable RXNE interrupt. */
    uart->CR1 |= USART_IT_RXNE;
}

void _uart_port_disable_rxne_interrupt(USART_PORT *uart)
{
    // uart->CR1 &= ~USART_CR1_RXNEIE; /* Disable RXNE interrupt. */
    uart->CR1 &= ~USART_IT_RXNE;
}

uint8_t _uart_port_rxne_is_active(USART_PORT *uart)
{
    // return (uart->SR & USART_SR_RXNE) != 0;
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
    bsp_uart_send(UART_PRINTF_PORT, (uint8_t *)&ch, 1);
    return ch;
}

#endif /* UART_PRINTF_ENABLE */

/********************************* END OF FILE ********************************/
