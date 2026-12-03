# Introduction #

This example code describes the sample program for module TAUD HAL Driver.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the module TAUD example project, the following resources are needed.

### Hardware ###

* Renesas RH850 U2C8 MCUs (R7F702600AFABB-C)
* Piggyback Board: Y-RH850-U2C-292PIN-PB-T1-V1
* E2 debugger
* Connection wires

### Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH V2.08.00**.
* Example project: taud_ep.

# Project Notes #

## Sample Application Block Diagram ##
None

## FSP Modules Used ##

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name               | Usage                                                                                                                                                                                                                                                                                                                          | Searchable Keyword |
| ------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ | ------------------ |
| r_taud       | The Timer Array Unit D is used to perform various count or timer operations and to output a signal which depends on the result of the operation.                                                                                            | Timer              |

## Module Configuration Notes ##

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2C8 MCUs hardware user manual or by the hardware specification of the LwIP used and the actual situation when running the sample application.

| Module                                                                      | Parameter                                                                                                                        | Default Value             | Used Value                              |
| -------------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------- | :-----------------------: | :-------------------------------------: |
| TAUD (r_taud)                              | General > Function                                                                                               | Interval Timer                       | External Event Count                                     |
| TAUD (r_taud)                              | General > Unit                                                                                              | TAUD Unit 0                       | TAUD Unit 2                                     |
| TAUD (r_taud)                              | General > Channel mode                                                                                    | 0                      | 4                                    |
| TAUD (r_taud)                              | Input > Trigger Edge Mode                                                                                               | Unused                    | Detection of rising edge                                  |
| TAUD (r_taud)                              | Interrupts > Interrupt and Start Trigger Settings Mode                                                                                               | Interrupt is generated when counting is started                    | Interrupt is not generated when counting is started                                  |
| TAUD (r_taud)                              | Interrupts > Priority                                                                                                | Disable                    | Priority 15 (lowest)                                  |
| TAUD (r_taud)                              | Pins > TAUD2I4                                                                                               | None                     |     P22_4                              |



## API Usage ##

The table below lists the TAUD API used at the application layer by this example project.

| API Name                       | Usage                                                 |
| ------------------------------ | ----------------------------------------------------- |
| R_TAUD_Open                      | Initialize External Event Count function.                |
| R_TAUD_CallbackSet                      | Set Callback function     |
| R_TAUD_Start              | Start External Event Count function.                      |
| R_TAUD_Reset                   | Reset External Event Count function. |
| R_TAUD_PeriodSet              | Set the Event count value equal to 4 events. |
| R_TAUD_InfoGet                 | Get info of External Event Count function.  |
| R_TAUD_StatusGet             | Get status of External Event Count function.        |
| R_TAUD_Stop                       | Stop External Event Count function.       |
| R_TAUD_Close                       | Close External Event Count channel.       |

### Hardware Connections ###

- Require a RH850 U2C8 MCU, a connection wire, and an E2 debugger to run the project.
- Ensure correct wiring for External Event Count pins:

|Pin 1| <---->|Pin 2|
|--------------|-----------|--------------|
|P10_6 - CN13_49 (Output initiate LOW) |<---->|P22_4 - CN14_77|

### Operation ###

The Timing Diagram of External Event Count in TAUD
![taud_ep](images/taud_example_timing_diagram.png "The Timing Diagram of External Event Count in TAUD")

**Step 01**: Debug project

**Step 02**: Open IO Register

![taud_ep](images/taud_example_result_project_0.png "Open IO Register")
- Go to Window -> Show View -> Other..

![taud_ep](images/taud_example_result_project_1.png "Open IO Register")
- Search for the IO Register view

![taud_ep](images/taud_example_result_project_2.png "Open IO Register")
- Go to R_TAUD2 -> CNT4 -> CNT

**Step 03**: Initialize External Event Count function

![taud_ep](images/taud_example_result_project_3.png "Initialize External Event Count function")
- Place a breakpoint and start to debug until this line
- This API will initialize External Event Count function

**Step 04**: Set callback function

![taud_ep](images/taud_example_result_project_4.png "Set callback function")

**Step 05**: Start function

![taud_ep](images/taud_example_result_project_5.png "Start function")

**Step 06**: Reset function

![taud_ep](images/taud_example_result_project_6.png "Reset function")

**Step 07**: Set period for function

![taud_ep](images/taud_example_result_project_7.png "Set period for function")
- CDR4 is set with the value of [EVENT_COUNT_EXAMPLE - 1].

**Step 08**: Re-start function

![taud_ep](images/taud_example_result_project_8.png "Re-start function")
- CNT4 is updated with new value from CDR4

**Step 09**: Count down

![taud_ep](images/taud_example_result_project_9.png "Count down")
- Count down corresponding to the input edge (rising edge)

**Step 10**: Re-update CNT

![taud_ep](images/taud_example_result_project_10.png "Re-update CNT")
- CDR4 re-update value into CNT4

**Step 11**: The CNT4 is underflow and reload value from CDR4. Also, the interrupt flag is set.

![taud_ep](images/taud_example_result_project_11.png "Stop and Close function")
- When the CNT4 register is underflow, interrupt occurs.

**Step 12**: Stop and Close function

![taud_ep](images/taud_example_result_project_12.png "Stop and Close function")
- The operation continues until the function is stopped and closed
