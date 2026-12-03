# Introduction

This example code describes the sample program for module ATU Timer A HAL Driver.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources

To build and run the module ATU Timer A example project, the following resources are needed.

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

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

| Module Name    | Usage                                       | Searchable Keyword |
| -------------- | ------------------------------------------- | ------------------ |
| r_atu          | ATU common control and clock configuration  | Timers             |
| r_atu_timera   | Input Capture function using Timer A        | Timers             |
| r_ioport       | GPIO configuration for input capture signal | System             |

## Module Configuration Notes

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2B10 MCUs hardware user manual and the actual situation when running the sample application.

### ATU Common Configuration (r_atu)

#### General Configuration

| Module     | Parameter                  | Default Value       | Used Value |
| ---------- | -------------------------- | ------------------- | ---------- |
| ATU Common | General > Prescaler enable | Disabled            | Enabled    |
| ATU Common | General > Timer A enable   | Disabled            | Enabled    |

### ATU Timer A Configuration (r_atu_timera)

#### General Configuration

| Module      | Parameter                 | Default Value       | Used Value       |
| ----------- | ------------------------- | ------------------- | ---------------- |
| ATU Timer A | General > Subblock        | 0                   | 0                |
| ATU Timer A | General > Channel         | 0                   | 0                |

#### Input Capture Configuration

| Module      | Parameter                                   | Default Value       | Used Value               |
| ----------- | ------------------------------------------- | ------------------- | ------------------------ |
| ATU Timer A | Input > Trigger edge                        | Unused              | Detection of rising edge |
| ATU Timer A | Interrupts > Input capture interrupt enable | Disabled            | Enabled                  |
| ATU Timer A | Interrupts > Priority                       | 15                  | 15                       |
| ATU Timer A | Interrupts > Callback                       | NULL                | atu_timera_callback0     |

## API Usage

The table below lists the ATU Timer A API used at the application layer by this example project.

| API Name                    | Usage Description                            |
| --------------------------- | -------------------------------------------- |
| R_ATU_Open                  | Initialize ATU common module                 |
| R_ATU_TIMERA_Open           | Initialize Timer A Input Capture channel     |
| R_ATU_TIMERA_CallbackSet    | Register callback function                   |
| R_ATU_TIMERA_Start          | Start Timer A counting and capture operation |
| R_ATU_TIMERA_StatusGet      | Get current timer state                      |
| R_ATU_TIMERA_InfoGet        | Get timer information                        |
| R_ATU_TIMERA_PinLevelGet    | Read current input pin level                 |
| R_ATU_TIMERA_Stop           | Stop Timer A operation                       |
| R_ATU_TIMERA_Close          | Close Timer A channel                        |
| R_ATU_Close                 | Close ATU common module                      |

#### IOPORT APIs

| API Name         | Usage                                      |
| ---------------- | ------------------------------------------ |
|  R_IOPORT_Open   | Initializes GPIO pins used by the example. |
|  R_IOPORT_Close  | Deinitializes configured GPIO pins.        |

### Hardware Connections

- Require a RH850 U2B10 MCU, a connection wire, and an E2 debugger to run the project.
- Ensure correct wiring for Input Capture pins:

| Pin 1 (GPIO Output)           | <----> | Pin 2 (Input Capture - TIA00) |
| ----------------------------- | ------ | ----------------------------- |
| P10_6 - CN15_B36               | <----> | P00_0 - CN15_D30               |

The GPIO output pin is toggled by software to generate a rising edge for input capture testing.

### Operation

The Timing Diagram of Input Capture in ATU Timer A (Hardware User’s Manual, HWUM).
![atu_timera_ep](images/atu_timera_example_timing_diagram.png "The Timing Diagram of Input Capture in ATU Timer A")


### Step 01: Debug Project

Build and start the project in debug mode using e2 studio.

***

### Step 02: Initialize Modules

*   Initialize IOPORT to configure GPIO pins
*   Open ATU common module
*   Open ATU Timer A in Input Capture mode

***

### Step 03: Set Callback Function

Register a callback function using `R_ATU_TIMERA_CallbackSet()` to handle the input capture interrupt.

***

### Step 04: Confirm Timer State and Configuration

*   Confirm timer is stopped before start
*   Retrieve timer information (count direction, clock frequency)

***

### Step 05: Verify Input Pin Level

Use `R_ATU_TIMERA_PinLevelGet()` to confirm the input capture pin level:

*   Set GPIO output LOW → confirm input is LOW
*   Set GPIO output HIGH → confirm input is HIGH

***

### Step 06: Start Input Capture

Start Timer A using `R_ATU_TIMERA_Start()`.

Confirm that the timer state changes to **COUNTING**.

***

### Step 07: Generate Capture Event

*   Toggle the GPIO output pin to generate a rising edge
*   This rising edge triggers the input capture event
*   ICRA0 capture the value in free-running counter A

![atu_timera_ep](images/atu_timera_example_result_project_1.png "Set callback function")

***

### Step 08: Stop Timer

*   Stop the timer using `R_ATU_TIMERA_Stop()`

***

### Step 09: Deinitialize Modules

*   Close Timer A channel
*   Close ATU common module
*   Close IOPORT module
