# BMIC Example Notes

## Introduction

This example demonstrates the Renesas Battery Management IC (BMIC) driver with the ISL78714 device on an RH850/U2Ax platform. The current example project targets device `R7F702300BEBBC-C` and shows how to scan cell voltages, read fault status, and report results through UART.

> **Note:** This example is for reference only. Please evaluate it thoroughly in your target environment.

---

## Required Resources

### Hardware

- RH850/U2Ax target board for device `R7F702300BEBBC-C`, or equivalent hardware
- ISL78714 BMIC evaluation hardware, or equivalent hardware
- UART-to-USB converter for serial output
- E2 emulator
- Power source or battery simulator for BMIC evaluation

### Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.
* Serial terminal software such as Tera Term or PuTTY


---

## Sample Application Block Diagram

![BMIC Example Block Diagram](images/rm_bmic_blockdiagram.png "BMIC Example Block Diagram")

---

## FSP Modules Used

| Module Name | Usage | Searchable Keyword |
|-------------|-------|--------------------|
| `rm_bmic` | Battery Management IC driver for ISL78714 | BMIC |
| `r_rlin3_uart` | UART driver for serial output | UART |
| `r_ioport` | Pin configuration and initialization | IOPORT |
| `r_icu` | External interrupt for BMIC data ready signaling | ICU |
| `r_crc` | Hardware CRC calculation for BMIC communication | CRC |

---

## Pin Configuration

The following logical signals are used in this example:

| Pin Name | Connected To | Description |
|----------|--------------|-------------|
| `MSPI0CSS0` | ISL78714 CS | Chip select for BMIC SPI communication |
| `MSPI0SC` | ISL78714 SCK | SPI clock for BMIC communication |
| `MSPI0SI` | ISL78714 MOSI | SPI transmit data from MCU to BMIC |
| `MSPI0SO` | ISL78714 MISO | SPI receive data from BMIC to MCU |
| `IRQ0` | ISL78714 DRDY | External interrupt for BMIC data ready |
| `RLIN31TX` | UART TX | UART transmit for serial logging |

---

## Main Features Demonstrated

- **Voltage scan and readback:** Scans BMIC cell voltages and reads back measured values.
- **Fault monitoring:** Reads over-voltage, under-voltage, and open-wire fault status.
- **UART reporting:** Prints device count, voltage data, and fault information to a serial terminal.
- **Single-device example setup:** The current configuration uses `1` BMIC device in `configuration.xml`.

---

## Operation

### BMIC Example Sequence

1. **Open BMIC Driver**

   Initialize the UART and BMIC driver instances before starting any measurement activity.

   ![BMIC Open](images/rm_bmic_open.png "Open BMIC Driver")

2. **Scan Voltage**

   Execute a voltage scan for the configured BMIC device.

   ![Scan Voltage](images/rm_bmic_scan_voltage.png "Scan Cell Voltages")

3. **Read Voltage Faults**

   Read over-voltage and under-voltage fault status after the voltage scan.

   ![Read Fault](images/rm_bmic_read_fault.png "Read Voltage Faults")

4. **Read Voltage Data**

   Retrieve the measured cell and pack voltage values.

   ![Read Voltage](images/rm_bmic_read_voltage.png "Read Cell Voltages")

5. **Read / Update Fault Information**

   Continue fault-related processing before reporting the final result set.

   ![Scan Write](images/rm_bmic_scan_write.png "Read Fault Write Operation")

6. **Log Results**

   Output the collected voltage and fault information through UART.

   ![BMIC Log](images/rm_bmic_log.png "BMIC Operation Log")

   ![UART Log](images/uart_log.png "UART Output Log")

7. **Close BMIC Driver**

   Close the BMIC and UART drivers when the example flow is complete.

### Running the Example

1. Flash the project to the RH850/U2Ax target board.
2. Open a serial terminal on your PC at `115200` baud.
3. Reset or power-cycle the board.
4. Observe the UART log for device count, voltage data, and fault status.

---

## Example Output

The UART output below is a **format example** based on the current example flow. It is provided to illustrate the log layout and should not be treated as a fixed validation dump for every hardware setup.

```text
BMIC Example Project

----------------------------------------
========== Number Device Connected ==========
Devices Connected: 1
===================================

========== Cell Voltages ==========
Cell[01]:  4200 mV   Cell[06]:  4195 mV   Cell[11]:  4188 mV
Cell[02]:  4198 mV   Cell[07]:  4192 mV   Cell[12]:  4187 mV
Cell[03]:  4197 mV   Cell[08]:  4191 mV   Cell[13]:  4186 mV
Cell[04]:  4196 mV   Cell[09]:  4190 mV   Cell[14]:  4185 mV
Cell[05]:  4195 mV   Cell[10]:  4189 mV
-----------------------------------
Pack Voltage : 58800 mV

Over-Voltage Faults (OV):
cell 1: 0   cell 6: 0   cell 11: 0
cell 2: 0   cell 7: 0   cell 12: 0
cell 3: 0   cell 8: 0   cell 13: 0
cell 4: 0   cell 9: 0   cell 14: 0
cell 5: 0   cell 10: 0
===================================

Under-Voltage Faults (UV):
cell 1: 0   cell 6: 0   cell 11: 0
cell 2: 0   cell 7: 0   cell 12: 0
cell 3: 0   cell 8: 0   cell 13: 0
cell 4: 0   cell 9: 0   cell 14: 0
cell 5: 0   cell 10: 0
===================================

Open-Wire Faults (OW):
cell 1: 0   cell 6: 0   cell 11: 0
cell 2: 0   cell 7: 0   cell 12: 0
cell 3: 0   cell 8: 0   cell 13: 0
cell 4: 0   cell 9: 0   cell 14: 0
cell 5: 0   cell 10: 0
===================================
```

---

## API Usage

The example uses the following BMIC API functions in its main flow:

- `RM_BMIC_Open()` to initialize the BMIC driver
- `RM_BMIC_ExecuteScan()` to start voltage or wire scans
- `RM_BMIC_ReadVoltages()` to read cell and pack voltages
- `RM_BMIC_ReadFaultStatus()` to read over-voltage, under-voltage, and open-wire fault status
- `RM_BMIC_Close()` to de-initialize the BMIC driver

See [`bmic_main.c`](e2studio/src/Application/bmic_main.c) for implementation details.

---

## Module Configuration Notes

- **BMIC configuration**
  - `1` device is configured in `configuration.xml`
  - Over-voltage threshold: `4.20 V`
  - Under-voltage threshold: `2.00 V`
  - Internal temperature limit: enabled
  - Scan interval: `4096 ms` by default
- **UART configuration**
  - Baud rate: `115200`
  - `8` data bits, no parity, `1` stop bit
- **ICU configuration**
  - External interrupt for BMIC data ready, falling-edge trigger

---

## Verifying Operation

- Confirm hardware connections and power supply are correct.
- Ensure the BMIC device is awake and ready for communication.
- Open the serial terminal and confirm UART output is printed after reset.
- Check that device count, voltage values, and fault fields are reported without communication errors.

---

## Troubleshooting

- If no output appears, verify UART wiring and terminal settings.
- If BMIC open fails, verify SPI, interrupt, and power connections.
- If reported values look incorrect, review BMIC configuration and the attached evaluation hardware.
