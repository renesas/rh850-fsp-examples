# Introduction

This example code describes the sample program for module ATU Timer B HAL Driver.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources

To build and run the module ATU Timer B example project, the following resources are needed.

### Hardware

* Renesas RH850 U2B10 MCUs (R7F70254xAFABG-C)
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
* E2 debugger
* Connection wires
* Logic analyzer (optional, for observing the generated input and CK5-reated timing)

### Software

* FSP version v1.1.0 or later.
* e2studio 2026-10.1 or later.
* U2x FSP Plugin: none
* Compiler CCRH v2.08.00

# Project Notes

## Sample Application Block Diagram
None

## FSP Modules Used

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name | Usage | Searchable Keyword |
| -------------- | --------------------------------------------------------------- | ------------------ |
| r_atu | ATU common control and clock bus 5 configuration | Timers |
| r_atu_timera | Route the TIA00 rising edge to Timer B external event 1_0 | Timers |
| r_atu_timerb | Multiplied-and-corrected clock generation | Timers |
| r_atu_timerd | Count CK5 and generate compare A/B events | Timers |
| r_ostm | 1 ms interval time base for the 0.4 s GPIO input pulse | Timers |
| r_ioport | GPIO output and TIA00 peripheral input configuration | System |

## Module Configuration Notes

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2B10 MCUs hardware user manual and the actual situation when running the sample application.

### ATU Common Configuration (r_atu)

#### General Configuration

| Module | Parameter | Default Value | Used Value |
| ---------- | ----------------------------------- | ------------------- | ----------------------------------- |
| ATU Common | General > Prescaler enable | Disabled | Enabled |
| ATU Common | General > Timer D enable | Disabled | Enabled |
| ATU Common | General > Clock bus 5 source select | TCLKB | Angle clock output by Timer B |
| ATU Common | General > Clock bus 0 divisor | 0 | 9 |

### ATU Timer A Configuration (r_atu_timera)

#### Event Routing Configuration

| Module | Parameter | Default Value | Used Value |
| ----------- | -------------------------------------------------- | ------------------- | ------------------------ |
| ATU Timer A | General > Subblock | Device dependent | 0 |
| ATU Timer A | General > Channel | 0 | 0 |
| ATU Timer A | Input > Trigger edge | Unused | Detection of rising edge |
| ATU Timer A | Input > Event Output 1_0 Channel Mask | None | TIA00 |

### ATU Timer B Configuration (r_atu_timerb)

#### General Configuration

| Module | Parameter | Default Value | Used Value |
| ----------- | --------------------------------------------- | ------------------- | ------------------ |
| ATU Timer B | General > Operation clock | Clock Bus Line 0 | Clock Bus Line 0 |
| ATU Timer B | General > External Event Input Enable | Enabled | Enabled |
| ATU Timer B | General > Main Edge-Interval Block / AGCK Source | Block 0 | Block 0 |

#### Edge-Interval Measuring Configuration

| Module | Parameter | Default Value | Used Value |
| ----------- | ---------------------------------------------------------- | ------------- | --------------------- |
| ATU Timer B | Block 0 > Event Counter Clear Enable | Disabled | Enabled |
| ATU Timer B | Block 0 > Event Counter Clear Source | Event Counter Compare | Event Counter Compare |
| ATU Timer B | Block 0 > Event Counter Clear Compare | 0xff | 0x19 |

#### Frequency-Multiplied Clock Generator Configuration

| Module | Parameter | Default Value | Used Value |
| ----------- | --------------------------------------------------------- | ---------------- | ---------------- |
| ATU Timer B | Interval Source | Selected Capture | Selected Capture |
| ATU Timer B | Update TCNTB2/RLDB on AGCK Capture | Enabled | Enabled |
| ATU Timer B | PIMR1 Multiplication Ratio | 1 | 0x0004 |
| ATU Timer B | PIMR2 Switching Enable | Disabled | Disabled |

#### Frequency-Multiplied Clock Signal Corrector Configuration

