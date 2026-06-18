/**
******************************************************************************
* @file    test.c
* @author  LQ
* @brief   &#&
*
******************************************************************************
*/
/* Includes ------------------------------------------------------------------*/
#include "hal_conf.h"
#include "drv_gpio.h"
#include "drv.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
#define PIN_GET_PORT(PIN_x) _pin_port[((PIN_x) >> 4) & 0x0f] // GPIOA, GPIOB, ...
#define PIN_GET_PIN(PIN_x) (1 << ((PIN_x) & 0x0f))           // GPIO_Pin_x

/* Exported variables --------------------------------------------------------*/

// 根据库函数的定义, 需要和.h中的顺序一致
GPIOMode_TypeDef _pin_mode[8] =
    {
        GPIO_Mode_AIN,
        GPIO_Mode_FLOATING,
        GPIO_Mode_IPD,
        GPIO_Mode_IPU,
        GPIO_Mode_Out_OD,
        GPIO_Mode_Out_PP,
        GPIO_Mode_AF_OD,
        GPIO_Mode_AF_PP,
};

GPIO_TypeDef *_pin_port[] =
    {
#ifdef PA
        GPIOA,
#endif
#ifdef PB
        GPIOB,
#endif
};

/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Exported functions --------------------------------------------------------*/

void pin_mode(uint8_t pin_x, pin_mode_e mode)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_TypeDef *port = PIN_GET_PORT(pin_x);
    GPIOMode_TypeDef pin_mode = _pin_mode[mode];
    uint16_t pin = PIN_GET_PIN(pin_x);

    GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.GPIO_Pin = pin;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_Middle;
    GPIO_InitStruct.GPIO_Mode = pin_mode;
    GPIO_Init(port, &GPIO_InitStruct);
}

void pin_write(uint8_t pin_x, uint8_t value)
{
    GPIO_TypeDef *port = PIN_GET_PORT(pin_x);
    uint16_t pin = PIN_GET_PIN(pin_x);

    if (value)
    {
        GPIO_SetBits(port, pin);
    }
    else
    {
        GPIO_ResetBits(port, pin);
    }
}

uint8_t pin_read(uint8_t pin_x)
{
    GPIO_TypeDef *port = PIN_GET_PORT(pin_x);
    uint16_t pin = PIN_GET_PIN(pin_x);

    return GPIO_ReadInputDataBit(port, pin);
}

void pin_toggle(uint8_t pin_x)
{
    GPIO_TypeDef *port = PIN_GET_PORT(pin_x);
    uint16_t pin = PIN_GET_PIN(pin_x);
    uint8_t value = GPIO_ReadInputDataBit(port, pin);

    if (!value)
    {
        GPIO_SetBits(port, pin);
    }
    else
    {
        GPIO_ResetBits(port, pin);
    }
}

void pin_init(uint8_t pin_x, pin_mode_e mode, uint8_t value)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_TypeDef *port = PIN_GET_PORT(pin_x);
    GPIOMode_TypeDef pin_mode = _pin_mode[mode];
    uint16_t pin = PIN_GET_PIN(pin_x);

#ifdef PA
    RCC_AHBPeriphClockCmd(RCC_AHBENR_GPIOA, ENABLE);
#endif

#ifdef PB
    RCC_AHBPeriphClockCmd(RCC_AHBENR_GPIOB, ENABLE);
#endif

    GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.GPIO_Pin = pin;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_Middle;
    GPIO_InitStruct.GPIO_Mode = pin_mode;
    GPIO_Init(port, &GPIO_InitStruct);

    if ((mode != PIN_MODE_OUT_OD) && (mode != PIN_MODE_OUT_OD))
    {
        return;
    }

    if (value)
    {
        GPIO_SetBits(port, pin);
    }
    else
    {
        GPIO_ResetBits(port, pin);
    }
}

/* Private functions ---------------------------------------------------------*/

/********************************* END OF FILE ********************************/
