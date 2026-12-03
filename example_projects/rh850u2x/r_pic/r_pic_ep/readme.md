# PIC Example Project for RH850 U2B

## Introduction

This example demonstrates the Renesas Peripheral Interconnect Controller (PIC) driver on the RH850 U2B microcontroller.

The project demonstrates the PIC simultaneous-start trigger function, which starts TAUD0 Channel 0 through an internal PIC trigger.

> **Note:** This example is provided for reference only. Evaluate it thoroughly in your target environment before production use. The example assigns the PIC simultaneous-start trigger to the TAUD0 Channel 0 start input. For other functions, refer to the FSP User Manual.

## Required Resources

### Hardware

- Renesas RH850 U2A16 MCU (R7F702300BEBBC-C)
- Common Main Board for RH850 MCUs (Y-COMMON-MB-T1-V1)
- E2 Debugger

### Software

- FSP version v1.1.0 or later
- e2studio 2026-10.1 or later
- Compiler CCRH v2.08.00
- Example project: `r_pic_ep`

## Hardware Connections

No external wiring is required. The PIC distributes an internal simultaneous-start trigger to TAUD0.

## FSP Modules Used

| Module | Description |
|---|---|
| `r_pic` | Provides the PIC simultaneous-start trigger function for TAUD. |
| `r_taud` | Configures TAUD0 Channel 0 as a timer started by the PIC trigger. |

For more information, refer to the FSP User Manual.

## Operation

### Features Demonstrated

- **PIC simultaneous-start trigger**
  The PIC trigger starts TAUD0 Channel 0.

- **Timer verification through callbacks**
  The TAUD callback counts `TIMER_EVENT_CYCLE_END` events to confirm that TAUD0 started after the PIC trigger.

### Expected Results

| Item | Expected Result | Condition | Description |
|---|---|---|---|
| `g_timer_callback_0` | `0` | Before PIC is opened or triggered | Confirms that TAUD0 does not start before the PIC trigger. |
| `g_timer_callback_0` | Greater than `0` | After the PIC simultaneous-start trigger | Confirms that TAUD0 started and reached `TIMER_EVENT_CYCLE_END`. |
| API return values | `FSP_SUCCESS` | Throughout execution | Confirms that all driver API calls completed successfully. |
| Program execution | Completes without timeout or error | After post-trigger monitoring | Confirms that all checkpoints passed. |

## API Usage

| API | Description |
|---|---|
| `R_PIC_Open` | Initializes the PIC driver. |
| `R_PIC_Close` | Closes the PIC driver. |
| `R_TAUD_Open` | Initializes the TAUD driver. |
| `R_TAUD_Close` | Closes the TAUD driver. |

## Module Configuration Notes

This section describes FSP Configurator settings that differ from the default configuration.

The values are selected based on the RH850 U2B Hardware User Manual, the connected hardware specification, and the operating conditions of the sample application.

### PIC Configuration

The example configures the PIC to route a simultaneous-start trigger to TAUD0 Channel 0. This allows the PIC to control when the timer starts.

| Configuration Path | Default Value | Used Value | Reason |
|---|---:|---:|---|
| `configuration.xml > g_pic > Properties > Simultaneous Start Trigger > PIC10 > TAUD0 > Start Trigger for CH0 of TAUD0` | Disabled | Enabled | Allows PIC to start TAUD0 Channel 0. |
| `configuration.xml > g_pic > Properties > Simultaneous Start Trigger > PIC10 > Simultaneous Start Trigger` | Disabled | Enabled | Enables the simultaneous-start trigger in PIC10. |
| `configuration.xml > g_pic > Properties > Simultaneous Start Trigger > Simultaneous Start Trigger` | Disabled | Enabled | Enables the PIC simultaneous-start trigger function. |

### TAUD Configuration

TAUD0 Channel 0 is configured with a 1000 ms period. It is started by the PIC simultaneous-start trigger. The `example_callback_0` callback increments a counter for each `TIMER_EVENT_CYCLE_END` event.

| Configuration Path | Default Value | Used Value | Reason |
|---|---:|---:|---|
| `configuration.xml > g_timer0 > Properties > General > Period Unit` | Raw Count | Milliseconds | Expresses the timer period in milliseconds. |
| `configuration.xml > g_timer0 > Properties > General > Period` | `0x1000` | `1000` | Sets the timer period to 1000 ms. |
| `configuration.xml > g_timer0 > Properties > Interrupts > Interrupts and Start Trigger Settings` | Interrupt generated when counting starts | Interrupt not generated when counting starts | Prevents a TAUD callback when the timer starts. |
| `configuration.xml > g_timer0 > Properties > Interrupts > Callback` | `NULL` | `example_callback_0` | Counts `TIMER_EVENT_CYCLE_END` events after the PIC-triggered start. |
| `configuration.xml > g_timer0 > Properties > Interrupts > Priority` | Disabled | Priority 15 | Sets the TAUD interrupt priority. |

## Code Execution Flow

1. **Open TAUD without starting it**
   - Open `g_timer0`.

2. **Perform a pre-PIC check**
   - Set the timeout to twice the TAUD period.
   - Wait for the timeout window.
   - Confirm that the callback counter remains `0`.
   - If the counter is greater than `0`, report an error because the timer started before the PIC trigger.

3. **Open PIC**
   - Call `R_PIC_Open()`.
   - Enable the simultaneous-start trigger for TAUD0.

4. **Trigger and monitor TAUD**
   - The `example_callback_0` callback increments the counter for every `TIMER_EVENT_CYCLE_END`.
   - Monitor the counter with a timeout.
   - Confirm that the counter becomes greater than `0`.

5. **Close modules**
   - Call `R_PIC_Close()`.
   - Call `R_TAUD_Close()`.

## Running the Example

1. Flash the project to the RH850 U2B MCU board.

   ![Flash the project](images/r_pic_run_app.png)

2. Confirm that `R_PIC_Open` returns `FSP_SUCCESS`.

   ![PIC Example Project Checkpoint 1](images/CheckPoint_1.png)

3. Confirm that `R_PIC_Close` returns `FSP_SUCCESS`.

   ![PIC Example Project Checkpoint 2](images/CheckPoint_2.png)
