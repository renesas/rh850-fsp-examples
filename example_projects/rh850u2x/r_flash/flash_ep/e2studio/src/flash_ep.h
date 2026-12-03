#ifndef FLASH_EP_H_
#define FLASH_EP_H_

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "hal_data.h"
#include <string.h>
#include <assert.h>

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/* Number of bytes to write in one operation */
#define TRANSFER_LENGTH          (64U)

/* Number of bytes passed to R_FLASH_Write (must equal TRANSFER_LENGTH) */
#define FLASH_EXAMPLE_WRITE_SIZE (TRANSFER_LENGTH)

/* Target Data Flash block address - RH850 U2Cx data flash base address.
 * Adjust this value to match your specific device's data flash start address
 * as documented in the hardware user manual. */
#ifndef FLASH_DF_TARGET_BLOCK
 #define FLASH_DF_TARGET_BLOCK   (0xFF200000U)
#endif

/***********************************************************************************************************************
 * Function prototypes
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * @brief  Erase, write, and verify one data flash block (non-BGO / polling mode).
 *
 * Fills an internal 64-byte buffer with an alphabetic pattern, erases one data
 * flash block at FLASH_DF_TARGET_BLOCK, writes the buffer, then verifies the
 * written contents with memcmp().  All operations are polled (no interrupt /
 * background operation).
 **********************************************************************************************************************/
void flash_ep_entry(void);

#endif /* FLASH_EP_H_ */