/**
******************************************************************************
* @file    bsp_eeprom.h
* @author  LQ
* @brief   EEPROM emulation header (flash based).
*
******************************************************************************
*/
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef _BSP_EEPROM_H_
#define _BSP_EEPROM_H_
/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include "bsp_eeprom_port_mm32g0005.h"

/* Exported constants --------------------------------------------------------*/
/* Exported types ------------------------------------------------------------*/

/**
 * @brief EEPROM Emulation status
 */
typedef enum
{
    EEPROM_STATE_PAGE0_ACTIVE = 0,
    EEPROM_STATE_PAGE1_ACTIVE = 1,
    EEPROM_STATE_NO_ACTIVE_PAGE = 2,
    EEPROM_STATE_FLASH_ERROR = 3,
    EEPROM_STATE_PAGE_FULL = 4,
    EEPROM_STATE_DATA_NOT_FOUND = 5,
    EEPROM_STATE_OPERATION_FAIL = 6,
    EEPROM_STATE_OPERATION_OK = 7
} eeprom_state_e;

/* Exported macro ------------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
/* Exported functions --------------------------------------------------------*/

eeprom_state_e bsp_eeprom_init(void);
eeprom_state_e bsp_eeprom_read(uint16_t data_addr, uint16_t *data);
eeprom_state_e bsp_eeprom_write(uint16_t data_addr, uint16_t data);
eeprom_state_e bsp_eeprom_erase(void);

#endif /* _BSP_EEPROM_H_ */

/********************************* END OF FILE ********************************/
