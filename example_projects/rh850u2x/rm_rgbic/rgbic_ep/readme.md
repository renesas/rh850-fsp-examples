# RGBIC (I2C on I2C peripheral) Documentation
## Introduction

This document explains how to use RGBIC communication between Renesas RH850 U2x MCUs and the **RAA491901** device. It covers configuration settings, hardware connections, API usage, and includes example code based on the provided configuration and source files.

**Note**: This software is provided for reference purposes only. Renesas Electronics Corporation makes no guarantees regarding its functionality. Users are advised to thoroughly evaluate the software in their own environment before deployment.

#### Required Resources

To build and run the BSP example project, the following resources are needed.

###### Hardware

* RGBIC supported board: **RAA491901**
* Renesas RH850/U2B 468pin
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
* E2 debugger
* Wires to connect SDA and SCL pins between Master and Slave

###### Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.

#### Related Collateral References

None

## Project Notes

#### Sample Application Block Diagram

Table: Hardware connection

| I2C Master (Channel 1) | <----> | RAA491901 as I2C Slave |
| ------------------------ | ------ | --------------------- |
| SDA1 (P00_7) | <----> | SDA Pin |
| SCL1 (P00_6) | <----> | SCL Pin |
| GND | <----> | GND |

- Physical connection: Direct wire between SDA, SCL pins of Master and Slave.

| RH850 U2x MCUs | <----> | RAA491901 |
| ------------------------ | ------ | --------------------- |
| P10_0 | <----> | Led 1 Enable Pin |
| P10_1 | <----> | Led 2 Enable Pin |
| P10_2 | <----> | Led 3 Enable Pin |
| P10_3 | <----> | Led Reset Pin |

- Select 3 Pin use as enable Pin and 1 pin use as reset Pin.

**Note**: the LED reset pin is triggered with a **low** value when the following is selected:

![bsp](images/rm_rgbic_example_led_reset_0.png "Led Reset Pin Notice")

#### FSP Modules Used

The following modules are used in this example project. For detailed information on each module, please refer to the FSP User Manual.

| Module Name |	Function |	Searchable Keyword |
| ----------- | ----- | ------------------ |
| r_iic_master |	IIC Master communication	|	IIC Master |
| r_ostm	|	Timer functionality	| OSTM Timer |
| r_ioport |	I/O Pin configuration	| IOPORT |

#### Module Configuration Notes

This section outlines the key FSP Configurator properties that are either critical to the operation of the sample application or differ from the default settings.

The configuration values have been selected based on the Renesas RH850 U2x MCU hardware manual, the BSP hardware specifications, and the actual runtime behavior of the sample application.

Table: Port/Pin Connection Configuration

|IIC Master | Port/Pin Connection Configuration | Value |
|---------- | --------- | ----- |
| - | Channel | 1 |
| - | SDA | P00_7: Connects to Slave SDA |
| - | SCL | P00_6: Connects to Slave SCL |
| - | Slave Address | 0x28 (7-bit) |
| - | Speed | Standard (100kHz) |
| - | Interrupt Priority | 12 |
| - | IRQs | VECTOR_NUMBER_INTRIIC1RI, VECTOR_NUMBER_INTRIIC1TI, VECTOR_NUMBER_INTRIIC1TEI, VECTOR_NUMBER_INTRIIC1EE |

|RGBIC | Port/Pin Connection Configuration | Value |
|---------- | --------- | ----- |
| - | P10_0 Mode | Output Mode (Initial Low) |
| - | P10_1 Mode | Output Mode (Initial Low) |
| - | P10_2 Mode | Output Mode (Initial Low) |
| - | P10_3 Mode | Output Mode (Initial High) |

3 Enable Led Pin: P10_0, P10_1. P10_2 and 1 Reset Led Pin: P10_3.

**Note**: The timer value has been overridden in the configuration. Therefore, only the interrupt priority needs to be selected for the timer module.

#### API Usage

The table below lists the BSP APIs used at the application layer in this example project.

| API Name	| Function |
| ------------------------------ | ----------------------------------------------------- |
| RM_RGBIC_LedCfg	| Initialize port pin for specific Pin |
| RM_RGBIC_Open	| Initialize RGBIC Middleware |
| RM_RGBIC_SetOnOffFunction |	Set specific function status |
| RM_RGBIC_GetOnOffFunction |	Get specific function status |
| RM_RGBIC_SetLEDxCurrent	| Set Led target brightness |
| RM_RGBIC_GetLEDxCurrent	| Get Led target brightness  |
| RM_RGBIC_SetColor |	Set specific color with duty for Led |
| RM_RGBIC_Close	| Close RGBIC Middleware |

#### Verifying operation

###### Hardware Connections

- A Renesas RH850 U2x MCU and an E2 debugger are required to run the project.
- Ensure correct wiring of the SDA and SCL pins between the Master and Slave devices.
- Properly configure the three LED Enable pins and one LED Reset pin according to the hardware specifications.

### Running the Example
1. Prepare the setup connection.
   * Use an RGB Anode LED. Connect the VOUT pin to the common anode of the RGB LED.
   * Configure each LED channel individually to adjust the color output as needed.

   ![bsp](images/rm_rgbic_example_led_connect_0.png "LED Layout")

   ![bsp](images/rm_rgbic_example_led_connect_1.png "RGB LED Pin")

   | LED Layout	| <----> | RGB LED Pin |
   | ------------------------ | ------ | --------------------- |
   |     VOUT      | <----> |      2      |
   |     LED1      | <----> |      1      |
   |     LED2      | <----> |      3      |
   |     LED3      | <----> |      4      |

**Note**: LED1, LED2, and LED3 should be connected to RGB LED pins 1, 3, and 4, respectively. Each connection should include a current-limiting resistor between 200 Ω and 1000 Ω to prevent LED burnout.

2. Flash the project to the RH850 U2x board.
3. Run and see the changing color of LED.

