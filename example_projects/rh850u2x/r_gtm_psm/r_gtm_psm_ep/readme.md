# Introduction #

This example code describes a sample program for the GTM_PSM HAL Driver on a Renesas U2x microcontroller.

> **Note**: The software targeted by this application is intended for reference purposes only, and
Renesas Electronics Corporation does not guarantee its operation. Use it only after carrying out
a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the module GTM_PSM example project, the following resources are needed.

### Hardware ###

* Renesas RH850 U2B10 MCU (R7F70254xAFABG-C)
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
* USB cable
* E2 Debugger
* Connection wires

### Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.
* Example project: `r_gtm_psm_ep`.

# Project Notes #

## Sample Application Block Diagram ##
None

## FSP Modules Used ##

The following table lists the modules used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name | Usage                                                                                                                                                                                                                                                                                                                                                                     | Searchable Keyword |
| ----------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------ |
| r_gtm       | The Generic Timer Module supports clock prescalers for internal and external GTM clocks, cluster clock configuration, module clock gating, cluster MCS bus-master status monitoring, address-range protection, three independent 24-bit time bases, an angular conversion counter with free-running and forward/backward modes, and data routing between GTM sub-modules. | Timer              |
| r_gtm_psm   | The Processing & Switching Module (PSM) is a functional sub‑module of the Generic Timer Module (GTM) and includes GTM_FIFO, GTM_F2A, and GTM_AFD.                                                                                                                                                                                                                         |                    |

## Module Configuration Notes
### GTM Common Default Configuration Used (Timers > Timer Driver on r_gtm)
The table below shows the GTM common configuration required by the PSM Unit 0 instance.
| Parameter                                                                                          | Default Value  | Used Value              |
| -------------------------------------------------------------------------------------------------- | -------------- | ----------------------- |
| Advanced Routing Unit (ARU) > Default Access > ARU_ACCESS                                          | ARU_EMPTY_ADDR | F2A0_WRADDR1            |
| Advanced Routing Unit (ARU) > Dynamic Routing Ring Mode                                            | Disabled       | Enabled                 |
| Advanced Routing Unit (ARU) > ARU_0 Dynamic Routing                                                | Disabled       | Enabled                 |
| Advanced Routing Unit (ARU) > ARU_0 Dynamic Routing > DYN_ROUTE Swap                               | Disabled       | Enabled                 |
| Advanced Routing Unit (ARU) > ARU_0 Dynamic Routing > ARU read address                             | ARU_EMPTY_ADDR | F2A0_WRADDR0            |
| Advanced Routing Unit (ARU) > ARU_0 Dynamic Routing > ARU master ID 0                              | RESERVED       | PSM0_CH1                |
| Advanced Routing Unit (ARU) > ARU_0 Dynamic Routing > DYN_ROUTE SR Update                          | Disabled       | Enabled                 |
| Advanced Routing Unit (ARU) > ARU_1 Dynamic Routing                                                | Disabled       | Enabled                 |
| Advanced Routing Unit (ARU) > ARU_1 Dynamic Routing > ARU read address                             | ARU_EMPTY_ADDR | F2A0_WRADDR4            |
| Advanced Routing Unit (ARU) > ARU_1 Dynamic Routing > ARU master ID 0                              | RESERVED       | PSM0_CH0                |
| Advanced Routing Unit (ARU) > ARU_1 Dynamic Routing > DYN_ROUTE SR Update                          | Disabled       | Enabled                 |
| Advanced Routing Unit (ARU) > Interrupt Factors > NEW_DATA0_IRQ                                    | Disabled       | Enabled                 |
| Advanced Routing Unit (ARU) > Interrupt Factors > NEW_DATA1_IRQ                                    | Disabled       | Enabled                 |
| Advanced Routing Unit (ARU) > Interrupt Factors > ACC_ACK_IRQ                                      | Disabled       | Enabled                 |
| Interrupts > Submodule Interrupt Selection > Cluster 8 > Interrupt Selection 00 > Interrupt Factor | Not selected   | PSM0 Shared interrupt 0 |
| Interrupts > Submodule Interrupt Selection > Cluster 8 > Interrupt Selection 00 > Priority         | Disabled       | Priority 2              |

### PSM Default Configuration Used (Timers > Timer Driver on r_gtm_psm)
The table below shows the PSM configurations that are different from the default settings.
| Parameter                          | Default Value                      | Used Value                         |
| ---------------------------------- | ---------------------------------- | ---------------------------------- |
| General > Name                     | g_timer0                           | g_gtm_psm                          |
| FIFO > CH0 > FIFO Flush Control    | FIFO Flush Normal Operation        | FIFO Execute FIFO Flush            |
| FIFO > CH0 > FIFO RAM Write Unlock | FIFO RAM Write Disabled            | FIFO RAM Write Enabled             |
| FIFO > CH0 > FIFO End Address      | 0                                  | 4                                  |
| FIFO > CH0 > FIFO Upper Water Mark | 0                                  | 3                                  |
| FIFO > CH0 > FIFO Low Water Mark   | 0                                  | 1                                  |
| FIFO > CH0 > FIFO Full Interrupt   | FIFO Full Interrupt Disabled       | FIFO Full Interrupt Enabled        |
| FIFO > CH1 > FIFO Flush Control    | FIFO Flush Normal Operation        | FIFO Execute FIFO Flush            |
| FIFO > CH1 > FIFO End Address      | 0                                  | 5                                  |
| FIFO > CH1 > FIFO Upper Water Mark | 0                                  | 3                                  |
| FIFO > CH1 > FIFO Low Water Mark   | 0                                  | 1                                  |
| F2A > CH0 > F2A Transfer Direction | F2A Transfer Direction ARU to FIFO | F2A Transfer Direction FIFO to ARU |


