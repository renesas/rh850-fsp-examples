# Introduction

This example demonstrates how to use the CADC driver on the RH850 MCUs platform. It showcases the use of driver APIs to configure and operate the ADC (Analog-to-Digital Converter) module with scan group interrupts. In this example, a periodic ADC scan is initiated and completed via hardware, triggering an interrupt when the conversion ends. The result is then read and can be used for further application processing.

> **Note:** This example is for reference only. Please evaluate thoroughly in your target environment.

---

## Required Resources

### Hardware

- Renesas RH850 U2B10 MCUs (R7F70254xAFABG-C)
- Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
- E2 debugger

### Software

- FSP version v1.1.0 or later
- e2studio 2026-10.1 or later
- Compiler CCRH v2.08.00
- Example project: `r_cadc_ep`

---

## Sample Application Configuration

![CADC Example Configuration](images/r_cadc_config1.jpg "CADC Example Configuration")

---

## FSP Modules Used

| Module Name   | Usage                                                                                  | Searchable Keyword |
|---------------|----------------------------------------------------------------------------------------|--------------------|
| r_cadc        | CADC driver for RH850 MCUs                                          | CADC             |


---

### Running the Example
1. Flash the project to the RH850 MCUs board.
   ![Flash the project](images/r_cadc_run_app1.jpg "Flash the project")

2. Add breakpoint to monitor counter value.
   ![Add breakpoint](images/r_cadc_run_app2.jpg "Add breakpoint")

3. Add another breakpoint to monitor counter value.
   ![Add another breakpoint](images/r_cadc_run_app3.jpg "Add another breakpoint")

4. Observe the output: Read value cadc channel 0.
   ![Observe the output](images/r_cadc_read_value_channel0.jpg "Observe the output")
---

## Example Output

```
CADC Example Project


---

## API Usage

The example demonstrates the following CADC API functions:

- `R_CADC_Open()`                  – Initializes the module.
- `R_CADC_ScanCfg()`               – ScanCfg the module.
- `R_CADC_ScanStart()`             – ScanStart the module.
- `R_CADC_ScanStatusGet()`         – ScanStatusGet the module.
- `R_CADC_Read()`                  – Read the module.
- `R_CADC_Stop()`                  – Stop the module.
- `R_CADC_Close()`                 – De-initialize the module.

See [`cadc_u2x_ep.c`](e2studio/src/Application/cadc_u2x_ep.c) for usage details.

---

## Module Configuration Notes

- **CADC configuration:**
  - CADC unit: 0
  - Start source: Software
  - Virtual channel scan range: VC0 to VC0
  - Analog input: AN0P, single-ended
  - Data format: None (`CADC_DATA_FORMAT_NONE`)
  - Unsigned output: Disable
  - Scan configuration: One virtual channel (VC0) is configured

---

## Verifying Operation
- Jumper of PIN_16 of CN17  (CAN000P is connected to PULLUP (3.3V) ) Pin is connected.
- Ensure power is applied.

---

## Troubleshooting
- If CADC open fails, verify power connections and stub code is correct.
- For persistent faults, check CADC configuration.


