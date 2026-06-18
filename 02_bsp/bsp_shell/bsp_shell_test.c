/**
******************************************************************************
* @file    test.c
* @author  LQ
* @brief   &#&
*
******************************************************************************
*/
/* Includes ------------------------------------------------------------------*/

#include "drv.h"
#include "bsp_shell.h"
#include "bsp_uart/bsp_uart.h"
#include "bsp_led.h"

#if 1

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Exported functions --------------------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

void delay(uint32_t cnt)
{
    volatile uint32_t dummy = cnt;

    while (dummy--)
        ;
}

int32_t led_ctrl(int32_t argc, char **argv)
{
    volatile uint32_t ctrl = atoi(argv[1]);

    if (ctrl)
    {
        bsp_led_set(1);
    }
    else
    {
        bsp_led_set(0);
    }

    return 0;
}

int main(void)
{
    uint8_t cnt = 0;
    uint8_t buff[20];

    drv_init();
    bsp_led_init();
    bsp_uart_init();
    bsp_shell_init();

    while (1)
    {
        delay(100000);

        cnt = bsp_uart_receive_timeout(UART_CHL_1, buff, 20, 2);

        if (cnt > 0)
        {
            bsp_shell_process(buff, cnt);
            bsp_led_polling();
        }
    }
}

#endif

/********************************* END OF FILE ********************************/
