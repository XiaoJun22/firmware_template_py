
/* Includes ------------------------------------------------------------------------------------------------*/

#include "bsp_eeprom.h"

/* Private typedef ----------------------------------------------------------------------------------------*/
/* Private constants ---------------------------------------------------------------------------------------*/
#define FLASH_ERASED_VALUE (0xFFFFFFFF) /*!< Flash erased cell value                                */
#define FLASH_VALID_VALUE (0xAAAAAAAA)  /*!< Page valid flag value                                  */
#define FLASH_ACTIVE_VALUE (0xA5A5A5A5) /*!< Page active flag value                                 */

/* Page header: 2-word layout, each word written exactly once (ECC-safe).
 *   Word[0] (offset 0): validity    -- 0xFFFFFFFF=empty, 0xAAAAAAAA=page contains data
 *   Word[1] (offset 4): active flag -- 0xFFFFFFFF=not active,    0xA5A5A5A5=page is active
 */
#define PAGE_HDR_VALID_OFFSET (0)
#define PAGE_HDR_ACTIVE_OFFSET (4)
#define PAGE_HDR_DATA_OFFSET (8) /*!< user data starts at base + 8 */

#define EEPROM_STATE_READ_PAGE (0)
#define EEPROM_STATE_WRITE_PAGE (1)

/* Global variables ----------------------------------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------------------------------------*/
uint32_t flash_active_address;
uint8_t flash_active_page;

/* Private function prototypes -----------------------------------------------------------------------------*/
static eeprom_state_e _eeprom_format(void);
static eeprom_state_e _eeprom_find_actvie_page(uint8_t operation);
static eeprom_state_e _eeprom_find_actvie_addr(void);
static eeprom_state_e _eeprom_write_actvie_page(uint16_t data_addr, uint16_t data);
static eeprom_state_e _eeprom_transfer_page(void);

/* Private macro -------------------------------------------------------------------------------------------*/
/* 32-bit word read helper (read from any flash address) */
// #define rw(addr) (*(volatile uint32_t *)(addr))
#define rw(addr) _eeprom_port_read_word(addr)

/* Map virtual variable index to 16-bit virtual address */
#define ADDR_MAP(i) ((uint16_t)(i))
#ifndef EEPROM_EMU_LENGTH                               /*!< Max number of virtual variables: 1 ~ 254, determined by (page_size - 8) / 4 */
#define EEPROM_EMU_LENGTH (MCU_FLASH_PAGE_SIZE / 4 - 2) /*!< Length Range: 1 ~ ( MCU_FLASH_PAGE_SIZE / 4 - 2 ) in bytes. */
#endif

#ifndef EEPROM_FLASH_START_ADDR
#define EEPROM_STATE_START_NUM (2)                                                                                    /*!< Start from the last Number page. Number Range: 2 ~ ( MCU_FLASH_SIZE / MCU_FLASH_PAGE_SIZE ) flash available space. */
#define EEPROM_FLASH_START_ADDR (MCU_FLASH_BASE_ADDR + MCU_FLASH_SIZE - MCU_FLASH_PAGE_SIZE * EEPROM_STATE_START_NUM) /*!< EEPROM emulation use last Number page of the flash memory.      */
#endif

#define EEPROM_EMU_PAGE_SIZE (MCU_FLASH_PAGE_SIZE) /*!< Flash Page Size                        */

#define EEPROM_EMU_PAGE0_BASE_ADDR (EEPROM_FLASH_START_ADDR + 0x000)
#define EEPROM_EMU_PAGE0_END_ADDR (EEPROM_FLASH_START_ADDR + (EEPROM_EMU_PAGE_SIZE - 1))

#define EEPROM_EMU_PAGE1_BASE_ADDR (EEPROM_FLASH_START_ADDR + EEPROM_EMU_PAGE_SIZE)
#define EEPROM_EMU_PAGE1_END_ADDR (EEPROM_FLASH_START_ADDR + (2 * EEPROM_EMU_PAGE_SIZE - 1))

//
#define EEPROM_ADDR(raw) ((raw) & 0xffff)
#define EEPROM_VALUE(raw) ((raw) >> 16)
#define EEPROM_ADDR_VALUE(addr, value) (uint32_t)(((value) << 16) | (addr))

/* Global functions ----------------------------------------------------------------------------------------*/
/*********************************************************************************************************/ /**
                                                                                                            ***********************************************************************************************************/
