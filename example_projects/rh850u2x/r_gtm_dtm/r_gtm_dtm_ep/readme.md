# Introduction
This example illustrates the GTM DTM (Dead Time Module) operating in Standard Dead Time Generation mode.<br>
It demonstrates a minimal control flow to generate complementary signal pairs from an input source (such as ATOM or TOM), apply edge delays (dead time) to both rising and falling edges, and update these dead-time parameters at runtime.<br>
This mode is primarily used to control power semiconductor devices in a half-bridge configuration to prevent shoot-through conditions.<br>
The example code provides a reference implementation for the GTM DTM HAL driver on Renesas RH850 microcontrollers.

> **Note**: The targeted software for this application is only to be used as reference purposes only and Renesas Electronics Corporation does not guarantee its operations.
>
> Please use this software only after carrying out a thorough evaluation in a suitable environment.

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
* Example project: `r_gtm_dtm_ep`.

# FSP Modules Used

| Module Name | Usage                                                                       | Searchable Keyword |
|-------------|-----------------------------------------------------------------------------|--------------------|
| r_gtm       | Generic Timer Module.                                                       | Timers             |
| r_gtm_atom  | ARU-connected Timer Output Module for PWM generation.                       | Timers             |
| r_gtm_dtm   | DTM-connected ATOM Output Module for additional module dead-time insertion. | Timers             |
| r_ioport    | Pin configuration and initialization.                                       | System             |

## API Usage

The following GTM APIs are used in this example.

| API Name    | Usage                              |
| ------------| -----------------------------------|
| R_GTM_Open  | Initialize GTM common resources.   |
| R_GTM_Close | Deinitialize GTM common resources. |

The following ATOM APIs are used in this example.

| API Name                | Usage                                                                |
| ------------------------| ---------------------------------------------------------------------|
| R_GTM_ATOM_Open         | Open and configure the ATOM channel (SOMP continuous-up) per config. |
| R_GTM_ATOM_Start        | Start waveform generation; enable channel/trigger.                   |
| R_GTM_ATOM_DutyCycleSet | Update PWM duty cycle.                                               |
| R_GTM_ATOM_Stop         | Stop waveform generation.                                            |
| R_GTM_ATOM_Close        | Close the ATOM channel and release resources.                        |

The following DTM APIs are used in this example.

| API Name                    | Usage                                                                       |
| ----------------------------| ----------------------------------------------------------------------------|
| R_GTM_DTM_Open              | Open and configure the DTM channel per config.                              |
| R_GTM_DTM_DeadTimeSet       | Update the dead time values via the mechanism of dead time shadow register. |
| R_GTM_DTM_SynchronousUpdate | Synchronous update mechanism of Channel Control Register 2.                 |
| R_GTM_DTM_Close             | Close the DTM channel and release resources.                                |

# Operation

## Module Configuration Notes

The table below shows the GTM common configurations that are different from the default settings.

|Parameter                                                                                                                      | Default Value                           | Used Value                               |
|-------------------------------------------------------------------------------------------------------------------------------|-----------------------------------------|------------------------------------------|
| Parameter Checking                                                                                                            | Default (BSP )                          | Enabled                                  |
| Submodules in used > ATOM, ADTM                                                                                               | Disabled                                | Enabled                                  |
| Architecture Configuration (ARCH/AEI) > Cluster Clock Configuration > Cluster 0                                               | Cluster is enabled with clock divider 2 | Cluster is enabled without clock divider |

The table below shows the ATOM configurations that are different from the default settings.

|Parameter                                                                                               | Default Value                       | Used Value                    |
|--------------------------------------------------------------------------------------------------------|-------------------------------------|-------------------------------|
| Parameter Checking                                                                                     | Default (BSP )                      | Enabled                       |
| General > AGC trigger source setting > Enable update CM0, CM1 and CLK_SRC from SR0, SR1 and CLK_SRC_SR | Disabled                            | Enabled                       |
| General > Name                                                                                         | g_timer0                            | g_somp_UD_ch0                 |
| General > Channel Type                                                                                 | Signal Output Mode Immediate (SOMI) | Signal Output Mode PWM (SOMP) |
| General > Enable ARU                                                                                   | Enabled                             | Disabled                      |
| SOMP    > SR0 initial value                                                                            | 2                                   | 0x2710                        |
| SOMP    > SR1 initial value                                                                            | 2                                   | 0x1388                        |
| Pins    > ATOM0_0                                                                                      | None                                | P00_2                         |
| Pins    > ATOM0_0N                                                                                     | None                                | P34_0                         |

|Parameter                                                                                               | Default Value                       | Used Value                    |
|--------------------------------------------------------------------------------------------------------|-------------------------------------|-------------------------------|
| Parameter Checking                                                                                     | Default (BSP )                      | Enabled                       |
| General > AGC trigger source setting > Enable update CM0, CM1 and CLK_SRC from SR0, SR1 and CLK_SRC_SR | Disabled                            | Enabled                       |
| General > Name                                                                                         | g_timer1                            | g_somp_UD_ch1                 |
| General > Channel                                                                                      | GTM ATOM Channel 0                  | GTM ATOM Channel 1            |
| General > Channel Type                                                                                 | Signal Output Mode Immediate (SOMI) | Signal Output Mode PWM (SOMP) |
| General > Enable ARU                                                                                   | Enabled                             | Disabled                      |
| SOMP    > SR0 initial value                                                                            | 2                                   | 0x2710                        |
| SOMP    > SR1 initial value                                                                            | 2                                   | 0x1388                        |
| Pins    > ATOM0_1                                                                                      | None                                | P02_5                         |
| Pins    > ATOM0_1N                                                                                     | None                                | P02_6                         |

