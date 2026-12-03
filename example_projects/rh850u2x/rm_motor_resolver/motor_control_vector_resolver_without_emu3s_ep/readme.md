# Introduction #

This example code describes the sample program for a Brushless DC (BLDC) motor drive with vector control algorithm
using resolver sensors based on Renesas U2x microcontroller.

> **Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the Motor Vector Control with Resolver sensors example project, the following resources are needed.

### Hardware ###

* Renesas RH850 U2B6 MCUs (R7F70255xFABB-C, R7F70255xAFABB-C, R7F70255xBFABB-C)
* Common Main board: Y-COMMON-MB-T1-V1
* Piggyback Board: Y-RH850-U2B-292PIN-PB-T1-V1
* Renesas Flexible Motor Control Inverter Board MCI-LV-1 (RTK0EM0000B12020BJ)
* BLDC motor (R42BLD30L3)
* Resolver (V23401-T2071-B101)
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

Refer to the documentations related to vector control algorithms on the official Renesas website.

# Project Notes #

## Sample Application Block Diagram ##

![motor_vector_resolver](images/sample_application_block_diagram.png "Motor Vector Control with Resolver Sensors Block Diagram")

## FSP Modules Used ##

This section lists all the various modules used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name | Usage | Searchable Keyword |
| ----------- | ----- | ------------------ |
| fsp_common | Support multicore processing. PE0 is used for multicore boot and user interface, PE1 is used for motor control. | BSP |
| rm_motor_resolver | The motor resolver vector control is used to control motor rotation in an application. This module is meant to be used with Permanent Magnet Synchronous Motor (PMSM) motors and allows applications to start or stop motor rotation easily. | Motor |
| rm_motor_speed | The motor speed is used to control the speed of motor rotation in an application. This module should be called cyclically in an application (e.g. in cyclic timer interrupt). This module calculates d/q-axis current reference with input speed reference, current rotational speed, and d/q-axis current. | Motor |
| rm_motor_current | The motor current module is used to control the electric current of motor rotation in an application. | Motor |
| rm_motor_driver | The motor driver module is used to translate phase voltage to PWM duty and output PWM, and detect phase current and main line voltage. | Motor |
| rm_motor_sense_resolver | The motor angle and speed calculation with an resolver module is used to calculate rotor angle and rotational speed in an application. | Motor |
| rm_motor_position | The motor position is used to control the position of motor rotor in an application. This module should be called cyclically in an application (e.g. in cyclic timer interrupt). This module calculates speed reference with inputted position reference and current rotational speed. | Motor |
| r_tsg3 | The Motor Control Timer (TSG3) is 18-bit counter which can generate the output corresponding to various motor control systems. | TSG3 |
| r_rdc3al | The RDC3AL module processes sin-cos signals from the resolver and converts them into position and velocity values. | RDC3AL |
| r_pic | Peripheral Interconnect Controller used to manage signal routing between peripherals, specifically configuring ADCK trigger sources from EMU3S interrupts and PWM output control for motor phases and routing signal for High-Z detection in TAPA driver module. | PIC  |
| r_adck | Analog-to-Digital Converter driver used for sampling motor phase currents (U, V, W) and DC bus voltage measurements required for vector control algorithm feedback and motor protection. | ADC |
| r_ostm | Timer driver used as the speed control timer to provide periodic interrupts for motor speed controller execution and timing management in the motor control application. | OSTM |
| r_rlin3_uart | UART supports the bidirectional communication between the MCU and external devices, such as a PC terminal, to manage motor operations effectively. | UART |
| r_ioport | Support IO pin configuration. | PORT |
| r_tapa | Support Asynchronous Hi-Z Control to detect a valid edge of Hi-Z control asynchronous input signal (TAPAnTHASIN). When the valid edge of TAPAnTHASIN is detected, motor control outputs are forcibly stopped (Hi-Z output). This function also supports using a software trigger to start and stop Hi-Z control. | TAPA |

## Module Configuration Notes ##

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by referencing the Renesas RH850 U2B6 MCUs hardware user manual or by the hardware specification of the motor used and the actual situation when running the sample application.