eeprom_state_e bsp_eeprom_init(void)
{
    uint8_t flash_status;
    eeprom_state_e eeprom_status;

    /* Read 2-word page headers (each word written once, never overwritten) */
    uint32_t p0v = rw(EEPROM_EMU_PAGE0_BASE_ADDR + PAGE_HDR_VALID_OFFSET);
    uint32_t p0a = rw(EEPROM_EMU_PAGE0_BASE_ADDR + PAGE_HDR_ACTIVE_OFFSET);
    uint32_t p1v = rw(EEPROM_EMU_PAGE1_BASE_ADDR + PAGE_HDR_VALID_OFFSET);
    uint32_t p1a = rw(EEPROM_EMU_PAGE1_BASE_ADDR + PAGE_HDR_ACTIVE_OFFSET);

    uint8_t p0_erased = (p0v == FLASH_ERASED_VALUE) && (p0a == FLASH_ERASED_VALUE);
    uint8_t p1_erased = (p1v == FLASH_ERASED_VALUE) && (p1a == FLASH_ERASED_VALUE);
    uint8_t p0_valid = (p0v == FLASH_VALID_VALUE);
    uint8_t p1_valid = (p1v == FLASH_VALID_VALUE);
    uint8_t p0_active = (p0v == FLASH_VALID_VALUE) && (p0a == FLASH_ACTIVE_VALUE);
    uint8_t p1_active = (p1v == FLASH_VALID_VALUE) && (p1a == FLASH_ACTIVE_VALUE);

    /* ── Determine state and recover ───────────────────────── */
    if (p0_active && p1_erased)
    {
        /* Normal: Page0 active, Page1 empty */
    }
    else if (p1_active && p0_erased)
    {
        /* Normal: Page1 active, Page0 empty */
    }
    else if (p0_active && p1_active)
    {
        /* Transfer completed (target marked ACTIVE) but source not yet erased.
         * Both pages hold identical data → erase source (page0) arbitrarily. */
        flash_status = _eeprom_port_erase_page(EEPROM_EMU_PAGE0_BASE_ADDR);

        if (flash_status)
        {
            return EEPROM_STATE_FLASH_ERROR;
        }

        p0_erased = 1;
        p0_active = 0;
    }
    else if (p0_active && p1_valid && !p1_active)
    {
        /* Transfer TO Page1 was interrupted (Page1 has partial data).
         * Page0 holds all valid data → erase incomplete Page1. */
        flash_status = _eeprom_port_erase_page(EEPROM_EMU_PAGE1_BASE_ADDR);

        if (flash_status)
        {
            return EEPROM_STATE_FLASH_ERROR;
        }

        p1_erased = 1;
        p1_valid = 0;
    }
    else if (p1_active && p0_valid && !p0_active)
    {
        /* Transfer TO Page0 was interrupted → erase incomplete Page0. */
        flash_status = _eeprom_port_erase_page(EEPROM_EMU_PAGE0_BASE_ADDR);

        if (flash_status)
        {
            return EEPROM_STATE_FLASH_ERROR;
        }

        p0_erased = 1;
        p0_valid = 0;
    }
    else if (p0_valid && !p0_active && p1_erased)
    {
        /* Transfer TO Page0 completed (data copied) but ACTIVE flag not written yet.
         * Write ACTIVE flag and erase source (Page1 was already erased). */
        flash_status = _eeprom_port_program_word(EEPROM_EMU_PAGE0_BASE_ADDR + PAGE_HDR_ACTIVE_OFFSET,
                                                 FLASH_ACTIVE_VALUE);

        if (flash_status)
        {
            return EEPROM_STATE_FLASH_ERROR;
        }

        p0_active = 1;
    }
    else if (p1_valid && !p1_active && p0_erased)
    {
        /* Transfer TO Page1 completed → write ACTIVE flag. */
        flash_status = _eeprom_port_program_word(EEPROM_EMU_PAGE1_BASE_ADDR + PAGE_HDR_ACTIVE_OFFSET,
                                                 FLASH_ACTIVE_VALUE);

        if (flash_status)
        {
            return EEPROM_STATE_FLASH_ERROR;
        }

        p1_active = 1;
    }
    else if (p0_erased && p1_erased)
    {
        /* Both erased: first time use or erased by user → format. */
        eeprom_status = _eeprom_format();

        if (eeprom_status != EEPROM_STATE_OPERATION_OK)
        {
            return EEPROM_STATE_FLASH_ERROR;
        }

        p0_active = 1;
    }
    else
    {
        /* Unexpected state → format to recover safely. */
        eeprom_status = _eeprom_format();

        if (eeprom_status != EEPROM_STATE_OPERATION_OK)
        {
            return EEPROM_STATE_FLASH_ERROR;
        }

        p0_active = 1;
    }

    /* ── Locate active page and current write address ──────── */
    flash_active_page = _eeprom_find_actvie_page(EEPROM_STATE_WRITE_PAGE);
    eeprom_status = _eeprom_find_actvie_addr();

    return eeprom_status;
}

