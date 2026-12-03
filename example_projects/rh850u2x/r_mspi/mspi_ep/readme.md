### Introduction

This example demonstrates the use of the Multichannel Serial Peripheral Interface (MSPI) on the RH850 MCU platform.

**Note**: The targeted software for this application is only to be used as reference purposes only and Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out a thorough evaluation in a suitable environment.

---
### Required Resources

To build and run the MSPI example project, the following resources are needed.

---
### Hardware

* Renesas RH850 U2B10 (R7F70254xFABG-C)
* Piggyback Board: Y-RH850-U2B10-468PIN-PB-T1-V1
* E2 emulator

---
### Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.

---
### Sample Application Block Diagram

None

---
### FSP Modules Used

| Module Name  | Usage                                                            | Searchable Keyword |
|--------------|------------------------------------------------------------------|--------------------|
| r_mspi | MSPI driver for Multichannel Serial Peripheral Interface                        | MSPI         |
| r_ioport     | Pin configuration and initialization                             | IOPORT             |
| BSP MCU config| BSP configuration for MCU                                       | BSP                |

---
### Main Features Demonstrated

- **Invoked interrupt**
    Software interrupts are invoked by software to interrupt the usual execution of the currently running program and jump to a predesignated code called the interrupt service routine (ISR) to handle the interrupt request.

**1. Module Configuration Notes**
![mspi](images/MSPI_EP_config.png "Config module")

---
### Operation

1. Reset or power-cycle the board.
2. Flash the project to the RH850 U2B10 board.
3. Observe whether checkpoints are passed.
![mspi](images/MSPI_EP.png "Basic example")
**Expected Result:**
After all checkpoints are successfully passed, the execution will remain in the infinite loop (while(1)).
---
### API Usage

The table below lists the MSPI API used at the application layer by this example project.

| API Name                       | Usage                                            |
| ------------------------------ | ------------------------------------------------ |
| R_MSPI_Open              | This API is used to open the driver and initializes the hardware.       |
| R_MSPI_Read           | This API is used to read data.               |
| R_MSPI_Write         | This API is used to send data.                 |
| R_MSPI_WriteRead             | This API is used to read and write the driver.            |
| R_MSPI_Close         |         Close the MSPI driver                                                  |
| R_MSPI_CallbackSet   |             Set the callback function for the MSPI driver                      |

---