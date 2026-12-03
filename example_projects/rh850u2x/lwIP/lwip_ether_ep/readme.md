# Introduction #

This example code describes the sample program for LwIP Ethernet middleware using Ethernet TSN Renesas U2x microcontroller.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the LwIP Ethernet example project, the following resources are needed.

### Hardware ###

* Renesas RH850 U2B10 MCU (R7F70254*FABG-C)
* Extension board for PHY LAN8700 (Y-RH850-100BASE-TX-LAN8700)
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
* Main board: Y-COMMON-MB-T1-V1
* RJ45 cable
* E2 debugger
* USB cable
* Connection wires

### Software ###

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.

## Related Collateral References ##

Please refer to the   [lwIP documentation](https://www.nongnu.org/lwip) for further details.

# Project Notes #

## Sample Application Block Diagram ##

  <img src="images/lwip_ether_block_diagram.png" alt="Ethernet block diagram" width="1000">
<p align="center">
  Figure 1: LwIP Ethernet block diagram
</p>


## FSP Modules Used ##

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name               | Usage                                                                                                                                                                                                                                                                                                                          | Searchable Keyword |
| ------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ | ------------------ |
| rm_lwip_ether       | lwIP (Lightweight IP) is a small, open-source TCP/IP protocol stack designed for embedded systems with limited resources (RAM, ROM, CPU). It allows microcontrollers and small devices to connect to a network and communicate using standard internet protocols like TCP, UDP, IP, DHCP, DNS, and HTTP.                                                                                                                                              | Network              |
| rm_lwip_sys_baremetal | The lwIP Bare-Metal Porting Layer is the interface glue that allows the lwIP TCP/IP stack to run on a bare-metal system — that is, without an RTOS (Real-Time Operating System). | Network              |
| r_ether_tsn       | Renesas FSP (Flexible Software Package) Ethernet driver module designed to support standard Ethernet and Time-Sensitive Networking (TSN) features on certain Renesas FSP microcontrollers.                                                                                | Network              |
| r_ether_phy        | PHY (Physical Layer) interface driver in the Renesas Flexible Software Package (FSP). It provides an abstraction layer to configure and control external Ethernet PHY chips.               | Network   |
| r_ostm        | OS Timer (OSTM) driver in the Renesas FSP used to control the OS Timer peripheral. This timer can be used for lwip sys bare metal.               | Timer   |

## Module Configuration Notes ##

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2x MCUs hardware user manual or by the hardware specification of the LwIP used and the actual situation when running the sample application.

| Module                                                                      | Parameter                                                                                                                        | Default Value             | Used Value                              |
| --------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------- | :-----------------------: | :-------------------------------------: |
| LwIP (rm_lwip_ether)                              | Common > Infrastructure > Timers -> Timer custom                                                                                              | Disable                       | Enable                                     |
| Ethernet TSN (r_ether_tsn)                              | Common > Update address phys for muticast                                                                                              | Disable                       | Enable                                     |
| Ethernet TSN (r_ether_tsn)                              | Filters > Multicast Mode                                                                                               | Disable                    | Enable                                  |
| Ethernet TSN (r_ether_tsn)                              | Filters > Broadcast Mode                                                                                               | Disable                    | Enable                                  |


## API Usage ##

The table below lists the LwIP API used at the application layer by this example project.

| API Name                       | Usage                                                 |
| ------------------------------ | ----------------------------------------------------- |
| lwip_init                      | Initialize all modules in NO_SYS mode.                |
| netif_add                      | Add a network interface to the list of lwIP netif     |
| netif_set_default              | Set netif as default.                      |
| netif_set_up                   | Bring an interface up, available for processing traffic. |
| netif_set_link_up              | Called by a driver when its link goes up. |
| etharp_request                 | Send an ARP request packet asking for ipaddr.  |
| sys_check_timeouts             | Handle timeouts for NO_SYS==1.        |
| tcp_bind                       | Binds the connection to a local port number and IP address.       |
| tcp_listen                     | Set the state of the connection to be LISTEN.             |
| tcp_accept                     | Specifying the function called when LISTENing connection has been connected to another host.    |
| tcp_close                      | Close TCP client..             |
| netif_remove                   | Close netif client.    |

## Verifying operation ##

### Hardware Connections ###

Require a RH850 MCU and an Extension board for PHY LAN8700, RJ45 cable, E2 debugger to run the project.

Connection need follow Figure 1: LwIP Ethernet block diagram

Pin config for Ethernet TSN:
This module uses ETHER_TSN use pin:


| Description  | Pin | Operation | Remark|
| -------------- | ------------ |------------ |------------ |
| Transmit clock input |ETH0_MII_TX_CLK| MII|-|
| MII transmit data output |ETH0_MII_TXD| MII|-|
| MII transmit data enable output |ETH0_MII_TX_EN| MII|-|
| MII transmit error output |ETH0_MII_TX_ER| MII|-|
| MII receive clock Input |ETH0_MII_RX_CLK| MII|-|
| MII receive data Input |ETH0_MII_RXD| MII|-|
| MII receive data valid Input |ETH0_MII_RX_DV| MII|-|
| MII receive error Input |ETH0_MII_RX_ER| MII|-|
| PHY management data clock Output |ETH0_MDC| MII|-|
| PHY management data input output Input/Output |ETH0_MDIO| MII|Need config Port IP Control: Peripheral Direct Control|
| PHY Reset Pin |ETH0_RESET| MII|Output mode (Initial High)|


### Operation ###

Below images showcases the example output on WireShark

ARP transmission:
+  Check ARP packet on WireShark
+  If the host IP is correct, a reply ARP will be sent back to Ethernet

Call etharp_request api to request address of IP target_ip:

+ target_ip: 169.254.238.0

![ep_run_arp](images/lwip_ether_arp_1.png "ARP")


If ARP packet is transmited completed, Host PC can observe packet on Wireshark and Transmit back an ARP with physical address.

![ep_run_arp](images/lwip_ether_arp_2.png "ARP")

LwIP can check ARP received by stats value lwip_stats.etharp.recv in LwIP library.

User can also transmit an ARP packet from Host PC to get physical address of ethernet in LwIP.

ICMP ping and reply:

+ Host PC prepare an ICMP packet to transmit to Netif ip address:

![ep_run_icmp](images/lwip_ether_icmp_1.png "ICMP")

+ Check on Wireshark if ICMP packet is transmit OK:

![ep_run_icmp](images/lwip_ether_icmp_2.png "ICMP")

+ LwIP will received and trasmit back ICMP packet.

![ep_run_icmp](images/lwip_ether_icmp_3.png "ICMP")

Can check status on stats value lwip_stats.icmp.recv with while loop, if ICMP received on LwIP lwip_stats.icmp.recv increase by 1.

TCP handshake competed and receive then transmit back TCP frame:

 Host PC prepare to send follow Three-Way Handshake:
+  Step 1: Send SYN packet (Host to LwIP)
+  Step 2: SYN-ACK (synchronize + acknowledge) (LwIP to Host). This will automatically send from LwIP.
+  Step 3: ACK (acknowledge) (Host to LwIP)


![ep_run_tcp](images/lwip_ether_tcp_1.png "TCP")

+  After preparation for Three-Way Handshake, Host can transmit TCP packet to LwIP

![ep_run_tcp](images/lwip_ether_tcp_2.png "TCP")


### Test tool for the host PC ###

The folder `tools` contains a small GUI tool that sends the test frames from the host PC to the board
(`ep_test_gui.py`, started with `run_ep_test_gui.bat`).

![ep_test_gui](images/ep_test_gui.png "EP test tool")

Requirements on the host PC:

+ Windows with Python 3 (including tkinter).
+ The Python module scapy: `python -m pip install scapy`.
+ Npcap (https://npcap.com), needed by scapy to send and receive raw frames.
+ Run `run_ep_test_gui.bat` as administrator, so that the tool can send raw frames.

How to use:

1. Connect the host PC to the board and set the IP address of the host PC in the same network as the board
   (for example 192.168.10.1, netmask 255.255.255.0). The IP address of the board is 192.168.10.19.
2. Start the application on the board.
3. Start the tool with `tools/run_ep_test_gui.bat`.
4. Destination address (board): keep the default `192.168.10.19`.
5. PC interface: select the network adapter connected to the board. The list is refreshed every second.
   The line "Source address (PC)" shows the IP address and the MAC address of the selected adapter.
6. TCP port: `5000` (the port the application listens on, `tcp_bind` in `hal_entry.c`).
7. Press the buttons in this order. The result of each button is shown in the log area:

| Step | Button    | What the tool does                                                | Expected result in the log                         |
| ---- | --------- | ----------------------------------------------------------------- | -------------------------------------------------- |
| 1    | SEND_ARP  | Sends an ARP request for the board address.                       | `ARP reply: 192.168.10.19 is at 74:90:50:00:00:00` |
| 2    | SEND_ICMP | Resolves the MAC address of the board, then sends a ping.         | `ICMP echo reply from 192.168.10.19`               |
| 3    | SEND_TCP  | Opens a TCP connection to the port 5000 and sends a text.         | `TCP echo OK: b'Hello TCP echo'`                   |

Notes:

+ The application follows the same order: it waits for an ARP frame, then for a ping, then it starts to listen on the TCP port.
  Press SEND_ARP and SEND_ICMP before SEND_TCP.
+ The application ends after the first TCP data: it echoes the data, closes the TCP port and removes the network interface.
  The board then no longer answers, and the TCP connection ends with a `RST`. Reset the board to test again.
+ SEND_IGMP and SEND_UDP are not used by this application.
+ If SEND_ARP or SEND_ICMP shows no reply, check the selected adapter and the IP address of the host PC, and check that the
  Windows firewall allows ICMP.
+ The frames can be checked with Wireshark, for example with the display filter
  `ip.addr == 192.168.10.19 || arp || eth.addr == 74:90:50:00:00:00`.
