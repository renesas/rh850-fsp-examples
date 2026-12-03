# Introduction #

This example code describes the sample program for module GTM HAL Driver using Renesas U2x microcontroller.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the module GTM example project, the following resources are needed.

### Hardware ###

* Renesas RH850 U2B10 MCU (R7F70254xAFABG-C)
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
* E2 debugger
* Connection wires

### Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.
* Example project: `r_gtm_ep`.


# Project Notes #

## Sample Application Block Diagram ##
None

## FSP Modules Used ##

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name               | Usage                                                                                                                                                                                                                                                                                                                          | Searchable Keyword |
| ------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ | ------------------ |
| r_gtm       | The Generic timer module has the following features: Supports clock pre-scaler for GTM internal and external clocks, Controlling cluster configurations: Cluster's clock frequency, Module clock gating, status monitoring of the cluster's MCS bus master, Address range protection, Supports three independent 24-bit time bases, one module counter for angular conversions, supporting the following modes: free running Counter Mode, forward/backward counter mode, connected to angle clock, Supports data routing between GTM sub-modules.                                                                                              | Timer              |

## Module Configuration Notes ##

This section describes FSP Configurator properties which are important or different than those selected by default.

**Step 1**: Configure BSP Clock for GTM

![gtm_ep](images/gtm_example_bsp_config_clock.png "Configure BSP Clock for GTM")

**Step 2**: Configure Cluster

![gtm_ep](images/gtm_example_ccm_config.png "Configure Cluster")

**Step 3**: Configure Clock for sub-modules

![gtm_ep](images/gtm_example_cmu_config_clock.png "Configure Clock for sub-modules")

**Step 4**: Configure timer base

![gtm_ep](images/gtm_example_tbu_config.png "Configure timer base")

**Step 5**: Configure the Advanced Routing Unit (ARU) interrupts and the GTM interrupts

| Parameter                                                      | Default Value | Used Value              |
| -------------------------------------------------------------- | ------------- | ----------------------- |
| Advanced Routing Unit (ARU) > Interrupt Factors > NEW_DATA0_IRQ | Disabled      | Enabled                 |
| Advanced Routing Unit (ARU) > Interrupt Factors > NEW_DATA1_IRQ | Disabled      | Enabled                 |
| Advanced Routing Unit (ARU) > Interrupt Factors > ACC_ACK_IRQ   | Disabled      | Enabled                 |
| Interrupts > Callback                                          | NULL          | gtm_callback            |
| Interrupts > AEI Shared Interrupt > Selection / Priority       | Disabled      | Enabled / Priority 10   |
| Interrupts > ARU_NEW_DATA0 Interrupt > Selection / Priority    | Disabled      | Enabled / Priority 10   |
| Interrupts > ARU_NEW_DATA1 Interrupt > Selection / Priority    | Disabled      | Enabled / Priority 10   |
| Interrupts > ARU_ACC_ACK Interrupt > Selection / Priority      | Disabled      | Enabled / Priority 10   |

The ARU dynamic routing and the BRC input channels keep their default (disabled) settings: the BRC input channel 0 is
configured at run time by `R_GTM_BRC_InputChannelConfigure`.


## API Usage ##

The table below lists the GTM API used at the application layer by this example project.

