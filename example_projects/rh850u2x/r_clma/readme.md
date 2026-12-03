# Introduction

This example demonstrates the use of the Renesas CLMA (Clock Monitor) driver on the RH850 U2B10 platform.  
The project showcases how to initialize a CLMA channel, enable the clock monitoring function, and perform a built-in self-test to verify proper error detection capability.  

It is intended as a reference for integrating CLMA into embedded applications where reliable clock supervision is required.

> **Note:** This example is for reference only. Please evaluate thoroughly in your target environment. For other configurations, please refer to the FSP User Manual.

---
## Required Resources

### Hardware

- Renesas RH850 U2B MCU board (or compatible hardware)
- Common Main Board for RH850 U2Bx (Y-COMMON-MB-T1-V1)
- Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1 (or equivalent)
- E2 debugger (for flashing and debugging)

### Software

- FSP version **v1.1.0** or later.
- e2studio **2026-10.1** or later.
- Compiler **CCRH v2.08.00**.
- Example project: `clma_loopback_ep`

---
## FSP Modules Used

| Module Name  | Usage                                                            | Searchable Keyword  |
|--------------|------------------------------------------------------------------|---------------------|
| r_clma       | CLMA driver performs built-in automatic testing to verify fault detection | CLMA                 |
---

## Main Features Demonstrated

- **Perform automated integration testing to verify error detection**  
---


### Module Configuration Notes
This section describes FSP Configurator properties.

1. Add the CLMA stack (New Stack → Monitoring → Clock Monitor Driver on r_clma)

![CLMA Stack add](./images/r_clma_add_stack.png)

Note:
- This for reference only, a CLMA stack has been added in this example project, do not need to add another one.

2. Configure the CLMA module.

![CLMA_Configuration](./images/r_clma_config.png)

### Code Execution Flow

The application demonstrates the operation of the CLMA (Clock Monitor Circuit) through two primary functions: `clma_selftest_example` and `clma_basic_example`. The execution steps are as follows:

---

#### **1. Self-Test Workflow (`clma_selftest_example`)**
This routine is used to verify the integrity of the monitoring hardware itself.

1. **Initialize CLMA driver**
   - The CLMA instance is opened and configured using `R_CLMA_Open()`.
2. **Enable self-diagnosis of the Clock Monitor**
   - Enable self-diagnosis of the Clock Monitor by calling `R_CLMA_SelfTest()`.
3. **Close the CLMA driver**
   - The module is deactivated and resources are released using `R_CLMA_Close()`.

---

#### **2. Basic Monitoring Workflow (`clma_basic_example`)**
This routine performs the actual real-time monitoring of the system clock.

1. **Initialize CLMA driver**
   - The CLMA instance is opened for standard operation using `R_CLMA_Open()`.
2. **Enable the clock monitor**
   - Frequency monitoring is activated by calling `R_CLMA_Enable()`.
3. **Close the CLMA driver**
   - The driver is safely closed using `R_CLMA_Close()`.

---

## API Usage

The table below lists the Clock Monitor API used at the application layer by this example project.

| API Name                       | Usage                                                                  |
| ------------------------------ | -----------------------------------------------------------------------|
| R_CLMA_Open                    | This API is used to initialize the driver.                             |
| R_CLMA_Enable                  | This API is used to enabling the clock monitor.                        |
| R_CLMA_SelfTest                | This API is used to enabling self-diagnosis of the Clock Monitor.      |
| R_CLMA_Close                   | This API is used to close the driver.                                  |
---
### Running the Example

1. Flash the project to the RH850 U2B10 board
2. The example will automatically run and initialize the CLMA module.
3. The clock monitor is enabled and a self-test is executed to verify error detection capability.
4. Check the g_selfTestStatus variable to confirm the self-test result.
---