| Module | Parameter | Default Value | Used Value |
| ------ | --------- | ------------- |----------- |
| fsp_common | PEx Enable > PE1 | Disable | Enable |
| r_ioport | Noise Filter > PIC(TAPA) > TAPA3ESO > Digital Noise Elimination | Disable | Enable |
| r_ioport | Noise Filter > PIC(TAPA) > TAPA3ESO > Bypass Signal | Select filter signal | Select filter-bypass signal |
| r_ioport | Noise Filter > PIC(TAPA) > TAPA3ESO > Detection mode | Disable edge detection | Falling edge detection |
| rm_motor_resolver | General > Limit of over speed (rpm) | 2100.0F | 3200.0F |
| rm_motor_resolver | Interrupts > Callback | NULL | mtr_callback_resolver |
| rm_motor_speed | General > Step of speed climbing (rpm) | 0.5F | 0.05F |
| rm_motor_speed | General > Maximum rotational speed (rpm) | 2650.0F | 3200.0F |
| rm_motor_speed | General > Speed LPF omega | 10.0F | 250.0F |
| rm_motor_speed | General > Limit of q-axis current (A) | 1.67F | 1.8F |
| rm_motor_speed | General > Open-loop damping | Enable | Disable |
| rm_motor_speed | General > Torque compensation for sensorless transition | Enable | Disable |
| rm_motor_speed | Design parameter > Speed PI loop omega | 5.0F | 3.0F |
| r_ostm | General > Period | 1000 | 500 |
| r_ostm | Interrupts > OSTM Interrupt Priority | Priority 12 | Priority 8 |
| r_ostm | Interrupts > Generate at Start | Disable | Enable |
| rm_motor_position | General > Position omega | 2.0F | 10.0F |
| rm_motor_position | Position Profiling > Accel time | 0.5F | 0.3F |
| rm_motor_current | Open-Loop > Reference of max d-axis voltage [V] | 6.5F | 3.5F |
| rm_motor_current | Design Parameter > Current PI loop omega (Hz) | 300.0F | 334.6041F |
| rm_motor_current | Design Parameter > Current PI loop zeta | 1.0F | 0.8301F |
| rm_motor_driver | General > PWM output port UP | 0 | BSP_IO_PORT_P21_PIN_3 |
| rm_motor_driver | General > PWM output port UN | 0 | BSP_IO_PORT_P21_PIN_2 |
| rm_motor_driver | General > PWM output port VP | 0 | BSP_IO_PORT_P21_PIN_5 |
| rm_motor_driver | General > PWM output port VN | 0 | BSP_IO_PORT_P21_PIN_4 |
| rm_motor_driver | General > PWM output port WP | 0 | BSP_IO_PORT_P25_PIN_3 |
| rm_motor_driver | General > PWM output port WN | 0 | BSP_IO_PORT_P25_PIN_4 |
| rm_motor_driver | General > A/D conversion channel for U Phase current | 0 | 2 |
| rm_motor_driver | General > A/D conversion channel for V Phase current | 1 | 0 |
| rm_motor_driver | General > A/D conversion channel for W Phase current | 2 | 1 |
| rm_motor_driver | General > Using ADC Scan Group | ADC_GROUP_MASK_0 | ADC_GROUP_MASK_4 |
| rm_motor_driver | General > Conversion level of A/D conversion for voltage	| 1.0F | 0.9875F |
| r_adc | General > Data Format | 12-bit Signed Fixed-point | 12-bit Unsigned Integer Right Justified |
| r_adc | Virtual Channel > Virtual Channel 0 > General Control | Physical Channel ANN00 | Physical Channel ANN10 |
| r_adc | Virtual Channel > Virtual Channel 1 > General Control | Physical Channel ANN00 | Physical Channel ANN11 |
| r_adc | Virtual Channel > Virtual Channel 2 > General Control | Physical Channel ANN00 | Physical Channel ANN12 |
| r_adc | Virtual Channel > Virtual Channel 3 > General Control | Physical Channel ANN00 | Physical Channel ANN13 |
| r_adc | Scan Group 0 > Enable Scan Group 0 | Enable | Disable |
| r_adc | Scan Group 4 > Enable Scan Group 4 | Disable | Enable |
| r_adc | Scan Group 4 > End Virtual Channel Pointer | 0 | 3 |
| r_adc | Scan Group 4 > Scan Group End Interrupt | Disable | Enable |
| r_adc | Scan Group 4 > Trigger Method | Software | Hardware |
| r_adc | Scan Group 4 > ADCK0 Hardware Trigger Source | Disable | PIC2 |
| r_adc | Interrupts And Callback > Scan Group 4 Scan End Interrupt Priority | Disabled | Priority 5 |
| r_pic | ADC Trigger Selection > ADCK/ADCJ Trigger Selection > PIC20 > ADCK0 > SG4 | None | Selects The TSG30ADTRG0 |
| r_pic | Hi-Z Control > PIC10 > Selects Hi-Z control input signals for TSG30 > TAPA3ESO Pin Input | None | Selected |
| r_pic | Hi-Z Control > PIC10 > Selects Hi-Z control input signals for TSG30 > INTTSG30IER interrupt signal | None | Selected |
| r_tsg3 | Interrupts > Valley Interrupt > Interrupt Generation | Disable | Enable |
| r_tsg3 | Interrupts > Valley Interrupt > Interrupt Priority | Disabled | Priority 3 |
| r_tsg3 | Interrupts > Error Interrupt > Error Interrupt Generation | Disable | Enable |
| r_tsg3 | Interrupts > Error Interrupt > Pinout 5 and 6 Simultaneous Active States Detection Interrupt Generation | Disable | Enable |
| r_tsg3 | Interrupts > Error Interrupt > Pinout 3 and 4 Simultaneous Active States Detection Interrupt Generation | Disable | Enable |
| r_tsg3 | Interrupts > Error Interrupt > Pinout 1 and 2 Simultaneous Active States Detection Interrupt Generation | Disable | Enable |
| r_tsg3 | Interrupts > Error Interrupt > Interrupt Priority | Disabled | Priority 2 |
| r_tsg3 | Extra > Rewrite mode > Peak Reload Timing | Enable | Disable |
| r_tsg3 | Extra > Rewrite mode > Valley Reload Timing | Disable | Enable |
| r_tsg3 | Extra > A/D Conversion Trigger Function > Event Trigger > A/D Conversion Trigger 0 | None | A/D Conversion Trigger at the Valley Interrupt Timing for Counter during Up Counting |
|    r_tsg3    |    Pins    >     TSG30O1    |     None    |         P21_2    |
|    r_tsg3    |    Pins    >     TSG30O2    |     None    |         P21_3    |
|    r_tsg3    |    Pins    >     TSG30O3    |     None    |         P21_4    |
|    r_tsg3    |    Pins    >     TSG30O4    |     None    |         P21_5    |
|    r_tsg3    |    Pins    >     TSG30O5    |     None    |         P25_4    |
|    r_tsg3    |    Pins    >     TSG30O6    |     None    |         P25_3    |
| r_rdc3al | Tracking Loop > Excitation signal source selection > RSO and COM pins signal selection | Excitation signal input from outside | Excitation voltage output |
| r_rdc3al | Tracking Loop > PI compensator bandwidth setting > Manually set the coefficients > ERR deviation weighting | x1 | x3 |
| r_rdc3al | Tracking Loop > PI compensator bandwidth setting > Manually set the coefficients > Kp gain selection | x1 | x0.25 |
| r_rdc3al | Tracking Loop > PI compensator bandwidth setting > Manually set the coefficients > Ki gain selection | x1 | x0.125 |
| r_rdc3al | Tracking Loop > PI compensator bandwidth setting > Manually set the coefficients > Low Kv gain selection | x1 | x0.0625 |
| r_rdc3al | Tracking Loop > PI compensator bandwidth setting > Manually set the coefficients > High Kv gain selection | x32 | x64 |
| r_rdc3al | Tracking Loop > PI compensator bandwidth setting > Auto set the coefficients through loop gain > PI compensator bandwidth | 800 Hz | 500 Hz |
| r_rdc3al | Tracking Loop > Maximum angular velocity setting > Maximum angular velocity | 240000 RPM (RES 12BIT) | 15000 RPM (RES 16BIT) |
| r_rdc3al | Tracking Loop > Monitor > Angular velocity measuring period setting | 12.8us | 204.8us |
| r_rdc3al | Automatic amplitude adjustment > PGA Gain	 | PGA Gain Normal (RE 970) | PGA Gain X1 (RE 21K) |
| r_rdc3al | Automatic amplitude adjustment > Input Gain Resistance Flash Trimming Value Invalidation | The value for trimming from the flash memory | Input Gain Resistance Value |
| r_rdc3al | Automatic amplitude adjustment > Input Gain Resistance Value Selection | Input gain resistance value TYP + 0% | Input gain resistance value TYP - 40% |
| r_rdc3al | Automatic ROM Table Correction > Disable/Enable Automatic ROM Table Correction Select | Disable | Enable |
| r_rlin3_uart | General > Channel | 0 | 5 |
| r_rlin3_uart | Interrupts > Callback | NULL | user_uart_callback |
| r_rlin3_uart | Pins > RLIN35RX | None | P33_0 |
| r_rlin3_uart | Pins > RLIN35TX | None | P33_1 |
| r_tapa | General > Unit | TAPA0 | TAPA3 |
| r_tapa | General > Asynchronous Hi-Z Control Function | Disable | Enable |
| r_tapa | Asynchronous Hi-Z Control Function Configuration > Hi-Z Input Edge Selection | Does not detect valid edges | Detects a falling edge as the valid edge |


