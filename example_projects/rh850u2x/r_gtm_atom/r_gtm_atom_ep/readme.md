# Introduction
This example demonstrates GTM ATOM Signal Output Mode PWM (SOMP) in Continuous Counting Up mode. It shows a minimal, event‑driven flow to generate a PWM waveform, wait for the first ATOM interrupt, then update the waveform parameters at runtime. This example code provides a sample program for the GTM ATOM HAL driver on Renesas RH850/U2x microcontrollers.

Update mechanism: The example uses the ATOM AGC shadow‑update path so parameter changes are applied coherently. Specifically, UPEN_CTRL[k] is set to enable update allowing CM0/CM1 to be copied from SR0/SR1 at the channel’s shadow‑load synchronization point (glitch‑free period/duty updates).

> **Note**: The targeted software for this application is only to be used as reference purposes only and Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out a thorough evaluation in a suitable environment.

---
# Required Resources
## Hardware

* Renesas RH850 U2B10 MCU (R7F70254xAFABG-C)
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
* Logic analyzer
* USB cable
* E2 Debugger
* Connection wires

## Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.
* Example project: `r_gtm_atom_ep`.

# FSP Modules Used

| Module Name   | Usage                                                                                  | Searchable Keyword |
|---------------|----------------------------------------------------------------------------------------|--------------------|
| r_gtm         | Generic Timer Module                                                                   | Timers             |
| r_gtm_atom    | ARU-connected Timer Output Module for PWM generation                                   | Timers             |
| r_ioport      | Pin configuration and initialization                                                   | System             |

## API Usage
The following GTM APIs are used in this example:

| API Name                       | Usage                                                                 |
| ------------------------------ | --------------------------------------------------------------------- |
| R_GTM_Open                     | Initialize GTM common resources.                                      |
| R_GTM_Close                    | Deinitialize GTM common resources.                                    |


The following ATOM APIs are used in this example:

| API Name                       | Usage                                                                 |
| ------------------------------ | --------------------------------------------------------------------- |
| R_GTM_ATOM_Open                | Open and configure the ATOM channel (SOMP continuous-up) per config.  |
| R_GTM_ATOM_CallbackSet         | Register callback for ATOM events (e.g., CCU interrupts).             |
| R_GTM_ATOM_Start               | Start waveform generation; enable channel/trigger.                    |
| R_GTM_ATOM_InfoGet             | Get static/info parameters.                                           |
| R_GTM_ATOM_StatusGet           | Get runtime status.                                                   |
| R_GTM_ATOM_PeriodSet           | Update PWM period.                                                    |
| R_GTM_ATOM_DutyCycleSet        | Update PWM duty cycle.                                                |
| R_GTM_ATOM_Stop                | Stop waveform generation.                                             |
| R_GTM_ATOM_Close               | Close the ATOM channel and release resources.                         |

---
# Operation

## Module Configuration Notes
### GTM Common Default Configuration Used (Timers > Timer Driver on r_gtm)
The table below shows the GTM common configurations that are different from the default settings.
|Parameter                                               | Default Value             | Used Value         |
|--------------------------------------------------------|---------------------------|--------------------|
| Parameter Checking                                     | Default (BSP )            | Enabled            |
| Submodules in used > ATOM, ADTM                        | Disabled                  | Enabled            |
| General > Name| g_timer0| g_gtm_common|
| Architecture Configuration (ARCH/AEI) > Cluster Clock Configuration > Cluster 0                                             | Cluster is enabled with clock divider 2                  | Cluster is enabled without clock divider                     |
| Interrupts > Submodule Interrupt Selection > Cluster 0 > Interrupt Selection 00 > Interrupt Factor > ATOM0 Shared interrupt 0 | Not selected | Selected |
| Interrupts > Submodule Interrupt Selection > Cluster 0 > Interrupt Selection 00 > Priority| Disabled|  Priority 0 (highest)|

### ATOM Default Configuration Used (Timers > Timer Driver on r_gtm_atom)
The table below shows the ATOM configurations that are different from the default settings.
|Parameter                                               | Default Value             | Used Value         |
|--------------------------------------------------------|---------------------------|--------------------|
| Parameter Checking                                     | Default (BSP )            | Enabled            |
| General > AGC trigger source setting > Enable update CM0, CM1 and CLK_SRC from SR0, SR1 and CLK_SRC_SR        | Disabled                            | Enabled                          |
| General > Name                                         | g_timer0                  | g_somp_count_up|
| General > Channel Type                                 | Signal Output Mode Immediate (SOMI)            | Signal Output Mode PWM (SOMP)    |
| General > Enable ARU                                   | Enabled                   | Disabled           |
| SOMP    > SR0 initial value                            | 2                         | 0x2710             |
| SOMP    > SR0 initial value                            | 2                         | 0x1388             |
| Interrupt    > Enable CCU0 interrupt signal            | Disable                   | Enable             |
| Interrupt    > Interrupt Priority                      | Disabled                  | Priority 10        |
| Pins    > ATOM0_0                                      | None                      | P00_2              |

## Hardware Connections
In this example, the required onboard connections are detailed in the Connections Table below.:
| Logic Analyzer | Y-RH850-U2B-468PIN-PB-T1-V1    |
|----------------|--------------------------------|
| Channel 1      | CN13 Pin D26 (P00_2 - ATOM0_0) |
| GND            | JP9                            |

* Connect the logic analyzer's input channel to the designated signal pin on the RH850/U2B10 MCU, as listed in **Connections Table**.
* Connect the logic analyzer's ground lead to any available ground pin on the MCU.

## Running the Example
1. Flash the project to the RH850/U2B10 board.
2. Open the logic analyzer software.
3. Reset the board.
4. Observe the PWM wave:

* PWM 50 % Duty Cycle - Period 20 kHz
![PWM Wave 50](images/atom_period_20khz_duty_50.png "PWM Wave 50% - Period 20 kHz")
* Period 25kHz
![Period 25kHz](images/atom_period_25khz.png "Period 25 kHz")
* PWM 25 % Duty Cycle - Period 25 kHz
![PWM Wave 25](images/atom_period_25khz_duty_25.png "PWM Wave 25% - Period 25 kHz")

#### Period calculation.
This section demonstrates how to update the PWM period using the GTM ATOM API:
For ATOM **SOMP continuous-up** PWM, the period in timer **ticks** is determined by the GTM CMU input clock. The 'CMU  > CLK_RES_0 > OUTPUT > Clock' is set to 200 MHz in this example.

$$
\text{period\_ticks} = \frac{f_{\text{CMU}}}{\text{prescaler} \times f_{\text{PWM}}}
$$

With **CMU clock = 200 MHz**, **prescaler = 1**, and desired **PWM = 20 kHz**:

$$
\text{period\_ticks} = \frac{200{,}000{,}000}{1 \times 20{,}000} = \mathbf{10{,}000}
$$


#### Duty Cycle Calculation

This section demonstrates how to compute and update the PWM **duty** (in **ticks**) using the GTM ATOM API.

The duty in ticks is derived from the desired duty ratio and the `period_ticks`:

$$
\text{duty\_ticks}=\left\lfloor \frac{\text{duty\%}}{100}\times \text{period\_ticks}\right\rfloor
$$

With **period_ticks = 10,000** (from the period calculation above) and **duty = 50%**:

$$
\text{duty\_ticks}=\frac{50}{100}\times 10{,}000=\mathbf{5{,}000}
$$

