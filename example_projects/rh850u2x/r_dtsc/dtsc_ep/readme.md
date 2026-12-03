# DTS Controller Example Documentation
## Introduction

This document describes how to configure and run a DTS controller example on Renesas RH850 U2x MCU family. It covers hardware requirements, configuration, API usage, and operation sequence.

**Note**: The software is intended for reference purposes only. Renesas Electronics Corporation does not guarantee its operation. Please evaluate thoroughly in your environment before use.

#### Required Resources

To build and run the DTSC example project, the following resources are needed.

###### Hardware

* Renesas RH850 U2B10 MCU (e.g., R7F70254xAFABB-C)
* Target Board: Y-RH850-U2B10-TB-RAA271084
* E2 Debugger

###### Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.

#### Related Collateral References

None

## Project Notes

#### Sample Application Block Diagram
![dtsc](images/dtsc_block_diagram.png "DTSC block diagram")

#### Import Example Project

1. Open e2studio.
2. Importing the Example project
3. Generate project content in configuration tool.
4. Build the project.

#### FSP Modules Used

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

| Module Name |	Function |	Searchable Keyword |
| ----------- | ----- | ------------------ |
| r_dtsc	| DTS for data transfer | - |

#### Module Configuration Notes

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2B10 MCU hardware user manual or by the hardware specification of the DTSC used and the actual situation when running the sample application.

| Module                                                                      | Parameter                                                                                                                        | Default Value             | Used Value                              |
| --------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------- | :-----------------------: | :-------------------------------------: |
| DTS Controller (r_dtsc)                              | Transfer Control > Transfer Completion Interrupt                                                                                               | Disable                       | Enable                                     |
| DTS Controller (r_dtsc)                              |Transfer Control > Transfer Count Match Interrupt                                                                                              | Disable                       | Enable                                     |
| DTS Controller (r_dtsc)                              |Transfer Control > Number of Transfer	                                                                                               | 0                       | 3    |
| DTS Controller (r_dtsc)                              |Transfer Control > Number of Transfer count match	                                                                                               | 0                       | 2                                      |
| DTS Controller (r_dtsc)                              |Interrupt Priority Level > Channel Transfer Completion Interrupt Priority Level	                                                                                               | Disabled                       | Priority 2                                     |
| DTS Controller (r_dtsc)                              |Interrupt Priority Level > Channel Transfer Count Match Priority Level	                                                                                               | Disabled                       | Priority 2                                     |
| DTS Controller (r_dtsc)                              |Interrupts > Callback Level	                                                                                               | NULL                       | dtsc_example_callback                                     |

#### API Usage

The table below lists the DTSC API used at the application layer by this example project.

| API Name	| Function |
| ------------------------------ | ----------------------------------------------------- |
| R_DTSC_Open | Open the transfer instance with initial configuration |
| R_DTSC_Enable | Enable the DTS channel for transfers |
| R_DTSC_SoftwareStart | Start a software-triggered transfer |
| R_DTSC_SoftwareStop | Stop a software-triggered transfer |
| R_DTSC_Disable | Disable the DTS channel |
| R_DTSC_Close | Close DTSC module |

#### Verifying operation

###### Verification

- Set a breakpoint on the R_DTSC_Close() call in e2studio/src/hal_entry.c.
- Run the application and verify that g_dtsc_1byte_dest contains the expected transferred data: {0x12, 0x34, 0x56}

###### Hardware Connections

- Require a RH850 U2B10 MCU, E2 debugger to run the project.

###### Code Execution Flow

The application demonstrates a simple DTS Controller operation using the DTSC driver. The following steps occur during execution:

**1:** Initialize Transfer Configuration
- Set source and destination buffers for the transfer.

**2:** Open DTSC Module
- Initialize the DTSC instance with the configured parameters.

**3:** Enable DTSC Channel
- Enable the channel to prepare for data transfer.

**4:** Trigger Transfers and Wait for Count-Match Event
- Trigger two software transfers using R_DTSC_SoftwareStart().
- Wait for the count-match event to occur after the configured transfer count (2 transfers) is reached.

**5:** Complete the Final Transfer
- Trigger a third software transfer using R_DTSC_SoftwareStart().
- Wait for the transfer completion event after all configured transfers are completed.

**6:** Stop, Disable, and Close DTSC Module
- Stop the software transfer operation.
- Disable the DTS channel to prevent further transfers.
- Close the DTSC module and release associated resources.