The table below shows the DTM configurations that are different from the default settings.

|Parameter                                                            | Default Value         | Used Value                             |
|---------------------------------------------------------------------|-----------------------|----------------------------------------|
| Parameter Checking                                                  | Default (BSP )        | Enabled                                |
| General > Name                                                      | g_timer0              | g_gtm_dtm0                             |
| General > Unit                                                      | DTM Unit 0            | DTM Unit 4                             |
| General > Channel                                                   | DTM Channel 0         | DTM Channel 1                          |
| Common setting > Clock setting                                      | SYS_CLK               | CLK0                                   |
| Common setting > DTM update setting > Enable shadow register update | Disable               | Enable                                 |
| Common setting > DTM update setting > Update mode                   | Asynchronous          | Signal IN0_edge used to trigger update |
| Channel > Output 0 setting > Deadtime path select                   | Feed through from DTM | Dead time path                         |
| Channel > Output 1 setting > Deadtime path select                   | Feed through from DTM | Dead time path                         |

## Hardware Connections

In this example, the required onboard connections are detailed in the Connections Table below.

| Logic Analyzer | Y-RH850-U2B-468PIN-PB-T1-V1        |
|----------------|------------------------------------|
| Channel 0      | CN13 Pin D26 (P00_2 - ATOM0_0)     |
| Channel 1      | CN5 Pin H4   (P34_0 - ATOM0_0N)    |
| Channel 2      | CN15 Pin B27 (P02_5 - ATOM0_1)     |
| Channel 3      | CN15 Pin B26 (P02_6 - ATOM0_1N)    |

* Connect the logic analyzer's input channel to the designated signal pin on the RH850/U2B10 MCU, as listed in **Connections Table**.
* Connect the logic analyzer's ground lead to any available ground pin on the MCU.

## Running the Example
1. Flash the project to the RH850/U2B10 board.
2. Open the logic analyzer software.
3. Observe the PWM wave:

* Initialize clocks, output path, function, and polarity.
![gtm_dtm_ep](images/r_gtm_dtm_read_data_1.png "Initialize clocks, output path, function , polarity")

* Configure mechanism synchronization for channel DTM.
![PWM Wave 50](images/r_gtm_dtm_read_data_2.png "Configure mechanism synchronization for channel DTM")

* Update the dead time values via the mechanism of dead time shadow register.
![PWM Wave 50](images/r_gtm_dtm_read_data_3.png "Update the dead time values via the mechanism of dead time shadow register")

The captures below verify that ATOM Unit 0 Channels 0 and 1 start synchronously. Channel 0 is observed directly without DTM processing, while Channel 1 is routed through DTM.

* **Figure 1 – Synchronized ATOM start:** ATOM0 Channel 0 and Channel 1 start from the same trigger. Channel 0 bypasses DTM; Channel 1 is the source connected to DTM.
![Synchronized start of ATOM0 Channels 0 and 1](images/r_gtm_dtm_result_1.png "ATOM0 Channels 0 and 1 start synchronously; Channel 0 bypasses DTM and Channel 1 feeds DTM")

* **Figure 2 – DTM output on Channel 1:** Channel 1 produces complementary outputs through DTM with a 75% duty-cycle setting and dead time applied to both rising and falling edges.
![ATOM0 Channel 1 complementary DTM outputs](images/r_gtm_dtm_result_2.png "ATOM0 Channel 1 through DTM: complementary outputs, 75% duty cycle, and dead time on both edges")

Expected result:
* ATOM0 Channel 0 provides the non-DTM reference waveform.
* ATOM0 Channel 1 is processed by DTM; with a 200 MHz clock, 400 dead-time ticks correspond to 2 us on each configured edge.

#### Period calculation.
This section demonstrates how to update the PWM period using the GTM ATOM API:
For ATOM **SOMP continuous-up PWM**, the period in timer **ticks** is determined by the GTM CMU input clock. The 'CMU  > CLK_RES_0 > OUTPUT > Clock' is set to 200 MHz in this example.

$$
\text{period\_ticks} = \frac{f_{\text{CMU}}}{\text{prescaler} \times f_{\text{PWM}}}
$$

With **CMU clock = 200 MHz**, **prescaler = 1**, and desired **PWM = 20 kHz**:

$$
\text{period\_ticks} = \frac{200{,}000{,}000}{1 \times 20{,}000} = \mathbf{10{,}000}
$$

$$
\text{ticks\_period} = \frac{1}{1 \times 200{,}000{,}000} = \mathbf{5ns}
$$

$$
\text{T\_pwm} = {5ns \times 10{,}000{,}} = \mathbf{50us}
$$

#### Duty Cycle Calculation

This section demonstrates how to compute and update the PWM **duty** (in **ticks**) using the GTM ATOM API.

The duty in ticks is derived from the desired duty ratio and the `period_ticks`:

$$
\text{duty\_ticks}=\left\lfloor \frac{\text{duty\%}}{100}\times \text{period\_ticks}\right\rfloor
$$

With **period_ticks = 10,000** (from the period calculation above) and **duty = 75%**:

$$
\text{duty\_ticks}=\frac{75}{100}\times 10{,}000=\mathbf{7{,}500}
$$

#### Dead time Calculation

This section demonstrates how to compute and update the **dead time** (in **ticks**) using the GTM DTM API.

With a **GTM CMU clock = 200 MHz** (5 ns per tick) and **deadtime_ticks = 400**:

$$
\text{deadtime}=5ns\times 400=\mathbf{2us}
$$
