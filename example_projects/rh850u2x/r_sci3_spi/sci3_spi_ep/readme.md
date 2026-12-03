# Introduction

This example demonstrates the use of the Renesas SCI3 Simple SPI (SCI3 SPI) driver on the RH850 MCUs platform. The project runs a board-level loopback between two SCI3 units: unit 0 (SCI30) as master and unit 1 (SCI31) as slave. Four transactions are exercised back to back: master write / slave read, slave write / master read, full duplex in 8-bit frames and full duplex in 16-bit frames. It is intended as a reference for integrating SCI3 SPI communication into embedded applications.

> **Note:** This example is for reference only. Please evaluate thoroughly in your target environment. This example uses SCI3 units 0 and 1. For other configurations, please refer to the FSP User Manual.

---

## Required Resources

### Hardware

- Renesas RH850 U2A16 MCU (e.g., R7F702300BEBBC-C)
- Piggyback Board: Y-RH850-U2A-516PIN-PB-T1-V1
- E2 Debugger
- Three jumper wires for the onboard connections listed below

### Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.

---

## FSP Modules Used

| Module Name           | Usage                     | Searchable Keyword |
|-----------------------|---------------------------|--------------------|
| r_sci3_spi            | SCI3 Simple SPI driver    | SPI                |
| r_ioport              | I/O pin configuration     | IOPORT             |

---

## Main Features Demonstrated

- **Initialization and Configuration**
  Open both SPI instances using `R_SCI3_SPI_Open`. The slave is opened first, so it is ready as soon as the master can drive SCK.

- **Master Write / Slave Read**
  The slave starts `R_SCI3_SPI_Read` first, then the master sends 16 frames using `R_SCI3_SPI_Write`.

- **Slave Write / Master Read**
  The slave stages its payload using `R_SCI3_SPI_Write`, then the master clocks it in using `R_SCI3_SPI_Read`. The payload travels on MISO while the master shifts dummy data on MOSI.

- **Full Duplex, 8-bit and 16-bit**
  Both sides exchange data simultaneously using `R_SCI3_SPI_WriteRead`, with `SPI_BIT_WIDTH_8_BITS` and then `SPI_BIT_WIDTH_16_BITS`.

- **Completion Monitoring**
  Use `g_master_transfer_complete` and `g_slave_transfer_complete`, set by the shared callback on `SPI_EVENT_TRANSFER_COMPLETE`. The wait is bounded and aborts early on any other event.

- **Data Validation**
  Each transaction compares the received buffer against the transmitted buffer and reports `FSP_ERR_INVALID_DATA` on a mismatch.

- **SCI3 SPI Closure**
  `R_SCI3_SPI_Close` is called on both instances after all transactions.

---

## Operation

### Hardware Connections

For this example, onboard connections are required:

| Master signals (SCI30) |      | Slave signals (SCI31)       |
|------------------------|------|-----------------------------|
| P06_3 SCI30TXD (MOSI)  |----->| P06_5 SCI31RXD (MOSI)       |
| P06_2 SCI30RXD (MISO)  |<-----| P06_6 SCI31TXD (MISO)       |
| P06_4 SCI30SCK         |----->| P06_7 SCI31SCK              |

There is no chip select. The slave only shifts on SCK from the master, so every slave transfer is started before the matching master transfer.

### Module Configuration Notes

This example uses the following SCI3 SPI configurations:

**Master Configuration (`g_spi0`):**
- **Channel:** 0 (SCI30)
- **Operating Mode:** Master
- **Bit Order:** MSB first
- **Bit Rate:** 1000000 bps
- **Bitrate Modulation:** Disabled
- **Callback:** `sci3_spi_callback`
- **Interrupt Priority (RXI/TXI/TEI/ERI):** 12

**Slave Configuration (`g_spi1`):**
- **Channel:** 1 (SCI31)
- **Operating Mode:** Slave
- **Bit Order:** MSB first
- **Bit Rate:** 1000000 bps
- **Bitrate Modulation:** Disabled
- **Callback:** `sci3_spi_callback`
- **Interrupt Priority (RXI/TXI/TEI/ERI):** 12

### Running the Example

1. Flash the project to the RH850 MCUs board
2. Set up hardware connections as described above
3. The example will automatically run and perform the following sequence:
   - Perform Initialization and Configuration of the slave instance: Open `g_spi1` using `R_SCI3_SPI_Open`.
   ![r_sci3_spi_slave_open](images/r_sci3_spi_slave_open.png "Open SCI3 SPI Slave")
   - Perform Initialization and Configuration of the master instance: Open `g_spi0` using `R_SCI3_SPI_Open`.
   ![r_sci3_spi_master_open](images/r_sci3_spi_master_open.png "Open SCI3 SPI Master")
   - Perform Master Write / Slave Read: The slave reads into `g_slave_rx8` while the master sends `g_master_tx8`.
   ![r_sci3_spi_run_master_transmit_slave_rec](images/r_sci3_spi_run_master_transmit_slave_rec.png "Master Write, Slave Read")
   - Verify the transaction: `g_slave_rx8` matches `g_master_tx8`, so `g_master_write_result` is `FSP_SUCCESS`.
   ![r_sci3_spi_master_transmit_slave_rec_success](images/r_sci3_spi_master_transmit_slave_rec_success.png "Master Write Result")
   - Perform Slave Write / Master Read: The slave sends `g_slave_tx8` while the master reads into `g_master_rx8`.
   ![r_sci3_spi_slave_write_master_read](images/r_sci3_spi_slave_write_master_read.png "Slave Write, Master Read")
   - Verify the transaction: `g_master_rx8` matches `g_slave_tx8`, so `g_slave_write_result` is `FSP_SUCCESS`.
   ![r_sci3_spi_slave_write_master_read_success](images/r_sci3_spi_slave_write_master_read_success.png "Slave Write Result")
   - Perform Full Duplex with 8-bit frames: Both instances call `R_SCI3_SPI_WriteRead` with `SPI_BIT_WIDTH_8_BITS`.
   ![r_sci3_spi_full_duplex_8bit](images/r_sci3_spi_full_duplex_8bit.png "Full Duplex 8-bit")
   - Verify the transaction: Both directions match, so `g_full_duplex8_result` is `FSP_SUCCESS`.
   ![r_sci3_spi_full_duplex_8bit_success](images/r_sci3_spi_full_duplex_8bit_success.png "Full Duplex 8-bit Result")
   - Perform Full Duplex with 16-bit frames: Both instances call `R_SCI3_SPI_WriteRead` with `SPI_BIT_WIDTH_16_BITS`.
   ![r_sci3_spi_full_duplex_16bit](images/r_sci3_spi_full_duplex_16bit.png "Full Duplex 16-bit")
   - Verify the transaction: Both directions match, so `g_full_duplex16_result` is `FSP_SUCCESS`.
   ![r_sci3_spi_full_duplex_16bit_success](images/r_sci3_spi_full_duplex_16bit_success.png "Full Duplex 16-bit Result")
   - Monitor Completion of Operations: Both instances are closed using `R_SCI3_SPI_Close` and `g_example_result` is `FSP_SUCCESS`.
   ![r_sci3_spi_final_result](images/r_sci3_spi_final_result.png "SCI3 SPI Final Result")
4. Inspect `g_example_result`, the per-transaction results and the receive buffers from the debugger.

---

### Callback Functions

- `sci3_spi_callback()`: Shared by both instances. Channel 0 is the master (SCI30), channel 1 is the slave (SCI31). Sets the completion flag on `SPI_EVENT_TRANSFER_COMPLETE` and stores the event code on any other event.
