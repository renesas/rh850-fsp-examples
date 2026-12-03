# Introduction #

This example code describes the sample program for a 2-phase hybrid stepper motor drive with vector control (FOC)
algorithm using resolver sensors based on Renesas U2x microcontroller.

> **Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the Stepper Motor Vector Control with Resolver sensors example project, the following resources are needed.

### Hardware ###

* Renesas RH850 U2B6 (V1) MCUs (R7F70255xFABB-C, R7F70255xAFABB-C, R7F70255xBFABB-C)
* Common Main board: Y-COMMON-MB-T1-V1
* Piggyback Board: Y-RH850-U2B-292PIN-PB-T1-V1
* Inverter board (RTK0EM0000B11020BJ)
* 2-phase hybrid stepper motor (R17PMK440CNVA4438)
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

![stepper_motor_vector_resolver](images/sample_application_block_diagram.png "Stepper Motor Vector Control with Resolver Sensors Block Diagram")

## FSP Modules Used ##

This section lists all the various modules used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name | Usage | Searchable Keyword |
| ----------- | ----- | ------------------ |
| fsp_common | Support multicore processing. PE0 is used for multicore boot and user interface, PE1 is used for motor control. | BSP |
| rm_stepper_motor_resolver | The stepper motor resolver vector control is used to control motor rotation in an application. This module is meant to be used with a 2-phase hybrid stepper motor and allows applications to start or stop motor rotation easily. | Motor |
| rm_stepper_motor_speed | The stepper motor speed module is used to control the speed of motor rotation in an application. This module should be called cyclically in an application (e.g. in cyclic timer interrupt). This module calculates d/q-axis current reference with input speed reference, current rotational speed, and d/q-axis current. | Motor |
| rm_stepper_motor_current | The stepper motor current module is used to control the electric current of the two motor phases in an application, using a full feedforward dq-axis decoupling with winding resistance compensation. | Motor |
| rm_stepper_motor_driver | The stepper motor driver module is used to translate phase voltage to PWM duty and output PWM for the two H-bridge phase drivers, and detect phase current and main line voltage. | Motor |
| rm_stepper_motor_sense_resolver | The stepper motor angle and speed calculation with a resolver module is used to calculate rotor angle and rotational speed in an application. | Motor |
| r_tsg3 | The Motor Control Timer (TSG3) is an 18-bit counter which can generate the output corresponding to various motor control systems. Two TSG3 units are used, one per stepper motor phase H-bridge (TSG30 for Phase A, TSG31 for Phase B). | TSG3 |
| r_rdc3al | The RDC3AL module processes sin-cos signals from the resolver and converts them into position and velocity values. | RDC3AL |
| r_pic | Peripheral Interconnect Controller used to manage signal routing between peripherals: configuring ADCK trigger sources from EMU3S interrupts, PWM output control for the two motor phases, routing the Hi-Z detection signal for the TAPA driver module, and synchronizing the simultaneous start of the TSG30/TSG31 PWM counters required for correct 2-phase operation. | PIC |
| r_adck | Analog-to-Digital Converter driver used for sampling motor phase currents (Phase A, Phase B) and DC bus voltage measurements required for vector control algorithm feedback and motor protection. | ADC |
| r_ostm | Timer driver used as the speed control timer to provide periodic interrupts for motor speed controller execution and timing management in the motor control application. | OSTM |
| r_rlin3_uart | UART supports the bidirectional communication between the MCU and external devices, such as a PC terminal, to manage motor operations effectively. | UART |
| r_ioport | Support IO pin configuration. | PORT |
| r_tapa | Support Asynchronous Hi-Z Control to detect a valid edge of a Hi-Z control asynchronous input signal (TAPAnTHASIN). When the valid edge of TAPAnTHASIN is detected, motor control outputs are forcibly stopped (Hi-Z output). | TAPA |

## Module Configuration Notes ##

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by referencing the Renesas RH850 U2B6 (V1) MCUs hardware user manual or by the hardware specification of the motor used and the actual situation when running the sample application.

