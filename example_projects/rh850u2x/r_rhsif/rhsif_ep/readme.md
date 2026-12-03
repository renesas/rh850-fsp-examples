# Introduction

This example demonstrates the use of the Renesas high-speed Serial I/F (RHSIF) driver on the RH850 MCUs platform. The project showcases communication using the RHSIF module, including data transmission, reception, and validation. It is intended as a reference for integrating RHSIF communication into embedded applications.

> **Note:** This example is for reference only. Please evaluate thoroughly in your target environment. This example uses unit 0 and channel 0 to read/write to target register. For other configurations, please refer to the FSP User Manual.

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

## FSP Modules Used

| Module Name  | Usage                                                            | Searchable Keyword  |
|--------------|------------------------------------------------------------------|---------------------|
| r_rhsif      | RHSIF driver                         | RHSIF               |
| r_ioport     | I/O pin configuration                            | IOPORT              |
---

## Main Features Demonstrated

- **Initialization and Configuration**
   Open the RHSIF transfer instance using R_RHSIF_Open.

- **Read to RHSIF**
   Read data from the target register using R_RHSIF_Read to confirm that the register value is zero.

- **Write to RHSIF**
   Data is written from data_write to the target register using R_RHSIF_Write.

- **Read to RHSIF**
   Data is read from the target register into data_read using R_RHSIF_Read.

- **Completion Monitoring**
   Use g_finish_read and g_finish_write flags to check transfer completion.

- **RHSIF Closure**
   R_RHSIF_Close is called to close the RHSIF interface.
---

## Operation

### Hardware Connections

For this example, onboard connections are required:

| RHSIF Tx signals  |<---->| RHSIF Rx signals  |
|-------------------|------|-------------------|
| TXDP (CN16_A6)    |<---->| RXDP (CN16_A5)    |
| TXDN (CN16_A4)    |<---->| RXDN (CN16_B3)    |

### Module Configuration Notes

This example uses the following RHSIF configurations:

**RHSIF Configuration:**
- **Unit:** 0
- **Channel:** 0
- **Mode**: Master
- **TX RX Control**: Both TX RX
- **Speed Mode**: Slow
- **Baud Rate**: 80MBaud
- **Window Size**: 4GB
- **Window Start Address**: 0x00
- **Window Permission**: Read Write Access
- **Counter**: 1023
- **Scale**: 32768

**IOPORT Configuration:**
- **LVDS input function of P2_10 and P2_11**: True
- **LVDS output function of P2_12 and P2_13**: True

### Running the Example

1. Flash the project to the RH850 MCUs board
2. Set up hardware connections as described above
3. The example will automatically run and perform the following sequence:
   - Perform Initialization and Configuration: Initialize data and open the RHSIF transfer instance.
   ![r_rhsif_init](images/r_rhsif_example_init.png "Initialize RHSIF")
   - Perform Data Reception is zero before writing to target register: Read data into data_read using R_RHSIF_Read.
   ![r_rhsif_read_zeros](images/r_rhsif_example_read_zeros.png "RHSIF Read")
   - Write to RHSIF: Write data from data_write to the RHSIF using R_RHSIF_Write.
   ![r_rhsif_write](images/r_rhsif_example_write.png "RHSIF Write")
   - Perform Data Reception: Read data into data_read using R_RHSIF_Read.
   ![r_rhsif_read](images/r_rhsif_example_read.png "RHSIF Read")
   - Monitor Completion of Operations: Verify that data_read matches data_write
   ![r_rhsif_result](images/r_rhsif_example_result.png "RHSIF Result")
   - Close the RHSIF Interface: Close the RHSIF interface using R_RHSIF_Close after finishing all operations.
   ![r_rhsif_close](images/r_rhsif_example_close.png "RHSIF Close")
---

### Callback Functions
- `rhsif_callback()`: Handles reception and transmission completion