## API Usage ##

The table below lists the Motor Vector Control with Resolver sensors API used at the application layer by this example project.

| API Name                      | Usage                                                     |
| ----------------------------- | --------------------------------------------------------- |
| RM_MOTOR_RESOLVER_Open        | This API is used to initialize the motor.                 |
| RM_MOTOR_RESOLVER_Close       | This API is used to close the motor.                      |
| RM_MOTOR_RESOLVER_Run         | This API is used to run the motor (start motor rotation). |
| RM_MOTOR_RESOLVER_Stop        | This API is used to stop the motor (stop motor rotation). |
| RM_MOTOR_RESOLVER_Reset       | This API is used to reset the motor.                      |
| RM_MOTOR_RESOLVER_ErrorSet    | This API is used to set error information for the motor.  |
| RM_MOTOR_RESOLVER_SpeedSet    | This API is used to set speed reference (rpm).            |
| RM_MOTOR_RESOLVER_PositionSet | This API is used to set position reference data           |
| RM_MOTOR_RESOLVER_StatusGet   | This API is used to get the current control status.       |
| RM_MOTOR_RESOLVER_AngleGet    | This API is used to get current rotor angle.              |
| RM_MOTOR_RESOLVER_SpeedGet    | This API is used to get the rotational speed.             |
| RM_MOTOR_RESOLVER_ErrorCheck  | This API is used to check for the occurrence of error.    |