| Module | Parameter | Default Value | Used Value |
| ----------- | -------------------------------------------------- | -------------------------- | -------------------------- |
| ATU Timer B | Corrected Clock Generation Enable | Enabled | Enabled |
| ATU Timer B | Correction Clear Value | 0 | 100 |
| ATU Timer B | TCNTB4 Stop / TCNTB5 Clear Mode | Clear TCNTB5 to 0x00001000 | Clear TCNTB5 to 0x00001000 |
| ATU Timer B | TCNTB3 Clear Enable | Disabled | Enabled |
| ATU Timer B | TCNTB3 Clear Source | Event Counter Compare | Event Counter Compare |
| ATU Timer B | TCNTB3 Clear Compare Value | 0xfffff | 0xfffff |

### ATU Timer D Configuration (r_atu_timerd)

#### CK5 Compare Configuration

| Module | Parameter | Default Value | Used Value |
| ----------- | -------------------------------- | ---------------- | ---------------- |
| ATU Timer D | General > Subblock | Device dependent | 2 |
| ATU Timer D | General > Channel | 0 | 0 |
| ATU Timer D | General > Operation Mode | One-Shot Pulse | One-Shot Pulse |
| ATU Timer D | General > Down Counter Clock | CK0 | CK5 |
| ATU Timer D | General > Counter 1 | CK0 | CK5 |
| ATU Timer D | General > Counter 2 | CK0 | CK5 |
| ATU Timer D | Compare Match > Output Compare 1D | 0xffffffff | 99 |
| ATU Timer D | Compare Match > Output Compare 2D | 0xffffffff | 199 |
| ATU Timer D | Interrupts > Compare A | Disabled | Enabled |
| ATU Timer D | Interrupts > Compare B | Disabled | Enabled |
| ATU Timer D | Interrupts > Priority | 15 | 15 |
| ATU Timer D | Interrupts > Callback | NULL | atu_timerd_oneshot_callback |

### OSTM Configuration (r_ostm)

#### General Configuration

| Module | Parameter | Default Value | Used Value |
| ---------- | ----------------------------------- | --------------------- | --------------------- |
| OSTM | General > Channel | 0 | 0 |
| OSTM | General > Mode | Periodic | Periodic |
| OSTM | General > Period | 1000 | 1000 |
| OSTM | General > Period Unit | Microseconds | Microseconds |
| OSTM | Interrupts > Callback | NULL | ostm_callback_1 |


## API Usage

The table below lists the ATU Timer B example APIs used at the application layer by this example project.

| API Name | Usage Description |
| --------------------------- | ------------------------------------------------------------------------- |
| R_ATU_Open | Initialize the ATU common module and clock bus configuration. |
| R_ATU_TIMERA_Open | Initialize Timer A event routing for the TIA00 input. |
| R_ATU_TIMERA_Start | Start Timer A input event routing. |
| R_ATU_TIMERA_Stop | Stop Timer A event routing. |
| R_ATU_TIMERA_Close | Close Timer A. |
| R_ATU_TIMERB_Open | Initialize Timer B multiplied-and-corrected clock generation. |
| R_ATU_TIMERB_Start | Start Timer B counting and clock generation. |
| R_ATU_TIMERB_StatusGet | Confirm that Timer B is in TIMER_STATE_COUNTING state. |
| R_ATU_TIMERB_Stop | Stop Timer B without clearing the counter values. |
| R_ATU_TIMERB_Reset | Reset Timer B counters after Timer B is stopped. |
| R_ATU_TIMERB_Close | Close Timer B. |
| R_ATU_TIMERD_Open | Initialize Timer D to count CK5. |
| R_ATU_TIMERD_Enable | Enable Timer D output and load output compare registers. |
| R_ATU_TIMERD_Reset | Reset Timer D counters. |
| R_ATU_TIMERD_PeriodSet | Set the Timer D down-counter period to 1000. |
| R_ATU_TIMERD_Start | Start Timer D CK5 counting. |
| R_ATU_TIMERD_Stop | Stop Timer D. |
| R_ATU_TIMERD_Disable | Disable the Timer D output/compare function. |
| R_ATU_TIMERD_Close | Close Timer D. |
| R_ATU_Close | Close the ATU common module. |
| R_OSTM_Open | Initialize the 1 ms interval timer used by the delay function. |
| R_OSTM_Start | Start the OSTM delay time base. |
| R_OSTM_Stop | Stop the OSTM delay time base. |
| R_OSTM_Close | Close OSTM. |

#### IOPORT APIs

