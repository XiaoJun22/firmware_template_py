/**
 ******************************************************************************
 * @file    filter.c
 * @author  LQ
 * @brief   Signal filtering utilities
 ******************************************************************************
 */
/* Includes ------------------------------------------------------------------*/
#include "filter.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/** @brief Return the smaller of two values (evaluated twice; avoid side-effects). */
#define FILTER_MIN(a, b) ((a) < (b) ? (a) : (b))

/** @brief Return the larger of two values (evaluated twice; avoid side-effects). */
#define FILTER_MAX(a, b) ((a) > (b) ? (a) : (b))

/** @brief Clamp x to the inclusive range [lo, hi] (each argument evaluated twice). */
#define FILTER_CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))

/** @brief Absolute value of a signed integer expression. */
#define FILTER_ABS(x) ((x) < 0 ? -(x) : (x))
/* Exported variables --------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Exported functions --------------------------------------------------------*/

/**
 * @brief  Hysteresis filter with debounce: state switches only after
 *         N consecutive samples cross the threshold.
 *
 *         State 0 -> 1 : sample >= high_thres, sustained for high_threshold counts.
 *         State 1 -> 0 : sample <= low_thres,  sustained for low_threshold  counts.
 *         Samples in the dead-band reset the counter without changing state.
 *
 * @param  f       Pointer to filter instance (zero-init; set thresholds before first call).
 * @param  sample  New input sample.
 */
void filter_hysteresis(filter_hysteresis_t *f, uint16_t sample)
{
    if (f->state == 0U)
    {
        /* 1. Waiting to rise: count consecutive samples above high_thres */
        if (sample >= f->high_thres)
        {
            f->count++;
            if (f->count >= f->high_threshold)
            {
                f->state = 1U;
                f->count = 0U;
            }
        }
        else
        {
            f->count = 0U;
        }
    }
    else
    {
        /* 2. Waiting to fall: count consecutive samples below low_thres */
        if (sample <= f->low_thres)
        {
            f->count++;
            if (f->count >= f->low_threshold)
            {
                f->state = 0U;
                f->count = 0U;
            }
        }
        else
        {
            f->count = 0U;
        }
    }
}

/**
 * @brief  Hysteresis filter with soft-decay debounce.
 *         Identical to filter_hysteresis() except that when a sample does NOT
 *         continue toward the target state, the counter decrements by 1
 *         instead of resetting to 0.  This makes the filter more tolerant of
 *         occasional outliers without requiring a full restart of counting.
 *
 *         State 0 -> 1 : sample >= high_thres increments count;
 *                        otherwise count decrements (floor 0).
 *         State 1 -> 0 : sample <= low_thres  increments count;
 *                        otherwise count decrements (floor 0).
 *
 * @param  f       Pointer to filter instance (zero-init; set thresholds before first call).
 * @param  sample  New input sample.
 */
void filter_hysteresis_soft(filter_hysteresis_t *f, uint16_t sample)
{
    if (f->state == 0U)
    {
        /* 1. Waiting to rise */
        if (sample >= f->high_thres)
        {
            f->count++;
            if (f->count >= f->high_threshold)
            {
                f->state = 1U;
                f->count = 0U;
            }
        }
        else if (f->count > 0U)
        {
            f->count--;
        }
    }
    else
    {
        /* 2. Waiting to fall */
        if (sample <= f->low_thres)
        {
            f->count++;
            if (f->count >= f->low_threshold)
            {
                f->state = 0U;
                f->count = 0U;
            }
        }
        else if (f->count > 0U)
        {
            f->count--;
        }
    }
}

/**
 * @brief  Inverted hysteresis filter with debounce.
 *         Opposite trigger direction vs. filter_hysteresis():
 *
 *         State 1 -> 0 : sample > high_thres, sustained for high_threshold counts.
 *         State 0 -> 1 : sample < low_thres,  sustained for low_threshold  counts.
 *
 *         Typical use: active-low signal, over-temperature cutoff, etc.
 *
 * @param  f       Pointer to filter instance (zero-init; set thresholds before first call).
 * @param  sample  New input sample.
 */
void filter_hysteresis_inv(filter_hysteresis_t *f, uint16_t sample)
{
    if (f->state == 0U)
    {
        /* 1. Waiting to rise: count consecutive samples below low_thres */
        if (sample < f->low_thres)
        {
            f->count++;
            if (f->count >= f->low_threshold)
            {
                f->state = 1U;
                f->count = 0U;
            }
        }
        else
        {
            f->count = 0U;
        }
    }
    else
    {
        /* 2. Waiting to fall: count consecutive samples above high_thres */
        if (sample > f->high_thres)
        {
            f->count++;
            if (f->count >= f->high_threshold)
            {
                f->state = 0U;
                f->count = 0U;
            }
        }
        else
        {
            f->count = 0U;
        }
    }
}

/**
 * @brief  Linear normalization: maps one sample from the input range
 *         [in_min, in_max] to the output range [out_min, out_max] and
 *         clamps the result to [out_min, out_max].  The mapped value is
 *         written to f->out.
 *
 *         out = out_min + (sample - in_min) * (out_max - out_min)
 *                                           / (in_max  - in_min)
 *
 *         If in_min == in_max the output is clamped to out_min.
 *
 * @param  f       Pointer to filter instance.  Set in_min, in_max, out_min
 *                 and out_max before the first call.
 * @param  sample  New input sample.
 */
void filter_linear_norm(filter_linear_norm_t *f, int32_t sample)
{
    int32_t span_in;
    int32_t span_out;

    span_in = f->in_max - f->in_min;
    if (span_in == 0)
    {
        f->out = f->out_min;
        return;
    }

    /* Clamp input to configured range */
    if (sample < f->in_min)
    {
        sample = f->in_min;
    }
    else if (sample > f->in_max)
    {
        sample = f->in_max;
    }

    span_out = f->out_max - f->out_min;
    f->out = f->out_min + (sample - f->in_min) * span_out / span_in;
}

/********************************* END OF FILE ********************************/
