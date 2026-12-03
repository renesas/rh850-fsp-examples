# Introduction

This example code describes the sample program for module ATU HAL Driver.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources

To build and run the module ATU example project, the following resources are needed.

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
| r_atu_timerc   | Output Compare function using Timer C       | Timers             |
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
| ATU Common | General > Timer C enable   | Disabled            | Enabled    |

### ATU Timer C Configuration (r_atu_timerc)

#### General Configuration

| Module      | Parameter                 | Default Value       | Used Value       |
| ----------- | ------------------------- | ------------------- | ---------------- |
| ATU Timer C | General > Subblock        | 0                   | 0                |
| ATU Timer C | General > Channel         | 0                   | 0                |
| ATU Timer C | General > Function        | Input Capture       | Compare Match    |

#### Output Configuration

| Module      | Parameter                                   | Default Value       | Used Value               |
| ----------- | ------------------------------------------- | ------------------- | ------------------------ |
| ATU Timer C | Output > GRC Value                          | 0xffffffff          | 0x2625A00                |
| ATU Timer C | Output > OCRC Value                         | 0xffffffff          | 0xffffffff               |
| ATU Timer C | Output > Output Level                       | OCRC Compare        | OCRC Compare GRC Toggle  |
| ATU Timer C | Interrupts > OCRC Interrupt status          | Disabled            | Enabled                  |
| ATU Timer C | Interrupts > GCRC Interrupt status          | Disabled            | Enabled                  |
| ATU Timer C | Interrupts > Priority                       | 15                  | 15                       |
| ATU Timer C | Interrupts > Callback                       | NULL                | NULL                     |

### OSTM Configuration (r_ostm)

#### General Configuration

| Module      | Parameter                 | Default Value       | Used Value       |
| ----------- | ------------------------- | ------------------- | ---------------- |
| OSTM        | General > Period          | 1000                | 1000             |
| OSTM        | Interrupts > Callback     | NULL                | ostm_callback_1  |

## API Usage

The table below lists the ATU API used at the application layer by this example project.

| API Name                     | Usage Description                                                                     |
| ---------------------------  | --------------------------------------------                                          |
| R_ATU_Open                   | Initialize ATU common module.                                                         |
| R_ATU_TIMERC_Open            | Initializes ATU Timer C in compare match mode.                                        |
| R_ATU_TIMERC_CallbackSet     | Registers a callback function to handle Timer C interrupt events.                     |
| R_ATU_TIMERC_Start           | Starts Timer C counting operation.                                                    |
| R_ATU_TIMERC_ForcedCompareSet| Forces a compare match event by software without waiting for the next natural compare.|
| R_ATU_TIMERC_Stop            | Stops Timer C counting operation.                                                     |
| R_ATU_TIMERC_Close           | Deinitializes Timer C and releases the channel.                                       |
| R_ATU_Close                  | Close ATU common module.                                                              |

#### OSTM APIs

| API Name       | Usage                                        |
| -------------- | -------------------------------------------- |
|  R_OSTM_Open   | Initializes the OSTM timer in periodic mode. |
|  R_OSTM_Start  | Starts the OSTM timer.                       |
|  R_OSTM_Stop   | Stops the OSTM timer.                        |

#### IOPORT APIs

| API Name         | Usage                                      |
| ---------------- | ------------------------------------------ |
|  R_IOPORT_Open   | Initializes GPIO pins used by the example. |
|  R_IOPORT_Close  | Deinitializes configured GPIO pins.        |

### Hardware Connections

- Require a RH850 U2B10 MCU, a connection wire, a logic analyzer, and an E2 debugger to run the project.
- Ensure correct wiring for Output Compare Match pins:

| Pin 1 (Output Compare - TIOC00) | <----> | Pin 2 (Logic Analyzer)        |
| -----------------------------   | ------ | ----------------------------- |
| P00_4 - CN13_D24                 | <----> | Channel 0                     |

The output compare pin automatically toggles when a compare match event occurs.

