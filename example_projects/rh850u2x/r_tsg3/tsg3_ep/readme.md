# Introduction
This example code describes the sample program to generate high-resolution PWM signals using HT-PWM mode using Renesas TSG3 driver on RH850 U2B10 microcontroller.

The PWM outputs are generated on six channels: **TSG30O1 & TSG30O2 for U Phase**, **TSG30O3 & TSG30O4 for V Phase**, **TSG30O5 & TSG30O6 for W Phase**, corresponding to the three motor phases **U, V, and W**. Each phase has complementary outputs:

- **Phase U**: 30% duty cycle
- **Phase V**: 50% duty cycle
- **Phase W**: 60% duty cycle

In this example, dead time insertion is enabled to prevent cross-conduction, and the dead time value is set to **10 ticks** for all complementary outputs.

This configuration is commonly used in 3-phase motor control applications, where precise timing and dead-time insertion are critical for safe and efficient inverter.

> **Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

---
# Required Resources
## Hardware

* Renesas RH850 U2B10 MCU (R7F70254xFABG-C)
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
* Logic analyzer
* USB cable
* E2 Debugger
* Connection wires

## Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH V2.08.00**.
* Example project: `r_tsg3_ep`

---
# FSP Modules Used

| Module Name   | Usage                                                                                  | Searchable Keyword |
|---------------|----------------------------------------------------------------------------------------|--------------------|
| r_tsg3        | Motor Control Timer (TSG3) for PWM generation                                          | Timers             |
| r_ioport      | Pin configuration and initialization                                                   | System             |

## API Usage

The following TSG3 APIs are used in this example:

| API Name                       | Usage                                                                 |
| ------------------------------ | --------------------------------------------------------------------- |
| R_TSG3_Open                    | Initializes the TSG3 instance and applies configuration settings.     |
| R_TSG3_CallbackSet             | Assigns a callback function for handling interrupts or events.        |
| R_TSG3_Start                   | Starts the TSG3 timer operation.                                      |
| R_TSG3_DeadTimeReWrite         | Updates the dead time values for each PWM phase.                      |
| R_TSG3_DutyCycleSet            | Sets the duty cycle for a specific PWM phase (U, V, or W).            |
| R_TSG3_PeriodSet               | Sets the PWM period for the TSG3 instance.                            |
| R_TSG3_StatusGet               | Retrieves the current status of the TSG3 instance.                    |
| R_TSG3_InfoGet                 | Retrieves configuration and runtime information of the TSG3 instance. |
| R_TSG3_StatusFlagsGet          | Gets the status flags of the TSG3 instance.                           |
| R_TSG3_Reset                   | Resets the TSG3 instance to its initial state.                        |
| R_TSG3_Disable                 | Disables the PWM output (activates inactive output function).         |
| R_TSG3_Enable                  | Enables the PWM output (deactivates inactive output function).        |
| R_TSG3_Stop                    | Stops the TSG3 timer operation.                                       |
| R_TSG3_Close                   | Closes the TSG3 instance and releases resources.                      |
---
# Operation

