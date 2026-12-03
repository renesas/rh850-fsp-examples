# Introduction

This example code describes the sample program for module ATU Timer D HAL Driver.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources

To build and run the module ATU Timer D example project, the following resources are needed.

### Hardware

* Renesas RH850 U2B10 MCUs (R7F70254xAFABG-C)
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
* E2 debugger
* Connection wires

### Software

* FSP version v1.1.0 or later
* e2studio 2026-10.1 or later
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
| r_atu_timerd   | Min Guard function using Timer D            | Timers             |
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
| ATU Common | General > Timer D enable   | Disabled            | Enabled    |

### ATU Timer D (Min Guard) Configuration

| Module      | Parameter                               | Default Value       | Used Value                        |
| ----------- | --------------------------------------- | ------------------- | --------------------------------- |
| ATU Timer D | General > Subblock                      | 0                   | 3                                 |
| ATU Timer D | General > Channel                       | 0                   | 2                                 |
| ATU Timer D | General > Operation Mode                | One‑Shot Pulse Mode | One‑Shot Pulse Mode               |
| ATU Timer D | General > Start All Counter             | All Counter Stop    | All Counter Start                 |
| ATU Timer D | General > Down Counter Clock            | CK0                 | CK0                               |
| ATU Timer D | Input > Event Trigger                   | Event 2A            | Event 2A                          |
| ATU Timer D | Input > Capture Offset                  | Enable              | Enable                            |
| ATU Timer D | Output > Output Select A / B            | Normal              | Normal                            |
| ATU Timer D | Upper Limit > Counter Upper 1 / 2       | 10                  | 49999                             |
| ATU Timer D | Compare Match > Enable A / B            | Disabled            | Enabled                           |
| ATU Timer D | Compare Match > Output Compare A        | 10                  | 1                                 |
| ATU Timer D | Compare Match > Output Compare B        | 10                  | 19999                             |
| ATU Timer D | Compare Match > A / B Interrupt         | Disabled            | Enabled                           |
| ATU Timer D | Compare Match > Output Source Select    | No Output           | Depend A/B                        |
| ATU Timer D | Compare Match > I/O Control A           | Disable             | High                              |
| ATU Timer D | Compare Match > I/O Control B           | Disable             | Low                               |
| ATU Timer D | Min Guard > Enable                      | Disable             | Enable                            |
| ATU Timer D | Min Guard > Pulse Select                | Compare Output      | Compare Output                    |
| ATU Timer D | Min Guard > Off / On / On‑to‑On Min Val | 10                  | Runtime configurable              |
| ATU Timer D | Interrupts > Priority                   | 15                  | 15                                |
| ATU Timer D | Interrupts > Callback                   | NULL                | atu_timerd_min_guard_callback     |

## API Usage

The table below lists the ATU Timer D API used at the application layer by this example project.

| API Name                   | Usage Description                           |
| ---------------------------| --------------------------------------------|
| R_ATU_Open                 | Initialize ATU common module.               |
| R_ATU_TIMERD_Open          | Initializes ATU Timer D.                    |
| R_ATU_TIMERD_Enable        | Enables operational features.               |
| R_ATU_TIMERD_Start         | Starts Timer D pulse operation.             |
| R_ATU_TIMERD_Stop          | Stops Timer D operation.                    |
| R_ATU_TIMERD_Reset         | Resets Timer D counters and state.          |
| R_ATU_TIMERD_MINGuardSet   | Sets minimum guard timing values.           |
| R_ATU_TIMERD_Disable       | Disables the Min Guard function.            |
| R_ATU_TIMERD_Close         | Deinitializes Timer D.                      |
| R_ATU_Close                | Close ATU common module.                    |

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
- Ensure correct wiring for Min Guard pins:

|  Min Guard Output            | <----> | Logic Analyzer                |
| ------------------------     | ------ | ----------------------------- |
| P22_12 - CN14_K23 - TOD32A   | <----> | Channel 0                     |

### Operation

The Timing Diagram of Min Guard in ATU Timer D (Hardware User’s Manual, HWUM).
![atu_timerd_ep](images/atu_timerd_hwum_timing_diagram.png "The Timing Diagram of Min Guard in ATU Timer D")

The Timing Diagram of Min Guard in ATU Timer D in this example.
![atu_timerd_ep](images/atu_timerd_example_timing_diagram.png "The Timing Diagram of Min Guard in ATU Timer D")

### Step 01: Start Debug Session

*   Build the project and start debugging.
*   The application execution begins at `hal_entry()`.

***

### Step 02: Initialize Modules

*   Open IOPORT to configure Timer D output pins.
*   Initialize ATU common module.
*   Open ATU Timer D and enable Min Guard functionality.

***

### Step 03: Initialize OSTM

*   Open OSTM timer to generate precise delays for waveform verification.

***

### Step 04: Start Timer D (Initial Min Guard ON Width Test)

*   Start Timer D one‑shot pulse.
*   Verify that output pulse width is extended to the **minimum ON width** when required.
*   Confirm compare match interrupts via callback counter.

***

### Step 05: Update Min Guard Values (OFF Width Test)

*   Stop and reset Timer D.
*   Update Min Guard values using `R_ATU_TIMERD_MINGuardSet()`.
*   Restart Timer D and verify **OFF width correction**.

***

### Step 06: ON‑to‑ON Width Min Guard Test

*   Update Min Guard **ON‑to‑ON** minimum value.
*   Restart Timer D and observe corrected pulse spacing.

***

### Step 07: Combined Min Guard Scenarios

*   Execute multiple test cases:
    *   ON + OFF correction
    *   OFF + ON‑to‑ON correction
*   Confirm Min Guard behavior through repeated interrupts.

***

### Step 08: Stop and Deinitialize

*   Disable Min Guard function.
*   Stop and close Timer D.
*   Close ATU common module.
