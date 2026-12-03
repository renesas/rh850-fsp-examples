# Introduction

This example demonstrates the use of the Renesas `SCI3 UART` driver on the RH850 MCU platform. The project showcases UART communication using the `SCI30` channel, including initialization, data transmission, byte-wise reception, and basic command parsing. It is intended as a reference for integrating UART communication into embedded applications.

> **Note:** This example is for reference only. Please evaluate it thoroughly in your target environment. This example uses `SCI3 UART channel 0` to transmit and receive data. For other configurations, please refer to the FSP User Manual.

---

## Required Resources

### Hardware

- Renesas RH850 U2A16 MCU
- Compatible RH850 target board
- E2 Debugger
- UART connection to a host PC terminal or a second device for loopback/peer communication testing

### Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.

---

## Sample Application Block Diagram

![SCI3 UART Block Diagram](images/r_sci3_uart_test_data.png)

## FSP Modules Used

| Module Name   | Usage                                                        | Searchable Keyword |
|---------------|--------------------------------------------------------------|--------------------|
| `r_sci3_uart` | UART driver for transmit and receive operations              | UART               |
| `r_ioport`    | Pin configuration and peripheral pin initialization          | IOPORT             |

---

## Main Features Demonstrated

- **Initialization and Configuration**  
  Open the UART instance using `g_uart0.p_api->open()`.

- **UART Reception**  
  Start a 1-byte receive request using `g_uart0.p_api->read()` and rebuild the command line in software.

- **UART Transmission**  
  Send UART messages and test payload frames using `g_uart0.p_api->write()`.

- **Command Parsing**  
  Parse UART input commands in the format `<repeat_count>` or `<repeat_count> <payload_size>`.

- **Transfer Test Execution**  
  Generate a simple rotating ASCII payload and transmit it repeatedly based on the user command.

- **Completion Monitoring**  
  Use `g_uart_tx_done`, `g_uart_command_ready`, and `g_uart_error_event` to track UART activity and command processing.

---

## Operation

### Hardware Connections

For this example, connect the UART interface to a serial terminal or to another device:

| UART Transmit | UART Receive |
|---------------|--------------|
| SCI3 TX       | Peer RX      |
| SCI3 RX       | Peer TX      |

If you want to perform a local loopback test, connect the UART TX pin to the UART RX pin of the same target board if your hardware setup allows it.

### Module Configuration Notes

This example uses the following UART configuration:

**UART Unit Configuration:**

- **Channel:** 0
- **Data Bit:** 8 bits
- **Baudrate:** 115200
- **Stop Bits:** 1 bit
- **Parity:** None
- **Receive/Transmit Interrupt Priority:** 12
- **Operation:** TX and RX

### Command Format

- `help`
- `<repeat_count>`
- `<repeat_count> <payload_size>`

Examples:

- `5`
- `5 10`

Behavior:

- `5` sends a default `10-byte` payload for `5` frames
- `5 10` sends a `10-byte` payload for `5` frames
- Supported payload size range: `1..32 bytes`

### Running the Example

1. Flash the project to the RH850 board.
2. Set up the UART hardware connections as described above.
3. Open a serial terminal with the correct baud rate configured in FSP.
4. Reset the board.
5. The example will automatically run and perform the following sequence:
   - Open the `SCI3 UART` instance and arm the first 1-byte receive request.  
     ![SCI3 UART Command 1](images/r_sci3_uart_command_1.png)
   - Print the startup banner and command usage information.  
     ![SCI3 UART Terminal](images/r_sci3_uart_terminal.png)
   - Wait for a command line from UART input.
   - Parse the received command when `Enter` is pressed.  
     ![SCI3 UART Command 2](images/r_sci3_uart_command_2.png)
   - Start the transfer test when a valid command is entered.
   - Send the generated payload repeatedly according to the requested frame count and payload size.  
     ![SCI3 UART Test Data](images/r_sci3_uart_test_data.png)
   - Print a short transfer summary after the transmission is complete.  
     ![SCI3 UART Command 3](images/r_sci3_uart_command_3.png)

---

### Callback Functions

- `user_uart_callback()`: Handles UART receive complete, transmit complete, and error events.
