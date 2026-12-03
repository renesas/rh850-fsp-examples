# Introduction #

This example demonstrates how to use the TAPA module on the Renesas U2x FSP for motor output pins through the TAPAnOPHS.TAPAnOPHS0 trigger bit.<br>
When this bit is set, motor control outputs immediately enter a high-impedance state, remaining in Hi-Z until the stop trigger bit (TAPAnOPHT.TAPAnOPHT0) is set.<br>
This is a basic example of minimal use of the Asynchronous Hi-Z Control feature in an application.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations.<br>
Please use this after carrying out a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the TAPA example project, the following resources are needed:

### Hardware ###

* Renesas RH850 U2B10 MCU (R7F70254xFABG-C)
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
* E2 Debugger
* USB cable

### Software ###

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH V2.08.00**.
* Example project: `tapa_example_project`

## FSP Modules Used ##

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name | Usage                                                     | Searchable Keyword |
|-------------|-----------------------------------------------------------|--------------------|
| r_tapa      | Timer Optional Unit (TAPA) for Asynchronous Hi-Z Control. | Timers             |


## Module Configuration Notes ##
* For Hi-z control function, the Asynchronous Hi-Z Control Function must be set Enable.

The table below lists the configurations that are different than default.

**TAPA HI-Z CONTROL FUNCTION configuration:**

| Parameter                                                      | Default Value | Used Value |
|----------------------------------------------------------------|---------------|------------|
| Asynchronous Hi-Z Control > Asynchronous Hi-Z Control Function |  Disable      | Enable     |

## API Usage ##

The table below lists the Tapa API used at the application layer by this example project.

| API Name                       | Usage                                                      |
| ------------------------------ | -----------------------------------------------------------|
| R_TAPA_Open                    | Initializes the TAPA module and applies configurations.    |
| R_TAPA_Start                   | Enable asynchronous Hi-Z control                           |
| R_TAPA_StartTrigger            | Software start trigger to start Hi-Z control.              |
| R_TAPA_StopTrigger             | Software trigger to stop Hi-Z control.                     |
| R_TAPA_Stop                    | Disable asynchronous Hi-Z control.                         |
| R_TAPA_StatusGet               | Get the U/V/W phase Hi-Z Control Monitor status.           |
| R_TAPA_Close                   | Stop operations and clear initialization for TAPA module.  |

### Hardware Connections ###

Requires an RH850 U2B10 MCU and an Extension board for E2 debugger to run the project.

### Running the Example

1. Flash the project to the RH850 U2B10 board.
2. Open the Expression window.
   * Window -> Show View -> Expressions

Add new expresison 'g_tapa0_ctrl':<br>
   ![Expressions window](images/Expressions.png "Expresisons window")

3. Follow the Hardware User Manual and Check that the following TAPA register value change:
   * TAPAnACWE (TAPAn asynchronous control write enable register)
   * TAPAnACTS (TAPAn asynchronous control start trigger register)
   * TAPAnACTT (TAPAn asynchronous control stop trigger register)
   * TAPAnOPHS (TAPAn Hi-Z start trigger register)
   * TAPAnOPHT (TAPAn Hi-Z stop trigger register)
   * TAPAnCTL0 (TAPAn control register 0)
   * TAPAnFLG  (TAPAn flag register)

After call API R_TAPA_Open:
   ![R_TAPA_Open](images/R_TAPA_Open.png "R_TAPA_Open")

After call API R_TAPA_Start:
   ![R_TAPA_Start](images/R_TAPA_Start.png "R_TAPA_Start")

After call API R_TAPA_StartTrigger:
   ![R_TAPA_StartTrigger](images/R_TAPA_StartTrigger.png "R_TAPA_StartTrigger")

After call API R_TAPA_StatusGet:
   ![R_TAPA_StatusGet](images/R_TAPA_StatusGet.png "R_TAPA_StatusGet")

After call API R_TAPA_StopTrigger:
   ![R_TAPA_StopTrigger](images/R_TAPA_StopTrigger.png "R_TAPA_StopTrigger")

After call API R_TAPA_Stop:
   ![R_TAPA_Stop](images/R_TAPA_Stop.png "R_TAPA_Stop")

After call API R_TAPA_Close:
   ![R_TAPA_Close](images/R_TAPA_Close.png "R_TAPA_Close")
