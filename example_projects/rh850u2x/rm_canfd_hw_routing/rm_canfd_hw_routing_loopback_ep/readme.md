# CANFD Hardware Routing Sample Program for Renesas U2x MCU

## Introduction

This example code describes the sample program for **CAN Hardware Routing middleware** using **CANFD Renesas U2x microcontroller**.

> **Note**: The targeted software for this application is only to be used as reference purposes only.
> Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out a thorough evaluation in a suitable environment.

---

## Required Resources

To build and run the CANFD Hardware Routing example project, the following resources are needed.

### Hardware
- Renesas RH850 U2A16 MCU (R7F702300BEBBC-C)
- Common Main board: Y-COMMON-MB-T1-V1
- Piggyback Board: Y-RH850-U2A-516PIN-PB-T1-V1
- E2 debugger
- USB cable

### Software

- FSP version **v1.1.0** or later.
- e2studio **2026-10.1** or later.
- Compiler **CCRH v2.08.00**.

---

## Related Collateral References

---

## Project Notes

### Sample Application Block Diagram

  <img src="images/canfd_hw_routing_block_diagram.png" alt="Can block diagram" width="1000">

In this example, the CANFD frame received on Channel 0 is automatically routed to Channel 1 via hardware, using a routing table configured in the rm_canfd_hw_routing module.
Channel 0 sends the message, and the hardware automatically processes it according to the predefined settings and routes the frame to Channel 1. Once the message is routed to Channel 1, it is read from the corresponding receive buffer. Next, the system calls a function to check the status of CAN Routing to verify whether any critical errors occurred during transmission and reception.

## FSP Modules Used

| Module Name         | Usage                                                                                                                          | Keyword        |
|---------------------|--------------------------------------------------------------------------------------------------------------------------------|----------------|
| rm_canfd_hw_routing | Creates a hardware-based routing table for Renesas CANFD (RSCFD), enabling automatic message routing without CPU intervention. | Connectivity   |
| r_canfd             | Communicates over CAN networks using CAN-FD, with message filtering and buffer options.                                        | Connectivity   |

---

## Module Configuration Notes

| Module                          | Parameter                                                                 | Value                              |
|---------------------------------|---------------------------------------------------------------------------|------------------------------------|
| rm_canfd_hw_routing             | Unit CANFD                                                                | 0                                  |
| rm_canfd_hw_routing             | Routing Rule > Channel 0 > ID > ID To Match Against                       | 0x40                               |
| rm_canfd_hw_routing             | Routing Rule > Channel 0 > ID > In Mirror Mode                            | Rule Target Other                  |
| rm_canfd_hw_routing             | Routing Rule > Channel 0 > ID > Frame Type Mode                           | Data Frame                         |
| rm_canfd_hw_routing             | Routing Rule > Channel 0 > ID > ID Mode                                   | Standard ID (11-bit)               |
| rm_canfd_hw_routing             | Routing Rule > Channel 0 > Mask > ID Mask                                 | 0x00                               |
| rm_canfd_hw_routing             | Routing Rule > Channel 0 > Mask > Match Frame Type                        | No                                 |
| rm_canfd_hw_routing             | Routing Rule > Channel 0 > Mask > Match ID Mode                           | No                                 |
| rm_canfd_hw_routing             | Routing Rule > Channel 0 > Destination > RX Reception                     | RX FIFO 0, Channel 1 Common FIFO/ TX Queue 0 |
| rm_canfd_hw_routing             | Routing Rule > Channel 1 > ID > ID To Match Against                       | 0x40                               |
| rm_canfd_hw_routing             | Routing Rule > Channel 1 > ID > In Mirror Mode                            | Rule Target Other                  |
| rm_canfd_hw_routing             | Routing Rule > Channel 1 > ID > Frame Type Mode                           | Data Frame                         |
| rm_canfd_hw_routing             | Routing Rule > Channel 1 > ID > ID Mode                                   | Standard ID (11-bit)               |
| rm_canfd_hw_routing             | Routing Rule > Channel 1 > Mask > ID Mask                                 | 0x00                               |
| rm_canfd_hw_routing             | Routing Rule > Channel 1 > Mask > Match Frame Type                        | No                                 |
| rm_canfd_hw_routing             | Routing Rule > Channel 1 > Mask > Match ID Mode                           | No                                 |
| rm_canfd_hw_routing             | Routing Rule > Channel 1 > Destination > RX Reception                     | RX FIFO 1                          |
| rm_canfd_hw_routing             | Callback                                                                  | canfd_routing_callback             |
| r_canfd                         | Transmit Messages Buffer Interrupts (Channel 0)                           | Enable                             |
| r_canfd                         | Reception > FIFO 0 > Enable Interrupts                                    | Enabled                            |
| r_canfd                         | Reception > FIFO 0 > Payload Size                                         | 64 bytes                           |
| r_canfd                         | Reception > FIFO 0 > Depth                                                | 64 stages                          |
| r_canfd                         | Reception > FIFO 0 > Callback channel                                     | CANFD channel 0                    |
| r_canfd                         | Reception > FIFO 1 > Enable Interrupts                                    | Enabled                            |
| r_canfd                         | Reception > FIFO 1 > Payload Size                                         | 64 bytes                           |
| r_canfd                         | Reception > FIFO 1 > Depth                                                | 64 stages                          |
| r_canfd                         | Reception > FIFO 1 > Callback channel                                     | CANFD channel 1                    |
| r_canfd                         | Common FIFOs > Channel 1 > FIFO 0 > Enable                                | Enabled                            |
| r_canfd                         | Common FIFOs > Channel 1 > FIFO 0 > Receive Interrupt Enable              | Enabled                            |
| r_canfd                         | Common FIFOs > Channel 1 > FIFO 0 > Mode                                  | Gateway mode                       |
| r_canfd                         | Common FIFOs > Channel 1 > FIFO 0 > Payload Size                          | 64 bytes                           |
| r_canfd                         | Common FIFOs > Channel 1 > FIFO 0 > Depth                                 | 64 stages                          |

