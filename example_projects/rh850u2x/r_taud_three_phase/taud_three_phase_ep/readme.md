# Introduction #

This example code describes the sample program for TAUD Three Phase.

**Note**: The targeted software for this application is only to be used as reference purposes only and Renesas Electronics Corporation does not guarantee the operations.<br>
Please use this after carrying out a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the TAUD Three Phase example project, the following resources are needed.

### Hardware ###

* Renesas RH850 U2A16 MCU (R7F702300BEBBC-C).
* Piggyback Board: Y-RH850-U2A-516PIN-PB-T1-V1.
* Main board: Y-COMMON-MB-T1-V1.
* E2 debugger.
* USB cable.
* Logic analyzer.
* Connection wires.

### Software ###

* FSP version v1.1.0 or later.
* e2studio 2026-10.1 or later.
* Compiler CCRH v2.08.00
* Example project: taud_three_phase_ep

# Project Notes #

## FSP Modules Used ##

List all the various modules that are used in this example project.
Refer to the FSP User Manual for further details on each module listed below.

| Module Name | Usage                                                                                                                                       | Searchable Keyword |
|-------------|---------------------------------------------------------------------------------------------------------------------------------------------|--------------------|
| r_ioport    | The I/O port pins operate as general I/O port pins, I/O pins for peripheral modules, interrupt input pins, analog I/O, or bus control pins. | System             |
| r_tapa      | TAPA module includes Asynchronous Hi-Z Control and A/D Converter Conversion Trigger Selection functions.                                    | Timer              |
| r_taud      | The TAUD is used to perform various count or timer operations and to output a signal which depends on the result of the operation.          | Timer              |

## Module Configuration Notes ##

This section describes FSP Configurator properties which are important or different from those selected by default.

These values are chosen by taking reference to Renesas RH850 U2A MCUs hardware user manual or by the hardware specification of the TAUD Three Phase used
and the actual situation when running the sample application.

The table below lists the configurations that are different than default.

**Pin configuration:**

|Parameter                                                               | Default Value | Used Value |
|------------------------------------------------------------------------|---------------|------------|
| Peripheral > Timer Option:TAPA > TAPA0 > Input/Output > TAPA0UN        | None          | P2_3       |
| Peripheral > Timer Option:TAPA > TAPA0 > Input/Output > TAPA0UP        | None          | P2_2       |
| Peripheral > Timer Option:TAPA > TAPA0 > Input/Output > TAPA0VN        | None          | P2_5       |
| Peripheral > Timer Option:TAPA > TAPA0 > Input/Output > TAPA0VP        | None          | P2_4       |
| Peripheral > Timer Option:TAPA > TAPA0 > Input/Output > TAPA0WN        | None          | P2_7       |
| Peripheral > Timer Option:TAPA > TAPA0 > Input/Output > TAPA0WP        | None          | P2_6       |

![Pin configuration](images/pin_configuration.png "Pin configuration")

**TAUD channel 2 configuration:**

|Parameter              | Default Value | Used Value  | Note |
|-----------------------|---------------|-------------|------|
| Interrupts > Priority | Disabled      | Priority 15 | |

![TAUD channel 2 configuration](images/taud_three_phase_configuration_2.png "TAUD channel 2 configuration")

**PIC configuration:**
|Parameter                                                                                                                 | Default Value    | Used Value        |
|--------------------------------------------------------------------------------------------------------------------------|------------------|-------------------|
| Module g_pic Peripheral Interconnect on r_pic > Triangle Wave PWM With Dead Time > TAUD0 > U Phase                       | Disable          | Enable            |
| Module g_pic Peripheral Interconnect on r_pic > Triangle Wave PWM With Dead Time > TAUD0 > Active level (U Phase)        | None             | Active High       |
| Module g_pic Peripheral Interconnect on r_pic > Triangle Wave PWM With Dead Time > TAUD0 > V Phase                       | Disable          | Enable            |
| Module g_pic Peripheral Interconnect on r_pic > Triangle Wave PWM With Dead Time > TAUD0 > Active level (V Phase)        | None             | Active High       |
| Module g_pic Peripheral Interconnect on r_pic > Triangle Wave PWM With Dead Time > TAUD0 > W Phase                       | Disable          | Enable            |
| Module g_pic Peripheral Interconnect on r_pic > Triangle Wave PWM With Dead Time > TAUD0 > Active level (W Phase)        | None             | Active High       |
| Module g_pic Peripheral Interconnect on r_pic > Select TAUD input control function                                        | None            | High Accuracy Triangle Wave PWM Output Function with Dead Time        |

