/** ******************************************************************************
 * @file    drv_uart_fifo.c
 * @author  LQ
 * @brief   UART interrupt + FIFO driver (V1.8 base).
 *          Supports up to 8 UART ports with software ring-buffer FIFOs.
 *          Each port is driven by its RXNE / TXE / TC interrupts.
 *          Enable individual ports with UARTx_FIFO_EN in drv_uart_fifo.h.
 *******************************************************************************
 */

#include <stdint.h>
#include "bsp_uart.h"
#include "bsp_uart_port_mm32g0005.h"

/* Private define ------------------------------------------------------------*/

// #define NULL (void *)0

/* Private types ------------------------------------------------------------*/
/** @brief UART FIFO device descriptor. */
typedef struct
{
    USART_PORT *uart;           /*!< Pointer to the HAL USART peripheral.          */
    uint8_t *tx_buf;            /*!< Transmit ring-buffer pointer.                 */
    uint8_t *rx_buf;            /*!< Receive  ring-buffer pointer.                 */
    uint16_t tx_buf_size;       /*!< Transmit buffer capacity in bytes.            */
    uint16_t rx_buf_size;       /*!< Receive  buffer capacity in bytes.            */
    volatile uint16_t tx_write; /*!< Tx ring-buffer write index.                   */
    volatile uint16_t tx_read;  /*!< Tx ring-buffer read  index.                   */
    volatile uint16_t tx_count; /*!< Number of bytes pending in Tx FIFO.           */
    volatile uint16_t rx_write; /*!< Rx ring-buffer write index.                   */
    volatile uint16_t rx_read;  /*!< Rx ring-buffer read  index.                   */
    volatile uint16_t rx_count; /*!< Number of unread bytes in Rx FIFO.            */
    uint8_t state;              /*!< Non-zero while a transmission is in progress. */
    uint8_t ticks;              /*!< ticks for receive timeout.*/
} uart_fifo_t;

/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/

#if UART_CHL1_ENABLE
static uart_fifo_t s_uart1;
static uint8_t s_tx_buf1[UART1_TX_BUF_SIZE]; /* UART2 transmit ring-buffer */
static uint8_t s_rx_buf1[UART1_RX_BUF_SIZE]; /* UART2 receive  ring-buffer */
#endif

#if UART_CHL2_ENABLE
static uart_fifo_t s_uart2;
static uint8_t s_tx_buf2[UART2_TX_BUF_SIZE]; /* UART2 transmit ring-buffer */
static uint8_t s_rx_buf2[UART2_RX_BUF_SIZE]; /* UART2 receive  ring-buffer */
#endif

#if UART_CHL3_ENABLE
static uart_fifo_t s_uart3;
static uint8_t s_tx_buf3[UART3_TX_BUF_SIZE]; /* UART2 transmit ring-buffer */
static uint8_t s_rx_buf3[UART3_RX_BUF_SIZE]; /* UART2 receive  ring-buffer */
#endif

/* Private function prototypes -----------------------------------------------*/

// static funciton prototypes for better code organization; not exposed in header since not needed by user.
static uart_fifo_t *uart_get_chl_handler(uart_chl_n UART_CHL_x);
static void uart_var_init(void);
static void uart_send(uart_fifo_t *uart, const uint8_t *buf, uint16_t len);
static void uart_irq(uart_fifo_t *uart);

/* Exported functions --------------------------------------------------------*/

void bsp_uart_init(void)
{
    uart_var_init();
    _uart_port_hardware_init();
}

uint8_t bsp_uart_receive(uart_chl_n UART_CHL_x, uint8_t *dest, uint8_t len)
{
    uart_fifo_t *p = uart_get_chl_handler(UART_CHL_x);

    if (p == NULL)
    {
        return 0;
    }
    if (p->rx_count == 0)
    {
        return 0;
    }

    len = (len > p->rx_count) ? p->rx_count : len;
    for (uint16_t i = 0; i < len; i++)
    {
        __disable_irq();
        *dest++ = p->rx_buf[p->rx_read];
        if (++p->rx_read >= p->rx_buf_size)
        {
            p->rx_read = 0;
        }
        p->rx_count--;
        __enable_irq();
    }

    p->state &= ~UART_STATE_RX;
    return len;
}

