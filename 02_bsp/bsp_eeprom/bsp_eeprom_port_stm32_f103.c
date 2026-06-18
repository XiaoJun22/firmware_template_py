/**
******************************************************************************
* @file    bsp_eeprom_port.c
* @author  LQ
* @brief   EEPROM emulation port layer (STM32F103).
*          Direct register access for flash erase / program / read.
*
******************************************************************************
*/
/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx.h"
#include "bsp_eeprom_port.h"
#include "bsp_eeprom.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
#define TEST_PAGE_ADDR (MCU_FLASH_BASE_ADDR + MCU_FLASH_SIZE - MCU_FLASH_PAGE_SIZE) /*!< EEPROM page1  */

/* Private macro -------------------------------------------------------------*/
/* Exported variables --------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/**
 * @brief  Unlock the flash control register.
 * @retval None
 */
static void flash_unlock(void)
{
    if (FLASH->CR & FLASH_CR_LOCK)
    {
        FLASH->KEYR = FLASH_KEY1;
        FLASH->KEYR = FLASH_KEY2;
    }
}

/**
 * @brief  Lock the flash control register.
 * @retval None
 */
static void flash_lock(void)
{
    FLASH->CR |= FLASH_CR_LOCK;
}

/**
 * @brief  Wait for any ongoing flash operation to complete.
 * @retval 0: Success, 1: Error flag set.
 */
static uint8_t flash_wait_and_check(void)
{
    while (FLASH->SR & FLASH_SR_BSY)
    {
    }

    uint8_t result = 0;
    if (FLASH->SR & (FLASH_SR_PGERR | FLASH_SR_WRPRTERR))
    {
        result = 1;
    }

    /* Clear status flags (write 1 to clear) */
    FLASH->SR = FLASH_SR_PGERR | FLASH_SR_WRPRTERR | FLASH_SR_EOP;
    return result;
}

/* Exported functions --------------------------------------------------------*/

/**
 * @brief  Read a 32-bit word from the specified flash address.
 * @param  addr  Flash memory address.
 * @retval Word value at the address.
 */
uint32_t _eeprom_port_read_word(uint32_t addr)
{
    return *(volatile uint32_t *)addr;
}

/**
 * @brief  Erase a flash page.
 * @param  addr  Start address of the page to erase.
 * @retval 0: Success, 1: Error.
 */
uint8_t _eeprom_port_erase_page(uint32_t addr)
{
    uint8_t result;

    flash_unlock();

    FLASH->CR |= FLASH_CR_PER;
    FLASH->AR = addr;
    FLASH->CR |= FLASH_CR_STRT;

    result = flash_wait_and_check();

    FLASH->CR &= ~FLASH_CR_PER;
    flash_lock();
    return result;
}

/**
 * @brief  Program a 32-bit word at the specified flash address.
 * @param  addr  Flash memory address.
 * @param  data  32-bit word to program.
 * @retval 0: Success, 1: Error.
 */
uint8_t _eeprom_port_program_word(uint32_t addr, uint32_t data)
{
    uint8_t result;

    flash_unlock();

    /* STM32F1 flash must be programmed 16-bit (halfword) at a time.
     * Writing 32-bit at once causes a bus fault (HardFault).           */
    FLASH->CR |= FLASH_CR_PG;

    *(volatile uint16_t *)addr = (uint16_t)(data & 0xFFFF);
    result = flash_wait_and_check();

    if (result == 0)
    {
        *(volatile uint16_t *)(addr + 2) = (uint16_t)(data >> 16);
        result = flash_wait_and_check();
    }

    FLASH->CR &= ~FLASH_CR_PG;
    flash_lock();
    return result;
}

/* Private test data ---------------------------------------------------------*/
#if 0 // eeprom port functions test

static const uint32_t s_test_pattern[4] = {
    0x00000000,
    0x55555555,
    0xAAAAAAAA,
    0x12345678};

/* test function -------------------------------------------------------------*/

/* ---- _eeprom_test results (inspect via debugger) ---- */
uint8_t g_test_erase_result;
uint8_t g_test_program_result;
uint8_t g_test_read_result;
uint32_t g_test_data_write[4];
uint32_t g_test_data_read[4];
/**
 * @brief  Self-test of _eeprom_port_xxx functions.
 *         Erase → program known pattern → read back → compare.
 *         Watch g_test_xxx_result and g_test_data_xxx in debugger memory view.
 * @note   Destroys EEPROM page1 (0x0801FC00). Call before bsp_eeprom_init().
 */
void _eeprom_test(void)
{
    uint8_t i;
    uint8_t err;

    /* ── 1. erase test page ── */
    g_test_erase_result = _eeprom_port_erase_page(TEST_PAGE_ADDR);

    /* verify erase: all words should be 0xFFFFFFFF */
    for (i = 0; i < 4; i++)
    {
        g_test_data_read[i] = _eeprom_port_read_word(TEST_PAGE_ADDR + (uint32_t)i * 4);
    }

    /* ── 2. program 4 words ── */
    err = 0;
    for (i = 0; i < 4; i++)
    {
        g_test_data_write[i] = s_test_pattern[i];
        err |= _eeprom_port_program_word(TEST_PAGE_ADDR + (uint32_t)i * 4,
                                         s_test_pattern[i]);
    }
    g_test_program_result = err;

    /* ── 3. read back & compare ── */
    g_test_read_result = 0;
    for (i = 0; i < 4; i++)
    {
        g_test_data_read[i] = _eeprom_port_read_word(TEST_PAGE_ADDR + (uint32_t)i * 4);
        if (g_test_data_read[i] != g_test_data_write[i])
        {
            g_test_read_result = 1;
        }
    }
}