> **Important - Simultaneous Start Trigger is mandatory for this middleware.**
> The stepper motor FOC middleware drives the motor with **two independent TSG3 units running in parallel**
> - TSG30 for Phase A and TSG31 for Phase B. Both PWM counters must start counting on exactly the same clock
> edge, otherwise the two phase PWM outputs are phase-shifted relative to each other, which introduces a
> systematic current/torque error and can produce shoot-through-like duty mismatches between the two H-bridges.
> Two things must be configured together for this to work: the **module-level "Simultaneous Start Trigger"
> function** must be enabled, and **its PIC10 group** must be enabled with both TSG30 and TSG31 selected as the
> units that start together. This is not an optional performance tweak - the module will not run
> correctly without it.

| Module | Parameter | Default Value | Used Value |
| ------ | --------- | ------------- |----------- |
| fsp_common | PEx Enable > PE1 | Disable | Enable |
| r_ioport | Noise Filter > PIC(TAPA) > TAPA3ESO > Digital Noise Elimination | Disable | Enable |
| r_ioport | Noise Filter > PIC(TAPA) > TAPA3ESO > Bypass Signal | Select filter signal | Select filter-bypass signal |
| r_ioport | Noise Filter > PIC(TAPA) > TAPA3ESO > Detection mode | Disable edge detection | Falling edge detection |
| rm_stepper_motor_resolver | General > Over current threshold (A) | 1.414F | 1.33F |
| rm_stepper_motor_resolver | General > Over voltage threshold (V) | 28.0F | 32.0F |
| rm_stepper_motor_resolver | General > Low voltage threshold (V) | 18.0F | 14.0F |
| rm_stepper_motor_resolver | General > Limit of over speed (rpm) | 500.0F | 300.0F |
| rm_stepper_motor_resolver | Interrupts > Callback | NULL | stepper_mtr_callback_resolver |
| rm_stepper_motor_speed | General > Low pass filter | Enable | Disable |
| rm_stepper_motor_speed | General > Limit of speed change per cycle (rad/s) | 0.5F | 0.048F |
| rm_stepper_motor_speed | General > Maximum rotational speed (rad/s) | 2650.0F | 200.0F |
| rm_stepper_motor_speed | General > Limit of q-axis current (A) | 1.67F | 1.414F |
| rm_stepper_motor_speed | Design parameter > Speed PI loop omega | 5.0F | 3.5F |
| rm_stepper_motor_speed | Open-Loop > d-axis current ramp step | 0.3F | 0.0004F |
| rm_stepper_motor_speed | Open-Loop > d-axis current reference | 0.3F | 0.75F |
| r_ostm | General > Period (us) | 1000 | 500 |
| r_ostm | Interrupts > OSTM Interrupt Priority | Disabled | Priority 12 |
| rm_stepper_motor_current | Design Parameter > Current PI loop omega (Hz) | 1.0F | 375.0F |
| rm_stepper_motor_driver | General > Dead time (raw counts) | 240 | 40 |
| rm_stepper_motor_driver | General > A/D conversion channel for Phase A current | 0 | 0 |
| rm_stepper_motor_driver | General > A/D conversion channel for Phase B current | 0 | 1 |
| rm_stepper_motor_driver | General > A/D conversion channel for DC bus voltage | 0 | 2 |
| rm_stepper_motor_driver | General > Using ADC Scan Group | 0 | 4 |
| r_adc | General > Data Format | 12-bit Signed Fixed-point | 12-bit Unsigned Integer Right Justified |
| r_adc | Virtual Channel 0 > General Control | Physical Channel ANN00 | Physical Channel ANN10 (Phase A current) |
| r_adc | Virtual Channel 1 > General Control | Physical Channel ANN00 | Physical Channel ANN11 (Phase B current) |
| r_adc | Virtual Channel 2 > General Control | Physical Channel ANN00 | Physical Channel ANN12 (Vbus) |
| r_adc | Scan Group 0 > Enable Scan Group 0 | Enable | Disable |
| r_adc | Scan Group 4 > Enable Scan Group 4 | Disable | Enable |
| r_adc | Scan Group 4 > End Virtual Channel Pointer | 0 | 2 |
| r_adc | Scan Group 4 > Scan Group End Interrupt | Disable | Enable |
| r_adc | Scan Group 4 > Trigger Method | Software | Hardware |
| r_adc | Scan Group 4 > ADCK0 Hardware Trigger Source | Disable | PIC2 |
| r_adc | Interrupts And Callback > Scan Group 4 Scan End Interrupt Priority | Disabled | Priority 5 |
| r_pic | ADC Trigger Selection > PIC20 > ADCK0 > SG4 | None | Selects The TSG30ADTRG0 |
| r_pic | Hi-Z Control > PIC10 > Selects Hi-Z control input signals for TSG30 (HIZCEN02) > TAPA3ESO Pin Input | None | Selected |
| r_pic | Hi-Z Control > PIC10 > Selects Hi-Z control input signals for TSG30 (HIZCEN02) > INTTSG30IER interrupt signal | None | Selected |
| r_pic | Hi-Z Control > PIC10 > Selects Hi-Z control input signals for TSG31 (HIZCEN03) > TAPA4ESO Pin Input | None | Selected |
| r_pic | Hi-Z Control > PIC10 > Selects Hi-Z control input signals for TSG31 (HIZCEN03) > INTTSG31IER interrupt signal | None | Selected |
| r_pic | **Simultaneous Start Trigger (module function enable)** | Disable | **Enable (mandatory)** |
| r_pic | **Simultaneous Start Trigger > PIC10 > GTM, TAUDJn, TSG3n, TBPAn and ENCAn > Start Trigger For TSG30** | - | **Enable (mandatory)** |
| r_pic | **Simultaneous Start Trigger > PIC10 > GTM, TAUDJn, TSG3n, TBPAn and ENCAn > Start Trigger For TSG31** | - | **Enable (mandatory)** |
| r_pic | **Simultaneous Start Trigger > PIC10 > Simultaneous Start Trigger** | Disable | **Enable (mandatory)** |
| r_tsg3 (TSG30) | Interrupts > Valley Interrupt > Interrupt Generation | Disable | Enable |
| r_tsg3 (TSG30) | Interrupts > Valley Interrupt > Interrupt Priority | Disabled | Priority 3 |
| r_tsg3 (TSG30) | Interrupts > Error Interrupt > Error Interrupt Generation | Disable | Enable |
| r_tsg3 (TSG30) | Interrupts > Error Interrupt > Interrupt Priority | Disabled | Priority 2 |
| r_tsg3 (TSG30) | Interrupts > Error Interrupt > Pinout 1&2 / 3&4 / 5&6 Simultaneous Active States Detection | Disable | Enable (all three) |
| r_tsg3 (TSG30) | Extra > Rewrite mode > Peak Reload Timing | Enable | Disable |
| r_tsg3 (TSG30) | Extra > Rewrite mode > Valley Reload Timing | Disable | Enable |
| r_tsg3 (TSG30) | Extra > A/D Conversion Trigger Function > Event Trigger 0 | None | A/D Conversion Trigger at the Valley Interrupt Timing (Up Counting) |
| r_tsg3 (TSG31) | Interrupts > Error Interrupt > Error Interrupt Generation | Disable | Enable |
| r_tsg3 (TSG31) | Interrupts > Error Interrupt > Interrupt Priority | Disabled | Priority 2 |
| r_tsg3 (TSG31) | Interrupts > Error Interrupt > Pinout 1&2 / 5&6 Simultaneous Active States Detection | Disable | Enable |
| r_tsg3 (TSG31) | Extra > Rewrite mode > Peak Reload Timing | Enable | Disable |
| r_tsg3 (TSG31) | Extra > Rewrite mode > Valley Reload Timing | Disable | Enable |
| r_rdc3al | Tracking Loop > Excitation signal source selection > RSO and COM pins signal selection | Excitation signal input from outside | Excitation voltage output |
| r_rdc3al | Tracking Loop > PI compensator bandwidth setting | Manually set the coefficients | Auto set the coefficients through loop gain |
| r_rdc3al | Tracking Loop > Auto set coefficients > PI compensator bandwidth | 800 Hz (fixed) | Automatic adjustment |
| r_rdc3al | Tracking Loop > Maximum angular velocity setting > Maximum angular velocity | 240000 RPM (RES 12BIT) | 15000 RPM |
| r_rdc3al | Tracking Loop > Monitor > Angular velocity measuring period setting | 12.8us | 204.8us |
| r_rdc3al | Automatic amplitude adjustment > Input Gain Resistance Flash Trimming Value Invalidation | The value for trimming from the flash memory | Input Gain Resistance Value |
| r_rdc3al | Automatic amplitude adjustment > Input Gain Resistance Value Selection | Input gain resistance value TYP + 0% | Input gain resistance value TYP - 40% |
| r_rdc3al | Automatic ROM Table Correction > Disable/Enable Automatic ROM Table Correction Select | Disable | Enable |
| r_rlin3_uart | General > Channel | 0 | 5 |
| r_rlin3_uart | Interrupts > RXI Interrupt Priority | Priority 12 | Priority 1 |
| r_rlin3_uart | Interrupts > TXI Interrupt Priority | Priority 12 | Priority 1 |
| r_rlin3_uart | Interrupts > Callback | NULL | user_uart_callback |
| r_tapa | General > Unit | TAPA0 | TAPA3 |
| r_tapa | General > Asynchronous Hi-Z Control Function | Disable | Enable |
| r_tapa | Asynchronous Hi-Z Control Function Configuration > Hi-Z Input Edge Selection | Does not detect valid edges | Detects a falling edge as the valid edge |
| r_tapa | General > Unit | TAPA0 | TAPA4 |
| r_tapa | General > Asynchronous Hi-Z Control Function | Disable | Enable |
| r_tapa | Asynchronous Hi-Z Control Function Configuration > Hi-Z Input Edge Selection | Does not detect valid edges | Detects a falling edge as the valid edge |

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

