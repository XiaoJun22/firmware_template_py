/**
******************************************************************************
* @file    bsp_eeprom_port.h
* @author  LQ
* @brief   EEPROM emulation port layer header.
*
******************************************************************************
*/
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef _BSP_EEPROM_PORT_H_
#define _BSP_EEPROM_PORT_H_
/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/* Exported constants --------------------------------------------------------*/
// MM32G005
// eeprom size = MCU_FLASH_PAGE_SIZE/4-2 (uint16_t)
#define MCU_FLASH_BASE_ADDR (0x8000000u)
#define MCU_FLASH_SIZE (0x10000)    /*!< Flash size: 64KB */
#define MCU_FLASH_PAGE_SIZE (0x400) /*!< Flash page size: 1KB              */

/* Exported types ------------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
/* Exported functions --------------------------------------------------------*/

// 0: success, 1: error
uint8_t _eeprom_port_erase_page(uint32_t addr);

// read 32-bit word from flash memory
uint32_t _eeprom_port_read_word(uint32_t addr);

// 0: success, 1: error
uint8_t _eeprom_port_program_word(uint32_t addr, uint32_t data);

#endif /* _BSP_EEPROM_PORT_H_ */

/********************************* END OF FILE ********************************/
