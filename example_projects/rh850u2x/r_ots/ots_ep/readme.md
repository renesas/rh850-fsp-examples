# Introduction

This example demonstrates the use of the Temperature Sensor (OTS) driver on the Renesas RH850 MCUs. The project showcases temperature measurement and retrieves the measurement value, state and level.

> **Note:** This example is for reference only. Please evaluate thoroughly in your target environment. For other configurations, please refer to the FSP User Manual.

---
## Required Resources

### Hardware

- Renesas RH850 U2B10 MCU (e.g., R7F70254xAFABG-C)
- Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
- E2 debugger

### Software

- FSP version **v1.1.0** or later.
- e2studio **2026-10.1** or later.
- Compiler **CCRH v2.08.00**.

---
## FSP Modules Used

| Module Name  | Usage                                                            | Searchable Keyword  |
|--------------|------------------------------------------------------------------|---------------------|
| r_ots        | OTS driver for temperature sensor measurement                    | OTS                 |
| r_ioport     | Pin configuration and initialization                             | IOPORT              |
---

## Main Features Demonstrated

- **Temperature measurement and retrieves the measurement value, state and level**
---

### Module Configuration Notes

This example uses the following OTS configurations:

##### Configure the OTS module.

![OTS Configuration](./images/OTS_Configuration.png)

### Code Execution Flow

The application demonstrates a simple temperature measurement operation using the OTS driver. The following steps occur during execution:

1. **Initialize OTS drivers**
   - The OTS instance is opened using `R_OTS_Open()`.

2. **Start temperature measurement**
   - Start a temperature measurement by using `R_OTS_MeasurementStart()`.

3. **Wait for measurement completion**
   - When the measurement is completed, the OTS interrupt is generated.
   - The configured callback function `ots_measurement_end_callback()` is invoked and sets a completion flag.
   - The application waits for this flag before proceeding.

4. **Get the current measurement value**
   - Get the measurement value by using `R_OTS_MeasurementValueGet()`.
 
5. **Get the current sensor status**
   - Get the current sensor state and temperature level by using `R_OTS_StatusGet()`.
 
6. **Stop temperature measurement**
   - Stop temperature measurement by using `R_OTS_MeasurementStop()`.
 
7. **Close the OTS driver**
   - Close the OTS driver by using `R_OTS_Close()`.

## API Usage

The table below lists the OTS API used at the application layer by this example project.

| API Name                     | Usage                                                  |
| -----------------------------| -------------------------------------------------------|
| R_OTS_Open                   | Initializes the OTS driver.                            |
| R_OTS_MeasurementStart       | Starts the temperature measurement.                    |
| R_OTS_MeasurementValueGet    | Gets the current measurement value.                    |
| R_OTS_StatusGet              | Gets the current status.                               |
| R_OTS_MeasurementStop        | Stops the temperature measurement.                     |
| R_OTS_Close                  | Closes the OTS driver.                                 |
---

## Running the Example

1. Import the example project into e² studio.
2. Build the project and confirm that compilation completes successfully.
3. Connect the target board using an E2 emulator/debugger.
4. Program the device and start a debug session.
5. Set a breakpoint at the `R_OTS_MeasurementStop()` call in `hal_entry.c`.
6. Run the application and wait until execution stops at the breakpoint.
7. Verify the measurement results in the **Variables** or **Expressions** view:
   - `result.temperature` contains the measured temperature value.
   - `status.level` indicates the temperature level relative to the configured thresholds.
   - `status.state` is `TEMPERATURE_SENSOR_STATE_OPERATE`.
8. Confirm that the measured temperature is within the configured normal range. With the configuration shown in this example, the thresholds are:
   - High A: 65/60
   - High B: 45/40
   - Low A: 0/-5

   Therefore, when the measured temperature is within the configured normal range, `status.level` should be `TEMPERATURE_SENSOR_LEVEL_NORMAL`.

