/**
******************************************************************************
* @file    test.h
* @author  LQ
* @brief   &#&
*
******************************************************************************
*/
/**
 * @brief  MM32G0005 Pin Definition Table (Table 4-1)
 *
 *  Removed: Type, I/O level, Main function, Multiplex function
 *  Source: DS_MM32G0005_V0.96, Section 4.2
 *
 *  +---------+--------+-------+-------+---------+---------------+------------------------+
 *  | TSSOP24 | SSOP24 | QFN24 | QFN20 | TSSOP20 | Pin Name      | Additional Function    |
 *  +---------+--------+-------+-------+---------+---------------+------------------------+
 *  |    1    |   21   |   1   |   18  |    1    | PA11          | ADC1_IN4               |
 *  |    2    |   22   |   2   |   19  |    2    | PA12          | ADC1_IN3, COMP1_IN, M3 |
 *  |    3    |   23   |   3   |   20  |    3    | PA3           | ADC1_IN2, COMP1_IN, M0 |
 *  |    4    |   24   |   4   |   -   |    -    | PB4           | ADC1_IN10, COMP1_IN,P1 |
 *  |    5    |    1   |   5   |   -   |    -    | PB5           | ADC1_IN11, COMP1_IN,P2 |
 *  |    6    |    2   |   6   |   1   |    4    | PA14 (NRST)   | -                      |
 *  |    7    |    3   |   7   |   2   |    5    | PB0 / OSCIN   | ADC1_IN1               |
 *  |    8    |    4   |   8   |   3   |    6    | PB1           | ADC1_IN0               |
 *  |    9    |    5   |   9   |   4   |    7    | VSS           | -                      |
 *  |   10    |    6   |  10   |   5   |    8    | PA1           | COMP1_IN, P3           |
 *  |   11    |    7   |  11   |   6   |    9    | VDD           | -                      |
 *  |   12    |    8   |  12   |   7   |   10    | PA0           | -                      |
 *  |   13    |    9   |  13   |   8   |   11    | PA4           | COMP1_IN, M2           |
 *  |   14    |   10   |  14   |   9   |   12    | PA5           | -                      |
 *  |   15    |   11   |  15   |   10  |   13    | PA6           | -                      |
 *  |   16    |   12   |  16   |   11  |   14    | PA7           | ADC1_IN7               |
 *  |   17    |   13   |  17   |   12  |   15    | PA8           | -                      |
 *  |   18    |   14   |  18   |   13  |   16    | PA9           | -                      |
 *  |   19    |   15   |  19   |   14  |   17    | PA10          | -                      |
 *  |   20    |   16   |  20   |   -   |    -    | PB2           | ADC1_IN8, COMP1_IN, M1 |
 *  |   21    |   17   |  21   |   15  |   18    | PA13          | -                      |
 *  |   22    |   18   |  22   |   -   |    -    | PB3           | ADC1_IN9, COMP1_IN, P0 |
 *  |   23    |   19   |  23   |   16  |   19    | PA15          | ADC1_IN6               |
 *  |   24    |   20   |  24   |   17  |   20    | PA2           | ADC1_IN5               |
 *  +---------+--------+-------+-------+---------+---------------+------------------------+
 *
 */