## Verifying Operation ##

### Hardware Connections ###

Require a RH850 MCU and an inverter board, a BLDC motor, supply power, connecting wires to run the project.

Wire Connections between RH850 U2B6 and Inverter Board:

| RH850 U2B6 | | | | | Inverter Board | |
| -----------|-|-|-|-| -------------- |-|
| **Module** | **Pin Name** | **Device Port** | **Piggy Pin** | **In/Out** | **Device Port** | **Function** |
| TSG3       | TSG3 PWM U-Phase (Upper) | P21_3  | CN14_30 | Out | CN3_27 | PWM U-phase (Lower)             |
| TSG3       | TSG3 PWM U-Phase (Lower) | P21_2  | CN14_28 | Out | CN3_29 | PWM U-phase (Upper)             |
| TSG3       | TSG3 PWM V-Phase (Upper) | P21_5  | CN14_34 | Out | CN3_31 | PWM V-phase (Lower)             |
| TSG3       | TSG3 PWM V-Phase (Lower) | P21_4  | CN14_32 | Out | CN3_33 | PWM V-phase (Upper)             |
| TSG3       | TSG3 PWM W-Phase (Upper) | P25_3  | CN14_38 | Out | CN4_1  | PWM W-phase (Lower)             |
| TSG3       | TSG3 PWM W-Phase (Lower) | P25_4  | CN14_36 | Out | CN4_3  | PWM W-phase (Upper)             |
| ADC        | ADC current U-Phase      | AN01_2 | CN5_39  | In | CN3_5  | U-phase current detection       |
| ADC        | ADC current V-Phase      | AN01_0 | CN5_38  | In | CN3_7  | V-phase current detection       |
| ADC        | ADC current W-Phase      | AN01_1 | CN15_2  | In | CN3_9  | W-phase current detection       |
| ADC        | ADC Vbus                 | AN01_3 | CN5_36  | In | CN3_3  | DC bus voltage detection        |
| TAPA       | TAPA3ESO                 | P12_5  | CN14_74 | In  | CN4_12 | Over current detection          |
| Power      | VSS                      | GND    | JP9     | Out | CN3_25 | DGND                            |
| Power      | VSS                      | GND    | JP9     | Out | CN4_31 | AGND                            |
| Power      | VSS                      | GND    | JP9     | Out | CN3_4  | AGND                            |
| Power      | VCC                      | 3.3VDC | CN10_25 | Out | CN3_19 | AVCC                            |
| Power      | VCC                      | 3.3VDC | CN10_25 | Out | CN3_23 | VCC                             |

