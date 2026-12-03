# Introduction #

This example code describes a sample application for the Digital Filter Engine (DFE) module on Renesas RH850 U2x microcontrollers.

The DFE is a hardware accelerator for digital signal processing. It performs filter processing in dedicated hardware, reducing CPU load and improving deterministic processing performance. [2]

This example demonstrates the following operations:

- FIR filtering using an 8-tap FIR filter.
- IIR filtering using a 1-stage IIR filter.
- Software generation of mixed signal input data.
- Writing input samples to the DFE software input register.
- Reading filtered results from the DFE output data register.

The FIR example generates 64 input samples containing a 1 kHz main signal and a 30 kHz noise signal. The sampling frequency is 100 kHz, with main-signal amplitude of 0.8 and noise amplitude of 0.2. [1]

The IIR example generates 64 input samples containing a 1 kHz main signal with amplitude 1.0 and a 30 kHz noise signal with amplitude 0.5. The sampling frequency is 100 kHz. [1]

**Note**: The targeted software for this application is provided for reference purposes only. Renesas Electronics Corporation does not guarantee operation in all environments. Evaluate the software thoroughly in the target application environment before use.

## Required Resources ##

To build and run the DFE example project, the following resources are needed.

### Hardware

- Renesas RH850 U2B10 MCUs (R7F70254xAFABG-C)
- Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
- E2 debugger

### Software

- FSP version v1.1.0 or later.
- e2studio 2026-10.1 or later.
- Compiler CCRH v2.08.00
- Example project: `r_dfe_ep`.

#### Related Collateral References ####

- RH850 U2x Hardware User's Manual
- FSP User Manual
- DFE driver documentation (`r_dfe`)

## FSP Modules Used ##

| Module Name | Usage | Searchable Keyword |
| ------------------------- | ----------------------------------------------------------------------------------------------------------------------------------- | ------------------ |
| r_dfe | Provides the driver interface for the Digital Filter Engine. This module performs FIR and IIR filtering using dedicated hardware. | DFE, Digital Filter Engine, r_dfe |

## API Usage ##

The table below lists the DFE APIs used at the application layer by this example project.

| API Name | Usage |
| ------------------------------ | ------------------------------------------------------------ |
| R_DFE_Open | Initialize the DFE channel using the selected configuration. |
| R_DFE_Start | Start DFE operation. |
| R_DFE_GetStatus | Get DFE input and output status. |
| R_DFE_SoftwareInput | Write an input sample to the DFE software input register. |
| R_DFE_OutputGet | Read a filtered output sample from the DFE output data register. |
| R_DFE_IntermediateDataGet | Read intermediate FIR processing data. |
| R_DFE_PHResultGet | Read the peak-hold result after FIR processing. |
| R_DFE_Stop | Stop DFE operation. |
| R_DFE_Close | De-initialize the DFE channel. |

### Running the Example ###

1. Flash the `r_dfe_ep` project to the RH850 U2x target board and start a debug session.

2. Run the application. The `hal_entry()` function calls `dfe_example()`, which executes the FIR example first and then the IIR example.

3. **FIR Checkpoint 1:** Verify that `R_DFE_Open()` returns `FSP_SUCCESS` and the FIR DFE channel starts successfully.

   ![FIR Example Checkpoint 1](images/fir_ex_cp1.png "FIR Example Checkpoint 1: DFE initialization")

4. **FIR Checkpoint 2:** Verify that the mixed input waveform is generated and stored in `g_input_data[]`.

   The input consists of a 1 kHz main signal and 30 kHz noise, sampled at 100 kHz.

   ![FIR Example Checkpoint 2](images/fir_ex_cp2.png "FIR Example Checkpoint 2: Input data")

5. **FIR Checkpoint 3:** Verify that FIR-filtered output data is read from the DFE output register and stored in `g_output[]`.

   ![FIR Example Checkpoint 3](images/fir_ex_cp3.png "FIR Example Checkpoint 3: FIR output data")

6. **FIR Checkpoint 4:** Verify that intermediate FIR processing data is read and stored in `g_intermediate_output[]`. The peak-hold result is also read after processing all samples.

   ![FIR Example Checkpoint 4](images/fir_ex_cp4.png "FIR Example Checkpoint 4: Intermediate output data")

7. **IIR Checkpoint 1:** Verify that `R_DFE_Open()` returns `FSP_SUCCESS` and the IIR DFE channel starts successfully.

   ![IIR Example Checkpoint 1](images/iir_ex_cp1.png "IIR Example Checkpoint 1: DFE initialization")

8. **IIR Checkpoint 2:** Verify that IIR-filtered output data is read from the DFE output register and stored in `g_output_iir[]`.

   ![IIR Example Checkpoint 2](images/iir_ex_cp2.png "IIR Example Checkpoint 2: IIR output data")
