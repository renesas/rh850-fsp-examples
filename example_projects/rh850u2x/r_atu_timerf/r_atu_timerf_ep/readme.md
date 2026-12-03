# Introduction

This example code describes the sample program for module ATU Timer F HAL Driver.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources

To build and run the module ATU Timer F example project, the following resources are needed.

### Hardware

* Renesas RH850 U2B10 MCUs (R7F70254xAFABG-C)
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
* E2 debugger
* Connection wires

### Software

* FSP version v1.1.0 or later.
* e2studio 2026-10.1 or later.
* U2x FSP Plugin: none
* Compiler CCRH v2.08.00

# Project Notes

## Sample Application Block Diagram
None

## FSP Modules Used

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name    | Usage                                       | Searchable Keyword |
| -------------- | ------------------------------------------- | ------------------ |
| r_atu          | ATU common control and clock configuration  | Timers             |
| r_atu_timere   | PWM output using ATU Timer E                | Timers             |
| r_atu_timerf   | Edge counting using ATU Timer F             | Timers             |
| r_ioport       | GPIO configuration for input capture signal | System             |
| r_ostm         | OSTM driver for timing control              | Timers             |

## Module Configuration Notes

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2B10 MCUs hardware user manual and the actual situation when running the sample application.

### ATU Common Configuration (r_atu)

#### General Configuration

| Module     | Parameter                  | Default Value       | Used Value |
| ---------- | -------------------------- | ------------------- | ---------- |
| ATU Common | General > Prescaler enable | Disabled            | Enabled    |
| ATU Common | General > Timer E enable   | Disabled            | Enabled    |
| ATU Common | General > Timer F enable   | Disabled            | Enabled    |

### ATU Timer E Configuration

| Module      | Parameter                               | Default Value  | Used Value             |
| ----------- | --------------------------------------- | -------------- | ---------------------- |
| ATU Timer E | General > Subblock                      | 0              | 0                      |
| ATU Timer E | General > Channel                       | 0              | 0                      |
| ATU Timer E | General > Reload function               | Disabled       | Enabled                |
| ATU Timer E | General > Period                        | 0x1000         | 100                   |
| ATU Timer E | Output > Duty Cycle Percent             | 50             | 5                     |
| ATU Timer E | Output > Output inversion               | Normal         | Normal                 |
| ATU Timer E | Interrupts > Duty match interrupt       | Disabled       | Enabled                |
| ATU Timer E | Interrupts > Cycle match interrupt      | Disabled       | Enabled                |
| ATU Timer E | Interrupts > Priority                   | 15             | 15                     |
| ATU Timer E | Interrupts > Callback                   | NULL           | atu_timere_pwm_signal_callback   |

### ATU Timer F (Edge Counting in a Given Time) Configuration

| Module      | Parameter                               | Default Value  | Used Value             |
| ----------- | --------------------------------------- | -------------- | ---------------------- |
| ATU Timer E | General > Operation mode                   | Edge Counting in a Given Time             | Edge Counting in a Given Time                     |
| ATU Timer E | General > Subblock                      | 0              | 1                      |
| ATU Timer E | General > Edge Select                   | Rising edge    | Falling edge                |
| ATU Timer E | Interrupts > Priority                   | 15             | 0                     |
| ATU Timer E | Interrupts > Callback                   | NULL           | atu_timerf_edge_counting_in_time_callback   |

### OSTM Configuration (r_ostm)

#### General Configuration

| Module      | Parameter                 | Default Value       | Used Value       |
| ----------- | ------------------------- | ------------------- | ---------------- |
| OSTM        | General > Period          | 1000                | 399             |
| OSTM        | Interrupts > Priority     | 15                  | 5               |
| OSTM        | Interrupts > Callback     | NULL                | ostm_callback   |

## API Usage

The table below lists the ATU Timer E API used at the application layer by this example project.

## API Usage

The table below lists the ATU APIs used at the application layer by this example project.

| API Name                      | Usage Description                                                  |
| ----------------------------- | ------------------------------------------------------------------ |
| R_ATU_Open                    | Initializes the ATU common module.                                 |
| R_ATU_TIMERF_Open             | Initializes ATU Timer F for edge counting in a given time period.  |
| R_ATU_TIMERE_Open             | Initializes ATU Timer E for PWM signal generation.                 |
| R_ATU_TIMERF_CompareMatchSet  | Configures the compare match value for the Timer F measurement. |
| R_ATU_TIMERF_Reset            | Resets the Timer F edge counter before starting a measurement.     |
| R_ATU_TIMERF_Start            | Starts Timer F edge counting operation.                            |
| R_ATU_TIMERE_Start            | Starts PWM signal generation on Timer E.                           |
| R_ATU_TIMERF_Read             | Reads the captured edge counting result from Timer F.              |
| R_ATU_TIMERF_Stop             | Stops Timer F edge counting operation.                             |
| R_ATU_TIMERE_Stop             | Stops PWM signal generation on Timer E.                            |
| R_ATU_TIMERF_Close            | Deinitializes Timer F.                                              |
| R_ATU_TIMERE_Close            | Deinitializes Timer E.                                              |
| R_ATU_Close                   | Closes the ATU common module.                                      |

### Hardware Connections

- Require a RH850 U2B10 MCU, a connection wire, a logic analyzer, and an E2 debugger to run the project.
- Ensure correct wiring for Output Compare Match pins:

|  Timer E (PWM Output)          | <----> | Timer F (Edge Counting)                |
| ------------------------   | ------ | ----------------------------- |
| P00_4 - CN13_D24 - TOE00    | <----> | P11_10 - CN13_D34 - TIF1A                     |

### Operation

The Timing Diagram of Edge Counting in ATU Timer F (Hardware User’s Manual, HWUM).
![atu_timerf_ep](images/atu_timerf_example_timing_diagram.png "The Timing Diagram of Edge Counting in ATU Timer F")

### Step 01: Start Debug Session

*   Build the project and start debugging.
*   Execution begins at `hal_entry()`.

***

### Step 02: Initialize Modules

*   Initialize the ATU common module.
*   Open ATU Timer F and E.

***

### Step 03: Configure and Start PWM Output


*   Start Timer F using `R_ATU_TIMERF_Start()`.
*   Start Timer E PWM output using `R_ATU_TIMERE_Start()`.
*   PWM is generated with:
    *   Period = 100 counts
    *   Duty cycle = 5%

* Note:
    * Timer E generates a PWM signal with a period of 2.5 µs.
    * Timer F measures the number of input pulses within a 25 µs observation window.
    * Approximately 10 pulses are expected during the measurement period.
    * The captured value may not be exactly 10 because Timer E and Timer F do not start at precisely the same time.
    * Since the verification is performed using the first compare match interrupt, a ±1 pulse variation is acceptable.

***

### Step 04: Verify Edge Counting Result

* Allow Timer E and Timer F to run until the Timer F compare match interrupt occurs.
* Verify that the compare match interrupt has been generated.
* Read the captured edge count value from Timer F.
* Verify that the measured pulse count is within the expected range (9 to 11 pulses).

![atu_timerf_ep](images/atu_timerf_verification.png "Verify Edge Counting Result of Operation Edge Counting in a Given Time")

***

### Step 05: Stop and Close Modules

*   Stop Timer F and E.
*   Close ATU Timer F, E, and ATU Common module.

![atu_timerf_ep](images/atu_timerf_close.png "Stop and close modules")
