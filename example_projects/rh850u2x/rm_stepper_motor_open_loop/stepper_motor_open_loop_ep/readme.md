# Introduction #

This example code describes the sample program for a stepper motor with open-loop algorithm based on Renesas U2x microcontroller.

> **Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the Stepper Motor Open-loop example project, the following resources are needed.

### Hardware ###

* Renesas RH850 U2B6 MCUs (R7F70255xFABB-C, R7F70255xAFABB-C, R7F70255xBFABB-C)
* Common Main board: Y-COMMON-MB-T1-V1
* Piggyback Board: Y-RH850-U2B-292PIN-PB-T1-V1
* 48V 2A inverter board for stepping motor (RTK0EM0000B11020BJ)
* Stepping motor with resolver (R17PMK440CNVA4438)
* E2 debugger
* USB to Serial UART 5V TTL
* DC Power Supply (24V)
* Connection wires

### Software ###

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH V2.08.00**.
* Y-COMMON-MB-T1-V1 Configuartion Tool.

## Related Collateral References ##

Refer to the documentations related to stepper motor on the official Renesas website.

# Project Notes #

## Sample Application Block Diagram ##

![stepper_motor_open_loop](images/rm_stepper_motor_open_loop_block_diagram.png "Stepper Motor Open-loop Block Diagram")

## FSP Modules Used ##

This section lists all the various modules used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name | Usage | Searchable Keyword |
| ----------- | ----- | ------------------ |
| fsp_common | Support common configuration. | BSP |
| rm_stepper_motor_open_loop | The stepper motor open-loop is used to control motor rotation in an application. This module is meant to be used with stepper motors and allows applications to start or stop motor rotation easily. | Motor |
| rm_stepper_motor_current | The stepper motor current module is used to control the electric current of motor rotation in an application. | Motor |
| rm_stepper_motor_driver | The stepper motor driver module is used to translate phase voltage to PWM duty and output PWM, and detect phase current and main line voltage. | Motor |
| r_tsg3 | The Motor Control Timer (TSG3) is 18-bit counter which can generate the output corresponding to various motor control systems. | TSG3 |
| r_pic | Peripheral Interconnect Controller used to manage signal routing between peripherals. | PIC  |
| r_adck | Analog-to-Digital Converter driver used for sampling motor phase currents (A, B), DC bus voltage and motor protection. | ADC |
| r_ostm | Timer driver used as the speed control timer to provide periodic interrupts for motor speed controller. | OSTM |
| r_rlin3_uart | UART supports the bidirectional communication between the MCU and external devices, such as a PC terminal, to manage motor operations effectively. | UART |
| r_ioport | Support IO pin configuration. | PORT |
| r_tapa | Support Asynchronous Hi-Z Control to detect a valid edge of Hi-Z control asynchronous input signal (TAPAnTHASIN). When the valid edge of TAPAnTHASIN is detected, motor control outputs are forcibly stopped (Hi-Z output). This function also supports using a software trigger to start and stop Hi-Z control. | TAPA |

## Module Configuration Notes ##

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by referencing the Renesas RH850 U2B6 MCUs hardware user manual or by the hardware specification of the motor used and the actual situation when running the sample application.

