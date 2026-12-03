# Introduction #

This document describes how to configure and run an r_flash (Data Flash) example on Renesas RH850 U2x MCUs. It covers hardware requirements, configuration, API usage, and operation sequence. The example demonstrates non-BGO (polling mode) erase, write, and verify operations on the internal Data Flash.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the r_flash example project, the following resources are needed.

### Hardware ###

* Renesas RH850 U2C8 MCUs (e.g., R7F702600AFABB-C)
* Piggyback Board: Y-RH850-U2C-292PIN-PB-T1-V1
* E2 debugger

### Software ###

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.
* Flash example project

## Hardware Connections ##

Flash is an internal peripheral. No external pin connections are required for this example.

## Related Collateral References ##

None

# Project Notes #

## Sample Application Block Diagram ##

![r_flash](images/r_flash_stack_configuration.png "r_flash Stack Configuration")

## FSP Modules Used ##

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name | Function                                              | Searchable Keyword |
| ----------- | ----------------------------------------------------- | ------------------ |
| r_flash     | Internal Data Flash erase / write / verify operations | flash              |

## Module Configuration Notes ##

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2C8 MCUs hardware user manual and the actual situation when running the sample application.

| Module           | Parameter                        | Default Value | Used Value |
| ---------------- | -------------------------------- | :-----------: | :--------: |
| Flash (r_flash)  | Name                             | g_flash0      | g_flash0   |
| Flash (r_flash)  | Data Flash Background Operation  | Disabled      | Disabled   |
| Flash (r_flash)  | Callback                         | NULL          | NULL       |
| Flash (r_flash)  | Flash Ready Interrupt Priority   | Disabled      | Disabled   |
| Flash (r_flash)  | Flash Error Interrupt Priority   | Disabled      | Disabled   |
| Common           | Code Flash Programming Enable    | Disabled      | Disabled   |
| Common           | Data Flash Programming Enable    | Enabled       | Enabled    |

Configure the Flash module in the Stacks tab as shown below.

![r_flash](images/r_flash_stack_configuration.png "r_flash Stack Configuration")

## API Usage ##

The table below lists the r_flash API used at the application layer by this example project.

| API Name        | Usage                                                       |
| --------------- | ----------------------------------------------------------- |
| R_FLASH_Open    | Open and initialize the Flash driver.                       |
| R_FLASH_Erase   | Erase one data flash block at the target address.           |
| R_FLASH_Write   | Write a data buffer to the erased data flash block.         |
| R_FLASH_Close   | Close the Flash driver and release resources.               |

## Verifying operation ##

### Import Example Project

1. Open e2studio.
2. Import the Example project.
3. Generate project content in the configuration tool.
4. Build the project.

> **Note:** If CC-RH runs without a paid license, the build can end with `1 warnings` (W0561017, license evaluation expired). This does not affect the example.

![r_flash](images/r_flash_build_result.png "r_flash Build Result")

###### Code Execution Flow ######

The application demonstrates a basic erase/write/verify operation on the internal Data Flash using the r_flash driver (non-BGO / polling mode). The following steps occur during execution:

**1:** Prepare write data
- Fill `g_src[64]` with an alphabetic pattern (`'A'` to `'Z'` repeating).

**2:** Open Flash driver
- Call `R_FLASH_Open()` with `g_flash0_ctrl` and `g_flash0_cfg`.
- Check return value with assert.

**3:** Erase Data Flash block
- Call `R_FLASH_Erase()` to erase 1 block at `FLASH_DF_TARGET_BLOCK`.
- Check return value with assert.

**4:** Write data to Data Flash
- Call `R_FLASH_Write()` to write `g_src` (64 bytes) to `FLASH_DF_TARGET_BLOCK`.
- Check return value with assert.

**5:** Verify data integrity
- Call `memcmp()` to verify the written data matches `g_src`.
- If data mismatches, assert fires.

**6:** Close Flash driver
- Call `R_FLASH_Close()`.
- Check return value with assert.

**7:** Halt
- Spin in an infinite `while(1)` loop. Example completed successfully.

![r_flash](images/r_flash_execute_result.png "r_flash Example Result")