## API Usage ##

The table below lists the GTM_PSM APIs used at the application layer by this example project.

| API Name              | Usage                                                           |
| --------------------- | --------------------------------------------------------------- |
| R_GTM_PSM_Open        | Initialize PSM module.                                          |
| R_GTM_PSM_CallbackSet | Set the callback function.                                      |
| R_GTM_PSM_Enable      | Enable the PSM interrupt.                                       |
| R_GTM_F2A_Disable     | Disable F2A channel.                                            |
| R_GTM_F2A_Enable      | Enable F2A channel.                                             |
| R_GTM_AFD_Write_Data  | Write data into the FIFO through the corresponding AFD channel. |
| R_GTM_PSM_Close       | Stop PSM module.                                                |

### Hardware Connections ###

- An RH850 U2B10 MCU, a connection wire, and an E2 debugger are required to run the project.

## Verifying Operation ##

**Step 01**: Debug project

**Step 02**: Open IO Register

![gtm_psm_ep](images/psm_example_result_project_0.png "Open IO Register")
- Go to Window -> Show View -> Other.

![gtm_psm_ep](images/psm_example_result_project_1.png "Open IO Register")
- Search for the IO Register view.

![gtm_psm_ep](images/psm_example_result_project_2.png "Open IO Register")
- Go to FIFO0 and check the value of these registers.

**Step 03**: Initialize GTM module.

![gtm_psm_ep](images/psm_example_result_project_3.png "Initialize GTM module")
- Place a breakpoint and start to debug until this line.
- This API will initialize GTM module.

**Step 04**: Write data into ARU.

![gtm_psm_ep](images/psm_example_result_project_4.png "Write Data into ARU")
- Place a breakpoint and start to debug until this line.
- This API writes data to the ARU at address 0x005U. This address is used for F2A data transfer from the ARU to the FIFO. The valid address range is 0x0 to 0x1FF.

**Step 05**: Initialize PSM sub-module

![gtm_psm_ep](images/psm_example_result_project_5.png "Initialize PSM sub-module")
- Place a breakpoint and start to debug until this line.
- This API initializes the PSM sub-module.

**Step 06**: Set the callback function

![gtm_psm_ep](images/psm_example_result_project_6.png "Set callback function")
- Place a breakpoint and start to debug until this line.
- This API sets the callback function for the PSM sub-module.

**Step 07**: Enable the function

![gtm_psm_ep](images/psm_example_result_project_7.png "Enable function")
- Place a breakpoint and start to debug until this line.
- This API enables the interrupt for the PSM sub-module.


**Step 08**: Disable F2A sub-module

![gtm_psm_ep](images/psm_example_result_project_8.png "Disable F2A sub-module")
- Place a breakpoint and start to debug until this line.
- This API disables the F2A sub-module to avoid unnecessary F2A data transfers.

**Step 09**: Write data into FIFO RAM

![gtm_psm_ep](images/psm_example_result_project_9.png "Write data into FIFO RAM")
- Place a breakpoint and start to debug until this line.
- This API writes data to FIFO RAM at the base address corresponding to each PSM unit.
- PSM Unit 0 maps to FIFO0 memory range 0xFF606000 to 0xFF606FFC.
- PSM Unit 1 maps to FIFO1 memory range 0xFF626000 to 0xFF626FFC.
- PSM Unit 2 maps to FIFO2 memory range 0xFF646000 to 0xFF646FFC.

**Step 10**: Transfer data from ARU to FIFO

![gtm_psm_ep](images/psm_example_result_project_10.png "Transfer data from ARU to FIFO")
- Place a breakpoint and start to debug until this line.
- This API transfers data from the ARU to the FIFO at address 0x005, which is defined in F2A channel 1.

**Step 11**: Read data from ARU

![gtm_psm_ep](images/psm_example_result_project_11.png "Read data from ARU")
- Place a breakpoint and start to debug until this line.
- This API reads data from the ARU.

Check the ARU Write Address Definition table and the ARU Master ID Definition table to configure the F2A sub-module.

![gtm_psm_ep](images/psm_example_result_project_13.png "ARU Write Address Definition")
- ARU Write Address Definition
![gtm_psm_ep](images/psm_example_result_project_14.png "ARU Master ID Definition")
- ARU Master ID Definition

**Step 12**: Close PSM sub-module
![gtm_psm_ep](images/psm_example_result_project_12.png "Close PSM sub-module")
- Place a breakpoint and start to debug until this line.
- This API closes the PSM sub-module.