uint8_t bsp_uart_receive_timeout(uart_chl_n UART_CHL_x, uint8_t *dest, uint8_t len, uint8_t timeout_ticks)
{
    uint8_t cnt;
    uart_fifo_t *p = uart_get_chl_handler(UART_CHL_x);

    if (p == NULL)
    {
        return 0;
    }
    if (p->rx_count == 0)
    {
        p->ticks = 0;
        return 0;
    }

    if (++p->ticks < timeout_ticks)
    {
        return 0;
    }

    cnt = bsp_uart_receive(UART_CHL_x, dest, len);

    // Clear FIFO after reception
    p->rx_read = p->rx_write = p->rx_count = 0;

    return cnt;
}

uint8_t bsp_uart_read_state(uart_chl_n UART_CHL_x)
{
    uart_fifo_t *p = uart_get_chl_handler(UART_CHL_x);

    if (p == NULL)
    {
        return 0;
    }

    return p->state;
}

static uart_fifo_t *uart_get_chl_handler(uart_chl_n UART_CHL_x)
{

#if UART_CHL1_ENABLE
    if (UART_CHL_x == UART_CHL_1)
    {
        return &s_uart1;
    }
#endif

#if UART_CHL2_ENABLE
    if (UART_CHL_x == UART_CHL_2)
    {
        return &s_uart2;
    }
#endif

#if UART_CHL3_ENABLE
    if (UART_CHL_x == UART_CHL_3)
    {
        return &s_uart3;
    }
#endif

    return NULL;
}

/**
 * @brief  Initialise all enabled uart_fifo_t descriptors.
 *         Must be called before uart_hw_init().
 */
static void uart_var_init(void)
{

#if UART_CHL1_ENABLE
    s_uart1.uart = UART1_PORT;
    s_uart1.tx_buf = s_tx_buf1;
    s_uart1.rx_buf = s_rx_buf1;
    s_uart1.tx_buf_size = UART1_TX_BUF_SIZE;
    s_uart1.rx_buf_size = UART1_RX_BUF_SIZE;
    s_uart1.tx_write = 0;
    s_uart1.tx_read = 0;
    s_uart1.tx_count = 0;
    s_uart1.rx_write = 0;
    s_uart1.rx_read = 0;
    s_uart1.rx_count = 0;
#endif

#if UART_CHL2_ENABLE
    s_uart2.uart = UART2_PORT;
    s_uart2.tx_buf = s_tx_buf2;
    s_uart2.rx_buf = s_rx_buf2;
    s_uart2.tx_buf_size = UART2_TX_BUF_SIZE;
    s_uart2.rx_buf_size = UART2_RX_BUF_SIZE;
    s_uart2.tx_write = 0;
    s_uart2.tx_read = 0;
    s_uart2.tx_count = 0;
    s_uart2.rx_write = 0;
    s_uart2.rx_read = 0;
    s_uart2.rx_count = 0;
#endif

#if UART_CHL3_ENABLE
    s_uart3.uart = UART3_PORT;
    s_uart3.tx_buf = s_tx_buf3;
    s_uart3.rx_buf = s_rx_buf3;
    s_uart3.tx_buf_size = UART3_TX_BUF_SIZE;
    s_uart3.rx_buf_size = UART3_RX_BUF_SIZE;
    s_uart3.tx_write = 0;
    s_uart3.tx_read = 0;
    s_uart3.tx_count = 0;
    s_uart3.rx_write = 0;
    s_uart3.rx_read = 0;
    s_uart3.rx_count = 0;
#endif
}

/**
 * @brief  Write bytes into the Tx ring-buffer and enable the TXE interrupt.
 *         Blocks only when the buffer is completely full (waits for ISR drain).
 * @param  uart  UART descriptor.
 * @param  buf   Data to transmit.
 * @param  len   Number of bytes.
 */
