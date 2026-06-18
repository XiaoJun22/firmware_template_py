/**
 ******************************************************************************
 * @file    drv_i2c_soft.c
 * @author  LQ
 * @brief   Software I2C (bit-bang) driver for MM32SPIN0230
 ******************************************************************************
 */
/* Includes ------------------------------------------------------------------*/
#include "drv.h"

/* Private define ------------------------------------------------------------*/

/* [PORTING BEGIN] Update this section when changing MCU or GPIO */
/* I2C pin assignment ¡ª adjust here to reroute the bus */
#define I2C_SCL_PORT GPIOB
#define I2C_SCL_PIN GPIO_Pin_6
#define I2C_SDA_PORT GPIOB
#define I2C_SDA_PIN GPIO_Pin_7

/* GPIO clock enable ¡ª update if SCL/SDA move to a different port */
#define I2C_GPIO_CLK_ENABLE() RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOB, ENABLE)

/* Half-period NOP-loop count (each iteration ¡Ö 4 cycles).
 * Formula: count = delay_us * (HCLK_MHz / 4)
 * Example: 5 ?s @ 60 MHz ¡ú 5 * 60 / 4 = 75 */
#define I2C_DELAY_COUNT 75U

/* ACK timeout loop count.
 * Formula: count = timeout_us * (HCLK_MHz / 4)
 * Example: 500 ?s @ 60 MHz ¡ú 500 * 60 / 4 = 7500 */
#define I2C_ACK_TIMEOUT_COUNT 7500U
/* [PORTING END] */

/* Private macro -------------------------------------------------------------*/
#define SCL_HIGH() GPIO_SetBits(I2C_SCL_PORT, I2C_SCL_PIN)
#define SCL_LOW() GPIO_ResetBits(I2C_SCL_PORT, I2C_SCL_PIN)
#define SCL_OUTPUT() i2c_gpio_set_od(I2C_SCL_PORT, I2C_SCL_PIN)

#define SDA_HIGH() GPIO_SetBits(I2C_SDA_PORT, I2C_SDA_PIN)
#define SDA_LOW() GPIO_ResetBits(I2C_SDA_PORT, I2C_SDA_PIN)
#define SDA_OUTPUT() i2c_gpio_set_od(I2C_SDA_PORT, I2C_SDA_PIN)
#define SDA_INPUT() i2c_gpio_set_ipu(I2C_SDA_PORT, I2C_SDA_PIN)
#define SDA_READ() GPIO_ReadInputDataBit(I2C_SDA_PORT, I2C_SDA_PIN)

/* Exported variables --------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
static void i2c_gpio_set_od(GPIO_TypeDef *port, uint16_t pin);
static void i2c_gpio_set_ipu(GPIO_TypeDef *port, uint16_t pin);
static void i2c_delay(void);
static uint8_t i2c_sda_read(void);

/* Private functions ---------------------------------------------------------*/

/**
 * @brief  Configure a GPIO pin as open-drain output (for SCL / SDA drive).
 */
static void i2c_gpio_set_od(GPIO_TypeDef *port, uint16_t pin)
{
    GPIO_InitTypeDef s;
    GPIO_StructInit(&s);
    s.GPIO_Pin = pin;
    s.GPIO_Speed = GPIO_Speed_High;
    s.GPIO_Mode = GPIO_Mode_Out_OD;
    GPIO_Init(port, &s);
}

/**
 * @brief  Configure a GPIO pin as input with pull-up (to sample SDA).
 */
static void i2c_gpio_set_ipu(GPIO_TypeDef *port, uint16_t pin)
{
    GPIO_InitTypeDef s;
    GPIO_StructInit(&s);
    s.GPIO_Pin = pin;
    s.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(port, &s);
}

/**
 * @brief  Busy-wait for one half-period using a calibrated NOP loop.
 */
static void i2c_delay(void)
{
    volatile uint32_t i = I2C_DELAY_COUNT;
    while (i-- > 0U)
    {
        __NOP();
    }
}

/**
 * @brief  Sample the SDA line.
 *         Briefly switches to input mode so the external pull-up / slave
 *         can drive the line, then restores open-drain output.
 * @retval Logical level of SDA (0 or 1).
 */
