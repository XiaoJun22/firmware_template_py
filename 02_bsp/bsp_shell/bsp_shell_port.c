/**
******************************************************************************
* @file    test.c
* @author  LQ
* @brief   &#&
*
******************************************************************************
*/
/* Includes ------------------------------------------------------------------*/
#include "bsp_shell.h"
#include "bsp_shell_port.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
int32_t _shell_port_cmd_test(int32_t argc, char **argv)
{
    for (int32_t i = 1; i < argc; i++)
    {
        if (i > 1)
        {
            SHELL_OUT(" ");
        }

        SHELL_OUT(argv[i]);
    }

    SHELL_OUT("\r\n");
    return 0;
}

int32_t _shell_led_ctrl_test(int32_t argc, char **argv)
{
    volatile uint32_t ctrl = atoi(argv[1]);

    if (ctrl)
    {
        // LL_GPIO_ResetOutputPin(LD2_GPIO_Port, LD2_Pin);
    }
    else
    {
        // LL_GPIO_SetOutputPin(LD2_GPIO_Port, LD2_Pin);
    }

    return 0;
}

/* Exported functions --------------------------------------------------------*/

extern int32_t led_ctrl(int32_t argc, char **argv);

void _shell_port_init(void)
{
    bsp_shell_register("cmd_test", _shell_port_cmd_test, "test command");
    bsp_shell_register("led", led_ctrl, "led 0/1");
}

/* Private functions ---------------------------------------------------------*/

/********************************* END OF FILE ********************************/
