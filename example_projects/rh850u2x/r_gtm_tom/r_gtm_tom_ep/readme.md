# Introduction
This example demonstrates GTM TOM in Continuous Counting Up mode. It shows a minimal to generate a PWM waveform, wait for the first TOM interrupt, then update the waveform parameters at runtime. This example code provides a sample program for the GTM TOM HAL driver on Renesas RH850/U2x microcontrollers.

Update mechanism: The example uses the TOM TGC shadow‑update path so parameter changes are applied coherently. Specifically, TOM_TGC_GLB_CTRL.UPEN_CTRL is set to enable update allowing CM0/CM1 to be copied from SR0/SR1 at the channel’s shadow‑load synchronization point (glitch‑free period/duty updates).

> **Note**: The targeted software for this application is only to be used as reference purposes only and Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out a thorough evaluation in a suitable environment.

---
# Required Resources
## Hardware

* Renesas RH850 U2B10 MCU (R7F70254AFABA-C)
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
* Logic analyzer
* USB cable
* E2 Debugger
* Connection wires

## Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.
* Example project: `r_gtm_tom_ep`.

# FSP Modules Used

| Module Name   | Usage                                                                                  | Searchable Keyword |
|---------------|----------------------------------------------------------------------------------------|--------------------|
| r_gtm         | Generic Timer Module                                                                   | Timers             |
| r_gtm_tom     | Timer Output Module                                                                    | Timers             |
| r_ioport      | Pin configuration and initialization                                                   | System             |

## API Usage
The following GTM APIs are used in this example:

| API Name                       | Usage                                                                 |
| ------------------------------ | --------------------------------------------------------------------- |
| R_GTM_Open                     | Initialize GTM common resources.                                      |
| R_GTM_Close                    | Deinitialize GTM common resources.                                    |


The following TOM APIs are used in this example:

| API Name                       | Usage                                                                 |
| ------------------------------ | --------------------------------------------------------------------- |
| R_GTM_TOM_Open                 | Open and configure the TOM channel per config.                        |
| R_GTM_TOM_CallbackSet          | Register callback for  TOM events (e.g., CCU interrupts).             |
| R_GTM_TOM_Start                | Start waveform generation; enable channel/trigger.                    |
| R_GTM_TOM_PeriodSet            | Update PWM period.                                                    |
| R_GTM_TOM_DutyCycleSet         | Update PWM duty cycle.                                                |
| R_GTM_TOM_Stop                 | Stop waveform generation.                                             |
| R_GTM_TOM_Close                | Close the TOM channel and release resources.                          |

---
# Operation

## Module Configuration Notes
The table below shows the GTM common configurations that are different from the default settings.
|Parameter                                               | Default Value             | Used Value         |
|--------------------------------------------------------|---------------------------|--------------------|
| Parameter Checking                                     | Default (BSP )            | Enabled            |
| Submodules in used > TOM, TDTM	                     | Disable                   | Enabled            |
| Architecture Configuration (ARCH/AEI) > Cluster Clock Configuration > Cluster 0| Cluster is enabled without clock divider 2| Cluster is enabled without clock divider|
|Interrupts > Submodule Interrupt Selection > Cluster 0 > Interrupt Selection 00 > Interrupt Factor > TOM0 Shared interrupt 0| Disable| Enable|
|Interrupts > Submodule Interrupt Selection > Cluster 0 > Interrupt Selection 00 > Priority| Disabled| Enable|

The table below shows the TOM configurations that are different from the default settings.
|Parameter                                               | Default Value             | Used Value         |
|--------------------------------------------------------|---------------------------|--------------------|
| Parameter Checking                                     | Default (BSP )            | Enabled            |
|General > Name| g_timer0| g_continuous_counting_up_mode_tom|
| TGC > Signal level shadow                              | Low                       | High               |
| TGC > Update Enable Control	                         | No Change                 | Enabled            |
| TGC > Channel Enable Control	                         | No Change                 | Enabled            |
| TGC > Output Enable Control	                         | No Change                 | Enabled            |
| CH > SR0 Init value	                                 | 0                         | 0x1000             |
| CH > SR1 Init value	                                 | 0                         | 0x800              |
| Interrupts > Callback	                                 | NULL                      | gtm_tom_callback   |
| Interrupts > Enable CCU0 interrupt signal	             | Disabled                  | Enable             |
| Interrupts > Enable CCU1 interrupt signal	             | Disabled                  | Enable             |
| Pins > TOM0_0	                                         | None                      | P00_0              |

## Hardware Connections
In this example, the required onboard connections are detailed in the Connections Table below.:
| Logic Analyzer | Y-RH850-U2B-468PIN-PB-T1-V1    |
|----------------|--------------------------------|
| Channel 1      | CN13 Pin D30 (P00_0 - TOM0_0)  |
| GND            | JP9                            |

* Connect the logic analyzer's input channel to the designated signal pin on the RH850/U2B10 MCU, as listed in **Connections Table**.
* Connect the logic analyzer's ground lead to any available ground pin on the MCU.

## Running the Example
1. Flash the project to the RH850/U2B10 board.
2. Open the logic analyzer software.
3. Reset the board.
4. Observe the PWM wave:
* PWM 50 % Duty Cycle - Period 20.48 us
![PWM Wave 50](images/tom_period_20.48_duty_50.png "PWM Wave 50% - Period 20 kHz")
* PWM 25 % Duty Cycle - Period 7.68 us
![PWM Wave 25](images/tom_period_7.68_duty_25.png "PWM Wave 25% - Period 25 kHz")

#### Period calculation.
This section demonstrates how to update the PWM period using the GTM TOM API:
For TOM **Continuous Counting Up** PWM, the period in timer **ticks** is determined by the GTM CMU input clock. The 'Clock Management Unit (CMU) > Fixed Clock Resolution' is set to 200 MHz in this example.

$$
\text{period\_ticks} = \frac{f_{\text{CMU}}}{\text{prescaler} \times f_{\text{PWM}}}
$$

With **CMU clock = 200 MHz**, **prescaler = 1**, and desired **PWM period = 20.48 µs**:

$$
\text{period\_ticks} = f_{clock} \times T
$$

$$
= 200{,}000{,}000 \times 20.48 \times 10^{-6}
$$

$$
= \mathbf{4096}
$$

#### Duty Cycle Calculation

This section demonstrates how to compute and update the PWM **duty** (in **ticks**) using the GTM TOM API.

The duty in ticks is derived from the desired duty ratio and the `period_ticks`:

$$
\text{duty\_ticks}=\left\lfloor \frac{\text{duty\%}}{100}\times \text{period\_ticks}\right\rfloor
$$

With **period_ticks = 4096** (from the period calculation above) and **duty = 50%**:

$$
\text{duty\_ticks}=\frac{50}{100}\times 4096=\mathbf{2048}
$$