![PIC configuration](images/pic_configuration.png "PIC configuration")


## API Usage ##

The table below lists the R_PIC and R_TAUD_THREE_PHASE APIs used at the application layer by this example project.

| API Name                        | Usage                                                                                                                   |
|---------------------------------|-------------------------------------------------------------------------------------------------------------------------|
| R_PIC_Open                      | This functions initializes for PIC module.                                                                              |
| R_TAUD_THREE_PHASE_Open         | Initializes the 3-phase timer module (and associated timers) and applies configurations.                                |
| R_TAUD_THREE_PHASE_Start        | Starts all timers synchronously.                                                                                        |
| R_TAUD_THREE_PHASE_Stop         | Stops all timers synchronously.                                                                                         |
| R_TAUD_THREE_PHASE_Reset        | Resets the counter values to 0.                                                                                         |
| R_TAUD_THREE_PHASE_DutyCycleSet | Sets duty cycle for all three timers.                                                                                   |
| R_TAUD_THREE_PHASE_CallbackSet  | Updates the user callback for the TAUD U-channel with the option to provide memory for the callback argument structure. |
| R_TAUD_THREE_PHASE_Close        | Stops counters, disables output pins, and clears internal driver data.                                                  |

## Verifying operation ##

### Hardware Connections ###

The table below lists the pin connection for running this example on Piggyback Board: Y-RH850-U2A-516PIN-PB-T1-V1.

| Logic Analyzer   | Y-RH850-U2A-516PIN-PB-T1-V1 |
|------------------|-----------------------------|
| Input of TAPA0UP | CN15 A29 (P2_3)             |
| Input of TAPA0UN | CN15 A28 (P2_2)             |
| Input of TAPA0VP | CN15 A30 (P2_5)             |
| Input of TAPA0VN | CN15 C27 (P2_4)             |
| Input of TAPA0WP | CN16 A1  (P2_7)             |
| Input of TAPA0WN | CN15 C28 (P2_6)             |
| GND              | CN17_3   (GND)              |

**Note**: Can connect the logic analyzer ground to any ground pin on the MCU.

### Running the Example

1. Flash the project to the RH850 U2A16 board.
2. Open the logic analyzer software.
3. Reset the board.
4. Add breakpoints, add watch expression for each variable and observe the variable value, PWM waveform.<br>
Please refer to the below pictures:

After called the API R_TAUD_THREE_PHASE_Open:
![R_TAUD_THREE_PHASE_Open](images/R_TAUD_THREE_PHASE_Open.png "R_TAUD_THREE_PHASE_Open")

After called the API R_TAUD_THREE_PHASE_Start:
![R_TAUD_THREE_PHASE_Start](images/R_TAUD_THREE_PHASE_Start.png "R_TAUD_THREE_PHASE_Start")

After called the API R_TAUD_THREE_PHASE_DutyCycleSet:
![R_TAUD_THREE_PHASE_DutyCycleSet](images/R_TAUD_THREE_PHASE_DutyCycleSet.png "R_TAUD_THREE_PHASE_DutyCycleSet")

After called the API R_TAUD_THREE_PHASE_Stop:
![R_TAUD_THREE_PHASE_Stop](images/R_TAUD_THREE_PHASE_Stop.png "R_TAUD_THREE_PHASE_Stop")