## Module Configuration Notes
The table below shows the configurations that are different from the default settings.
|Parameter                                               | Default Value             | Used Value         |
|--------------------------------------------------------|---------------------------|--------------------|
| Parameter Checking                                     | Default (BSP )            | Enabled            |
| Deadtime Rewrite Protection                            | Disabled                  | Enabled            |
| General > Mode                                         | PWM mode                  | High Accuracy Triangular PWM mode (HT-PWM)     |
| Output > Duty Cycle > U Phase Duty Cycle               | 0                         | 30             |
| Output > Duty Cycle > V Phase Duty Cycle               | 0                         | 50             |
| Output > Duty Cycle > W Phase Duty Cycle               | 0                         | 60             |
| Output > Deadtime > Deadtime Forward Switching         | 1                         | 200            |
| Output > Deadtime > Deadtime Reverse Switching         | 1                         | 200            |
| Interrupts > Peak Interrupt > Interrupt Generation     | Disable                   | Enable         |
| Interrupts > Peak Interrupt > Interrupt Priority       | Disabled                  | Priority 15    |
| Interrupts > Valley Interrupt > Interrupt Generation   | Disable                   | Enable         |
| Interrupts > Valley Interrupt > Interrupt Priority     | Disabled                  | Priority 15    |
| Interrupts > Error Interrupt  > Error Interrupt Generation   | Disable             | Enable         |
| Interrupts > Error Interrupt  > Pinout 5 and 6 Simultaneous Active States Detection Interrupt Generation   | Disable                   | Enable         |
| Interrupts > Error Interrupt  > Pinout 3 and 4 Simultaneous Active States Detection Interrupt Generation   | Disable                   | Enable         |
| Interrupts > Error Interrupt  > Pinout 1 and 2 Simultaneous Active States Detection Interrupt Generation   | Disable                   | Enable         |
| Interrupts > Error Interrupt > Interrupt Priority      | Disabled                  | Priority 15    |
| Interrupts > Warning Interrupt > Interrupt Generation  | Disable                   | Enable         |
| Interrupts > Warning Interrupt > Interrupt Priority    | Disabled                  | Priority 15    |

## Hardware Connections
In this example, the required onboard connections are detailed in the Connections Table below.:
| Logic Analyzer | Y-RH850-U2B-468PIN-PB-T1-V1        |
|----------------|------------------------------------|
| Channel 0      | CN5 Pin 34 - G17 (P21_2 - TSG30O1) |
| Channel 1      | CN5 Pin 33 - H17 (P21_3 - TSG30O2) |
| Channel 2      | CN5 Pin 36 - G18 (P21_4 - TSG30O3) |
| Channel 3      | CN5 Pin 35 - H18 (P21_5 - TSG30O4) |
| Channel 4      | CN5 Pin 42 - G21 (P25_4 - TSG30O5) |
| Channel 5      | CN5 Pin 41 - H21 (P25_3 - TSG30O6) |
| Channel 6      | CN15 Pin 45 - B23 (P02_3 - TSG30O0) |
| GND            | Any GND pin                        |

* Connect the logic analyzer's input channel to the designated signal pin on the RH850/U2B10 MCU, as listed in **Connections Table**.
* Connect the logic analyzer's ground lead to any available ground pin on the MCU.

## Running the Example
1. Flash the project to the RH850/U2B10 board.
2. Open the logic analyzer software.
3. Reset the board.
4. Observe the PWM wave:

* U Phase 30% Duty Cycle with deadtime 2.5 us (200 clock count)
![PWM Wave 30](images/tsg3_u_phase_30_duty_cycle.png "PWM Wave 30%")
* V Phase 50% Duty Cycle with deadtime 2.5 us (200 clock count)
![PWM Wave 50](images/tsg3_v_phase_50_duty_cycle.png "PWM Wave 50%")
* W Phase 60% Duty Cycle with deadtime 2.5 us (200 clock count)
![PWM Wave 60](images/tsg3_w_phase_60_duty_cycle.png "PWM Wave 60%")

#### Duty Cycle Update
This section demonstrates how to update the PWM duty cycle for each phase (U, V, and W) and deadtime value using the TSG3 API:
![PWM Duty Cycle Set](images/tsg3_call_api_change_duty_cycle_code.png "PWM Duty Cycle Set API")

The full duty cycle count (100%) is count as: duty_count = period_count + deadtime_forward + deadtime_reverse.
- **Deadtime**: Dead time set to `400` ticks (width = 5 us).
- **Phase U**: Duty cycle set to `10800` ticks (duty cycle = 100%, odd pin is constant High and even pin is constant Low).
- **Phase V**: Duty cycle set to `5400` ticks (duty cycle = 50%).
- **Phase W**: Duty cycle set to `0` ticks (duty cycle = 0%, odd pin is constant Low and even pin is constant High).

![PWM Duty Cycle Set](images/tsg3_call_api_change_duty_cycle.png "PWM Duty Cycle Set API")

> **Note**: Change duty cycle of V and W phases before setting duty of U phase to trigger reload.
