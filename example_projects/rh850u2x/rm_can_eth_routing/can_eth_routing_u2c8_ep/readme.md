# Introduction #

This example code describes the sample program for a CAN-ETH Routing driver.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the CAN ETH Routing example project, the following resources are needed.

### Hardware ###

- Renesas RH850 U2C8 MCU (R7F702600AFABB-C)
- Piggyback Board: Y-RH850-U2C-292PIN-PB-T1-V1
- E2 debugger
- Ethernet extension board with LAN8700 100BASE-TX transceiver (Y-R850-100BASE-TX-LAN8700)
- E2 debugger
- USB cable
- RJ45 Ethernet cable
- Connection wires

### Software ###

- FSP version **v1.1.0** or later.
- e2studio **2026-10.1** or later.
- Compiler **CCRH v2.08.00**.


# Project Notes #

## Sample Application Block Diagram ##

![can_eth_routing](images/example_model.png "CAN - ETH Routing example"){width=40%}

In this example, CANFD channels 3 and 4 are used to send CAN frames to the CAN-ETH Routing driver. The driver looks up the CAN2ETH routing table and converts each CAN frame into the corresponding Ethernet frame. A Python script running on a laptop monitors the received Ethernet frames.

At regular intervals, the Python script also sends frames to the Ethernet interface of the CAN-ETH Routing driver. The driver then routes these Ethernet frames to the appropriate CAN network. UART is used in this example to log all received frames for monitoring and debugging purposes.

## FSP Modules Used ##

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name               | Usage                                                                                                                                                                                                                                                                                                                          | Searchable Keyword |
| ------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ | ------------------ |
| r_canfd       | Used to simulate an external CAN node for sending and receiving routed frames. This module is also used to send and receive CAN frames within CAN-ETH Routing     | CANFD              |
| r_ostm | Used to generate periodic intervals for sending messages. | OSTM              |
| rm_can_eth_routing       | Used to route Ethernet frames to CAN frames for transmission on selected CAN interfaces, and to convert CAN frames to Ethernet frames for network communication. | CAN-ETH Routing              |
| r_ether_tsn        | Used to send and receive Ethernet frames within the CAN-ETH Routing module. | Ethernet TSN   |

## Common Main board configuration ##

The image below illustrates the mainboard configuration. Ensure that CAN2-3 and CAN 4-5 loopbacks are enabled and UART1 configuration is set.
![can_eth_routing](images/mb_configuration.png "Mainboard configuration"){width=80%}

![can_eth_routing](images/uart_configuration.png "Mainboard configuration"){width=80%}

## Module Configuration Notes ##

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2x MCUs hardware user manual or by the hardware specification of the motor used and the actual situation when running the sample application.

## Python script usage ##

Install scapy using

```console
pip install scapy
```
Open [board_cfg.py](./scripts/board_cfg.py) change the IFACE to the Ethernet Interface connected to board

```python
IFACE = "Ethernet 6" # Change this to your network interface name
```

Run

```console
python can_eth_routing_example.py
```

Select mode to run

```console
Select mode to run (1: Transmit only, 2 Receive only, 3 Transmit and receive, 0 to exit) ...
```

## API Usage ##

The table below lists the CAN-ETH Routing API used at the application layer by this example project.

| API Name                       | Usage                                                 |
| ------------------------------ | ----------------------------------------------------- |
| RM_CAN_ETH_ROUTING_Open        | This API is used to initialize the driver.             |
| RM_CAN_ETH_ROUTING_Close       | This API is used to close the driver.                  |

## Verifying operation ##

### Hardware Connections ###

- Attach the Ethernet extension board to CN22 on the Common Mainboard.
- Connect the laptop to the Ethernet extension board using an RJ45 Ethernet cable.
- Connect the laptop to the common mainboard using a USB Type-C cable.

### Result ###
Below is the result when running this example.
Log from UART terminal

![uart_log](images/uart_log.png "Log from terminal"){width=80%}

Log from script

![script_log](images/script_log.png "Log from script"){width=80%}
