# Introduction

An Inter-Processor Interrupt (IPI) is a hardware mechanism that enables fast interrupt requests between processor elements (PEs) in a multicore MCU. On the RH850 MCUs, the Inter-Processor Interrupt Register (IPI) provides dedicated channels for inter-PE interrupts, enabling efficient synchronization and communication between cores without relying on software-set interrupt request flags.

This example demonstrates how to use the Renesas Inter-Processor Interrupt (IPI) driver on the RH850 MCUs platform to generate and receive an interrupt event between processor elements (PEs).

The project demonstrates IPI configuration and illustrates how to use the IPI driver to generate and receive interrupt events between cores.

> **Note:** This example is for reference only. Please evaluate it thoroughly in your target environment.
---
## Required Resources

### Hardware

- Renesas RH850 U2B MCU board (or compatible hardware)
- Common Main Board for RH850 U2Bx (Y-COMMON-MB-T1-V1)
- Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1 (or equivalent)
- E2 debugger (for flashing and debugging)

### Software

- FSP version **v1.1.0** or later.
- e2studio **2026-10.1** or later.
- Compiler **CCRH v2.08.00**.
- Example project: `ipi_basic_interrupt_event_ep`

---
## FSP Modules Used

| Module Name | Usage                                | Searchable Keyword |
| ----------- | ------------------------------------ | ------------------ |
| r_ipi    | Request interrupt between cores | IPI             |

---

## Main Features Demonstrated

- Allows one PE to send an interrupt request to another PE.

---

## Operation
---
### Import Example Project

1. Open e2studio.
2. Importing the Example project
3. Generate project content in configuration tool.
4. Build the project.


### Module Configuration Notes

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 U2B MCUs hardware user manual or by the hardware specification of the IPI used and the actual situation when running the sample application.

1. Create Multicore SMP project.
![Project Configuation](./images/project_configuration.png)
![BSP Configuation](./images/bsp_configuration.png)

2. Add the IPI stack for the Core 0 and Core 1 application.
![Add Stack](./images/ipi_add_stack.png)

3. Configure the IPI stack for the Core 0.
![Core 0 IPI Configuration](./images/ipi_core0_configuration.png)

4. Configure the IPI stack for the Core 1.
![Core 1 IPI Configuration](./images/ipi_core1_configuration.png)

### Code Execution Flow  

The application demonstrates a simple IPI interrupt-event operation between Core 0 and Core 1. The following steps occur during execution.

#### Core 0
1. **Initialize the IPI driver on Core 0**.
   - The Core 0 application opens the configured IPI instance using `R_IPI_Open()`.

2. **Generate an IPI event from Core 0**
   - Core 0 generates an event targeted at Core 1 using `R_IPI_EventGenerate()`.
#### Core 1

1. **Initialize the IPI driver on Core 1**.
   - The Core 1 application opens the configured IPI instance using `R_IPI_Open()`.

2. **Wait and receive the IPI event on Core 1**
   - Core 1 waits until the callback indicates that the event has been received.
   - When Core 1 receives the event, the registered callback function is invoked and signals the main loop by setting an internal flag.

## API Usage

The table below lists the IPI API used at the application layer by this example project.

| API Name                    | Usage                                                                         |
| --------------------------- | ----------------------------------------------------------------------------- |
| R_IPI_Open               | Opens the IPI driver instance on the corresponding PE and initializes it for inter-PE interrupt communication.                                    |
| R_IPI_EventGenerate           | Sends an IPI event from the current PE to the configured target PE.                             |
| R_IPI_Close | 	Closes the IPI driver instance when inter-PE interrupt communication is no longer required.|
---