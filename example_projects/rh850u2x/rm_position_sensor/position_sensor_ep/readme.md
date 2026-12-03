# Introduction

This example demonstrates the use of the Renesas Inductive Position Sensor (IPS) driver with the RAA2P4500C device on the RH850 U2x platform. The project showcases how to measure absolute rotary, linear, or arc positions of a metallic target using inductive sensing technology. It illustrates the configuration of the transmitter and receiver coils, acquisition of sensor signals via I²C interfaces, and the processing of eddy current responses to determine target position. Results are reported via UART for monitoring.

> **Note:** This example is for reference only. Please evaluate thoroughly in your target environment.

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

![Position Sensor Example Block Diagram](images/rm_position_sensor_blockdiagram.png "Position Sensor Example Block Diagram")

---

## FSP Modules Used

| Module Name   | Usage                                                                                  | Searchable Keyword |
|---------------|----------------------------------------------------------------------------------------|--------------------|
| rm_position_sensor       | Position Sensor IC driver for RAA2P4500C                                    | POSITION SENSOR    |
| r_rlin3_uart             | UART driver for serial output                                               | UART               |
| r_ioport                 | Pin configuration and initialization                                        | IOPORT             |

---

## Main Features Demonstrated

- **Set NVM Configuration:**  
  Configures the non-volatile memory settings for the position sensor, allowing for customized sensor behavior during operations.

- **Read Position:**  
  Retrieves and reports the current position detected by the sensor.

- **Set Zero Position:**  
  Calibrates the sensor to define the zero reference point, ensuring accurate position readings.

- **Set Linearization:**
  Adjusts the sensor linearization settings to improve measurement accuracy across its range.
---

## Operation

### Hardware Connections

- Connect the RAA2P4500C board to the RH850 U2A board.
- Connect the UART TX pin to your PC using a UART-to-USB converter (or use the onboard UART if available).
![Hardware Connections](images/rm_position_sensor_hw_connection.png "Hardware Connections")
> **Note:** Need to short the two pins marked (1) together and connect them to the SCL line in order to enable I²C communication.

### Running the Example

1. Flash the project to the RH850 U2A board.
2. Open a serial terminal on your PC (115200 baud, 8N1).
3. Observe the output: position sensor status and angle-related information will be printed.

---

## Example Output

```
POSITION SENSOR Example Project

-----------------------------------------------
Set NVM Configuration successfully!

-----------------------------------------------
POSITION SENSOR

-----------------------------------------------
Angle      : 6672
Angle Gain : 8
===============================================

Set sensor position to zero successfully!

-----------------------------------------------
POSITION SENSOR After setting to zero position
Angle      : 0
Angle Gain : 8
===============================================

Set linearization points successfully!
===============================================
```
---

## API Usage

The example demonstrates the following POSITION SENSOR API functions:

- `RM_POSITION_SENSOR_Open()` – Initialize the POSITION SENSOR driver and hardware.
- `RM_POSITION_SENSOR_NVM_Configuration()` – Configures the non-volatile memory settings for the position sensor.
- `RM_POSITION_SENSOR_ReadPosition()` – Read current position sensor.
- `RM_POSITION_SENSOR_SetZeroPosition()` – Set position of sensor to zero.
- `RM_POSITION_SENSOR_SetLinearization()` – Set linearization settings.
- `RM_POSITION_SENSOR_Close()` – De-initialize the POSITION SENSOR driver.

See [`position_sensor_main.c`](e2studio/src/Application/position_sensor_main.c) for usage details.

---

## Module Configuration Notes

- **POSITION SENSOR configuration:**  
 - Output Configuration:	I2C

- **I2C configuration:**  
  - Slave Address:	0x70
  - SCL:	P10_1
  - SDA:	P10_0

> **Note:**
For the functioning of the I2C Master:
    1. SDA pin and SCL pin must configure output type as n-ch open drain.
    2. The value of the external pull-up resistor depends on the I2C bus speed.
- **UART configuration:**  
    - Baudrate: 115200
  - 8 data bits, no parity, 1 stop bit

---

## Verifying Operation

- Ensure all hardware connections are correct and power is applied.

---

## Troubleshooting

- If no output appears, check UART wiring and terminal settings.

---

## References

- [RAA2P4500C Datasheet](https://www.renesas.com/en/document/dst/raa2p4500-datasheet)

---