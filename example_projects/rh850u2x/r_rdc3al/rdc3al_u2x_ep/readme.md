# Introduction #

This example code describes the sample program for RDC3AL Driver using Renesas RH850 U2B6 microcontroller.

> **Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out a thorough evaluation in a suitable environment.

---
# Required Resources #

## Hardware ##

| Category           | Product Name           | Product version |
| ------------------ | ---------------------- | ------------------ |
| Microcontroller    | RH850/U2B6 MCUs: R7F70255xFABB-C, R7F70255xAFABB-C, R7F70255xBFABB-C  | -             |
| Piggyback board    | Y-RH850-U2B-292PIN-PB-T1-V1  | - |
| Mainboard          | Y-COMMON-MB-T1-V1  | D019712_06_V03, D019712_06_V04 |
| Resolver sensor    | V23401-T2071-B101 (2350437-1)  | - |
| Debugger           | E2 emulator  | - |

## Software ##

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH V2.08.00**.
* Example project: r_rdc3al_ep_u2b6
* Y-COMMON-MB-T1-V1 Configuration Tool

---
# FSP Modules Used #

| Module Name | Usage                                                                                              | Searchable Keyword |
| ----------- | -------------------------------------------------------------------------------------------------- | ------------------ |
| r_rdc3al    | This digital tracking resolver-to-digital (R/D) converter is to take signals from a resolver (analog signals) and convert them to digital angle values with a resolution of up to 16 bits.                                                                                       | Analog             |

## API Usage ##

The following RDC3AL APIs are used in this example:

| API Name                  | Usage                                                                 |
| ------------------------- | --------------------------------------------------------------------- |
| R_RDC3AL_Open             | Initializes the RDC3AL instance and applies configuration settings.   |
| R_RDC3AL_CallbackSet      | Assigns a callback function for handling interrupts or events.        |
| R_RDC3AL_Start            | Starts the RDC3AL operation.                                          |
| R_RDC3AL_PosSpdCalc       | Calculates and returns the velocity and angle conversion data.        |
| R_RDC3AL_ErrorGet         | Reads the RDC3AL Error Detection.                                     |
| R_RDC3AL_InfoGet          | Reads the RDC3AL Error Information.                                   |
| R_RDC3AL_Stop             | Stops the RDC3AL operation.                                           |
| R_RDC3AL_Close            | Closes the RDC3AL instance and releases resources.                    |

---
# Operation #

## Module Configuration Notes
The table below shows the configurations that are different from the default settings.

| Parameter | Default Value | Used Value |
| --------- | ------------- | ---------- |
| Parameter Checking | Default (BSP ) | Enabled |
| Tracking Loop > Excitation signal source selection > RSO and COM pins signal selection | Excitation signal input from outside | Excitation voltage output |
| Tracking Loop > Maximum angular velocity setting > Maximum angular velocity | 240000 RPM (RES 12BIT) | 15000 RPM (RES 16BIT) |
| Tracking Loop > Monitor > Sine/Cosine monitored external pin setting | Pins left open-circuit | Signals output through external pins |
| Tracking Loop > Monitor > Angular velocity measuring period setting | 12.8us | 204.8us |
| Automatic amplitude adjustment > PGA Gain | PGA Gain Normal (RE 970) | PGA Gain X1 (RE 21K) |
| Automatic amplitude adjustment > Input Gain Resistance Flash Trimming Value Invalidation | The value for trimming from the flash memory | Input Gain Resistance Value |
| Automatic amplitude adjustment > Input Gain Resistance Value Selection | Input gain resistance value TYP + 0% | Input gain resistance value TYP - 40% |
| PGA Inversion > Timing of PGA inversion | No PGA Inversion | PGA Inversion after excitation |
| Automatic ROM Table Correction > Disable/Enable Automatic ROM Table Correction | Disable | Enable |

## Hardware Connections
In this example, the required onboard connections are detailed as below:

| Resolver Sensor   | Y-COMMON-MB-T1-V1 |
| ----------------- | ----------------- |
| Excitation+       | CN5-2             |
| Excitation-       | CN5-4             |
| Sin+              | CN5-3             |
| Sin-              | CN5-1             |
| Cos+              | CN5-7             |
| Cos-              | CN5-5             |

## Mainboard Configuration
In this example, the required Mainboard Configuration detailed as below:

![Mainboard Configuration](images/Mainboard_Configuration.png)

---
## Running the Example
1. Flash the project to the RH850 MCUs board.
    ![Flash Project](images/Flash_Project.png "Flash Project")

2. Add breakpoint and observe the angle conversion data.
    ![Observe Output](images/Observe_Output.png "Observe Output")
