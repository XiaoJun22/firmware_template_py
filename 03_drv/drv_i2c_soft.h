/**
 ******************************************************************************
 * @file    drv_i2c_soft.h
 * @author  LQ
 * @brief   Software I2C (bit-bang) driver
 ******************************************************************************
 */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef _DRV_I2C_SOFT_H_
#define _DRV_I2C_SOFT_H_

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/* Exported constants --------------------------------------------------------*/
/* Exported types ------------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
/* Exported functions --------------------------------------------------------*/

/**
 * @brief  Initialize the software I2C GPIO pins.
 */
void drv_i2c_init(void);

/**
 * @brief  Generate an I2C START condition on the bus.
 */
void i2c_start(void);

/**
 * @brief  Generate an I2C STOP condition on the bus.
 */
void i2c_stop(void);

/**
 * @brief  Send one byte over the I2C bus.
 * @param  byte  Byte to send.
 */
void i2c_send_byte(uint8_t byte);

/**
 * @brief  Read one byte from the I2C bus.
 * @retval Received byte.
 */
uint8_t i2c_read_byte(void);

/**
 * @brief  Wait for an ACK from the slave.
 * @retval 0 = ACK received, 1 = timeout / NACK.
 */
uint8_t i2c_wait_ack(void);

/**
 * @brief  Send an ACK to the slave (master acknowledges reception).
 */
void i2c_ack(void);

/**
 * @brief  Send a NACK to the slave (master ends reception).
 */
void i2c_nack(void);

/**
 * @brief  Probe the bus to check whether a device is present.
 * @param  addr  7-bit device address (without R/W bit).
 * @retval 0 = device found, 1 = no response.
 */
uint8_t i2c_check_device(uint8_t addr);

#endif /* _DRV_I2C_SOFT_H_ */
/********************************* END OF FILE ********************************/
