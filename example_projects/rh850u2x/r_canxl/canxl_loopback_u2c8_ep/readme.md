# Introduction

This example code describes the sample program for CAN loopback communication using Renesas CANXL driver on U2C8 microcontroller.

**Note**: The targeted software for this application is only to be used as reference purposes only and Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out a thorough evaluation in a suitable environment.

## Required Resources

To build and run the CANXL loopback example project, the following resources are needed.

### Hardware

- Renesas RH850 U2C8 MCU (R7F702600AFABB-C)
- Piggyback Board: Y-RH850-U2C-292PIN-PB-T1-V1
- E2 debugger
- USB UART CH340

### Software

- FSP version **v1.1.0** or later.
- e2studio **2026-10.1** or later.
- Compiler **CCRH v2.08.00**.

# Project Notes

## Sample Application Block Diagram

![canxl](images/CANXL_EP.png "CANXL example"){width=40%}

In this example, the CANXL driver is configured in internal loopback test mode.
Because it operates in internal loopback mode, the driver can receive all transmitted frames depending on the configured Receive Filter.

The example uses the default receive filter, which accepts all frames and stores them in Rx FIFO0.

During the test, the CANXL driver transmits frames in Classical CAN, CAN-FD, and CAN-XL formats.The driver then receives these frames internally and logs the received data.

## FSP Modules Used

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name  | Usage                                 | Searchable Keyword |
| ------------ | ------------------------------------- | ------------------ |
| r_canxl      | Used to send and receive Classical CAN, CANFD, CANXL frames | CANXL              |
| r_rlin3_uart | Used to log result                    | RLIN3 UART         |
| r_ioport     | Used to configure UART pin            | IOPORT             |
| bsp          | Used default bsp                      | BSP                |

## Common Main board configuration ##

The image below illustrates the mainboard configuration.
Because this example uses UART to log results, the configuration shown below is required.

![canxl](images/mainboard_configuration.png "Mainboard configuration"){width=80%}

## Module Configuration Notes

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2C MCUs hardware user manual and the actual situation when running the sample application.

## API Usage

The table below lists the CANXL and RLIN3_UART API used at the application layer by this example project.

| API Name               | Usage                                                     |
| ---------------------- | --------------------------------------------------------- |
| R_CANXL_Open           | This API is used to initialize the driver CANXL.          |
| R_CANXL_ModeTransition | This API is used to transition to internal loopback mode. |
| R_CANXL_Write          | This API is used to transmit CANXL frames.                |
| R_RLIN3_UART_Open      | This API is used to initialize the driver UART.           |
| R_RLIN3_UART_Write     | This API is used to transmit data for UART.               |

## Verifying operation

### Hardware Connections

Connect the laptop to the common mainboard using a USB Type-C cable.

### Result

Below are the results when running this example. A Classical CAN frame with ID 64 and length 8 is transmitted, an FD CAN frame with ID 65 and length 64, and an XL CAN frame with ID 66 and length 2048. The received data is stored in the callback function’s receive data argument and then printed to the terminal through UART.

Log from UART terminal

![uart_log][def]{width=80%}

[def]: images/uart_log.png "Log from terminal"
