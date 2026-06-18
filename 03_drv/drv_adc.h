/**
******************************************************************************
* @file    drv_adc.h
* @author  LQ
* @brief   ADC driver header file
*
******************************************************************************
*/

/**
 * @brief  MM32G0005 ADC Channel Pin Mapping
 *
 *  Extracted from Table 4-1 (Pin Definition), DS_MM32G0005_V0.96
 *  +-----------+----------+---------+---------------------------+
 *  | ADC Channel | Pin    | TSSOP20 | Shared Functions          |
 *  +-----------+----------+---------+---------------------------+
 *  | ADC1_IN0  | PB1      |    6    | -                         |
 *  | ADC1_IN1  | PB0      |    5    | OSCIN                     |
 *  | ADC1_IN2  | PA3      |    3    | COMP1_IN, M0              |
 *  | ADC1_IN3  | PA12     |    2    | COMP1_IN, M3              |
 *  | ADC1_IN4  | PA11     |    1    | -                         |
 *  | ADC1_IN5  | PA2      |   20    | -                         |
 *  | ADC1_IN6  | PA15     |   19    | -                         |
 *  | ADC1_IN7  | PA7      |   14    | -                         |
 *  | ADC1_IN8  | PB2      |   -     | COMP1_IN, M1 (QFN24/SSOP24/TSSOP24 only) |
 *  | ADC1_IN9  | PB3      |   -     | COMP1_IN, P0 (QFN24/SSOP24/TSSOP24 only) |
 *  | ADC1_IN10 | PB4      |   -     | COMP1_IN, P1 (QFN24/SSOP24/TSSOP24 only) |
 *  | ADC1_IN11 | PB5      |   -     | COMP1_IN, P2 (QFN24/SSOP24/TSSOP24 only) |
 *  +-----------+----------+---------+---------------------------+
 *
 */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef _DRV_ADC_H_
#define _DRV_ADC_H_
/* Includes ------------------------------------------------------------------*/

#include <stdint.h>

/* Exported constants --------------------------------------------------------*/

/* ---- [BEGIN REGION] ADC select portable ---- */
#define ADC_CHL0_ENABLE 0
#define ADC_CHL1_ENABLE 0
#define ADC_CHL2_ENABLE 0
#define ADC_CHL3_ENABLE 0
#define ADC_CHL4_ENABLE 0
#define ADC_CHL5_ENABLE 1
#define ADC_CHL6_ENABLE 1
#define ADC_CHL7_ENABLE 0
#define ADC_CHL8_ENABLE 0
#define ADC_CHL9_ENABLE 0
#define ADC_CHL10_ENABLE 0
#define ADC_CHL11_ENABLE 0

/* ---- [END REGION] ADC select portable ---- */

/* Exported types ------------------------------------------------------------*/
typedef enum
{
#if ADC_CHL0_ENABLE
    ADC_CHL0,
#endif

#if ADC_CHL1_ENABLE
    ADC_CHL1,
#endif

#if ADC_CHL2_ENABLE
    ADC_CHL2,
#endif

#if ADC_CHL3_ENABLE
    ADC_CHL3,
#endif

#if ADC_CHL4_ENABLE
    ADC_CHL4,
#endif

#if ADC_CHL5_ENABLE
    ADC_CHL5,
#endif

#if ADC_CHL6_ENABLE
    ADC_CHL6,
#endif

#if ADC_CHL7_ENABLE
    ADC_CHL7,
#endif

#if ADC_CHL8_ENABLE
    ADC_CHL8,
#endif

#if ADC_CHL9_ENABLE
    ADC_CHL9,
#endif

#if ADC_CHL10_ENABLE
    ADC_CHL10,
#endif

#if ADC_CHL11_ENABLE
    ADC_CHL11,
#endif

    ADC_CHL_MAX,
} Adc_chl_e;

/* Exported macro ------------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/
/* Exported functions --------------------------------------------------------*/
void adc_init(void);                                                       // initialize ADC in 8 times conversion mode, with software trigger
uint16_t adc_read(Adc_chl_e ADC_CHLn);                                     // simple blocking read, for 8 times conversion mode
uint16_t adc_read_raw(Adc_chl_e ADC_CHLn);                                 // simple blocking read, for 1 time conversion mode
uint16_t adc_read_buffer(Adc_chl_e ADC_CHLn);                              // read from ADC data buff, for 8 times conversion mode
uint16_t adc_read_stable(Adc_chl_e ADC_CHLn, uint8_t diff, uint8_t times); // read stable value with filtering, for 8 times conversion mode

#endif /* _DRV_ADC_H_ */
/********************************* END OF FILE ********************************/
