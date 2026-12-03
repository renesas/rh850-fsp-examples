# Introduction

This example demonstrates the use of the Renesas LTSC (Long-Term System Counter) driver on Renesas RH850 MCUs.<br>
The project shows how to initialize the LTSC module, start the free-running 64-bit system counter, retrieve counter information and status, verify counter operation, and properly stop and close the driver.<br>
It is intended as a reference for integrating the LTSC module into embedded applications that require long-term time measurement and timestamp generation.
> **Note:** This example is for reference only. Please evaluate thoroughly in your target environment.

---
## Required Resources

### Hardware

- Renesas RH850 U2B10 MCU (e.g., R7F70254xAFABG-C)
- Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
- E2 debugger

### Software

- FSP version **v1.1.0** or later.
- e2studio **2026-10.1** or later.
- Compiler **CCRH V2.08.00**.
- Example project: ltsc_ep.

---
## FSP Modules Used

| Module Name | Usage                      | Searchable Keyword |
|-------------|----------------------------|--------------------|
| r_ltsc      | LTSC driver for RH850 MCUs | LTSC               |
---

## Main Features Demonstrated
 
- Initialize the LTSC driver.
- Retrieve LTSC timer characteristics.
- Start the LTSC free-running counter.
- Read the current 64-bit counter value and operating status.
- Verify that the counter is incrementing correctly.
- Stop and close the LTSC driver.
---

## Module Configuration Notes
 
This example uses the following LTSC configuration.
 
- The counter start value is set to `0xFFFFFFFF` so that the lower 32-bit counter wraps shortly after the counter starts.<br>
This allows the example to demonstrate the transition into the upper 32-bit counter and verify the combined 64-bit counter value.

### Configure the LTSC module

![LTSC Configuration](./images/LTSC_Configuration.png)

### Code Execution Flow

The application demonstrates a basic LTSC operation using the LTSC driver.<br>
The following steps occur during execution:

1. Initialize the LTSC driver.

   - Open the LTSC instance using `R_LTSC_Open()`.

2. Get LTSC information.
 
   - Retrieve the LTSC timer characteristics using `R_LTSC_InfoGet()`.
   - Use the E2 debugger to inspect the counter direction, clock frequency, and the period values of the lower and upper 32-bit counters.

3. Start the LTSC counter.

   - Start the free-running counter using `R_LTSC_Start()`.

4. Read the counter value.

   - Retrieve the current counter value using `R_LTSC_StatusGet()`.
   - Combine the upper and lower 32-bit values to obtain the complete 64-bit counter value.

5. Verify counter operation.
 
   - Wait for a short period to ensure that the LTSC counter advances before the second read.
   - Read the counter value again.
   - Confirm that the second value is greater than the first value, indicating that the counter is running properly.

6. Verify timer status.
 
   - Verify that the timer state returned by `R_LTSC_StatusGet()` is `TIMER_STATE_COUNTING`.

7. Stop the LTSC counter.

   - Stop the counter using `R_LTSC_Stop()`.

8. Close the LTSC driver.

   - Release LTSC resources using `R_LTSC_Close()`.

## API Usage

The table below lists the LTSC API used at the application layer by this example project.

| API Name         | Usage                                                     |
| -----------------| ----------------------------------------------------------|
| R_LTSC_Open      | Initializes the LTSC driver.                              |
| R_LTSC_InfoGet   | Retrieves LTSC timer information.                         |
| R_LTSC_Start     | Starts the LTSC counter.                                  |
| R_LTSC_StatusGet | Retrieves the current counter value and operating status. |
| R_LTSC_Stop      | Stops the LTSC counter.                                   |
| R_LTSC_Close     | Closes the LTSC driver and releases resources.            |
---

### Running the Example

1. Build and flash the project to the target RH850 MCU.
2. Reset or start the application.
3. The application initializes the LTSC driver and retrieves the LTSC timer information.
4. The application starts the free-running counter.
5. The application reads the initial counter value using `R_LTSC_StatusGet()`.
6. After a short delay, the application reads the counter value again and verifies that the second value is greater than the first value.
7. The application verifies that the timer state is `TIMER_STATE_COUNTING`.
8. The LTSC counter is stopped and the driver is closed.

### Expected Result
 
Use the E2 debugger to inspect the LTSC timer information and counter values.
 
   - The returned LTSC timer information provides the counter direction, clock frequency, and period values of the lower and upper 32-bit counters.
   - Set a breakpoint at `assert(counter_value_2 > counter_value);` in `hal_entry.c`.
   - `counter_value_2` is greater than `counter_value`.
   - No assertion failures occur before the breakpoint is reached.
