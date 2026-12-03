# IIC Master & Slave Documentation #
## Introduction ##

This document describes how to use IIC (I2C) Master and Slave communication on Renesas  RH850 MCUs. It includes configuration details, hardware connections, API usage, and example code based on the provided configuration and source files.

**Note**: The software is intended for reference purposes only. Renesas Electronics Corporation does not guarantee its operation. Please evaluate thoroughly in your environment before use.

#### Required Resources ####

To build and run the IIC example project, the following resources are needed.

###### Hardware ######

* Renesas RH850 U2B 468 Pin MCU (e.g., R7F70254xAFABG-C)
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1.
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

| IIC Master (Channel 1) | <----> | IIC Slave (Channel 0) |
| ---------------------- | ------ | --------------------- |
| SDA1(P00_6) | <----> | SDA0 (P00_1) |
| SCL1(P00_7) | <----> | SCL0 (P00_2)|

- Physical connection: Direct wire between SDA, SCL pins of Master and Slave.
- Extension: Multiple Slaves can be connected in parallel on the same bus (shared SDA, SCL).

#### FSP Modules Used ####

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

| Module Name |	Function |	Searchable Keyword |
| ----------- | ----- | ------------------ |
| r_iic_master |	IIC Master communication |	IIC Master |
| r_iic_slave	| IIC Slave communication	| IIC Slave |
| r_ioport |	I/O pin configuration	| IOPORT |

#### Module Configuration Notes ####

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 MCUs hardware user manual or by the hardware specification of the BSP used and the actual situation when running the sample application.

Table: Port/Pin Connection Configuration

|IIC Master | Port/Pin Connection Configuration | Value |
|---------- | --------- | ----- |
| - | Channel | 1 |
| - | SDA | Connects to Slave SDA |
| - | SCL | Connects to Slave SCL |
| - | Slave Address | 0x50 (7-bit) |
| - | Speed | Standard (100kHz) |
| - | Interrupt Priority | 2 |
| - | IRQs | VECTOR_NUMBER_INTRIIC1RI, VECTOR_NUMBER_INTRIIC1TI, VECTOR_NUMBER_INTRIIC1TEI, VECTOR_NUMBER_INTRIIC1EE |

|IIC Slave | Port/Pin Connection Configuration | Value |
|---------- | --------- | ----- |
| - | Channel | 0 |
| - | SDA | Connects to Master SDA |
| - | SCL | Connects to Master SCL |
| - | Slave Address | 0x50 (7-bit) |
| - | Speed | Standard (100kHz) |
| - | Interrupt Priority | 10 |
| - | IRQs | VECTOR_NUMBER_INTRIIC0RI, VECTOR_NUMBER_INTRIIC0TI, VECTOR_NUMBER_INTRIIC0TEI, VECTOR_NUMBER_INTRIIC0EE |

#### API Usage ####

The table below lists the BSP API used at the application layer by this example project.

| API Name	| Function |
| ------------------------------ | ----------------------------------------------------- |
| R_IIC_MASTER_Open	| Initialize IIC Master module |
| R_IIC_MASTER_Write	| Master sends data to Slave |
| R_IIC_MASTER_Read |	Master receives data from Slave |
| R_IIC_MASTER_Close |	Close IIC Master module |
| R_IIC_SLAVE_Open	| Initialize IIC Slave module |
| R_IIC_SLAVE_Read	| Slave receives data from Master |
| R_IIC_SLAVE_Write |	Slave sends data to Master |
| R_IIC_SLAVE_Close	| Close IIC Slave module |

#### Verifying operation ####

###### Hardware Connections ######

- Require a RH850 U2x MCU, E2 debugger to run the project.
- Ensure correct wiring of SDA, SCL pins between Master and Slave.
- For extension, connect additional Slaves in parallel on the bus.

###### Execute Example Project ######

Follow below steps to execute this sample program to e2studio:

**Step 01:** After importing project, structure of project:

![iic](images/iic_master_slave_example_structure_file_0.png "Structure Folder of Sample Application Project")

**Step 02:** Generate the source file from the FSP package and the structure will be changed

![iic](images/iic_master_slave_example_generated_option.png "Generated Option")

**Step 03:** Build project and check result.

![iic](images/iic_master_slave_example_build_log.png "Build log")

###### Operation ######

The operation of example application

**Step 01:** Initialize IIC Master and Slave
- Use the Open API for both modules.

![iic_master_slave_sequence](images/iic_master_slave_example_open.png "Initialize IIC Master and Slave")

**Step 02:** Send data from Master to Slave
- Master uses Write, Slave receives via Read.

![iic_master_slave_sequence](images/iic_master_slave_example_write.png "Send data from Master to Slave")

**Step 03:** Receive data from Slave to Master
- Master uses Read, Slave sends via Write.

![iic_master_slave_sequence](images/iic_master_slave_example_read.png "Receive data from Slave to Master")

**Step 04:** Verify transmitted and received data
- Compare transmit and receive buffers for validation.

![iic_master_slave_sequence](images/iic_master_slave_example_verify.png "Verify transmitted and received data")

**Step 05:** Close modules when done
- Use the Close API for both modules.

![iic_master_slave_sequence](images/iic_master_slave_example_close.png "Close modules when done")

**Step 06:** Result Validation
- Purpose:
  + Ensure memory operations produce expected results.
  + Halt execution if validation fails.

![iic_master_slave_sequence](images/iic_master_slave_example_result.png "Result Validation")

**Extension**
- 10-bit address is supported to be used.
