# Introduction #

This example code describes the sample program for a Brushless DC (BLDC) motor drive with Sensorless Trapezoidal (120-degree) control algorithm based on Renesas U2x microcontroller.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the Sensorless Motor 120 Control example project, the following resources are needed.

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

Refer to [Sensorless 120-degree conducting control of permanent magnetic synchronous motor  (r01an6844ej0121)](https://www.renesas.com/en/document/apn/sensorless-120-degree-conducting-control-permanent-magnet-synchronous-motor-mckmcb-ra-family)

# Project Notes #

## Sample Application Block Diagram ##

![motor_120_degree](images/sample_application_block_diagram.png "Sensorless Motor 120 Control with Block Diagram")

## FSP Modules Used ##

This section lists all the various modules used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name               | Usage                                                                                                                                                                                                       | Searchable Keyword |
| ------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------| ------------------ |
| fsp_common                | Support multicore processing. PE0 is used for multicore boot and user interface, PE1 is used for motor control.                                                                                             | BSP                |
| rm_motor_120_degree       | The sensorless motor 120 control module is used to control a motor rotation in an application.                                                                                                              | Motor              |
| rm_motor_120_control_sensorless | The motor control module is used to detect bemf signal according to 3 phase voltage, calculate and control speed in an application.                                                                   | Motor              |
| rm_motor_120_driver       | The motor driver module is used to translate phase voltage to PWM duty and output PWM, and detect phase current and main line voltage.                                                                      | Motor              |
| r_gtm                     | Generic Timer Module (GTM) is a module framework with submodules of different functionality. In this example, GTM is used as a timer module that generate 6-step PWM to control BLDC.                       | GTM                |
| r_pic                     | Peripheral Interconnect Controller used to manage signal routing between peripherals.                                                                                                                       | PIC                |
| r_adck                    | Analog-to-Digital Converter driver used for sampling motor phase currents (U, V, W) and DC bus voltage measurements required for vector control algorithm feedback and motor protection.                    | ADC                |
| r_ostm                    | Timer driver used as the speed control timer to provide periodic interrupts for motor speed controller execution and timing management in the motor control application.                                    | OSTM               |
| r_rlin3_uart              | UART supports the bidirectional communication between the MCU and external devices, such as a PC terminal, to manage motor operations effectively.                                                          | UART               |
| r_ioport                  | Support IO pin configuration.                                                                                                                                                                               | PORT               |

## Module Configuration Notes ##

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by referencing the Renesas RH850 U2x MCUs hardware user manual or by the hardware specification of the motor used and the actual situation when running the sample application.

| Module                                 | Parameter                                                                            | Default Value             | Used Value                              |
| -------------------------------------- | -------------------------------------------------------------------------------------| :-----------------------: | :-------------------------------------: |
| BSP CPU Config (fsp_common)            | PEx Enable > PE1                                                                     | Disable                   | Enable                                  |
| BSP CPU Config (fsp_common)            | PE0 Boot Control > PE1                                                               | Disable                   | Enable                                  |
| I/O Port (r_ioport)                    | Noise Filter > PIC(TAPA) > TAPA3ESO > Bypass Signal                                  | Select filter signal      | Select filter-bypass signal             |
| I/O Port (r_ioport)                    | Noise Filter > PIC(TAPA) > TAPA3ESO > Detection mode                                 | Disable edge detection    | Falling edge detection                  |
| Motor 120 degree (rm_motor_120_degree) | General > Limit of over current (A)                                                  | 3.0                       | 1.67                                    |
| Motor 120 degree (rm_motor_120_degree) | General > General > Limit of over voltage (V)                                        | 36.0                      | 30.0                                    |
| Motor 120 degree (rm_motor_120_degree) | General > Limit of over speed (rpm)                                                  | 4500.0                    | 4000.0                                  |
| Motor 120 degree (rm_motor_120_degree) | General > Limit of low voltage (V)                                                   | 18.0                      | 18.0                                    |
| Motor 120 degree (rm_motor_120_degree) | Interrupts > Callback                                                                | NULL                      | mtr_callback_event                      |
| Motor 120 control (rm_motor_120_control_sensorless) | General > Maximum voltage (V)                                           | 20.0                      | 20.0                                    |
| Motor 120 control (rm_motor_120_control_sensorless) | General > Minimum voltage (V)                                           | 3.0                       | 1.5                                     |
| Motor 120 control (rm_motor_120_control_sensorless) | General > Boot reference voltage (V)                                    | 3.0                       | 4.0                                     |
| Motor 120 control (rm_motor_120_control_sensorless) | General > Voltage ramp-up time                                          | 128                       | 40                                      |
| Motor 120 control (rm_motor_120_control_sensorless) | General > Voltage constant adjust time                                  | 64                        | 6                                       |
| Motor 120 control (rm_motor_120_control_sensorless) | General > Open loop start voltage (V)                                   | 3.0                       | 4.0                                     |
| Motor 120 control (rm_motor_120_control_sensorless) | General > Open loop maximum voltage (V)                                 | 6.5                       | 4.0                                     |
| Motor 120 control (rm_motor_120_control_sensorless) | General > PI control KP                                                 | 0.01                      | 0.02                                    |
| Motor 120 control (rm_motor_120_control_sensorless) | General > PI control KI                                                 | 0.001                     | 0.001                                   |
| Motor 120 control (rm_motor_120_control_sensorless) | Motor Parameter > Pole pairs                                            | 4                         | 4                                       |
| Motor 120 control (rm_motor_120_control_sensorless) | Motor Parameter > Resistance (ohm)                                      | 1.25F                     | 1.25F                                   |
| Motor 120 control (rm_motor_120_control_sensorless) | Motor Parameter > Inductance of d-axis (H)                              | 0.0013F                   | 0.0013F                                 |
| Motor 120 control (rm_motor_120_control_sensorless) | Motor Parameter > Inductance of q-axis (H)                              | 0.0013F                   | 0.0013F                                 |
| Motor 120 control (rm_motor_120_control_sensorless) | Motor Parameter > Permanent magnetic flux (Wb)                          | 0.01119F                  | 0.01119F                                |
| Motor 120 control (rm_motor_120_control_sensorless) | Motor Parameter > Rotor inertia (kgm^2)                                 | 0.000003666F              | 0.000003666F                            |
| Cyclic timer (r_ostm)                  | General > Period                                                                     | 1000                      | 1000                                    |
| Cyclic timer (r_ostm)                  | General > Period Unit                                                                | Microseconds              | Microseconds                            |
| Cyclic timer (r_ostm)                  | Interrupts > OSTM Interrupt Priority                                                 | Priority 12               | Priority 12                             |
| Speed timer (r_ostm)                   | General > Period                                                                     | 1000                      | 0xFFFFFFFF                              |
| Speed timer (r_ostm)                   | General > Period Unit                                                                | Microseconds              | Raw counts                              |
| Speed timer (r_ostm)                   | Interrupts > OSTM Interrupt Priority                                                 | Priority 12               | Disabled                                |
| Motor Driver (rm_motor_120_driver)     | General > PWM Carrier Period (Microseconds)                                          | 50                        | 50                                      |
| Motor Driver (rm_motor_120_driver)     | General > Dead Time (Raw Counts)                                                     | 240                       | 240                                     |
| Motor Driver (rm_motor_120_driver)     | General > A/D conversion channel for U phase current                                 | 0                         | 0                                       |
| Motor Driver (rm_motor_120_driver)     | General > A/D conversion channel for W phase current                                 | 1                         | 1                                       |
| Motor Driver (rm_motor_120_driver)     | General > A/D conversion channel for main line voltage                               | 2                         | 2                                       |
| Motor Driver (rm_motor_120_driver)     | General > A/D conversion channel for U phase voltage                                 | 3                         | 3                                       |
| Motor Driver (rm_motor_120_driver)     | General > A/D conversion channel for V phase voltage                                 | 4                         | 4                                       |
| Motor Driver (rm_motor_120_driver)     | General > A/D conversion channel for W phase voltage                                 | 5                         | 5                                       |
| Motor Driver (rm_motor_120_driver)     | General > Using ADC Scan Group                                                       | ADC_GROUP_MASK_0          | ADC_GROUP_MASK_0                        |
| Motor Driver (rm_motor_120_driver)     | General > Conversion level of A/D conversion for voltage                             | 1.0F                      | 1.0F                                    |
| ADC Driver (r_adck)                    | General > Sampling Period Select                                                     | 18 States                 | 18 States                               |
| ADC Driver (r_adck)                    | Virtual Channel > Virtual Channel 0 > General Control                                | Physical Channel ANN00    | Physical Channel ANN02                  |
| ADC Driver (r_adck)                    | Virtual Channel > Virtual Channel 1 > General Control                                | Physical Channel ANN00    | Physical Channel ANN13                  |
| ADC Driver (r_adck)                    | Virtual Channel > Virtual Channel 2 > General Control                                | Physical Channel ANN00    | Physical Channel ANN12                  |
| ADC Driver (r_adck)                    | Virtual Channel > Virtual Channel 3 > General Control                                | Physical Channel ANN00    | Physical Channel ANN32                  |
| ADC Driver (r_adck)                    | Virtual Channel > Virtual Channel 4 > General Control                                | Physical Channel ANN00    | Physical Channel ANN22                  |
| ADC Driver (r_adck)                    | Virtual Channel > Virtual Channel 5 > General Control                                | Physical Channel ANN00    | Physical Channel ANN23                  |
| ADC Driver (r_adck)                    | Scan Group 0 > Enable Scan Group 0                                                   | Enable                    | Enable                                  |
| ADC Driver (r_adck)                    | Scan Group 0 > End Virtual Channel Pointer                                           | 0                         | 5                                       |
| ADC Driver (r_adck)                    | Scan Group 0 > Scan Group End Interrupt                                              | Disable                   | Enable                                  |
| ADC Driver (r_adck)                    | Scan Group 0 > Trigger method                                                        | Software                  | Hardware                                |
| ADC Driver (r_adck)                    | Scan Group 0 > ADCK0 Hardware Trigger Source                                         | Disable                   | PIC2                                    |
| ADC Driver (r_adck)                    | Interrupts And Callback > Scan Group 0 Scan End Interrupt Priority                   | Disabled                  | Priority 8                              |
| GTM Driver (r_gtm_spe)                 | Common setting > SPE Input Pattern > Pattern Index 0                                 | 000                       | 101                                     |
| GTM Driver (r_gtm_spe)                 | Common setting > SPE Input Pattern > Pattern Index 1                                 | 000                       | 100                                     |
| GTM Driver (r_gtm_spe)                 | Common setting > SPE Input Pattern > Pattern Index 2                                 | 000                       | 110                                     |
| GTM Driver (r_gtm_spe)                 | Common setting > SPE Input Pattern > Pattern Index 3                                 | 000                       | 010                                     |
| GTM Driver (r_gtm_spe)                 | Common setting > SPE Input Pattern > Pattern Index 4                                 | 000                       | 011                                     |
| GTM Driver (r_gtm_spe)                 | Common setting > SPE Input Pattern > Pattern Index 5                                 | 000                       | 001                                     |
| GTM Driver (r_gtm_spe)                 | Common setting > SPE Input Pattern > Pattern Index 6                                 | 000                       | 000                                     |
| GTM Driver (r_gtm_spe)                 | Common setting > SPE Input Pattern > Pattern Index 7                                 | 000                       | 000                                     |
| GTM Driver (r_gtm_spe)                 | Common setting > SPE Output Pattern 0 Value for TOM Channel > Channel 0              | 0                         | TOM CH0 SOUR                            |
| GTM Driver (r_gtm_spe)                 | Common setting > SPE Output Pattern 0 Value for TOM Channel > Channel 3              | 0                         | 1                                       |
| GTM Driver (r_gtm_spe)                 | Common setting > SPE Output Pattern 1 Value for TOM Channel > Channel 5              | 0                         | TOM CH0 SOUR                            |
| GTM Driver (r_gtm_spe)                 | Common setting > SPE Output Pattern 1 Value for TOM Channel > Channel 0              | 0                         | 1                                       |
| GTM Driver (r_gtm_spe)                 | Common setting > SPE Output Pattern 2 Value for TOM Channel > Channel 2              | 0                         | TOM CH0 SOUR                            |
| GTM Driver (r_gtm_spe)                 | Common setting > SPE Output Pattern 2 Value for TOM Channel > Channel 5              | 0                         | 1                                       |
| GTM Driver (r_gtm_spe)                 | Common setting > SPE Output Pattern 3 Value for TOM Channel > Channel 1              | 0                         | TOM CH0 SOUR                            |
| GTM Driver (r_gtm_spe)                 | Common setting > SPE Output Pattern 3 Value for TOM Channel > Channel 2              | 0                         | 1                                       |
| GTM Driver (r_gtm_spe)                 | Common setting > SPE Output Pattern 4 Value for TOM Channel > Channel 4              | 0                         | TOM CH0 SOUR                            |
| GTM Driver (r_gtm_spe)                 | Common setting > SPE Output Pattern 4 Value for TOM Channel > Channel 1              | 0                         | 1                                       |
| GTM Driver (r_gtm_spe)                 | Common setting > SPE Output Pattern 5 Value for TOM Channel > Channel 3              | 0                         | TOM CH0 SOUR                            |
| GTM Driver (r_gtm_spe)                 | Common setting > SPE Output Pattern 5 Value for TOM Channel > Channel 4              | 0                         | 1                                       |
| GTM Driver (r_gtm_spe)                 | Common setting > Fast Shutoff Control                                                | Disabled                  | Enabled                                 |
| GTM Driver (r_gtm)                     | Common > Submodules in used > TIM                                                    | Disabled                  | Enabled                                 |
| GTM Driver (r_gtm)                     | Common > Submodules in used > TOM, TDTM                                              | Disabled                  | Enabled                                 |
| GTM Driver (r_gtm)                     | Common > Submodules in used > SPE                                                    | Disabled                  | Enabled                                 |
| GTM Driver (r_gtm)                     | Common > Submodules in used > ATOM, ADTM                                             | Disabled                  | Enabled                                 |
| GTM Driver (r_gtm)                     | Interrupts > Submodule Interrupt Selection > Cluster 0 > Interrupt Selection 00 > Interrupt Factor | None        | TOM0 Shared interrupt 0                 |
| GTM Driver (r_gtm)                     | Interrupts > Submodule Interrupt Selection > Cluster 0 > Interrupt Selection 00 > Priority | Disabled            | Priority 10                             |
| GTM Driver (r_gtm_tom)                 | Interrupts > Enable CCU0 interrupt signal                                            | Disabled                  | Enabled                                 |
| UART Driver (r_rlin3_uart)             | General > Unit                                                                       | 0                         | 5                                       |
| UART Driver (r_rlin3_uart)             | Interrupts > Callback                                                                | NULL                      | user_uart_callback                      |

## API Usage ##

The table below lists the Sensorless Motor 120 Control API used at the application layer by this example project.

| API Name                       | Usage                                                     |
| ------------------------------ | --------------------------------------------------------- |
| RM_MOTOR_120_DEGREE_Open       | This API is used to initialize the motor.                 |
| RM_MOTOR_120_DEGREE_Close      | This API is used to close the motor.                      |
| RM_MOTOR_120_DEGREE_Reset      | This API is used to reset the motor.                      |
| RM_MOTOR_120_DEGREE_Run        | This API is used to run the motor (start motor rotation). |
| RM_MOTOR_120_DEGREE_Stop       | This API is used to stop the motor (stop motor rotation). |
| RM_MOTOR_120_DEGREE_ErrorSet   | This API is used to set error information for the motor.  |
| RM_MOTOR_120_DEGREE_SpeedSet   | This API is used to set speed reference (rpm).            |
| RM_MOTOR_120_DEGREE_StatusGet  | This API is used to get the current control status.       |
| RM_MOTOR_120_DEGREE_SpeedGet   | This API is used to get the rotational speed.             |
| RM_MOTOR_120_DEGREE_ErrorCheck | This API is used to check for the occurrence of error.    |
| RM_MOTOR_120_DEGREE_AngleGet   | This API is used to get current rotor angle.              |

## Verifying Operation ##

### Hardware Connections ###

Require a RH850 MCU and an inverter board, a BLDC motor, supply power, connecting wires to run the project.

Wire Connections between RH850 U2B6 and Inverter Board:

| RH850 U2B6       |              |                 |               |            | Inverter Board  |                               |
| -----------------| ------------ | --------------- | ------------- | :--------: | --------------- | ----------------------------- |
| **Module**       | **Pin Name** | **Device Port** | **Piggy Pin** | **In/Out** | **Device Port** | **Function**                  |
| GTM              | TOM0_0       | P14_0           | CN14_61       | Out        | CN3_29          | PWM U-phase Upper             |
| GTM              | TOM0_1       | P14_1           | CN14_62       | Out        | CN3_27          | PWM U-phase Lower             |
| GTM              | TOM0_2       | P14_2           | CN14_65       | Out        | CN3_33          | PWM V-phase Upper             |
| GTM              | TOM0_3       | P14_3           | CN14_64       | Out        | CN3_31          | PWM V-phase Lower             |
| GTM              | TOM0_4       | P14_4           | CN14_77       | Out        | CN4_03          | PWM W-phase Upper             |
| GTM              | TOM0_5       | P14_5           | CN14_76       | Out        | CN4_01          | PWM W-phase Lower             |
| ADC              | AN002        | AN002           | CN5_40        | In         | CN3_5           | U-phase current detection     |
| ADC              | AN013        | AN013           | CN5_36        | In         | CN3_9           | W-phase current detection     |
| ADC              | AN012        | AN012           | CN5_39        | In         | CN3_3           | DC bus voltage detection      |
| ADC              | AN032        | AN032           | CN5_35        | In         | CN3_11          | U-phase bus voltage detection |
| ADC              | AN022        | AN022           | CN5_33        | In         | CN3_12          | V-phase bus voltage detection |
| ADC              | AN023        | AN023           | CN5_31        | In         | CN3_13          | W-phase bus voltage detection |
| GTM              | TIM1_6       | P11_8           | CN15_75       | In         | CN4_02          | GND_D                         |
| Power            | VSS          | GND             | Any           | -          | CN3_25          | GND_D                         |
| Power            | VSS          | GND             | Any           | -          | CN3_02          | GND_A                         |
| Power            | VSS          | GND             | Any           | -          | CN4_31          | GND_A                         |
| Power            | VCC (3.3V)   | VCC             | Any           | -          | CN3 19          | AVCC                          |
| Power            | VCC (3.3V)   | VCC             | Any           | -          | CN3_23          | VCC                           |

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

Parameter tuning, such as improving the PWM output quality, speed controller PI, is highly application-dependent and may not be robust. Variations in load conditions, motor characteristics (e.g., cogging torque), or manufacturing tolerances may cause the startup issue to reappear or disappear unpredictably.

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

### 1. Speed Control Tuning

Tune the speed control only after hardware setup have been verified.

#### Main tuning parameters:

In rm_motor_120_control_sensorless stack:
- `General | Conduction type`: Choose type of PWM that complementary or non-complementary.
- `General | Maximum voltage (V)`: Limit maximum voltage of per phase.
- `General | Minimum voltage (V)`: Limit minimum voltage of per phase.
- `General | Speed PI decimation`: Skipping Speed PI processing rate.
- `General | Boot reference voltage (V)`: Fix reference voltage of per phase while motor is starting up.
- `General | PI control KP`: Proportional gain (Kp) of the speed PI controller.
- `General | PI control KI`: Integral gain (Ki) of the speed PI controller.

| Symptom | Parameter to Check | Tuning Direction |
|---|---|---|
| Motor startup torque is too low | `Boot reference voltage (V)` | Increase to gain more torque to move from standstill state |
| Speed overshoots or oscillates | `Speed PI decimation`, `PI control KP`, `PI control KI` | Decrease `Speed PI decimation` to increase speed control natural frequency and adjust Kp, Ki for better speed response |
| Phase current voltage is too noise | `Conduction type` | Choose complementary PWM for better signal sensing |
| Motor stop when speed goes too low | `Minimum voltage (V)` | Increase too keep motor rotating at mimimum speed |

### 2. Final Verification

After tuning, verify:

- Repeated startup
- CW and CCW operation
- Speed response
- Phase error between transitions
- Acceleration/deceleration
- Required speed and load range
