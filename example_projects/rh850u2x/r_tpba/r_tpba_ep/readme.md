# Introduction

This example code describes the sample program for module TPBA HAL Driver.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources

To build and run the module TPBA example project, the following resources are needed.

### Hardware

* Renesas RH850 U2B10 MCUs (R7F70254xAFABG-C).
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1.
* E2 debugger.
* Connection wires.

### Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.
* Example project: `r_tpba_ep`.

# Project Notes

## Sample Application Block Diagram
None

## FSP Modules Used

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name | Usage | Searchable Keyword |
| -------------- | ------------------------------------------- | ------------------ |
| r_tpba | Timer Pattern Base PWM output control | Timers |
| r_ostm | 1 ms interval timer | Timers |
| r_ioport | GPIO configuration for TPBA output signal | System |

## Module Configuration Notes

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2B10 MCUs hardware user manual and the actual situation when running the sample application.

### OSTM Configuration (r_ostm)

#### General Configuration

| Module | Parameter | Default Value | Used Value |
| ---------- | -------------------------- | ------------------- | ---------- |
| OSTM | General > Channel | 0 | 0 |
| OSTM | General > Mode | Periodic | Periodic |
| OSTM | General > Period | 1000 | 1000 |
| OSTM | General > Period Unit | Microseconds | Microseconds |
| OSTM | Interrupts > Callback | NULL | ostm_callback_1 |

### TPBA Configuration (r_tpba)

#### General Configuration

| Module | Parameter | Default Value | Used Value |
| ----------- | ------------------------- | ------------------- | ---------------- |
| TPBA | General > Unit | TPBA0 | TPBA1 |
| TPBA | General > Clock Prescaler | PCLK / 1 | PCLK / 8 |
| TPBA | General > Period Counts | 1000 | 10000 |

#### Output Configuration

| Module | Parameter | Default Value | Used Value |
| ----------- | ------------------------------------------- | ------------------- | ------------------------ |
| TPBA | Duty Pattern > Duty Pattern Mode | 16-bit, up to 64 patterns | 16-bit, up to 64 patterns |
| TPBA | Duty Pattern > Pattern Count | 4 | 4 |
| TPBA | Duty Pattern > Pattern 000 Duty Counts | 0 | 1000 |
| TPBA | Duty Pattern > Pattern 001 Duty Counts | 0 | 2500 |
| TPBA | Duty Pattern > Pattern 002 Duty Counts | 0 | 5000 |
| TPBA | Duty Pattern > Pattern 003 Duty Counts | 0 | 7500 |
| TPBA | Output > Active Output Level | Active High (inactive Low) | Active High (inactive Low) |
| TPBA | Output > Enable Timer-Controlled Output | Enabled | Enabled |
| TPBA | Extra Features > Period/Polarity Reload Timing | End of Complete Pattern Sequence (IPAT) | End of Current PWM Period (IPRD) |
| TPBA | Interrupts > Period Match Priority Level | Disabled | 15 |
| TPBA | Interrupts > Duty Match Priority Level | Disabled | 15 |
| TPBA | Interrupts > Pattern Match Priority Level | Disabled | 15 |
| TPBA | Interrupts > Callback | NULL | tpba_callback |

## API Usage

The table below lists the TPBA API used at the application layer by this example project.

| API Name | Usage Description |
| --------------------------- | -------------------------------------------- |
| R_TPBA_Open | Initialize TPBA module. |
| R_TPBA_Start | Start TPBA counting and PWM output operation. |
| R_TPBA_OutputControlSet | Select timer control or software control. |
| R_TPBA_OutputLevelSet | Set the output level in software control mode. |
| R_TPBA_ActiveLevelSet | Set the active output level. |
| R_TPBA_Stop | Stop TPBA operation. |
| R_TPBA_Close | Close TPBA module. |
| R_OSTM_Open | Initialize OSTM module. |
| R_OSTM_Start | Start OSTM counting operation. |
| R_OSTM_Stop | Stop OSTM operation. |
| R_OSTM_Close | Close OSTM module. |

#### IOPORT APIs

| API Name | Usage |
| ---------------- | ------------------------------------------ |
| R_IOPORT_Open | Initializes GPIO pins used by the example. |
| R_IOPORT_Close | Deinitializes configured GPIO pins. |

### Hardware Connections

- Require a RH850 U2B10 MCU, a connection wire, a logic analyzer, and an E2 debugger to run the project.
- Ensure correct wiring for TPBA output pins:

| Pin 1 (TPBA Output - TPBA1O) | <----> | Pin 2 (Logic Analyzer) |
| ----------------------------- | ------ | ----------------------------- |
| P00_3 - CN13_D25 | <----> | Channel 0 |

#### Description

- **TPBA** controls the **TPBA1O** output in **PWM mode**.
- After `R_TPBA_Start()` is called:
    - **Period match**: the next duty pattern is selected.
    - **Pattern match**: the duty pattern sequence is completed.