static void uart_send(uart_fifo_t *uart, const uint8_t *buf, uint16_t len)
{
    uint16_t i;

    for (i = 0; i < len; i++)
    {
        /* Write byte into ring-buffer. */
        uart->tx_buf[uart->tx_write] = buf[i];
        __disable_irq();
        if (++uart->tx_write >= uart->tx_buf_size)
        {
            uart->tx_write = 0;
        }
        uart->tx_count++;
        __enable_irq();
    }

    // uart->uart->CR1 |= USART_CR1_TXEIE; /* Enable TXE interrupt. */
    uart->state |= UART_STATE_TX;
    _uart_port_enable_te_interrupt(uart->uart);
}

/**
 * @brief  Common UART interrupt handler (RXNE, TXE, TC).
 *         Called from each USARTx_IRQHandler below.
 * @param  uart  Descriptor for the port that triggered the interrupt.
 */
static void uart_irq(uart_fifo_t *uart)
{
    // uint32_t sr = READ_REG(uart->uart->SR);
    // uint32_t cr1 = READ_REG(uart->uart->CR1);

    /* RXNE: a byte has been received. */
    // if ((sr & USART_SR_RXNE) != RESET)

    if (_uart_port_rxne_is_active(uart->uart))
    {
        uart->state |= UART_STATE_RX;
        uint8_t ch = _uart_port_read_dr(uart->uart);
        uart->rx_buf[uart->rx_write] = ch;
        if (++uart->rx_write >= uart->rx_buf_size)
        {
            uart->rx_write = 0;
        }
        if (uart->rx_count < uart->rx_buf_size)
        {
            uart->rx_count++;
        }
    }

    /* TXE: transmit data register is empty. */
    if (_uart_port_te_is_active(uart->uart))
    {
        uart->state |= UART_STATE_TX;
        if (uart->tx_count == 0)
        {
            _uart_port_disable_te_interrupt(uart->uart);
            _uart_port_enable_tc_interrupt(uart->uart);
        }
        else
        {
            // uart->uart->DR = uart->tx_buf[uart->tx_read];
            _uart_port_write_dr(uart->uart, uart->tx_buf[uart->tx_read]);
            if (++uart->tx_read >= uart->tx_buf_size)
            {
                uart->tx_read = 0;
            }
            uart->tx_count--;
        }
    }

    /* TC: last stop bit has been shifted out. */
    // if (((sr & USART_SR_TC) != RESET) && ((cr1 & USART_CR1_TCIE) != RESET))
    if (_uart_port_tc_is_active(uart->uart))
    {
        uart->state &= ~UART_STATE_TX;
        if (uart->tx_count == 0)
        {
            // uart->uart->CR1 &= ~USART_CR1_TCIE;
            _uart_port_disable_tc_interrupt(uart->uart);
        }
        else
        {
            /* Should not normally occur; send one more byte. */
            _uart_port_write_dr(uart->uart, uart->tx_buf[uart->tx_read]);
            if (++uart->tx_read >= uart->tx_buf_size)
            {
                uart->tx_read = 0;
            }
            uart->tx_count--;
        }
    }
}

void bsp_uart_send(uart_chl_n UART_CHL_x, const uint8_t *src, uint8_t len)
{
    uart_fifo_t *p = uart_get_chl_handler(UART_CHL_x);
    if (p == NULL)
    {
        return;
    }

    uart_send(p, src, len);
}

/* UART interrupt service routines -------------------------------------------*/

#if UART_CHL1_ENABLE
void USART1_IRQHandler(void)
{
    uart_irq(&s_uart1);
}
#endif

#if UART_CHL2_ENABLE
void USART2_IRQHandler(void)
{
    uart_irq(&s_uart2);
}
#endif

#if UART_CHL3_ENABLE
void USART3_IRQHandler(void)
{
    uart_irq(&s_uart3);
}
#endif

/* stdio retarget ------------------------------------------------------------*/

/********************************* END OF FILE ********************************/
