# I3C Master Example Documentation #
## Introduction ##

This document describes how to configure and run an I3C Master example on Renesas RH850 MCUs. It covers hardware requirements, wiring, configuration, API usage, and operation sequence. Basic information for I3C Slave is also included so users can test the example.

**Note**: The software is intended for reference purposes only. Renesas Electronics Corporation does not guarantee its operation. Please evaluate thoroughly in your environment before use.

#### Required Resources ####

To build and run the BSP example project, the following resources are needed.

###### Hardware ######

* Renesas RH850 U2C8 MCU (e.g., R7F702600AFABB-C)
* Piggyback Board: Y-RH850-U2C-292PIN-PB-T1-V1.
* E2 debugger
* Wires for SDA and SCL connections between Master and Slave
* I3C Slave device (or substitute I2C device for basic testing)

###### Software ######

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.

#### Related Collateral References ####

None

## Project Notes ##

#### Sample Application Block Diagram ####

Table: Hardware Wiring

| I3C Master (Channel 0) |	<---->	| I3C Slave (Channel 1) |
| ------------------------ | ------ | --------------------- |
| SDA0 (P03_0) | <----> | SDA1 (P17_4) |
| SCL0 (P03_1) | <----> | SCL1 (P17_5) |

- Connect SDA and SCL lines directly between Master and Slave.
- Multiple slaves can be connected in parallel on the same bus (shared SDA, SCL).

#### FSP Modules Used ####

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

| Module Name |	Function |	Searchable Keyword |
| ----------- | ----- | ------------------ |
| r_i3c |	I3C Master communication | - |
| r_ioport |	I/O pin configuration | - |

#### Module Configuration Notes ####

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 MCUs hardware user manual or by the hardware specification of the BSP used and the actual situation when running the sample application.

Table: Port/Pin Connection Configuration

Master Configuration

| Items | Configuration |
| --------- | ----- |
| Channel | 0 |
| SDA Pin | P03_0 |
| SCL Pin | P03_1 |
| Slave Address | 0x10 (static), 0x20 (dynamic) |
| Protocol | I3C (use I2C for substitute device) |
| Interrupt Priority | 12 |

Slave Configuration
| Items | Configuration |
| --------- | ----- |
| Channel | 1 |
| SDA Pin | P17_4 |
| SCL Pin | P17_5 |
| Slave Address | 0x10 (static), 0x20 (dynamic) |
| Protocol | I3C or I2C (for substitute device) |
| Interrupt Priority | 12 |

Macro Definitions
| Items | Configuration |
| --------- | ----- |
| Macro Definitions | #define EXAMPLE_MASTER_STATIC_ADDRESS (0x25)
| - | #define EXAMPLE_MASTER_DYNAMIC_ADDRESS (0x40)
| - | #define EXAMPLE_STATIC_ADDRESS        (0x10)
| - | #define EXAMPLE_DYNAMIC_ADDRESS       (0x20) |

Extension:
- Multiple Slaves can be connected on the same bus, each with a unique address.

#### API Usage ####

The table below lists the BSP API used at the application layer by this example project.

| API Name	| Function |
| ------------------------------ | ----------------------------------------------------- |
| R_I3C_Open | Initialize I3C module |
| R_I3C_DeviceCfgSet | Set master device configuration |
| R_I3C_MasterDeviceTableSet | Register slave device in master device table |
| R_I3C_Enable | Enable I3C module |
| R_I3C_DynamicAddressAssignmentStart | Assign dynamic address to slave (I3C only) |
| R_I3C_DeviceSelect | Select device and bitrate mode |
| R_I3C_Write | Master sends data to slave |
| R_I3C_Read | Master receives data from slave |

#### Verifying operation ####

###### Hardware Connections ######

- Require a RH850 MCUs, E2 debugger to run the project.
- Ensure correct wiring of SDA, SCL pins between Master and Slave.
- For extension, connect additional Slaves in parallel on the bus.

###### Execute Example Project ######

Follow below steps to import this sample program to e2studio:

**Structure of project**

**Step 01:** Structure Folder of Sample Application Project.

![i3c](images/i3c_example_structure_file_0.png "Structure Folder of Sample Application Project")

**Step 02:** Generate the source file from the FSP package

![i3c](images/i3c_example_generated_option.png "Generated Option")

The structure folder will be:

![i3c](images/i3c_example_structure_file_1.png "Structure Folder of Sample Application Project")

**Build and check the build log**

**Step 01:** Build project.

![i3c](images/i3c_example_clean_and_build_option.png "Build Project")

**Step 02:** Check Build result.

![i3c](images/i3c_example_build_log.png "Build log")

###### Operation ######

The operation of example application

**Step 01:** Operation Sequence
- Initialize I3C Master and Slave.

**Step 02:** Use R_I3C_Open for both modules
- Configure Device Table.

**Step 03:** Set static and dynamic addresses for master and slave
- Enable I3C Module.

**Step 04:** Assign Dynamic Address
- Use R_I3C_DynamicAddressAssignmentStart (I3C master only).

**Step 05:** Select Device and Bitrate
- Select Device and Bitrate.

**Step 06:** Data Transfer
- Master writes data to slave (R_I3C_Write).
- Master reads data from slave (R_I3C_Read).

**Step 07:** Data Transfer
- Compare transmit and receive buffers.
![i3c_sequence](images/i3c_example_verify.png "Data Transfer")

**Step 08:** Close Modules
- Use appropriate close APIs when done.

**Notes for Using Substitute I2C Slave**
- If using an I2C device as slave, only basic I2C functions are supported.
- Advanced I3C features (dynamic addressing, IBI, hot-join) are not available.
- Ensure correct wiring and voltage compatibility

**Extension**
- Multiple slaves can be connected on the same bus, each with a unique address.
