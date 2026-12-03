# Introduction #

This example code describes the sample program for Fast Comparator module  based on Renesas RH850 U2Bx microcontroller.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the FCMP example project, the following resources are needed.

### Hardware ###

- Renesas RH850 U2B10 MCU (e.g., R7F70254xAFABB-C)
- Piggyback Board: Y-RH850-U2B-292PIN-PB-T1-V1
- E2 Debugger

### Software ###

- FSP version v1.1.0 or later.
- e2studio 2026-10.1 or later.
- Compiler CCRH v2.08.00
- Example project: `r_fcmp_ep`.

#### Related Collateral References ####

None.

# Project Notes #

## Sample Application Block Diagram ##

None.

## FSP Modules Used ##

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name               | Usage                                                                                                                                                                                                                                                                                                                          | Searchable Keyword |
| ------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ | ------------------ |
| r_fcmp                    | The FCMP module compares the input signal against configurable upper and lower threshold values. When the comparator output changes state from Low to High or from High to Low, the comparison threshold is automatically switched between the upper and lower thresholds.  |

## API Usage ##

The table below lists the ENCA API used at the application layer by this example project.

| API Name                       | Usage                                                 		|
| ------------------------------ | ------------------------------------------------------------ |
| R_FCMP_Open                    | Initialize FCMPn module.                						|
| R_FCMP_CallbackSet             | Set callback function triggered whenever an event occurs.    |
| R_FCMP_Start                   | Enable FCMPn operation. 										|
| R_FCMP_StatusGet				 | Get the current status of FCMPn module.  					|
| R_FCMP_ClearFlagInterrupt		 | Clear flag interrupt.        						        |
| R_FCMP_Stop					 | Stop comparison.    										    |
| R_FCMP_Close					 | De-initialize FCMPn module.             						|

## Verifying operation ##

### Hardware Connections ###

Require a RH850 U2Bx MCU, E2 debugger and connecting wires to run the project.

Wire connection as table below:

| RH850 U2Bx       |              |                 |               |            |                         |
| -----------------| ------------ | --------------- | ------------- | :--------: | :---------------------: |
| **Module**       | **Pin Name** | **Device Port** | **Piggy Pin** | **In/Out** | **Connects to**         |
| FCMP             | FCMPAN00     | AN250           | CN13_C15      | In         |  Signal Genertor Device |
| FCMP             | FCMPU0_T1    | P10_3           | CN13_D35      | Out        |                         |
| FCMP             | FCMPU0_T2    | P10_4           | CN13_C36      | Out        |                         |
| FCMP             | FCMPU0_T3    | P22_1           | CN13_C35      | Out        |                         |


### Running the Example

1. Flash the project to the RH850 MCUs board.

   ![Flash the project](images/r_fcmp_run_app.png "Flash the project")

2. CheckPoint1: R_FCMP_Open return FSP_SUCESS

    ![fcmp_u2bx_ep_checkpoint](images/CheckPoint_1.png "FCMP Example Project Check Point 1.")

3. CheckPoint2: p_callback = fcmp_callback

    ![fcmp_u2bx_ep_checkpoint](images/CheckPoint_2.png "FCMP Example Project Check Point 2.")

4. Checkpoint3: Channel status is active

    ![fcmp_u2bx_ep_checkpoint](images/CheckPoint_3.png "FCMP Example Project Check Point 3.")

5. Checkpoint4: Channel status is idle after call R_FCMP_Stop

    ![fcmp_u2bx_ep_checkpoint](images/CheckPoint_4.png "FCMP Example Project Check Point 4.")

6. Checkpoint5 : Verify waveform

   ![fcmp_u2bx_ep_checkpoint](images/CheckPoint_5.png "FCMP Example Project Check Point 5.")
