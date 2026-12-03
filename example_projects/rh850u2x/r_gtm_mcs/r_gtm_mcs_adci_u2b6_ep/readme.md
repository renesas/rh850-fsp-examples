# Introduction #

This example code describes the sample program for Multi Channel Sequencer submodule of Generic Timer Module based on Renesas RH850 U2x microcontroller.

**Note**: The targeted software for this application is only to be used as reference purposes only and Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the GTM MCS example project, the following resources are needed.

### Hardware ###

* Renesas RH850 U2B6 MCUs (R7F70255xAFABB-C).
* Piggyback board: Y-RH850-U2B-292PIN-PB-T1-V1.
* Main board: Y-COMMON-MB-T1-V1 (optional).
* E2 debugger.
* USB cable.

### Software ###

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.
* Example project: `r_gtm_mcs_adci_u2b6_ep`.

#### Related Collateral References ####

None.

# Project Notes #

## Sample Application Block Diagram ##

None.

## FSP Modules Used ##

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name   | Usage                                                                                                                                                     | Searchable Keyword |
| ------------- | --------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------ |
| r_gtm         | The GTM module provides clock for submodules and controls cluster configurations                                                                          | Timers             |
| r_gtm_mcs     | The MCS submodule performs micro programs parallely with CPU                                                                                              | Timers             |
| r_gtm_atom    | The ATOM submodule is able to generate complex output signals provided by MCS                                                                             | Timers             |
| r_emu3s       | The EMU3S module calculates the PWM comparison values and stores in ADC interface. These value will be read by the MCS and transfer to ATOM in run-time.  | Motor              |

## Module Configuration Notes ##

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2Bx MCUs hardware user manual or by the hardware specification of the GTM_MCS used and the actual situation when running the sample application.

| Module                    | Parameter                                                                                                                 | Default Value                         | Used Value                        |
| ------------------------- | ------------------------------------------------------------------------------------------------------------------------- | :-----------------------------------: | :-------------------------------: |
| GTM (r_gtm)               | Common > Submodules in used > ATOM, ADTM                                                                                  | Disabled                              | Enabled                           |
| GTM (r_gtm)               | Common > Submodules in used > MCS                                                                                         | Disabled                              | Enabled                           |
| GTM (r_gtm)               | Common > Parameter Checking                                                                                               | Default (BSP)                         | Enabled                           |
| GTM (r_gtm)               | Module > General > Name                                                                                                   | g_timer0                              | g_gtm0_adci_example               |
| GTM (r_gtm)               | Module > Time Base Unit (TBU) > Channel 0                                                                                 | Disabled                              | Enabled                           |
| GTM (r_gtm)               | Module > Advanced Routing Unit (ARU) > ARU_0 Dynamic Routing                                                              | Disabled                              | Enabled                           |
| GTM (r_gtm)               | Module > Advanced Routing Unit (ARU) > ARU_0 Dynamic Routing > ARU Master ID 0                                            | Reserved                              | ATOM0_CH0                         |
| GTM (r_gtm)               | Module > Advanced Routing Unit (ARU) > ARU_0 Dynamic Routing > DYN_ROUTE Reload                                           | Disabled                              | Enabled                           |
| GTM (r_gtm)               | Module > Input > ADC > Channel Select EMU3S                                                                               | Select DFE                            | Select EMU3S                      |
| GTM (r_gtm)               | Module > Interrupts > Submodule Interrupt Selection > Cluster 0 > Interrupt 2 Selection 00 > Interrupt Factor             | None                                  | MCS0 Shared interrupt 0           |
| GTM (r_gtm)               | Module > Interrupts > Submodule Interrupt Selection > Cluster 0 > Interrupt 2 Selection 00 > Priority                     | Disabled                              | Priority 10                       |
| GTM_MCS (r_gtm_mcs)       | Common > Parameter Checking                                                                                               | Default (BSP)                         | Enabled                           |
| GTM_MCS (r_gtm_mcs)       | Module > General > Name                                                                                                   | g_gtm0_mcs0                           | g_gtm0_mcs0_adci_example          |
| GTM_MCS (r_gtm_mcs)       | Module > Interrupts > Share Interrupt > Share interrupt source 0                                                          | Disabled                              | Enabled                           |
| GTM_ATOM (r_gtm_atom)     | Common > Parameter Checking                                                                                               | Default (BSP)                         | Enabled                           |
| GTM_ATOM (r_gtm_atom)     | Module > General > AGC trigger source setting > Enable update CM0, CM1 and CLK_SRC from SR0, SR1 and CLK_SRC_SR           | Disabled                              | Enabled                           |
| GTM_ATOM (r_gtm_atom)     | Module > General > Name                                                                                                   | g_timer0                              | g_gtm0_atom0_ch0_adci_example     |
| GTM_ATOM (r_gtm_atom)     | Module > General > Channel Type                                                                                           | Signal Output Mode Immediate (SOMI)   | Signal Output Mode PWM (SOMP)     |
| GTM_ATOM (r_gtm_atom)     | Module > General > ARU read address 0                                                                                     | 0                                     | 0x04F                             |
| GTM_ATOM (r_gtm_atom)     | Module > General > Enable FREEZE mode                                                                                     | Disabled                              | Enabled                           |
| GTM_ATOM (r_gtm_atom)     | Module > SOMP > Mode                                                                                                      | Continuous Up                         | Continuous Up Down                |

