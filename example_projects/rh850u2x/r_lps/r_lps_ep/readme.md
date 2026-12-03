# Introduction #

This example code describes the sample program for the Low-Power Sampler (LPS) module based on the Renesas RH850 U2Bx microcontroller.

**Note**: The targeted software for this application is provided for reference purposes only. Renesas Electronics Corporation does not guarantee operation in all environments. Evaluate the software thoroughly in a suitable target environment before use.

## Required Resources ##

To build and run the LPS example project, the following resources are required.

### Hardware ###

- Renesas RH850 U2A16 MCU (for example, `R7F702300AEBBC-C`)
- Piggyback Board: `Y-RH850-U2B-292PIN-PB-T1-V1`
- E2 Debugger
- Connecting wires and jumpers

### Software ###

- FSP version v1.1.0 or later
- e2studio 2026-10.1 or later
- Compiler CCRH v2.08.00
- Example project: `r_lps_ep`

#### Related Collateral References ####

None.

## FSP Modules Used ##

| Module Name | Usage | Searchable Keyword |
| --- | --- | --- |
| `r_lps` | Provides the driver interface for the Low-Power Sampler (LPS). The LPS can monitor digital and analog input ports without CPU intervention. | LPS, Low-Power Sampler, `r_lps` |

## API Usage ##

The table below lists the LPS APIs used at the application layer by this example project.

| API Name | Usage |
| --- | --- |
| `R_LPS_Open` | Initializes the LPS module. |
| `R_LPS_CallbackSet` | Registers or updates the user callback function and optionally provides memory for callback arguments. |
| `R_LPS_Start` | Starts LPS operation in Digital Input mode or Analog Input mode. |
| `R_LPS_Stop` | Stops LPS operation in Digital Input mode or Analog Input mode. |
| `R_LPS_StatusGet` | Gets the current LPS operation status. |
| `R_LPS_Close` | Stops and de-initializes LPS operation. |

# Project Notes #

## Sample Application Block Diagram ##

```text
External Digital / Analog Input
              |
              v
     +-------------------+
     |    LPS Module     |
     | Low-Power Sampler |
     +-------------------+
              |
              v
     Status / Callback Notification
              |
              v
       Application Processing
```

The LPS monitors external digital or analog input signals while minimizing CPU involvement.

## Verifying Operation ##

### Hardware Connections ###

An RH850 U2Ax MCU, an E2 Debugger, and connecting wires are required to run this project.

Configure jumpers according to the selected operation mode:

- **Direct mode**: Connect jumper `DPIN23` to `DPIN0`. `DPIN0` must be connected to `PULLUP` (5 V).
- **Multiplexer mode**: Connect jumper `DPIN7` to `DPIN0`, and connect `DPSEL2` to `DPSEL0`. The input must be connected to `PULLUP` (5 V).
- **MIX mode**: Connect jumper `DPIN23` to `DPIN0`, and connect `DPSEL2` to `DPSEL0`. The input must be connected to `PULLUP` (5 V).

### Running the Example ###

1. Import the `r_lps_ep` project into e2 studio.

2. Add the LPS stack in the FSP Configuration editor.

   ![Add LPS Stack](images/LPS_Add_Stack.png "Add the LPS stack")

3. Configure the LPS module according to the required input mode.

   ![Configure LPS](images/LPS_Configuaration.png "Configure the LPS module")

4. Build the project.

5. Connect the E2 Debugger and flash the project to the RH850 MCU board.

   ![Flash the Project](images/r_lps_run_app.png "Flash the LPS example project")

6. Start a debug session and run the application.

7. **Checkpoint 1:** Verify that `R_LPS_Open()` returns `FSP_SUCCESS`.

   ![LPS Checkpoint 1](images/CheckPoint_1.png "LPS Example Project Checkpoint 1")

8. **Checkpoint 2:** Verify that `R_LPS_Start()` returns `FSP_SUCCESS`.

   ![LPS Checkpoint 2](images/CheckPoint_2.png "LPS Example Project Checkpoint 2")

9. **Checkpoint 3:** Verify that `R_LPS_Stop()` returns `FSP_SUCCESS`.

   ![LPS Checkpoint 3](images/CheckPoint_3.png "LPS Example Project Checkpoint 3")
