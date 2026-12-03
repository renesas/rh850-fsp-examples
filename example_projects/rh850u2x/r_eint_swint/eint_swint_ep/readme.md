### Introduction

This example demonstrates the use of the software interrupt(EINT_SWINT) on the RH850 MCU platform.

**Note**: The targeted software for this application is only to be used as reference purposes only and Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out a thorough evaluation in a suitable environment.

---
### Required Resources

To build and run the EINT_SWINT example project, the following resources are needed.

---
### Hardware

* Renesas RH850 U2A16 MCU (e.g., R7F702300BEBBC-C)
* Piggyback Board: Y-RH850-U2A-516PIN-PB-T1-V1
* E2 debugger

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
| r_eint_swint | EINT_SWINT driver for software interrupt                         | EINT_SWINT         |
| r_ioport     | Pin configuration and initialization                             | IOPORT             |
| BSP MCU config| BSP configuration for MCU                                       | BSP                |

---
### Main Features Demonstrated

- **Invoked interrupt**
    Software interrupts are invoked by software to interrupt the usual execution of the currently running program and jump to a predesignated code called the interrupt service routine (ISR) to handle the interrupt request.

**1. Module Configuration Notes**
![eint_swint](images/eint_swint_property.png "Config module")

---
### Operation

1. Reset or power-cycle the board.
2. Flash the project to the RH850 U2A16 board.
3. Observe whether checkpoints are passed.
![eint_swint](images/eint_swint_basic_example.png "Basic example")
**Expected Result:**
After all checkpoints are successfully passed, the execution will remain in the infinite loop (while(1)).
---
### API Usage

The table below lists the API used at the application layer by this example project.

| API Name                       | Usage                                            |
| ------------------------------ | ------------------------------------------------ |
| R_EINT_SwInt_Open              | This API is used to open the driver and initializes the hardware.       |
| R_EINT_SwInt_Trigger           | This API is used to perform a trigger Software interrupt.               |
| R_EINT_SwInt_StatusGet         | This API is used to get the status of the configured software interrupt device.                 |
| R_EINT_SwInt_Close             | This API is used to close the driver.            |

---