/*********************************************************************************************************/
/**
 * @brief  Read data from EEPROM
 * @para   data_addr: data address
 * @para   data: pointer of data buffer
 * @retval EEPROM_STATE_OPERATION_OK, EEPROM_STATE_NO_ACTIVE_PAGE, EEPROM_STATE_DATA_NOT_FOUND
 ***********************************************************************************************************/
eeprom_state_e bsp_eeprom_read(uint16_t data_addr, uint16_t *data)
{
    eeprom_state_e active_page;
    uint32_t stop_addr, compare_addr;
    uint32_t dummy;

    /* get active page                                                                                        */
    active_page = _eeprom_find_actvie_page(EEPROM_STATE_READ_PAGE);

    if (active_page == EEPROM_STATE_NO_ACTIVE_PAGE)
    {
        return EEPROM_STATE_NO_ACTIVE_PAGE;
    }

    /* search for latest data (skip 2-word page header)                                                    */
    stop_addr = EEPROM_FLASH_START_ADDR + ((uint32_t)active_page * EEPROM_EMU_PAGE_SIZE + PAGE_HDR_DATA_OFFSET);
    compare_addr = EEPROM_FLASH_START_ADDR + ((uint32_t)(1 + active_page) * EEPROM_EMU_PAGE_SIZE - 4); // start from page end

    while (compare_addr > stop_addr)
    {
        dummy = rw(compare_addr);

        // if (rhw(compare_addr) == data_addr)
        if (EEPROM_ADDR(dummy) == data_addr)
        {
            // *data = rhw(compare_addr - 2);

            *data = EEPROM_VALUE(dummy);

            return EEPROM_STATE_OPERATION_OK;
        }
        else
        {
            compare_addr -= 4;
        }
    }

    return EEPROM_STATE_DATA_NOT_FOUND;
}

/*********************************************************************************************************/ /**
                                                                                                             * @brief Write data to EEPROM
                                                                                                             * @retval EEPROM_STATE_OPERATION_OK, EEPROM_STATE_NO_ACTIVE_PAGE, EEPROM_STATE_FLASH_ERROR
                                                                                                             ***********************************************************************************************************/
eeprom_state_e bsp_eeprom_write(uint16_t data_addr, uint16_t data)
{
    eeprom_state_e eeprom_status;

    eeprom_status = _eeprom_write_actvie_page(data_addr, data);

    /* check page full                                                                                        */
    if (eeprom_status == EEPROM_STATE_PAGE_FULL)
    {
        eeprom_status = _eeprom_transfer_page();
    }
    else if (eeprom_status == EEPROM_STATE_OPERATION_FAIL)
    {
        eeprom_status = _eeprom_transfer_page();

        if (eeprom_status != EEPROM_STATE_OPERATION_OK)
        {
            return eeprom_status;
        }

        eeprom_status = _eeprom_write_actvie_page(data_addr, data);
    }

    return eeprom_status;
}

eeprom_state_e bsp_eeprom_erase(void)
{
    uint8_t flash_status = 0;

    /* erase page                                                                                        */
    flash_status |= _eeprom_port_erase_page(EEPROM_EMU_PAGE0_BASE_ADDR);
    flash_status |= _eeprom_port_erase_page(EEPROM_EMU_PAGE1_BASE_ADDR);

    if (flash_status)
    {
        return EEPROM_STATE_FLASH_ERROR;
    }

    return EEPROM_STATE_OPERATION_OK;
}

/* Private functions ---------------------------------------------------------------------------------------*/
/*********************************************************************************************************/
/**
 * @brief  Erase page0, page1 and set page0 active
 * @retval EEPROM_STATE_OPERATION_OK, EEPROM_STATE_FLASH_ERROR
 ***********************************************************************************************************/
static eeprom_state_e _eeprom_format(void)
{
    uint8_t flash_status;

    /* erase both pages */
    flash_status = _eeprom_port_erase_page(EEPROM_EMU_PAGE0_BASE_ADDR);
    flash_status |= _eeprom_port_erase_page(EEPROM_EMU_PAGE1_BASE_ADDR);

    if (flash_status)
    {
        return EEPROM_STATE_FLASH_ERROR;
    }

    /* Set Page0 as active: write both header words (each word once, ECC-safe) */
    flash_status = _eeprom_port_program_word(EEPROM_EMU_PAGE0_BASE_ADDR + PAGE_HDR_VALID_OFFSET,
                                             FLASH_VALID_VALUE);

    if (flash_status)
    {
        return EEPROM_STATE_FLASH_ERROR;
    }

    flash_status = _eeprom_port_program_word(EEPROM_EMU_PAGE0_BASE_ADDR + PAGE_HDR_ACTIVE_OFFSET,
                                             FLASH_ACTIVE_VALUE);

    if (flash_status)
    {
        return EEPROM_STATE_FLASH_ERROR;
    }

    return EEPROM_STATE_OPERATION_OK;
}