/**
 * @brief  MM32G0005 GPIO Alternate Function (AF) Mapping Table
 *
 *  Table 4-2  PA Pin Alternate Function AF0-AF5
 *  +------+--------------+--------------+--------------+--------------+--------------+--------------+
 *  | pin  | AF0          | AF1          | AF2          | AF3          | AF4          | AF5          |
 *  +------+--------------+--------------+--------------+--------------+--------------+--------------+
 *  | PA0  | SPI1_NSS     | USART1_RX    | TIM1_CH3N    | I2C1_SCL     | TIM3_CH3     | COMP1_OUT    |
 *  | PA1  | -            | USART1_SCK   | USART2_TX    | I2C1_SDA     | SPI1_MOSI    | -            |
 *  | PA2  | USART2_NCTS  | -            | TIM1_CH2N    | SPI1_MISO    | TIM3_CH2     | -            |
 *  | PA3  | -            | USART1_RX    | USART2_SCK   | -            | SPI1_NSS     | -            |
 *  | PA4  | -            | TIM1_CH4     | TIM1_BKIN    | I2C1_SDA     | TIM3_CH4     | -            |
 *  | PA5  | SPI1_SCK     | TIM1_CH1N    | -            | I2C1_SCL     | -            | -            |
 *  | PA6  | SPI1_MOSI    | TIM1_CH1     | TIM1_CH1N    | SPI1_MISO    | TIM1_CH3     | -            |
 *  | PA7  | SPI1_MISO    | TIM1_CH1N    | TIM1_CH2N    | MCO          | TIM1_CH4     | -            |
 *  | PA8  | SPI1_SCK     | TIM1_CH2     | -            | I2C1_SDA     | TIM3_CH1     | -            |
 *  | PA9  | SPI1_MOSI    | TIM1_CH2N    | TIM1_CH1     | TIM14_CH1    | TIM1_CH3N    | -            |
 *  | PA10 | SPI1_MISO    | TIM1_CH3     | TIM1_CH2     | MCO          | USART1_TX    | -            |
 *  | PA11 | USART2_NRTS  | USART1_SCK   | TIM1_CH2     | TIM14_CH1    | TIM3_CH1     | -            |
 *  | PA12 | -            | USART1_TX    | -            | -            | -            | -            |
 *  | PA13 | SWDIO        | USART1_RX    | USART2_RX    | I2C1_SCL     | SPI1_MISO    | -            |
 *  | PA14 | SWCLK        | USART1_TX    | USART2_TX    | -            | SPI1_SCK     | -            |
 *  | PA15 | SPI1_NSS     | TIM1_CH3N    | -            | SPI1_MOSI    | TIM3_CH3     | -            |
 *  +------+--------------+--------------+--------------+--------------+--------------+--------------+
 *
 *  Table 4-3  PB Pin Alternate Function AF0-AF5
 *  +------+--------------+--------------+--------------+--------------+--------------+--------------+
 *  | pin  | AF0          | AF1          | AF2          | AF3          | AF4          | AF5          |
 *  +------+--------------+--------------+--------------+--------------+--------------+--------------+
 *  | PB0  | -            | USART2_SCK   | TIM14_CH1    | USART1_NCTS  | SPI1_NSS     | -            |
 *  | PB1  | -            | -            | USART2_RX    | USART1_NRTS  | -            | -            |
 *  | PB2  | USART1_TX    | SPI1_NSS     | I2C1_SCL     | -            | TIM3_CH1     | -            |
 *  | PB3  | USART1_RX    | SPI1_SCK     | I2C1_SDA     | -            | TIM3_CH2     | -            |
 *  | PB4  | I2C1_SDA     | SPI1_MOSI    | USART2_RX    | -            | TIM3_CH3     | -            |
 *  | PB5  | I2C1_SCL     | SPI1_MISO    | USART2_TX    | -            | TIM3_CH4     | -            |
 *  +------+--------------+--------------+--------------+--------------+--------------+--------------+
 *
 *  Source: DS_MM32G0005_V0.96, Section 4.2
 */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef _DRV_GPIO_H_
#define _DRV_GPIO_H_
/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/* Exported constants --------------------------------------------------------*/
#define PA 0
#define PB 1

#define _PIN(PORT, PIN) ((PORT << 4) | PIN)
#define PA0 _PIN(PA, 0)
#define PA1 _PIN(PA, 1)
#define PA2 _PIN(PA, 2)
#define PA3 _PIN(PA, 3)
#define PA4 _PIN(PA, 4)
#define PA5 _PIN(PA, 5)
#define PA6 _PIN(PA, 6)
#define PA7 _PIN(PA, 7)
#define PA8 _PIN(PA, 8)
#define PA9 _PIN(PA, 9)
#define PA10 _PIN(PA, 10)
#define PA11 _PIN(PA, 11)
#define PA12 _PIN(PA, 12)
#define PA13 _PIN(PA, 13)
#define PA14 _PIN(PA, 14)
#define PA15 _PIN(PA, 15)

#define PB0 _PIN(PB, 0)
#define PB1 _PIN(PB, 1)

/* Exported types ------------------------------------------------------------*/
typedef enum
{
    PIN_MODE_AIN,
    PIN_MODE_FLOATING,
    PIN_MODE_IPD,
    PIN_MODE_IPU,
    PIN_MODE_OUT_OD,
    PIN_MODE_OUT_PP,
    PIN_MODE_AF_OD,
    PIN_MODE_AF_PP,
} pin_mode_e;

/* Exported macro ------------------------------------------------------------*/

/* Exported variables --------------------------------------------------------*/
/* Exported functions --------------------------------------------------------*/

void pin_init(uint8_t pin_x, pin_mode_e mode, uint8_t value);

void pin_mode(uint8_t pin_x, pin_mode_e mode);

void pin_write(uint8_t pin_x, uint8_t value);

void pin_toggle(uint8_t pin_x);

uint8_t pin_read(uint8_t pin_x);

#endif /* _DRV_GPIO_H_ */
/********************************* END OF FILE ********************************/