### Operation

TPBA generates a **PWM output** using the period count and duty pattern counts.
After `R_TPBA_Start()` is called, the counter starts and the **TPBA1O** output is controlled by hardware compare match events.

**PWM output behavior:**

- **Pattern 000**:
  - **1000 counts** -> **10% duty**
  - Output is active for **100 us**.
- **Pattern 001**:
  - **2500 counts** -> **25% duty**
  - Output is active for **250 us**.
- **Pattern 002**:
  - **5000 counts** -> **50% duty**
  - Output is active for **500 us**.
- **Pattern 003**:
  - **7500 counts** -> **75% duty**
  - Output is active for **750 us**.

The Timing Diagram of PWM Output in TPBA
![tpba_ep](images/tpba_timing_diagram.png "The Timing Diagram of PWM Output in TPBA")

### Step 01: Start Debug Session

* Build the project and start a debug session in e2 studio.
* Execution begins at the application entry function.

***

### Step 02: Initialize IOPORT

* The IOPORT module is opened using `R_IOPORT_Open()`.
* The **TPBA output pin (TPBA1O)** is configured as a peripheral output.

***

### Step 03: Initialize OSTM Module

* The OSTM module is initialized using `R_OSTM_Open()`.
* The OSTM module is configured as a 1 ms interval timer.

***

### Step 04: Open TPBA (PWM Mode)

* TPBA is opened using `R_TPBA_Open()`.
* TPBA is configured in **PWM mode** with:
    * Period count defining the PWM period.
    * Duty pattern counts defining the active output time.
* A callback function is configured to receive period, duty, and pattern match interrupts.

***

### Step 05: Start TPBA PWM Output

* TPBA counting is started using `R_TPBA_Start()`.
* Observe the six output-control phases below. Each phase lasts 1000 ms.

#### Phase 1: Initial Timer Control

* Expected state: TOE0 = 1, TOL0 = 0, TE0 = 1.
* Active-high PWM; slot period 1000 us; HIGH widths 100, 250, 500, 750 us; sequence repeats every 4 ms.

![tpba_ep](images/tpba_phase1_timing_diagram.png "The Phase 1 Timing Diagram of PWM Output in TPBA")

***

### Step 06: Control TPBA Output by Software

#### Phase 2: Software Control, Output LOW

* The output control is changed using `R_TPBA_OutputControlSet(TPBA_OUTPUT_CONTROL_SOFTWARE)`.
* The output level is set using `R_TPBA_OutputLevelSet(TPBA_OUTPUT_LEVEL_LOW)`.
* Expected state: TOE0 = 0, TO0 = 0, TE0 = 1.
* The pin remains continuously LOW; the TPBA counter continues internally.

#### Phase 3: Software Control, Output HIGH

* The output level is set using `R_TPBA_OutputLevelSet(TPBA_OUTPUT_LEVEL_HIGH)`.
* Expected state: TOE0 = 0, TO0 = 1, TE0 = 1.
* The pin remains continuously HIGH; the TPBA counter continues internally.

***

### Step 07: Return to Timer Control and Change Active Level

#### Phase 4: Return to Timer Control

* The output control is changed using `R_TPBA_OutputControlSet(TPBA_OUTPUT_CONTROL_TIMER)`.
* Expected state: TOE0 = 1, TOL0 = 0, TE0 = 1.
* Active-high PWM is restored; slot period 1000 us; HIGH widths 100, 250, 500, 750 us; sequence repeats every 4 ms.

#### Phase 5: Change Active Level to LOW

* The active output level is changed using `R_TPBA_ActiveLevelSet(TPBA_ACTIVE_LEVEL_LOW)`.
* The application waits until the reload status flag RSF0 is cleared.
* Expected state after reload: TOE0 = 1, TOL0 = 1, RSF0 = 0, TE0 = 1.
* Active-low PWM; LOW widths 100, 250, 500, 750 us; HIGH widths 900, 750, 500, 250 us.
![tpba_ep](images/tpba_phase5_timing_diagram.png "The Phase 5 Timing Diagram of PWM Output in TPBA")
#### Phase 6: Restore Active Level to HIGH

* The active output level is changed using `R_TPBA_ActiveLevelSet(TPBA_ACTIVE_LEVEL_HIGH)`.
* The application waits until the reload status flag RSF0 is cleared.
* Expected state after reload: TOE0 = 1, TOL0 = 0, RSF0 = 0, TE0 = 1.
* Active-high PWM is restored; HIGH widths 100, 250, 500, 750 us.

***

### Step 08: Stop and Close TPBA

* TPBA is stopped using `R_TPBA_Stop()`.
* TPBA is deinitialized using `R_TPBA_Close()`.

***

### Step 09: Deinitialize OSTM and IOPORT

* The OSTM module is closed using `R_OSTM_Close()`.
* The IOPORT module is closed using `R_IOPORT_Close()`.
