# Introduction #

This example demonstrates how to use the TAUJ module on the U2x FSP to generate a PWM output. The program initially outputs a PWM signal with a 25 ms period and 50% duty cycle. After 500 ms, the duty cycle is updated to 75%.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the TAUJ example project, the following resources are needed:

### Hardware ###

* Renesas RH850 U2Cx MCUs (R7F702600AFABB-C)
* Piggyback Board: Y-RH850-U2C8-292Pin-PB-T1-V1-D020145_06_V0400
* Logic analyzer
* E2 debugger
* USB cable
* Connection wires

### Software ###

* FSP version v1.1.0 or later.
* e2studio 2026-10.1 or later.
* Compiler CCRH v2.08.00
* Example project: tauj_ep

## FSP Modules Used ##

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name   | Usage                                                                                  | Searchable Keyword |
|---------------|----------------------------------------------------------------------------------------|--------------------|
| r_tauj        | Timer Array Unit J for PWM generation                                                  | Timers             |
| r_ioport      | Pin configuration and initialization                                                   | System             |

## Module Configuration Notes ##
* For PWM Output function, the Period of Master and Slave channels must be identical.

The table below lists the configurations that are different than default.

**TAUJ master channel configuration:**

|Parameter                | Default Value             | Used Value         |
|-------------------------|---------------------------|--------------------|
| General > Name      | g_timer0            | g_timer_master         |
| General > Function      | Interval Timer            | PWM Output         |
| General > Channel Type  | Independent               | Master             |
| Synchronous Operation > Name of Slave Channel 1        | NULL                   | g_timer_slave           |

**TAUJ slave channel configuration:**

|Parameter                | Default Value             | Used Value         |
|-------------------------|---------------------------|--------------------|
| General > Name      | g_timer0            | g_timer_slave         |
| General > Function      | Interval Timer            | PWM Output         |
| General > Channel       | Channel 0                 | Channel 1          |
| General > Channel Type  | Independent               | Slave              |

## API Usage ##

The following TAUJ APIs are used in this example:

| API Name                       | Usage                                                 |
| ------------------------------ | ----------------------------------------------------- |
| R_TAUJ_OPEN                    | Initializes the timer module and applies configurations.                |
| R_TAUJ_START                   | Starts timer.     |
| R_TAUJ_InfoGet                 | Get timer information and store it in provided pointer p_info.                      |
| R_TAUJ_DutyCycleSet            | Sets duty cycle for Slave channel of PWM Output feature. |
| R_TAUJ_Stop                    | Stops timer. |
| R_TAUJ_Close                   | Stops counter, disables output pins, and clears internal driver data.  |

## Verifying operation ##

### Hardware Connections ###

* Connect the logic analyzer input pin to P20_3 on the RH850 U2C8 MCU.
* Connect the logic analyzer ground to any ground pin on the MCU.

The table below lists the pin connection for running this example on Piggyback Board: Y-RH850-U2C8-292Pin-PB-T1-V1.

| Logic Analyzer | Y-RH850-U2C8-292Pin-PB-T1-V1 |
|----------------|----------------------------|
| Input          |  (P20_3)             |
| GND            |  (GND)               |

### Running the Example

1. Flash the project to the RH850 U2C8 board.
2. Open the logic analyzer software.
3. Reset the board.
4. Observe the PWM wave:
* Initial: Period = 25 ms, Duty Cycle = 50%
* After 500 ms: Duty Cycle = 75%

![PWM Wave 50](images/tauj_pwm_50.png "PWM Wave 50%")

![PWM Wave 75](images/tauj_pwm_75.png "PWM Wave 75%")
