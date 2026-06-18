/**
******************************************************************************
* @file    test.h
* @author  LQ
* @brief   &#&
*
******************************************************************************
*/
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef _BSP_SHELL_PORT_H_
#define _BSP_SHELL_PORT_H_
/* Includes ------------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/** Maximum number of registered commands */
#define CONFIG_SHELL_MAX_COMMANDS 10

/** Maximum input buffer length (chars) */
#define CONFIG_SHELL_MAX_INPUT 48

/** Maximum command arguments (including command name) */
#define CONFIG_SHELL_MAX_COMMAND_ARGS 4

/* Exported types ------------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/

#define SHELL_OUT printf

/* Exported variables --------------------------------------------------------*/
/* Exported functions --------------------------------------------------------*/
void _shell_port_init(void);

#endif /* _BSP_SHELL_PORT_H_ */
/********************************* END OF FILE ********************************/