The table below lists the Stepper Motor Vector Control with Resolver sensors API used at the application layer by this example project.

| API Name                          | Usage                                                     |
| ---------------------------------- | --------------------------------------------------------- |
| RM_STEPPER_MOTOR_RESOLVER_Open        | This API is used to initialize the motor.                 |
| RM_STEPPER_MOTOR_RESOLVER_Close       | This API is used to close the motor.                      |
| RM_STEPPER_MOTOR_RESOLVER_Run         | This API is used to run the motor (start motor rotation). |
| RM_STEPPER_MOTOR_RESOLVER_Stop        | This API is used to stop the motor (stop motor rotation). |
| RM_STEPPER_MOTOR_RESOLVER_Reset       | This API is used to reset the motor.                      |
| RM_STEPPER_MOTOR_RESOLVER_ErrorSet    | This API is used to set error information for the motor.  |
| RM_STEPPER_MOTOR_RESOLVER_SpeedSet    | This API is used to set speed reference (rpm).            |
| RM_STEPPER_MOTOR_RESOLVER_PositionSet | This API is used to set position reference data           |
| RM_STEPPER_MOTOR_RESOLVER_StatusGet   | This API is used to get the current control status.       |
| RM_STEPPER_MOTOR_RESOLVER_AngleGet    | This API is used to get current rotor angle.               |
| RM_STEPPER_MOTOR_RESOLVER_SpeedGet    | This API is used to get the rotational speed.              |
| RM_STEPPER_MOTOR_RESOLVER_ErrorCheck  | This API is used to check for the occurrence of error.     |

