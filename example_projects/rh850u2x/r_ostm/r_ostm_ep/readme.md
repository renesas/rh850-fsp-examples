# Introduction #

This example demonstrates how to use the OSTM driver on the RH850 MCUs platform. It showcases the use of driver APIs to configure a timer that generates periodic interrupts. Each time an interrupt occurs, an LED connected to a GPIO pin is toggled, illustrating basic timer-driven I/O control.
In this example, the LED is toggled periodically with an interval of approximately 1 second, and the driver runs for a total duration of 100 seconds before being closed.

> **Note:** This example is for reference only. Please evaluate thoroughly in your target environment.

---

## Required Resources ##

### Hardware ###

* Renesas RH850 U2B10 MCUs (R7F70254xAFABG-C).
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1.
* E2 debugger.

### Software ###

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.
* Example project: `r_ostm_ep`.

---

## Sample Application Configuration ##

![OSTM Example Configuration](images/OSTM_Config.png "OSTM Example Configuration")

---

## FSP Modules Used ##

| Module Name   | Usage                                                                                  | Searchable Keyword |
|---------------|----------------------------------------------------------------------------------------|--------------------|
| r_ostm        | OSTM driver for RH850 MCUs                                          | OSTM               |
| r_ioport      | IOPORT driver for RH850 MCUs                                        | IOPORT               |

---

## Main Features Demonstrated ##

- **OSTM-Basic:**
    Configure a timer that generates periodic interrupts.

## Build Example Project ##

1. Click build the project.

    ![Build Project](images/Build_project01.png "Build Project")

## Running the Example ##

1. Flash the project to the RH850 MCUs board.

    ![Flash the project](images/Run_project01.png "Flash the project")

2. Stop at first breakpoint.

    ![Stop at first breakpoint](images/Run_project02.png "Stop at first breakpoint")

3. Stop at second breakpoint.

    ![Stop at second breakpoint](images/Run_project03.png "Stop at second breakpoint")

4. Add another breakpoint.

    ![Add another breakpoint](images/Run_project04.png "Add another breakpoint")

5. Add another breakpoint.

    ![Add another breakpoint](images/Run_project05.png "Add another breakpoint")

6. Continue running project.

7. Observe the output: Led2 is toggled.

---

## API Usage ##

The example demonstrates the following OSTM API functions:

| API Name                       | Usage                                                 |
| ------------------------------ | ----------------------------------------------------- |
| R_OSTM_Open        | This API is used to initialize the driver.             |
| R_OSTM_Start       | This API is used to start the timer.                  |
| ostm_int_isr       | Interrupt OSTM0.                  |
| R_OSTM_Close       | This API is used to close the module.                  |

## Hardware Connections ##

- Jumper of PIN15 and PIN16 of CN7 is connected.
- Power is supplied.

---

## Module Configuration Notes ##

- OSTM unit 0.
- OSTM interval timer mode.
- Output settings Software control mode.
- Enable counter load at start.
- Disable Generate interrupt when start.

---

## Troubleshooting ##

- If OSTM open fails, verify power connections and stub code is correct.
- For persistent faults, check OSTM configuration.
