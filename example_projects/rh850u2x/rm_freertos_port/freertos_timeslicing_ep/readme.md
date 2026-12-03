# Introduction #

This example demonstrates how to use the FreeRTOS Port on the RH850 U2A16 microcontroller.

### Example 1 ###

Timer Expiration:<br>
The FreeRTOS port shall support time delays using SysTick.<br>
Delay for 50 ticks. If this returns, delays are working.

### Example 2 ###

Time Slicing:<br>
Set up two tasks at the same priority. Each task increments a counter in a loop.<br>
Run them for 1 second. Verify the counter values are within 33.33 percent of each other.

## Required Resources ##

To build and run the FreeRTOS example project, the following resources are needed:

### Hardware ###

* Renesas RH850 U2A16 MCU (R7F702300BEBBC-C)
* Piggyback Board: Y-RH850-U2A-516PIN-PB-T1-V1
* E2 debugger

### Software ###

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH V2.08.00**.
* Example project: freertos_timeslicing_ep.

## FSP Modules Used ##

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name      | Usage | Searchable Keyword |
|------------------|-------|--------------------|
| rm_freertos_port | FreeRTOS Port (rm_freertos_port) is a small, open-source of FreeRTOS that provides the standard FreeRTOS configurations and hardware stack monitor. The FreeRTOS Port does not provide any interfaces to the user.<br>Consult the FreeRTOS documentation at https://www.freertos.org/Documentation/00-Overview for further information.| RTOS |

## Module Configuration Notes ##

The table below lists the configurations that are different than default.

**The FreeRTOS configuration (Properties of New Thread):**

|Parameter                                                | Default Value | Used Value |
|---------------------------------------------------------|---------------|------------|
| Common > General > Use Memory Protection Unit (MPU)     | Disabled      | Enabled    |
| Common > General > Use Time Slicing                     | Disabled      | Enabled    |
| Common > Memory Allocation > Support Dynamic Allocation | Disabled      | Enabled    |
| Common > Memory Allocation > Total Heap Size            | 1024          | 10240      |
| Thread > Stack size (bytes)                             | 1024          | 10240      |

## API Usage ##

The following FreeRTOS APIs are used in this example:

| API Name           | Usage                                                                    |
| ------------------ | -------------------------------------------------------------------------|
| xTaskGetTickCount  | Returns the current value of the RTOS tick counter.                      |
| vTaskDelay         | Delay a task for a given number of ticks.                                |
| xTaskCreateStatic  | Create a new task and add it to the list of tasks that are ready to run. |
| vTaskDelete        | Remove a task from the RTOS kernels management.                          |

## Verifying operation ##

### Hardware Connections ###

None.

### Note for create a new FreeRTOS Project

1. In **RTOS Selection** option, should choose to use FreeRTOS.

   ![RTOS Selection](images/freertos_create_project_1.png "RTOS Selection")

2. In **FSP Configuration**, add a **New Thread** and a stack of **RTOS > FreeRTOS Heap 4**.<br>
Then, configure the FreeRTOS configuration via **Properties of New Thread**.

   ![FSP Configuration 1](images/freertos_create_project_2.png "FSP Configuration 1")

   ![FSP Configuration 2](images/freertos_create_project_3.png "FSP Configuration 2")

   ![FSP Configuration 3](images/freertos_create_project_4.png "FSP Configuration 3")

### Running the Example

1. Flash the project to the RH850 U2A16 board.
2. Reset the board.
3. Add breakpoints, add watch expression for each variable and observe the variable value.<br>
Please refer to the pictures below for **example results**:

* **Example 1 - Timer Expiration:**<br>
  The **start** variable receives the current tick count value.
  After 50 ticks, the **end** variable should be **50 ticks greater** than the **start** variable.

   ![Example 1](images/freertos_debug_example_1.png "Example 1")

* **Example 2 - Time Slicing:**<br>
  Create two tasks with the **same priority**.<br>
  Run these tasks for 1 second using **vTaskDelay**.<br>
  Then, verify that the difference between the two tasks' counters is **within a 33.33% deviation range**.

   ![Example 2](images/freertos_debug_example_2.png "Example 2")