## Verifying Operation ##

### Hardware Connections ###

Require a RH850 MCU and an inverter board, a 2-phase hybrid stepper motor, supply power, connecting wires to run the project.

Wire Connections between RH850 U2B6 (V1) and Inverter Board:

| RH850 U2B6 (V1) | | | | | Inverter Board | |
| -----------|-|-|-|-| -------------- |-|
| **Module** | **Pin Name**         | **Device Port** | **Piggy Pin** | **In/Out** | **Device Port** | **Function**    |
| TSG30      | TSG30O1              | P02_5           | CN15_43       | Out        | CNA Pin 9      | PWM phase A+ L  |
| TSG30      | TSG30O2              | P02_6           | CN15_44       | Out        | CNA Pin 12       | PWM phase A+ H  |
| TSG30      | TSG30O3              | P02_7           | CN15_39       | Out        | CNA Pin 4       | PWM phase A- L  |
| TSG30      | TSG30O4              | P02_8           | CN15_40       | Out        | CNA Pin 6       | PWM phase A- H  |
| TSG31      | TSG31O1              | P13_0           | CN14_68       | Out        | CNA Pin 8      | PWM phase B+ L  |
| TSG31      | TSG31O2              | P13_1           | CN14_69       | Out        | CNA Pin 11       | PWM phase B+ H  |
| TSG31      | TSG31O3              | P13_2           | CN14_72       | Out        | CNA Pin 7      | PWM phase B- L  |
| TSG31      | TSG31O4              | P13_3           | CN14_73       | Out        | CNA Pin 10       | PWM phase B- H  |
| ADC        | ADC current Phase A  | AN01_0          | CN5_38        | In         | CNB Pin 5       | Phase A current detection |
| ADC        | ADC current Phase B  | AN01_1          | CN15_2        | In         | CNB Pin 6       | Phase B current detection |
| ADC        | ADC Vbus             | AN01_2          | CN5_39        | In         | CNB Pin 8       | Supply voltage divider    |
| TAPA       | TAPA3ESO             | P12_5           | CN14_74       | In         | CNA Pin 5       | Over current detection    |
| Power      | VSS                  | GND             | JP9           | Out        | CNA Pin 17      | GND_D |
| Power      | VSS                  | GND             | JP9           | Out        | CNA Pin 18      | GND_D |
| Power      | VSS                  | GND             | JP9           | Out        | CNB Pin 19      | GND_A |
| Power      | VSS                  | GND             | JP9           | Out        | CNB Pin 20      | GND_A |