static uint8_t i2c_sda_read(void)
{
    uint8_t val;
    SDA_INPUT();
    val = SDA_READ();
    SDA_OUTPUT();
    return val;
}

/* Exported functions --------------------------------------------------------*/

/**
 * @brief  Initialize the software I2C GPIO pins.
 */
void drv_i2c_init(void)
{
    I2C_GPIO_CLK_ENABLE();
    SCL_OUTPUT();
    SDA_OUTPUT();
    SCL_HIGH();
    SDA_HIGH();
}

/**
 * @brief  Generate an I2C START condition on the bus.
 *         SDA falls while SCL is high.
 */
void i2c_start(void)
{
    SDA_HIGH();
    SCL_HIGH();
    i2c_delay();
    SDA_LOW(); /* SDA: high ¡ú low while SCL is high */
    i2c_delay();
    SCL_LOW(); /* pull SCL low to begin data phase */
    i2c_delay();
}

/**
 * @brief  Generate an I2C STOP condition on the bus.
 *         SDA rises while SCL is high.
 */
void i2c_stop(void)
{
    SDA_LOW();
    SCL_LOW();
    i2c_delay();
    SCL_HIGH();
    i2c_delay();
    SDA_HIGH(); /* SDA: low ¡ú high while SCL is high */
    i2c_delay();
}

/**
 * @brief  Send one byte over the I2C bus (MSB first).
 * @param  byte  Byte to send.
 */
void i2c_send_byte(uint8_t byte)
{
    uint8_t i;

    for (i = 0U; i < 8U; i++)
    {
        if (byte & 0x80U)
        {
            SDA_HIGH();
        }
        else
        {
            SDA_LOW();
        }
        byte <<= 1U;
        i2c_delay();
        SCL_HIGH();
        i2c_delay();
        SCL_LOW();
        i2c_delay();
    }
}

/**
 * @brief  Read one byte from the I2C bus (MSB first).
 * @retval Received byte.
 */
uint8_t i2c_read_byte(void)
{
    uint8_t i;
    uint8_t byte = 0U;

    SDA_HIGH(); /* release SDA so slave can drive it */

    for (i = 0U; i < 8U; i++)
    {
        SCL_HIGH();
        i2c_delay();
        byte <<= 1U;
        if (i2c_sda_read())
        {
            byte |= 0x01U;
        }
        SCL_LOW();
        i2c_delay();
    }

    return byte;
}

/**
 * @brief  Wait for an ACK from the slave.
 * @retval 0 = ACK received, 1 = timeout / NACK.
 */
uint8_t i2c_wait_ack(void)
{
    volatile uint32_t timeout = I2C_ACK_TIMEOUT_COUNT;

    SDA_HIGH(); /* release SDA */
    i2c_delay();
    SCL_HIGH();
    i2c_delay();

    while (i2c_sda_read())
    {
        if (--timeout == 0U)
        {
            SCL_LOW();
            return 1U; /* timeout ¡ª no ACK */
        }
    }

    SCL_LOW();
    return 0U; /* ACK received */
}

/**
 * @brief  Send an ACK to the slave (master acknowledges reception).
 */
void i2c_ack(void)
{
    SDA_LOW();
    i2c_delay();
    SCL_HIGH();
    i2c_delay();
    SCL_LOW();
    i2c_delay();
    SDA_HIGH();
}

/**
 * @brief  Send a NACK to the slave (master ends reception).
 */
void i2c_nack(void)
{
    SDA_HIGH();
    i2c_delay();
    SCL_HIGH();
    i2c_delay();
    SCL_LOW();
    i2c_delay();
}

/**
 * @brief  Probe the bus to check whether a device is present.
 * @param  addr  7-bit device address (without R/W bit).
 * @retval 0 = device found, 1 = no response.
 */
uint8_t i2c_check_device(uint8_t addr)
{
    uint8_t ret;

    i2c_start();
    i2c_send_byte((uint8_t)((addr << 1U) | 0x00U)); /* write direction */
    ret = i2c_wait_ack();
    i2c_stop();

    return ret; /* 0 = ACK ¡ú device present */
}

/********************************* END OF FILE ********************************/
