/* =============================================================================
 * minunit_example.c ¡ª MinUnit usage example
 *
 * Build (PC, MinGW/GCC):
 *   cd 03_utils/minunit
 *   gcc -Wall -o minunit_example.exe minunit_example.c
 *   .\minunit_example.exe
 * =============================================================================
 */
#include <string.h>
#include "minunit.h"

/* Define the global counters in exactly one .c file */
MU_DEFINE_COUNTERS;

/* ===========================================================================
 * Functions under test
 * ===========================================================================*/
static int add(int a, int b) { return a + b; }
static int clamp(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }

/* ===========================================================================
 * Test functions ¡ª return NULL on pass, error message string on failure
 * ===========================================================================*/
static const char *test_add(void)
{
    MU_ASSERT_EQ(5, add(2, 3));
    MU_ASSERT_EQ(0, add(0, 0));
    MU_ASSERT_EQ(-1, add(1, -2));
    return NULL; /* all passed */
}

static const char *test_clamp(void)
{
    MU_ASSERT_EQ(5, clamp(5, 0, 10));   /* within range */
    MU_ASSERT_EQ(0, clamp(-3, 0, 10));  /* below lower bound */
    MU_ASSERT_EQ(10, clamp(99, 0, 10)); /* above upper bound */
    return NULL;
}

static const char *test_string(void)
{
    MU_ASSERT("strcmp failed", strcmp("hello", "hello") == 0);
    MU_ASSERT("strlen failed", strlen("abc") == 3);
    return NULL;
}

/* Intentional failure ¡ª demonstrates how a failing test is reported */
static const char *test_intentional_fail(void)
{
    MU_ASSERT_EQ(42, add(1, 2)); /* 1+2=3, expects 42 ¡ú will fail */
    return NULL;
}

/* ===========================================================================
 * Run all tests
 * ===========================================================================*/
static void all_tests(void)
{
    MU_RUN(test_add);
    MU_RUN(test_clamp);
    MU_RUN(test_string);
    MU_RUN(test_intentional_fail);
}

/* ===========================================================================
 * main
 * ===========================================================================*/
int main(void)
{
    all_tests();
    MU_REPORT();
    return mu_tests_failed;
}
