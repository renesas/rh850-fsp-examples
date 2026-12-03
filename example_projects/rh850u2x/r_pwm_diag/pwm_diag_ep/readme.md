# Introduction #

This is a basic example of generating a PWM waveform using the PWM Diagnostic (PWM-Diag) module.
It demonstrates open/start/stop/close operations, duty cycle setting, offset setting, force output,
A/D trigger, and interrupt callback on an RH850 U2Cx MCU.

**Note**: The targeted software for this application is only to be used for reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the pwm_diag example project, the following resources are needed.

### Hardware ###

* Renesas RH850/U2C8 MCU (R7F702600AFABB-C)
* Piggyback Board: Y-RH850-U2C-292PIN-PB-T1-V2
* Logic analyzer
* USB cable
* E2 Debugger
* Connection wires

### Software ###

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH V2.08.00**.
* Example project: `pwm_diag_ep`

## Module Configuration Notes ##

This section describes FSP Configurator properties which are important or different than those selected by default.

| Parameter | Default Value | Used Value |
| --- | --- | --- |
| g_timer0 > PWM > Default Offset | 0 | 0x801 |
| g_timer0 > PWM > Default Duty Cycle Percent | 0 | 50 |
| g_timer0 > Interrupt Setting > PWGC Interrupt Factor 0 Priority | Disabled | Priority 1 |
| g_timer0 > Interrupt Setting > PWGC Interrupt Factor 1 Priority | Disabled | Priority 1 |
| g_timer0 > Interrupt Setting > PWGC Interrupt Factor 2 Priority | Disabled | Priority 1 |
| g_timer0 > Interrupt Setting > PWGC Interrupt Factor 3 Priority | Disabled | Priority 1 |
| g_timer1 > General > Channel | Channel 0 | Channel 35 |
| g_timer1 > A/D Trigger > PWSD Queue Full Interrupt Enable | Disabled | Enabled |
| g_timer1 > Interrupt Setting > PWSD Queue Full Interrupt Priority | Disabled | Priority 1 |
| g_timer1 > Interrupt Setting > PWGC Interrupt Factor 0 Priority | Disabled | Priority 1 |
| g_timer1 > Interrupt Setting > PWGC Interrupt Factor 1 Priority | Disabled | Priority 1 |
| g_timer1 > Interrupt Setting > PWGC Interrupt Factor 2 Priority | Disabled | Priority 1 |
| g_timer1 > Interrupt Setting > PWGC Interrupt Factor 3 Priority | Disabled | Priority 1 |

# FSP Modules Used

| Module Name | Usage                                | Searchable Keyword |
|-------------|--------------------------------------|--------------------|
| r_pwm_diag  | PWM Diagnostic timer module          | Timers             |
| r_ioport    | Pin configuration and initialization | System             |

## API Usage

The following PWM DIAG APIs are used in this example:

| API Name                        | Usage                                                                              |
| ------------------------------- | ---------------------------------------------------------------------------------- |
| R_PWM_DIAG_Open                 | Opens and configures the PWM-Diag channel for operation.                           |
| R_PWM_DIAG_Start                | Starts the PWM-Diag channel.                                                       |
| R_PWM_DIAG_Stop                 | Requests to stop the PWM-Diag channel.                                             |
| R_PWM_DIAG_DutyCycleSet         | Sets the duty cycle for the PWM-Diag channel.                                      |
| R_PWM_DIAG_InfoGet              | Retrieves period count, clock frequency, count direction of the PWM-Diag channel.  |
| R_PWM_DIAG_StatusGet            | Gets current timer state, counter value, simultaneous rewrite hold flag status.    |
| R_PWM_DIAG_CallbackSet          | Updates the user callback function and context for the PWM-Diag channel.           |
| R_PWM_DIAG_Close                | Closes the PWM-Diag channel and releases all associated resources.                 |
| R_PWM_DIAG_OutputIdleSet        | Sets the PWM-Diag channel output to idle state based on configured polarity.       |
| R_PWM_DIAG_OffsetSet            | Sets the PWM rising edge offset and recalculates CRDR/CTDR accordingly.            |
| R_PWM_DIAG_ForceOutputSet       | Forcibly fixes the PWM output level (high or low) immediately via the FOT trigger. |
| R_PWM_DIAG_TriggerDelaySet      | Sets the A/D trigger delay for the PWM-Diag channel.                               |
| R_PWM_DIAG_ADTriggerEnable      | Enables A/D trigger generation for the PWM-Diag channel.                           |
| R_PWM_DIAG_ADTriggerDisable     | Disables A/D trigger generation for the PWM-Diag channel.                          |
| R_PWM_DIAG_ADConvResultRead     | Reads the A/D conversion result from the PWSD data register for the channel.       |
---

## Verifying operation ##

Step 1: Build the project and flash to the target board.

Step 2: Run `r_pwm_diag_basic_example()` which demonstrates:
- `R_PWM_DIAG_Open`
- `R_PWM_DIAG_Close`
- `R_PWM_DIAG_Start`
- `R_PWM_DIAG_Stop`
- `R_PWM_DIAG_CallbackSet`
- `R_PWM_DIAG_DutyCycleSet`
- `R_PWM_DIAG_OffsetSet`
- `R_PWM_DIAG_ForceOutputSet`
- `R_PWM_DIAG_InfoGet`
- `R_PWM_DIAG_StatusGet`
- `R_PWM_DIAG_OutputIdleSet`

Step 3: Run `r_pwm_diag_adc_trigger_example()` which demonstrates:
- `R_PWM_DIAG_TriggerDelaySet`
- `R_PWM_DIAG_ADTriggerEnable`
- `R_PWM_DIAG_ADTriggerDisable`
- `R_PWM_DIAG_ADConvResultRead`

Step 4: Verify PWM output on pin P06_0 (PWGC0O) using a logic analyzer or oscilloscope.

- The output pulse with 50% Duty Cycle:

![PWM DIAG 50% Duty Cycle](images/output_50pct_duty_cycle.png "PWM DIAG Output 50% Duty Cycle")
