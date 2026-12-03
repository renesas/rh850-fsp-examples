# SFMA Controller Example Documentation
## Introduction

This document provides step-by-step instructions for configuring and executing the SFMA example on Renesas RH850 U2x MCUs. It includes hardware prerequisites, setup procedures, API reference, and operational workflow.

**Note**: The software is intended for reference purposes only. Renesas Electronics Corporation does not guarantee its operation. Please evaluate thoroughly in your environment before use.

### Required Resources

To build and run the SFMA example project, the following resources are needed.

#### Hardware

* Renesas RH850 U2B10 MCUs (e.g., R7F70254xAFABB-C)
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
* E2 Debugger for programming and debugging support
* SPI flash device (W25Q64FV is used in this example)

#### Software

* FSP version **v1.1.0** or later.
* Compiler **CCRH v2.08.00**.
* e2studio **2026-10.1** or later.
* SFMA example project

#### Related Collateral References

None.

## Project Notes

### Sample Application Block Diagram
![sfma](images/sfma_block_diagram.png "SFMA block diagram")

### FSP Modules Used

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

| Module Name | Function                            | Searchable Keyword |
| ----------- | ----------------------------------- | ------------------ |
| r_sfma      | SFMA for serial flash memory access | SFMA               |

### Module Configuration Notes

The following parameter values apply to U2B10 devices with the specified pin assignments; all other parameters remain at their default settings.
| Parameter | Used Value |
| --------- | ---------- |
| SFMA0CLK  | P20_4      |
| SFMA0IO0  | P20_0      |
| SFMA0IO1  | P20_1      |
| SFMA0IO2  | P20_2      |
| SFMA0IO3  | P20_3      |
| SFMA0SSL  | P20_5      |

### API Usage

The table below lists the SFMA API used at the application layer by this example project.

| API Name              | Function                                                |
| --------------------- | --------------------------------------------------------|
| R_SFMA_Open           | Open and initialize the SFMA module                     |
| R_SFMA_Close          | Close the SFMA module and release resources             |
| R_SFMA_Erase          | Erase data from the serial flash memory                 |
| R_SFMA_Write          | Write data to the serial flash memory                   |
| R_SFMA_DirectTransfer | Direct transfer of data to/from the serial flash        |
| R_SFMA_DirectWrite    | Direct write command to the serial flash                |
| R_SFMA_DirectRead     | Direct read data from the serial flash                  |
| R_SFMA_StatusGet      | Get the current write-in-progress status of the device  |

---

### Verifying Operation

#### Build Example Project
Follow the steps below to build this sample program in e2studio:

**Step 1:** Click **Generate Project Content**.

![Generate Project Content](images/sfma_build_example_project_0.png)

**Step 2:** Click **Build** to compile the project.

![Build Project](images/sfma_build_example_project_1.png)

**Step 3:** Confirm the build completed successfully. License warnings can be ignored.

![Build Result](images/sfma_build_example_project_2.png)

#### Code Execution Flow
- Program data to flash using the SFMA Direct Transfer API (Page Program command).

- Read back the data using the SFMA Direct Transfer API (Standard Read command).

- Read JEDEC ID to verify manufacturer information.

- Erase the programmed area to reset before new programming.

- Program data using the SFMA Direct Write API.

- Read back and verify data using the SFMA Direct Read API.

- Erase the programmed area for cleanup.
