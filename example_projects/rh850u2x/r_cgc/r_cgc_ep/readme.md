# Introduction #

This document describes how to configure and run a CGC example on Renesas RH850 U2x MCUs. It covers hardware requirements, configuration, API usage, and operation sequence.

> **Note:** The targeted software for this application is only to be used as reference purposes only and Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out a thorough evaluation in a suitable environment.

## Required Resources ##

### Hardware ###

* Renesas RH850 U2B10 MCU (e.g., R7F70254xAFABG-C)
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
* E2 Debugger

### Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.
* Example project: r_cgc_ep

# Project Notes #

## FSP Modules Used

| Module Name   | Usage                                                                                  | Searchable Keyword |
|---------------|----------------------------------------------------------------------------------------|--------------------|
| r_cgc        | CGC driver for runtime clock control                                          | CGC             |

---

## Configure the CGC module

In this example, the clock configuration is set up initially as shown in the picture below.
![Initial Clock Configuration Example](./images/Clock_tab_configuration.png)

![CGC Configuration](./images/CGC_configuration.png)

---

## API Usage

The table below lists the CGC API used at the application layer by this example project.

| API Name                   | Usage                                                  |
| ---------------------------| -------------------------------------------------------|
| R_CGC_Open                 | This API is used to initialize the driver.             |
| R_CGC_ClocksCfg            | This API is used to reconfigure oscillator clocks.             |
| R_CGC_ClockStart           | This API is used to start the specified clock.                  |
| R_CGC_ClockStop            | This API is used to stop the specified clock.                  |
| R_CGC_ClockCheck           | This API is used to check the specified clock for stability.                  |
| R_CGC_SystemClockGearSet   | This API is used to configure the system clock operation.                  |
| R_CGC_SystemClockGet       | This API is used to get the current system clock source.                  |
| R_CGC_Close                | This API is used to close the driver.                  |

---

## Running the Example

1. Open e2studio.
2. Import the example project (File > Import > General > Existing Projects into Workspace, select the e2studio folder).
3. Open `configuration.xml` and click **Generate Project Content**.
4. Build the project.
5. Flash the project to the RH850 U2B10 MCU through the E2 debugger and start a debug session.
6. Add a breakpoint in `src/hal_entry.c` on the line after `cgc_example_system_clock_gear_set()` (line 24). When execution stops here, the clean and SSCG system clocks have geared down and their source has switched to HOCO.
   ![Add breakpoint](images/r_cgc_run_ex1.png "Add breakpoint")

7. Add breakpoints on the lines after `cgc_example_clock_stop()` and `cgc_example_clock_start()` (lines 25 and 26).
   ![Add another breakpoint](images/r_cgc_run_ex2.png "Add another breakpoint")

   ![Add a third breakpoint](images/r_cgc_run_ex3.png)

8. At the breakpoint after `cgc_example_clock_stop()` the PLL is stopped, and at the breakpoint after `cgc_example_clock_start()` it is running again. Check each state in the IO Register view.

---

## Example Output

The example prints no output. A successful run looks like this:

- Every `assert()` in `cgc_ep.c` passes, and execution reaches the end of `hal_entry()` after `cgc_example_clock_check()`.
- The IO Register values at each breakpoint match the screenshots above.