| Module | Parameter | Default Value | Used Value |
| ------ | --------- | ------------- |----------- |
| r_ioport | Noise Filter > PIC(TAPA) > TAPA3ESO > Digital Noise Elimination | Disable | Enable |
| r_ioport | Noise Filter > PIC(TAPA) > TAPA3ESO > Bypass Signal | Select filter signal | Select filter-bypass signal |
| r_ioport | Noise Filter > PIC(TAPA) > TAPA3ESO > Detection mode | Disable edge detection | Falling edge detection |
| rm_stepper_motor_open_loop | Interrupts > Callback | NULL | mtr_callback_open_loop |
| rm_stepper_motor_current | Common > Sensor Select > Resolver Sensor Select | Enable | Disable |
| rm_stepper_motor_current | General > Sensor Type | Resolver | No sensor |
| rm_stepper_motor_driver | A/D Conversion Parameter > A/D conversion channel for B Phase current | 0 | 1 |
| rm_stepper_motor_driver | A/D Conversion Parameter > A/D conversion channel for main line voltage | 0 | 2 |
| rm_stepper_motor_driver | Using ADC Scan Group | 0 | 4 |
| rm_stepper_motor_driver | Open-loop control | Full-step mode | Half-step mode |
| rm_stepper_motor_driver | Phase A voltage output | 5 | 6 |
| rm_stepper_motor_driver | Phase B voltage output | 5 | 6 |
| r_adc | Virtual Channel > Virtual Channel 0 > General Control | Physical Channel ANN00 | Physical Channel ANN10 |
| r_adc | Virtual Channel > Virtual Channel 1 > General Control | Physical Channel ANN00 | Physical Channel ANN11 |
| r_adc | Virtual Channel > Virtual Channel 2 > General Control | Physical Channel ANN00 | Physical Channel ANN12 |
| r_adc | Scan Group 0 > Enable Scan Group 0 | Enable | Disable |
| r_adc | Scan Group 4 > Enable Scan Group 4 | Disable | Enable |
| r_adc | Scan Group 4 > End Virtual Channel Pointer | 0 | 2 |
| r_adc | Scan Group 4 > Trigger Method | Software | Hardware |
| r_adc | Scan Group 4 > ADCKA Hardware Trigger Source | Disable | PIC2 |
| r_adc | Scan Group 4 > Scan Group End Interrupt | Disable | Enable |
| r_adc | Interrupts And Callback > Scan Group 4 Scan End Interrupt Priority | Disabled | Priority 5 |
| r_pic | Simultaneous Start Trigger > Simultaneous Start Trigger | Disable | Enable |
| r_pic | Simultaneous Start Trigger > PIC10 > Simultaneous Start Trigger | Disable | Enable |
| r_pic | Simultaneous Start Trigger > PIC10 > GTM, TAUJn, TSG3n, TPBAn and ENCAn | None | Start Trigger For TSG30 |
| r_pic | Simultaneous Start Trigger > PIC10 > GTM, TAUJn, TSG3n, TPBAn and ENCAn | None | Start Trigger For TSG31 |
| r_pic | ADC Trigger Selection > ADCK/ADCJ Trigger Selection > PIC20 > ADCK0 > SG4 | None | Select the TSG30ADTRG0 |
| r_pic | Hi-Z Control > PIC10 > Selects Hi-Z control input signals for TSG30 | None | TAPA3ESO Pin Input |
| r_pic | Hi-Z Control > PIC10 > Selects Hi-Z control input signals for TSG30 | None | INTTSG30IER interrupt signal |
| r_ostm | Interrupts > OSTM Interrupt Priority | Disabled | Priority 12 |
| r_tsg3 (unit 0) | Interrupts > Valley Interrupt > Interrupt Generation | Disable | Enable |
| r_tsg3 (unit 0) | Interrupts > Valley Interrupt > Interrupt Priority | Disabled | Priority 3 |
| r_tsg3 (unit 0) | Extra > Rewrite mode > Peak Reload Timing | Enable | Disable |
| r_tsg3 (unit 0) | Extra > Rewrite mode > Valley Reload Timing | Disable | Enable |
| r_tsg3 (unit 0) | Extra > A/D Conversion Trigger Function > Event Trigger > A/D Conversion Trigger 0 | None | A/D Conversion Trigger at the Valley Interrupt Timing for Counter during Up Counting |
| r_tsg3 (unit 0) | Pins > TSG30O1 | None | P02_5 |
| r_tsg3 (unit 0) | Pins > TSG30O2 | None | P02_6 |
| r_tsg3 (unit 0) | Pins > TSG30O3 | None | P02_7 |
| r_tsg3 (unit 0) | Pins > TSG30O4 | None | P02_8 |
| r_tsg3 (unit 1) | Pins > TSG31O1 | None | P13_0 |
| r_tsg3 (unit 1) | Pins > TSG31O2 | None | P13_1 |
| r_tsg3 (unit 1) | Pins > TSG31O3 | None | P13_2 |
| r_tsg3 (unit 1) | Pins > TSG31O4 | None | P13_3 |
| r_rlin3_uart | General > Channel | 0 | 5 |
| r_rlin3_uart | Interrupts > Callback | NULL | user_uart_callback |
| r_rlin3_uart | Pins > RLIN35RX | None | P33_0 |
| r_rlin3_uart | Pins > RLIN35TX | None | P33_1 |
| r_tapa (0) | General > Unit | TAPA0 | TAPA3 |
| r_tapa (0) | General > Asynchronous Hi-Z Control Function | Disable | Enable |
| r_tapa (0) | Asynchronous Hi-Z Control Function Configuration > Hi-Z Input Edge Selection | Does not detect valid edges | Detects a falling edge as the valid edge |
| r_tapa (1) | General > Unit | TAPA0 | TAPA4 |
| r_tapa (1) | General > Asynchronous Hi-Z Control Function | Disable | Enable |
| r_tapa (1)| Asynchronous Hi-Z Control Function Configuration > Hi-Z Input Edge Selection | Does not detect valid edges | Detects a falling edge as the valid edge |

