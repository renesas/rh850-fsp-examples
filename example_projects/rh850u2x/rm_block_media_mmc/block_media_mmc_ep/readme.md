# Introduction #

This document describes how to configure and run a Block Media MMC example on Renesas RH850 U2x MCUs. The `rm_block_media_mmc` middleware provides a standardized block I/O interface over the `r_mmca` (MMC Controller A) driver. It covers hardware requirements, configuration, API usage, and operation sequence.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the Block Media MMC example project, the following resources are needed.

### Hardware ###

* Renesas RH850 U2C8 MCUs (e.g., R7F702600AFABB-C)
* Piggyback Board: Y-RH850-U2C-292PIN-PB-T1-V1
* E2 Debugger for programming and debugging support
* eMMC device (SFEM4096B1EA1TO is used in this example)

#### Software

* FSP version **v1.1.0** or later.
* Compiler **CCRH v2.08.00**.
* e2studio **2026-10.1** or later.
* Block Media MMC example project

## Hardware Connections ##

Connect the eMMC device to the MMCA0 peripheral pins. Configure the pins in the FSP Pin Configurator according to your board schematic:

| Signal      | Description             |
|-------------|-------------------------|
| MMCA0CLK    | MMC clock output        |
| MMCA0CMD    | MMC command I/O         |
| MMCA0DAT0   | MMC data bit 0          |
| MMCA0DAT1   | MMC data bit 1          |
| MMCA0DAT2   | MMC data bit 2          |
| MMCA0DAT3   | MMC data bit 3          |

## Related Collateral References ##

None

# Project Notes #

## Sample Application Block Diagram ##

![block_media_mmc](images/block_media_mmc_stack_configuration.png "Block Media MMC Stack Configuration")

## FSP Modules Used ##

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name        | Function                                                                           | Searchable Keyword |
| ------------------ | ---------------------------------------------------------------------------------- | ------------------ |
| rm_block_media_mmc | Block media middleware providing a standardized block I/O interface over r_mmca.   | Block Media        |
| r_mmca             | MMC/eMMC controller driver (lower-level driver used by rm_block_media_mmc).        | MMCA               |

## Module Configuration Notes ##

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2x MCUs hardware user manual or by the hardware specification of the MMCA used and the actual situation when running the sample application.

| Module                              | Parameter               | Default Value                      | Used Value                          |
| ----------------------------------- | ----------------------- | :--------------------------------: | :---------------------------------: |
| BSP                                 | Main stack size (bytes) | 0x400                              | 0x1000                              |
| Block Media MMC (rm_block_media_mmc)| Name                    | g_block_media_mmc0                 | g_block_media_mmc0                  |
| Block Media MMC (rm_block_media_mmc)| Callback                | NULL                               | block_media_mmc_example_callback    |
| MMCA (r_mmca)                       | Name                    | g_mmca0                            | g_mmca0                             |
| MMCA (r_mmca)                       | Channel                 | 0                                  | 0                                   |
| MMCA (r_mmca)                       | Bus Width               | 1-bit                              | 1-bit                               |

Configure the rm_block_media_mmc module in the Stacks tab (add `rm_block_media_mmc` with `r_mmca` as the lower-level module). Assign MMCA0 pins in the Pins tab.

## API Usage ##

The table below lists the Block Media MMC API used at the application layer by this example project.

| API Name                        | Usage                                                                       |
| ------------------------------- | --------------------------------------------------------------------------- |
| RM_BLOCK_MEDIA_MMC_Open         | Open and initialize the block media MMC middleware.                         |
| RM_BLOCK_MEDIA_MMC_MediaInit    | Detect and initialize the eMMC device.                                      |
| RM_BLOCK_MEDIA_MMC_StatusGet    | Get media status to verify the device is ready.                             |
| RM_BLOCK_MEDIA_MMC_InfoGet      | Get media information (block count, block size).                            |
| RM_BLOCK_MEDIA_MMC_Write        | Write one or more blocks of data to the eMMC device.                        |
| RM_BLOCK_MEDIA_MMC_Read         | Read one or more blocks of data from the eMMC device.                       |
| RM_BLOCK_MEDIA_MMC_Close        | Close the block media MMC middleware and release resources.                 |

## Verifying operation ##

### Import Example Project

1. Open e2studio.
2. Import the Example project.
3. Generate project content in the configuration tool.
4. Build the project.

![block_media_mmc](images/block_media_mmc_build_result.png "Block Media MMC Build Result")

###### Code Execution Flow ######

The application demonstrates write, read, and verify operations using the Block Media MMC middleware. The following steps occur during execution:

**1:** Prepare write data
- Fill `g_write_buff` with an incrementing byte pattern (0x00 to 0xFF).

**2:** Open block media MMC middleware
- Call `RM_BLOCK_MEDIA_MMC_Open()` with `g_block_media_mmc0.p_ctrl` and `g_block_media_mmc0.p_cfg`.
- Check return value with assert.

**3:** Initialize eMMC media
- Call `RM_BLOCK_MEDIA_MMC_MediaInit()` to detect and initialize the eMMC device.

**4:** Verify media is ready
- Call `RM_BLOCK_MEDIA_MMC_StatusGet()` and assert that `status.initialized` is true.
- Call `RM_BLOCK_MEDIA_MMC_InfoGet()` to retrieve block size and block count.

**5:** Write one block to eMMC
- Call `RM_BLOCK_MEDIA_MMC_Write()` to write `g_write_buff` to block address 0.
- Wait in a loop until `g_operation_complete` is set by the callback.

**6:** Read back one block from eMMC
- Call `RM_BLOCK_MEDIA_MMC_Read()` to read block address 0 into `g_read_buff`.
- Wait in a loop until `g_operation_complete` is set by the callback.

**7:** Verify data integrity
- Call `memcmp()` to verify `g_read_buff` matches `g_write_buff`.
- If data mismatches, assert fires.

**8:** Close block media MMC middleware
- Call `RM_BLOCK_MEDIA_MMC_Close()`.
- Check return value with assert.

![block_media_mmc](images/block_media_mmc_execute_result.png "Block Media MMC Execute Result")