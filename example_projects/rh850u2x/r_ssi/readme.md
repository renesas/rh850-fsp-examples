# Introduction

This example demonstrates the use of the Renesas SSI (I2S) driver on the RH850 U2C8 platform. The project shows master-slave communication using the SSI module, including data transmission and reception. It is intended as a reference for integrating SSI communication into embedded applications.

> **Note:** This example is for reference only. Please evaluate thoroughly in your target environment. This example uses channel 0 as master and channel 1 as slave. For other configurations, please refer to the FSP User Manual.

---
## Required Resources

### Hardware

- Renesas RH850 U2C8 MCU (e.g., R7F702600AFABB-C)
- Common Main Board for RH850 U2Cx (Y-COMMON-MB-T1-V1)
- Piggyback Board: Y-RH850-U2C-292PIN-PB-T1-V1 (or equivalent)
- E2 debugger (for flashing and debugging)
- Connection wires for master-slave communication
- Optional: Logic analyzer for debugging I2S signals

### Software

- FSP version **v1.1.0** or later.
- e2studio **2026-10.1** or later.
- Compiler **CCRH v2.08.00**.
- Example project: `ssi_ep`

---
## Hardware Connections:

| Master Pin | <----> | Slave Pin | Function                  |
|------------|--------|-----------|---------------------------|
| P20_4     | <----> | P20_0    | TAUD1O7 <=> SSIACK        |
| P21_0      | <----> | P17_4     | SSIF0BCK <=> SSIF1BCK     |
| P21_1      | <----> | P17_5     | SSIF0LRCK <=> SSIF1LRCK   |
| P21_3      | <----> | P17_2     | SSIF0TXD <=> SSIF1RXD     |
| P20_12      | <----> | P17_3     | SSIF0RXD <=> SSIF1TXD (not used, one-way transfer) |

---

## FSP Modules Used

| Module Name   | Usage                                                                                  | Searchable Keyword |
|---------------|----------------------------------------------------------------------------------------|--------------------|
| r_ssi        | SSI driver for master and slave communication                                         | SSIF               |
| r_ioport      | Pin configuration and initialization                                                   | IOPORT             |
| r_taud      | Clock configuration                                                  | TAUD             |

---

## Operation

1. Connect the master and slave pins as listed in **Hardware Connections**.
2. Build the project and flash it to the RH850 U2C8 board with the E2 debugger.
3. Run the project. The application executes the SSI master-slave transfer once and then stays in the final `while (1)` loop of `hal_entry()`. If an FSP API call fails, the core stops in `abort()` instead.
4. Halt the debugger and read the variables listed in **Expected Values**. `g_ssi_example_status` must be `SSI_EXAMPLE_STATUS_PASS`.
5. Optional: observe BCK, LRCK and TXD with a logic analyzer. With WS Continue Mode enabled, BCK and LRCK keep running on the master after the last data bit, until the example closes SSI and stops TAUD (a few hundred microseconds later).

---

### Main Features Demonstrated

- **Master-Slave Communication:**
  Demonstrates a one-way transfer from the SSI master (transmitter) to the SSI slave (receiver).

- **Data Transmission and Reception:**
  Transmits data from master to slave and validates received data integrity.

- **Event-driven Operation:**
  Uses callback functions to handle transmission and reception completion events.

### Module Configuration Notes

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2C8 MCU hardware user manual or by the hardware specification of the ssi used and the actual situation when running the sample application.

1. SSI stack and TAUD stack are already added in the example configuration.
![Add SSI stack](./images/r_ssi_example_init.png)

2. Config TAUD to provide clock SSI driver.

|   Module Property Path and Identifier   | Default Value | Used Value | Reason |
|-----------------------------------------|---------------|------------|--------|
| configuration.xml > g_timer0 Timer Driver on r_taud > Properties > General > Unit | Unit 0 | Unit 1 | Timer unit selection. |
| configuration.xml > g_timer0 Timer Driver on r_taud > Properties > General > Channel | 0 | 7 | Timer channel number. |
| configuration.xml > g_timer0 Timer Driver on r_taud > Properties > General > Period | 0x1000 | 2250 | Timer period setting. |
| configuration.xml > g_timer0 Timer Driver on r_taud > Properties > General > Period Unit | Raw Counts | Nanoseconds | Period unit configuration. |
| configuration.xml > g_timer0 Timer Driver on r_taud > Properties > Pins > TAUD1O7 | None | P20_4 | Output pin for timer channel. |



![Taud Master Input Configuration](./images/r_ssi_example_config_taud.png)