> **Note - TAPA4 use no physical Hi-Z input pin.**
> Only one physical over-current detection signal exists on this board, wired to **TAPA3ESO (P12_5)**. TAPA4 is
> still configured with the same Asynchronous Hi-Z Control Function settings as TAPA3 so that TSG31 (Phase B)
> can be forced to Hi-Z output, but its trigger is **not** driven by a physical edge on a TAPA4 pin. Instead, the
> application's TAPA3 Hi-Z interrupt callback issues a **software trigger** to also force TSG31/Phase B into
> Hi-Z, so that a single over-current event on Phase A immediately shuts down both phases. Consequently:
> * There is **no `r_ioport > Noise Filter > PIC(TAPA) > TAPA4ESO`** configuration and **no Pin Configuration
>   entry** for a TAPA4ESO pin - do not assign a port pin to it.
> * The `r_pic > Hi-Z Control > TSG31 > TAPA4ESO Pin Input` selection is kept enabled (it defines TAPA4 as an
>   available Hi-Z source for TSG31 at the PIC level), but in this application the actual stop always originates
>   from the software trigger, not from that pin.

### Pin Configuration ###

| Pin | Symbolic Name | Mode | Pull up/down |
| --- | -------------- | ---- | ------------- |
| P12_5 | TAPA3_TAPA3ESO | Peripheral mode | Input pull-up |

## API Usage ##

The table below lists the stepper motor open-loop API used at the application layer by this example project.

| API Name                                          | Usage                                                     |
| --------------------------------------------------| --------------------------------------------------------- |
| RM_STEPPER_MOTOR_OPEN_LOOP_Open                   | This API is used to initialize the motor.                 |
| RM_STEPPER_MOTOR_OPEN_LOOP_Close                  | This API is used to close the motor.                      |
| RM_STEPPER_MOTOR_OPEN_LOOP_Run                    | This API is used to run the motor (start motor rotation). |
| RM_STEPPER_MOTOR_OPEN_LOOP_Stop                   | This API is used to stop the motor (stop motor rotation). |
| RM_STEPPER_MOTOR_OPEN_LOOP_Reset                  | This API is used to reset the motor.                      |
| RM_STEPPER_MOTOR_OPEN_LOOP_ErrorSet               | This API is used to set error information for the motor.  |
| RM_STEPPER_MOTOR_OPEN_LOOP_SpeedSet               | This API is used to set speed reference (rpm).            |
| RM_STEPPER_MOTOR_OPEN_LOOP_StepSet                | This API is used to set number of steps.                  |
| RM_STEPPER_MOTOR_OPEN_LOOP_PhaseVoltageSet        | This API is used to set voltage output.                   |
| RM_STEPPER_MOTOR_OPEN_LOOP_StatusGet              | This API is used to get the current control status.       |
| RM_STEPPER_MOTOR_OPEN_LOOP_ErrorCheck             | This API is used to check for the occurrence of error.    |

## Verifying Operation ##

### Hardware Connections ###

Require a RH850 MCU and an inverter board, a stepper motor, supply power, connecting wires to run the project.

Wire Connections between RH850 U2B6 and Inverter Board:

| RH850 U2B6 | | | | | Inverter Board | |
| -----------|-|-|-|-| -------------- |-|
| **Module** | **Pin Name** | **Device Port** | **Piggy Pin** | **In/Out** | **Device Port** | **Function** |
| TSG3_0     | TSG3 PWM U-Phase (Lower) | P02_5  | CN15_43/B22 | Out | CNA_9  | AP_L             |
| TSG3_0     | TSG3 PWM U-Phase (Upper) | P02_6  | CN15_44/A22 | Out | CNA_12 | AP_H             |
| TSG3_0     | TSG3 PWM V-Phase (Lower) | P02_7  | CN15_39/B20 | Out | CNA_4  | BN_L             |
| TSG3_0     | TSG3 PWM V-Phase (Upper) | P02_8  | CN15_40/A20| Out | CNA_6  | BN_H             |
| TSG3_1     | TSG3 PWM U-Phase (Lower) | P13_0  | CN14_68/C34  | Out | CNA_8  | BP_L             |
| TSG3_1     | TSG3 PWM U-Phase (Upper) | P13_1  | CN14_69/D35 | Out | CNA_11 | BP_H             |
| TSG3_1     | TSG3 PWM V-Phase (Lower) | P13_2  | CN14_72/C36 | Out | CNA_7  | AN_L             |
| TSG3_1     | TSG3 PWM V-Phase (Upper) | P13_3  | CN14_73/D37 | Out | CNA_10 | AN_H             |
| ADC        | ADC current A-Phase      | AN01_0 | CN5_38/E19  | In  | CNB_5  | A-phase current detection       |
| ADC        | ADC current B-Phase      | AN01_1 | CN15_2/A1  | In  | CNB_6  | B-phase current detection       |
| ADC        | ADC Vbus                 | AN01_2 | CN5_39/F20  | In  | CNB_8  | Bus voltage detection           |
| TAPA       | TAPA3ESO                 | P12_5  | CN14_74/C37 | In  | CNA_5  | Over current detection          |
| Power      | VSS                      | GND    | GND     | Out | CNA_17 | DGND                            |
| Power      | VSS                      | GND    | GND     | Out | CNA_18 | DGND                            |
| Power      | VSS                      | GND    | GND     | Out | CNB_19 | AGND                            |
| Power      | VSS                      | GND    | GND     | Out | CNB_20 | AGND                            |

Wire Connections between RH850 U2B6 and Personal computer via USB to Serial UART 5V TTL:
| RH850 U2B6        |               |               | USB to Serial UART 5V TTL |
| ----------------- |-------------- |-------------- | ------------------------- |
|**Module**         | **Pin Name**  | **Piggy Pin** | **Pin**                   |
| GPIO              | P33_1         | CN5_6         | RX                        |
| GPIO              | P33_0         | CN5_10        | TX                        |
| Power             | GND           | GND           | GND                       |

In case of using UART via CN6 on the main board, select Channel 5 for the UART module and configure the main board as shown below:
![mainboard_uart_configuration](images/mainboard_uart_configuration.png "Uart mainboard configuration")

Wire Connections between the stepper motor and the Inverter:

|         | Motor cable |              |
| :-----: | :---------: | :----------: |
| **Pin** | **Color**   | **Function** |
| 1       | -           | -            |
| 2       | Orange      | B-           |
| 3       | Blue        | B+           |
| 4       | Red         | A+           |
| 5       | Yellow      | A-           |

Wire Connections between the Inverter and Power supply:

| Inverter Board    | Power Supply  |
| ----------------- | ------------- |
| CN1_+              | VCC (24V)     |
| CN1_-              | GND           |

**Note: These jumpers must be set to 5 V to ensure the correct voltage reference for ADC conversion.**
![piggy_configuration](images/piggy_configuration.png "Require piggy configuration")

### Operation Commands ###

The images below shows the sample outputs on Tera Term:

HELP command:

![ep_help_command](images/sample_application_help_command.png "Example Project HELP Command")

GET STATUS command:

![ep_status](images/sample_application_get_status_command.png "Example Project STATUS Command")

RUN CW command:

![ep_run_cw](images/sample_application_run_cw_command.png "Example Project RUN CW Command")

SET VOL command:

![ep_set_vol](images/sample_application_set_vol_command.png "Example Project SET VOL Command")

STOP command:

![ep_set_vol](images/sample_application_stop_command.png "Example Project STOP Command")

The program will return an error message if an issue detected:

![ep_run_issue](images/sample_application_run_issue_report.png "Example Project Error Report and Issue Commands")

### Debugging tips

Before adjusting control parameters, users are encouraged to systematically investigate the root cause of the issue using the following debugging approaches:

#### Verify Hardware Setup

Before evaluating software behavior, ensure that the hardware setup is correct:
**
 - Verify power supply voltage and current capability.
 - Check motor phase wiring and sensor connections.
 - Confirm that all required jumpers and connectors are configured correctly.
 - Ensure the debugger, UART connection, and power supply do not interfere with each other.
 - Check for loose connections or signal integrity issues.
 - Check the voltage level of all PWM pins before turning on the motor power supply.
 - Verify that all grounds (GND) between the power supply, motor board, debugger, and PC are properly connected, if not, a continuous "buzzing", "crackling", or "static" noise is heard immediately after power-on.

#### Verify Software Configuration

Even when motors of the same model are used, manufacturing tolerances and operating conditions may cause variations in electrical and mechanical characteristics. In addition, differences in the inverter, load, and overall system may affect control performance. Therefore, the control parameters provided with this example are reference values and may require tuning for the target system.
