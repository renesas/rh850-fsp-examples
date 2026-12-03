# Introduction

This example illustrates the use of the Renesas VMON (Voltage Monitor) driver on the RH850 U2x MCU platform. The project demonstrates how to check for high and low voltage violations of power supply using the VMON module. This project is intended to serve as a reference for integrating VMON into embedded applications.

> **Note:** The targeted software for this application is only to be used as reference purposes only and Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out a thorough evaluation in a suitable environment.

---
## Required Resources

### Hardware

* Renesas RH850 U2B10 MCU (e.g., R7F70254xAFABG-C)
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
* E2 Debugger

### Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.

---
## FSP Modules Used

| Module Name | Usage                                     | Searchable Keyword |
| ----------- | ----------------------------------------- | ------------------ |
| r_vmon      | VMON driver for violation voltage monitor | VMON               |
| r_ioport    | Pin configuration and initialization      | IOPORT             |
---

## Main Features Demonstrated

- This code example demonstrates how to use the VMON module to perform diagnostic checks. The example verifies that simulated voltage violations (both overvoltage and undervoltage) trigger the expected behavior.
---

### Module Configuration Notes

This example uses the following VMON configurations:

1. Configure the VMON module.
This section describes FSP Configurator properties which are important or different than those selected by default.

| Module        | Parameter                                                                       | Default Value |  Used Value   |
| ------------- | ------------------------------------------------------------------------------- | :-----------: | :-----------: |
| VMON (r_vmon) | Common > Parameter checking                                                     | Default (BSP) |    Enabled    |
| VMON (r_vmon) | Module g_vmon VMON Driver on (r_vmon) > General > Name                          |    g_vmon     |    g_vmon     |
| VMON (r_vmon) | Module g_vmon VMON Driver on (r_vmon) > Diagnostics >  VMON diagnostics select  | Both Detector | Both Detector |
| VMON (r_vmon) | Module g_vmon VMON Driver on (r_vmon) > Diagnostics > VMON diagnostics filter   |    Enable     |    Enable     |

![VMON Configuration](./images/VMON_Configuration.png)

 **Note:** VMON-related voltage detection functions are disabled by default through OPBT4 option byte settings. Before running this example, ensure that the
 required voltage detection options are enabled and programmed to the target device.

 If the option bytes are not configured correctly, the example project may return `FSP_ERR_VMON_DIAGNOSTIC_FAIL`.

 Configure OPBT4 according to the target device hardware user's manual before executing the example. The screenshot below shows the default OPBT4 values, where every boxed voltage detection option is set to **disable**. Change the boxed options to **enable** before you run the example.

 ![VMON_Configuration_OPBT4](./images/VMON_Configuration_OPBT4.png)

 
Refer to **API Reference → BSP → MCU Board Support Package → BSP Option Byte Configuration** for detailed programming instructions.

### Code Execution Flow

The application demonstrates a simple VMON operation using the VMON driver. The following steps occur during execution:

1. **Initialize VMON drivers**
   - The VMON instance is opened using `R_VMON_Open()`.

2. **VMON Diagnosis**
   - The VMON instance is diagnosed using `R_VMON_Diagnosis()`.

3. **Close the VMON driver**
   - Close the VMON driver by using `R_VMON_Close()`.

## API Usage

The table below lists the VMON API used at the application layer by this example project.

| API Name               | Usage                                                                                              |
| ---------------------- | -------------------------------------------------------------------------------------------------- |
| R_VMON_Open            | This API is used to initialize the driver.                                                         |
| R_VMON_Diagnosis       | This function enables diagnostic mode, checks for voltage violations, and clears diagnostic flags. |
| R_VMON_Close           | This API is used to close the driver.                                                              |

---