Wire Connections between RH850 U2B6 (V1) and Personal computer via USB to Serial UART 5V TTL:

| RH850 U2B6 (V1)    |               |               | USB to Serial UART 5V TTL |
| ------------- |-------------- |-------------- | ------------------------- |
|**Module**     | **Pin Name**  | **Piggy Pin** | **Pin**                   |
| RLIN35RX      | P33_0         | CN5_10        | TX (USB-UART)             |
| RLIN35TX      | P33_1         | CN5_6         | RX (USB-UART)             |
| Power         | GND           | GND           | GND                       |

In case of using UART via CN6 on the main board, select Channel 5 for the UART module and configure the main board as shown below:
![mainboard_uart_configuration](images/mainboard_uart_configuration.png "Uart mainboard configuration")

Wire Connections between RH850 U2B6 (V1) and Resolver sensor:

| RH850 U2B6 (V1) | | | | Resolver | |
| -----------|-|-|-| -------- |-|
|**Module**  | **Pin Name** | **Piggy Pin** | **Mainboard Pin**| **In/Out** | **Resolver Port** | **Function** |
|RDC3AL | AN25_0 | CN15_29 | CN5_2 | In  | Excitation + | Excitation+ Signal output |
|RDC3AL | AN25_1 | CN15_30 | CN5_4 | In  | Excitation - | Excitation- Signal output |
|RDC3AL | AN24_0 | CN15_21 | CN5_3 | Out | Sin +        | Sin+ input signal         |
|RDC3AL | AN24_1 | CN15_23 | CN5_1 | Out | Sin -        | Sin- input signal         |
|RDC3AL | AN24_3 | CN15_24 | CN5_7 | Out | Cos +        | Cos+ input signal         |
|RDC3AL | AN24_2 | CN15_22 | CN5_5 | Out | Cos -        | Cos- input signal         |

**Note: Connect signal from resolver sensor into mainboard pin, and setting the mainboard option like below by the Y-COMMON-MB-T1-V1 Configuration Tool**
![mainboard_configuration](images/mainboard_configuration.png "Require mainboard configuration")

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

The images below show the sample outputs on Tera Term:

HELP command:

![ep_common_commands](images/sample_application_help_command.png "Example Project HELP Command")

Position running command:

![ep_run_position](images/sample_application_run_position_command.png "Example Project RUN Position Commands")

The program will return an error message if an issue is detected:

![ep_run_issue](images/sample_application_run_issue_report.png "Example Project Error Report and Issue Commands")

