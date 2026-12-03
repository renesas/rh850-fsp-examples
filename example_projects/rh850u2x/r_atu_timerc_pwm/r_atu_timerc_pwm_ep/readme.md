# Introduction

This example code describes the sample program for module ATU Timer C PWM HAL Driver.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources

To build and run the module ATU Timer C PWM example project, the following resources are needed.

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

| Module Name        | Usage                                       | Searchable Keyword |
| --------------     | ------------------------------------------- | ------------------ |
| r_atu              | ATU common control and clock configuration  | Timers             |
| r_atu_timerc_pwm   | PWM generation function using Timer C       | Timers             |
| r_ioport           | GPIO configuration for PWM output pins      | System             |

## Module Configuration Notes

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2B10 MCUs hardware user manual and the actual situation when running the sample application.

### ATU Common Configuration (r_atu)

#### General Configuration

| Module     | Parameter                  | Default Value       | Used Value |
| ---------- | -------------------------- | ------------------- | ---------- |
| ATU Common | General > Prescaler enable | Disabled            | Enabled    |
| ATU Common | General > Timer C enable   | Disabled            | Enabled    |

### ATU Timer C PWM Configuration (r_atu_timerc_pwm)

#### Master Channel Configuration

| Module          | Parameter                 | Default Value       | Used Value       |
| -----------     | ------------------------- | ------------------- | ---------------- |
| ATU Timer C PWM | General > Subblock        | 0                   | 0                |
| ATU Timer C PWM | General > Channel         | 0                   | 0                |
| ATU Timer C PWM | General > PWM Status      | Disabled            | Enabled          |
| ATU Timer C PWM | Output > GRC Value        | 0xFFFFFFFF          | 0x15752A00       |
| ATU Timer C PWM | Output > Output Level     | Negative            | Negative         |
| ATU Timer C PWM | Interrupts > GRC Interrupt Status | Disabled    | Enabled          |
| ATU Timer C PWM | Interrupts > Priority             | 15          | 15               |
| ATU Timer C PWM | Interrupts > Callback             | NULL        | NULL             |

#### Slave Channel Configuration

| Channel | GRC Value  | Output Logic |
| ------- | ---------- | ------------ |
| 1       | 0x07270E00 | Positive     |
| 2       | 0x0BEBC200 | Positive     |
| 3       | 0x10AD9300 | Positive     |

## API Usage

The table below lists the ATU Timer C PWM API used at the application layer by this example project.

| API Name                        | Usage Description                             |
| ---------------------------     | --------------------------------------------  |
| R_ATU_Open                      | Initialize ATU common module.                 |
| R_ATU_TIMERC_PWM_Open           | Initializes ATU Timer C in PWM mode.          |
| R_ATU_TIMERC_PWM_CallbackSet    | Registers callback for PWM period interrupts. |
| R_ATU_TIMERC_PWM_Start          | Starts PWM waveform generation.               |
| R_ATU_TIMERC_PWM_Stop           | Stops PWM operation.                          |
| R_ATU_TIMERC_PWM_Reset          | Resets the PWM counter value.                 |
| R_ATU_TIMERC_PWM_StatusGet      | Gets current PWM state and counter value.     |
| R_ATU_TIMERC_PWM_InfoGet        | Retrieves PWM configuration information.      |
| R_ATU_TIMERC_PWM_PeriodSet      | Updates PWM period value.                     |
| R_ATU_TIMERC_PWM_DutyCycleSet   | Updates duty cycle for each slave channel.    |
| R_ATU_TIMERC_PWM_Close          | Deinitializes PWM module.                     |
| R_ATU_Close                     | Close ATU common module.                      |

#### IOPORT APIs

| API Name         | Usage                                      |
| ---------------- | ------------------------------------------ |
|  R_IOPORT_Open   | Initializes GPIO pins used by the example. |
|  R_IOPORT_Close  | Deinitializes configured GPIO pins.        |

