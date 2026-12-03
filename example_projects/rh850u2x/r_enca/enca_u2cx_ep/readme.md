# Introduction #

This example code describes the sample program for the Encoder Timer A (ENCA) module based on the Renesas RH850 U2Cx microcontroller.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the ENCA example project, the following resources are needed.

### Hardware ###

* Renesas RH850 U2Cx MCUs (R7F702600AFABB-C).
* Piggyback Board: Y-RH850-U2C-292Pin-PB-T1-V1 D020145_06_V0400.
* Main board: Y-COMMON-MB-T1-V1 (optional).
* E2 debugger.
* USB cable.
* Connection wires.

### Software ###

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.
* Example project: `enca_u2cx_ep`.

#### Related Collateral References ####

None.

# Project Notes #

## Sample Application Block Diagram ##

None.

## FSP Modules Used ##

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name | Usage                                                                                                                                                                                                                                      | Searchable Keyword |
| ----------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ | ------------------ |
| r_enca      | The ENCA module operates the timer counter with count up/down control and clear control by configurable encoder inputs (edge or level). It also provides two separated registers which can be used as dedicated capture/compare registers. | Timer              |
| r_ioport    | Drives the GPIO outputs that generate the encoder signals for ENCA0.                                                                                                                                                                       | I/O Port           |

## Module Configuration Notes ##

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2Cx MCUs hardware user manual or by the hardware specification of the ENCA used and the actual situation when running the sample application.

| Module        | Parameter                                                            |  Default Value  |        Used Value         |
| ------------- | -------------------------------------------------------------------- | :-------------: | :-----------------------: |
| ENCA (r_enca) | Common > Parameter Checking                                          |  Default (BSP)  |         Disabled          |
| ENCA (r_enca) | Input > Counter Control > Counter Edge Detection                     |   Both edges    |        Rising edge        |
| ENCA (r_enca) | Input > Counter Control > Counter Initial Value                      |        0        |       4096 (0x1000)       |
| ENCA (r_enca) | Input > Clear Control > Clear Mode                                   |     Unused      |       Clear Mode 0        |
| ENCA (r_enca) | Input > Clear Control > Clear Edge Detection                         |     No edge     |       Falling edge        |
| ENCA (r_enca) | Input > Capture/Compare Function 0 > Function Selection              | Function Unused |     Function Compare      |
| ENCA (r_enca) | Input > Capture/Compare Function 0 > Loading Counter Function        |    Disabled     |          Enabled          |
| ENCA (r_enca) | Input > Capture/Compare Function 1 > Function Selection              | Function Unused |     Function Capture      |
| ENCA (r_enca) | Input > Capture/Compare Function 1 > Capture Trigger Edge Detection  |     No edge     |        Both edges         |
| ENCA (r_enca) | Interrupts > Overflow Interrupt Priority Level                       |    Disabled     |        Priority 12        |
| ENCA (r_enca) | Interrupts > Capture/Compare Match Interrupt 0 Priority Level        |    Disabled     |        Priority 12        |
| ENCA (r_enca) | Interrupts > Capture/Compare Match Interrupt 1 Priority Level        |    Disabled     |        Priority 12        |
| ENCA (r_enca) | Interrupts > Underflow Interrupt Priority Level                      |    Disabled     |        Priority 12        |
| ENCA (r_enca) | Interrupts > Encoder Clear Interrupt Priority Level                  |    Disabled     |        Priority 12        |
| Pins          | P06_6, P06_7, P06_3, P17_1 > Mode                                    |    Disabled     | Output mode (Initial Low) |

## API Usage ##

The table below lists the FSP APIs used at the application layer by this example project.

| API Name                      | Usage                                                                              |
| ----------------------------- | ---------------------------------------------------------------------------------- |
| R_ENCA_Open                   | Initialize the ENCA0 module.                                                       |
| R_ENCA_CallbackSet            | Set the callback function triggered whenever an event occurs.                      |
| R_ENCA_CompareMatchSet        | Set the value of capture/compare register 0 (compare and load-on-underflow value). |
| R_ENCA_CounterSet             | Set the counter value while the counter is stopped.                                |
| R_ENCA_Start                  | Start the counter.                                                                 |
| R_ENCA_StatusGet              | Get the counter value, count direction and overflow/underflow flags.               |
| R_ENCA_Clear                  | Clear the overflow or underflow flag.                                              |
| R_ENCA_Stop                   | Stop the counter.                                                                  |
| R_ENCA_Reset                  | Reload the counter with the configured Counter Initial Value while it is stopped.  |
| R_ENCA_InputEdgeCaptureSelect | Set the edge detection of capture trigger input 1.                                 |
| R_ENCA_Close                  | De-initialize the ENCA0 module.                                                    |
| R_IOPORT_PinWrite             | Drive the GPIO outputs that generate the encoder signals.                          |

## Verifying operation ##

### Hardware Connections ###

Connect each GPIO output to the corresponding ENCA0 input with a wire:

| GPIO output (Device Port / Piggy Pin) | ENCA0 input (Device Port / Piggy Pin) | Signal                        |
| ------------------------------------- | ------------------------------------- | ----------------------------- |
| P06_6 / CN15_32                       | ENCA0E0 P20_0 / CN13_56               | Encoder input 0 (phase A)     |
| P06_7 / CN15_28                       | ENCA0E1 P20_1 / CN13_57               | Encoder input 1 (phase B)     |
| P06_3 / CN15_26                       | ENCA0EC P20_2 / CN13_58               | Encoder clear input (phase Z) |
| P17_1 / CN13_41                       | ENCA0TIN1 P22_1 / CN14_75             | Capture trigger input 1       |

### Import Example Project ###

Please follow the common guideline to import and build project.

### Operation ###

1. Connect the wires as described in Hardware Connections.
2. Build the project and start the debug session.
3. Set breakpoints and observe the ENCA status.

| Checkpoint | Operation                                                                          | Expected `status` values                                               |
| ---------- | ---------------------------------------------------------------------------------- | ---------------------------------------------------------------------- |
| 1          | 12 down-count cycles from 10: underflow, counter loaded with 0xA5A5, compare match | counter = 0xA5A4, direction = DOWN, overflow = false, underflow = true |
| 2          | 3 up-count cycles from 0xFFFE: overflow                                            | counter = 0x0001, direction = UP, overflow = true, underflow = false   |
| 3          | Counter reset to 0x1000, rising edge on capture trigger input 1                    | counter = 0x1000, captured value = 0x1000                              |
| 4          | Falling edge on the encoder clear input                                            | counter = 0x0000                                                       |

CheckPoint_1
![enca_u2cx_ep_checkpoint](images/CheckPoint_1.png "ENCA Example Project Check Point 1.")

CheckPoint_2
![enca_u2cx_ep_checkpoint](images/CheckPoint_2.png "ENCA Example Project Check Point 2.")

CheckPoint_3
![enca_u2cx_ep_checkpoint](images/CheckPoint_3.png "ENCA Example Project Check Point 3.")

CheckPoint_4
![enca_u2cx_ep_checkpoint](images/CheckPoint_4.png "ENCA Example Project Check Point 4.")