Wire Connections between RH850 U2B6 and Personal computer via USB to Serial UART 5V TTL:
| RH850 U2B6    |               |               | USB to Serial UART 5V TTL |
| ------------- |-------------- |-------------- | ------------------------- |
|**Module**     | **Pin Name**  | **Piggy Pin** | **Pin**                   |
| GPIO          | P2_01         | CN15_49       | RX                        |
| GPIO          | P2_04         | CN15_46       | TX                        |
| Power         | GND           | GND           | GND                       |

In case of using UART via CN6 on the main board, select Channel 5 for the UART module and configure the main board as shown below:
![mainboard_uart_configuration](images/mainboard_uart_configuration.png "Uart mainboard configuration")


Wire Connections between RH850 U2B6 and Resolver sensor:

| RH850 U2B6 | | | | Resolver | |
| -----------|-|-|-| -------- |-|
|**Module**  | **Pin Name** | **Piggy Pin** | **Mainboard Pin**| **In/Out** | **Resolver Port** | **Function** |
|RDC3AL | AN25_0 | CN15_29 | CN5_2 | In  | Excitation + | Excitation+ Signal output |
|RDC3AL | AN25_1 | CN15_30 | CN5_4 | In  | Excitation - | Excitation- Signal output |
|RDC3AL | AN24_0 | CN15_21 | CN5_3 | Out | Sin +        | Sin+ input signal         |
|RDC3AL | AN24_1 | CN15_23 | CN5_1 | Out | Sin -        | Sin- input signal         |
|RDC3AL | AN24_3 | CN15_24 | CN5_7 | Out | Cos +        | Cos+ input signal         |
|RDC3AL | AN24_2 | CN15_22 | CN5_5 | Out | Cos -        | Cos- input signal         |

**Note: Connect signal from resolver sensor into mainboard pin, and setting the mainboard option in like below by the Y-COMMON-MB-T1-V1 Configuration Tool**
![mainboard_configuration](images/mainboard_configuration.png "Require mainboard configuration")

Wire Connections between BLDC motor and the Inverter:

| BLDC Motor        |           | Inverter Board    |                   |               |
| ----------------- | --------- | ----------------- | ----------------- | ------------- |
| **Motor Port**    | **Color** | **Device Port**   | **Connection**    | **Function**  |
| U                 | Orange    | CN2_U             | U <-> CN2_U       | U port        |
| V                 | Green     | CN2_V             | V <-> CN2_V       | V port        |
| W                 | Brown     | CN2_W             | W <-> CN2_W       | W port        |

Wire Connections between the Inverter and Power supply:

| Inverter Board    | Power Supply  |
| ----------------- | ------------- |
| CN1_+             | VCC (24V)     |
| CN1_-             | GND           |