# Debugging Tips - Stepper Motor Resolver Example Project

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

In `rm_stepper_motor_current` stack:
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

> **Note - stepper motors are especially sensitive to resolver signal quality.**
> A hybrid stepper motor has a very high number of rotor pole pairs (tens of electrical cycles per mechanical revolution), so the mechanical angle read from the resolver is multiplied by the pole-pair count to obtain the electrical angle used by the FOC control loop. Any jitter, offset, or noise on the resolver signal is multiplied by that same factor onto the electrical angle - a small mechanical-angle error that would be negligible on a low-pole-pair motor can become a large electrical-angle error here, showing up as torque ripple, current distortion, or instability that appears to be a control-loop tuning problem but is actually a sensing problem.
**Verify the resolver signal thoroughly before assuming the FOC middleware itself needs tuning.**

Before tuning the speed loop, verify:

- The excitation signal supplied to the resolver (amplitude and frequency) is correct, and the SIN/COS signals returned by the resolver are within the expected amplitude range with no clipping or DC offset drift - check the mainboard configuration before running the application.
- Ensure the resolver feedback signal is accurate: probe SIN/COS with an oscilloscope while slowly rotating the shaft by hand and confirm both signals trace a clean, consistent envelope (no dropouts, no asymmetry between the positive and negative half-cycles).
- Verify the RDC3AL (or equivalent R/D converter) tracking-loop configuration - in particular the input gain resistance selection and PI compensator bandwidth - is matched to the resolver's actual excitation/feedback amplitude; an incorrect gain setting can cause tracking loss, especially at higher speed.
- If the motor does not rotate during angle-offset calibration (open-loop d-axis alignment), increase the d-axis alignment current in `rm_stepper_motor_speed` configuration:

```xml
Open-Loop | Reference of d-axis current
```

- Confirm the mechanical-to-electrical angle offset obtained during calibration is repeatable across power cycles; a resolver wiring or gain issue often shows up as an offset that drifts between calibration runs rather than staying constant. Because of the high pole-pair count, check this repeatability at the **electrical**-angle level, not only the mechanical level - a mechanical offset error that looks small can still repeat inconsistently once multiplied into electrical angle.

Incorrect resolver configuration may cause startup failure, vibration, high current, or different behavior between CW and CCW operation.

**Acceptance criteria:** Smooth rotation, clean and stable SIN/COS feedback, and a repeatable angle offset (mechanical and electrical) in both required directions.

### 3. Tune the PLL Filter (`rm_stepper_motor_sense_resolver`)

`rm_stepper_motor_sense_resolver` includes an optional PLL filter that smooths the resolver-derived angle and speed calculation. Use it when the raw resolver-derived speed is too noisy for stable current/speed control; leave it disabled if the raw signal is already clean enough, since filtering always adds response delay.

User-configurable parameters (`PLL Filter Parameter` group):

| Parameter | Default | Meaning | Tuning guidance |
|---|---|---|---|
| `PLL Filter option` | Enable | Turns the PLL filter on/off. | Enable to reduce measurement noise on the estimated angle/speed. Disable if the raw resolver signal is already clean and the extra response delay is not acceptable for the application. |
| `Cut-off frequency (Hz)` | 100.0F | The PLL filter's 3 dB cut-off frequency; sets how aggressively it smooths the signal. | Increase for a faster response (but more resolver noise passes through); decrease for stronger smoothing (but more response delay). Always verify the result on the actual motor system - this is a trade-off, not a value that can be chosen from datasheet numbers alone. |
| `Filter frequency (Hz)` | 20000.0F | The execution/sampling rate at which the PLL filter itself runs. | Set this to the actual rate at which the resolver angle/speed calculation is executed in this application (e.g. the current-loop or angle-calculation interrupt rate) - not an arbitrary value. A mismatch here changes the effective filter bandwidth away from what `Cut-off frequency` implies. |
| `Maximum speed threshold (rpm)` | 5000.0F | Maximum expected **mechanical** motor speed. | Set it above the highest intended operating speed, but below the safe mechanical speed limit of the motor, resolver, coupling, and connected load - this bounds the PLL's speed estimate, it does not by itself limit the motor's actual speed. |