| API Name | Usage |
| ---------------- | ------------------------------------------------------------ |
| R_IOPORT_Open | Initialize GPIO and TIA00 pin configuration. |
| R_IOPORT_PinWrite | Drive P10_6 HIGH for 5 ms and LOW for 395 ms. |
| R_IOPORT_Close | Deinitialize configured GPIO pins. |

### Hardware Connections

Connect the GPIO pulse source to the Timer A input and connect both signals to the logic analyzer before running the example.

| Signal / Purpose | Board Pin | Connection / Logic Analyzer |
| -------------------------------- | ------------------- | ----------------------------------------- |
| GPIO input-pulse source | P10_6 - CN15_B36 | Connect to TIA00 (P00_0 - CN13_D30) |
| Timer A input signal (TIA00) | P00_0 - CN13_D30 | Logic analyzer channel 0 |
| Timer D output signal (TOD20A) | P02_0 - CN15_B29 | Logic analyzer channel 1 |


#### Description

P10_6 generates a pulse with a 400 ms period: 5 ms HIGH and 395 ms LOW.
Each rising edge is received by TIA00 on P00_0 and routed by Timer A event output 1_0 to Timer B external event 1_0.
Timer B measures the input interval and generates the multiplied-and-corrected AGCKM clock with PIMR1 = 4.
ATU common routes the Timer B angle clock output to clock bus 5, and Timer D counts CK5.

### Operation

After `R_ATU_TIMERB_Start()` is called, Timer B captures the interval between TIA00 rising edges and generates CK5.

* TIA00 input period: 0.4 s.
* PIMR1 multiplication ratio: 4.
* Approximate CK5 pulses per input period: 4.
* Timer D compare A: output compare 1D = 99, reached after about 100 CK5 clocks.
* Timer D compare B: output compare 2D = 199, reached after about 200 CK5 clocks.
* Expected compare A timing: 25 input cycles x 0.4 s = about 10 s.
* Expected compare B timing: 50 input cycles x 0.4 s = about 20 s.
* The example generates 55 input cycles and expects two Timer D compare callbacks.

The Timing Diagram of Multiplied Clock Generation in ATU Timer B
![atu_timerb_ep](images/atu_timerb_example_timing_diagram.png "The Timing Diagram of Multiplied Clock Generation in ATU Timer B")

### Step 01: Start Debug Session

* Build the project and start a debug session in e2studio.
* Execution begins at the application entry function.

### Step 02: Initialize IOPORT and OSTM

* Open IOPORT and drive P10_6 LOW before starting the timers.
* Open OSTM as a 1 ms interval timer for the GPIO pulse delay.

### Step 03: Initialize ATU Modules

* Open the ATU common module.
* Open Timer A for TIA00 rising-edge event routing.
* Open Timer B for multiplied-and-corrected clock generation.
* Open Timer D for CK5 compare timing.

### Step 04: Prepare Timer D

* Enable Timer D so that its output compare registers are loaded.
* Reset Timer D counters.
* Set the down-counter period to 1000.

### Step 05: Start the Timer Chain

* Start Timer A event routing.
* Start Timer D CK5 counting.
* Start Timer B multiplied-and-corrected clock generation.

### Step 06: Wait Before the First Input Edge

* Wait one full 400 ms input period before generating the first TIA00 rising edge.
* This prevents the first ICRB0 interval from being very short and CK5 from appearing earlier than expected.

### Step 07: Confirm Timer B State

* Call `R_ATU_TIMERB_StatusGet()`.
* Confirm that the returned state is `TIMER_STATE_COUNTING`.

### Step 08: Generate and Observe Input Cycles

* Generate 55 GPIO pulses on P10_6.
* Observe compare A after about 25 input cycles (10 s).
* Observe compare B after about 50 input cycles (20 s).
* Confirm that `test_isr_flag0` reaches 2.

### Step 09: Debug Observation Points

* TCNT1D2 and TCNT2D2 should count CK5 generated by Timer B.
* ONCAP1D20 and ONCAP2D20 should show compare A timing.
* OFCAP1D20 and OFCAP2D20 should show compare B timing after enough pulses.

### Step 10: Stop, Reset, and Deinitialize

* Stop Timer D, Timer B, and Timer A.
* Reset Timer B counters after Timer B is stopped.
* Disable and reset Timer D.
* Close Timer D, Timer B, Timer A, ATU common, OSTM, and IOPORT.
