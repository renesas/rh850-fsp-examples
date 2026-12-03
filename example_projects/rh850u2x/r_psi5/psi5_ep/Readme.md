# PSI5 (Peripheral Sensor Interface 5) Documentation #
## Introduction ##

This example demonstrates the use of the Renesas PSI5 driver on the RH850 U2x platform. The project showcases communication using the PSI5 module and TAUD for simulation Rx waveform, it covers configuration settings, hardware connections, API usage, and includes example code based on the provided configuration and source files.

> **Note:** This example is for reference only. Please evaluate thoroughly in your target environment. This example uses unit 0 to transmit and receive data. For other configurations, please refer to the FSP User Manual.

#### Required Resources ####

To build and run the PSI5 example project, the following resources are needed.

###### Hardware ######

* Renesas RH850/U2B 468pin
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
- E2 debugger

###### Software ######

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.

#### Related Collateral References ####

None


## FSP Modules Used

| Module Name | Usage                                    | Searchable Keyword |
| ----------- | ---------------------------------------- | ------------------ |
| r_psi5      | PSI5 driver for transmit/receive message | PSI5               |
| r_taud      | TAUD driver for simualation Rx waveform  | TAUD               |
| r_ioport    | Pin configuration and initialization     | IOPORT             |

## Project Notes ##

#### Sample Application Block Diagram ####

Table: Hardware connection

  | PSI5 (Unit 0)   |        |                      |
 | --------------- | ------ | -------------------- |
 | PSI50TX (P01_12)| <----> | Logic port, Analyzer |
 | PSI50RX (P01_11)| <----> | P22_0                |

### Import Example Project

1. Open e2studio
2. Go to File → Import → General → Existing Projects into Workspace
3. Navigate to `/psi5_ep/e2studio`
4. Select the project and click Finish
5. Build the project

#### Module Configuration Notes ####

This example uses the following PSI5 configurations:

**PSI5 Unit Configuration:**
- **Unit:** 0
- **Communication Mode:** Synchronous parallel bus mode
- **Bit rates**: Low speed (125 kbps)
- **Receive slot**: Slot 1
- **Receive data length**: 10 bit
- **Error detection**: 	1-bit parity
- **Physical mode**: 	Tooth Gap Mode
- **Frame format transmit**: 	Frame 1 (Short)
- **Default sync pulse**: 	Logic 0
- **Receive/Transmit Interrupt Priority**: Priority 15
- **Operation**: Both TX and RX

#### API Usage ####

The table below lists the PSI5 APIs used at the application layer in this example project.
##### TAUD

| API Name           | Function                              |
| ------------------ | ------------------------------------- |
| R_TAUD_Open        | Initialize TAUD module                |
| R_TAUD_CallbackSet | Set callback function for TAUD module |
| R_TAUD_Start       | Start TAUD module                     |
| R_TAUD_Stop        | Stop TAUD module                      |

##### PSI5

| API Name               | Function                              |
| ---------------------- | ------------------------------------- |
| R_PSI5_Open            | Initialize PSI5 module                |
| R_PSI5_CallbackSet     | Set callback function for PSI5 module |
| R_PSI5_Start           | Start PSI5 module                     |
| R_PSI5_ReadDataFrame   | Read PSI5 data frame                  |
| R_PSI5_StatusGet       | Get status PSI5 module                |
| R_PSI5_SendChannelData | Send PSI5 data frame                  |

#### Verifying operation ####

###### Hardware Connections ######

- A Renesas RH850 U2x and an E2 debugger are required to run the project.
- Ensure correct wiring of the Tx and Rx pins.

###### Running Example Project ######

Follow the steps below to run this sample program in e2studio.:

**Generate and build project in e2studio**

**Step 01:** Double-click on the configuration and generate the source file from the FSP package.

![psi5](images/r_psi5_generate_project_0.png "Generated Option")

**Update ISR Stub for Timer**

**Step 02:** Edit file in folder `/rh850_gen/vector_data.h`, change the interrupt name to interrupt stub name.

![psi5](images/r_psi5_update_isr_stub.png "Interrupt Stub")

**Build and check the build log**

**Step 03:** Build project.

![psi5](images/r_psi5_build_project_0.png "Build Project")

**Step 04** Check Build result.

![psi5](images/r_psi5_build_project_1.png "Build Log")

### Running the Example
1. Set up hardware connections as described above
2. Flash the project to the RH850 U2x board
3. Run and verify Rx data
   - TAUD will generate a waveform as shown in the figure below.
   ![psi5](images/r_psi5_ep_rx_waveform_0.png "Rx waveform")

   - Check the receive value.
   ![psi5](images/r_psi5_ep_verify_rx_data.png "Verify Rx waveform")
4. Continue run and verify Tx data waveform
   - PSI5 will transmit the data waveform as shown in the figure below.
   ![psi5](images/r_psi5_ep_tx_waveform_0.png "Verify Tx waveform")