3. Config SSI channel 0 to provide i2s master transmission communication.

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > g_i2s_master I2S (r_ssi) > Properties > Settings > Property > Module g_i2s_master I2S (r_ssi) > Name| g_i2s0 | g_i2s_master | SSI Channel name. |
| configuration.xml > g_i2s_master I2S (r_ssi) > Properties > Settings > Property > Transfer Control > WS Continue Mode| Disabled | Enabled | Keeps the word select (WS) and bit clock running between transfers so the slave stays synchronized to the master frame timing. Applies to master mode only, the slave keeps the default (Disabled). |
| configuration.xml > g_i2s_master I2S (r_ssi) > Properties > Settings > Property > Module g_i2s_master I2S (r_ssi) > Callback| NULL | i2s_master_callback| Defined user callback for SSI events. |
| configuration.xml > g_i2s_master I2S (r_ssi) > Properties > Settings > Property > Pin > SSIFACK | None | P20_0 | Frame sync acknowledge pin. |
| configuration.xml > g_i2s_master I2S (r_ssi) > Properties > Settings > Property > Pin > SSIF0BCK | None | P21_0  | Bit clock pin. |
| configuration.xml > g_i2s_master I2S (r_ssi) > Properties > Settings > Property > Pin > SSIF0LRCK | None | P21_1  | Left/right clock pin. |
| configuration.xml > g_i2s_master I2S (r_ssi) > Properties > Settings > Property > Pin > SSIF0TXD | None | P21_3  | Transmit data pin. |
| configuration.xml > g_i2s_master I2S (r_ssi) > Properties > Settings > Property > Pin > SSIF0RXD | None | P20_12 | Receive data pin (assigned but not used, the master only transmits). |

![SSI Master Configuration](./images/r_ssi_example_config_ssif0.png)

4. Config SSI channel 1 to provide i2s slave reception communication.

|   Module Property Path and Identifier   |   Default Value   |   Used Value   |   Reason   |
| :-------------------------------------: | :---------------: | :------------: | :--------: |
| configuration.xml > g_i2s_slave I2S (r_ssi) > Properties > Settings > Property > Module g_i2s_slave I2S (r_ssi) > Name| g_i2s0 | g_i2s_slave | SSI Channel name. |
| configuration.xml > g_i2s_slave I2S (r_ssi) > Properties > Settings > Property > Module g_i2s_slave I2S (r_ssi) > Channel| 0 | 1 | SSI Channel. |
| configuration.xml > g_i2s_slave I2S (r_ssi) > Properties > Settings > Property > Module g_i2s_slave I2S (r_ssi) > Operating Mode (Master/Slave)| Master mode | Slave mode | SSI Mode Configuration. |
| configuration.xml > g_i2s_slave I2S (r_ssi) > Properties > Settings > Property > Module g_i2s_slave I2S (r_ssi) > Callback| NULL | i2s_slave_callback| Defined user callback for SSI events. |
| configuration.xml > g_i2s_slave I2S (r_ssi) > Properties > Settings > Property > Module g_i2s_slave I2S (r_ssi) > Receive Interrupt Priority| Disable | Priority 2| This property is used to set Receive Interrupt Priority. |
| configuration.xml > g_i2s_slave I2S (r_ssi) > Properties > Settings > Property > Pin > SSIFACK | None | P20_0 | Frame sync acknowledge pin. |
| configuration.xml > g_i2s_slave I2S (r_ssi) > Properties > Settings > Property > Pin > SSIF1BCK | None | P17_4  | Bit clock pin. |
| configuration.xml > g_i2s_slave I2S (r_ssi) > Properties > Settings > Property > Pin > SSIF1LRCK | None | P17_5  | Left/right clock pin. |
| configuration.xml > g_i2s_slave I2S (r_ssi) > Properties > Settings > Property > Pin > SSIF1RXD | None | P17_2  | Receive data pin. |

![SSI Slave Configuration](./images/r_ssi_example_config_ssif1.png)

### Code Execution Flow

The application demonstrates a simple **I2S master-slave transfer** using the SSI driver. The following steps occur during execution:

1. **Generate sine wave samples**
   - A sine wave is generated and stored in `g_src[]` using the formula:
     `sample(n) = sin(2 * pi * f * n / Fs)`

2. **Initialize SSI drivers**
   - The master and slave SSI instances are opened using `R_SSI_Open()`.

3. **Prepare for data transfer**
   - The slave starts in receive mode with `R_SSI_Read()`.
   - The master starts transmitting with `R_SSI_Write()`.
   - A short delay (`I2S_TEST_COM_START_WAIT_USEC`) ensures clock and sync stabilization.

