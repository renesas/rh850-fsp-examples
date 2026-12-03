# Introduction #

This example code describes the sample program for module GTM AXIM HAL Driver using Renesas U2x microcontroller.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the module GTM AXIM example project, the following resources are needed.

### Hardware ###

* Renesas RH850 U2B10 MCUs (R7F70254xAFABG-C)
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
* USB cable
* E2 Debugger

### Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.
* Example project: `r_gtm_axim_ep`.


# Project Notes #

## Sample Application Block Diagram ##
None

## FSP Modules Used ##

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name       | Usage                                                                                                                                                          | Searchable Keyword |
| ----------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------ |
| r_gtm             | Generic Timer Module.                                                                                                                                          | Timer              |
| r_gtm_axim        | The AXI Master (AXIM) submodule acts as an independent bridge between the GTM-IP and the MCU's system memory (such as RAM) via the AXI bus.               | Timer        |

## API Usage
The following GTM APIs are used in this example:

| API Name                       | Usage                                                                 |
| ------------------------------ | --------------------------------------------------------------------- |
| R_GTM_Open                     | Initialize GTM common resources.                                      |
| R_GTM_Reset                    | Reset the whole module registers and status.                          |
| R_GTM_Close                    | Deinitialize GTM common resources.                                    |


The following GTM AXIM APIs are used in this example:

| API Name                       | Usage                                                                 |
| ------------------------------ | --------------------------------------------------------------------- |
| R_GTM_AXIM_Open                | Initializes the AXIM module and configures the base register.         |
| R_GTM_AXIM_SlotAllocate        | Allocates a free AXIM slot dynamically from the hardware.             |
| R_GTM_AXIM_Read                | Initiates an AXI Read transaction to fetch data from system memory.   |
| R_GTM_AXIM_StatusGet           | Gets the current status and fetched data of a specific AXIM slot.     |
| R_GTM_AXIM_SlotRelease         | Releases a previously allocated AXIM slot back to the hardware.       |
| R_GTM_AXIM_Close               | Closes the GTM AXIM module and releases all occupied slots.           |

---

### Hardware Connections ###

In this example, no external hardware connections (pins) are required because the AXIM module interacts directly with the internal MCU system memory (RAM/Flash) over the internal AXI bus.

### Interrupts Configuration ###

No interrupts are configured for this specific example. The AXIM transaction status is evaluated using a polling method via the `R_GTM_AXIM_StatusGet` API.


# Operation

## Module Configuration Notes
The table below shows the GTM common configurations that are different from the default settings.
|Parameter                                               | Default Value             | Used Value         |
|--------------------------------------------------------|---------------------------|--------------------|
| Parameter Checking                                     | Default (BSP)             | Enabled            |

The table below shows the AXIM configurations that are different from the default settings.
|Parameter                                               | Default Value             | Used Value         |
|--------------------------------------------------------|---------------------------|--------------------|
| Parameter Checking                                     | Default (BSP)             | Enabled            |
| General > Unit                                | 0                         | 0                  |
| General > Data Size	                                | 1 Bytes                         | 4 Bytes                  |

## Running the Example

**Step 01**: Build and download the example project to the Renesas U2B10 target board using e2studio.

**Step 02**: Debug project and set break points. Note: Avoid opening the I/O Registers view for the AXIM module during debugging to prevent accidental slot allocation via the debugger .

**Step 03**: Open GTM Module.
![r_gtm_axim_ep](images/r_gtm_axim_ep_open_gtm_module.png "Open GTM Module")

**Step 04**: Open AXIM Module.
![r_gtm_axim_ep](images/r_gtm_axim_ep_open_axim_module.png "Open AXIM Module")

**Step 05**: Allocate a free AXIM slot.
![r_gtm_axim_ep](images/r_gtm_axim_ep_allocate_slot.png "Allocate AXIM Slot")

**Step 06**: Initiate the AXI Read Transaction from the specified source address.
![r_gtm_axim_ep](images/r_gtm_axim_ep_read_transaction.png "Initiate Read Transaction")

**Step 07**: Get the transaction status (Wait for READY state and check read data).
![r_gtm_axim_ep](images/r_gtm_axim_ep_status_get.png "Get Status")

**Step 08**: Release the allocated AXIM slot back to the hardware.
![r_gtm_axim_ep](images/r_gtm_axim_ep_release_slot.png "Release AXIM Slot")

**Step 09**: Close all modules and clean up resources.
![r_gtm_axim_ep](images/r_gtm_axim_ep_close_modules.png "Close Modules")