/*********************************************************************************************************/
/**
 * @brief Find active page
 * @retval EEPROM_STATE_PAGE0_ACTIVE, EEPROM_STATE_PAGE1_ACTIVE, EEPROM_STATE_NO_ACTIVE_PAGE
 ***********************************************************************************************************/
static eeprom_state_e _eeprom_find_actvie_page(uint8_t operation)
{
    uint32_t p0v = rw(EEPROM_EMU_PAGE0_BASE_ADDR + PAGE_HDR_VALID_OFFSET);
    uint32_t p0a = rw(EEPROM_EMU_PAGE0_BASE_ADDR + PAGE_HDR_ACTIVE_OFFSET);
    uint32_t p1v = rw(EEPROM_EMU_PAGE1_BASE_ADDR + PAGE_HDR_VALID_OFFSET);
    uint32_t p1a = rw(EEPROM_EMU_PAGE1_BASE_ADDR + PAGE_HDR_ACTIVE_OFFSET);

    uint8_t p0_valid = (p0v == FLASH_VALID_VALUE);
    uint8_t p1_valid = (p1v == FLASH_VALID_VALUE);
    uint8_t p0_active = (p0v == FLASH_VALID_VALUE) && (p0a == FLASH_ACTIVE_VALUE);
    uint8_t p1_active = (p1v == FLASH_VALID_VALUE) && (p1a == FLASH_ACTIVE_VALUE);

    switch (operation)
    {
    case EEPROM_STATE_WRITE_PAGE:
        if (p1_active)
        {
            /* Page1 is fully active, but if Page0 is valid (transfer target),
             * write to Page0 to complete the transfer. */
            if (p0_valid && !p0_active)
            {
                return EEPROM_STATE_PAGE0_ACTIVE;
            }
            else
            {
                return EEPROM_STATE_PAGE1_ACTIVE;
            }
        }
        else if (p0_active)
        {
            if (p1_valid && !p1_active)
            {
                return EEPROM_STATE_PAGE1_ACTIVE;
            }
            else
            {
                return EEPROM_STATE_PAGE0_ACTIVE;
            }
        }
        else
        {
            return EEPROM_STATE_NO_ACTIVE_PAGE;
        }

    case EEPROM_STATE_READ_PAGE:
        if (p0_active)
        {
            return EEPROM_STATE_PAGE0_ACTIVE;
        }
        else if (p1_active)
        {
            return EEPROM_STATE_PAGE1_ACTIVE;
        }
        else
        {
            return EEPROM_STATE_NO_ACTIVE_PAGE;
        }

    default:
        return EEPROM_STATE_PAGE0_ACTIVE;
    }
}

/********************************************************************************************************
 * @brief Find active write address
 * @retval EEPROM_STATE_OPERATION_OK, EEPROM_STATE_OPERATION_FAIL
 ***********************************************************************************************************/

static eeprom_state_e _eeprom_find_actvie_addr(void)
{
    uint32_t stop_addr, compare_addr;

    if (flash_active_page == EEPROM_STATE_NO_ACTIVE_PAGE)
    {
        return EEPROM_STATE_NO_ACTIVE_PAGE;
    }

    /* search for first empty location (skip 2-word page header)                                           */
    stop_addr = EEPROM_FLASH_START_ADDR + ((uint32_t)(1 + flash_active_page) * EEPROM_EMU_PAGE_SIZE);
    compare_addr = EEPROM_FLASH_START_ADDR + ((uint32_t)flash_active_page * EEPROM_EMU_PAGE_SIZE + PAGE_HDR_DATA_OFFSET);

    while (compare_addr < stop_addr)
    {
        if (rw(compare_addr) == 0xFFFFFFFF)
        {
            flash_active_address = compare_addr;

            return EEPROM_STATE_OPERATION_OK;
        }
        else
        {
            compare_addr += 4;
        }
    }

    return EEPROM_STATE_OPERATION_FAIL;
}

/*********************************************************************************************************/ /**
   * @brief Write data into active page
   * @retval EEPROM_STATE_OPERATION_OK,
             EEPROM_STATE_NO_ACTIVE_PAGE, EEPROM_STATE_FLASH_ERROR, EEPROM_STATE_PAGE_FULL
   ***********************************************************************************************************/