> The PLL's proportional/integral gains and internal bandwidth are derived automatically by the Configurator
> from `Cut-off frequency` (a standard critically-damped second-order PLL design around the chosen 3 dB cut-off) - they are not directly user-editable, so **`Cut-off frequency` is the only real tuning knob**.
> `Filter frequency` and `Maximum speed threshold` are set once to match the application (execution rate and safe speed range) rather than tuned iteratively.

| Symptom | Tuning Direction | Acceptance Criteria |
|---|---|---|
| Estimated speed/angle is noisy, current or speed loops are jittery | Decrease `Cut-off frequency` to smooth more | Noise on the estimated speed is reduced to an acceptable level |
| Speed/position response feels sluggish or lags the real motor motion | Increase `Cut-off frequency` for a faster response | Estimated speed tracks real motor speed with acceptable delay |
| Speed control becomes unstable or oscillates only when the PLL filter is enabled | Reduce `Cut-off frequency`, or verify `Filter frequency` matches the actual execution rate | No PLL-induced oscillation; if the instability disappears with the filter disabled, `Filter frequency` or `Cut-off frequency` is very likely mismatched to the real execution rate |

> As with the current and speed loops, tune the PLL filter only after the resolver hardware signal itself has been verified clean  - filtering can mask, but does not fix, an underlying signal-quality problem.

### 4. Speed Control Tuning

Tune the speed control only after stable current control and correct resolver operation have been confirmed.

Main tuning parameters:

In `rm_stepper_motor_speed` stack:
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

During angle-offset calibration, the rotor is aligned using **closed-loop d-axis current PI control**. The d-axis current reference is ramped up toward its target magnitude while the commanded current vector is aligned first at 90° electrical angle, then at 0° electrical angle. After holding the rotor at 0° electrical for a settling period, the module samples the resolver position multiple times to compute the mechanical-to-electrical angle offset, then waits once more before handing control over to the closed-loop speed controller.

In `rm_stepper_motor_speed` stack (`Open-Loop` group):
- `Reference of d-axis current`: Target d-axis current magnitude used during alignment
- `Step of d-axis current climbing`: Ramp step applied each speed-control cycle while raising the d-axis current toward its target
- `Angle Adjust Wait Time`: Number of speed-control cycles held at 0° electrical before offset sampling begins
- `Angle Offset Samples Number`: Number of resolver-position samples averaged to compute the angle offset
- `Idle State Wait Time`: Number of speed-control cycles to wait after sampling, before switching to closed-loop control

| Symptom | Parameter to Check | Tuning Direction |
|---|---|---|
| Rotor doesn't settle at 90°/0° during alignment, or alignment feels weak | `Reference of d-axis current` | Increase gradually within the allowable current range |
| Current rises too quickly / mechanical shock during alignment ramp-up | `Step of d-axis current climbing` | Reduce the ramp-up step |
| Offset result is noisy or inconsistent between calibration runs | `Angle Offset Samples Number` | Increase the sample count for better averaging (increases calibration time) |
| Offset is sampled before the rotor has mechanically settled at 0° electrical | `Angle Adjust Wait Time` | Increase the settling time before sampling starts |
| Transition to closed-loop speed control right after calibration is abrupt | `Idle State Wait Time` | Increase this idle period to allow settling before closed-loop control takes over |
| Insufficient acceleration after transition to closed-loop control | `Limit of q-axis current`, speed PI parameters | Check available torque and speed-loop response |

### 5. Final Verification

After tuning, verify:

- Repeated startup
- CW and CCW operation
- Current tracking (`Id`, `Iq`)
- Speed response
- Resolver SIN/COS signal integrity and angle-tracking accuracy (mechanical and electrical) across runs
- Acceleration/deceleration behavior: command a speed reference ramp/step in both directions and confirm the transition is smooth - no excessive overshoot on `Iq`, no current saturation, no audible vibration, and no loss of synchronization or stall, across the configured `Maximum mechanical speed reference step`
- Required speed and load range

> **Tune the inner current loop before the outer speed loop, and verify the resolver signal and PLL filter before either. Do not use speed-loop tuning to compensate for unstable current control or unreliable position sensing.**
