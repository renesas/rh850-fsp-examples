# Introduction #

This document describes how to configure and run a FatFS Block Media example on Renesas RH850 U2x MCUs. The `rm_fatfs_block_media` middleware integrates the FatFS file system with the block media abstraction layer (`rm_block_media`), allowing FAT filesystem operations on any block storage device (eMMC via `rm_block_media_mmc` or SPI NOR flash via `rm_block_media_spi`). It covers hardware requirements, configuration, API usage, and operation sequence.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the FatFS Block Media example project, the following resources are needed.

### Hardware ###

* Renesas RH850 U2C8 MCUs (e.g., R7F702600AFABB-C)
* Piggyback Board: Y-RH850-U2C-292PIN-PB-T1-V1
* E2 Debugger for programming and debugging support
* eMMC device (SFEM4096B1EA1TO is used in this example)

#### Software

* FSP version **v1.1.0** or later.
* Compiler **CCRH v2.08.00**.
* e2studio **2026-10.1** or later.
* FatFS Block Media example project

## Hardware Connections ##

This example uses `rm_block_media_spi` (backed by `r_sfma`) as the storage backend. Connect the SPI NOR flash device to the SFMA peripheral pins:

| Name      | Description        | Direction    | Pin    |
|-----------|--------------------|--------------|--------|
| SFMA0CLK  | SFMA clock output  | Output       | P11_7  |
| SFMA0IO0  | Data 0 I/O         | Input/Output | P11_5  |
| SFMA0IO1  | Data 1 I/O         | Input/Output | P11_4  |
| SFMA0IO2  | Data 2 I/O         | Input/Output | P11_3  |
| SFMA0IO3  | Data 3 I/O         | Input/Output | P11_2  |
| SFMA0SSL  | SFMA device select | Output       | P11_6  |

## Related Collateral References ##

Please refer to the [FatFS documentation](https://elm-chan.org/fsw/ff/) for further details.

# Project Notes #

## Sample Application Block Diagram ##

![fatfs_block_media](images/fatfs_block_media_stack_configuration.png "FatFS Block Media Stack Configuration")

## FSP Modules Used ##

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name             | Function                                                                                    | Searchable Keyword |
| ----------------------- | ------------------------------------------------------------------------------------------- | ------------------ |
| rm_fatfs_block_media    | FatFS middleware integrated with the block media abstraction layer for generic block storage.| Storage            |
| rm_block_media_spi      | Block media middleware providing standardized block I/O over r_sfma (or use rm_block_media_mmc for eMMC). | Block Media |
| r_sfma                  | Serial Flash Memory Access driver (lower-level hardware interface for SPI NOR flash).       | SFMA               |

## Module Configuration Notes ##

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2x MCUs hardware user manual or by the hardware specification used and the actual situation when running the sample application.

| Module                                | Parameter                    | Default Value                    | Used Value                       |
| ------------------------------------- | ---------------------------- | :------------------------------: | :------------------------------: |
| FatFS Block Media (rm_fatfs_block_media) | Name                      | g_rm_fatfs_block_media0          | g_rm_fatfs_block_media0          |
| FatFS Block Media (rm_fatfs_block_media) | Block Media Instance Name | g_block_media_spi0               | g_block_media_spi0               |
| FatFS Block Media (rm_fatfs_block_media) | Total Size (bytes)        | 67108864                         | 67108864                         |
| Block Media SPI (rm_block_media_spi)  | Name                         | g_block_media_spi0               | g_block_media_spi0               |
| SFMA (r_sfma)                         | Name                         | g_sfma0                          | g_sfma0                          |
| SFMA (r_sfma)                         | Sector Erase Size            | 4096                             | 4096                             |

Configure the `rm_fatfs_block_media` stack in the Stacks tab with `rm_block_media_spi` → `r_sfma` as the lower-level storage chain. Assign SFMA0 pins in the Pins tab.

## API Usage ##

The table below lists the API used at the application layer by this example project.

| API Name                         | Usage                                                                        |
| -------------------------------- | ---------------------------------------------------------------------------- |
| RM_FATFS_BLOCK_MEDIA_Open        | Open and initialize the FatFS block media middleware instance.               |
| RM_FATFS_BLOCK_MEDIA_Close       | Close the FatFS block media middleware instance and release resources.       |
| f_mkfs                           | Format the logical drive with a FAT filesystem.                              |
| f_mount                          | Register the work area (FATFS object) for the logical drive.                 |
| f_open                           | Open or create a file on the mounted filesystem.                             |
| f_write                          | Write data to an open file.                                                  |
| f_read                           | Read data from an open file.                                                 |
| f_close                          | Close an open file and flush any pending writes.                             |

## Verifying operation ##

### Import Example Project

1. Open e2studio.
2. Import the Example project.
3. Generate project content in the configuration tool.
4. Build the project.

![fatfs_block_media](images/fatfs_block_media_build_result.png "FatFS Block Media Build Results")

###### Code Execution Flow ######

The application demonstrates creating and reading a file using FatFS on a block media device. The following steps occur during execution:

**1:** Open FatFS block media middleware
- Call `RM_FATFS_BLOCK_MEDIA_Open()` with `g_rm_fatfs_block_media0.p_ctrl` and `g_rm_fatfs_block_media0.p_cfg`.
- Check return value with assert.

**2:** Format the storage device
- Call `f_mkfs("0:", ...)` to create a FAT filesystem on logical drive `"0:"`.
- Check return value with assert.

**3:** Mount the filesystem
- Call `f_mount(&fs, "0:", 0)` to register the work area for drive `"0:"`.
- Check return value with assert.

**4:** Create and write a file
- Call `f_open(&fil, "0:hello.txt", FA_CREATE_ALWAYS | FA_WRITE)` to create the file.
- Call `f_write()` to write the string `"Hello, World!\r\n"` to the file.
- Call `f_close()` to flush and close the file.

**5:** Read back the file
- Call `f_open(&fil, "0:hello.txt", FA_READ)` to re-open the file for reading.
- Call `f_read()` to read the contents into `read_buff`.
- Call `f_close()` to close the file.

**6:** Verify data integrity
- Call `memcmp()` to verify `read_buff` matches `write_buff`.
- If data mismatches, assert fires.

**7:** Close FatFS block media middleware
- Call `RM_FATFS_BLOCK_MEDIA_Close()`.
- Check return value with assert.

![fatfs_block_media](images/fatfs_block_media_execute_result.png "FatFS Block Media Execute Result")