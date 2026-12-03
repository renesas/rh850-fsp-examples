# Introduction

The watchdog timer is used to recover from unexpected errors in an application. The watchdog timer must be refreshed periodically in the permitted count window by the application. If the count is allowed to overflow or refresh occurs outside of the valid refresh period, the WDT resets the device.

The project showcases WDT configuration and illustrates how to use the WDT module for monitoring.
> **Note:** This example is for reference only. Please evaluate it thoroughly in your target environment. This example uses WDTB Unit 0. For other configurations, please refer to the FSP User Manual.

---
## Required Resources

### Hardware

* Renesas RH850 U2B10 MCU (e.g., R7F70254xAFABB-C)
* Target Board: Y-RH850-U2B10-TB-RAA271084
* E2 Debugger

### Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.

---
## Hardware Connections:

- The WDTB module does not require any hardware connections.

---

## FSP Modules Used

| Module Name    | Usage                                                                                    | Searchable Keyword   |
| -------------- | ---------------------------------------------------------------------------------------- | -------------------- |
| r_wdt          | WDT configuration and initialization                                                     | WDT                  |

---

## Main Features Demonstrated

- Initialize the WDT driver using `R_WDT_Open()`.
- Start the watchdog in software trigger start mode using `R_WDT_Refresh()`.
- Refresh the watchdog periodically within the configured window.
- Handle the WDT 75% interrupt through `wdt_callback()`.

---

## API Usage

The table below lists the WDT API used at the application layer by this example project.

| API Name                       | Usage                                                   |
| ------------------------------ | ------------------------------------------------------- |
| R_WDT_Open                     | This API is used to initialize the driver.              |
| R_WDT_Refresh                  | This API is used to refresh the WDT.                    |

---

### Module Configuration Notes

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2B10 MCU hardware user manual or by the hardware specification of the wdt used and the actual situation when running the sample application.

1. Configure the Watchdog module with the corresponding settings and functionality.

| Module Property Path and Identifier                               | Default Value                |  Used Value                     |
| ----------------------------------------------------------------- | ---------------------------- | ------------------------------- |
| General &gt; Name                                                 | g_wdt0                       | g_wdt0                          |
| General &gt; Unit                                                 | Unit A                       | Unit 0                          |
| General &gt; Error Mode                                           | Reset Mode                   | Reset Mode                      |
| General &gt; Activation code                                      | Fixed                        | Fixed                           |
| General &gt; Overflow interval time                               | `2^9/WDTBTCKI`               | `2^16/WDTBTCKI`                 |
| Window open function &gt; Window open function mode               | Select window open function  | Use windows open period config  |
| Window open function &gt; Window open period                      | 100%                         | 100%                            |
| Window open function &gt; Start timing of the window open         | 32767                        | 32767                           |
| Window open function &gt; Timing of the WDTB interrupt generation | 32767                        | 32767                           |
| Interrupt &gt; WDT Callback                                       | `NULL`                       | `wdt_callback`                  |
| Interrupt &gt; 75% Interrupt                                      | Disabled                     | Enabled                         |
| Interrupt &gt; 75% Interrupt Priority                             | Priority 12                  | Priority 12                     |

![WDT Stack  Configuration setting](./images/WDT_configuration.png)

---

## Verifying operation ##

### Import Example Project

1. Open e2studio.
2. Go to File -> Import -> General -> Existing Projects into Workspace.
3. Select the project and click Finish.
4. Generate project content in configuration tool.
5. Build the project.

### Code Execution Flow  

The application demonstrates WDT interrupt handling and watchdog counter refresh using the WDT driver. The following steps occur during execution:

1. **Initialize the WDT driver**
   - Open the watchdog instance using `R_WDT_Open()`.

2. **Start the watchdog**
   - In software trigger start mode, call `R_WDT_Refresh()` to start the watchdog counter.

3. **Wait for the WDT interrupt**
   - Wait until the watchdog counter reaches the configured interrupt threshold.
   - The WDT interrupt invokes `wdt_callback()`.
   - The callback sets `g_wdt_interrupt_triggered` to `true`.

4. **Handle the interrupt**
   - The application detects that `g_wdt_interrupt_triggered` is `true`.
   - Clear `g_wdt_interrupt_triggered` to prepare for the next interrupt cycle.

5. **Refresh the watchdog**
   - Call `R_WDT_Refresh()` before the watchdog counter overflows.
   - The watchdog counter restarts and begins the next cycle.

6. **Repeat the operation**
   - The application waits for the next WDT interrupt and refreshes the watchdog again.
   - The device continues running without a watchdog reset.

### Expected Result

1. Start debugging and set a breakpoint inside `wdt_callback()`.
2. Set another breakpoint at the `R_WDT_Refresh()` call after the callback flag is detected.
3. Run the application.
4. Verify that the debugger reaches the breakpoints in the following repeating order:

   `wdt_callback()` -> `R_WDT_Refresh()` ->`wdt_callback()` ->`R_WDT_Refresh()`

5. Verify that `g_wdt_interrupt_triggered` changes from `false` to `true` in `wdt_callback()` and is cleared before the next watchdog cycle.
6. Verify that the MCU continues running without a watchdog reset.

> **Note:** Do not set a breakpoint inside the waiting loop because halting the CPU can affect interrupt timing and watchdog behavior.
---