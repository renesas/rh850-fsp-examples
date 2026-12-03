# Introduction

This example demonstrates how to use the Renesas PORT (IOPORT) driver on the RH850 U2B platform. When the project is built a pin configuration file is created. The BSP will automatically configure the MCU IO ports accordingly at startup using the same API functions mentioned in this document.

The project showcases IOPORT configuration and illustrates how to use GPIO pins in simple input/output modes, including a blinking LED example
> **Note:** This example is for reference only. Please evaluate it thoroughly in your target environment. This example uses Pin 10 Port 2, Pin 9 Port 2, and Pin 0 Port 11 for a blinking LED. For other configurations, please refer to the FSP User Manual.

---
## Required Resources

### Hardware

- Renesas RH850 U2B MCU board (or compatible hardware)
- Common Main Board for RH850 U2Bx (Y-COMMON-MB-T1-V1)
- Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1 (or equivalent)
- E2 debugger (for flashing and debugging)
- Connect P02_10 to P02_9, and connect P11_0 to a LED.
- Optional: Logic analyzer for debugging IOPORT signals

### Software

- FSP version **v1.1.0** or later.
- e2studio **2026-10.1** or later.
- Compiler **CCRH v2.08.00**.
- Example project: `ioport_ep`

---
## Hardware Connections:

| Pin    | <----> | Pin   | Function         |
| ------ | ------ | ----- | ---------------- |
| P02_10 | <----> | P02_9 | Input <=> Output |
| P11_0  | <----> | Led   | Output           |

---

## FSP Modules Used

| Module Name | Usage                                | Searchable Keyword |
| ----------- | ------------------------------------ | ------------------ |
| r_ioport    | Pin configuration and initialization | IOPORT             |

---

## Main Features Demonstrated

- The I/O port pins operate as general I/O port pins, I/O pins for peripheral modules, interrupt input pins, analog I/O, noise filter I/O, or bus control pins.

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

These values are chosen by taking reference of Renesas RH850 U2B MCUs hardware user manual or by the hardware specification of the ioport used and the actual situation when running the sample application.

1. The I/O port stack is always included by default in the HAL/Common Stacks.

![IOPORT Stack Configuration](./images/IOPORT_configuration.png)

2. Configure the pin 9 port 2 in the Pins tab with the corresponding function.
![Pins Configuration](./images/Pins_configuration1.png)

3. Configure the pin 10 port 2 in the Pins tab with the corresponding function.
![Pins Configuration](./images/Pins_configuration2.png)

4. Configure the pin 0 port 11 in the Pins tab with the corresponding function.
![Pins Configuration](./images/Pins_configuration3.png)

### Code Execution Flow  

The application demonstrates a simple GPIO pin operation using the IOPORT driver. The following steps occur during execution:

1. **Prepare the hardware connection**.
   - Connect the corresponding pins/ports as required.

2. **Initialize PORT drivers**
   - The port instance is opened using `R_IOPORT_Open()`.

3. **Write and read signals through pin configuration**
   - Write a high level to an output pin using `R_IOPORT_PinWrite()` .
   - Read the signal from the pin using `R_IOPORT_PinRead()` .

4. **Configure, enable and disable the noise filter**
   - Configure the noise filter to a pin for ADCK signal using `R_IOPORT_NoiseFilterCfg()`.
   - Enable the noise filter to a pin for ADCK signal using `R_IOPORT_NoiseFilterEnable()`.
   - Disable the noise filter to a pin for ADCK signal using `R_IOPORT_NoiseFilterDisable()`.
5. **Completion**
   - The IOPORT instance is closed with `R_IOPORT_Close()`.

## API Usage

The table below lists the IOPORT API used at the application layer by this example project.

| API Name                    | Usage                                                                         |
| --------------------------- | ----------------------------------------------------------------------------- |
| R_IOPORT_Open               | This API is used to initialize the driver.                                    |
| R_IOPORT_PinWrite           | This API is used to write to a pin.                                           |
| R_IOPORT_PinRead            | This API is used to read to a pin.                                            |
| R_IOPORT_NoiseFilterCfg     | This API is used to configure the noise filter to a pin for a specify signal. |
| R_IOPORT_NoiseFilterEnable  | This API is used to enable the noise filter to a pin for a specify signal.    |
| R_IOPORT_NoiseFilterDisable | This API is used to disable the noise filter to a pin for a specify signal.   |
| R_IOPORT_Close              | This API is used to close the driver.                                         |

---