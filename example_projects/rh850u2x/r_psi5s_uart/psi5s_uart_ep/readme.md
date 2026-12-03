# Introduction

This example demonstrates the use of the Renesas UART (PSI5S/UART Interface) driver on the RH850 MCUs platform. The project showcases communication using the UART module, including data transmission, reception, and validation. It is intended as a reference for integrating UART communication into embedded applications.

> **Note:** This example is for reference only. Please evaluate thoroughly in your target environment. This example uses channel 0 to transmit and receive message. For other configurations, please refer to the FSP User Manual.

---
## Required Resources

### Hardware

- Renesas RH850 U2B10 MCU (e.g., R7F70254xAFABG-C)
- Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1.
- E2 Debugger

### Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.

---

## Sample Application Block Diagram

![UART Block Diagram](images/uart_block_diagram.png)

## FSP Modules Used

| Module Name  | Usage                                          | Searchable Keyword  |
|--------------|------------------------------------------------|---------------------|
| r_psi5s_uart | PSI5S UART driver for transmit/receive message | PSI5S_UART          |
| r_ioport     | Pin configuration and initialization           | IOPORT              |
---

## Main Features Demonstrated

- **Initialization and Configuration**
   Open the PSI5S_UART transfer instance using R_PSI5S_UART_Open.

- **Write to PSI5S_UART**
   Read from PSI5S_UART: Data is written to the PSI5S_UART with R_PSI5S_UART_Write.

- **Data Reception**
   Read from PSI5S_UART: Data is read into g_dest using R_PSI5S_UART_Read.

- **Completion Monitoring**
   Use g_transfer_completed and g_receive_completed flags to check signal completion.

- **PSI5S_UART Closure**
   Close PSI5S_UART: R_PSI5S_UART_Close is called to close the PSI5S_UART interface.
---

## Operation

### Hardware Connections

For this example, onboard connections are required:

| PSI5S_UART (Unit 0) Transmit | PSI5S_UART (Unit 0) Receive  |
|------------------------|------------------------|
| PSI5STX (P00_4) 	 | PSI5SRX (P00_3)          |

### Module Configuration Notes

This example uses the following UART frame configurations:

**PSI5S_UART Unit Configuration:**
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
   - Perform Initialization and Configuration: Initialize g_src with a cyclic pattern of the alphabet (A-Z) and open the PSI5S_UART transfer instance.
   ![r_psi5s_uart_init](images/r_psi5s_uart_example_init.png "Initialize PSI5S_UART")

   - Perform Data Reception: Read data into g_dest using R_PSI5S_UART_Read.

   ![r_psi5s_uart_read](images/r_psi5s_uart_example_read.png "PSI5S_UART Read")

   - Write to PSI5S_UART: Write data from g_src to the PSI5S_UART using R_PSI5S_UART_Write.

   ![r_psi5s_uart_write](images/r_psi5s_uart_example_write.png "PSI5S_UART Write")

   - Monitor Completion of Operations: Use flags g_transfer_completed and g_receive_completed to monitor and ensure the completion of all data operations.

   ![r_psi5s_uart_result](images/r_psi5s_uart_example_result.png "PSI5S_UART Result")

   ![r_psi5s_uart_result](images/r_psi5s_uart_example_result_1.png "PSI5S_UART Result")

   - Close the PSI5S_UART Interface: Close the PSI5S_UART interface using R_PSI5S_UART_Close after finishing all operations.

   ![r_psi5s_uart_close](images/r_psi5s_uart_example_close.png "PSI5S_UART Close")
---

### Callback Functions
- `r_psi5s_uart_callback()`: Handles transmission/reception data.
