/**
******************************************************************************
* @file    log.h
* @brief   Lightweight debug logging macros
*
*          Provides five log levels: LOG_E / LOG_W / LOG_I / LOG_D / LOG_RAW.
*          Output backend is selectable: SEGGER RTT or UART.
*          All macros expand to nothing when LOG_ENABLE = 0.
******************************************************************************
*/
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef _LOG_H_
#define _LOG_H_

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include <stdio.h>

/* ---- [BEGIN REGION] PORTABLE ---- */

#define LOG_ENABLE 0

#if LOG_ENABLE             // For ease of management, the definitions are placed in ctrl_config.h. When you need to use the logging function, please define LOG_ENABLE in ctrl_config.h.
#define LOG_MODE_SELECT 1  /*!< 0: SEGGER RTT           1: UART               */
#define LOG_COLOR_ENABLE 1 /*!< 0: no color             1: ANSI color output  */

/* ---- [END REGION] PORTABLE ---- */

/* Exported constants --------------------------------------------------------*/

/* Log levels */
#define DBG_ERROR 0   /*!< Error:   non-recoverable fault          */
#define DBG_WARNING 1 /*!< Warning: abnormal condition             */
#define DBG_INFO 2    /*!< Info:    key runtime status             */
#define DBG_LOG 3     /*!< Debug:   verbose trace                  */

/* Active level 3 only messages at or below this level are printed */
#define DBG_LEVEL DBG_LOG

/* Exported macro ------------------------------------------------------------*/

/* --------------------------------------------------------------------------
 * Output backend: LOG_OUTPUT(fmt, ...)
 * --------------------------------------------------------------------------*/
#if (LOG_MODE_SELECT == 1) /* UART */

#define LOG_OUTPUT(fmt, ...) printf(fmt, ##__VA_ARGS__)

#else /* SEGGER RTT (default) */

#include "log/SEGGER_RTT/SEGGER_RTT.h"
#define LOG_OUTPUT(fmt, ...) SEGGER_RTT_printf(0, fmt, ##__VA_ARGS__)

#endif /* LOG_MODE_SELECT */

/* --------------------------------------------------------------------------
 * Color helper macros (active only when DBG_COLOR is defined)
 * --------------------------------------------------------------------------*/
#if (LOG_COLOR_ENABLE == 1)
/*
 * ANSI foreground color codes:
 *   BLACK=30  RED=31  GREEN=32  YELLOW=33
 *   BLUE=34   PURPLE=35  CYAN=36  WHITE=37
 */
#define _DBG_COLOR(n) LOG_OUTPUT("\033[" #n "m")
#define _DBG_LOG_HDR(lvl, color_n) LOG_OUTPUT("\033[" #color_n "m[" lvl "] ")
#define _DBG_LOG_X_END LOG_OUTPUT("\033[0m\n")
#else
#define _DBG_COLOR(n)
#define _DBG_LOG_HDR(lvl, color_n) LOG_OUTPUT("[" lvl "] ")
#define _DBG_LOG_X_END LOG_OUTPUT("\n")
#endif /* DBG_COLOR */

/* --------------------------------------------------------------------------
 * Internal helper macros
 * --------------------------------------------------------------------------*/
/** Print current function name and line number (DBG_LOG level only) */
#define dbg_here                                             \
    if ((DBG_LEVEL) <= DBG_LOG)                              \
    {                                                        \
        LOG_OUTPUT(" Here %s:%d\n", __FUNCTION__, __LINE__); \
    }

/** Single-line output with level prefix */
#define dbg_log_line(lvl, color_n, fmt, ...) \
    do                                       \
    {                                        \
        _DBG_LOG_HDR(lvl, color_n);          \
        LOG_OUTPUT(fmt, ##__VA_ARGS__);      \
        _DBG_LOG_X_END;                      \
    } while (0)

/** Raw output with no prefix */
#define dbg_raw(...) LOG_OUTPUT(__VA_ARGS__)

/* --------------------------------------------------------------------------
 * Public log macros
 * --------------------------------------------------------------------------*/
#if (DBG_LEVEL >= DBG_LOG)
#define LOG_D(fmt, ...) dbg_log_line("D", 0, fmt, ##__VA_ARGS__)
#else
#define LOG_D(...)
#endif

#if (DBG_LEVEL >= DBG_INFO)
#define LOG_I(fmt, ...) dbg_log_line("I", 32, fmt, ##__VA_ARGS__)
#else
#define LOG_I(...)
#endif

#if (DBG_LEVEL >= DBG_WARNING)
#define LOG_W(fmt, ...) dbg_log_line("W", 33, fmt, ##__VA_ARGS__)
#else
#define LOG_W(...)
#endif

#if (DBG_LEVEL >= DBG_ERROR)
#define LOG_E(fmt, ...) dbg_log_line("E", 31, fmt, ##__VA_ARGS__)
#else
#define LOG_E(...)
#endif

#define LOG_RAW(fmt, ...) dbg_raw(fmt, ##__VA_ARGS__)

#else /* LOG_ENABLE == 0 -- all macros expand to nothing */

#define dbg_log(level, fmt, ...)
#define dbg_log_line(lvl, color_n, fmt, ...)
#define dbg_raw(...)
#define LOG_D(...)
#define LOG_I(...)
#define LOG_W(...)
#define LOG_E(...)
#define LOG_RAW(...)

#endif /* LOG_ENABLE */

#endif /* _LOG_H_ */

/********************************* END OF FILE ********************************/