4. **Event-driven monitoring**
   - Callback functions (`i2s_master_callback`, `i2s_slave_callback`) increment counters when `TX_EMPTY`, `RX_FULL`, or `IDLE` events occur.
   - The application polls these counters with a timeout mechanism (`I2S_TEST_WAIT_WITH_TIMEOUT`).

5. **Verify the result**
   - The application checks, in this order: master idle, slave idle, slave `RX_FULL` received, and finally that the received data equals the transmitted data (`ssi_example_verify_received_data()`).
   - Before the transfer starts, `g_dest[]` is pre-filled with `INT16_MIN`, a value the sine generator never produces, so samples that were not received are detected as mismatches.
   - Only the first `SSI_EXAMPLE_VERIFY_SAMPLES` samples (`I2S_TEST_BYTES_TO_TRANSMIT` bytes) are compared, because only that many are transmitted.

6. **Completion and cleanup**
   - Both SSI instances are closed with `R_SSI_Close()`, even when a check failed. TAUD is then stopped and closed (`R_TAUD_Stop()`, `R_TAUD_Close()`), because it supplies the clock to SSI.
   - `hal_entry()` then stays in its final `while (1)` loop. Read `g_ssi_example_status` to see the result.

### Expected Values

Halt the debugger once the application is running in the final `while (1)` loop of `hal_entry()` and read the variables below (e2studio > Expressions view).

| Variable / Counter                     | Expected Value (after run)        | Description                                                                 |
|----------------------------------------|-----------------------------------|-----------------------------------------------------------------------------|
| `g_ssi_example_status`                 | `SSI_EXAMPLE_STATUS_PASS`         | Overall result of the example.                                              |
| `g_i2s_master_test_idle_cntr`          | > 0                               | Master reached IDLE state at least once.                                    |
| `g_i2s_slave_test_idle_cntr`           | > 0                               | Slave reached IDLE state at least once.                                     |
| `g_i2s_slave_test_rx_complete_cntr`    | > 0                               | Slave received the requested number of bytes (`I2S_EVENT_RX_FULL`).         |
| `g_ssi_mismatch_count`                 | 0                                 | Number of received samples that differ from the transmitted samples.        |
| `g_dest[]`                             | Matches `g_src[]` for `SSI_EXAMPLE_VERIFY_SAMPLES` samples | Received samples equal transmitted samples.                  |
| `g_i2s_master_test_tx_complete_cntr`   | Informational                     | Number of `I2S_EVENT_TX_EMPTY` events, not part of the pass/fail decision.  |

If the example fails, `g_ssi_example_status` tells which check failed:

| `g_ssi_example_status`                    | Meaning                                              | What to check                                                                  |
|-------------------------------------------|------------------------------------------------------|--------------------------------------------------------------------------------|
| `SSI_EXAMPLE_STATUS_ERR_MASTER_TIMEOUT`   | Master did not reach IDLE in time.                   | TAUD clock output (P20_4 -> SSIFACK) and master configuration.                 |
| `SSI_EXAMPLE_STATUS_ERR_SLAVE_TIMEOUT`    | Slave did not reach IDLE in time.                    | Wiring of BCK/LRCK between master and slave, slave interrupt priority.         |
| `SSI_EXAMPLE_STATUS_ERR_NO_RX_EVENT`      | Slave never reported `RX_FULL`.                      | Wiring of the data line (SSIF0TXD -> SSIF1RXD).                                |
| `SSI_EXAMPLE_STATUS_RUNNING`              | The example never finished: an FSP API call returned an error and the core is stopped in `abort()`. | Check `err` in the caller's frame (`ssi_basic_example()`). |
| `SSI_EXAMPLE_STATUS_ERR_DATA_MISMATCH`    | Received data differs from transmitted data.        | `g_ssi_first_mismatch_index`, `g_ssi_first_mismatch_expected`, `g_ssi_first_mismatch_received`. A received value of `-32768` (`INT16_MIN`) means that sample was never written. |

---

## API Usage

The table below lists the SSI API used at the application layer by this example project.

| API Name                       | Usage                                                 |
| ------------------------------ | ----------------------------------------------------- |
| R_SSI_Open                  | This API is used to initialize the driver.            |
| R_SSI_Write              | This API is used to send i2s data.               |
| R_SSI_Read                | This API is used to read i2s data.                 |
| R_SSI_Close                 | This API is used to close the driver.                 |
| R_TAUD_Open                 | This API is used to open the timer driver.                |
| R_TAUD_Start                 | This API is used to start the timer (provides clock to SSI).               |
| R_TAUD_Stop                  | This API is used to stop the timer after both SSI channels are closed.     |
| R_TAUD_Close                 | This API is used to close the timer driver.             |

---


