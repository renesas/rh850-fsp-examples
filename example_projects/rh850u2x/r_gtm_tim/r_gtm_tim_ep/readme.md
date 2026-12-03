# Introduction #

This example code describes the sample program for module GTM TIM HAL Driver using Renesas U2x microcontroller.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the module GTM TIM example project, the following resources are needed.

### Hardware ###

* Renesas RH850 U2B10 MCUs (R7F70254xAFABG-C)
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
* E2 debugger
* Connection wires

### Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.
* Example project: `r_gtm_tim_ep`.

# Project Notes #

## Sample Application Block Diagram ##
None

## FSP Modules Used ##

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name               | Usage                                                                                                                                                                                                                                                                                                                          | Searchable Keyword |
| ------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ | ------------------ |
| r_gtm       | Generic Timer Module.                                                                                              | Timer              |
| r_gtm_tim       | The Timer Input Module (TIM) is responsible for filtering and capturing input signals of the GTM.                                                                                              | Timer              |
| r_gtm_atom       | ARU-connected Timer Output Module for PWM generation                                                                                              | Timer              |
| r_ioport      | Pin configuration and initialization                                                   | System             |

## API Usage
The following GTM APIs are used in this example:

| API Name                       | Usage                                                                 |
| ------------------------------ | --------------------------------------------------------------------- |
| R_GTM_Open                     | Initialize GTM common resources.                                      |
| R_GTM_Close                    | Deinitialize GTM common resources.                                    |


The following GTM TIM APIs are used in this example:

| API Name                       | Usage                                                                 |
| ------------------------------ | --------------------------------------------------------------------- |
| R_GTM_TIM_Open                 | Open and configure the TIM channel.                                   |
| R_GTM_TIM_CallbackSet          | Set callback function for TIM channel.                                |
| R_GTM_TIM_Start                | Start the operation of TIM module.                                    |
| R_GTM_TIM_CommonInfoGet        | Gets timer information.                                               |
| R_GTM_TIM_Stop                 | Stop the operation of TIM module.                                     |
| R_GTM_TIM_Reset                | Reset the operation of TIM module.                                    |
| R_GTM_TIM_Close                | Close the operation of TIM module.                                    |


The following GTM ATOM APIs are used in this example:

| API Name                       | Usage                                                                 |
| ------------------------------ | --------------------------------------------------------------------- |
| R_GTM_ATOM_Open                | Open and configure the ATOM channel per config.                       |
| R_GTM_ATOM_Start               | Start waveform generation.                                            |
| R_GTM_ATOM_Stop                | Stop waveform generation.                                             |
| R_GTM_ATOM_Close               | Close the ATOM channel and release resources.                         |


The following IOPORT APIs are used in this example:

| API Name                       | Usage                                                                 |
| ------------------------------ | --------------------------------------------------------------------- |
| R_IOPORT_Open                  | Initializes internal driver data, then calls pin configuration function to configure pins.                                                                                          |
| R_IOPORT_PinsCfg               | Configures the functions of multiple pins by loading configuration data into the multiple registers.                                                                             |
| R_IOPORT_Close                 | Resets IOPORT registers.                                              |

---

### Hardware Connections

In this example, the required onboard connections are detailed in the Connections Table below.:
| From Pin                     | To Pin                        | Connection Description                 |
| -----------------------------| ------------------------------| ---------------------------------------|
| CN13 Pin D30 (P00_0 - TIM0_0)| CN13 Pin D26 (P00_2 - ATOM0_0)| Connect TIM0_0 input to ATOM0_0 output |

# Operation

## Module Configuration Notes
The table below shows the GTM common configurations that are different from the default settings.
|Parameter                                               | Default Value             | Used Value         |
|--------------------------------------------------------|---------------------------|--------------------|
| Parameter Checking                                     | Default (BSP )            | Enabled            |
| Submodules in used > TIM                               | Disabled                  | Enabled            |
| Submodules in used > ATOM, ADTM                        | Disabled                  | Enabled            |
| Interrupts > Cluster 0 > Interrupt Selection 00 > Interrupt Factor > TIM Shared interrupt 0    | Not selected              | Selected                    |
| Interrupts > Cluster 0 > Interrupt Selection 00 > Priority                                      | Disabled                  | Priority 0 (highest)        |

The table below shows the ATOM configurations that are different from the default settings.
|Parameter                                               | Default Value             | Used Value         |
|--------------------------------------------------------|---------------------------|--------------------|
| Parameter Checking                                     | Default (BSP )            | Enabled            |
| General > Channel Type                                 | Signal Output Mode Immediate (SOMI) | Signal Output Mode PWM (SOMP)   |
| General > AGC trigger source setting > Trigger Source Enable | Enabled             | Disabled           |
| General > AGC trigger source setting > Time Base Trigger Enable | Enabled          | Disabled           |
| SOMP    > Period                                       | 0                         | 800                |
| SOMP    > SR0 initial value                            | 2                         | 800                |
| SOMP    > SR1 initial value                            | 2                         | 400                |
| Pins    > ATOM0_0                                      | None                      | P00_2              |

The table below shows the TIM configurations that are different from the default settings.
|Parameter                                               | Default Value             | Used Value         |
|--------------------------------------------------------|---------------------------|--------------------|
| Parameter Checking                                     | Default (BSP )            | Enabled            |
| Pins    > TIM0_0                                       | None                      | P00_0              |

## Running the Example

**Step 01**: Build and download the example project to the Renesas U2B10 target board using e2studio.

**Step 02**: Debug project and set break point.

**Step 03**: Open GTM Module.
![r_gtm_tim_ep](images/r_gtm_tim_ep_open_gtm_module.png "Open GTM Module")

**Step 04**: Open TIM Module.
![r_gtm_tim_ep](images/r_gtm_tim_ep_open_tim_module.png "Open TIM Module")

**Step 05**: Set callback function for TIM channel.
![r_gtm_tim_ep](images/r_gtm_tim_ep_CallbackSet_tim_module.png "Set callback function for TIM channel.")

**Step 06**: Start TIM channel.
![r_gtm_tim_ep](images/r_gtm_tim_ep_start_tim_module.png "Start TIM channel.")

**Step 07**: Open and Start ATOM Module.
![r_gtm_tim_ep](images/r_gtm_tim_ep_open_and_start_atom_module.png "Open and Start ATOM Module.")

**Step 08**: Wait for the TIM interrupt to occur.
![r_gtm_tim_ep](images/r_gtm_tim_ep_wait_interrupt_tim.png "Wait for the TIM interrupt to occur.")

**Step 09**: Interrupt TIM was raised.
![r_gtm_tim_ep](images/r_gtm_tim_ep_interrupt_tim_was_raised.png "Interrupt TIM was raised.")

**Step 10**: Stop TIM Channel.
![r_gtm_tim_ep](images/r_gtm_tim_ep_stop_tim_module.png "Stop TIM Channel")

**Step 11**: Stop all modules.
![r_gtm_tim_ep](images/r_gtm_tim_ep_stop_all_module.png "Stop all modules")