**Note: These jumpers must be set to 3.3 V to ensure the correct voltage reference for ADC conversion.**
![piggy_configuration](images/piggy_configuration.png "Require piggy configuration")

### Operation Commands ###

The images below shows the sample outputs on Tera Term:

HELP command:

![ep_common_commands](images/sample_application_help_command.png "Example Project HELP Command")

Speed running commands:

![ep_run_speed](images/sample_application_run_speed_command.png "Example Project RUN Speed Commands")

Position running command:

![ep_run_position](images/sample_application_run_position_command.png "Example Project RUN Position Commands")

The program will return an error message if an issue detected:

![ep_run_issue](images/sample_application_run_issue_report.png "Example Project Error Report and Issue Commands")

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

#### Verify Software Configuration

Even when motors of the same model are used, manufacturing tolerances and operating conditions may cause variations in electrical and mechanical characteristics. In addition, differences in the inverter, load, and overall system may affect control performance. Therefore, the control parameters provided with this example are reference values and may require tuning for the target system.

Before tuning the current PI controller, verify the current measurement path.

### 1. Tune Current Control

Main tuning parameters:

In `rm_motor_current` stack:
- `Design Parameter | Current PI loop omega (Hz)`: Current-control natural frequency
- `Design Parameter | Current PI loop zeta`: Current-control damping ratio

Verify current tracking:

- `f_id_ref` <-> `f_id_ad`
- `f_iq_ref` <-> `f_iq_ad`

| Symptom | Tuning Direction | Acceptance Criteria |
|---|---|---|
| Current response is too slow | Increase `Current PI loop omega` gradually | Current follows its reference with acceptable response time |
| Current overshoots or oscillates | Reduce `Current PI loop omega` and/or adjust `Current PI loop zeta` | No sustained current oscillation |
| `f_vd_ref` / `f_vq_ref` becomes excessively large | Check current error and PI integral term before changing gains | Voltage command remains bounded |

> `f_id_ref` and `f_iq_ref` are generated by the upper control loop. Evaluate whether `f_id_ad` and `f_iq_ad` correctly follow these references.

### 2. Verify Resolver Operation

Before tuning the speed loop, verify:

- The excitation signal supplied to the resolver (amplitude and frequency) is correct, and the SIN/COS signals returned by the resolver are within the expected amplitude range with no clipping or DC offset drift - check the mainboard configuration before running the application.
- Ensure the resolver feedback signal is accurate: probe SIN/COS with an oscilloscope while slowly rotating the shaft by hand and confirm both signals trace a clean, consistent envelope (no dropouts, no asymmetry between the positive and negative half-cycles).
- Verify the RDC3AL (or equivalent R/D converter) tracking-loop configuration - in particular the input gain resistance selection and PI compensator bandwidth - is matched to the resolver's actual excitation/feedback amplitude; an incorrect gain setting can cause tracking loss, especially at higher speed.
- If the motor does not rotate during angle-offset calibration (open-loop d-axis alignment), increase the d-axis alignment voltage in `rm_motor_current` configuration:
   - `Open-Loop | Reference of max d-axis voltage [V]`

- Confirm the mechanical-to-electrical angle offset obtained during calibration is repeatable across power cycles; a resolver wiring or gain issue often shows up as an offset that drifts between calibration runs rather than staying constant.

Incorrect resolver configuration may cause startup failure, vibration, high current, or different behavior between CW and CCW operation.

**Acceptance criteria:** Smooth rotation, clean and stable SIN/COS feedback, and a repeatable angle offset in both required directions.

### 3. Speed Control Tuning

Tune the speed control only after stable current control and correct resolver operation have been confirmed.

Main tuning parameters:

In `rm_motor_speed` stack:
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

### 4. Final Verification

After tuning, verify:

- Repeated startup
- CW and CCW operation
- Current tracking (`Id`, `Iq`)
- Speed response
- Resolver SIN/COS signal integrity and angle-tracking accuracy across runs
- Acceleration/deceleration behavior: command a speed reference in both directions and confirm the transition is smooth
- Required speed and load range

> **Tune the inner current loop before the outer speed loop. Do not use speed-loop tuning to compensate for unstable current control.**