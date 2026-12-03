# IIC B Slave (I2C on I3C peripheral) Documentation #
## Introduction ##

This document describes how to use IIC B (I2C) Slave and IIC Master communication on Renesas RH850 U2x MCU. It includes configuration details, hardware connections, API usage, and example code based on the provided configuration and source files.

**Note**: The software is intended for reference purposes only. Renesas Electronics Corporation does not guarantee its operation. Please evaluate thoroughly in your environment before use.

#### Required Resources ####

To build and run the BSP example project, the following resources are needed.

###### Hardware ######

* Renesas RH850 U2C8 MCU (e.g., R7F702600AFABB-C)
* Piggyback Board: Y-RH850-U2C-292PIN-PB-T1-V1.
* E2 debugger
* Wires to connect SDA and SCL pins between Master and Slave

###### Software ######

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.

#### Related Collateral References ####

None

## Project Notes ##

#### Sample Application Block Diagram ####

Table: Hardware connection

| IIC B Master (Channel 0) | <----> | IIC B Slave (Channel 1) |
| ------------------------ | ------ | --------------------- |
| SDA0 (P03_0) | <----> | SDA1 (P17_4) |
| SCL0 (P03_1) | <----> | SCL1 (P17_5) |

- Physical connection: Direct wire between SDA, SCL pins of Master and Slave.
- Extension: Multiple Slaves can be connected in parallel on the same bus (shared SDA, SCL).

#### FSP Modules Used ####

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

| Module Name |	Function |	Searchable Keyword |
| ----------- | ----- | ------------------ |
| r_iic_b_master |	IIC B Master communication |	IIC B Master |
| r_iic_b_slave	| IIC B Slave communication	| IIC B Slave |
| r_ioport |	I/O pin configuration	| IOPORT |

#### Module Configuration Notes ####

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 MCUs hardware user manual or by the hardware specification of the BSP used and the actual situation when running the sample application.

Table: Port/Pin Connection Configuration

|IIC B Master | Port/Pin Connection Configuration | Value |
|---------- | --------- | ----- |
| - | Channel | 0 |
| - | SDA | P03_0: Connects to Slave SDA |
| - | SCL | P03_1: Connects to Slave SCL |
| - | Slave Address | 0x08 (7-bit) |
| - | Speed | Standard (100kHz) |
| - | Interrupt Priority | 12 |
| - | IRQs | VECTOR_NUMBER_INTRI3C0RX0, VECTOR_NUMBER_INTRI3C0TX0, VECTOR_NUMBER_INTRI3C0TEND, VECTOR_NUMBER_INTRI3C0EEI |

|IIC B Slave | Port/Pin Connection Configuration | Value |
|---------- | --------- | ----- |
| - | Channel | 1 |
| - | SDA | P17_4: Connects to Master SDA |
| - | SCL | P17_5: Connects to Master SCL |
| - | Slave Address | 0x08 (7-bit) |
| - | Speed | Standard (100kHz) |
| - | Interrupt Priority | 12 |
| - | IRQs | VECTOR_NUMBER_INTRI3C1RX0, VECTOR_NUMBER_INTRI3C1TX0, VECTOR_NUMBER_INTRI3C1TEND, VECTOR_NUMBER_INTRI3C1EEI |

Extension:

- Multiple Slaves can be connected on the same bus, each with a unique address.

#### API Usage ####

The table below lists the BSP API used at the application layer by this example project.

| API Name	| Function |
| ------------------------------ | -----------------------------------------------------   |
| R_IIC_B_MASTER_Open	  | Initialize IIC Master module    |
| R_IIC_B_MASTER_Write	| Master sends data to Slave      |
| R_IIC_B_MASTER_Read   |	Master receives data from Slave |
| R_IIC_B_MASTER_Close  |	Close IIC Master module         |
| R_IIC_B_SLAVE_Open	| Initialize IIC Slave module     |
| R_IIC_B_SLAVE_Read	| Slave receives data from Master |
| R_IIC_B_SLAVE_Write |	Slave sends data to Master      |
| R_IIC_B_SLAVE_Close	| Close IIC Slave module          |

#### Verifying operation ####

###### Hardware Connections ######

- Require a RH850 U2x MCU, E2 debugger to run the project.
- Ensure correct wiring of SDA, SCL pins between Master and Slave.
- For extension, connect additional Slaves in parallel on the bus.

###### Execute Example Project ######

Follow below steps to execute this sample program to e2studio:

**Step 01:** After importing project, structure of project:

![iic_b_slave](images/iic_b_slave_example_structure_file_0.png "Structure Folder of Sample Application Project")

**Step 02:** Generate the source file from the FSP package

![iic_b_slave](images/iic_b_slave_example_generated_option.png "Generated Option")

The structure folder will be:

![iic_b_slave](images/iic_b_slave_example_structure_file_1.png "Structure Folder of Sample Application Project")

**Build and check the build log**

**Step 03:** Build project.

![iic_b_slave](images/iic_b_slave_example_clean_and_build_option.png "Build Project")

**Step 04:** Check Build result.

![iic_b_slave](images/iic_b_slave_example_build_log.png "Build log")

###### Operation ######

The operation of example application

**Step 01:** Initialize IIC Master and Slave
- Use the Open API for both modules.

![iic_b_master_slave_sequence](images/iic_b_master_example_Initialize.png "Initialize IIC Master and Slave")

**Step 02:** Send data from Master to Slave
- Master uses Write.

![iic_b_master_slave_sequence](images/iic_b_master_example_send_data_master.png "Send data from Master to Slave")
- Slave receives via Read.
![iic_b_master_slave_sequence](images/iic_b_master_example_send_data_master_read_slave.png "Receive data from Master to Slave")

**Step 03:** Receive data from Slave to Master
- Master uses Read.

![iic_b_master_slave_sequence](images/iic_b_master_example_receive_data_master.png "Receive data from Slave to Master")
- Slave sends via Write.
![iic_b_master_slave_sequence](images/iic_b_master_example_receive_data_master_send_slave.png "Send data from Slave to Master")

**Step 04:** Verify transmitted and received data
- Compare transmit and receive buffers for validation.

![iic_b_master_slave_sequence](images/iic_b_master_example_verify.png "Verify transmitted and received data")

**Step 05:** Close modules when done
- Use the Close API for both modules.

![iic_b_master_slave_sequence](images/iic_b_master_example_close.png "Close modules when done")

**Step 06:** Result Validation
- Purpose:
  + Ensure memory operations produce expected results.
  + Halt execution if validation fails.

![iic_b_master_slave_sequence](images/iic_b_master_example_result.png "Result Validation")

**Extension**
- Multiple Slave addresses, multi-master configuration if hardware supports.
- Error checking and event callback handling for robust communication.
