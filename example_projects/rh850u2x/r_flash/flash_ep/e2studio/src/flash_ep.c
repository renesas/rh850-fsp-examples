/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "flash_ep.h"

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/

/* Source buffer filled with pattern data before each write operation */
static uint8_t g_src[TRANSFER_LENGTH];

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * @brief  Erase, write, and verify one data flash block (non-BGO / polling mode).
 *
 * Steps:
 *  1. Fill g_src[] with alphabetic pattern ('A'..'Z' repeating).
 *  2. Open the flash driver.
 *  3. Erase one data flash block at FLASH_DF_TARGET_BLOCK.
 *  4. Write TRANSFER_LENGTH bytes from g_src to FLASH_DF_TARGET_BLOCK.
 *  5. Verify written data with memcmp().
 *  6. Close the flash driver.
 **********************************************************************************************************************/
void flash_ep_entry(void)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Step 1: Fill source buffer with known alphabetic pattern */
    for (uint32_t i = 0; i < TRANSFER_LENGTH; i++)
    {
        g_src[i] = (uint8_t) ('A' + (i % 26));
    }

    /* Step 2: Open the flash driver */
    err = R_FLASH_Open(&g_flash0_ctrl, &g_flash0_cfg);
    assert(FSP_SUCCESS == err);

    /* Step 3: Erase one data flash block */
    err = R_FLASH_Erase(&g_flash0_ctrl, FLASH_DF_TARGET_BLOCK, 1);
    assert(FSP_SUCCESS == err);

    /* Step 4: Write data to data flash */
    err = R_FLASH_Write(&g_flash0_ctrl,
                        (uint32_t) g_src,
                        FLASH_DF_TARGET_BLOCK,
                        FLASH_EXAMPLE_WRITE_SIZE);
    assert(FSP_SUCCESS == err);

    /* Step 5: Verify the data was written correctly */
    assert(0 == memcmp(g_src, (uint8_t *) FLASH_DF_TARGET_BLOCK, FLASH_EXAMPLE_WRITE_SIZE));

    /* Step 6: Close the flash driver */
    err = R_FLASH_Close(&g_flash0_ctrl);
    assert(FSP_SUCCESS == err);
}