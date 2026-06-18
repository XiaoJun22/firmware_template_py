
#ifndef MINUNIT_H
#define MINUNIT_H

#ifdef __cplusplus
extern "C"
{
#endif

    /* --------------------------------------------------------------------------
     * Internal counters (define in exactly one .c file)
     * -------------------------------------------------------------------------- */
    extern int mu_tests_run;
    extern int mu_tests_failed;

/* --------------------------------------------------------------------------
 * Core macros
 * -------------------------------------------------------------------------- */

/* Assert: returns error message string immediately if condition is false */
#define MU_ASSERT(message, test) \
    do                           \
    {                            \
        if (!(test))             \
        {                        \
            mu_tests_failed++;   \
            return (message);    \
        }                        \
    } while (0)

/* Equality assertion (integer) */
#define MU_ASSERT_EQ(expected, actual) \
    MU_ASSERT(#actual " != " #expected, (expected) == (actual))

/* Run a test function; print reason on failure and continue counting */
#define MU_RUN(test_func)                        \
    do                                           \
    {                                            \
        const char *_msg = (test_func)();        \
        mu_tests_run++;                          \
        if (_msg)                                \
        {                                        \
            MU_PRINT("[FAIL] " #test_func ": "); \
            MU_PRINT(_msg);                      \
            MU_PRINT("\n");                      \
        }                                        \
        else                                     \
        {                                        \
            MU_PRINT("[PASS] " #test_func "\n"); \
        }                                        \
    } while (0)

/* --------------------------------------------------------------------------
 * Output backend: defaults to printf; redirect to UART for embedded targets
 *   Define MU_PRINT(s) before including this header, e.g. your_uart_print(s)
 * -------------------------------------------------------------------------- */
#ifndef MU_PRINT
#include <stdio.h>
#define MU_PRINT(s) fputs((s), stdout)
#endif

/* --------------------------------------------------------------------------
 * Summary report (call at end of main)
 * -------------------------------------------------------------------------- */
#define MU_REPORT()                                                 \
    do                                                              \
    {                                                               \
        char _buf[48];                                              \
        int _passed = mu_tests_run - mu_tests_failed;               \
        snprintf(_buf, sizeof(_buf),                                \
                 "\n%d/%d tests passed.\n", _passed, mu_tests_run); \
        MU_PRINT(_buf);                                             \
    } while (0)

/* --------------------------------------------------------------------------
 * Write in exactly one .c file: MU_DEFINE_COUNTERS
 * -------------------------------------------------------------------------- */
#define MU_DEFINE_COUNTERS \
    int mu_tests_run = 0;  \
    int mu_tests_failed = 0

#ifdef __cplusplus
}
#endif

#endif /* MINUNIT_H */
