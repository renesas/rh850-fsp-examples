# PSI5S (Peripheral Sensor Interface with Serial) Documentation #
## Introduction ##

This document describes how to use PSI5S (Peripheral Sensor Interface with Serial) on Renesas RH850 MCUs. It includes configuration details, hardware connections, API usage, and example code based on the provided configuration and source files.

**Note**: The software is intended for reference purposes only. Renesas Electronics Corporation does not guarantee its operation. Please evaluate thoroughly in your environment before use.

#### Required Resources ####

To build and run the BSP example project, the following resources are needed.

###### Hardware ######

* Renesas RH850 U2B10 MCU (e.g., R7F70254xAFABG-C)
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1.
* E2 debugger
* Wires to connect TX, RX and CLK output pins.
* Logic analyzer

###### Software ######

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.

#### Related Collateral References ####
PSI5S implements a peripheral sensor interface compliant with PSI5 Version 2.2 via the external transceiver.

Please refer to the [PSI5 Specifications](https://www.psi5.org/specification/download-psi-v2-2/download-psi5-v2-2.html) for further details.

## Project Notes ##

#### FSP Modules Used ####

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

| Module Name |	                Function                |	Searchable Keyword |
| ----------- | --------------------------------------- | ------------------ |
| r_psi5s     |	Peripheral Sensor Interface with Serial |	PSI5S              |
| r_ioport    |	I/O pin configuration	                  | IOPORT             |

#### Module Configuration Notes ####

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 MCUs hardware user manual or by the hardware specification of the BSP used and the actual situation when running the sample application.

Table: Module Configuration

|      Module     |                                   Parameter                                  |      Default Value      |         Used Value        |
|---------------- | -----------------------------------------------------------------------------|------------------------ | ------------------------- |
| PSI5S (r_psi5s) | General > CLK Output                                                         | Disabled                | Enabled                   |
| PSI5S (r_psi5s) | General > Tx parity                                                          | Disabled                | Enabled                   |
| PSI5S (r_psi5s) | General > Rx parity                                                          | Disabled                | Enabled                   |
| PSI5S (r_psi5s) | Baud > Baud rate                                                             | 4000000                 | 4000000                   |
| PSI5S (r_psi5s) | Channel 0 > Enable                                                           | Channel disable         | Channel enable            |
| PSI5S (r_psi5s) | Channel 0 > Frame Reception Setting > Frame 1 packet Setting > packet number | Frame 1 data is ignored | Packet number is set to 4 |
| PSI5S (r_psi5s) | Channel 1 > Enable                                                           | Channel disable         | Channel enable            |
| PSI5S (r_psi5s) | Channel 1 > Command Data Setting > Alternate transport ChID                  | 0x0                     | 0x1                       |
| PSI5S (r_psi5s) | Channel 0 > Frame Reception Setting > Synchronous mode select                | Asynchronous mode       | Synchronous mode          |


#### API Usage ####

The table below lists the BSP API used at the application layer by this example project.

|      API Name     	|                                   Function                                        |
| ------------------- | --------------------------------------------------------------------------------- |
| R_PSI5S_Open	      | Open the PSI5S driver                                                             |
| R_PSI5S_Close	      | Close PSI5S driver                                                                |
| R_PSI5S_Start       |	start PSI5S driver                                                                |
| R_PSI5S_Stop        |	stop PSI5S driver                                                                 |
| R_PSI5S_Write	      | Transmitting channel data                                                         |
| R_PSI5S_Read	      | Get mailbox data                                                                  |
| R_PSI5S_CallbackSet |	Specify callback function and optional context pointer and working memory pointer |

#### Verifying operation ####

###### Hardware Connections ######

|                Piggyback Board             ||| <----> |      Logic analyzer      |
| ---------------- | ------ | ---------------- |--------|--------------------------|
| PSI5S TX (P00_4) | <----> | PSI5S RX (P00_3) | <----> | Logic analyzer channel 0 |
|                  |        | PSI5S CLK (P02_6)| <----> | Logic analyzer channel 1 |

- Require a RH850 MCUs, E2 debugger to run the project.
- Physical setup: Connect the PSI5S TX, RX, and CLK pins to the logic analyzer using appropriate wires.

###### Execute Example Project ######

Follow below steps to execute this sample program to e2studio:

**Step 01:** After importing project, structure of project:

![psi5s_example_structure_file.png](images/psi5s_example_structure_file.png "Structure Folder of Sample Application Project")

**Step 02:** Generate the source file from the FSP package

**Step 03:** Build project.

**Step 04:** Check Build result without 0 error and 0 warning.


###### Operation ######

The operation of example application. This project provides two examples:

**Example 1:** An example of transmitting a PSI5S command frame and receiving the corresponding response data.
The transmit (TX) output is physically connected to the receive (RX) input.
The example uses a user-defined callback to notify transmit completion and data reception events.

**Step 01:** Prepare PSI5S command data

Create transmit payload (p_tx_data) and fill a psi5s_tx_info_t structure.
Define command ID, channel ID, sensor address, data length, payload pointer.
This information describes the PSI5S command frame to be transmitted.


**Step 02:** Open PSI5S module

Call R_PSI5S_Open() to initialize the PSI5S peripheral with the configuration g_psi5s0_cfg.
Allocate internal resources and prepare the hardware for operation.


**Step 03:** Register PSI5S callback

Call R_PSI5S_CallbackSet() to register user_psi5s_callback.
The callback is used to handle PSI5S events such as receive completion and to update status flags.


**Step 04:** Start PSI5S operation

Call R_PSI5S_Start() to start PSI5S communication.
Enable protocol timing, synchronization, and channel logic.


**Step 05:** Transmit PSI5S command

Call R_PSI5S_Write() to send the PSI5S command frame on PSI5S_CHANNEL_0.
Use the prepared psi5s_tx_info_t to format and transmit the command data.
Transmission is handled asynchronously by the PSI5S hardware.


**Step 06:** Wait for receive completion

Poll psi5s0_rx_flag until it is set by the PSI5S callback.
This indicates that a response frame has been received from the sensor.


**Step 07:** Validate received data

- Check the received mailbox data (p_mailbox_data) to ensure the expected response is received.
- Verify the received mailbox data new message is "true".

In parallel with software validation, the PSI5S signaling is verified using a logic analyzer connected to the PSI5S TX, RX, and CLK pins.
The logic analyzer capture confirms:

Correct PSI5S frame content

- Observed data sequence on Rx/Tx line matches: 0x00 → 0x28 → 0x02 → 0x9C
- 0x28 corresponds to the expected response byte observed in rx_data.

Clock signal characteristics

- PSI5S clock output frequency: 4 MHz

![send_cmd_result.png](images/send_cmd_result.png "Validate received data")


**Step 08:** Stop PSI5S operation

Call R_PSI5S_Stop() to stop PSI5S communication.
Disable transmission and reception while keeping the module opened.


**Step 09:** Close PSI5S module

Call R_PSI5S_Close() to deinitialize the PSI5S module.
Release all allocated resources.

**Example 2:** An example of transmitting PSI5S ECU-to-sensor (DDSR) data.
The example uses a user-defined callback to notify transmit completion.

**Step 1:** Prepare PSI5S DDSR transmit information

initialize the psi5s_tx_info_t structure, including DDSR transmit data and DDSR transmission type.

**Step 2:** Open PSI5S module

Call R_PSI5S_Open() to initialize the PSI5S module with the predefined configuration and allocate required hardware resources.

**Step 3:** Set PSI5S callback function

Call R_PSI5S_CallbackSet() to register the user callback function for handling PSI5S events such as receive completion and error notification.

**Step 4:** Start PSI5S module operation

Call R_PSI5S_Start() to start the PSI5S communication, enabling synchronization and channel operation.

**Step 5:** Send PSI5S DDSR transmit data

Call R_PSI5S_Write() to transmit the prepared PSI5S DDSR transmit data on channel 1 using the psi5s_tx_info_t structure.

**Step 6:** Wait for DDSR transmit completion event

Wait until the DDSR tx finish flag is set by the PSI5S callback.

![ddsr_tx_finish_flag.png](images/ddsr_tx_finish_flag.png "DDSR transmit completion event")


**Step 7:** Check DDSR transmit data

the PSI5S DDSR signaling is verified using a logic analyzer connected to the PSI5S TX, RX, and CLK pins.
The logic analyzer capture confirms:

Correct Synchronization Pulse

- Correct synchronization pulses are observed, with the measured interval between consecutive sync pulses closely matching the synchronization pulse setting.
Correct PSI5S frame content

Correct PSI5S frame content

- The data observed on the Rx/Tx line matches the configured Command Data settings, DDSR transmit data frame type, and DDSR transmit data value, confirming correct PSI5S frame generation and transmission.

![ddsr_transmit_message.png](images/ddsr_transmit_message.png "DDSR transmit message")

**Step 8:** Stop PSI5S module
Call R_PSI5S_Stop() to stop the PSI5S communication and disable protocol operation.

**Step 9:** Close PSI5S module
Call R_PSI5S_Close() to deinitialize the PSI5S module and release all allocated resources.
