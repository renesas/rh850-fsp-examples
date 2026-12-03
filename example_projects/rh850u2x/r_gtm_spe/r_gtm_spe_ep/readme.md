# Introduction #

This example code describes the sample program for module GTM_SPE HAL Driver using Renesas U2x microcontroller.

**Note**: The targeted software for this application is only to be used as reference purposes only and
Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out
a thorough evaluation in a suitable environment.

## Required Resources ##

To build and run the module GTM_SPE example project, the following resources are needed.

### Hardware ###

* Renesas RH850 U2B10 MCU (R7F70254xAFABG-C)
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
* USB cable
* E2 Debugger
* Connection wires

### Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.
* Example project: `r_gtm_spe_ep`.

# Project Notes #

## Sample Application Block Diagram ##
None

## FSP Modules Used ##

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details
on each module listed below.

| Module Name | Usage | Searchable Keyword |
| --- | --- | --- |
| r_gtm | The Generic timer module has the following features: Supports clock pre-scaler for GTM internal and external clocks, Controlling cluster configurations: Cluster's clock frequency, Module clock gating, status monitoring of the cluster's MCS bus master, Address range protection, Supports three independent 24-bit time bases, one module counter for angular conversions, supporting the following modes: free running Counter Mode, forward/backward counter mode, connected to angle clock, Supports data routing between GTM sub-modules. | Timer |
| r_gtm_spe | The Sensor Pattern Evaluation (SPE) sub-module evaluates three hall sensor inputs and works together with the TOM module to support the drive of BLDC (Brushless DC) motors. The SPE module can also serve as an input stage to the MAP sub-module when the DPLL is used to calculate the rotation speed of electric engines. | Timer |
| r_gtm_tim | The Timer Input Module (TIM) is responsible for filtering and capturing input signals of the GTM. | Timer |

## Module Configuration Notes ##

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2Bx MCUs hardware user manual or by the hardware specification of the GTM_SPE used and the actual situation when running the sample application.

