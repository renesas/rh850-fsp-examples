# Introduction

This example demonstrates how to use the ADCJ driver on the RH850 MCUs platform. It showcases the use of driver APIs to configure and operate the ADC (Analog-to-Digital Converter) module with scan group interrupts. In this example, a periodic ADC scan is initiated and completed via hardware, triggering an interrupt when the conversion ends. The result is then read and can be used for further application processing.

> **Note:** This example is for reference only. Please evaluate thoroughly in your target environment.

---

## Required Resources

### Hardware

- Renesas RH850 U2A16 MCU (R7F702300BEBBC-C)
- Common Main Board for RH850 MCUs (Y-COMMON-MB-T1-V1)
- Piggyback Board: Y-RH850-U2A-516PIN-PB-T1-V1
- E2 debugger

### Software

- FSP version v1.1.0 or later.
- e2studio 2026-10.1 or later.
- Compiler CCRH v2.08.00
- Example project: `r_adcj_u2x_ep`

---

## Sample Application Configuration

![ADCJ Example Configuration](images/r_adcj_config1.jpg "ADCJ Example Configuration")

---

## FSP Modules Used

| Module Name   | Usage                                                                                  | Searchable Keyword |
|---------------|----------------------------------------------------------------------------------------|--------------------|
| r_adcj        | ADCJ driver for RH850 MCUs                                          | ADCJ             |


---

### Running the Example
1. Flash the project to the RH850 MCUs board.
   ![Flash the project](images/r_adcj_run_app1.jpg "Flash the project")

2. Add breakpoint to monitor counter value.
   ![Add breakpoint](images/r_adcj_run_app2.jpg "Add breakpoint")

3. Add another breakpoint to monitor counter value.
   ![Add another breakpoint](images/r_adcj_run_app3.jpg "Add another breakpoint")

4. Observe the output: Read value adcj channel 0.
   ![Observe the output](images/r_adcj_read_value_channel0.jpg "Observe the output")
---

## Example Output

```
ADCJ Example Project


---

## API Usage

The example demonstrates the following ADCJ API functions:

- `R_ADCJ_Open()`                  – Initializes the module.
- `R_ADCJ_ScanCfg()`               – ScanCfg the module.
- `R_ADCJ_ScanGroupStart()`        – ScanGroupStart the module.
- `R_ADCJ_ScanGroupStatusGet()`    – ScanGroupStatusGet the module.
- `R_ADCJ_Read()`                  – Read the module.
- `R_ADCJ_CallbackSet()`           – CallbackSet the module.
- `R_ADCJ_Close()`                 – De-initialize the module.

See [`adcj_u2x_ep.c`](e2studio/src/Application/adcj_u2x_ep.c) for usage details.

---

## Module Configuration Notes

- **ADCJ configuration:**
  - ADCJ unit: 0
  - Suppend Method: Synchronous
  - Data format: 12-bit Unsigned Integer Right Justified
  - Addition Count Select: Addition Twice
  - Sampling Period Select: 18 States
  - Extended Sampling Period Select: 60 States
  - Clear After Read Setting: Disable
  - Scan Group 0: Enable

---

## Verifying Operation
- Jumper of PIN_A26 of CN14  (AP0_0 is connected to PULLUP (5V) ) Pin is connected.
- Jumper of PIN_C25 of CN14  (AP0_1 is connected to PULLUP (5V) ) Pin is connected.
- Ensure power is applied.

---

## Troubleshooting
- If ADCJ open fails, verify power connections and stub code is correct.
- For persistent faults, check ADCJ configuration.


