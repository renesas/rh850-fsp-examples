# Introduction

This example demonstrates the use of the Renesas UART (LIN/UART Interface) driver on the RH850 MCUs platform. The project showcases communication using the UART module, including data transmission, reception, and validation. It is intended as a reference for integrating UART communication into embedded applications.

> **Note:** This example is for reference only. Please evaluate thoroughly in your target environment. This example uses channel 0 to transmit and receive message. For other configurations, please refer to the FSP User Manual.

---
## Required Resources

### Hardware

- Renesas RH850 U2A16 MCU (e.g., R7F702300AEBBC-C)
- Piggyback Board: Y-RH850-U2A-516PIN-PB-T1-V1
- E2 Debugger

### Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.

---

## Sample Application Block Diagram

![UART Block Diagram](images/uart_block_diagram.png)

## FSP Modules Used

| Module Name  | Usage                                                            | Searchable Keyword |
|--------------|------------------------------------------------------------------|---------------------|
| r_rlin3_uart | UART driver for transmit/receive message                         | UART                |
| r_ioport     | Pin configuration and initialization                             | IOPORT              |
---

## Main Features Demonstrated

- **Initialization and Configuration**
   Open the UART transfer instance using R_RLIN3_UART_Open.

- **Write to UART**
   Read from UART: Data is written to the UART with R_RLIN3_UART_Write.

- **Data Reception**
   Read from UART: Data is read into g_dest using R_RLIN3_UART_Read.

- **Completion Monitoring**
   Use g_transfer_completed and g_receive_completed flags to check signal completion.

- **UART Closure**
   Close UART: R_RLIN3_UART_Close is called to close the UART interface.
---

## Operation

### Hardware Connections

For this example, onboard connections are required:

| UART (Unit 0) Transmit | UART (Unit 0) Receive  |
|------------------------|------------------------|
| RLIN30TX (P10_0) 	 | RLIN30RX (P10_5)          |

### Module Configuration Notes

This example uses the following UART configurations:

**UART Unit Configuration:**
- **Channel:** 0
- **Data Bit**: 8 bits
- **Stop Bits**: 1 bit
- **Parity**: 	None
- **Receive/Transmit Interrupt Priority**: Priority 12
- **Operation**: Both TX RX

### Running the Example

1. Flash the project to the RH850 MCUs board
2. Set up hardware connections as described above
3. The example will automatically run and perform the following sequence:
   - Perform Initialization and Configuration: Initialize g_src with a cyclic pattern of the alphabet (A-Z) and open the UART transfer instance.
   ![r_rlin3_uart_init](images/r_rlin3_uart_example_init.png "Initialize UART")
   - Perform Data Reception: Read data into g_dest using R_RLIN3_UART_Read.
   ![r_rlin3_uart_read](images/r_rlin3_uart_example_read.png "UART Read")
   - Write to UART: Write data from g_src to the UART using R_RLIN3_UART_Write.
   ![r_rlin3_uart_write](images/r_rlin3_uart_example_write.png "UART Write")
   - Monitor Completion of Operations: Use flags g_transfer_completed and g_receive_completed to monitor and ensure the completion of all data operations.
   ![r_rlin3_uart_result](images/r_rlin3_uart_example_result.png "UART Result")
   ![r_rlin3_uart_result](images/r_rlin3_uart_example_result_1.png "UART Result")
   - Close the UART Interface: Close the UART interface using R_RLIN3_UART_Close after finishing all operations.
   ![r_rlin3_uart_close](images/r_rlin3_uart_example_close.png "UART Close")
---

### Callback Functions
- `r_rlin3_uart_callback()`: Handles transmission/reception data.