| Module                       | Parameter                                                                                          | Default Value     | Used Value           |
| ---------------------------- | -------------------------------------------------------------------------------------------------- | ----------------- | -------------------- |
| GTM (r_gtm)                  | Interrupts > Submodule Interrupt Selection > Cluster 0 > Interrupt Selection 00 > Interrupt Factor > SPE0 Shared interrupt | Not selected      | SPE_IRQ              |
| GTM (r_gtm)                  | Interrupts > Submodule Interrupt Selection > Cluster 0 > Interrupt Selection 00 > Priority         | Disabled          | Priority 0 (highest) |
| GTM_TIM (r_gtm_tim)          | General > Name                                                                                     | g_timer0          | g_tim0               |
| GTM_TIM (r_gtm_tim)          | General > Name                                                                                     | g_timer1          | g_tim1               |
| GTM_TIM (r_gtm_tim)          | General > Channel                                                                                  | GTM TIM Channel 0 | GTM TIM Channel 1    |
| GTM_TIM (r_gtm_tim)          | General > Name                                                                                     | g_timer2          | g_tim2               |
| GTM_TIM (r_gtm_tim)          | General > Channel                                                                                  | GTM TIM Channel 0 | GTM TIM Channel 2    |
| GTM_SPE (r_gtm_spe)          | General > Name                                                                                     | g_timer3          | g_gtm_spe            |
| GTM_SPE (r_gtm_spe)          | Common setting > SPE Input Enable > Tim Chx Control                                                | Disabled          | Enabled              |
| GTM_SPE (r_gtm_spe)          | Common setting > SPE Input Enable > Tim Chy Control                                                | Disabled          | Enabled              |
| GTM_SPE (r_gtm_spe)          | Common setting > SPE Input Enable > Tim Chz Control                                                | Disabled          | Enabled              |
| GTM_SPE (r_gtm_spe)          | Common setting > SPE Input Pattern > Pattern Index 0                                               | 0x0               | 001                  |
| GTM_SPE (r_gtm_spe)          | Common setting > SPE Input Pattern > Valid input Pattern Index 0                                   | Invalid           | Valid                |
| GTM_SPE (r_gtm_spe)          | Common setting > SPE Input Pattern > Pattern Index 1                                               | 0x0               | 011                  |
| GTM_SPE (r_gtm_spe)          | Common setting > SPE Input Pattern > Valid input Pattern Index 1                                   | Invalid           | Valid                |
| GTM_SPE (r_gtm_spe)          | Common setting > SPE Input Pattern > Pattern Index 2                                               | 0x0               | 111                  |
| GTM_SPE (r_gtm_spe)          | Common setting > SPE Input Pattern > Valid input Pattern Index 2                                   | Invalid           | Valid                |
| GTM_SPE (r_gtm_spe)          | Common setting > SPE Input Pattern > Pattern Index 3                                               | 0x0               | 110                  |
| GTM_SPE (r_gtm_spe)          | Common setting > SPE Input Pattern > Valid input Pattern Index 3                                   | Invalid           | Valid                |
| GTM_SPE (r_gtm_spe)          | Common setting > SPE Input Pattern > Pattern Index 4                                               | 0x0               | 100                  |
| GTM_SPE (r_gtm_spe)          | Common setting > SPE Input Pattern > Valid input Pattern Index 4                                   | Invalid           | Valid                |
| GTM_SPE (r_gtm_spe)          | Common setting > SPE Input Pattern > Pattern Index 5                                               | 0x0               | 000                  |
| GTM_SPE (r_gtm_spe)          | Common setting > SPE Input Pattern > Valid input Pattern Index 3                                   | Invalid           | Valid                |
| GTM_SPE (r_gtm_spe)          | Common setting > SPE Input Pattern > Pattern Index 6                                               | 0x0               | 000                  |
| GTM_SPE (r_gtm_spe)          | Common setting > SPE Input Pattern > Valid input Pattern Index 6                                   | Invalid           | Invalid              |
| GTM_SPE (r_gtm_spe)          | Common setting > SPE Input Pattern > Pattern Index 7                                               | 0x0               | 111                  |
| GTM_SPE (r_gtm_spe)          | Common setting > SPE Input Pattern > Valid input Pattern Index 7                                   | Invalid           | Invalid              |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 0 Value For TOM Channels > Channel 0                           | 0                 | TOM CH1 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 0 Value For TOM Channels > Channel 1                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 0 Value For TOM Channels > Channel 2                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 0 Value For TOM Channels > Channel 3                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 0 Value For TOM Channels > Channel 4                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 0 Value For TOM Channels > Channel 5                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 0 Value For TOM Channels > Channel 6                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 0 Value For TOM Channels > Channel 7                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 1 Value For TOM Channels > Channel 0                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 1 Value For TOM Channels > Channel 1                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 1 Value For TOM Channels > Channel 2                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 1 Value For TOM Channels > Channel 3                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 1 Value For TOM Channels > Channel 4                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 1 Value For TOM Channels > Channel 5                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 1 Value For TOM Channels > Channel 6                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 1 Value For TOM Channels > Channel 7                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 2 Value For TOM Channels > Channel 1                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 2 Value For TOM Channels > Channel 2                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 2 Value For TOM Channels > Channel 3                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 2 Value For TOM Channels > Channel 4                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 2 Value For TOM Channels > Channel 5                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 2 Value For TOM Channels > Channel 6                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 2 Value For TOM Channels > Channel 7                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 3 Value For TOM Channels > Channel 1                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 3 Value For TOM Channels > Channel 2                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 3 Value For TOM Channels > Channel 3                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 3 Value For TOM Channels > Channel 4                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 3 Value For TOM Channels > Channel 5                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 3 Value For TOM Channels > Channel 6                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 3 Value For TOM Channels > Channel 7                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 4 Value For TOM Channels > Channel 0                           | 0                 | 1                    |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 4 Value For TOM Channels > Channel 1                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 4 Value For TOM Channels > Channel 2                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 4 Value For TOM Channels > Channel 3                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 4 Value For TOM Channels > Channel 4                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 4 Value For TOM Channels > Channel 5                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 4 Value For TOM Channels > Channel 6                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 4 Value For TOM Channels > Channel 7                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 5 Value For TOM Channels > Channel 0                           | 0                 | TOM CH1 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 5 Value For TOM Channels > Channel 1                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 5 Value For TOM Channels > Channel 2                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 5 Value For TOM Channels > Channel 3                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 5 Value For TOM Channels > Channel 4                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 5 Value For TOM Channels > Channel 5                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 5 Value For TOM Channels > Channel 6                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 5 Value For TOM Channels > Channel 7                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 6 Value For TOM Channels > Channel 1                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 6 Value For TOM Channels > Channel 2                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 6 Value For TOM Channels > Channel 3                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 6 Value For TOM Channels > Channel 4                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 6 Value For TOM Channels > Channel 5                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 6 Value For TOM Channels > Channel 6                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 6 Value For TOM Channels > Channel 7                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 7 Value For TOM Channels > Channel 1                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 7 Value For TOM Channels > Channel 2                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 7 Value For TOM Channels > Channel 3                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 7 Value For TOM Channels > Channel 4                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 7 Value For TOM Channels > Channel 5                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 7 Value For TOM Channels > Channel 6                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > Set Output Pattern 7 Value For TOM Channels > Channel 7                           | 0                 | TOM CH0 SOUR         |
| GTM_SPE (r_gtm_spe)          | Common setting > SPE Initial Value > Actual Input Pattern (AIP)                                    | 0x0               | 000                  |
| GTM_SPE (r_gtm_spe)          | Common setting > SPE Initial Value > Previous Input Pattern (PIP)                                  | 0x0               | 100                  |
| GTM_SPE (r_gtm_spe)          | Common setting > SPE Initial Value > SPE Pattern PTR                                               | 0x0               | 101                  |
| GTM_SPE (r_gtm_spe)          | Common setting > SPE Initial Value > SPE Pattern PTR BWD                                           | 0x0               | 000                  |
| GTM_SPE (r_gtm_spe)          | Interrupts > SPE Interrupt > NPID Interrupt                                                        | Disabled          | Enabled              |

