# Introduction

This example code describes the sample program for module ATU Timer C HAL Driver.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources

To build and run the module ATU Timer C example project, the following resources are needed.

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
| r_atu_timerc   | One-shot function using Timer C             | Timers             |
| r_ioport       | GPIO configuration for input capture signal | System             |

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
| ATU Timer C | General > Subblock        | 0                   | 2                |
| ATU Timer C | General > Channel         | 0                   | 2                |
| ATU Timer C | General > Function        | Input Capture       | One-Shot         |

#### Output Configuration

| Module      | Parameter                                   | Default Value       | Used Value               |
| ----------- | ------------------------------------------- | ------------------- | ------------------------ |
| ATU Timer C | Output > GRC Value                          | 0xffffffff          | 0x0BEBC200               |
| ATU Timer C | Output > OCRC Value                         | 0xffffffff          | 0x07270E00               |
| ATU Timer C | Output > Output Level                       | OCRC Compare        | One-Shot Active High     |
| ATU Timer C | Interrupts > OCRC Interrupt status         | Disabled            | Enabled                  |
| ATU Timer C | Interrupts > GCRC Interrupt status         | Disabled            | Enabled                  |
| ATU Timer C | Interrupts > Priority                       | 15                  | 15                       |
| ATU Timer C | Interrupts > Callback                       | NULL                | NULL                     |

## API Usage

The table below lists the ATU Timer C API used at the application layer by this example project.

| API Name                     | Usage Description                                                                     |
| ---------------------------  | --------------------------------------------                                          |
| R_ATU_Open                   | Initialize ATU common module.                                                         |
| R_ATU_TIMERC_Open            | Initializes ATU Timer C in one‑shot pulse mode.                                       |
| R_ATU_TIMERC_CallbackSet     | Registers a callback function to receive compare match interrupts (OCRC and GRC).     |
| R_ATU_TIMERC_Start           | Starts Timer C and generates the one‑shot pulse output.                               |
| R_ATU_TIMERC_Stop            | Stops Timer C operation after pulse completion.                                       |
| R_ATU_TIMERC_Close           | Deinitializes Timer C and releases the hardware resources.                            |
| R_ATU_Close                  | Close ATU common module.                                                              |

#### IOPORT APIs

| API Name         | Usage                                      |
| ---------------- | ------------------------------------------ |
|  R_IOPORT_Open   | Initializes GPIO pins used by the example. |
|  R_IOPORT_Close  | Deinitializes configured GPIO pins.        |

### Hardware Connections

- Require a RH850 U2B10 MCU, a connection wire, a logic analyzer, and an E2 debugger to run the project.
- Ensure correct wiring for One-Shot pins:

| Pin 1 (One‑Shot Output – TIOC22)| <----> | Pin 2 (Logic Analyzer)        |
| -----------------------------   | ------ | ----------------------------- |
| P20_2 - CN14_J27                 | <----> | Channel 0                     |

#### Description

- **ATU Timer C** controls the **TIOCxy** output in **one‑shot pulse mode**.
- After a write to the **GRCxy** register:
    -   **OCRCxy match**: TIOCxy is set to the **active level** .
    -   **GRCxy match**: TIOCxy is reset to the **inactive level** .

### Operation

ATU Timer C generates a **one-shot pulse output** using two compare registers (**OCRCxy** and **GRCxy**).
After `R_ATU_TIMERC_Start()` is called, the counter starts and the **TIOC22** output is controlled by hardware compare match events.

**One-shot pulse behavior:**

- **OCRC compare match**:
  - **OCRC = 0x07270E00** → **3 seconds (40 MHz)**
  - Output transitions to **ACTIVE HIGH**.
- **GRC compare match**:
  - **GRC = 0x0BEBC200** → **5 seconds (40 MHz)**
  - Output returns to **INACTIVE LOW** and the one-shot completes.
- **Pulse width**:
  - **GRC − OCRC = 2 seconds**.

The Timing Diagram of One-Shot in ATU Timer C
![atu_timerc_ep](images/atu_timerc_example_timing_diagram.png "The Timing Diagram of One-Shot in ATU Timer C")

### Step 01: Start Debug Session

*   Build the project and start a debug session in e² studio.
*   Execution begins at the application entry function.

***

### Step 02: Initialize IOPORT

*   The IOPORT module is opened using `R_IOPORT_Open()`.
*   The **Timer C output pin (TIOC22)** is configured as a peripheral output.

***

### Step 03: Initialize ATU Common Module

*   The ATU common module is initialized using `R_ATU_Open()`.
*   Clock supply and configuration for ATU Timer C are enabled.

***

### Step 04: Open ATU Timer C (One‑Shot Mode)

*   ATU Timer C is opened using `R_ATU_TIMERC_Open()`.
*   Timer C is configured in **one‑shot pulse function mode** with:
    *   OCRC value defining the pulse start timing.
    *   GRC value defining the pulse end timing.
*   A callback function is registered using `R_ATU_TIMERC_CallbackSet()`.

***

### Step 05: Start One‑Shot Pulse Output

*   Timer C counting is started using `R_ATU_TIMERC_Start()`.
*   One‑shot pulse behavior:
    *   **OCRC compare match (3 seconds)** → output goes **HIGH**
    *   **GRC compare match (5 seconds)** → output returns to **LOW**
    *   **Pulse width = GRC − OCRC = 2 seconds**

***

### Step 06: Handle OCRC Compare Match Interrupt

*   When the counter reaches the OCRC value:
    *   A compare match interrupt occurs.
    *   The callback function is invoked.
    *   The output pin transitions to ACTIVE HIGH.
*   The application waits until this interrupt is confirmed.

***

### Step 07: Handle GRC Compare Match Interrupt

*   When the counter reaches the GRC value:
    *   A second compare match interrupt occurs.
    *   The callback function is invoked again.
    *   The output pin transitions back to LOW.
*   This marks the completion of the one‑shot pulse.

***

### Step 08: Stop and Close Timer C

*   Timer C is stopped using `R_ATU_TIMERC_Stop()`.
*   Timer C is deinitialized using `R_ATU_TIMERC_Close()`.

***

### Step 09: Deinitialize ATU Common and IOPORT

*   The ATU common module is closed using `R_ATU_Close()`.
*   The IOPORT module is closed using `R_IOPORT_Close()`.
