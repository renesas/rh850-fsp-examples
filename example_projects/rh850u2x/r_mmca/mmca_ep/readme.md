# MMCA Controller Example Documentation
## Introduction

This document provides step-by-step instructions for configuring and executing the MMCA example on Renesas RH850 U2x MCUs. It includes hardware prerequisites, setup procedures, API reference, and operational workflow.

**Note**: The software is intended for reference purposes only. Renesas Electronics Corporation does not guarantee its operation. Please evaluate thoroughly in your environment before use.

### Required Resources

To build and run the MMCA example project, the following resources are needed.

#### Hardware

* Renesas RH850 U2C8 MCUs (e.g., R7F702600AFABB-C)
* Piggyback Board: Y-RH850-U2C-292PIN-PB-T1-V1
* E2 Debugger for programming and debugging support
* eMMC device (SFEM4096B1EA1TO is used in this example)

#### Software

* FSP version **v1.1.0** or later.
* Compiler **CCRH v2.08.00**.
* e2studio **2026-10.1** or later.
* MMCA example project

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

![mmca](images/mmca_stack_configuration.png "MMCA Stack Configuration")

## FSP Modules Used ##

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name | Function                                                   | Searchable Keyword |
| ----------- | ---------------------------------------------------------- | ------------------ |
| r_mmca      | MMC/eMMC controller driver for block read/write operations | MMCA               |

## Module Configuration Notes ##

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2x MCUs hardware user manual or by the hardware specification of the MMCA used and the actual situation when running the sample application.

| Module         | Parameter             | Default Value | Used Value              |
| -------------- | --------------------- | :-----------: | :---------------------: |
| MMCA (r_mmca)  | Name                  | g_mmca0       | g_mmca0                 |
| MMCA (r_mmca)  | Channel               | 0             | 0                       |
| MMCA (r_mmca)  | Bus Width             | 1-bit         | 1-bit                   |
| MMCA (r_mmca)  | Callback              | NULL          | mmca_example_callback   |

Configure the MMCA module in the Stacks tab and assign MMCA0 pins in the Pins tab according to your hardware connections.

## API Usage ##

The table below lists the MMCA API used at the application layer by this example project.

| API Name              | Usage                                                                  |
| --------------------- | ---------------------------------------------------------------------- |
| R_MMCA_Open           | Open and initialize the MMCA driver.                                   |
| R_MMCA_MediaInit      | Detect and initialize the eMMC device, retrieve device information.    |
| R_MMCA_Write          | Write one or more sectors of data to the eMMC device.                  |
| R_MMCA_Read           | Read one or more sectors of data from the eMMC device.                 |
| R_MMCA_Close          | Close the MMCA driver and release resources.                           |

## Verifying operation ##

### Import Example Project

1. Open e2studio.
2. Import the Example project.
3. Generate project content in the configuration tool.
4. Build the project.

![mmca](images/mmca_build_result.png "MMCA Build Result")

###### Code Execution Flow ######

The application demonstrates a basic write/read/verify operation using the MMCA driver. The following steps occur during execution:

**1:** Prepare write data
- Fill `g_write_buff` with an incrementing byte pattern (0x00 to 0xFF).

**2:** Open MMCA driver
- Call `R_MMCA_Open()` with `g_mmca0.p_ctrl` and `g_mmca0.p_cfg`.
- Check return value with assert.

**3:** Initialize eMMC media
- Call `R_MMCA_MediaInit()` to detect and initialize the eMMC device.
- Device information (sector count, block size, etc.) is retrieved.

**4:** Write one sector to eMMC
- Call `R_MMCA_Write()` to write `g_write_buff` (512 bytes) to sector 0.
- Wait in a loop until `g_mmca_transfer_complete` is set by the callback.

**5:** Read back one sector from eMMC
- Call `R_MMCA_Read()` to read sector 0 into `g_read_buff`.
- Wait in a loop until `g_mmca_transfer_complete` is set by the callback.

**6:** Verify data integrity
- Call `memcmp()` to verify `g_read_buff` matches `g_write_buff`.
- If data mismatches, assert fires.

**7:** Close MMCA driver
- Call `R_MMCA_Close()`.
- Check return value with assert.


![mmca](images/mmca_execute_result.png "MMCA Example Result")