### Operation

The Timing Diagram of Output Compare Match in ATU Timer C (Hardware User’s Manual, HWUM).
![atu_ep](images/atu_hwum_timing_diagram.png "The Timing Diagram of Output Compare Match in ATU Timer C")

**Timing behavior description:**

*   ATU Timer C operates with an input clock frequency of **40 MHz**.
*   The **GRC value is set to `0x2625A00` (40,000,000 counts)**.
*   With this configuration, the Timer C counter reaches the GRC value after **1 second**, and an **output compare match event occurs**.
*   At the compare match event, the output compare pin **toggles its output level**, and a Timer C interrupt is generated.

After the first compare match interrupt:

*   A **10‑second delay** is generated using the OSTM timer.
*   Once the delay expires, a **forced compare match** is triggered by software using
    `R_ATU_TIMERC_ForcedCompareSet()`.
*   This forced compare match immediately generates another Timer C interrupt, without waiting for the next natural counter match.

The Timing Diagram of Output Compare Match in ATU Timer C in this example.
![atu_ep](images/atu_example_timing_diagram.png "The Timing Diagram of Output Compare Match in ATU Timer C")

### Step 01: Start Debug Session

*   Build the project and start a debug session.
*   The application execution begins at `hal_entry()`.

***

### Step 02: Initialize IOPORT

*   The IOPORT module is opened using `R_IOPORT_Open()`.
*   GPIO pins required for ATU Timer C output and general operation are configured.

***

### Step 03: Initialize ATU Common Module

*   The ATU common module is initialized using `R_ATU_Open()`.
*   Clock supply and configuration for the enabled ATU submodules are applied.
*   Only required timers are enabled based on configurator settings.

***

### Step 04: Open ATU Timer C (Compare Match Mode)

*   ATU Timer C is opened using `R_ATU_TIMERC_Open()`.
*   The timer is configured for **output compare operation** using the configured GRC value.
*   A callback function is registered using `R_ATU_TIMERC_CallbackSet()` to handle compare match interrupts.

***

### Step 05: Initialize OSTM Timer

*   The OSTM timer is opened using `R_OSTM_Open()`.
*   OSTM is configured in periodic mode and is used exclusively as a **delay generator** in this example.

***

### Step 06: Start ATU Timer C

*   ATU Timer C counting operation is started using `R_ATU_TIMERC_Start()`.
*   The timer begins counting based on its configured clock source and prescaler.

***

### Step 07: Wait for First Compare Match Interrupt

*   The application waits until the first compare match interrupt occurs.
*   The interrupt is generated automatically when the Timer C counter reaches the programmed GRC value.
*   The registered callback function is executed, and an interrupt confirmation flag is set.

***

### Step 08: Generate Delay Using OSTM

*   After the first compare match, a delay is generated using OSTM.
*   The delay is implemented by:
    *   Starting the OSTM timer
    *   Counting periodic OSTM interrupts
    *   Waiting until the specified delay value is reached
*   The OSTM timer is then stopped.

***

### Step 09: Force a Compare Match by Software

*   A second compare match event is triggered using `R_ATU_TIMERC_ForcedCompareSet()`.
*   This operation forces a compare match immediately, without waiting for the next natural counter match.
*   The Timer C interrupt is generated again, and the callback function is executed.

***

### Step 10: Stop ATU Timer C

*   After the forced compare match interrupt is confirmed, ATU Timer C counting is stopped using `R_ATU_TIMERC_Stop()`.

***

### Step 11: Close ATU Timer C

*   Timer C resources are released using `R_ATU_TIMERC_Close()`.
*   The timer channel is returned to an inactive state.

***

### Step 12: Deinitialize ATU Common Module

*   The ATU common module is closed using `R_ATU_Close()`.
*   Clock supply to ATU peripherals is disabled as per configuration.

***

### Step 13: Close IOPORT

*   The IOPORT module is closed using `R_IOPORT_Close()`.
*   All configured GPIO pins return to their default state.
