# Introduction #

This example code describes the sample program for Ethernet T1S using Renesas U2x microcontroller.

**Note**:
<br>The targeted software for this application is only to be used as reference purposes only and
<br>Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
<br>a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the Ethernet T1S example project, the following resources are needed.

### Hardware ###

* Renesas RH850 U2C8 MCU (R7F702600AFABB-C)
* Extension board for User own PHY (External T1S PHY)
* Piggyback Board: Y-RH850-U2C-292PIN-PB-T1-V1
* Main board: Y-COMMON-MB-T1-V1
* Renesas E2 Emulator

### Software ###

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.

# Project Notes #

## Sample Application Block Diagram ##

![ether_t1s_ep_block_diagram](images/ether_t1s_block_diagram.png)

## FSP Modules Used ##

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name | Usage                                                                                                                                                                                    | Searchable Keyword |
| ------------| ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------ |
| r_ether_t1s | Renesas FSP Ethernet driver module designed to support<br>Ethernet 10BASE-T1S standard feature on certain Renesas FSP microcontrollers.                                                  | Networking         |
| r_ether_phy | PHY (Physical Layer) interface driver in the Renesas FSP.<br>It provides an abstraction layer to configure and control external Ethernet PHY chips.                                      | Networking         |
| r_gptp      | gPTP (generalized Precise Timer Protocol) timer is a module developed by Renesas Electronics Ltd.<br>The gPTP timer enables accurate synchronization of the clock in the control system. | Networking         |


## Module Configuration Notes ##

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2C MCUs hardware user manual or by the hardware specification
<br>of the ETHER T1S used and the actual situation when running the sample application.

| Module                       | Parameter                                                  | Default Value        | Used Value           |
| ---------------------------- | ---------------------------------------------------------- | :------------------: | :-------------------:|
| Ethernet T1S (r_ether_t1s)   | Common > Global time support                               | Disable              | Enable               |
| Ethernet T1S (r_ether_t1s)   | Module > General > Loopback mode                           | Disable              | Enable               |
| Ethernet T1S (r_ether_t1s)   | Module > Buffers > Header Added                            | Disable              | Enable               |
| Ethernet T1S (r_ether_t1s)   | Module > Buffers > Header Added > MAC address destination  | 00:00:00:00:00:00    | 74:90:50:00:00:00    |
| Ethernet T1S (r_ether_t1s)   | Module > Interrupts > Callback                             | NULL                 | example_callback     |
| Ethernet T1S (r_ether_t1s)   | Module > Queue config > Rx Network control filtering       | Disable              | Enable               |
| Ethernet T1S (r_ether_t1s)   | Module > Queue config > Rx Enable timestamp storage        | Disable              | Enable               |
| Ethernet T1S (r_ether_t1s)   | Pins > ETS0_ED_MIDO                                        | `<unavailable>`      | P20_13               |
| Ethernet T1S (r_ether_t1s)   | Pins > ETS0_MDC                                            | `<unavailable>`      | None                 |
| Ethernet T1S (r_ether_t1s)   | Pins > ETS0_MDIO                                           | `<unavailable>`      | None                 |
| Ethernet T1S (r_ether_t1s)   | Pins > ETS0_PPS                                            | `<unavailable>`      | None                 |
| Ethernet T1S (r_ether_t1s)   | Pins > ETS0_RX_MDC                                         | `<unavailable>`      | P20_3                |
| Ethernet T1S (r_ether_t1s)   | Pins > ETS0_TX                                             | `<unavailable>`      | P20_4                |

## API Usage ##

The table below lists the Ethernet T1S used at the application layer by this example project.

| API Name                       | Usage                                    |
| ------------------------------ | ---------------------------------------- |
| R_ETHER_T1S_Open               | Open the Ether T1S driver                |
| R_ETHER_T1S_Write              | Transmit Ethernet frame                  |
| R_ETHER_T1S_Read               | Receive Ethernet frame                   |
| R_GPTP_Open                    | Open gPTP driver                         |
| R_GPTP_TimerValueGet           | Get the current time value to gPTP timer |
| R_GPTP_TimerRateSet            | Set clock rate correction to gPTP timer  |

## Verifying operation ##

### Hardware Connections ###

Require a RH850 MCU and an Extension board for User own PHY (External T1S PHY), Renesas E2 Emulator to run the project.
<br>Connect the PC with Piggyback Board throught Renesas E2 Emulator.

### Operation ###

In this section, we will showcase how this example project operates

**10BASE-T1S Ethernet transmits and receives in loopback mode**

First, the R_ETHER_T1S_Open API is used to open the 10BASE-T1S Ethernet device.
<br>Then, an Ethernet frame is sent using the R_ETHER_T1S_Write API.
<br>In this example project, the Ethernet frame header is automatically added by setting, so only the data (payload) is sent.
![ether_t1s_ep_operation_1](images/ether_t1s_operation_1.png)

After sending, the R_ETHER_T1S_Read API is used to read the received data.
<br>The received buffer contains both the header and the data (payload).
![ether_t1s_ep_operation_2](images/ether_t1s_operation_2.png)

<br>
<br>

**Retrieve timer data**

The next function uses the R_GPTP_Open API to open gPTP.
![ether_t1s_ep_operation_3](images/ether_t1s_operation_3.png)

The R_GPTP_TimerValueGet API is used to retrieve the current timer data,
<br>and the R_GPTP_TimerRateSet API is used to configure the timer increment value.
![ether_t1s_ep_operation_4](images/ether_t1s_operation_4.png)