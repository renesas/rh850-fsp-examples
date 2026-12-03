# Introduction #

This example code describes the sample program for a Brushless DC (BLDC) motor drive with vector control algorithm
using hall sensors based on Renesas U2x microcontroller.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the Motor Vector Control with Hall sensors example project, the following resources are needed.

### Hardware ###

* Renesas RH850 U2B6 MCUs (R7F70255xFABB-C, R7F70255xAFABB-C, R7F70255xBFABB-C)
* Common Main board: Y-COMMON-MB-T1-V1
* Piggyback Board: Y-RH850-U2B-292PIN-PB-T1-V1
* Renesas Flexible Motor Control Inverter Board MCI-LV-1 (RTK0EM0000B12020BJ)
* BLDC motor (R42BLD30L3)
* DC Power Supply (24V)
* E2 debugger
* USB to Serial UART 5V TTL
* Connection wires

### Software ###

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH V2.08.00**.

## Related Collateral References ##

Refer to [Vector control for permanent magnetic synchronous motor with hall sensors (r01an6466ej0131)](https://www.renesas.com/en/document/apn/vector-control-permanent-magnetic-synchronous-motor-hall-sensors-mckmcb-ra-family)

# Project Notes #

## Sample Application Block Diagram ##

![motor_vector_hall](images/sample_application_block_diagram.png "Motor Vector Control with Hall Sensors Block Diagram")

## FSP Modules Used ##

This section lists all the various modules used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name         | Usage                                                                                                                                                                                                             | Searchable Keyword |
| ------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------ |
| fsp_common          | Support multicore processing. PE0 is used for multicore boot and user interface, PE1 is used for motor control.                                                                                                   | BSP                |
| rm_motor_hall       | The motor vector control with hall sensors module is used to control a motor rotation in an application.                                                                                                          | Motor              |
| rm_motor_speed      | The motor speed module is used to control the speed of motor rotation in an application.                                                                                                                          | Motor              |
| rm_motor_current    | The motor current module is used to control the electric current of motor rotation in an application.                                                                                                             | Motor              |
| rm_motor_driver     | The motor driver module is used to translate phase voltage to PWM duty and output PWM, and detect phase current and main line voltage.                                                                            | Motor              |
| rm_motor_sense_hall | The motor angle and speed calculation with hall sensors module is used to calculate rotor angle and rotational speed in an application.                                                                           | Motor              |
| r_tsg3              | The TSG3 driver provides basic functionality for synchronously starting and stopping three-phase High Accuracy Triangle Wave PWM output with dead time for use in 3-phase motor control applications.             | TSG3               |
| r_pic               | Peripheral Interconnect Controller used to manage signal routing between peripherals, specifically configuring ADCK hardware trigger sources from TSG3 counter.                                                   | PIC                |
| r_adck              | Analog-to-Digital Converter driver used for sampling motor phase currents (U, V, W) and DC bus voltage measurements required for vector control algorithm feedback and motor protection.                          | ADC                |
| r_ostm              | Timer driver used as the speed control timer to provide periodic interrupts for motor speed controller execution and timing management in the motor control application.                                          | OSTM               |
| r_rlin3_uart        | UART supports the bidirectional communication between the MCU and external devices, such as a PC terminal, to manage motor operations effectively.                                                                | UART               |
| r_ioport            | Support IO pin configuration.                                                                                                                                                                                     | PORT               |
| r_tapa              | Support Asynchronous Hi-Z Control to detect a valid edge of Hi-Z control asynchronous input signal (TAPAnTHASIN). When the valid edge of TAPAnTHASIN is detected, motor control outputs are forcibly stopped (Hi-Z output). This function also supports using a software trigger to start and stop Hi-Z control.                                                                                                                                                                                          | TAPA               |

## Module Configuration Notes ##

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by referencing the Renesas RH850 U2x MCUs hardware user manual or by the hardware specification of the motor used and the actual situation when running the sample application.

| Module                                 | Parameter                                                                            | Default Value             | Used Value                              |
| -------------------------------------- | -------------------------------------------------------------------------------------| :-----------------------: | :-------------------------------------: |
| BSP CPU Config (fsp_common)            | PEx Enable > PE1                                                                     | Disable                   | Enable                                  |
| BSP CPU Config (fsp_common)            | PE0 Boot Control > PE1                                                               | Disable                   | Enable                                  |
| I/O Port (r_ioport)                    | Noise Filter > PIC(TAPA) > TAPA3ESO > Detection mode                                 | Disable edge detection    | Falling edge detection                  |
| Motor Vector Hall (rm_motor_hall)      | General > Limit of over current (A)                                                  | 4.5                       | 1.67                                    |
| Motor Vector Hall (rm_motor_hall)      | General > General > Limit of over voltage (V)                                        | 28.0                      | 30.0                                    |
| Motor Vector Hall (rm_motor_hall)      | General > Limit of over speed (rpm)                                                  | 6100.0                    | 4000.0                                  |
| Motor Vector Hall (rm_motor_hall)      | General > Limit of low voltage (V)                                                   | 18.0                      | 18.0                                    |
| Motor Vector Hall (rm_motor_hall)      | Interrupts > Callback                                                                | NULL                      | mtr_callback_hall                       |
| Motor Speed (rm_motor_speed)           | Common > Position Support                                                            | Enabled                   | Disabled                                |
| Motor Speed (rm_motor_speed)           | General > Speed control period (sec)                                                 | 0.0005F                   | 0.0005F                                 |
| Motor Speed (rm_motor_speed)           | General > Maximum mechanical speed reference step (rpm/control period)               | 3.5F                      | 3.0F                                    |
| Motor Speed (rm_motor_speed)           | General > Maximum rotational speed (rpm)                                             | 2650.0F                   | 4000.0F                                 |
| Motor Speed (rm_motor_speed)           | General > Natural frequency                                                          | 100.0F                    | 50.0F                                   |
| Motor Speed (rm_motor_speed)           | Design parameter > Speed PI loop omega                                               | 5.0F                      | 2.0F                                    |
| Motor Speed (rm_motor_speed)           | Design parameter > Speed PI loop zeta                                                | 1.0F                      | 1.0F                                    |
| Motor Speed (rm_motor_speed)           | Motor Parameter > Pole pairs                                                         | 4                         | 4                                       |
| Motor Speed (rm_motor_speed)           | Motor Parameter > Resistance (ohm)                                                   | 1.25F                     | 1.25F                                   |
| Motor Speed (rm_motor_speed)           | Motor Parameter > Inductance of d-axis (H)                                           | 0.0013F                   | 0.0013F                                 |
| Motor Speed (rm_motor_speed)           | Motor Parameter > Inductance of q-axis (H)                                           | 0.0013F                   | 0.0013F                                 |
| Motor Speed (rm_motor_speed)           | Motor Parameter > Permanent magnetic flux (Wb)                                       | 0.01119F                  | 0.01119F                                |
| Motor Speed (rm_motor_speed)           | Motor Parameter > Rotor inertia (kgm^2)                                              | 0.000003666F              | 0.000003666F                            |
| Motor Current (rm_motor_current)       | General > PWM carrier frequency (kHz)                                                | 20.0F                     | 20.0F                                   |
| Motor Current (rm_motor_current)       | Design Parameter > Current PI loop omega (Hz)                                        | 300.0F                    | 100.0F                                  |
| Motor Current (rm_motor_current)       | Design Parameter > Current PI loop zeta                                              | 1.0F                      | 1.0F                                    |
| Motor Current (rm_motor_current)       | Motor Parameter > Pole pairs                                                         | 4                         | 4                                       |
| Motor Current (rm_motor_current)       | Motor Parameter > Resistance (ohm)                                                   | 1.25F                     | 1.25F                                   |
| Motor Current (rm_motor_current)       | Motor Parameter > Inductance of d-axis (H)                                           | 0.0013F                   | 0.0013F                                 |
| Motor Current (rm_motor_current)       | Motor Parameter > Inductance of q-axis (H)                                           | 0.0013F                   | 0.0013F                                 |
| Motor Current (rm_motor_current)       | Motor Parameter > Permanent magnetic flux (Wb)                                       | 0.01119F                  | 0.01119F                                |
| Motor Current (rm_motor_current)       | Motor Parameter > Rotor inertia (kgm^2)                                              | 0.000003666F              | 0.000003666F                            |
| Motor Driver (rm_motor_driver)         | General > PWM Carrier Period (Microseconds)                                          | 50                        | 50                                      |
| Motor Driver (rm_motor_driver)         | General > Dead Time (Raw Counts)                                                     | 240                       | 120                                     |
| Motor Driver (rm_motor_driver)         | General > A/D conversion channel for U Phase current                                 | 0                         | 0                                       |
| Motor Driver (rm_motor_driver)         | General > A/D conversion channel for V Phase current                                 | 0                         | 3                                       |
| Motor Driver (rm_motor_driver)         | General > A/D conversion channel for W Phase current                                 | 0                         | 1                                       |
| Motor Driver (rm_motor_driver)         | General > A/D conversion channel for Main Line Voltage                               | 0                         | 2                                       |
| Motor Driver (rm_motor_driver)         | General > Using ADC Scan Group                                                       | 0                         | ADC_GROUP_MASK_4                        |
| Motor Driver (rm_motor_driver)         | General > Conversion level of A/D conversion for voltage                             | 1.0F                      | 1.0F                                    |
| Motor Sense Hall (rm_motor_sense_hall) | Operation setting > Process Frequency (kHz)                                          | 20.0F                     | 20.0F                                   |
| Motor Sense Hall (rm_motor_sense_hall) | Operation setting > Correction parameter of rotor angle                              | 0.0F                      | 0.0F                                    |
| Motor Sense Hall (rm_motor_sense_hall) | Operation setting > Default counts of carrier interrupt                              | 300                       | 300                                     |
| Motor Sense Hall (rm_motor_sense_hall) | Operation setting > Maximum counts of one rotation                                   | 500                       | 5000                                    |
| Motor Sense Hall (rm_motor_sense_hall) | Operation setting > Target value for pseudo speed (rad/s)                            | 100.0                     | 250.0                                   |
| Motor Sense Hall (rm_motor_sense_hall) | Operation setting > Target time until the pseudo speed update reaches (msec)         | 300.0                     | 300.0                                   |
| Motor Sense Hall (rm_motor_sense_hall) | Operation setting > Rotation counts to start speed estimation                        | 2                         | 2                                       |
| Motor Sense Hall (rm_motor_sense_hall) | Operation setting > Speed to judge start                                             | 250.0                     | 250.0                                   |
| OSTM Driver (r_ostm)                   | Interrupts > OSTM Interrupt Priority                                                 | Priority 12               | Priority 8                              |
| ADC Driver (r_adck)                    | General > Sampling Period Select                                                     | 18 States                 | 18 States                               |
| ADC Driver (r_adck)                    | Virtual Channel > Virtual Channel 0 > General Control                                | Physical Channel ANN10    | Physical Channel ANN02                  |
| ADC Driver (r_adck)                    | Virtual Channel > Virtual Channel 1 > General Control                                | Physical Channel ANN10    | Physical Channel ANN13                  |
| ADC Driver (r_adck)                    | Virtual Channel > Virtual Channel 2 > General Control                                | Physical Channel ANN10    | Physical Channel ANN12                  |
| ADC Driver (r_adck)                    | Scan Group 0 > Enable Scan Group 0                                                   | Enable                    | Disable                                 |
| ADC Driver (r_adck)                    | Scan Group 4 > Enable Scan Group 4                                                   | Disable                   | Enable                                  |
| ADC Driver (r_adck)                    | Scan Group 4 > End Virtual Channel Pointer                                           | 0                         | 2                                       |
| ADC Driver (r_adck)                    | Scan Group 4 > Scan Group End Interrupt                                              | Disable                   | Enable                                  |
| ADC Driver (r_adck)                    | Scan Group 4 > Trigger method                                                        | Software                  | Hardware                                |
| ADC Driver (r_adck)                    | Scan Group 4 > ADCK0 Hardware Trigger Source                                         | Disable                   | PIC2                                    |
| ADC Driver (r_adck)                    | Interrupts And Callback > Scan Group 0 Scan End Interrupt Priority                   | Disabled                  | Priority 5                              |
| PIC Peripheral Interconnect (r_pic)    | ADC Trigger Selection > ADCK/ADCJ Trigger Selection > PIC20 > ADCK0 > SG4            | Not Selected              | Select the TSG30ADTRG0                  |
| PIC Peripheral Interconnect (r_pic)    | Hi-Z Control > PIC10 > Selects Hi-Z control input signals for TSG30                  | Not Selected              | TAPA3ESO pin input & INTTSG30IER interrupt signal |
| TSG3 Driver (r_tsg3)                   | Output > Duty Cycle > U Phase Duty Cycle                                             | 0                         | 50                                      |
| TSG3 Driver (r_tsg3)                   | Output > Duty Cycle > V Phase Duty Cycle                                             | 0                         | 50                                      |
| TSG3 Driver (r_tsg3)                   | Output > Duty Cycle > W Phase Duty Cycle                                             | 0                         | 50                                      |
| TSG3 Driver (r_tsg3)                   | Interrupts > Valley Interrupt > Interrupt Generation                                 | Disabled                  | Enabled                                 |
| TSG3 Driver (r_tsg3)                   | Interrupts > Valley Interrupt > Interrupt Priority                                   | Disabled                  | Priority 3                              |
| TSG3 Driver (r_tsg3)                   | Interrupts > Error Interrupt > Error Interrupt Generation                            | Disable                   | Enable                                  |
| TSG3 Driver (r_tsg3)                   | Interrupts > Error Interrupt > Pinout 5 and 6 Simultaneous Active States Detection Interrupt Generation | Disable | Enable                                 |
| TSG3 Driver (r_tsg3)                   | Interrupts > Error Interrupt > Pinout 3 and 4 Simultaneous Active States Detection Interrupt Generation | Disable | Enable                                 |
| TSG3 Driver (r_tsg3)                   | Interrupts > Error Interrupt > Pinout 1 and 2 Simultaneous Active States Detection Interrupt Generation | Disable | Enable                                 |
| TSG3 Driver (r_tsg3)                   | Interrupts > Error Interrupt > Interrupt Priority                                    | Disabled                  | Priority 2                              |
| TSG3 Driver (r_tsg3)                   | Extra > Rewrite mode > Peak Reload Timing                                            | Enabled                   | Disabled                                |
| TSG3 Driver (r_tsg3)                   | Extra > Rewrite mode > Valley Reload Timing                                          | Disabled                  | Enabled                                 |
| TSG3 Driver (r_tsg3)                   | Extra > Event Trigger > A/D Conversion Trigger 0                                     | Disabled                  | A/D Conversion Trigger at the Valley Interrupt Timing for Counter during Up Counting |
| UART Driver (r_rlin3_uart)             | General > Channel                                                                    | 0                         | 5                                       |
| UART Driver (r_rlin3_uart)             | Interrupts > Callback                                                                | NULL                      | user_uart_callback                      |
| TAPA Driver (r_tapa)                   | General > Unit                                                                       | TAPA0                     | TAPA3                                   |
| TAPA Driver (r_tapa)                   | General > Asynchronous Hi-Z Control Function                                         | Disable                   | Enable                                  |
| TAPA Driver (r_tapa)                   | Asynchronous Hi-Z Control Function Configuration > Hi-Z Input Edge Selection         | Does not detect valid edges | Detects a falling edge as the valid edge |

## API Usage ##

The table below lists the Motor Vector Control with Hall sensors API used at the application layer by this example project.

| API Name                 | Usage                                                     |
| ------------------------ | --------------------------------------------------------- |
| RM_MOTOR_HALL_Open       | This API is used to initialize the motor.                 |
| RM_MOTOR_HALL_Close      | This API is used to close the motor.                      |
| RM_MOTOR_HALL_Reset      | This API is used to reset the motor.                      |
| RM_MOTOR_HALL_Run        | This API is used to run the motor (start motor rotation). |
| RM_MOTOR_HALL_Stop       | This API is used to stop the motor (stop motor rotation). |
| RM_MOTOR_HALL_ErrorSet   | This API is used to set error information for the motor.  |
| RM_MOTOR_HALL_SpeedSet   | This API is used to set speed reference (rpm).            |
| RM_MOTOR_HALL_StatusGet  | This API is used to get the current control status.       |
| RM_MOTOR_HALL_SpeedGet   | This API is used to get the rotational speed.             |
| RM_MOTOR_HALL_ErrorCheck | This API is used to check for the occurrence of error.    |
| RM_MOTOR_HALL_AngleGet   | This API is used to get current rotor angle.              |

## Verifying Operation ##

### Hardware Connections ###

Require a RH850 MCU and an inverter board, a BLDC motor, supply power, connecting wires to run the project.

Wire Connections between RH850 U2B6 and Inverter Board:

| RH850 U2B6       |              |                 |               |            | Inverter Board  |                               |
| -----------------| ------------ | --------------- | ------------- | :--------: | --------------- | ----------------------------- |
| **Module**       | **Pin Name** | **Device Port** | **Piggy Pin** | **In/Out** | **Device Port** | **Function**                  |
| TSG3             | TSG30O1      | P21_2           | CN14_28       | Out        | CN3_29          | PWM U-phase Upper             |
| TSG3             | TSG30O2      | P21_3           | CN14_30       | Out        | CN3_27          | PWM U-phase Lower             |
| TSG3             | TSG30O3      | P21_4           | CN14_32       | Out        | CN3_33          | PWM V-phase Upper             |
| TSG3             | TSG30O4      | P21_5           | CN14_34       | Out        | CN3_31          | PWM V-phase Lower             |
| TSG3             | TSG30O5      | P25_4           | CN14_36       | Out        | CN4_03          | PWM W-phase Upper             |
| TSG3             | TSG30O6      | P25_3           | CN14_38       | Out        | CN4_01          | PWM W-phase Lower             |
| ADC              | AN002        | AN002           | CN5_40        | In         | CN3_5           | U-phase current detection     |
| ADC              | AN013        | AN013           | CN5_36        | In         | CN3_9           | W-phase current detection     |
| ADC              | AN012        | AN012           | CN5_39        | In         | CN3_3           | DC bus voltage detection      |
| TAPA             | TAPA3ESO     | P12_5           | CN14_74       | In         | CN4_12          | Over current detection        |
| Power            | VSS          | GND             | Any           | -          | CN3_25          | GND_D                         |
| Power            | VSS          | GND             | Any           | -          | CN3_02          | GND_A                         |
| Power            | VSS          | GND             | Any           | -          | CN4_31          | GND_A                         |
| Power            | VCC (3.3V)   | VCC             | Any           | -          | CN3 19          | AVCC                          |
| Power            | VCC (3.3V)   | VCC             | Any           | -          | CN3_23          | VCC                           |

Wire Connections between RH850 U2B6 and BLDC motor:

| RH850 U2B6 |              |                 |               |            | BLDC Motor      |           |                                 |
| -----------| ------------ | --------------- | ------------- | :--------: | --------------- | :-------: | ------------------------------- |
| **Module** | **Pin Name** | **Device Port** | **Piggy Pin** | **In/Out** | **Motor Port**  | **Color** | **Function**                    |
| I/O Port   | P20_4        | P20_4           | CN14_56       | In         | Hall_U          | Yellow    | Input mode for Hall signal (HU) |
| I/O Port   | P20_5        | P20_5           | CN14_58       | In         | Hall_V          | White     | Input mode for Hall signal (HV) |
| I/O Port   | P20_6        | P20_6           | CN14_60       | In         | Hall_W          | Blue      | Input mode for Hall signal (HW) |
| Power      | VSS          | GND             | Any           | -          | GND             | Black     | -                               |
| Power      | VCC (5V)     | VCC             | Any           | -          | VCC (5V)        | Red       | -                               |

Wire Connections between BLDC motor and the Inverter:

| BLDC Motor      |           | Inverter Board  |                |              |
| --------------- | :-------: | --------------- | :------------: | ------------ |
| **Motor Port**  | **Color** | **Device Port** | **Connection** | **Function** |
| U               | Orange    | CN2_U           | U <-> CN2_U    | U port       |
| V               | Green     | CN2_V           | V <-> CN2_V    | V port       |
| W               | Brown     | CN2_W           | W <-> CN2_W    | W port       |

Wire Connections between RH850 U2B6 and Personal computer via USB to Serial UART 5V TTL:
| RH850 U2B6      |              |               | USB to Serial UART 5V TTL |
| ----------------| ------------ | ------------- | ------------------------- |
|**Module**       | **Pin Name** | **Piggy Pin** | **Pin**                   |
| UART            |  P33_0       | CN5_10        | Tx                        |
| UART            |  P33_1       | CN5_6         | Rx                        |
| Power           |  GND         | GND           | GND                       |

In case of using UART via CN6 on the main board, configure the main board as shown below:
![mainboard_uart_configuration](images/mainboard_uart_configuration.png "Uart mainboard configuration")

Wire Connections between the Inverter and Power supply:

| Inverter Board | Power Supply |
| -------------- | ------------ |
| CN1_+          | VCC (24V)    |
| CN1_-          | GND          |

**Note: These jumpers must be set to 3.3 V to ensure the correct voltage reference for ADC conversion.**
![piggy_configuration](images/piggy_configuration.png "Require piggy configuration")

### Operation Commands ###

The images below shows the sample outputs on Tera Term:

HELP command:

![ep_common_commands](images/sample_application_help_command.png "Example Project HELP Command")

CW running commands:

![ep_run_cw](images/sample_application_run_cw_command.png "Example Project RUN CW Commands")

CCW running command:

![ep_run_ccw](images/sample_application_run_ccw_command.png "Example Project RUN CCW Commands")

When a Hi-z signal is triggered, motor will stop and error info can be get by GET STATUS command:

![ep_run_issue](images/sample_application_trigger_hiz.png "Example Project Error Report and Issue Commands")

### Debugging tips

Parameter tuning, such as improving the PWM output quality, current controller PI, speed controller PI, is highly application-dependent and may not be robust. Variations in load conditions, motor characteristics (e.g., cogging torque), or manufacturing tolerances may cause the startup issue to reappear or disappear unpredictably.

Therefore, before adjusting control parameters, users are encouraged to systematically investigate the root cause of the issue using the following debugging approaches.

#### Verify Hardware Setup

Before evaluating software behavior, ensure that the hardware setup is correct:

 - Verify power supply voltage and current capability.
 - Check motor phase wiring and sensor connections.
 - Confirm that all required jumpers and connectors are configured correctly.
 - Ensure the debugger, UART connection, and power supply do not interfere with each other.
 - Check for loose connections or signal integrity issues.
 - Verify that all grounds (GND) between the power supply, motor board, debugger, and PC are properly connected, if not, a continuous "buzzing", "crackling", or "static" noise is heard immediately after power-on.
 - Verify J-Link and UART interfaces are not sharing resources to avoid conflicts.

#### Verify Software Configuration

Even when motors of the same model are used, manufacturing tolerances and operating conditions may cause variations in electrical and mechanical characteristics. In addition, differences in the inverter, load, and overall system may affect control performance. Therefore, the control parameters provided with this example are reference values and may require tuning for the target system.

Before tuning the current PI controller, verify the current measurement path.

### 1. Tune Current Control

Main tuning parameters:

In rm_motor_current stack:
- `Design Parameter | Current PI loop omega (Hz)`: Current-control natural frequency
- `Design Parameter | Current PI loop zeta`: Current-control damping ratio

Verify current tracking:

- `f_id_ref` ↔ `f_id_ad`
- `f_iq_ref` ↔ `f_iq_ad`

| Symptom | Tuning Direction | Acceptance Criteria |
|---|---|---|
| Current response is too slow | Increase `Current PI loop omega` gradually | Current follows its reference with acceptable response time |
| Current overshoots or oscillates | Reduce `Current PI loop omega` and/or adjust `Current PI loop zeta` | No sustained current oscillation |
| `f_vd_ref` / `f_vq_ref` becomes excessively large | Check current error and PI integral term before changing gains | Voltage command remains bounded |

> `f_id_ref` and `f_iq_ref` are generated by the upper control loop. Evaluate whether `f_id_ad` and `f_iq_ad` correctly follow these references.

### 2. Verify Hall Sensor Operation

Before tuning the speed loop, verify:

- Hall sequence and phase mapping
- Rotation direction
- Electrical-angle direction and correction

Incorrect Hall configuration may cause startup failure, vibration, high current, or different behavior between CW and CCW operation.

**Acceptance criteria:** Smooth rotation and correct Hall transitions in both required directions.

### 3. Speed Control Tuning

Tune the speed control only after stable current control and correct Hall sensor operation have been confirmed.

Main tuning parameters:

In rm_motor_speed stack:
- `Design Parameter | Speed PI loop omega`: Speed-control natural frequency
- `Design Parameter | Speed PI loop zeta`: Speed-control damping ratio
- `General | Limit of q-axis current (A)`: Q-axis current limit
- `General | Maximum mechanical speed reference step (rpm/control period)`: Reference speed change limit

If the speed observer is enabled:

- `Design parameter | Speed observer omega`: Speed-observer natural frequency
- `Design parameter | Speed observer zeta`: Speed-observer damping ratio

| Symptom | Parameter to Check | Tuning Direction |
|---|---|---|
| Speed response is too slow | `Speed PI loop omega` | Increase gradually |
| Speed overshoots or oscillates | `Speed PI loop omega`, `Speed PI loop zeta` | Reduce bandwidth and/or adjust damping |
| Speed feedback is noisy or oscillatory when the speed observer is enabled | `Speed observer omega`, `Speed observer zeta` | Adjust observer bandwidth/damping |
| `f_iq_ref` frequently reaches its limit | `Limit of q-axis current`, `Maximum mechanical speed reference step` | Check torque limit and acceleration demand |
| Acceleration/deceleration is too aggressive | `Maximum mechanical speed reference step` | Reduce the reference speed change limit |

During startup, the d-axis current is ramped up, held for a specified
period, and then ramped down before the q-axis current reference is
controlled by the speed PI controller.

| Symptom | Parameter to Check | Tuning Direction |
|---|---|---|
| Insufficient rotor alignment at startup | `Reference of d-axis current` | Increase gradually within the allowable current range |
| Startup current rises too quickly | `Step of d-axis current climbing` | Reduce the ramp-up step |
| Transition to speed control is abrupt | `Step of d-axis current descending` | Reduce the ramp-down step |
| Alignment time is insufficient | `Time to align rotor to d-axis (cycle)` | Increase the hold period |
| Insufficient acceleration after transition | `Limit of q-axis current`, speed PI parameters | Check available torque and speed-loop response |

### 4. Final Verification

After tuning, verify:

- Repeated startup
- CW and CCW operation
- Current tracking (`Id`, `Iq`)
- Speed response
- Hall transitions
- Acceleration/deceleration
- Required speed and load range

> **Tune the inner current loop before the outer speed loop. Do not use speed-loop tuning to compensate for unstable current control.**