## API Usage ##

The table below lists the GTM_MCS API used at the application layer by this example project.

| API Name                                  | Usage                                             |
| ----------------------------------------- | ------------------------------------------------- |
| R_EMU3S_Open                              | Initialize EMU3S module                           |
| R_GTM_Open                                | Initialize GTM common                             |
| R_GTM_ARU_ConfigChannel                   | Configure for ARU transfer                        |
| R_GTM_ATOM_Open                           | Initialize ATOM channel                           |
| R_GTM_ATOM_Start                          | Start ATOM channel                                |
| R_GTM_MCS_Open                            | Initialize MCS instance                           |
| R_GTM_MCS_CallbackSet                     | Set callback function                             |
| R_GTM_MCS_ProgramLoad                     | Load MCS program C-array into MCS RAM             |
| R_GTM_MCS_ChannelEnable                   | Enable MCS channel                                |
| R_GTM_MCS_TriggerSet                      | Set trigger bit                                   |
| R_GTM_MCS_StatusGet                       | Update status of MCS instance                     |
| R_GTM_MCS_ChannelReset                    | Reset MCS channel                                 |
| R_GTM_MCS_RamReset                        | Reset MCS RAM                                     |
| R_GTM_MCS_Close                           | De-initialize MCS instance                        |

## Verifying operation ##

### Hardware Connections ###

Require a RH850 U2B6 MCU, E2 debugger to run the project.

### Import Example Project ###

Please follow the common guideline to import and build project.

### Checkpoint

Observe whether checkpoints are passed.

0. Confirm if Example Project build successfully.
![r_gtm_mcs_adci_u2b6_ep_build](images/EP_build.png "GTM_MCS Example Project Build.")

1. Confirm CheckPoint_1 is passed.
![r_gtm_mcs_adci_u2b6_ep_checkpoint](images/CheckPoint_1.png "GTM_MCS Example Project Check Point 1.")

2. Confirm CheckPoint_2 is passed.
![r_gtm_mcs_adci_u2b6_ep_checkpoint](images/CheckPoint_2.png "GTM_MCS Example Project Check Point 2.")

3. Confirm CheckPoint_3 is passed.
![r_gtm_mcs_adci_u2b6_ep_checkpoint](images/CheckPoint_3.png "GTM_MCS Example Project Check Point 3.")

4. Confirm CheckPoint_4 is passed.
![r_gtm_mcs_adci_u2b6_ep_checkpoint](images/CheckPoint_4.png "GTM_MCS Example Project Check Point 4.")

5. Confirm CheckPoint_5 is passed.
![r_gtm_mcs_adci_u2b6_ep_checkpoint](images/CheckPoint_5.png "GTM_MCS Example Project Check Point 5.")
