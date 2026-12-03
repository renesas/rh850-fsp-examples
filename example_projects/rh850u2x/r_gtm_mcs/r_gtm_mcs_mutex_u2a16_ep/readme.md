# Introduction #

This example code describes the sample program for Multi Channel Sequencer submodule of Generic Timer Module based on Renesas RH850 U2x microcontroller.

**Note**: The targeted software for this application is only to be used as reference purposes only and Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the GTM MCS example project, the following resources are needed.

### Hardware ###

* Renesas RH850 U2A16 MCUs (R7F702300BEBBC-C).
* Piggyback board: Y-RH850-U2A-516PIN-PB-T1-V1.
* Main board: Y-COMMON-MB-T1-V1 (optional).
* E2 debugger.
* USB cable.

### Software ###

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.
* Example project: `r_gtm_mcs_mutex_u2a16_ep`.

#### Related Collateral References ####

None.

# Project Notes #

## Sample Application Block Diagram ##

None.

## FSP Modules Used ##

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name   | Usage                                                                                         | Searchable Keyword |
| ------------- | --------------------------------------------------------------------------------------------- | ------------------ |
| r_gtm         | The GTM module provides clock for submodules and controls cluster configurations              | Timers             |
| r_gtm_mcs     | The MCS submodule performs micro programs parallely with CPU                                  | Timers             |

## Module Configuration Notes ##

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2Ax MCUs hardware user manual or by the hardware specification of the GTM_MCS used and the actual situation when running the sample application.

| Module                    | Parameter                                                                                                     | Default Value                     | Used Value                        |
| ------------------------- | ------------------------------------------------------------------------------------------------------------- | :-------------------------------: | :-------------------------------: |
| GTM (r_gtm)               | Common > Submodules in used > MCS                                                                             | Disabled                          | Enabled                           |
| GTM (r_gtm)               | Common > Parameter Checking                                                                                   | Default (BSP)                     | Enabled                           |
| GTM (r_gtm)               | Module > General > Name                                                                                       | g_timer0                          | g_gtm0_mutex_example              |
| GTM (r_gtm)               | Module > Interrupts > Submodule Individual Interrupt > Cluster 0 > MCS Interrupt for channel 1 > Selection    | Disabled                          | Enabled                           |
| GTM (r_gtm)               | Module > Interrupts > Submodule Individual Interrupt > Cluster 0 > MCS Interrupt for channel 1 > Priority     | Disabled                          | Priority 1                        |
| GTM (r_gtm)               | Module > Interrupts > Submodule Individual Interrupt > Cluster 0 > MCS Interrupt for channel 2 > Selection    | Disabled                          | Enabled                           |
| GTM (r_gtm)               | Module > Interrupts > Submodule Individual Interrupt > Cluster 0 > MCS Interrupt for channel 2 > Priority     | Disabled                          | Priority 1                        |
| GTM (r_gtm)               | Module > Interrupts > Submodule Individual Interrupt > Cluster 0 > MCS Interrupt for channel 3 > Selection    | Disabled                          | Enabled                           |
| GTM (r_gtm)               | Module > Interrupts > Submodule Individual Interrupt > Cluster 0 > MCS Interrupt for channel 3 > Priority     | Disabled                          | Priority 1                        |
| GTM_MCS (r_gtm_mcs)       | Common > Parameter Checking                                                                                   | Default (BSP)                     | Enabled                           |
| GTM_MCS (r_gtm_mcs)       | Module > Interrupts > Channel 1 > MCS_IRQ interrupt                                                           | Disabled                          | Enabled                           |
| GTM_MCS (r_gtm_mcs)       | Module > Interrupts > Channel 2 > MCS_IRQ interrupt                                                           | Disabled                          | Enabled                           |
| GTM_MCS (r_gtm_mcs)       | Module > Interrupts > Channel 3 > MCS_IRQ interrupt                                                           | Disabled                          | Enabled                           |

## API Usage ##

The table below lists the GTM_MCS API used at the application layer by this example project.

| API Name                                  | Usage                                             |
| ----------------------------------------- | ------------------------------------------------- |
| R_GTM_Open                                | Initialize GTM common                             |
| R_GTM_MCS_Open                            | Initialize MCS instance                           |
| R_GTM_MCS_CallbackSet                     | Set callback function                             |
| R_GTM_MCS_ProgramLoad                     | Load MCS program C-array into MCS RAM             |
| R_GTM_MCS_ChannelEnable                   | Enable MCS channel                                |
| R_GTM_MCS_TriggerSet                      | Set trigger bit                                   |
| R_GTM_MCS_StatusGet                       | Update status of MCS instance                     |
| R_GTM_MCS_RamReset                        | Reset MCS RAM                                     |
| R_GTM_MCS_Close                           | De-initialize MCS instance                        |

## Verifying operation ##

### Hardware Connections ###

Require a RH850 U2A16 MCU, E2 debugger to run the project.

### Import Example Project ###

Please follow the common guideline to import and build project.

### Checkpoint

Observe whether checkpoints are passed.

0. Confirm if Example Project build successfully.
![r_gtm_mcs_mutex_u2a16_ep_build](images/EP_build.png "GTM_MCS Example Project Build.")

1. Confirm CheckPoint_1 is passed.
![r_gtm_mcs_mutex_u2a16_ep_checkpoint](images/CheckPoint_1.png "GTM_MCS Example Project Check Point 1.")

2. Confirm CheckPoint_2 is passed.
![r_gtm_mcs_mutex_u2a16_ep_checkpoint](images/CheckPoint_2.png "GTM_MCS Example Project Check Point 2.")

3. Confirm CheckPoint_3 is passed.
![r_gtm_mcs_mutex_u2a16_ep_checkpoint](images/CheckPoint_3.png "GTM_MCS Example Project Check Point 3.")

4. Confirm CheckPoint_4 is passed.
![r_gtm_mcs_mutex_u2a16_ep_checkpoint](images/CheckPoint_4.png "GTM_MCS Example Project Check Point 4.")
