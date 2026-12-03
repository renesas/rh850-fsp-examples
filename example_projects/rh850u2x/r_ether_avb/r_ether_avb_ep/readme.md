# Introduction

This example code describes the sample program for Ethernet AVB and gPTP Renesas RH850 U2x microcontroller.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations.
<br>Please use this after carrying out a thorough evaluation in a suitable environment.

## Required Resources

To build and run the Ethernet AVB and gPTP example project, the following resources are needed.

### Hardware

* Renesas RH850 U2A16 MCU (R7F702300BEBBC-C)
* Extension board for PHY LAN8700 (Y-RH850-100BASE-TX-LAN8700)
* Piggyback Board: Y-RH850-U2A-516PIN-PB-T1-V1
* Main board: Y-COMMON-MB-T1-V1
* RJ45 cable
* E2 debugger

### Software
* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.

# Project Notes

## Sample Application Block Diagram

<img src="images/AVB_Block_Diagram.png" alt="AVB Ethernet Block Diagram" width="1000">

## FSP Modules Used

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

| Module Name | Usage                                                                                                                                                                                      | Searchable Keyword |
| ----------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ | ------------------ |
| r_ether_avb | Renesas FSP (Flexible Software Package) Ethernet driver module designed to support standard Ethernet AVB <br>features on certain Renesas FSP microcontrollers.                             | Networking         |
| r_ether_phy | PHY (Physical Layer) interface driver in the Renesas Flexible Software Package (FSP).<br>It provides an abstraction layer to configure and control external Ethernet PHY chips.               | Networking         |
| r_gptp      | gPTP (Generalized Precision Time Protocol) timer is a module developed by Renesas Electronics Ltd.<br>The gPTP timer enables accurate synchronization of the clock in the control system.     | Networking         |

## Module Configuration Notes

+ This section describes FSP Configurator properties which are important or different than those selected by default.

+ These values are chosen by taking reference of Renesas RH850 U2x MCUs hardware user manual or by the hardware specification
<br>of the Ethernet AVB used and the actual situation when running the sample application.

- For smooth experience, go to Pins tab and change all these pins's mode to Disabled beforehand.<br>
![preprocess_pins_config](images/Preprocess_Pins_Config.png)


- Add stack<br>
![ether_avb_add_stack](images/Add_Stack.png)

- Config stack and pins<br>
![ether_avb_config_stack](images/Config_Stack.png)
![ether_avb_config_pins](images/Config_Pins.png)

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module                     | Parameter                                    |   Default Value    |      Used Value      |
| -------------------------- | -------------------------------------------- | :----------------: | :------------------: |
| Ethernet AVB (r_ether_avb) | Parameter Checking                           |    Default (BSP)   |        Enabled       |
| Ethernet AVB (r_ether_avb) | Global time support                          |      Disable       |        Enabled       |
| Ethernet AVB (r_ether_avb) | General > Ethernet control mode              |      Polling       |        Interrupt     |
| Ethernet AVB (r_ether_avb) | Interrupts > Interrupt priority              |      Disabled      | Priority 0 (highest) |
| Ethernet AVB (r_ether_avb) | Interrupts > Enable or Disable Tx Interrupt  |      Disable       |        Enable        |
| Ethernet AVB (r_ether_avb) | Interrupts > Enable or Disable Rx Interrupt  |      Disable       |        Enable        |
| Ethernet AVB (r_ether_avb) | Buffers > Header Added	Enable              |      Disable       |        Enable        |
| Ethernet AVB (r_ether_avb) | Buffers > MAC address destination            | 00:00:00:00:00:00  |   74:90:50:FF:FF:FF  |
| Ethernet AVB (r_ether_avb) | Interrupts > Interrupt priority              |      Disable       | Priority 0 (highest) |
| Ethernet AVB (r_ether_avb) | Interrupts > Callback                        |      NULL          |    example_callback  |
| Ethernet AVB (r_ether_avb) | Queue config > Rx Network control filtering  |      Disable       |        Enable        |
| Ethernet AVB (r_ether_avb) | Queue config > Rx Enable timestamp storage   |      Disable       |        Enable        |
| Ethernet AVB (r_ether_avb) | Pins > ETNB0LINKSTA                          | `<unavailable>`    |        P20_1         |
| Ethernet AVB (r_ether_avb) | Pins > ETNB0MDC                              | `<unavailable>`    |        P20_6         |
| Ethernet AVB (r_ether_avb) | Pins > ETNB0MDIO                             | `<unavailable>`    |        P20_3         |
| Ethernet AVB (r_ether_avb) | Pins > ETNB0RXCLK                            | `<unavailable>`    |        P10_2         |
| Ethernet AVB (r_ether_avb) | Pins > ETNB0RXD0                             | `<unavailable>`    |        P10_3         |
| Ethernet AVB (r_ether_avb) | Pins > ETNB0RXD1                             | `<unavailable>`    |        P10_4         |
| Ethernet AVB (r_ether_avb) | Pins > ETNB0RXD2                             | `<unavailable>`    |        P10_5         |
| Ethernet AVB (r_ether_avb) | Pins > ETNB0RXD3                             | `<unavailable>`    |        P10_6         |
| Ethernet AVB (r_ether_avb) | Pins > ETNB0RXDV                             | `<unavailable>`    |        P10_7         |
| Ethernet AVB (r_ether_avb) | Pins > ETNB0RXER                             | `<unavailable>`    |        P10_0         |
| Ethernet AVB (r_ether_avb) | Pins > ETNB0TXCLK                            | `<unavailable>`    |        P10_1         |
| Ethernet AVB (r_ether_avb) | Pins > ETNB0WOL                              | `<unavailable>`    |        P10_8         |