---

## Function Usage

| Function Name                   | Description                                      |
|---------------------------------|--------------------------------------------------|
| canfd_hw_routing_example_open   | Initialize CANFD Driver and CANFD HW Routing     |
| canfd_hw_routing_example_write  | Write message to routing message                 |
| canfd_hw_routing_example_read   | Read message routed from CANFD Driver            |
| canfd_hw_routing_example_getinfo| Get driver status after message operations       |
| canfd_hw_routing_example_close  | Close the driver                                 |

---

## Verifying Operation

### Hardware Connections

Required Hardware:
- RH850 U2A16 MCU
- Common Main board: Y-COMMON-MB-T1-V1
- E2 debugger

**Pin Configuration:**

| Name                  | Description         | Remark |
|-----------------------|---------------------|--------|
| CAN0TX                | Transmit channel 0  | P02_7  |
| CAN0RX                | Receive channel 0   | P02_6  |
| CAN1TX                | Transmit Channel 1  | P04_9  |
| CAN1RX                | Receive Channel 1   | P04_10 |

**Main Board Configuration:**

![CANFD Main Board Configuration](images/canfd_hw_routing_config.png)


---

### Operation Example Project

#### Step-by-step Instructions:

1. **Build the project**

    To build the imported project, right click and select build:

    <img src="images/canfd_hw_routing_create_project_1.png" alt="Build Project" width="500">

2. **Check build result**

    If the build is successful, the console will display as below:

    <img src="images/canfd_hw_routing_create_project_2.png" alt="Build Project" width="500">

3. **Start debugger**

    The debug screen will initially display as below after Start debug:

    <img src="images/canfd_hw_routing_start_debugger.png" alt="Start Debugger" width="500">

4. **CAN Routing Open Successfully**

    Debug ran into function canfd_hw_routing_example_open() and err return value is success, open CAN HW routing successful:

    <img src="images/canfd_hw_routing_open_checkpoint.png" alt="Open Success" width="1000">

5. **Write transmit messages**

     When the debugger reaches this point, it means that the message writing was successful, no errors appeared:

    <img src="images/canfd_hw_routing_write.png" alt="Write Message" width="500">

6. **Message transmitted and routed**

     Debugger passed the canfd_hw_routing_example_write() function
     There is 1 message of transmit and receive of channel 0 (this is loopback transmission in channel 0 itself).
     2 messages are received on Channel 1, including 1 message received by Receive FIFO and 1 message of COM FIFO Gateway.

    <img src="images/canfd_hw_routing_transmit_complete_checkpoint.png" alt="Write Message" width="1000">

7. **Read received buffers**

     Read message successfully:

    <img src="images/canfd_hw_routing_read_buffer_checkpoint.png" alt="Read Message" width="1000">

8. **Get driver information**

    After going through the get information function, all relevant information has been read out. Everything is as expected:

    <img src="images/canfd_hw_routing_get_infor_checkpoint.png" alt="Get Info" width="1000">

9. **Close driver without error**

    Close the driver after checking all the features:

    <img src="images/canfd_hw_routing_no_error_and_close.png" alt="Get Info" width="1000">

---