## API Usage ##

The table below lists the GTM_SPE API used at the application layer by this example project.

| API Name | Usage |
| --- | --- |
| R_GTM_SPE_Open | Initialize SPE module. |
| R_GTM_SPE_CallbackSet | Set Callback function |
| R_GTM_SPE_Enable | Enable getting corresponding data from the TIM module through three fixed channels. |
| R_GTM_SPE_Reset | Reset Revolution Counter Compare Value. |
| R_GTM_SPE_Disable | Disable getting corresponding data from the TIM module through three fixed channels. |
| R_GTM_SPE_Close | Stop SPE module. |

### Hardware Connections ###

- Require a RH850 U2B10 MCU, a connection wire, and an E2 debugger to run the project.
- Ensure correct wiring for External Event Count pins:

| Pin 1 | <----> | Pin 2 |
| --- | --- | --- |
| P00_3 - CN13_49 - D25 (Output initiate LOW) | <----> | P00_0 - CN13_59- D30 |

| Pin 3 | <----> | Pin 4 |
| --- | --- | --- |
| P00_4 - CN13_47 - D24 (Output initiate LOW) | <----> | P00_1 - CN13_53 - D27|

| Pin 5 | <----> | Pin 6 |
| --- | --- | --- |
| P00_5 - CN13_45 - D23 (Output initiate LOW) | <----> | P00_2 - CN13_51 - D26|

### Operation ###

The SPE sub-module architecture
![gtm_spe_ep](images/spe_example_architecture.png "The SPE sub-module architecture")

**Step 01**: Debug project

**Step 02**: Open IO Register

![gtm_spe_ep](images/spe_example_result_project_0.png "Open IO Register")
- Go to Window -> Show View -> Other..

![gtm_spe_ep](images/spe_example_result_project_1.png "Open IO Register")
- Search for the IO Register view.

![gtm_spe_ep](images/spe_example_result_project_2.png "Open IO Register")
- Go to SPE0 and check the value of these registers.

**Step 03**: Initialize GTM module

![gtm_spe_ep](images/spe_example_result_project_3.png "Initialize GTM module")
- Place a breakpoint and start to debug until this line.
- This API will initialize GTM module.

**Step 04**: Initialize SPE sub-module

![gtm_spe_ep](images/spe_example_result_project_4.png "Initialize SPE sub-module")
- Place a breakpoint and start to debug until this line.
- This API will initialize SPE sub-module.

**Step 05**: Set callback function

![gtm_spe_ep](images/spe_example_result_project_5.png "Set callback function")

**Step 06**: Enable function

![gtm_spe_ep](images/spe_example_result_project_6.png "Enable function")

**Step 07**: Initialize TIM sub-module

![gtm_spe_ep](images/spe_example_result_project_7.png "Initialize TIM sub-module")
- Place a breakpoint and start to debug until this line.
- This API will initialize TIM sub-module.