<br>

- Other setting:<br>
Pins configuration that not mentioned in HWUM.

| Pins  | Parameter  | Default Value |          Used Value        |                                 Remark                                 |
| ----- | :--------: | :-----------: | :------------------------: | :--------------------------------------------------------------------  |
| P20_0 | ETH0RESET  | Disabled      | Output mode (Initial High) | For piggyback board version: Y-RH850-U2A-516PIN-PB-T1-V1 |

## API Usage

The table below lists the Ethernet AVB API used at the application layer by this example project.

| API Name                          | Usage                                                                                         |
| --------------------------------- | --------------------------------------------------------------------------------------------- |
| R_ETHER_AVB_Open                  | Initialize and opening the Ethernet AVB interface.                                            |
| R_ETHER_AVB_Read                  | Receive Ethernet data from the AVB.                                                           |
| R_ETHER_AVB_Write                 | Trasmit data to AVB.                                                                          |
| R_ETHER_AVB_LinkProcess           | Manage the Ethernet link status, particularly for PHY auto-negotiation and link-up detection. |
| R_ETHER_AVB_Close                 | Closing the Ethernet AVB interface.                                                           |
| R_GPTP_Open                       | Initialize and configure the General Precision Time Protocol module.                          |
| R_GPTP_Start                      | Start the gPTP service, allowing the device to send or receive synchronization messages.      |
| R_GPTP_TimerValueGet              | Retrieve the current timer counter value from the hardware timer.                             |
| R_GPTP_TimerRateSet               | Adjust the rate (frequency) of the hardware timer.                                            |
| R_GPTP_Close                      | Closing the General Precision Time Protocol module.                                           |

## Verifying operation

### Hardware Connections

Require a RH850 MCU and an Extension board LAN8700, Renesas E2 Emulator to run the project.
<br>Connect the PC with Piggyback Board throught Renesas E2 Emulator.

### Operation ###

In this section, we will showcase how this example project operates

**1. Ethernet AVB transmits and receives with interrupt**

First, the R_ETHER_AVB_Open API is used to open the Ethernet AVB device.
<br>After that, use R_ETHER_AVB_LinkProcess API to wait until link is up.
<br>Then, an Ethernet frame is sent by using the R_ETHER_AVB_Write API.
<br>In this example project, the Ethernet frame header is automatically added by setting, so only the data (payload) is sent.

![ether_avb_ep_op_1](images/Transmit.png)

Check MCU transmitted Ethernet frame on Wireshark.

![ether_avb_ep_op_2](images/Transmit_Wireshark.png)

After transmitted interrupt triggered, the process will move to receive feature.
<br>Send prepared TxEthFrame_with_header Ethernet frame from PC to MCU.
<br>Check PC transmitted Ethernet frame on Wireshark.

![ether_avb_receive_1](images/Receive_Wireshark.png)

MCU will continuously check received Ethernet frame, until the retrieved frame match with TxEthFrame_with_header
![ether_avb_receive_2](images/Receive.png)


**2. Retrieve timer data**

The next function uses the R_GPTP_Open API to open gPTP.
![ether_avb_ep_operation_3](images/gPTP_Open.png)

The R_GPTP_TimerValueGet API is used to retrieve the current timer data,
<br>and the R_GPTP_TimerRateSet API is used to configure the timer increment value.
![ether_t1s_ep_operation_4](images/gPTP_ValueGet.png)