| API Name                        | Usage                                                                          |
| ------------------------------- | ------------------------------------------------------------------------------ |
| R_GTM_Open                      | Initialize Cluster, Clocks, Timer Base, Advanced Routing Unit function.        |
| R_GTM_Reset                     | Reset GTM function.                                                            |
| R_GTM_CommonInfoGet             | Get info of sub-modules function.                                              |
| R_GTM_CommonStatusGet           | Get status of sub-modules function.                                            |
| R_GTM_Close                     | Close GTM Common.                                                              |
| R_GTM_ARU_PsdIrqGenerate        | Generate an ARU interrupt by software.                                         |
| R_GTM_ARU_WriteData             | Trigger write request to an address.                                           |
| R_GTM_ARU_ReadData              | Trigger read request to an address.                                            |
| R_GTM_ARU_StatusGet             | Get the ARU status and the data of the last read access.                       |
| R_GTM_BRC_InputChannelConfigure | Configure a BRC input channel (source address, mode, destinations).            |
| R_GTM_BRC_InputChannelDisable   | Disable a BRC input channel.                                                   |
| R_GTM_BRC_StatusGet             | Get the BRC status.                                                            |
| R_GTM_CCM_ClkSubEnable          | Enable the clock of a submodule in a cluster.                                  |
| R_GTM_CMP_ChannelEndis          | Enable or disable a CMP comparator.                                            |
| R_GTM_CMP_PsdIrqGenerate        | Set a CMP mismatch indication by software.                                     |
| R_GTM_CMP_IrqClear              | Clear a CMP mismatch indication.                                               |
| R_GTM_CMP_StatusGet             | Get the CMP status.                                                            |

### Hardware Connections ###

- None

### Operation ###

The Cluster, Clocks, Timer Base, Advanced Routing Unit in GTM
![gtm_ep](images/gtm_example_block_diagram.png "The Cluster, Clocks, Timer Base, Advanced Routing Unit in GTM")

**Step 01**: Debug project

**Step 02**: Open IO Register

![gtm_ep](images/gtm_example_result_project_0.png "Open IO Register")
- Go to Window -> Show View -> Other..

![gtm_ep](images/gtm_example_result_project_1.png "Open IO Register")
- Search for the IO Register view

**Step 03**: Initialize Cluster, Clocks, Timer Base, Advanced Routing Unit function.

![gtm_ep](images/gtm_example_load_program.png "Load grogram to board")
- Place a breakpoint and start to debug until this line
- This API will initialize Cluster, Clocks, Timer Base, Advanced Routing Unit function.

**Step 04**: Initialize Cluster, Clocks, Timer Base, Advanced Routing Unit and Get common info function

![gtm_ep](images/gtm_example_result_common_info_get.png "Initialize Cluster, Clocks, Timer Base, Advanced Routing Unit and Get common info function")

**Step 04**: Get common status function

![gtm_ep](images/gtm_example_result_common_status_get.png "Get common status function")

The application runs four examples in sequence (`hal_entry`). Each one opens and closes the GTM. Every wait for an
interrupt is bounded; a missing interrupt or an unexpected value stops the program at the failing `assert`.

**Step 05**: `gtm_basic_example`

- `R_GTM_ARU_PsdIrqGenerate` generates the ARU_ACC_ACK interrupt by software. `gtm_callback` is called and sets
  `g_gtm_isr_flag`; the arguments of the callback are stored in `g_gtm_callback_args`.
- Then the common info and status are read, and the GTM is reset and closed.

**Step 06**: `gtm_aru_example`

- The CPU writes a data word to the ARU (`R_GTM_ARU_WriteData`) and reads the address `ARU_FULL_ADDR`
  (`R_GTM_ARU_ReadData`). The read access ends with the ARU_ACC_ACK interrupt.

**Step 07**: `gtm_brc_example`

- BRC input channel 0 is configured to read `ARU_WRADDR` and to copy each data word to the output channels 0 and 1.
- The CPU writes `0x00A5A5A5` / `0x005A5A5A` to the ARU, then reads `BRC_WRADDR0` and `BRC_WRADDR1`.
  `R_GTM_ARU_StatusGet` returns the same data word for both reads (`access_udata`, `access_ldata`).
- The BRC destination error interrupt flag stays cleared. Then the input channel is disabled.

**Step 08**: `gtm_cmp_example`

- The CMP clock of cluster 1 is enabled (`R_GTM_CCM_ClkSubEnable`) and ABWC comparator 0 is enabled.
- A mismatch indication of comparator 0 is set by software, read back with `R_GTM_CMP_StatusGet` and cleared.
  Then the comparator is disabled.

**Step 09**: When the program reaches the `while (1)` loop of `hal_entry`, all the examples passed.

