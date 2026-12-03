# Introduction
This example demonstrates the GTM DPLL operating in Subpulse Normal mode to generate nominal SUB_INC pulses synchronized to a valid external TRIGGER stream.Used for stable time-base generation and clock synchronization in applications where the reference trigger signal is continuous and reliable.

> **Note**: The targeted software for this application is only to be used as reference purposes only and Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out a thorough evaluation in a suitable environment.

---
# Required Resources
## Hardware

* Renesas RH850 U2B10 MCU (R7F70254xAFABG-C)
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
* USB cable
* E2 Debugger

## Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.
* Example project: `r_gtm_dpll_ep`.

# FSP Modules Used

| Module Name   | Usage                                                                                  | Searchable Keyword |
|---------------|----------------------------------------------------------------------------------------|--------------------|
| r_gtm         | Generic Timer Module                                                                   | Timers             |
| r_gtm_dpll    | Digital PLL Module                                                                     | Timers             |
| r_ioport      | Pin configuration and initialization                                                   | System             |

## API Usage

The following GTM APIs are used in this example:

| API Name                       | Usage                                                                 |
| ------------------------------ | ----------------------------------------------------------------------|
| R_GTM_Open                     | Initialize GTM common resources.                                      |
| R_GTM_Close                    | Deinitialize GTM common resources.                                    |
| R_GTM_CommonInfoGet            | Get common info of the timer.                                         |
| R_GTM_CommonStatusGet          | Get common status of the timer.                                       |
| R_GTM_Reset                    | Reset the whole module registers and status.                          |

The following DPLL APIs are used in this example:

| API Name                       | Usage                                                                       |
| ------------------------------ | ----------------------------------------------------------------------------|
| R_GTM_DPLL_Open                | Initializes the DPLL module.                                                |
| R_GTM_DPLL_ModuleStatusGet     | Get common status the DPLL module.                                          |
| R_GTM_DPLL_ModuleInfoGet       | Get common infor the DPLL module.                                           |
| R_GTM_DPLL_Enable              | Enable GTM_DPLL module.                                                     |
| R_GTM_DPLL_Start               | Start GTM_DPLL module.                                                      |
| R_GTM_DPLL_Stop                | Stop GTM_DPLL module.                                                       |
| R_GTM_DPLL_Disable             | Disable GTM_DPLL module.                                                    |
| R_GTM_DPLL_Reset               | Reset GTM Counter Register.                                                 |
| R_GTM_DPLL_Close               | Stops counter, disables interrupts, disables output pins, and driver data.  |

# Operation

## Module Configuration Notes

The table below shows the GTM common configurations that are different from the default settings.
|Parameter                                               | Default Value             | Used Value            |
|--------------------------------------------------------|---------------------------|-----------------------|
| Parameter Checking                                     | Default (BSP )            | Enabled               |
| Submodules in used > DPLL, MAP                         | Disable                   | Enabled               |


The table below shows the DPLL configurations to SMC0 Normal Mode that are different from the default settings.
|Parameter                                                          | Default Value             | Used Value               |
|-------------------------------------------------------------------|---------------------------|--------------------------|
| Parameter Checking                                                | Default (BSP )            | Enabled                  |
| Trigger Signal > Timstamp Calculation > Trigger input Delay       | 0                         | 1                        |
| Trigger Signal > Timstamp Calculation > Filter Time Value         | 0                         | 1                        |
| Trigger Signal > Correction Factor > Current Deviation Correction | 0                         | 1                        |
| Trigger Signal > Prediction Context > Active Pointer              | 0                         | 1                        |
| Trigger Signal > Prediction Context > Number Of Used Time Element | 0                         | 1                        |
| Trigger Signal > Prediction Context > Previous Sync Count         | 0                         | 1                        |
| Trigger Signal > Prediction Context > Automatic Deviation         | Disabled                  | Enabled                  |
| Subpulse Mode  > Smc0 Normal > Resolution Trigger Path            | SUBPULSE RESOLUTION HIGH  | SUBPULSE RESOLUTION LOW  |
| Subpulse Mode  > Smc0 Normal > Resolution Mulitiplier MLT         | 0                         | 15                       |
| Subpulse Mode  > Smc0 Normal > Sync Factor SYN_T                  | 0                         | 2                        |
| Subpulse Mode  > Smc0 Normal > Reciprocal Value RCDT_TX           | 0                         | 0x00100000               |
| Subpulse Mode  > Smc0 Normal > Initial INC_CNT1 Value             | 0                         | 64                       |


## Running the Example
1. Build and download the example project to the Renesas U2B10 target board using e2studio.
2. Debug project and set break point.

* Initializes the DPLL module.
![r_gtm_dpll_ep](images/r_gtm_dpll_init.png "Initializes the DPLL module.")

* Simulate first rotation to find gap & sync.
![r_gtm_dpll_ep](images/r_gtm_dpll_simulate_first.png "Simulate first rotation to find gap & sync.")

* Simulate Second rotation to verify lock.
![r_gtm_dpll_ep](images/r_gtm_dpll_simulate_second.png "Simulate Second rotation to verify lock.")

* Close the DPLL module.
![r_gtm_dpll_ep](images/r_gtm_dpll_deinit.png "Close the DPLL module.")
