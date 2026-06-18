/**
 ******************************************************************************
 * @file    drv_adc.c
 * @author  LQ
 * @brief   ADC driver for MM32SPIN0230
 ******************************************************************************
 */
/* Includes ------------------------------------------------------------------*/
// #include <stdint.h>
#include "hal_conf.h"
#include "drv_adc.h"
#include "drv.h"

/* Private typedef -----------------------------------------------------------*/
typedef struct
{
    GPIO_TypeDef *port; /*!< GPIO port: GPIOA or GPIOB          */
    uint16_t pin;       /*!< GPIO_Pin_x bitmask                 */
    uint8_t channel;    /*!< ADC_Channel_x                      */
} pin_adc_t;

/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/

#define ADC_GET_CHL(chl) (s_pin_adc_map[chl].channel)

/* Exported variables --------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/

static const pin_adc_t s_pin_adc_map[] =
    {
#if ADC_CHL0_ENABLE
        {GPIOB, GPIO_Pin_1, ADC_Channel_0}, /*!< DRV_AIN0: PB1 */
#endif
#if ADC_CHL1_ENABLE
        {GPIOB, GPIO_Pin_0, ADC_Channel_1}, /*!< DRV_AIN1: PB0 */
#endif
#if ADC_CHL2_ENABLE
        {GPIOA, GPIO_Pin_3, ADC_Channel_2}, /*!< DRV_AIN2: PA3 */
#endif
#if ADC_CHL3_ENABLE
        {GPIOA, GPIO_Pin_12, ADC_Channel_3}, /*!< DRV_AIN3: PA12 */
#endif
#if ADC_CHL4_ENABLE
        {GPIOA, GPIO_Pin_11, ADC_Channel_4}, /*!< DRV_AIN4: PA11 */
#endif
#if ADC_CHL5_ENABLE
        {GPIOA, GPIO_Pin_2, ADC_Channel_5}, /*!< DRV_AIN5: PA2 */
#endif
#if ADC_CHL6_ENABLE
        {GPIOA, GPIO_Pin_15, ADC_Channel_6}, /*!< DRV_AIN6: PA15 */
#endif
#if ADC_CHL7_ENABLE
        {GPIOA, GPIO_Pin_7, ADC_Channel_7}, /*!< DRV_AIN7: PA7 */
#endif
#if ADC_CHL8_ENABLE
        {GPIOB, GPIO_Pin_2, ADC_Channel_8}, /*!< DRV_AIN8: PB2 */
#endif
#if ADC_CHL9_ENABLE
        {GPIOB, GPIO_Pin_3, ADC_Channel_9}, /*!< DRV_AIN9: PB3 */
#endif
#if ADC_CHL10_ENABLE
        {GPIOB, GPIO_Pin_4, ADC_Channel_10}, /*!< DRV_AIN10: PB4 */
#endif
#if ADC_CHL11_ENABLE
        {GPIOB, GPIO_Pin_5, ADC_Channel_11}, /*!< DRV_AIN11: PB5 */
#endif
};

// This value only needs to be adjusted when the number of ADC channels on the MCU is different; otherwise, it can remain consistent with the total number of channels.
uint16_t s_adc_buffer[ADC_CHL_MAX]; //

/* Private function prototypes -----------------------------------------------*/
uint16_t _adc_filter(uint16_t *pbuff, uint8_t len)
{
    uint16_t max, min, sum;
    uint8_t i;

    max = min = pbuff[0];
    sum = 0;
    for (i = 0; i < len; i++)
    {
        if (pbuff[i] > max)
        {
            max = pbuff[i];
        }
        else if (pbuff[i] < min)
        {
            min = pbuff[i];
        }
        sum += pbuff[i];
    }
    sum -= max;
    sum -= min;
    return (sum / (len - 2));
}