**Step 08**: Start TIM sub-module

![gtm_spe_ep](images/spe_example_result_project_8.png "Start TIM sub-module")

**Step 09**: Apply a dummy HIGH logic input signal for TIM channel 0 and check value of SPE register

![gtm_spe_ep](images/spe_example_result_project_9.png "Apply a dummy HIGH logic input signal for TIM channel 0")
- The initial value of AIP is 0x00.
- The initial value of PIP is 0x04.
- The initial value of SPE PAT PTR is 0x05.
- The initial value of SPE PAT PTR BWD is 0x00.
- The Actaul Rotation Direction value is 0x00.
- The Previous Rotation Direction value is 0x00.
- Immediately after update of register NIP, when the new detected input pattern doesn’t match the PIP pattern.
(i.e. no direction change was detected), the SPE performs the following internal updates:
- The value of AIP is shifted to PIP.
- The value of NIP is shifted to AIP.
- The SPE[0]_NIPD interrupt is raised.
- Register Values After the Update:
- The actual value of AIP is 0x01.
- The actual value of PIP is 0x00.
- The actual value of NIP is 0x01.
- The actual value of SPE PAT PTR is 0x00.
- The actual value of SPE_OUT_CTRL is 0x01 because the EP configures SPE_PAT_PTR as an index pointer to select SPE[i]_OUT_PAT[z] and uses SPE[i]_NIPD to trigger an update of SPE_OUT_CTRL.
- The actual value of SPE[i]_IRQ_NOTIFY is 0x01 because the SPE[i]_NIPD interrupt is raised.
- The actual value of SPE[i]_REV_CNT is 0x01 because the SPE[i]_NIPD interrupt is raised.

**Step 10**: Apply a dummy HIGH logic input signal for TIM channel 1 and check value of SPE register

![gtm_spe_ep](images/spe_example_result_project_10.png "Apply a dummy HIGH logic input signal for TIM channel 1")
- In this step, a dummy HIGH logic input signal is applied to TIM channel 1, and the SPE register values are observed.
Register Values After Step 10:
- The actual value of AIP is 0x11.
- The actual value of PIP is 0x01.
- The actual value of NIP is 0x11.
- The actual value of SPE PAT PTR is 0x01.
- The actual value of SPE_OUT_CTRL is 0x01.

**Step 11**: Apply a dummy HIGH logic input signal for TIM channel 2 and check value of SPE register

![gtm_spe_ep](images/spe_example_result_project_11.png "Apply a dummy HIGH logic input signal for TIM channel 2")
- In this step, a dummy HIGH logic input signal is applied to TIM channel 2, and the SPE register values are observed.
Register Values After Step 11:
- The actual value of AIP is 0x111.
- The actual value of PIP is 0x11.
- The actual value of NIP is 0x111.
- The actual value of SPE PAT PTR is 0x10.
- The actual value of SPE_OUT_CTRL is 0x00.

**Step 12**: Apply a dummy LOW logic input signal for TIM channel 0 and check value of SPE register

![gtm_spe_ep](images/spe_example_result_project_12.png "Apply a dummy LOW logic input signal for TIM channel 0")
- In this step, a dummy LOW logic input signal is applied to TIM channel 0, and the SPE register values are observed.
Register Values After Step 12:
- The actual value of AIP is 0x110.
- The actual value of PIP is 0x111.
- The actual value of NIP is 0x110.
- The actual value of SPE PAT PTR is 0x11.
- The actual value of SPE_OUT_CTRL is 0x10.

**Step 13**: Apply a dummy LOW logic input signal for TIM channel 1 and check value of SPE register

![gtm_spe_ep](images/spe_example_result_project_13.png "Apply a dummy LOW logic input signal for TIM channel 1")
- In this step, a dummy LOW logic input signal is applied to TIM channel 1, and the SPE register values are observed.
Register Values After Step 13:
- The actual value of AIP is 0x100.
- The actual value of PIP is 0x110.
- The actual value of NIP is 0x100.
- The actual value of SPE PAT PTR is 0x100.
- The actual value of SPE_OUT_CTRL is 0x11.

**Step 14**: Apply a dummy LOW logic input signal for TIM channel 2 and observe value of SPE registers

