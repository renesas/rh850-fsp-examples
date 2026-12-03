# Introduction

This example code describes the sample program for Ethernet TSN and gPTP Renesas RH850 U2x microcontroller.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations.
<br>Please use this after carrying out a thorough evaluation in a suitable environment.

## Required Resources

To build and run the Ethernet TSN and gPTP example project, the following resources are needed.

### Hardware

* Renesas RH850 U2B10 MCU (R7F70254*AFABG-C)
* Extension board for PHY LAN8700 (Y-RH850-100BASE-TX-LAN8700)
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
* Main board: Y-COMMON-MB-T1-V1
* RJ45 cable
* E2 debugger

### Software
* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.

# Project Notes

## Sample Application Block Diagram

<img src="images/TSN_Block_Diagram.png" alt="TSN Ethernet Block Diagram" width="1000">

## FSP Modules Used

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

| Module Name | Usage                                                                                                                                                                                      | Searchable Keyword |
| ----------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ | ------------------ |
| r_ether_tsn | Renesas FSP (Flexible Software Package) Ethernet driver module designed to support standard Ethernet <br>and Time-Sensitive Networking (TSN) features on certain Renesas FSP microcontrollers. | Networking         |
| r_ether_phy | PHY (Physical Layer) interface driver in the Renesas Flexible Software Package (FSP).<br>It provides an abstraction layer to configure and control external Ethernet PHY chips.               | Networking         |
| r_gptp      | gPTP (Generalized Precision Time Protocol) timer is a module developed by Renesas Electronics Ltd.<br>The gPTP timer enables accurate synchronization of the clock in the control system.     | Networking         |

## Module Configuration Notes

+ This section describes FSP Configurator properties which are important or different than those selected by default.

+ These values are chosen by taking reference of Renesas RH850 U2x MCUs hardware user manual or by the hardware specification
<br>of the Ethernet TSN used and the actual situation when running the sample application.

- For smooth experience, go to Pins tab and change all these pins's mode to Disabled beforehand.<br>
![preprocess_pins_config](images/Preprocess_Pins_Config.png)


- Add stack<br>
![ether_tsn_add_stack](images/Add_Stack.png)

- Config stack and pins<br>
![ether_tsn_config_stack](images/Config_Stack.png)
![ether_tsn_config_pins](images/Config_Pins.png)

| Module                     | Parameter                                    |   Default Value    |      Used Value      |
| -------------------------- | -------------------------------------------- | :----------------: | :------------------: |
| Ethernet TSN (r_ether_tsn) | Common > Update address phys for muticast    |      Disable       |        Enable        |
| Ethernet TSN (r_ether_tsn) | Common > Global time support                 |      Disable       |        Enable        |
| Ethernet TSN (r_ether_tsn) | General > Ethernet control mode              |      Polling       |      Interrupt       |
| Ethernet TSN (r_ether_tsn) | Buffers > Header Added                       |      Disable       |        Enable        |
| Ethernet TSN (r_ether_tsn) | Buffers > MAC address destination            | 00:00:00:00:00:00  |   74:90:50:FF:FF:FF  |
| Ethernet TSN (r_ether_tsn) | Interrupts > Interrupt priority              |      Disable       | Priority 0 (highest) |
| Ethernet TSN (r_ether_tsn) | Interrupts > Enable or Disable Tx Interrupt  |      Disable       |        Enable        |
| Ethernet TSN (r_ether_tsn) | Interrupts > Enable or Disable Rx Interrupt  |      Disable       |        Enable        |
| Ethernet TSN (r_ether_tsn) | Interrupts > Callback                        |      NULL          | example_callback     |
| Ethernet TSN (r_ether_tsn) | Pins > ETH0_LINKSTA                          | `<unavailable>`    | None                 |
| Ethernet TSN (r_ether_tsn) | Pins > ETH0_MDC                              | `<unavailable>`    | P10_2                |
| Ethernet TSN (r_ether_tsn) | Pins > ETH0_MDIO                             | `<unavailable>`    | P10_4                |
| Ethernet TSN (r_ether_tsn) | Pins > ETH0_MII_RXD0                         | `<unavailable>`    | P11_3                |
| Ethernet TSN (r_ether_tsn) | Pins > ETH0_MII_RXD1                         | `<unavailable>`    | P11_2                |
| Ethernet TSN (r_ether_tsn) | Pins > ETH0_MII_RXD2                         | `<unavailable>`    | P10_3                |
| Ethernet TSN (r_ether_tsn) | Pins > ETH0_MII_RXD3                         | `<unavailable>`    | P10_0                |
| Ethernet TSN (r_ether_tsn) | Pins > ETH0_MII_RX_CLK                       | `<unavailable>`    | P10_1                |
| Ethernet TSN (r_ether_tsn) | Pins > ETH0_MII_RX_DV                        | `<unavailable>`    | P11_7                |
| Ethernet TSN (r_ether_tsn) | Pins > ETH0_MII_RX_ER                        | `<unavailable>`    | P11_6                |
| Ethernet TSN (r_ether_tsn) | Pins > ETH0_MII_TXD0                         | `<unavailable>`    | P11_8                |
| Ethernet TSN (r_ether_tsn) | Pins > ETH0_MII_TXD1                         | `<unavailable>`    | P11_9                |
| Ethernet TSN (r_ether_tsn) | Pins > ETH0_MII_TXD2                         | `<unavailable>`    | P11_5                |
| Ethernet TSN (r_ether_tsn) | Pins > ETH0_MII_TXD3                         | `<unavailable>`    | P11_1                |
| Ethernet TSN (r_ether_tsn) | Pins > ETH0_MII_TX_CLK                       | `<unavailable>`    | P11_4                |
| Ethernet TSN (r_ether_tsn) | Pins > ETH0_MII_TX_EN                        | `<unavailable>`    | P11_0                |
| Ethernet TSN (r_ether_tsn) | Pins > ETH0_MII_RX_ER                        | `<unavailable>`    | P11_10               |
| Ethernet TSN (r_ether_tsn) | Pins > ETH0_PHY_INT                          | `<unavailable>`    | None                 |