#endif

#if 1 /* bsp_eeprom functions test */

/* ---- _bsp_eeprom_test results (inspect via debugger) ---- */
uint8_t g_bsp_test_init_result;
uint8_t g_bsp_test_write_result[4];
uint8_t g_bsp_test_read_result[4];
uint8_t g_bsp_test_read_match;
uint16_t g_bsp_test_data_write[4];
uint16_t g_bsp_test_data_read[4];
uint8_t g_bsp_test_erase_result;

/* ---- page transfer test results ---- */
uint8_t g_bsp_test_xfer_status;     /* 0=pass, 1=fail                         */
uint16_t g_bsp_test_xfer_count;     /* variables written (EEPROM_EMU_LENGTH)   */
uint8_t g_bsp_test_xfer_page_full;  /* 1 if PAGE_FULL detected                 */
uint16_t g_bsp_test_xfer_val[4];    /* read-back: [0, n/4, n/2, n-1]           */
uint16_t g_bsp_test_xfer_expect[4]; /* expected values for above               */
uint16_t g_bsp_test_xfer_fail_addr; /* virtual addr of first mismatch          */

void _eeprom_test(void)
{
    uint8_t i;
    eeprom_state_e ret;

    /* ── 1. init ── */
    ret = bsp_eeprom_init();
    g_bsp_test_init_result = (uint8_t)ret;

    if (ret != EEPROM_STATE_OPERATION_OK)
    {
        return; /* init failed → abort */
    }

    /* ── 2. write 4 variables ── */
    g_bsp_test_data_write[0] = 0x1234;
    g_bsp_test_data_write[1] = 0x5678;
    g_bsp_test_data_write[2] = 0xABCD;
    g_bsp_test_data_write[3] = 0x0000;

    for (i = 0; i < 4; i++)
    {
        g_bsp_test_write_result[i] = (uint8_t)bsp_eeprom_write((uint16_t)i, g_bsp_test_data_write[i]);
    }

    /* ── 3. read back & compare ── */
    g_bsp_test_read_match = 0;
    for (i = 0; i < 4; i++)
    {
        g_bsp_test_read_result[i] = (uint8_t)bsp_eeprom_read((uint16_t)i, &g_bsp_test_data_read[i]);
    }

    /* check all reads match */
    for (i = 0; i < 4; i++)
    {
        if (g_bsp_test_data_read[i] != g_bsp_test_data_write[i])
        {
            g_bsp_test_read_match = 1;
        }
    }

    /* ── 4. erase & verify ── */
    g_bsp_test_erase_result = (uint8_t)bsp_eeprom_erase();

    /* ── 5. re-init (erase destroyed page headers) ── */
    ret = bsp_eeprom_init();
    if (ret != EEPROM_STATE_OPERATION_OK)
    {
        g_bsp_test_xfer_status = 2; /* init failed → abort */
        return;
    }

    /* ── 6. page transfer test ── */
    /* Fill one page completely.
     *   EEPROM_EMU_LENGTH = MCU_FLASH_PAGE_SIZE / 4 - 2 = 254 variables.
     *   The last write returns PAGE_FULL and triggers _eeprom_transfer_page()
     *   inside bsp_eeprom_write.                                           */
    {
        uint16_t v;
        uint16_t n = (uint16_t)(MCU_FLASH_PAGE_SIZE / 4 - 2); /* 254 */

        g_bsp_test_xfer_count = n;
        g_bsp_test_xfer_page_full = 0;
        g_bsp_test_xfer_status = 0;

        for (v = 0; v < n; v++)
        {
            uint16_t val = (uint16_t)((uint32_t)v * 37 + 1);
            ret = bsp_eeprom_write(v, val);

            if (ret == EEPROM_STATE_PAGE_FULL)
            {
                g_bsp_test_xfer_page_full = 1;
                ret = EEPROM_STATE_OPERATION_OK; /* transfer done inside write */
            }

            if (ret != EEPROM_STATE_OPERATION_OK)
            {
                g_bsp_test_xfer_status = 3; /* write failed */
                return;
            }
        }
    }

    /* ── 7. verify transferred data ── */
    {
        uint16_t v;
        uint16_t n = (uint16_t)(MCU_FLASH_PAGE_SIZE / 4 - 2);
        uint16_t expect, actual;
        uint8_t check_idx[] = {0, (uint8_t)(n / 4), (uint8_t)(n / 2), (uint8_t)(n - 1)};
        uint8_t k;

        g_bsp_test_xfer_fail_addr = 0xFFFF;

        for (v = 0; v < n; v++)
        {
            expect = (uint16_t)((uint32_t)v * 37 + 1);
            ret = bsp_eeprom_read(v, &actual);

            if (ret != EEPROM_STATE_OPERATION_OK || actual != expect)
            {
                g_bsp_test_xfer_status = 1;
                if (g_bsp_test_xfer_fail_addr == 0xFFFF)
                {
                    g_bsp_test_xfer_fail_addr = v;
                }
            }

            for (k = 0; k < 4; k++)
            {
                if (v == check_idx[k])
                {
                    g_bsp_test_xfer_val[k] = actual;
                    g_bsp_test_xfer_expect[k] = expect;
                }
            }
        }
    }
}

#endif

/********************************* END OF FILE ********************************/