![gtm_spe_ep](images/spe_example_result_project_14.png "LOW logic input signal for TIM channel 2")
- In this step, a dummy LOW logic input signal is applied to TIM channel 2, and the SPE register values are observed.
Register Values After Step 14:
- The actual value of AIP is 0x00.
- The actual value of PIP is 0x100.
- The actual value of NIP is 0x00.
- The actual value of SPE PAT PTR is 0x101.
- The actual value of SPE_OUT_CTRL is 0x01.

**Step 15**: Apply a dummy HIGH logic input signal for TIM channel 2 and check value of SPE register

![gtm_spe_ep](images/spe_example_result_project_15.png "Apply a dummy HIGH logic input signal for TIM channel 2")
- In this step, a dummy HIGH logic input signal for TIM channel 2, and the SPE register values are observed.
Register Values After Step 15:
- The actual value of AIP is 0x100.
- The actual value of PIP is 0x00.
- The actual value of NIP is 0x100.
- The actual value of SPE PAT PTR is 0x100.
- The actual value of SPE_OUT_CTRL is 0x11.

**Step 16**: Apply a dummy HIGH logic input signal for TIM channel 1 and check value of SPE register

![gtm_spe_ep](images/spe_example_result_project_16.png "Apply a dummy HIGH logic input signal for TIM channel 1")
- In this step, a dummy HIGH logic input signal for TIM channel 1, and the SPE register values are observed.
Register Values After Step 16:
- The actual value of AIP is 0x110.
- The actual value of PIP is 0x100.
- The actual value of NIP is 0x110.
- The actual value of SPE PAT PTR is 0x11.
- The actual value of SPE_OUT_CTRL is 0x10.


**Step 17**: Apply a dummy HIGH logic input signal for TIM channel 0 and check value of SPE register

![gtm_spe_ep](images/spe_example_result_project_17.png "Apply a dummy HIGH logic input signal for TIM channel 0")
- In this step, a dummy HIGH logic input signal for TIM channel 0, and the SPE register values are observed.
Register Values After Step 17:
- The actual value of AIP is 0x111.
- The actual value of PIP is 0x110.
- The actual value of NIP is 0x111.
- The actual value of SPE PAT PTR is 0x10.
- The actual value of SPE_OUT_CTRL is 0x10.

**Step 18**: Apply a dummy LOW logic input signal for TIM channel 2 and check value of SPE register

![gtm_spe_ep](images/spe_example_result_project_18.png "Apply a dummy LOW logic input signal for TIM channel 2")
- In this step, a dummy LOW logic input signal for TIM channel 2, and the SPE register values are observed.
Register Values After Step 18:
- The actual value of AIP is 0x11.
- The actual value of PIP is 0x111.
- The actual value of NIP is 0x11.
- The actual value of SPE PAT PTR is 0x11.
- The actual value of SPE_OUT_CTRL is 0x00.

**Step 19**: Apply a dummy LOW logic input signal for TIM channel 1 and check value of SPE register

![gtm_spe_ep](images/spe_example_result_project_19.png "Apply a dummy LOW logic input signal for TIM channel 1")
- In this step, a dummy LOW logic input signal for TIM channel 1, and the SPE register values are observed.
Register Values After Step 19:
- The actual value of AIP is 0x01.
- The actual value of PIP is 0x11.
- The actual value of NIP is 0x01.
- The actual value of SPE PAT PTR is 0x00.
- The actual value of SPE_OUT_CTRL is 0x01.

**Step 20**: Apply a dummy LOW logic input signal for TIM channel 0 and check value of SPE register

![gtm_spe_ep](images/spe_example_result_project_20.png "Apply a dummy LOW logic input signal for TIM channel 0")
- In this step, a dummy LOW logic input signal for TIM channel 0, and the SPE register values are observed.
Register Values After Step 20:
- The actual value of AIP is 0x00.
- The actual value of PIP is 0x01.
- The actual value of NIP is 0x00.
- The actual value of SPE PAT PTR is 0x101.
- The actual value of SPE_OUT_CTRL is 0x00.

**Step 21**: Disable SPE sub-module

![gtm_spe_ep](images/spe_example_result_project_21.png "Disable SPE sub-module")
- Disable SPE sub-module.

**Step 22**: Close SPE sub-module

![gtm_spe_ep](images/spe_example_result_project_22.png "Close SPE sub-module")
- Close SPE sub-module.