<br>

- Other setting:<br>
Pins configuration that not mentioned in HWUM.

| Pins  | Parameter  | Default Value |          Used Value        |                                 Remark                                 |
| ----- | :--------: | :-----------: | :------------------------: | :--------------------------------------------------------------------  |
| P12_3 | ETH0_RESET | Disabled      | Output mode (Initial High) | For piggyback board version:<br>D018177_06_V01<br>D018177_06_V02 |
| P10_8 | ETH0_RESET | Disabled      | Output mode (Initial High) | For piggyback board version:<br>D018177_06_V03                                       |

## API Usage

The table below lists the Ethernet TSN API used at the application layer by this example project.

| API Name                          | Usage                                                                                         |
| --------------------------------- | --------------------------------------------------------------------------------------------- |
| R_ETHER_TSN_Open                  | Initialize and opening the Ethernet TSN interface.                                            |
| R_ETHER_TSN_Read                  | Receive Ethernet data from the TSN.                                                           |
| R_ETHER_TSN_Write                 | Trasmit data to TSN.                                                                          |
| R_ETHER_TSN_LinkProcess           | Manage the Ethernet link status, particularly for PHY auto-negotiation and link-up detection. |
| R_GPTP_Open                       | Initialize and configure the General Precision Time Protocol module.                          |
| R_GPTP_Start                      | Start the gPTP service, allowing the device to send or receive synchronization messages.      |
| R_GPTP_TimerValueGet              | Retrieve the current timer counter value from the hardware timer.                             |
| R_GPTP_TimerRateSet               | Adjust the rate (frequency) of the hardware timer.                                            |

## Verifying operation

### Hardware Connections

Require a RH850 MCU and an Extension board LAN8700, Renesas E2 Emulator to run the project.
<br>Connect the PC with Piggyback Board throught Renesas E2 Emulator.

### Operation ###

In this section, we will showcase how this example project operates

**1. Ethernet TSN transmits and receives with interrupt**

First, the R_ETHER_TSN_Open API is used to open the Ethernet TSN device.
<br>After that, use R_ETHER_TSN_LinkProcess API to wait until link is up.
<br>Then, an Ethernet frame is sent by using the R_ETHER_TSN_Write API.
<br>In this example project, the Ethernet frame header is automatically added by setting, so only the data (payload) is sent.

![ether_tsn_ep_op_1](images/Transmit.png)

Check MCU transmitted Ethernet frame on Wireshark.

![ether_tsn_ep_op_2](images/Transmit_Wireshark.png)

After transmitted interrupt triggered, the process will move to receive feature.
<br>Send prepared TxEthFrame_with_header Ethernet frame from PC to MCU.
<br>Check PC transmitted Ethernet frame on Wireshark.

![ether_tsn_receive_1](images/Receive_Wireshark.png)

MCU will continuously check received Ethernet frame, until the retrieved frame match with TxEthFrame_with_header
![ether_tsn_receive_2](images/Receive.png)


**2. Retrieve timer data**

The next function uses the R_GPTP_Open API to open gPTP.
![ether_tsn_ep_operation_3](images/gPTP_Open.png)

The R_GPTP_TimerValueGet API is used to retrieve the current timer data,
<br>and the R_GPTP_TimerRateSet API is used to configure the timer increment value.
![ether_t1s_ep_operation_4](images/gPTP_ValueGet.png)