# CAN Transport Sample Program for Renesas U2x MCU

## Introduction

This example code describes the sample program for **CAN Transport middleware** (implementing ISO 15765-2:2016, DoCAN Transport Protocol) using **CANFD Renesas U2x microcontroller**.

The demo verifies transmission and reception of a **multi-frame (segmented) CAN FD payload** in internal loopback mode, exercising the transport-layer segmentation and reassembly logic without physical bus connection.

> **Note**: The targeted software for this application is only to be used as reference purposes only.
> Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out a thorough evaluation in a suitable environment.

---

## Use Case Description

This example demonstrates the following flow:

- Operate the CAN channel in **internal loopback mode**, so that transmitted frames are looped back internally without requiring an external CAN bus.
- Transmit **1 segmented message** with payload length = 4095 bytes from **Connection 0** to **Connection 1**.
- Because 4095 bytes exceeds a single frame, the message is segmented into a FirstFrame (FF) + multiple ConsecutiveFrames (CF), regulated by FlowControl (FC) from the receiver.
- The value 4095 is chosen as the maximum FF_DL that fits the standard 12-bit FF length encoding (non-escape sequence); lengths above 4095 would require the 32-bit escape sequence.
- The transport protocol **main function** is driven periodically by an **OSTM timer configured at 1 ms**, which schedules the segmentation/reassembly and flow-control state machine.
- After transmission completes, the received data is read back and verified byte-for-byte against the transmitted buffer to confirm data integrity.

**Goals:**
- Verify transmission and reception of multi-frame CAN FD payloads.
- Verify successful segmentation, reassembly, and data integrity without transport protocol errors.
- Confirm the 1 ms periodic scheduler timer correctly drives CAN Transport protocol processing.

---

## Required Resources

To build and run the CAN Transport example project, the following resources are needed.

### Hardware
- Renesas RH850 U2C8 MCUs (R7F702600AFABB-C)
- Piggyback Board: Y-RH850-U2C-292PIN-PB-T1-V1
- E2 debugger

### Software

- FSP version **v1.1.0** or later.
- e2studio **2026-10.1** or later.
- Compiler **CCRH v2.08.00**.

---

## FSP Modules Used

| Module Name       | Usage                                                              | Keyword      |
|-------------------|--------------------------------------------------------------------|--------------|
| rm_can_transport  | CAN Transport Protocol (ISO 15765-2) segmentation / reassembly     | Connectivity |
| r_canfd           | CAN FD data link layer driver (frame Tx/Rx)                        | Connectivity |
| r_ostm            | Timer to drive the can transport **main function**                 | Timers       |

---

## Module Configuration Notes

### rm_can_transport (g_can_transport0 CAN Transport Protocol)

| Module           | Parameter                              | Value                          |
|------------------|----------------------------------------|--------------------------------|
| rm_can_transport | CANTP Driver > CAN Type                | CAN-FD                         |
| rm_can_transport | CANTP Driver > Max DLC                 | 8                              |
| rm_can_transport | CANTP Connection > Name                | g_connections0_cfg             |
| rm_can_transport | Callback                               | can_transport_example_callback |

#### CANTP Connection > Connection 0 (Sender)

