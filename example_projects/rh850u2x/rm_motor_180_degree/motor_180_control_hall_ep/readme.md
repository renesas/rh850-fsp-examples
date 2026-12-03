# Introduction #

This example code describes the sample program for a Brushless DC (BLDC) motor drive with the motor 180-degree with hall sensors control algorithm (sinusoidal hall motor control) based on Renesas U2x microcontroller.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the Motor 180 Hall Control example project, the following resources are needed.

### Hardware ###

* Renesas RH850 U2B10 MCUs (R7F70254xAFABG-C, R7F70254xFABG-C)
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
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

Refer to [180 Degree Sinusoidal Motor Control (REU05B0087-0100)](https://www.renesas.cn/zh/document/apn/180-degree-sinusoidal-motor-control?language=zh-hans&r=1053566)

# Project Notes #

## Sample Application Block Diagram ##

![motor_180_hall](images/sample_application_block_diagram.png "Motor 180 Control Hall Block Diagram")

## FSP Modules Used ##

This section lists all the various modules used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name | Usage | Searchable Keyword |
| --- | --- | --- |
| fsp_common | Provides common BSP and FSP services required by the application and peripheral drivers. | BSP |
| rm_motor_180_degree | Provides the application-facing 180-degree motor interface, manages the STOP, RUN, and ERROR states, coordinates the hall control layer, and detects motor protection errors such as over-current, over-voltage, low-voltage, and over-speed. | Motor |
| rm_motor_180_control_hall | Performs 180-degree sinusoidal motor control using Hall sensor feedback. It measures motor speed from Hall sensor transitions, performs pseudo-speed-assisted startup and electrical angle interpolation between Hall edges, manages speed-reference and voltage-reference generation, executes speed PI control, and generates three-phase sinusoidal voltage references. | Motor |
| rm_motor_180_driver | Provides the ADC and PWM interface for the motor-control layer. It samples phase currents, phase voltages, and DC bus voltage, performs current-offset processing, converts phase-voltage references to PWM duties, and controls PWM output through the configured three-phase timer driver. | Motor |
| r_taud_three_phase | Controls the TAUD channels used for three-phase complementary PWM output. It synchronously starts and stops the configured channels and updates the U-, V-, and W-phase duty cycles. | TAUD Three Phase |
| r_taud | Provides the individual TAUD timer channels used by the TAUD three-phase PWM driver. | TAUD |
| r_adck | Samples the motor phase currents, phase voltages, and DC bus voltage required by the motor driver and motor hall control algorithm. | ADC |
| r_ostm | Generates the periodic interrupt used to execute the hall speed-control cyclic process. | OSTM |
| r_pic | Provides peripheral signal routing required by the motor-control peripheral configuration. | PIC |
| r_tapa | Provides asynchronous Hi-Z control to force the motor-control outputs to a high-impedance state when the configured protection trigger is detected. | TAPA |
| r_ioport | Provides I/O pin configuration used by the board and application. | PORT |
| r_rlin3_uart | Provides UART communication between the MCU and an external terminal for application command and status handling. | UART |

## Module Configuration Notes ##

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by referencing the Renesas RH850 U2x MCUs hardware user manual or by the hardware specification of the motor used and the actual situation when running the sample application.

| Module | Parameter | Default Value | Used Value |
| --- | --- | --- | --- |
| BSP CPU Config (fsp_common) | PEx Enable > PE1 | Disable | Enable |
| BSP CPU Config (fsp_common) | PE0 Boot Control > PE1 | Disable | Enable |
| I/O Port (r_ioport) | Noise Filter > PIC(TAPA) > TAPA0ESO > Digital Noise Elimination | Disable | Enable |
| I/O Port (r_ioport) | Noise Filter > PIC(TAPA) > TAPA0ESO > Bypass Signal | Select filter signal | Select filter-bypass signal |
| I/O Port (r_ioport) | Noise Filter > PIC(TAPA) > TAPA0ESO > Detection mode | Disable edge detection | Falling edge detection |
| Motor 180 Driver (rm_motor_180_driver) | PWM Settings > PWM output port UP | 0 | BSP_IO_PORT_P14_PIN_11 |
| Motor 180 Driver (rm_motor_180_driver) | PWM Settings > PWM output port UN | 0 | BSP_IO_PORT_P14_PIN_12 |
| Motor 180 Driver (rm_motor_180_driver) | PWM Settings > PWM output port VP | 0 | BSP_IO_PORT_P14_PIN_6 |
| Motor 180 Driver (rm_motor_180_driver) | PWM Settings > PWM output port VN | 0 | BSP_IO_PORT_P14_PIN_7 |
| Motor 180 Driver (rm_motor_180_driver) | PWM Settings > PWM output port WP | 0 | BSP_IO_PORT_P14_PIN_9 |
| Motor 180 Driver (rm_motor_180_driver) | PWM Settings > PWM output port WN | 0 | BSP_IO_PORT_P14_PIN_10 |
| Motor 180 Driver (rm_motor_180_driver) | PWM Settings > PWM Dead time (Raw counts) | 240 | 80 |
| Motor 180 Driver (rm_motor_180_driver) | PWM Settings > PWM Maximum duty | 0.9375 | 0.9675 |
| Motor 180 Sinusoidal Hall Sensor Control (rm_motor_180_control_hall) | Speed measurement > Speed LPF | 1.0 | 0.09 |
| Motor 180 Sinusoidal Hall Sensor Control (rm_motor_180_control_hall) | Speed measurement > Hall wait counts | 12 | 6 |
| Motor 180 Sinusoidal Hall Sensor Control (rm_motor_180_control_hall) | Speed control > Step of speed reference change | 0.2 | 0.08 |
| Motor 180 Sinusoidal Hall Sensor Control (rm_motor_180_control_hall) | Speed control > Speed PI decimation | 0 | 4 |
| Motor 180 Sinusoidal Hall Sensor Control (rm_motor_180_control_hall) | Speed control > PI control KP | 0.02 | 0.002 |
| Motor 180 Sinusoidal Hall Sensor Control (rm_motor_180_control_hall) | Speed control > PI control KI | 0.0005 | 0.00004 |
| Motor 180 Sinusoidal Hall Sensor Control (rm_motor_180_control_hall) | Speed control > PI control limit | 24.0 | 21 |
| Motor 180 Sinusoidal Hall Sensor Control (rm_motor_180_control_hall) | Speed control > Maximum voltage (V) | 20.0 | 21 |
| Motor 180 Sinusoidal Hall Sensor Control (rm_motor_180_control_hall) | Speed control > Minimum voltage (V) | 3.0 | 1.0 |
| Motor 180 Sinusoidal Hall Sensor Control (rm_motor_180_control_hall) | Hall Input > Hall sensor port U | 0 | BSP_IO_PORT_P20_PIN_4 |
| Motor 180 Sinusoidal Hall Sensor Control (rm_motor_180_control_hall) | Hall Input > Hall sensor port V | 0 | BSP_IO_PORT_P20_PIN_5 |
| Motor 180 Sinusoidal Hall Sensor Control (rm_motor_180_control_hall) | Hall Input > Hall sensor port W | 0 | BSP_IO_PORT_P20_PIN_6 |
| Motor 180 Sinusoidal Hall Sensor Control (rm_motor_180_control_hall) | Startup > Start reference voltage (V) | 5.8 | 3.8 |
| Motor 180 Sinusoidal Hall Sensor Control (rm_motor_180_control_hall) | Startup > Pseudo-speed threshold (rad/s) | 5.0 | 20.0 |
| Motor 180 Sinusoidal Hall Sensor Control (rm_motor_180_control_hall) | Startup > Pseudo-speed target (rad/s) | 10.0 | 200.0 |
| Motor 180 Sinusoidal Hall Sensor Control (rm_motor_180_control_hall) | Startup > Pseudo-speed ramp step (rad/s per ADC tick) | 0.001 | 0.05 |
| ADCK Driver (r_adck) | General > Data Format | 12-bit fixed point | 12-bit unsigned integer, right justified |
| ADCK Driver (r_adck) | Virtual Channel > Virtual Channel 0 > General Control | ANN00 | ANN42 |
| ADCK Driver (r_adck) | Virtual Channel > Virtual Channel 1 > General Control | ANN00 | ANN13 |
| ADCK Driver (r_adck) | Virtual Channel > Virtual Channel 2 > General Control | ANN00 | ANN62 |
| ADCK Driver (r_adck) | Virtual Channel > Virtual Channel 3 > General Control | ANN00 | ANN22 |
| ADCK Driver (r_adck) | Virtual Channel > Virtual Channel 4 > General Control | ANN00 | ANN12 |
| ADCK Driver (r_adck) | Virtual Channel > Virtual Channel 5 > General Control | ANN00 | ANN02 |
| ADCK Driver (r_adck) | Scan Group 0 > End Virtual Channel Pointer | 0 | 5 |
| ADCK Driver (r_adck) | Scan Group 0 > Scan Group End Interrupt | Disable | Enable |
| ADCK Driver (r_adck) | Interrupts And Callback > Scan Group 0 Scan End Interrupt Priority | Disabled | Priority 5 |
| Cyclic timer (r_ostm) | General > Channel | OSTM0 | OSTM0 |
| Cyclic timer (r_ostm) | Interrupts > OSTM Interrupt Priority | Disabled | Priority 12 |
| Speed timer (r_ostm) | General > Channel | OSTM0 | OSTM1 |
| Speed timer (r_ostm) | General > Period | 1000 | 0xFFFFFFFF |
| Speed timer (r_ostm) | General > Period Unit | Microseconds | Raw counts |
| Speed timer (r_ostm) | Interrupts > OSTM Interrupt Priority | Disabled | Priority 12 |
| UART Driver (r_rlin3_uart) | Interrupts > Callback | NULL | user_uart_callback |
| UART Driver (r_rlin3_uart) | Interrupts > Transmit End Interrupt Priority | Priority 12 | Priority 1 |
| UART Driver (r_rlin3_uart) | Interrupts > Receive Interrupt Priority | Priority 12 | Priority 1 |
| TAPA Driver (r_tapa) | Interrupts > Callback | NULL | rm_motor_180_driver_adc_trigger |
| TAPA Driver (r_tapa) | Interrupts > Peak Interrupt Priority | Disabled | Priority 5 |
| TAPA Driver (r_tapa) | Asynchronous Hi-Z Control > Asynchronous Hi-Z Control Function | Disable | Enable |
| TAPA Driver (r_tapa) | Asynchronous Hi-Z Control > Hi-Z Input Edge Selection	Falling Edge | No Edge Detection | Falling Edge |
| PIC Peripheral Interconnect (r_pic) | INT Signal Output Selection Function for TAUD0	TAUD0 Channel 2 Selected | Not Selected | TAUD0 Channel 2 Selected |
| PIC Peripheral Interconnect (r_pic) | Select TAUD input control function | None | High Accuracy Triangle Wave PWM Output Function with Dead Time |
| PIC Peripheral Interconnect (r_pic) | Hi-Z Control > PIC10 > Selects Hi-Z control input signals for TAUD0 > TAPA0ESO Pin Input | Not Selected | Selected |

## API Usage ##

The table below lists the Motor 180 Degree API used in the application layer by this example project.

| API Name                       | Usage                                                     |
| ------------------------------ | --------------------------------------------------------- |
| RM_MOTOR_180_DEGREE_Open | Initializes the Motor 180 Degree instance and its underlying control and driver modules. |
| RM_MOTOR_180_DEGREE_SpeedSet | Sets the signed motor speed reference in rpm. A positive value commands CW rotation and a negative value commands CCW rotation. |
| RM_MOTOR_180_DEGREE_Run | Transitions the motor-control state to RUN and starts motor rotation. |
| RM_MOTOR_180_DEGREE_Stop | Stops motor rotation and transitions the motor-control state to STOP. |
| RM_MOTOR_180_DEGREE_Reset | Resets the motor-control state and clears the internal error condition after the motor has been stopped. |
| RM_MOTOR_180_DEGREE_StatusGet | Gets the current motor-control status used by the command handler to identify the STOP, RUN, or ERROR state. |
| RM_MOTOR_180_DEGREE_SpeedGet | Gets the measured motor speed in rpm for the GET STATUS command. |
| RM_MOTOR_180_DEGREE_ErrorCheck | Gets the detected motor error flags for application-level error reporting and handling. |
| RM_MOTOR_180_DEGREE_ErrorSet | Sets an external motor error. The application uses this API to report a hardware over-current event detected by TAPA. |

## Verifying Operation ##

### Hardware Connections ###

Require a RH850 MCU and an inverter board, a BLDC motor, supply power, connecting wires to run the project.

Wire Connections between RH850 U2B10 and Inverter Board:

| RH850 U2B10      |              |                 |               |            | Inverter Board  |                               |
| -----------------| ------------ | --------------- | ------------- | :--------: | --------------- | ----------------------------- |
| **Module**       | **Pin Name** | **Device Port** | **Piggy Pin** | **In/Out** | **Device Port** | **Function**                  |
| TAPA             | TAPA0UP      | P14_11          | CN14_J34      | Out        | CN3_29          | PWM U-phase Upper             |
| TAPA             | TAPA0UN      | P14_12          | CN5_H37       | Out        | CN3_27          | PWM U-phase Lower             |
| TAPA             | TAPA0VP      | P14_6           | CN5_G33       | Out        | CN3_33          | PWM V-phase Upper             |
| TAPA             | TAPA0VN      | P14_7           | CN5_G34       | Out        | CN3_31          | PWM V-phase Lower             |
| TAPA             | TAPA0WP      | P14_9           | CN14_K34      | Out        | CN4_03          | PWM W-phase Upper             |
| TAPA             | TAPA0WN      | P14_10          | CN14_J33      | Out        | CN4_01          | PWM W-phase Lower             |
| ADC              | ANN04_2      | ANN04_2         | CN15_B5       | In         | CN3_5           | U-phase current detection     |
| ADC              | ANN01_3      | ANN01_3         | CN15_B7       | In         | CN3_9           | W-phase current detection     |
| ADC              | ANN06_2      | ANN06_2         | CN15_A5       | In         | CN3_3           | DC bus voltage detection      |
| ADC              | ANN02_2      | ANN02_2         | CN15_A7       | In         | CN3_11          | U-phase voltage detection     |
| ADC              | ANN01_2      | ANN01_2         | CN15_A8       | In         | CN3_12          | V-phase voltage detection     |
| ADC              | ANN00_2      | ANN00_2         | CN15_A9       | In         | CN3_13          | W-phase voltage detection     |
| TAPA             | TAPA0ESO     | P20_0           | CN5_H29       | In         | CN4_12          | Over current detection        |
| Power            | VSS          | GND             | Any           | -          | CN3_25          | GND_D                         |
| Power            | VSS          | GND             | Any           | -          | CN3_04          | GND_A                         |
| Power            | VSS          | GND             | Any           | -          | CN4_31          | GND_A                         |
| Power            | VCC (3.3V)   | VCC             | Any           | -          | CN3 19          | AVCC                          |
| Power            | VCC (3.3V)   | VCC             | Any           | -          | CN3_23          | VCC                           |

Wire Connections between RH850 U2B10 and BLDC motor:

| RH850 U2B10|              |                 |               |            | BLDC Motor      |           |                                 |
| -----------| ------------ | --------------- | ------------- | :--------: | --------------- | :-------: | ------------------------------- |
| **Module** | **Pin Name** | **Device Port** | **Piggy Pin** | **In/Out** | **Motor Port**  | **Color** | **Function**                    |
| I/O Port   | P23_5        | P23_5           | CN5_H10       | In         | Hall_U          | Yellow    | Input mode for Hall signal (HU) |
| I/O Port   | P23_4        | P23_4           | CN5_G10       | In         | Hall_V          | White     | Input mode for Hall signal (HV) |
| I/O Port   | P23_3        | P23_3           | CN5_K10       | In         | Hall_W          | Blue      | Input mode for Hall signal (HW) |
| Power      | VSS          | GND             | Any           | -          | GND             | Black     | -                               |
| Power      | VCC (5V)     | VCC             | Any           | -          | VCC (5V)        | Red       | -                               |


Wire Connections between BLDC motor and the Inverter:

| BLDC Motor      |           | Inverter Board  |                |              |
| --------------- | :-------: | --------------- | :------------: | ------------ |
| **Motor Port**  | **Color** | **Device Port** | **Connection** | **Function** |
| U               | Orange    | CN2_U           | U <-> CN2_U    | U port       |
| V               | Green     | CN2_V           | V <-> CN2_V    | V port       |
| W               | Brown     | CN2_W           | W <-> CN2_W    | W port       |

Wire Connections between RH850 U2B10 and Personal computer via USB to Serial UART 5V TTL:

| RH850 U2B10     |              |               | USB to Serial UART 5V TTL |
| ----------------| ------------ | ------------- | ------------------------- |
|**Module**       | **Pin Name** | **Piggy Pin** | **Pin**                   |
| UART (RLIN35RX) |  P33_0       | CN16_F11      | Tx                        |
| UART (RLIN35TX) |  P33_1       | CN16_F10      | Rx                        |
| Power           |  GND         | GND           | GND                       |

Wire Connections between the Inverter and Power supply:

| Inverter Board | Power Supply |
| -------------- | ------------ |
| CN1_+          | VCC (24V)    |
| CN1_-          | GND          |

### Operation Commands ###

Below images showcases the example output on Tera Term:

Help commands of the application

![ep_help_commands](images/sample_application_help_command.png "Help Commands in Example Project")

Operation commands of the application

![ep_run_speed](images/sample_application_operation_command.png "Operation Commands in Example Project")
