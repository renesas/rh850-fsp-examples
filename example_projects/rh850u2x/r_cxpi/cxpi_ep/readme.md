# Introduction #

This example code demonstrates the communication procedure between Master and Slave nodes using a Normal Frame

**Note**: The software in this application is intended for reference purposes only, and Renesas Electronics Corporation does not guarantee its operation. Please evaluate thoroughly in a suitable environment before use.

## Required Resources

To build and run the CXPI example project, the following resources are needed.

### Hardware

- Renesas RH850 U2A16 MCU (R7F702300BEBBC-C)
- CXPI Transceiver: BD41003FJ-C
- Click board: Mikroe CXPI Click
- Piggyback Board: Y-RH850-U2A-516PIN-PB-T1-V1
- Main board: Y-COMMON-MB-T1-V1
- E2 debugger

### Software

- FSP version **v1.1.0** or later.
- e2studio **2026-10.1** or later.
- Compiler **CCRH v2.08.00**.

## FSP Modules Used
List all the modules that are used in this example project Refer to the FSP User Manual for further details on each module listed below.

| Module Name | Usage | Searchable keyword |
|:----------------------|:--------------|:-------------|
| r_cxpi | The CXPI driver in the Renesas FSP is used to control the CXPI peripheral for transmitting and receiving messages | CXPI |
| r_ioport | Pin configuration and initialization | IOPORT |

## Main Features Demonstrated

- **Initialization and Configuration**: Use the _open_ API (maps to _R_CXPI_Open_) to initialize and configure the CXPI instance.
- **Wake**: Use the _wake_ API (maps to _R_CXPI_Wake_) to switch the CXPI operating mode from Sleep to Normal mode
- **Data transmission**: Use the _write_ API (maps to _R_CXPI_Write_) to transmit data between two nodes.
- **Data reception**: Use the _read_ API (maps to _R_CXPI_Read_) to prepare the buffer to receive data.
- **Reset CXPI**: Use the _close_ API (maps to _R_CXPI_Close_) to force a reset after which the CXPI instance switches from Normal to Initializing mode.

## Project Notes

### Pin connection

| Transceiver 1 | Transceiver 2   | MCU | Piggy Pin |
|:----------------------:|:--------------:|:-------------:|:-------------:|
| TX | - | CXP10RX (Master) | CN13 - C14 |
| RX | - | CXP10TX (Master) | CN13 - A13 |
| - | TX | CXP11RX (Slave) | CN15 - C27 |
| - | RX | CXP11TX (Slave) | CN15 - A30 |
| BUS | BUS | - | - |
| BAT | BAT | 12V | - |
| 3V3 | 3V3 | 3V3 | - |
| GND | GND | GND | - |


### Module Configuration Notes

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen based on the Renesas RH850/U2A-EVA Group hardware user manual, the CXPI hardware specification, and the actual conditions when running the sample application.

<table>
  <tr>
    <th>Node</th>
    <th>Parameter</th>
    <th>Configuration</th>
  </tr>
  <tr>
    <td rowspan="7">Master</td>
    <td>General -> Name</td>
    <td>g_master</td>
  </tr>
  <tr><td>Channel</td><td>0</td></tr>
  <tr><td>Node</td><td>Master</td></tr>
  <tr><td>Transfer Mode</td><td>NRZ UART format</td></tr>
  <tr><td>Access Method</td><td>Polling Method</td></tr>
  <tr><td>Received ID -> Frame ID</td><td>0x1A</td></tr>
  <tr><td>Interrupts -> Callback</td><td>r_cxpi_master_callback</td></tr>

  <tr>
    <td rowspan="7">Slave</td>
    <td>General -> Name</td>
    <td>g_slave</td>
  </tr>
  <tr><td>Channel</td><td>1</td></tr>
  <tr><td>Node</td><td>Slave</td></tr>
  <tr><td>Transfer Mode</td><td>NRZ UART format</td></tr>
  <tr><td>Access Method</td><td>Polling Method</td></tr>
  <tr><td>Received ID -> Frame ID</td><td>0x1A</td></tr>
  <tr><td>Interrupts -> Callback</td><td>r_cxpi_slave_callback</td></tr>
</table>


### API Usage

The table below lists the CXPI API used in this example project.

| Common API name | Corresponding Instance API | Usage |
|:----------------------|:--------------|:-------------|
| open | R_CXPI_Open | Initialize and configure the CXPI instance |
| wake | R_CXPI_Wake | Switch the CXPI operating mode from Sleep to Normal mode |
| write | R_CXPI_Write | Transmit data between two nodes |
| read | R_CXPI_Read | Prepare the buffer to receive data |
| close | R_CXPI_Close | Force a reset to the CXPI instance |

### Running the Example ###

- **Step 1**:Set up hardware connections as described above
- **Step 2**: Flash the project to the RH850 U2A16 board
- **Step 3**: The example will automatically run and perform the following sequence

     1. Initialize and configure the Master and Slave nodes based on the flow configuration parameters.
     2. Wake up the Master and Slave nodes to switch them to Normal mode.
     3. The Master node transmits an ID frame to the Slave node.
     4. After the Slave node successfully receives the ID frame and it matches the Slave’s expected ID, the Slave responses with a data frame to the Master.

        - Add the breakpoint at this to verify.

          <img src="images/check_point.png" alt="cxpi ep" width="800"/>

     5. The Master’s RX buffer will store the data successfully transmitted by the Slave.
        ![cxpi ep](images/rx_buff.png)
     6. After successful communication, both the Master and Slave reset and return from Normal mode to Initializing mode.