| Parameter                       | Value             |
|---------------------------------|-------------------|
| Enable                          | Enabled           |
| Connection ID                   | 0                 |
| Communication Type              | Physical          |
| Direction                       | Transmit          |
| Addressing Mode                 | Normal            |
| Rx CAN ID                       | 0x700             |
| Tx CAN ID                       | 0x7FF             |
| Flow Control TX CAN ID          | 0x700             |
| Flow Control RX CAN ID          | 0x7FF             |
| Use Extended CAN ID             | Disabled          |
| Max Payload Length              | 4095              |
| Accept Functional Request       | Disabled          |
| Reject Unexpected CAN ID        | Enabled           |
| Consumer Ready Callback         | NULL              |
| Flow Control > Block Size (BS)  | 8                 |
| Flow Control > STmin            | 0x0A              |
| Flow Control > STmin Format     | ISO               |
| Flow Control > N_WFTmax         | 0                 |
| Timeout > N_As                  | 1000              |
| Timeout > N_Ar                  | 1000              |
| Timeout > N_Bs                  | 1000              |
| Timeout > N_Cr                  | 1000              |
| Timeout > N_Br                  | 0                 |
| Timeout > Timeout Unit          | Milliseconds      |
| Buffer > Transmit Buffer        | FIFO-base Queue 0 |
| Buffer > Receive Buffer Size    | 4095              |
| Buffer > RX Buffer Mode         | Non-Streaming     |
| Buffer > Allow Buffer Overwrite | Disabled          |

#### CANTP Connection > Connection 1 (Receiver)

| Parameter                       | Value             |
|---------------------------------|-------------------|
| Enable                          | Enabled           |
| Connection ID                   | 1                 |
| Communication Type              | Physical          |
| Direction                       | Receive           |
| Addressing Mode                 | Normal            |
| Rx CAN ID                       | 0x7FF             |
| Tx CAN ID                       | 0x700             |
| Flow Control TX CAN ID          | 0x7FF             |
| Flow Control RX CAN ID          | 0x700             |
| Use Extended CAN ID             | Disabled          |
| Enable Segmentation             | Disabled          |
| Max Payload Length              | 4095              |
| Accept Functional Request       | Disabled          |
| Reject Unexpected CAN ID        | Enabled           |
| Consumer Ready Callback         | NULL              |
| Flow Control > Block Size (BS)  | 8                 |
| Flow Control > STmin            | 0x0A              |
| Flow Control > STmin Format     | ISO               |
| Flow Control > N_WFTmax         | 0                 |
| Timeout > N_As                  | 1000              |
| Timeout > N_Ar                  | 1000              |
| Timeout > N_Bs                  | 1000              |
| Timeout > N_Cr                  | 1000              |
| Timeout > N_Br                  | 0                 |
| Timeout > Timeout Unit          | Milliseconds      |
| Buffer > Transmit Buffer        | FIFO-base Queue 0 |
| Buffer > Receive Buffer Size    | 4095              |
| Buffer > RX Buffer Mode         | Non-Streaming     |
| Buffer > Allow Buffer Overwrite | Disabled          |

> **Note on addressing pairing**: The Tx/Rx CAN IDs of Connection 0 (Tx=0x7FF, Rx=0x700) are mirrored by Connection 1 (Rx=0x7FF, Tx=0x700). This crossed mapping lets Connection 0 (sender) and Connection 1 (receiver) form a physical 1:1 addressing path so that data frames from the sender and FlowControl frames from the receiver reach each other in internal loopback mode.

### r_canfd (g_canfd0 CANFD Driver)

| Module  | Parameter                                | Value                     |
|---------|------------------------------------------|---------------------------|
| r_canfd | Interrupts > Communication status ORed interrupt | ORed 0            |
| r_canfd | Filter List Array                        | cantp_afl                 |
| r_canfd | Pins > CAN0RX                            | P02_0                     |
| r_canfd | Pins > CAN0TX                            | P02_2                     |

### r_canfd Unit 0 Config (g_canfd_unit0_cfg)

#### Reception > FIFOs > FIFO 0

| Parameter           | Value          |
|---------------------|----------------|
| Enable              | Enabled        |
| Interrupt Mode      | Every Frame    |
| Interrupt Threshold | 1/2 full       |
| Payload Size        | 8 bytes        |
| Depth               | 16 stages      |
| Callback channel    | CANFD channel 0|

#### Common FIFOs > Channel 0 > FIFO 0

