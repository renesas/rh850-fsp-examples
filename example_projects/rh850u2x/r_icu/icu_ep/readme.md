# Introduction #

This document describes how to configure and run an ICU peripheral example on Renesas RH850 U2Bx MCUs. It covers hardware requirements, configuration, API usage, and operation sequence.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the ICU example project, the following resources are needed.

### Hardware ###

* Renesas RH850 U2B10 MCUs (e.g., R7F70254xAFABG-C)
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
* E2 debugger
* Connection wires

### Software ###

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.

## Hardware Connections:

| Pin              | <----> |  Pin             | Function                  |
|------------------|--------|------------------|---------------------------|
| P00_1 (CN13-D27) | <----> | P10_5 (CN13-C35) | IRQ1  <=> Output          |

## Related Collateral References ##

None

# Project Notes #

## FSP Modules Used ##

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name |	Function |	Searchable Keyword |
| ----------- | ----- | ------------------ |
| r_icu	| The Interrupt Controller Unit | - |
| r_ioport	| The I/O port | - |

## Module Configuration Notes ##

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2Bx MCUs hardware user manual or by the hardware specification of the ICU used and the actual situation when running the sample application.

| Module                                                                      | Parameter                                                                                                                        | Default Value             | Used Value                              |
| --------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------- | :-----------------------: | :-------------------------------------: |
| ICU (r_icu)                              | Channel                                                                                              | 0                       | 1                                     |
| ICU (r_icu)                              | Callback                                                                                              | NULL                       | icu_example_callback                                     |
| ICU (r_icu)                              | IRQ1                                                                                              | unavailable                       | P00_1                                     |

Icu configurator properties

![icu](images/icu_stack_config.png "icu Sample Application Source Project")

Configure the IRQ1 pin to P00_1.

![icu](images/icu_pin_config1.png "icu Sample Application Source Project")

Configure pin P10_5 to output mode to trigger an interrupt signal.

![icu](images/icu_pin_config2.png "icu Sample Application Source Project")

## API Usage ##

The table below lists the ICU API used at the application layer by this example project.

| API Name                       | Usage                                                 |
| ------------------------------ | ----------------------------------------------------- |
| R_ICU_ExternalIrqOpen                      | Open (initialize) the external IRQ driver.                |
| R_ICU_ExternalIrqEnable                      | Enable the external interrupt to get the interrupt from trigger     |
| R_ICU_ExternalIrqDisable                 | Disable the external IRQ.  |
| R_ICU_ExternalIrqClose             | Close (release) the external IRQ driver.        |
| R_IOPORT_Open              | Open the IOPORT module to configure and control IO pins.                      |
| R_IOPORT_PinWrite                   | Set HIGH and LOW to generate a pulse (trigger the interrupt) |

## Verifying operation ##

### Import Example Project

1. Open e2studio.
2. Importing the Example project
3. Generate project content in configuration tool.
4. Build the project.

###### Code Execution Flow ######

The application demonstrates a simple ICU operation using the ICU and IOport driver. The following steps occur during execution:

**1:** Initialize IOPORT module (IOPORT has been initialized by BSP warm start processing.)
- Call R_IOPORT_Open() with g_ioport_ctrl and g_bsp_pin_cfg.

**2:** Open external interrupt driver
- Call R_ICU_ExternalIrqOpen() with control and config from g_external_irq0.
- Check return value with assert.

**3:** Enable external interrupt
- Call R_ICU_ExternalIrqEnable().
- Check return value.

**4:** Generate a pulse on pin P10.5
- Write HIGH level to pin P10.5.(rising edge → trigger IRQ)
- Write LOW level to pin P10.5.

**5:** Wait for interrupt to complete
- Enter a while loop.
- Loop continues until g_external_irq_complete != 0.
- (g_external_irq_complete is set inside the IRQ callback).

**6:** Disable the external interrupt
- Call R_ICU_ExternalIrqDisable().
- Check return value.

**7:**  Close external interrupt driver
- Call R_ICU_ExternalIrqClose().
- Check return value.

