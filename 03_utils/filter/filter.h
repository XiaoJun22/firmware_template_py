/**
 ******************************************************************************
 * @file    filter.h
 * @author  LQ
 * @brief   Signal filtering utilities
 ******************************************************************************
 */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef _FILTER_H_
#define _FILTER_H_

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/* Exported constants --------------------------------------------------------*/

/* Exported types ------------------------------------------------------------*/

typedef struct
{
    int16_t high_thres;     /**< Threshold to switch from 0 to 1. */
    int16_t low_thres;      /**< Threshold to switch from 1 to 0. */
    uint8_t state;          /**< Output state: 0 or 1. */
    uint8_t count;          /**< Number of consecutive samples in the current state. */
    uint8_t high_threshold; /**< Number of consecutive samples required to switch state. */
    uint8_t low_threshold;  /**< Number of consecutive samples required to switch state. */
} filter_hysteresis_t;

typedef struct
{
    /* Config: set by caller before first call */
    int32_t in_min;  /**< Minimum expected input value.                      */
    int32_t in_max;  /**< Maximum expected input value.                      */
    int32_t out_min; /**< Output value mapped from in_min.                   */
    int32_t out_max; /**< Output value mapped from in_max.                   */

    /* Output */
    int32_t out; /**< Linear-mapped result; clamped to [out_min, out_max]. */
} filter_linear_norm_t;

/* Exported macro ------------------------------------------------------------*/
#define FILTER_LINEAR_NORM_RESET(fptr, _in_min, _in_max, _out_min, _out_max) \
    do                                                                       \
    {                                                                        \
        (fptr)->in_min = (_in_min);                                          \
        (fptr)->in_max = (_in_max);                                          \
        (fptr)->out_min = (_out_min);                                        \
        (fptr)->out_max = (_out_max);                                        \
        (fptr)->out = (_out_min);                                            \
    } while (0)

#define FILTER_HYSTERESIS_RESET(fptr, high_thres, low_thres, high_threshold, low_threshold) \
    do                                                                                      \
    {                                                                                       \
        (fptr)->high_thres = (high_thres);                                                  \
        (fptr)->low_thres = (low_thres);                                                    \
        (fptr)->high_threshold = (high_threshold);                                          \
        (fptr)->low_threshold = (low_threshold);                                            \
        (fptr)->state = 0U;                                                                 \
        (fptr)->count = 0U;                                                                 \
    } while (0)

/* Exported variables --------------------------------------------------------*/
/* Exported functions --------------------------------------------------------*/

/**
 * @brief Hysteresis filter: updates state based on sample and thresholds.
 *        Counter resets to 0 whenever a non-qualifying sample arrives.
 * @example
 *   static filter_hysteresis_t f;
 *   FILTER_HYSTERESIS_RESET(&f, 800, 200, 5, 5);  // rise@800, fall@200, 5 counts each
 *   filter_hysteresis(&f, adc_raw);
 *   if (f.state == 1U) { ... }
 */
void filter_hysteresis(filter_hysteresis_t *f, uint16_t sample);

/**
 * @brief Hysteresis filter with soft-decay debounce: counter decrements by 1 on non-qualifying
 *        samples instead of resetting; more tolerant of occasional outliers.
 * @example
 *   static filter_hysteresis_t f;
 *   FILTER_HYSTERESIS_RESET(&f, 800, 200, 5, 5);
 *   filter_hysteresis_soft(&f, adc_raw);
 *   if (f.state == 1U) { ... }
 */
void filter_hysteresis_soft(filter_hysteresis_t *f, uint16_t sample);

/**
 * @brief Inverted hysteresis filter: state -> 0 when sample > high_thres,
 *        state -> 1 when sample < low_thres.
 * @example
 *   static filter_hysteresis_t f;
 *   FILTER_HYSTERESIS_RESET(&f, 900, 100, 3, 3);  // active-low / over-temp style
 *   filter_hysteresis_inv(&f, adc_raw);
 *   if (f.state == 1U) { ... }                    // signal is LOW (below low_thres)
 */
void filter_hysteresis_inv(filter_hysteresis_t *f, uint16_t sample);

/**
 * @brief Linear normalization: maps sample from [in_min, in_max] to [out_min, out_max];
 *        input is clamped before mapping; result stored in f->out.
 * @example
 *   static filter_linear_norm_t f;
 *   FILTER_LINEAR_NORM_RESET(&f, 0, 4095, 0, 100); // ADC counts -> percentage
 *   filter_linear_norm(&f, adc_raw);
 *   int32_t percent = f.out;
 */
void filter_linear_norm(filter_linear_norm_t *f, int32_t sample);

#endif /* _FILTER_H_ */
/********************************* END OF FILE ********************************/
