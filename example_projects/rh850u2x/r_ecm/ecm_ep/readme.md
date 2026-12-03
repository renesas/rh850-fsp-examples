# Introduction

This document describes how to configure and run an ECM peripheral example on Renesas RH850 U2Bx MCUs. It covers hardware requirements, configuration, API usage, and operation sequence.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources

To build and run the ECM example project, the following resources are needed.

### Hardware

* Renesas RH850 U2B10 MCUs (e.g., R7F70254xAFABB-C)
* Target Board: Y-RH850-U2B10-TB-RAA271084
* E2 debugger

### Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.

## Hardware Connections:

None

## Related Collateral References

None

# Project Notes

## Sample Application Block Diagram

None

## FSP Modules Used

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name | Function                 | Searchable Keyword |
| ----------- | ------------------------ | ------------------ |
| r_ecm	      | The Error Control Module | ------------------ |

## Module Configuration Notes

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2Bx MCUs hardware user manual or by the hardware specification of the ECM used and the actual situation when running the sample application.

| Module       | Parameter                         | Default Value   | Used Value                      |
| -------------| ----------------------------------| :-------------: | :-----------------------------: |
| ECM (r_ecm)  | Interrupt Notification/Instance 1 | None            | sDMAC0 channel 0 compare error  |
| ECM (r_ecm)  | Interrupt type/Instance 1         | None            | None                            |
| ECM (r_ecm)  | Callback                          | NULL            | ecm_example_callback            |

ECM configurator properties

![ecm](images/ecm_stack_config.png "ecm Sample Application Source Project")

Select Interrupt Notification for error source sDMAC0 channel 0 compare error.

![ecm](images/ecm_driver_config1.png "ecm Sample Application Source Project")

Keep the sDMAC0 channel 0 compare error checkbox unselected to use the default Maskable (EI level) interrupt.

![ecm](images/ecm_driver_config2.png "ecm Sample Application Source Project")

## API Usage

The table below lists the ECM API used at the application layer by this example project.

| API Name                       | Usage                                                 |
| ------------------------------ | ----------------------------------------------------- |
| R_ECM_Open                     | Open (initialize) the ECM driver.                     |
| R_ECM_PseudoErrorGenerate      | Generate the Pseudo Error to trigger interrupt.       |
| R_ECM_Close                    | Close (release) the ECM driver.                       |
| R_BSP_SoftwareDelay            | Delay BSP software to waiting interrupt.              |

## Verifying operation

### Import Example Project

1. Open e2studio.
2. Importing the Example project
3. Generate project content in configuration tool.
4. Build the project.

###### Code Execution Flow

The application demonstrates a simple ECM operation using the ECM. The following steps occur during execution:

**1:** Open ECM driver
- Call R_ECM_Open() with control and config from g_ecm0_ctrl.
- Check return value with assert.

**2:** Generate the Pseudo Error to trigger interrupt
- Call R_ECM_PseudoErrorGenerate().
- Check return value.

**3:** Wait for interrupt to complete
- Enter a while loop.
- Loop continues until g_ecm_callback_complete != 0.
- (g_ecm_callback_complete is set inside the ECM callback).

**4:**  Close ECM driver
- Call R_ECM_Close().
- Check return value.

