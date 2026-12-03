# Introduction #

This document describes how to configure and run a LittleFS SPI Flash example on Renesas RH850 U2x MCUs. The `rm_littlefs_spi_flash` middleware integrates the LittleFS file system with SPI NOR flash storage (via `r_sfma`), providing a lightweight, flash-friendly filesystem for embedded applications. It covers hardware requirements, configuration, API usage, and operation sequence.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the LittleFS example project, the following resources are needed.

### Hardware ###

* Renesas RH850 U2A16 MCUs (e.g., R7F702300BEBBC-C)
* Piggyback Board: Y-RH850-U2A-516PIN-PB-T1-V1
* E2 Debugger for programming and debugging support
* SPI flash device (W25Q64FV is used in this example)

#### Software

* FSP version **v1.1.0** or later.
* Compiler **CCRH v2.08.00**.
* e2studio **2026-10.1** or later.
* LittleFS example project

## Hardware Connections ##

This example uses `rm_littlefs_spi_flash` (backed by `r_sfma`) as the storage backend. Connect the SPI NOR flash device to the SFMA peripheral pins:

| Name      | Description        | Direction    | Pin    |
|-----------|--------------------|--------------|--------|
| SFMA0CLK  | SFMA clock output  | Output       | P17_5  |
| SFMA0IO0  | Data 0 I/O         | Input/Output | P17_3  |
| SFMA0IO1  | Data 1 I/O         | Input/Output | P17_2  |
| SFMA0IO2  | Data 2 I/O         | Input/Output | P17_1  |
| SFMA0IO3  | Data 3 I/O         | Input/Output | P17_0  |
| SFMA0SSL  | SFMA device select | Output       | P17_4  |

## Related Collateral References ##

Please refer to the [LittleFS documentation](https://github.com/ARMmbed/littlefs) for further details.

# Project Notes #

## Sample Application Block Diagram ##

![littlefs_spi_flash](images/littlefs_spi_flash_configuration.png "LittleFS Stack Configuration")

## FSP Modules Used ##

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name             | Function                                                                                    | Searchable Keyword |
| ----------------------- | ------------------------------------------------------------------------------------------- | ------------------ |
| rm_littlefs_spi_flash   | LittleFS middleware providing a lightweight, flash-friendly filesystem interface on SPI NOR flash. | Storage            |
| r_sfma                  | Serial Flash Memory Access driver (lower-level hardware interface for SPI NOR flash).       | SFMA               |

## Module Configuration Notes ##

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2x MCUs hardware user manual or by the hardware specification used and the actual situation when running the sample application.

| Module                                | Parameter                      | Default Value                    | Used Value                       |
| ------------------------------------- | ------------------------------ | :------------------------------: | :------------------------------: |
| LittleFS on SPI Flash (rm_littlefs_spi_flash) | Name                 | g_rm_littlefs0         | g_rm_littlefs_spi_flash0         |
| LittleFS on SPI Flash (rm_littlefs_spi_flash) | Flash Instance Name    | g_sfma0                          | g_sfma0                          |
| LittleFS on SPI Flash (rm_littlefs_spi_flash) | Delay Callback         | NULL                             | g_rm_littlefs_spi_flash_callback |
| LittleFS on SPI Flash (rm_littlefs_spi_flash) | Read Size              | 1                                | 1                                |
| LittleFS on SPI Flash (rm_littlefs_spi_flash) | Program Size           | 4                                | 4                                |
| LittleFS on SPI Flash (rm_littlefs_spi_flash) | Block Size (bytes)     | 4096                             | 4096                             |
| LittleFS on SPI Flash (rm_littlefs_spi_flash) | Block Cycles           | 1000                             | 1024                             |
| LittleFS on SPI Flash (rm_littlefs_spi_flash) | Cache Size             | 64                               | 64                               |
| LittleFS on SPI Flash (rm_littlefs_spi_flash) | Lookahead Size         | 16                               | 16                               |
| LittleFS on SPI Flash (rm_littlefs_spi_flash) | Memory Start Address Offset | 0                            | 0                                |
| LittleFS on SPI Flash (rm_littlefs_spi_flash) | Memory Size (bytes)    | 33554432 (32MB)                  | 4194304 (4MB)                    |
| LittleFS on SPI Flash (rm_littlefs_spi_flash) | Poll Status Count      | 100000                           | 100000                           |
| SFMA (r_sfma)                         | Name                         | g_sfma0                          | g_sfma0                          |
| SFMA (r_sfma)                         | Sector Erase Size            | 4096                             | 4096                             |

Configure the `rm_littlefs_spi_flash` stack in the Stacks tab with `r_sfma` as the lower-level storage interface. Assign SFMA0 pins in the Pins tab according to the hardware connections section.

## API Usage ##

The table below lists the API used at the application layer by this example project.

| API Name                         | Usage                                                                        |
| -------------------------------- | ---------------------------------------------------------------------------- |
| rm_littlefs_spi_flash_open       | Open and initialize the LittleFS SPI Flash middleware instance.              |
| rm_littlefs_spi_flash_close      | Close the LittleFS SPI Flash middleware instance and release resources.      |
| lfs_format                       | Format the flash storage with LittleFS filesystem structure.                 |
| lfs_mount                        | Mount the LittleFS filesystem and prepare for file operations.               |
| lfs_file_open                    | Open or create a file on the mounted filesystem.                             |
| lfs_file_write                   | Write data to an open file.                                                  |
| lfs_file_read                    | Read data from an open file.                                                 |
| lfs_file_close                   | Close an open file and flush any pending writes.                             |
| lfs_unmount                      | Unmount the LittleFS filesystem.                                             |

## Verifying operation ##

### Import Example Project

1. Open e2studio.
2. Import the Example project.
3. Generate project content in the configuration tool.
4. Build the project.

> **Note:** If CC-RH runs without a paid license, the build can end with `1 warnings` (W0561017, license evaluation expired). This does not affect the example.

![littlefs_spi_flash](images/littlefs_spi_flash_build_result.png "LittleFS SPI Flash Build Results")

### Code Execution Flow ###

The application demonstrates creating a directory, writing and reading files using LittleFS on SPI NOR flash storage.

**1:** Open LittleFS SPI Flash middleware and format the filesystem
- Call `RM_LITTLEFS_SPI_FLASH_Open()` to initialize the middleware.
- Call `lfs_format()` to format the SPI flash storage.

**2:** Mount filesystem and create directory
- Call `lfs_mount()` to mount the filesystem.
- Call `lfs_mkdir()` to create "breakfast" directory.

**3:** Write file
- Call `lfs_file_open()` (or `lfs_file_opencfg()` if `LFS_NO_MALLOC`) to create file "breakfast/toast".
- Call `lfs_file_write()` to write "butter" string 10 times.
- Call `lfs_file_close()` to close the file.

**4:** Unmount and remount filesystem
- Call `lfs_unmount()` then `lfs_mount()` to ensure data is persisted.

**5:** Read and verify file contents
- Call `lfs_file_open()` to open "breakfast/toast" for reading.
- Call `lfs_file_read()` in a loop to read back the content into buffer.
- Set breakpoint at `memcmp(buffer, contents, len)` to inspect and verify the read data matches the written data (as shown in image).
![littlefs_spi_flash](images/littlefs_spi_flash_execute_result.png "LittleFS SPI Flash Execute Result")

- Call `lfs_file_close()` to close the file.

**6:** Cleanup
- Call `lfs_unmount()` to safely unmount the filesystem.
- Call `RM_LITTLEFS_SPI_FLASH_Close()` to release resources.