/* Exported functions --------------------------------------------------------*/
void adc_init(void)
{
    ADC_InitTypeDef ADC_InitStruct;
    GPIO_InitTypeDef GPIO_InitStruct;

    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOA, ENABLE);
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOB, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_ADC1, ENABLE);

    ADC_StructInit(&ADC_InitStruct);
    ADC_InitStruct.ADC_Resolution = ADC_Resolution_12b;
    ADC_InitStruct.ADC_Prescaler = ADC_Prescaler_16;
    ADC_InitStruct.ADC_Mode = ADC_Mode_Imm;
    ADC_InitStruct.ADC_DataAlign = ADC_DataAlign_Right;
    ADC_Init(ADC1, &ADC_InitStruct);

    ADC_SampleTimeConfig(ADC1, ADC_SampleTime_8_5);

    for (uint8_t i = 0; i < ADC_CHL_MAX; i++)
    {
        GPIO_StructInit(&GPIO_InitStruct);
        GPIO_InitStruct.GPIO_Pin = s_pin_adc_map[i].pin;
        GPIO_InitStruct.GPIO_Speed = GPIO_Speed_High;
        GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AIN;
        GPIO_Init(s_pin_adc_map[i].port, &GPIO_InitStruct);
    }

    ADC_Cmd(ADC1, ENABLE);
}

uint16_t adc_read_raw(Adc_chl_e ADC_CHLn) // simple blocking read, for 1 time
{
    uint16_t dummy = 0;
    uint8_t chl = ADC_GET_CHL(ADC_CHLn);

    ADC_AnyChannelNumCfg(ADC1, 0);
    ADC_AnyChannelSelect(ADC1, ADC_AnyChannel_0, chl);
    ADC_AnyChannelCmd(ADC1, ENABLE);

    ADC_SoftwareStartConvCmd(ADC1, ENABLE);

    while (RESET == ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC))
    {
    }

    ADC_ClearFlag(ADC1, ADC_FLAG_EOC);

    dummy = ADC_GetConversionValue(ADC1);

    ADC_AnyChannelCmd(ADC1, DISABLE);

    return (dummy);
}

uint16_t adc_read(Adc_chl_e ADC_CHLn) // simple blocking read, for 8 times
{
    uint16_t buff[6];
    uint8_t i;
    uint16_t dummy;
    uint8_t chl = ADC_GET_CHL(ADC_CHLn);

    ADC_AnyChannelNumCfg(ADC1, 0);
    ADC_AnyChannelSelect(ADC1, ADC_AnyChannel_0, chl);
    ADC_AnyChannelCmd(ADC1, ENABLE);

    for (i = 0; i < 6; i++)
    {
        ADC_SoftwareStartConvCmd(ADC1, ENABLE);

        while (RESET == ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC))
        {
        }

        ADC_ClearFlag(ADC1, ADC_FLAG_EOC);

        buff[i] = ADC_GetConversionValue(ADC1);
    }

    ADC_AnyChannelCmd(ADC1, DISABLE);

    dummy = _adc_filter(buff, 6);
    s_adc_buffer[ADC_CHLn] = dummy;

    return (dummy);
}

uint16_t adc_read_buffer(Adc_chl_e ADC_CHLn) // read from ADC data buff, for 8 times
{
    return s_adc_buffer[ADC_CHLn];
}

uint16_t adc_read_stable(Adc_chl_e ADC_CHLn, uint8_t diff, uint8_t times)
{
    uint16_t max_val, min_val, dummy;
    uint8_t i = 0;
    uint16_t avg_val;
    uint32_t sum;

    while (i < times)
    {
        // WDT_RESET(); // reset watchdog timer to prevent reset during long sampling
        dummy = adc_read(ADC_CHLn);

        if (i == 0U)
        {
            i++;
            sum = max_val = min_val = dummy; // initialize max and min with the first reading
        }
        else
        {
            if (dummy > max_val)
            {
                max_val = dummy;
            }
            else if (dummy < min_val)
            {
                min_val = dummy;
            }
            sum += dummy;

            if (max_val - min_val > diff)
            {
                i = 0U; // reset count if the difference exceeds the threshold
            }
            else
            {
                i++; // increment count if the reading is within the threshold
            }
        }
    }

    sum -= max_val;
    sum -= min_val;
    avg_val = sum / (times - 2);
    s_adc_buffer[ADC_CHLn] = avg_val;

    return avg_val;
}

/* Private functions ---------------------------------------------------------*/

/********************************* END OF FILE ********************************/
