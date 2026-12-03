# DSMIF Example Project for RH850 U2Bx

## Introduction

This example project demonstrates the Delta-Sigma Modulator Interface (DSMIF) module on the Renesas RH850 U2Bx microcontroller.

> **Note:** This software is provided for reference purposes only. Renesas Electronics Corporation does not guarantee its operation. Perform a thorough evaluation in a suitable environment before using it in a production application.

## Required Resources

### Hardware

- Renesas RH850 U2B10 MCUs (R7F70254xAFABG-C)
- Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
- E2 Debugger

### Software

- FSP version v1.1.0 or later.
- e2studio 2026-10.1 or later.
- Compiler CCRH v2.08.00
- Example project: `r_dsmif_ep`

### Related Collateral

None.

## Project Notes

### Sample Application Block Diagram

None.

## FSP Modules Used

| Module | Description |
|---|---|
| `r_dsmif` | Driver module for DSMIF and the DSMIF filter option (DSMOP). |
| DSMIF IP | Supports two channels connected to external delta-sigma modulators. It filters and converts high-sampling-rate 1-bit delta-sigma data streams into lower-rate 16-bit digital data. |
| DSMOP | DSMIF filter option that extends DSMIF functionality through post-filtering (FIR0 and FIR1), DDR sampling, external I/O port selection, and channel 0/1 comparison for functional safety. |

For more information about these modules, refer to the FSP User Manual.

## API Usage

| API | Description |
|---|---|
| `R_DSMIF_Open` | Initializes the DSMIF module. |
| `R_DSMIF_CallbackSet` | Sets the callback function invoked when an event occurs. |
| `R_DSMIF_ScanStart` | Starts all configured DSMIF channels. |
| `R_DSMIF_ScanStop` | Stops a scan that was started by software. |
| `R_DSMIF_Read` | Reads the most recent result from a channel. |
| `R_DSMIF_Read32` | Reads the most recent conversion result from a channel as a 32-bit value. |
| `R_DSMIF_ScanStatusGet` | Returns the status of a scan started by software. |
| `R_DSMIF_Close` | Stops any active scan, disables interrupts, and powers down the DSMIF peripheral. |

### Unsupported APIs

The following APIs are not supported by DSMIF:

- `R_DSMIF_Calibrate`
- `R_DSMIF_OffsetSet`
- `R_DSMIF_InfoGet`
- `R_DSMIF_ScanCfg`
- `R_DSMIF_ScanGroupStart`

## Verifying Operation

The following signals are used by the DSMIF interface:

| Signal | Description |
|---|---|
| `DSMIF_DSMDAT` | Input data from the delta-sigma modulator. |
| `DSMIF_DSMCLKOUT` | Output clock to the delta-sigma modulator. |
| `DSMIF_DSMCLKIN` | Input clock from the delta-sigma modulator. |

### Hardware Connections

The following hardware is required to run the project:

- RH850 U2Bx MCU board
- E2 Debugger
- Connection wires

## Running the Example

1. Flash the project to the RH850 U2Bx MCU board.

   ![Flash the project](images/r_dsmif_run_app.png)

2. Confirm that `R_DSMIF_Open` returns `FSP_SUCCESS`.

   ![Checkpoint 1: DSMIF Open](images/CheckPoint_1.png)

3. Confirm that the DSMIF scan starts successfully and returns `FSP_SUCCESS`.

   ![Checkpoint 2: DSMIF Scan Start](images/CheckPoint_2.png)

4. Confirm that DSMIF error detection returns `FSP_SUCCESS`.

   ![Checkpoint 3: DSMIF Error Detection](images/CheckPoint_3.png)

5. Confirm that `R_DSMIF_Close` returns `FSP_SUCCESS`.

   ![Checkpoint 4: DSMIF Close](images/CheckPoint_4.png)
