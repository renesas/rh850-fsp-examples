# Introduction

This example code describes the sample program for module ATU Timer E HAL Driver.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources

To build and run the module ATU Timer E example project, the following resources are needed.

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

### ATU Timer E (Min Guard) Configuration

| Module      | Parameter                               | Default Value  | Used Value             |
| ----------- | --------------------------------------- | -------------- | ---------------------- |
| ATU Timer E | General > Subblock                      | 0              | 0                      |
| ATU Timer E | General > Channel                       | 0              | 0                      |
| ATU Timer E | General > Reload function               | Disabled       | Enabled                |
| ATU Timer E | General > Period                        | 0x1000         | 400000                   |
| ATU Timer E | Output > Duty Cycle Percent             | 50             | 50                     |
| ATU Timer E | Output > Output inversion               | Normal         | Normal                 |
| ATU Timer E | Interrupts > Duty match interrupt       | Disabled       | Enabled                |
| ATU Timer E | Interrupts > Cycle match interrupt      | Disabled       | Enabled                |
| ATU Timer E | Interrupts > Priority                   | 15             | 15                     |
| ATU Timer E | Interrupts > Callback                   | NULL           | atu_timere_callback0   |

## API Usage

The table below lists the ATU Timer E API used at the application layer by this example project.

| API Name                   | Usage Description                                     |
| ---------------------------| --------------------------------------------          |
| R_ATU_Open                 | Initialize ATU common module.                         |
| R_ATU_TIMERE_Open          | Initializes ATU Timer E for PWM operation.            |
| R_ATU_TIMERE_CallbackSet   | Registers a callback function for Timer E interrupts. |
| R_ATU_TIMERE_Start         | Starts PWM output.                                    |
| R_ATU_TIMERE_Stop          | Stops PWM output.                                     |
| R_ATU_TIMERE_Reset         | Resets the Timer E counter value.                     |
| R_ATU_TIMERE_Clear         | Clears duty match and cycle match status flags.       |
| R_ATU_TIMERE_StatusGet     | Gets current Timer E state and counter value.         |
| R_ATU_TIMERE_InfoGet       | Retrieves Timer E configuration information.          |
| R_ATU_TIMERE_PeriodSet     | Updates PWM period at runtime.                        |
| R_ATU_TIMERE_DutyCycleSet  | Updates PWM duty cycle at runtime.                    |
| R_ATU_TIMERE_Close         | Deinitializes Timer E.                                |
| R_ATU_Close                | Close ATU common module.                              |

#### IOPORT APIs

| API Name         | Usage                                      |
| ---------------- | ------------------------------------------ |
|  R_IOPORT_Open   | Initializes GPIO pins used by the example. |
|  R_IOPORT_Close  | Deinitializes configured GPIO pins.        |

#### OSTM APIs

| API Name       | Usage                                        |
| -------------- | -------------------------------------------- |
|  R_OSTM_Open   | Initializes the OSTM timer in periodic mode. |
|  R_OSTM_Start  | Starts the OSTM timer.                       |
|  R_OSTM_Stop   | Stops the OSTM timer.                        |

### Hardware Connections

- Require a RH850 U2B10 MCU, a connection wire, a logic analyzer, and an E2 debugger to run the project.
- Ensure correct wiring for Output Compare Match pins:

|  Min Guard Output          | <----> | Logic Analyzer                |
| ------------------------   | ------ | ----------------------------- |
| P00_4 - CN13_D24 - TOE00    | <----> | Channel 0                     |

### Operation

The Timing Diagram of Output Compare Match in ATU Timer E (Hardware User’s Manual, HWUM).
![atu_timere_ep](images/atu_timere_example_timing_diagram.png "The Timing Diagram of Output Compare Match in ATU Timer E")

### Step 01: Start Debug Session

*   Build the project and start debugging.
*   Execution begins at `hal_entry()`.

***

### Step 02: Initialize Modules

*   Open IOPORT to configure Timer E output pin.
*   Initialize the ATU common module.
*   Open ATU Timer E channel.

***

### Step 03: Configure and Start PWM Output

*   Register callback function.
*   Start Timer E PWM output using `R_ATU_TIMERE_Start()`.
*   PWM is generated with:
    *   Period = 400000 counts
    *   Duty cycle = 50%

![atu_timere_ep](images/atu_timere_example_result_project_1.png "Start PWM Output")

![atu_timere_ep](images/atu_timere_example_result_project_2.png "Start PWM Output")

***

### Step 04: Verify Status and Interrupt Flags

*   Allow timer to run until **duty match** and **cycle match** flags are set.
*   Stop the timer and verify:
    *   Duty match flag is set
    *   Cycle match flag is set
*   Clear Timer E status flags.

***

### Step 05: Reset While Running

*   Restart Timer E PWM.
*   Reset counter during active counting using `R_ATU_TIMERE_Reset()`.
*   Confirm timer continues running and counter restarts correctly.

***

### Step 06: Update PWM Duty Cycle

*   Change duty cycle to **25%** using `R_ATU_TIMERE_DutyCycleSet()`.

***

### Step 07: Update PWM Period and Duty Cycle

*   Update PWM period to **2000 counts**.
*   Update duty cycle to **50% (1000 counts)**.
*   Observe new PWM waveform.

![atu_timere_ep](images/atu_timere_example_result_project_3.png "Update PWM Period and Duty Cycle")

***

### Step 08: Stop and Close Modules

*   Stop Timer E PWM.
*   Close ATU Timer E and ATU Common module.
*   Close IOPORT.
