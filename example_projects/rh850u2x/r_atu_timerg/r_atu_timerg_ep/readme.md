# Introduction

This example code describes the sample program for module ATU Timer G HAL Driver.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources

To build and run the module ATU Timer G example project, the following resources are needed.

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

| Module Name    | Usage                                                       | Searchable Keyword |
| -------------- | ---------------------------------------------------------   | ------------------ |
| r_atu          | ATU common control and clock configuration                  | Timers             |
| r_atu_timerg   | Compare match and reload operation using Timer G            | Timers             |

## Module Configuration Notes

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2B10 MCUs hardware user manual and the actual situation when running the sample application.

### ATU Common Configuration (r_atu)

#### General Configuration

| Module     | Parameter                  | Default Value       | Used Value |
| ---------- | -------------------------- | ------------------- | ---------- |
| ATU Common | General > Prescaler enable | Disabled            | Enabled    |
| ATU Common | General > Timer G enable   | Disabled            | Enabled    |

### ATU Timer G (Min Guard) Configuration

| Module      | Parameter                               | Default Value       | Used Value    |
| ----------- | --------------------------------------- | ------------------- | ------------- |
| ATU Timer G | General > Subblock                      | 0                   | 0             |
| ATU Timer G | General > Function                      | Normal Count        | Normal Count  |
| ATU Timer G | General > Operation clock               | Clock Bus 0         | Clock Bus 0   |
| ATU Timer G | General > OCRG Value                    | 0xFFFFFFFF          | 0x17D78400    |
| ATU Timer G | General > Reload Value                  | 0xFFFFFFFF          | 0x0BEBC200    |
| ATU Timer G | General > Reload Status                 | Disabled            | Enabled       |
| ATU Timer G | Interrupts > Compare Match Interrupt    | Disabled            | Enabled       |
| ATU Timer G | Interrupts > Priority                   | 15                  | 15            |
| ATU Timer G | Interrupts > Callback                   | NULL                | NULL          |

## API Usage

The table below lists the ATU Timer G API used at the application layer by this example project.

| API Name                   | Usage Description                                           |
| ---------------------------| --------------------------------------------------------    |
| R_ATU_Open                 | Initialize ATU common module                                |
| R_ATU_TIMERG_Open          | Initializes ATU Timer G in compare match mode.              |
| R_ATU_TIMERG_CallbackSet   | Registers a callback function for compare match interrupts. |
| R_ATU_TIMERG_Start         | Starts Timer G counting operation.                          |
| R_ATU_TIMERG_StatusGet     | Gets current Timer G state and counter value.               |
| R_ATU_TIMERG_InfoGet       | Retrieves Timer G configuration information.                |
| R_ATU_TIMERG_PeriodSet     | Updates OCRG value (compare match period) at runtime.       |
| R_ATU_TIMERG_Stop          | Stops Timer G operation.                                    |
| R_ATU_TIMERG_Close         | Deinitializes Timer G.                                      |
| R_ATU_Close                | Close ATU common module                                     |

### Hardware Connections

- Require a RH850 U2B10 MCU, a connection wire, a logic analyzer, and an E2 debugger to run the project.

### Operation

The Timing Diagram of Output Compare Match in ATU Timer G

![atu_timerg_ep](images/atu_timerg_example_timing_diagram.png "The Timing Diagram of Output Compare Match in ATU Timer G")

### Step 01: Start Debug Session

*   Build the project and start debugging.
*   Execution enters `atu_compare_match_common_example()`.

***

### Step 02: Initialize ATU Common

*   The ATU common module is initialized using `R_ATU_Open()`.
*   Clock supply and configuration for Timer G are enabled.

***

### Step 03: Open ATU Timer G

*   Timer G is opened using `R_ATU_TIMERG_Open()`.
*   The timer is configured in **normal count mode** with:
    *   Initial OCRG = 400,000,000 counts (10 seconds @ 40 MHz)
    *   Reload value = 200,000,000 counts (5 seconds @ 40 MHz)
    *   Reload enabled

***

### Step 04: Start Timer G

*   Timer G counting operation is started.
*   The application waits for the first compare match interrupt.

![atu_timerg_ep](images/atu_timerg_example_result_project_1.png "Start Timer G")

***

### Step 05: Verify Reload Operation

*   After the first compare match interrupt:
    *   OCRG is automatically reloaded with **200,000,000 counts**.
*   The second compare match interrupt confirms the reload behavior.
*   Register values are checked to verify correct reload timing.

![atu_timerg_ep](images/atu_timerg_example_result_project_2.png "Verify Reload Operation")

***

### Step 06: Update Compare Period at Runtime

*   `R_ATU_TIMERG_PeriodSet()` is called to restore OCRG to **400,000,000 counts**.
*   The next compare match interrupt confirms the updated period.

![atu_timerg_ep](images/atu_timerg_example_result_project_3.png "Update Compare Period at Runtime")

***

### Step 07: Stop and Close Modules

*   Timer G is stopped using `R_ATU_TIMERG_Stop()`.
*   Timer G and ATU common modules are closed.

![atu_timerg_ep](images/atu_timerg_example_result_project_4.png "Stop and Close Modules")
