# DMA Controller Example Documentation
## Introduction

This document describes how to configure and run an DMAC controller example on Renesas RH850 U2x MCU family. It covers hardware requirements, configuration, API usage, and operation sequence.

**Note**: The software is intended for reference purposes only. Renesas Electronics Corporation does not guarantee its operation. Please evaluate thoroughly in your environment before use.

#### Required Resources

To build and run the DMAC example project, the following resources are needed.

###### Hardware

* Renesas RH850 U2B10 MCU (e.g., R7F70254xAFABG-C)
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
* E2 Debugger

###### Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.

#### Related Collateral References

None

## Project Notes

#### Sample Application Block Diagram
![dmac](images/dmac_block_diagram.png "DMAC block diagram")

#### Import Example Project

1. Open e2studio.
2. Importing the Example project
3. Generate project content in configuration tool.
4. Build the project.

#### FSP Modules Used

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

| Module Name |	Function |	Searchable Keyword |
| ----------- | ----- | ------------------ |
| r_dmac	| DMAC for data transfer | - |

#### Module Configuration Notes

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2B MCU hardware user manual or by the hardware specification of the DMAC used and the actual situation when running the sample application.

| **Module**                  | **Parameter**                                               | **Default Value** | **Used Value**              |
|------------------------------|-------------------------------------------------------------|:-----------------:|:----------------------------:|
| DMAC Controller (`r_dmac`)  | Interrupt Priority Level → Address Error                    | Disabled          | Priority 0 (highest)        |
| DMAC Controller (`r_dmac`)  | Interrupt Priority Level → Transfer Completion Interrupt    | Disabled          | Priority 0 (highest)        |
| DMAC Controller (`r_dmac`)  | Transfer Control → DMA Transfer Mode                        | Normal mode       | Normal mode                 |
| DMAC Controller (`r_dmac`)  | Transfer Control → Number of Transfer Count Match           | 0                 | 20                          |
| DMAC Controller (`r_dmac`)  | Transfer Control → DMA Destination Transaction Size         | 1 Byte            | 1 Byte                      |
| DMAC Controller (`r_dmac`)  | Transfer Control → DMA Source Transaction Size              | 1 Byte            | 1 Byte                      |
| DMAC Controller (`r_dmac`)  | Transfer Control → Source Address Mode                      | Fixed             | Incremented                 |
| DMAC Controller (`r_dmac`)  | Transfer Control → Destination Address Mode                 | Fixed             | Incremented                 |
| DMAC Controller (`r_dmac`)  | Transfer Control → Transfer Completion Interrupt            | Disabled          | Enabled                     |
| DMAC Controller (`r_dmac`)  | Transfer Control → Channel Address Error Interrupt          | Disabled          | Enabled                     |
| DMAC Controller (`r_dmac`)  | Interrupts → Callback Function                              | NULL              | `dmac_example_callback`     |

#### API Usage

The table below lists the DMAC API used at the application layer by this example project.

| **API Name**              | **Function**                                                                      |
|---------------------------|-----------------------------------------------------------------------------------|
| `R_DMAC_Open`             | Initializes and opens the DMA transfer instance with the specified configuration. |
| `R_DMAC_Enable`           | Enables DMAC channels for transfer requests.                                      |
| `R_DMAC_SoftwareStart`    | Issues a software trigger to start or complete a DMA transfer.                    |
| `R_DMAC_SoftwareStop`     | Stops the ongoing DMA transfer on the specified channel.                          |
| `R_DMAC_Disable`          | Disables the DMA channel, preventing further transfers.                           |
| `R_DMAC_Close`            | Closes the DMAC module and releases associated resources.                         |

#### Verifying operation

###### Hardware Connections

- Require a RH850 U2B10 MCU, E2 debugger to run the project.

###### Code Execution Flow

The application demonstrates a simple DMA Controller operation using the DMAC driver. The following steps occur during execution:

**1: Initialize Transfer Configuration**
- Set source and destination buffers for the transfer.

**2: Open DMAC Module**
- Initialize the DMAC instance with the configured parameters.

**3: Enable DMAC Channels**
- Enable all DMAC channels within the DMAC unit so that transfer requests can be accepted and processed.

**4: Start Software Transfer**
- Generate a transfer request using a software trigger.

**5: Complete Transfer**
- Wait for the transfer to complete and verify the transfer operation.

**6: Stop, Disable, and Close DMAC Module**
- Stop the channel, disable the DMAC channel, and release associated resources.
