/**
******************************************************************************
* @file    bsp_shell.h
* @author  LQ (ported from lwshell by Tilen MAJERLE)
* @brief   Lightweight shell for embedded systems
*
*          Ported from lwshell v1.2.0 (MIT License)
*          Only dynamic commands + listcmd mode enabled.
*          shell_t is fully private to bsp_shell.c; users only see void*.
******************************************************************************
*/
#ifndef _BSP_SHELL_H_
#define _BSP_SHELL_H_

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

/* Exported constants --------------------------------------------------------*/
/* Exported types ------------------------------------------------------------*/
/** Command function prototype: returns 0 on success, non-zero on failure */
typedef int32_t (*shell_program_t)(int32_t argc, char **argv);

/* Exported functions --------------------------------------------------------*/

void bsp_shell_init(void);

int8_t bsp_shell_register(const char *cmd_name, shell_program_t cmd_fn, const char *desc);

void bsp_shell_process(const void *data, size_t len);

#endif /* _BSP_SHELL_H_ */
