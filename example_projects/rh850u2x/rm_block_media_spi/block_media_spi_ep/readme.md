# Introduction #

This document describes how to configure and run a Block Media SPI example on Renesas RH850 U2x MCUs. The `rm_block_media_spi` middleware provides a standardized block I/O interface over the `r_sfma` (Serial Flash Memory Access) driver, enabling access to SPI NOR flash as a block device. It covers hardware requirements, configuration, API usage, and operation sequence.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the Block Media SPI example project, the following resources are needed.

### Hardware ###

* Renesas RH850 U2C8 MCUs (e.g., R7F702600AFABB-C)
* Piggyback Board: Y-RH850-U2C-292PIN-PB-T1-V1
* E2 debugger
* SPI NOR flash device (e.g., W25Q64FV) connected to SFMA pins

### Software ###

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.

## Hardware Connections ##

Connect the SPI NOR flash device to the SFMA peripheral pins on the piggyback board:

| Name      | Description        | Direction    | Pin    |
|-----------|--------------------|--------------|--------|
| SFMA0CLK  | SFMA clock output  | Output       | P11_7  |
| SFMA0IO0  | Data 0 I/O         | Input/Output | P11_5  |
| SFMA0IO1  | Data 1 I/O         | Input/Output | P11_4  |
| SFMA0IO2  | Data 2 I/O         | Input/Output | P11_3  |
| SFMA0IO3  | Data 3 I/O         | Input/Output | P11_2  |
| SFMA0SSL  | SFMA device select | Output       | P11_6  |

## Related Collateral References ##

None

# Project Notes #

## Sample Application Block Diagram ##

![block_media_spi](./images/block_media_spi_stack_configuration.png "Block Media SPI Stack Configuration")

## FSP Modules Used ##

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name        | Function                                                                               | Searchable Keyword |
| ------------------ | -------------------------------------------------------------------------------------- | ------------------ |
| rm_block_media_spi | Block media middleware providing a standardized block I/O interface over r_sfma.       | Block Media        |
| r_sfma             | Serial Flash Memory Access driver (lower-level driver used by rm_block_media_spi).     | SFMA               |

## Module Configuration Notes ##

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2x MCUs hardware user manual or by the hardware specification of the SFMA used and the actual situation when running the sample application.

| Module                              | Parameter                    | Default Value                    | Used Value                          |
| ----------------------------------- | ---------------------------- | :------------------------------: | :---------------------------------: |
| Block Media SPI (rm_block_media_spi)| Name                         | g_block_media_spi0               | g_block_media_spi0                  |
| Block Media SPI (rm_block_media_spi)| Callback                     | NULL                             | block_media_spi_example_callback    |
| SFMA (r_sfma)                       | Name                         | g_sfma0                          | g_sfma0                             |
| SFMA (r_sfma)                       | SPI Protocol                 | 1S-1S-1S                         | 1S-1S-1S                            |
| SFMA (r_sfma)                       | Address Bytes                | 3                                | 3                                   |
| SFMA (r_sfma)                       | Sector Erase Size            | 4096                             | 4096                                |

Configure the rm_block_media_spi module in the Stacks tab (add `rm_block_media_spi` with `r_sfma` as the lower-level module). Assign SFMA0 pins in the Pins tab.

Configure the SFMA0 pin assignment:

![block_media_spi](./images/block_media_spi_pin_config.png "Block Media SPI Pin Configuration")

## API Usage ##

The table below lists the Block Media SPI API used at the application layer by this example project.

| API Name                        | Usage                                                                          |
| ------------------------------- | ------------------------------------------------------------------------------ |
| RM_BLOCK_MEDIA_SPI_Open         | Open and initialize the block media SPI middleware.                            |
| RM_BLOCK_MEDIA_SPI_StatusGet    | Get media status to verify the device is ready.                                |
| RM_BLOCK_MEDIA_SPI_InfoGet      | Get media information (block count, block size).                               |
| RM_BLOCK_MEDIA_SPI_Erase        | Erase one or more blocks on the SPI NOR flash (required before write).         |
| RM_BLOCK_MEDIA_SPI_Write        | Write one or more blocks of data to the SPI NOR flash.                         |
| RM_BLOCK_MEDIA_SPI_Read         | Read one or more blocks of data from the SPI NOR flash.                        |
| RM_BLOCK_MEDIA_SPI_Close        | Close the block media SPI middleware and release resources.                    |

## Verifying operation ##

### Import Example Project

1. Open e2studio.
2. Import the Example project.
3. Generate project content in the configuration tool.
4. Build the project.

![block_media_spi](./images/block_media_spi_build_result.png "Block Media SPI Build Results")

###### Code Execution Flow ######

The application demonstrates erase, write, read, and verify operations using the Block Media SPI middleware. The following steps occur during execution:

**1:** Prepare write data
- Fill `g_write_buff` with an incrementing byte pattern (0x00 to 0xFF).

**2:** Open block media SPI middleware
- Call `RM_BLOCK_MEDIA_SPI_Open()` with `g_block_media_spi0.p_ctrl` and `g_block_media_spi0.p_cfg`.
- Check return value with assert.

**3:** Get status and media information
- Call `RM_BLOCK_MEDIA_SPI_StatusGet()` to verify the device is accessible.
- Call `RM_BLOCK_MEDIA_SPI_InfoGet()` to retrieve block size and block count.

**4:** Erase block 0
- Call `RM_BLOCK_MEDIA_SPI_Erase()` to erase block address 0.
- SPI NOR flash must be erased before writing.
- Wait in a loop until `g_operation_complete` is set by the callback.

**5:** Write one block to SPI NOR flash
- Call `RM_BLOCK_MEDIA_SPI_Write()` to write `g_write_buff` to block address 0.
- Wait in a loop until `g_operation_complete` is set by the callback.

**6:** Read back one block from SPI NOR flash
- Call `RM_BLOCK_MEDIA_SPI_Read()` to read block address 0 into `g_read_buff`.
- Wait in a loop until `g_operation_complete` is set by the callback.

**7:** Verify data integrity
- Call `memcmp()` to verify `g_read_buff` matches `g_write_buff`.
- If data mismatches, assert fires.

**8:** Close block media SPI middleware
- Call `RM_BLOCK_MEDIA_SPI_Close()`.
- Check return value with assert.

![block_media_spi](./images/block_media_spi_execute_result.png "Block Media SPI Execute Result")