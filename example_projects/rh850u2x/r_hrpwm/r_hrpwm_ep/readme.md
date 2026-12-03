# Introduction #

This example demonstrates how to use the HRPWM driver on the RH850 MCUs platform. It showcases the use of driver APIs to configure a hrpwm that adjust the timing of PWM waveform (channels 0) output by TSG3 by delaying the rising edges of the signals with a resolution of the timer clock (HRPWM_CLK) divided by 16.

> **Note:** This example is for reference only. Please evaluate thoroughly in your target environment.

---

## Required Resources ##

### Hardware ###

* Renesas RH850 U2B10 MCUs (R7F70254xAFABG-C).
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1.
* E2 debugger.
* Oscilloscope 350 Mhz, 2 GSa/s.

### Software ###

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.
* Example project: `r_hrpwm_ep`.

---

## Sample Application Configuration ##

![HRPWM Example Configuration](images/HRPWM_Config.png "HRPWM Example Configuration")

![HRPWM Example Configuration](images/Pin_Config.png "HRPWM Example Configuration")

---

## FSP Modules Used ##

| Module Name   | Usage                                                                                  | Searchable Keyword |
|---------------|----------------------------------------------------------------------------------------|--------------------|
| r_hrpwm      | HRPWM driver for RH850 MCUs                                          | HRPWM            |
| r_pic        | PIC driver for RH850 MCUs                                            | PIC              |
| r_tsg3       | TSG3 driver for RH850 MCUs                                           | TSG3             |

---

## Main Features Demonstrated ##

- **HRPWM:**

   Configure a hrpwm that adjust the timing of PWM waveform (channels 0) output by TSG3.

## Build Example Project ##

1. Click build the project.

    ![Build Project](images/Build_project01.png "Build Project")

## Running the Example ##

1. Flash the project to the RH850 MCUs board.

    ![Flash the project](images/Run_project01.png "Flash the project")

2. Stop at first breakpoint.

    ![Stop at first breakpoint](images/Run_project02.png "Stop at first breakpoint")

3. Ensure option byte 8 is flashed correctly.

    ![Ensure option byte 8](images/OptionByte8.png "Ensure option byte 8")

4. Stop at second breakpoint.

    ![Stop at second breakpoint](images/Run_project03.png "Stop at second breakpoint")

5. Add another breakpoint.

    ![Add another breakpoint](images/Run_project04.png "Add another breakpoint")

6. Observe PWM waveform on Oscilloscope: PWM waveform before using HRPWM.

    ![Observe PWM waveform](images/Oscilloscope1.png "Observe PWM waveform")

7. Add another breakpoint.

    ![Add another breakpoint](images/Run_project05.png "Add another breakpoint")

8. Observe PWM waveform: PWM waveform is delayed 4 cycles HRPWM_CLK after enable HRPWM.

    ![Observe PWM waveform](images/Oscilloscope2.png "Observe PWM waveform")

9. Add another breakpoint.

    ![Add another breakpoint](images/Run_project06.png "Add another breakpoint")

10. Observe PWM waveform: Rising edge of PWM waveform is delayed 16/32 HRPWM_CLK after setting delay value.

    ![Observe PWM waveform](images/Oscilloscope3.png "Observe PWM waveform")

---

## API Usage ##

The example demonstrates the following HRPWM API functions:

| API Name                       | Usage                                                 |
| ------------------------------ | ----------------------------------------------------- |
| R_HRPWM_Open                   | This API is used to initialize the hrpwm.             |
| R_HRPWM_Start                  | This API is used to start the hrpwm.                  |
| R_HRPWM_StatusGet              | This API is used to get status of flag updating of delay setting.         |
| R_HRPWM_PwmDelayValueSetting   | This API is used to set delay value for rising edge or falling edge.      |
| R_HRPWM_Close                  | This API is used to close the hrpwm.                  |

## Hardware Connections ##

- Power is supplied.
- Option byte CKSEL_HRPWM[1:0] is 11: CLKC_HSB Set when HRPWM is used with TSG3.
- P00_PIN_6 is connected channel 2 of Oscilloscope (TSG31O1_H).
- P13_PIN_0 is connected channel 3 of Oscilloscope (TSG31O1).

## Module Configuration Notes ##

- HRPWM unit 0.
- HRPWM Function: SP-PWM
- Enabled (the PWM delay circuit is to be used).
- Output Delay Rising.
- Output Delay Register 0.
- Append a delay of 16/32 of HRPWM_CLK.
- No delay in falling edges.
- Disable PWM output value control when over current value is detected.

---
## Troubleshooting ##

- If HRPWM open fails, verify power connections and stub code is correct.
- For persistent faults, check HRPWM configuration.