### Hardware Connections

- Require a RH850 U2B10 MCU, a connection wire, a logic analyzer, and an E2 debugger to run the project.
- Ensure correct wiring for Output Compare Match pins:

| PWM Channel  |  PWM Output                | <----> | Logic Analyzer                |
| ------------ | ------------------------   | ------ | ----------------------------- |
| Master (CH0) | P00_4 - CN13_D24 - TIOC00   | <----> | Channel 0                     |
| Slave (CH1)  | P00_5 - CN13_D23 - TIOC01   | <----> | Channel 1                     |
| Slave (CH2)  | P00_7 - CN13_D29 - TIOC02   | <----> | Channel 2                     |
| Slave (CH3)  | P00_6 - CN13_C29 - TIOC03   | <----> | Channel 3                     |

The PWM signals can be directly observed using a logic analyzer or oscilloscope.

### Operation

ATU Timer C operates in **PWM mode** when **PWMx0** in **TCRCx** is set.
In PWM mode:
- **GRCx0** is used as the **cycle (period) setting register**
- **GRCx1 to GRCx3** are used as **duty cycle setting registers**
- PWM signals are output on **TIOCx1 to TIOCx3**

- **GRCx0**: cycle (period) setting register
- **GRCx1–GRCx3**: duty cycle setting registers
- PWM outputs are generated on **TIOCx1–TIOCx3**

**Clock**: 40 MHz (1 count = 25 ns)

**Observed timing:**
- **Cycle (GRCx0)**: `0x15752A00` → **9 s**
- **Duty**:
  - **CH1**: `0x07270E00` → **3 s**
  - **CH2**: `0x0BEBC200` → **5 s**
  - **CH3**: `0x10AD9300` → **7 s**

**After updating period and duty cycle (Step 07):**

- **Period**: Updated to **10 seconds** using `R_ATU_TIMERC_PWM_PeriodSet()`.
- **Duty cycles**:
  - **CH1**: **5 seconds**
  - **CH2**: **3 seconds**
  - **CH3**: **1 second**

PWM outputs repeat every cycle until operation is stopped.

The Timing Diagram of ATU Timer C PWM
![atu_timerc_pwm_ep](images/atu_timerc_pwm_example_timing_diagram.png "The Timing Diagram of ATU Timer C PWM")

### Step 01: Start Debug Session

*   Build and start the project in debug mode.
*   Execution begins at `hal_entry()`.

***

### Step 02: Initialize IOPORT

*   The IOPORT module is opened.
*   Timer C PWM output pins (TIOC00–TIOC03) are configured as peripheral outputs.

***

### Step 03: Initialize ATU Common

*   The ATU common module is initialized using `R_ATU_Open()`.
*   Clock supply and configuration for Timer C are enabled.

***

### Step 04: Open ATU Timer C PWM

*   ATU Timer C PWM is initialized using `R_ATU_TIMERC_PWM_Open()`.
*   Master and slave PWM channels are configured.

***

### Step 05: Start PWM Operation

*   PWM generation starts using `R_ATU_TIMERC_PWM_Start()`.
*   PWM signals are output on all configured channels.

***

### Step 06: Reset and Restart PWM

*   PWM is stopped and reset to verify counter reset behavior.
*   PWM is restarted for normal operation.

***

### Step 07: Update PWM Period and Duty Cycle

*   PWM operation is stopped.
*   Period is updated to **10 seconds** using `R_ATU_TIMERC_PWM_PeriodSet()`.
*   Duty cycles of slave channels are updated:
    *   Channel 1: 5 seconds
    *   Channel 2: 3 seconds
    *   Channel 3: 1 second
*   PWM is restarted and new waveforms are observed.

***

### Step 08: Stop and Close Modules

*   PWM operation is stopped and closed.
*   ATU common module is deinitialized.
*   IOPORT module is closed.
