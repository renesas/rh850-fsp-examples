# Introduction #

This example demonstrates how to use the RDC3AS module on the RH850/U2B10 (U2x FSP) to convert resolver analog signals into digital angle values using the tracking loop function. When the program is running and the motor is rotated, the RDC3AS module processes the analog signals acquired from the resolver and generates an angle output ranging from 0° to 360°.

> **Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out a thorough evaluation in a suitable environment.

---
# Required Resources #

## Hardware ##

* Renesas RH850 U2B10 MCU (R7F70254xAFABG-C).
* Piggyback Board: Y-RH850-U2B-468-PIN-PB-T1-V1.
* E2 debugger.
* Hollow Shaft Resolver: V23401-T2071-B101.

### Software ###

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.
* Example project: `r_rdc3as_ep`.

---
# FSP Modules Used #

| Module Name   | Usage                                                                                  | Searchable Keyword |
|---------------|----------------------------------------------------------------------------------------|--------------------|
| r_rdc3as      | RDC3AS driver for RH850 MCUs                                                           | RDC3AS             |
| r_dsadc       | DSADC driver for RH850 MCUs                                                            | DSADC              |

---

## API Usage ##

The following RDC3AS APIs are used in this example:

| API Name                  | Usage                                                                 |
| ------------------------- | --------------------------------------------------------------------- |
| R_RDC3AS_Open             | Initializes the RDC3AS instance and applies configuration settings.   |
| R_RDC3AS_Start            | Starts the RDC3AS operation.                                          |
| R_RDC3AS_PosSpdCalc       | Calculates and returns the velocity and angle conversion data.        |
| R_RDC3AS_Stop             | Stops the RDC3AS operation.                                           |
| R_RDC3AS_Close            | Closes the RDC3AS instance and releases resources.                    |

---

## Main Features Demonstrated ##

## Running the Example ##
1. Flash the project to the RH850 MCUs board.
    ![Flash Project](images/Flash_Project.png "Flash Project")

2. Continue running the program while rotating the motor, and observe the angle conversion data.
    ![Observe Output](images/Observe_Output.png "Observe Output")

## Hardware Connections ##
In this example, the required onboard connections are detailed as below:

| Resolver Sensor   | Piggyback Board |
| ----------------- | ----------------- |
| Excitation+       | CN13 Pin 10 C5    |
| Excitation-       | CN15 Pin 12 A6    |
| Sin+              | CN15 Pin 15 B8    |
| Sin-              | CN13 Pin 15 D8    |
| Cos+              | CN13 Pin 3  D2    |
| Cos-              | CN13 Pin 4  C2    |

## DDS Signal Generator Configuration ##
In this example, the required DDS Signal Generator Configuration is detailed below:

![DDS Signal Generator Configuration](images/DDS_Signal_Generator.png)

---

## Module Configuration Notes ##

- General
  + Name: g_rdc3as_tracking_loop_function
  + Unit: RDC3AS Unit 0

- DSADC setting support
  + Group delay setting selection: Group delay 32us
  + Output update frequency setting selection: Output update frequency - 100kHz (F1a, F3a)

- Tracking Loop

  + Excitation signal source selection
    - Input excitation phase signal selection: Excitation phase signal from excitation-ΔΣADC
    - Excitation phase signal shape selection: Excitation period square wave
    - Excitation phase signal delay adjustment counter setting: 0

  + Required sensor selection
    - Select the required sensor: Use VR resolver

  + Excitation component extraction
    - Excitation component extraction function: Enable
    - Excitation Extraction Noise Filter: Disable

  + PI compensator bandwidth setting
    - Kv gain method selection: 1 step shifted 12-level AGC
    - ERR deviation weighting: x1
    - Kp gain selection: x1
    - Kp Gain Quadruple: Not quadrupled (x1)
    - Ki gain selection: x1
    - Control variation determination clock: 200us clock period
    - Low Kv gain selection: x1
    - High Kv gain selection: x32
    - PI compensator setting method: Manually set the coefficients

  + Forced gain control
    - Short-Period BIST Recovery AGCON: Enable
    - AGCON: Enable
    - AGC Kv High Gain Transition Restriction:
      + The Kv go high on recovery from resolver signal error or after a Ki reset.
    - AGC High Gain Limit: x64
    - AGC Low Gain Limit: x0.0625

  + Maximum angular velocity setting
    - Maximum angular velocity: 240000 RPM (RES 12BIT)

  + Monitor
    - Angular velocity measuring period setting: 12.8us
    - Fix/Non-fix Angular Velocity Output (OMG): Non-fix Angular velocity
    - Method Trigger Fixing Angular Velocity Output: Fix Angular Velocity by Software
    - Fix/Non-fix Angle Output (PHI): Non-fix Angle
    - Method Trigger Fixing Angle Output: Fix Angle by Software
    - RDC Data Select: No Select
    - PHI Fixing Selection on Error: Not fixed

  + Compare Match Interrupt
    - Set PHI angle compare 0 value: 0
    - Set PHI angle compare 1 value: 0
    - Set PHI angle compare 2 value: 0
    - Compare Match Interrupt: Disable
    - Compare Match Interrupt Type: Compare match signal
    - Hysteresis Circuit: Disable

  + Encoder Pulse Output
    - Set number of poles: NUMBER_OF_POLES_UVW_X1X1X1
    - AB phase: Disable
    - Z phase: Disable
    - UVW phase: Disable

  + Sine and Cosine Correction
    - Configuration as default

  + Error Detection
    - Configuration as default

  + BIST
    - Configuration as default

  + Excitation Timer
    - Configuration as default

  + Interrupts And Callback
    - Configuration as default

- Pins
  + Configuration as default

---
## Troubleshooting ##

- If RDC3AS open fails, verify power connections and stub code is correct.
- For persistent faults, check RDC3AS configuration.