static eeprom_state_e _eeprom_write_actvie_page(uint16_t data_addr, uint16_t data)
{
    uint8_t flash_status;
    uint32_t stop_addr;

    if (flash_active_page == EEPROM_STATE_NO_ACTIVE_PAGE)
    {
        return EEPROM_STATE_NO_ACTIVE_PAGE;
    }

    /* search for lst empty location                                                                          */
    stop_addr = EEPROM_FLASH_START_ADDR + ((uint32_t)(1 + flash_active_page) * EEPROM_EMU_PAGE_SIZE); // page end address

    // flash_status = _eeprom_port_program_word(flash_active_address, ((uint32_t)(data_addr << 16) | data));
    flash_status = _eeprom_port_program_word(flash_active_address, EEPROM_ADDR_VALUE(data_addr, data));

    if (flash_status)
    {
        return EEPROM_STATE_FLASH_ERROR;
    }

    if (flash_active_address == (stop_addr - 4))
    {
        return EEPROM_STATE_PAGE_FULL;
    }

    flash_active_address += 4;

    return EEPROM_STATE_OPERATION_OK;
}

/*********************************************************************************************************/
/**
 * @brief
 * @retval EEPROM_STATE_OPERATION_OK, EEPROM_STATE_NO_ACTIVE_PAGE, EEPROM_STATE_FLASH_ERROR
 ***********************************************************************************************************/
static eeprom_state_e _eeprom_transfer_page(void)
{
    uint8_t flash_status;
    eeprom_state_e eeprom_status;
    uint32_t new_page, old_page, i;
    uint16_t var_data;

    /* determine source (old) and target (new) pages */
    eeprom_status = _eeprom_find_actvie_page(EEPROM_STATE_READ_PAGE);

    if (eeprom_status == EEPROM_STATE_PAGE1_ACTIVE)
    {
        new_page = EEPROM_EMU_PAGE0_BASE_ADDR;
        old_page = EEPROM_EMU_PAGE1_BASE_ADDR;
        flash_active_page = EEPROM_STATE_PAGE0_ACTIVE;
    }
    else if (eeprom_status == EEPROM_STATE_PAGE0_ACTIVE)
    {
        new_page = EEPROM_EMU_PAGE1_BASE_ADDR;
        old_page = EEPROM_EMU_PAGE0_BASE_ADDR;
        flash_active_page = EEPROM_STATE_PAGE1_ACTIVE;
    }
    else
    {
        return EEPROM_STATE_NO_ACTIVE_PAGE;
    }

    /* Step 1: Erase new page (ensures clean ECC state, both header words → 0xFFFFFFFF) */
    flash_status = _eeprom_port_erase_page(new_page);

    if (flash_status)
    {
        return EEPROM_STATE_FLASH_ERROR;
    }

    /* Step 2: Write valid flag on new page → marks page as transfer target
     *         (each header word written EXACTLY once, ECC-safe) */
    flash_status = _eeprom_port_program_word(new_page + PAGE_HDR_VALID_OFFSET,
                                             FLASH_VALID_VALUE);

    if (flash_status)
    {
        return EEPROM_STATE_FLASH_ERROR;
    }

    /* Init write pointer to data area (skip 2-word header) */
    flash_active_address = new_page + PAGE_HDR_DATA_OFFSET;

    /* Step 3: Copy all valid virtual variables from old page to new page */

    for (i = 0; i < EEPROM_EMU_LENGTH; i++)
    {
        eeprom_status = bsp_eeprom_read(ADDR_MAP(i), &var_data);

        if (eeprom_status != EEPROM_STATE_DATA_NOT_FOUND)
        {
            eeprom_status = _eeprom_write_actvie_page(ADDR_MAP(i), var_data);

            if (eeprom_status != EEPROM_STATE_OPERATION_OK)
            {
                return eeprom_status;
            }
        }
    }

    /* Step 4: Write active flag on new page → marks transfer complete
     *         (new page now fully ACTIVE, both words written once) */
    flash_status = _eeprom_port_program_word(new_page + PAGE_HDR_ACTIVE_OFFSET,
                                             FLASH_ACTIVE_VALUE);

    if (flash_status)
    {
        return EEPROM_STATE_FLASH_ERROR;
    }

    /* Step 5: Erase old page (source data no longer needed) */
    flash_status = _eeprom_port_erase_page(old_page);

    if (flash_status)
    {
        return EEPROM_STATE_FLASH_ERROR;
    }

    return EEPROM_STATE_OPERATION_OK;
}

/**
 * @}
 */

/**
 * @}
 */