| Parameter                    | Value                                            |
|------------------------------|--------------------------------------------------|
| Enable                       | Enabled                                          |
| Receive Interrupt Enable     | Disabled                                         |
| Transmit Interrupt Enable    | Enabled                                          |
| Mode                         | Transmit mode                                    |
| Interrupt Selection          | Threshold value in receive mode. Empty in transmit mode |
| Receive Interrupt Threshold  | 1/2 full                                         |
| Payload Size                 | 8 bytes                                          |
| Depth                        | 16 stages                                        |
| Transmit Message Buffer Link | 0                                                |
| Interval Timer Clock Select  | Reference Clock                                  |
| Transmit Interval            | 0                                                |

### r_ostm (g_timer0 Timer Driver on r_ostm)

| Module | Parameter                    | Value                                        |
|--------|------------------------------|----------------------------------------------|
| r_ostm | Period                       | 1 ms (periodic)                              |
| r_ostm | Callback                     | can_transport_example_tick_schedule_callback |
| r_ostm | OSTM Interrupt Priority      | Priority 12                                  |

---

## Function Usage

| Function Name                              | Description                                                                              |
|--------------------------------------------|------------------------------------------------------------------------------------------|
| can_transport_example_open                 | Open the CAN Transport module, set the callback, open the OSTM timer  |
| can_transport_example_write                | Switch to internal loopback mode, fill the 4095-byte payload, transmit from Connection 0 |
| can_transport_example_read                 | Read the reassembled message received on Connection 1 and verify data integrity          |
| can_transport_example_close                | Close the CAN Transport module and the timer                                             |

---

## Verifying Operation

### Operation Example Project

#### Step-by-step Instructions:

1. **Generate the project**

   Double-click `configuration.xml` to open the **FSP Configuration** editor, click **Generate Project Content** in the top-right corner to generate the FSP source files based on the configuration.

   <img src="images/rm_can_transport_generate_project.png" alt="Generate Project" width="1000">

2. **Build the project**

   Right click the imported project and select **Build**.

   <img src="images/rm_can_transport_build_project_1.png" alt="Build Project" width="500">

3. **Check build result**

   If the build is successful, the console will display as below:

   <img src="images/rm_can_transport_build_project_2.png" alt="Build Result" width="1000">

4. **Start debugger**

   The debug screen will initially display as below after Start debug:

   <img src="images/rm_can_transport_start_debugger.png" alt="Start Debugger" width="500">

5. **CAN Transport Open Successfully**

   Debug runs into `can_transport_example_open()`; the returned `err` is `FSP_SUCCESS`, indicating the CAN Transport module and the OSTM timer are opened successfully:

   <img src="images/rm_can_transport_open_checkpoint.png" alt="Open Success" width="1000">

6. **Write transmit message**

   When the debugger reaches this point, the channel is set to **internal loopback mode**, the 4095-byte payload is prepared, and the segmented message is transmitted from Connection 0. No errors should appear:

   <img src="images/rm_can_transport_write.png" alt="Write Message" width="1000">

7. **Message transmitted / received**

   After passing `can_transport_example_write()`, the driver runs the segmentation (FF + CFs) with FlowControl handling. On completion there is **1 Tx complete** (Connection 0) and **1 Rx complete** (Connection 1):
   - `g_can_transport_tx_complete_cnt[CONNECTION_ID_0] == 1`
   - `g_can_transport_rx_complete_cnt[CONNECTION_ID_1] == 1`

   <img src="images/rm_can_transport_transmit_complete_checkpoint.png" alt="Transmit Complete" width="1000">

8. **Read received buffer**

   `can_transport_example_read()` reads the reassembled 4095-byte message from Connection 1; the `memcmp` confirms the received data matches the transmitted data exactly:

   <img src="images/rm_can_transport_read_buffer_checkpoint.png" alt="Read Message" width="1000">

9. **Close driver without error**

   Close the driver and timer after all checks pass:

   <img src="images/rm_can_transport_no_error_and_close.png" alt="Close Success" width="1000">

---
