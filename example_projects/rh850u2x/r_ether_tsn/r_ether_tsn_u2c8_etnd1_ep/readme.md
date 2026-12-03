# Introduction

This example code demonstrates Ethernet TSN (ETND1) and gPTP functionality on the Renesas RH850 U2C8 microcontroller.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations.
<br>Please use this after carrying out a thorough evaluation in a suitable environment.

## Required Resources

To build and run the ETND1 and gPTP example project, the following resources are needed.

### Hardware

* Renesas RH850 U2C8 MCU (R7F702600AFABB-C)
* PHY Extension Board for SGMII Support
* Piggyback Board: Y-RH850-U2C-292PIN-PB-T1-V1
* Main board: Y-COMMON-MB-T1-V1
* MATEnet cable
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

| Module | Usage | Searchable Keyword |
| - | - | - |
| r_ether_tsn | The Ethernet driver module in the Renesas FSP (Flexible Software Package) is designed to support SGMII Ethernet at 1 Gbps. <br>and Time-Sensitive Networking (TSN) features on certain Renesas FSP microcontrollers. | Networking         |
| r_ether_phy | PHY (Physical Layer) interface driver in the Renesas Flexible Software Package (FSP).<br>It provides an abstraction layer to configure and control external Ethernet PHY chips.               | Networking         |
| r_gptp      | gPTP (Generalized Precision Time Protocol) timer is a module developed by Renesas Electronics Ltd.<br>The gPTP timer enables accurate synchronization of the clock in the control system.     | Networking         |

## Module Configuration Notes

+ This section describes FSP Configurator properties which are important or different than those selected by default.

+ These values are determined by referring to the Renesas RH850 U2C8 MCU hardware user manual, the hardware specifications of the Ethernet TSN device, and the actual conditions observed during execution of the sample application.

+ To ensure smooth operation, open the Pins tab and set all related pins to Disabled before proceeding.<br>
![preprocess_pins_config](images/Preprocess_Pins_Config.png)


- Add stack.<br>
![ether_tsn_add_stack](images/Add_Stack.png)
<br>
- Configuration of Ethernet-TSN, Ethernet-PHY, GPTP Stack.<br>
![ether_tsn_config_stack](images/Config_TSN_Stack.png)
![ether_phy_config_stack](images/Config_PHY_Stack.png)
![ether_gptp_add_stack](images/Add_GPTP_Stack.png)
<br>
- Configuration of Pins.<br>
![ether_tsn_config_pins](images/Config_Pins.png)
![ether_tsn_config_reset_pins](images/Config_Reset_Pins.png)

| Module                     | Parameter                                        |  Default Value    |    Used Value             |
| -------------------------- | -------------------------------------------------|------------------ |---------------------------|
| Ethernet TSN (r_ether_tsn) | Common > Parameter Checking	                    |Default (BSP)      |Enable                     |
| Ethernet TSN (r_ether_tsn) | Genenal > Channel                                |0                  |1                          |
| Ethernet TSN (r_ether_tsn) | Genenal > Network speed	1Gbps                   |100Mbps            |1Gbps                      |
| Ethernet TSN (r_ether_tsn) | Genenal > Ethernet PHY Interface                 |MII/RMII           |SGMII                      |
| Ethernet TSN (r_ether_tsn) | Buffers > Header Added                           |Disable            |Enable                     |
| Ethernet TSN (r_ether_tsn) | Buffers > Header Added > MAC address destination |00:00:00:00:00:00  |74:90:50:FF:FF:FF          |
| Ethernet TSN (r_ether_tsn) | Interrupts > Callback                            |NULL               |example_callback           |
| Ethernet PHY (r_ether_phy) | Common > User Own Target	                        |Disabled           |Enabled                    |
| Ethernet PHY (r_ether_phy) | PHY-LSI Address	                                |31                 |0                          |
| Ethernet PHY (r_ether_phy) | PHY LSI type	                                    |LAN8700            |User own PHY               |
| Ethernet PHY (r_ether_phy) | Port Custom Init Function                        |NULL               |ether_phy_1Gbps_initialize |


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

### Operation

Users may refer to the r_ether_tsn_ep Example Project for further reference.