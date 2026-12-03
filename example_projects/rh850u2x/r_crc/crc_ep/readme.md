# Introduction

This example demonstrates the use of the Renesas CRC (Data CRC Function K) driver on the Renesas RH850 MCUs. The project shows how to calculate a CCITT-16 CRC value using the CRC module. It is intended as a reference for integrating CRC into embedded applications.

> **Note:** This example is for reference only. Please evaluate thoroughly in your target environment. This example uses CRC hardware unit 0 to calculate CRC value. For other configurations, please refer to the FSP User Manual.

---
## Required Resources

### Hardware

- Renesas RH850 U2B10 MCU (e.g., R7F70254xAFABG-C)
* Piggyback Board: Y-RH850-U2B-468PIN-PB-T1-V1
- E2 debugger

### Software

- FSP version **v1.1.0** or later.
- e2studio **2026-10.1** or later.
- Compiler **CCRH v2.08.00**.

---
## FSP Modules Used

| Module Name  | Usage                                                            | Searchable Keyword  |
|--------------|------------------------------------------------------------------|---------------------|
| r_crc        | CRC driver for calculate CRC polynomial CCITT-16                 | CRC                 |
| r_ioport     | Pin configuration and initialization                             | IOPORT              |
---

## Main Features Demonstrated

- **Calculate CRC value with polynomial CCITT 16-bits processing**
> **Note:   ** Data input value is check value that can be used as a weak validator of implementations of the algorithm.
The field contains the checksum obtained when the ASCII values '1' '2' '3' '4' '5' '6' '7' '8' '9'
corresponding to values 31H, 32H, 33H, 34H, 35H, 36H, 37H, 38H, 39H is fed through the specified
algorithm. With the CRC polynomial CCITT-16 the result will be 0x29B1.
---

### Module Configuration Notes

This example uses the following CRC configurations:

##### Configure the CRC module

![CRC Configuration](./images/CRC_Configuration.png)

##### CRC preset used by this example

| Name    | Polynomial | Input data reflect | Output data reflect | XOR    | Initial | Check value |
| ------- | ---------- | ------------------ | ------------------- | ------ | ------- | ----------- |
| CCITT16 | 0x1021     | No                 | No                  | 0x0000 | 0xFFFF  | 0x29B1      |

### Code Execution Flow  

The application demonstrates a simple CRC operation using the CRC driver. The following steps occur during execution:

1. **Initialize CRC drivers**  
   - The CRC instance is opened using `R_CRC_Open()`.

2. **Calculate CRC value**
   - Calculate the CRC value with CRC polynomial CCITT-16 by using `R_CRC_Calculate()`.

3. **Close the CRC driver**  
   - Close the CRC driver by using `R_CRC_Close()`.

## API Usage

The table below lists the CRC API used at the application layer by this example project.

| API Name             | Usage                                                                                |
| ---------------------| -------------------------------------------------------------------------------------|
| R_CRC_Open           | This API is used to initialize the driver.                                           |
| R_CRC_Calculate      | This API is used to Calculate the CCITT-16 CRC value for the input data.             |
| R_CRC_Close          | This API is used to close the driver.                                                |
---


### Running the Example

1. Flash the project to the Renesas RH850 MCUs
2. The example will automatically run and calculate the CRC value with the CCITT-16 polynomial
3. Set a breakpoint after the `R_CRC_Calculate()` call and inspect `crc_calculated_value` in the Expressions view.
4. Check the calculated value (For the correctness of calculated value, please refer the field CHECK in [CRC Setting Table](#table-use-to-refer-for-the-configuration-of-crc))

