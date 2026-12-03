# RH850/U2x RAA271082 PMIC UART Feature Menu Example

## Introduction

This example demonstrates the PMIC middleware sample application for the Renesas RH850 MCU using the RAA271082 automotive PMIC.

**Note**: This software is provided for reference purposes only, and Renesas Electronics Corporation does not guarantee its operation. Please use this after carrying out a thorough evaluation in a suitable environment.

## Target Configuration

| Item | Current setting |
| --- | --- |
| MCU family | RH850/U2Bx |
| Target device | `R7F70254xAFABG-C` (RH850/U2B10, 468-pin BGA) |
| Active pin configuration | `R7F70254xAFABG-C.pincfg` |
| PMIC device | RAA271082 ASIL-D |
| PMIC middleware instance | `g_pmic0` |
| PMIC device instance | `g_pmic_device0` / `g_pmic_raa271082_driver0` |
| PMIC transport instance | `g_pmic_i2c_transport0` |
| I2C instance | `g_i2c1` on IIC_MASTER channel 1 (RIIC1) |
| Console UART instance | `g_uart0` on RLIN3 UART channel 0 (RLIN30) |
| PMIC interrupt instance | `g_external_irq0` on IRQ3 |
| UART terminal setting | 9600 baud, 8 data bits, no parity, 1 stop bit |

## Required Resources

To build and run the Power Management Integrated Circuit (PMIC) example project for **RAA271082**, the following resources are needed.

### Hardware

* Renesas RH850 U2B10 468 Pin MCU (R7F70254xAFABG-C).
* RAA271082 PMIC Evaluation Board: **RTKA271082DE0000BU**
* E2 debugger or equivalent debug probe.
* USB/UART connection for the serial console.
* External wiring between the MCU-side I2C pins and the corresponding RAA271082 PMIC board I2C signals.
* Common ground between the MCU target, PMIC board, debugger, and UART adapter.

### Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.
* Serial terminal program, for example Tera Term, PuTTY, or an equivalent terminal.

### Reference Documents

* [RAA271082 Datasheet](https://www.renesas.com/en/document/dst/raa271082-datasheet?r=2565546)
* [RTKA271082DE0000BU Evaluation Board Manual](https://www.renesas.com/en/document/mat/rtka271082de0000bu-evaluation-board-manual)


## Device Overview

The **RAA271082** is a versatile multi-rail Automotive PMIC designed using an ASIL-D ISO-26262 development process, intended to meet ASIL-B device metrics. Key features:

| Feature | Specification |
|---------|---------------|
| **VIN Operating Range** | 4.0V to 42V (Start: 4.5V to 42V) |
| **Switching Frequency** | 2.2 MHz with optional spread spectrum |
| **Buck1 Output** | 2.8V to 5.05V, up to 1A |
| **Buck2/Buck3 Output** | 0.85V to 3.3V, up to 1A each |
| **LDO4 Output** | 2.7V to 3.4V, up to 300mA |
| **UV/OV Thresholds** | ±4%, ±6%, ±8%, ±12% (OTP configurable) |
| **Communication** | I2C (default address 0x4D, alt 0x4E) |
| **Package** | 24-lead 4mm×4mm SCQFN |
| **Temperature Range** | -40°C to +125°C (AEC-Q100 Grade 1) |

## Sample Application Block Diagram

![rm_pmic](images/rm_pmic_block_diagram.png "The PMIC Sample Application Source Project")


### Hardware Connections

To run this project, connect the RH850/U2B10 target board, an E2 debugger, a USB/UART adapter, and the RAA271082 PMIC evaluation board (**RTKA271082DE0000BU**) as shown below.

Hardware connection:
![rm_pmic](images/rm_pmic_manual_control.png "PMIC manual control")


| Function | MCU signal | MCU pin | Connect to PMIC-side signal |
| --- | --- | --- | --- |
| UART TX | `RLIN30TX` | `P02_6` | UART adapter RX |
| UART RX | `RLIN30RX` | `P02_5` | UART adapter TX |
| I2C clock | `RIIC1SCL` (N-ch open drain) | `P00_6` | PMIC I2C SCK |
| I2C data | `RIIC1SDA` (N-ch open drain) | `P00_7` | PMIC I2C SDA |
| Standby state control | GPIO (input mode) | `P00_0` | PMIC state-control input J5_P16 |
| Reset state control | GPIO (output mode, initial low) | `P00_1` | PMIC state-control input J5_P20 |
| External interrupt control | `IRQ3` / `g_external_irq0` | `P00_3` | PMIC GPIO |
| Ground | GND | Board GND | PMIC board GND and UART adapter GND |

> **Note on EN pin levels**:
> - **EN ≤ 0.4V**: Shutdown state, all faults cleared
> - **EN = 1.2V (typ)**: Standby state - allows I2C configuration of voltage/threshold
> - **EN ≥ 1.85V**: Buck1 ON state, all outputs enabled (if EN_LV is high)

> **Jumper connect**:
> - For manual control of EN, install a jumper on J2 and ensure that J1 jumper is not installed. When a jumper is installed on J2, the PMIC standby output pin can control either the Standby or Non-Standby state.
> - For EN_LV, install a jumper on J3 and ensure that J6 jumper is not installed. The J3 upper position connects EN_LV to the BYP supply and enables the outputs.

The PMIC state-control pin is selected by the application for RH850/U2Bx. If the project is moved to an RH850/U2x Device, review the application pin selection and the board schematic before running state-control commands.

## FSP Modules Used

List all the various modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

| Module | Instance | Purpose |
|---|---|---|
| `rm_pmic` | `g_pmic0` | Public PMIC middleware API used by the application menu. |
| `rm_pmic_raa271082` | `g_pmic_device0` / `g_pmic_raa271082_driver0` | RAA271082 device implementation. |
| `rm_pmic_transport_on_i2c` | `g_pmic_i2c_transport0` | PMIC transport over I2C (timeout 10 ms). |
| `r_iic_master` | `g_i2c1` | RIIC channel 1, used for register read/write communication over I2C (default **slave address 0x4D**). |
| `r_ostm` | `g_timer0` | OSTM unit 0, periodic mode, 1000 us period. Used by the PMIC device layer. |
| `r_rlin3_uart` | `g_uart0` | RLIN3 channel 0 UART console for the feature menu. |
| `r_icu` | `g_external_irq0` | IRQ channel 3 on `P00_3`. Optional PMIC interrupt input path, if connected by the board. |

## Module Configuration Notes

This section describes FSP Configurator properties which are important or different than those selected by default.

These values are chosen by taking reference of Renesas RH850 MCU hardware user manual or by the hardware specification of the PMIC used (RAA271082) and the actual situation when running the sample application.

### IIC Master Configuration Notes

The PMIC transport uses `g_pmic_i2c_transport0` over `g_i2c1`.

| Setting | Current value |
| --- | --- |
| Common / IIC peripheral mode | Master |
| Module / Channel | 1 |
| Module / Address mode | 7-bit |
| Module / Transfer rate | Standard-mode (100 kHz) |
| Module / Digital noise filter stage select | 3-stage filter |
| Module / Rise time | 120 ns |
| Module / Fall time | 120 ns |
| Module / Duty cycle | 50% |
| Module / Slave address | `0x4D` |
| Module / Timeout mode | Short Mode |
| Module / Timeout during SCL low | Enabled |
| Module / Timeout during SCL high | Enabled |
| Module / Callback | `rm_pmic_i2c_callback` |
| Module / Interrupt priority | Priority 12 |


### RAA271082 Extended Configuration

| Setting | Description | Value |
|---|---|---|
| Sequence Configuration / Power Sequence Order | Power sequence order (Startup/Shutdown)| Buck2->Buck3->LDO4(Shutdown: LDO4->Buck3->Buck2) |
| Sequence Configuration / tOn delay | Turn-on delay between outputs| 0 ms |
| Sequence Configuration / tOff delay | Turn-off delay between outputs| 0 ms |
| Sequence Configuration / Voltage sequence reset | Reset of voltage sequence | Disable |
| WDT Configuration / Fast fault shutdown | Enable shutdown on WDT too-fast fault| Enable |
| WDT Configuration / Slow fault shutdown | Enable shutdown on WDT too-slow fault| Enable |
| WDT Configuration / Restart fault shutdown | Enable shutdown on WDT restart fault| Enable |
| WDT Configuration / Kick select mode | WDT kick mode (GPIO falling/rising or I2C)| GPIO falling edge |
| WDT Configuration / timing fast kick mode | Fast-window tick unit| 10 us tick |
| WDT Configuration / timing slow kick mode | Slow-window tick unit| 100 ms tick |
| WDT Configuration / Shutdown mode | Outputs shut down on WDT fault | All outputs |
| WDT Configuration / Lock parameter config | Lock WWDT parameters | Disable |
| RSTB Configuration / Fast fault reset | RSTB asserted on WDT too-fast fault | Enable |
| RSTB Configuration / Slow fault reset | RSTB asserted on WDT too-slow fault | Disable |
| RSTB Configuration / Restart fault reset | RSTB asserted on WDT restart fault | Disable |
| GPIO Configuration / Fault GPIO Enable | GPIO fault detection bitmask (24 bits)| check all 24 bits |

### UART Console Setup

Open a serial terminal with:

| Setting | Value |
| --- | --- |
| Baud rate | 9600 |
| Data bits | 8 |
| Parity | None |
| Stop bits | 1 |
| Flow control | None |
| Line ending | CR, LF, or CR+LF accepted by the terminal |

The menu accepts one command key followed by Enter. Use `H` at any time to print the menu again.

## Verifying operation

### Running the Example

1. Flash the project to the RH850/U2Bx target board.
2. Open a serial terminal on your PC at **9600** baud, 8N1.
3. Reset or power-cycle the board.
4. The console will display the startup banner and feature menu.
5. Enter menu commands (one key + Enter) to exercise the PMIC features listed in [Console Menu Overview](#console-menu-overview).

### Console Menu Overview

The interactive menu console exposes the following RAA271082 features:

| Group | Key | Function |
|---|---|---|
| General | `1` | Initialize PMIC communication |
| General | `2` | Read PMIC status |
| General | `3` | Read fault status |
| General | `4` | Clear selected fault record |
| Power State | `5` | Enter STANDBY state (EN = 1.2V) |
| Power State | `6` | Exit STANDBY (return to active operation) |
| Power State | `7` | Reset PMIC (toggle EN low->high) |
| Output Control | `A` | Read output voltage settings |
| Output Control | `B` | Set output voltage (requires Standby) |
| Output Control | `C` | Configure output pull-down (VOUT2/3/4) |
| Output Control | `D` | Configure UV/OV threshold (requires Standby) |
| Clock / EMI | `E` | Configure spread spectrum |
| Pin Configuration | `K` | Configure GPIO pin mode |
| Pin Configuration | `L` | Configure RSTB pin mode |
| Watchdog | `F` | Configure and start WWDT |
| Watchdog | `G` | Refresh WWDT (I2C kick, value 0x2A) |
| Watchdog | `I` | Stop WWDT |
| Advanced | `J` | Register tools (raw read/write) |
| - | `H` | Show menu |
| - | `Q` | Exit |

![rm_pmic](images/rm_pmic_output.png "The PMIC Sample Application Source Project")

### Output Voltage Change Procedure

To change output voltage settings, the device must be in **Standby state** (see the RAA271082 Datasheet):

1. Set EN pin to 1.2V (Standby state) via menu **[5]**
2. Use menu **[B]** to select new voltage for desired rail
3. Driver writes new value to `VOUTx_VOLTAGE_OPT` register
4. Driver performs CRC recalculation automatically
5. Exit Standby via menu **[6]** (EN back to ≥1.85V)
6. Wait for the soft-start of the three buck regulators and the LDO to complete

> **Note:** The RAA271082 startup time depends on the initialization and BIST time, the selected output sequence, the programmed inter-rail startup delay, and the soft-start ramp of each output rail.  
>  
> The device is a **3-buck + 1-LDO PMIC**. On initial power-up, the initialization and BIST time is approximately **1 ms**. The startup delay between rails is programmable to **0, 0.5, 1, 2, 4, 8, 16, or 32 ms**, and the delay controls only when each rail starts, not its actual rise time.  
>  
> For the default soft-start option, the typical ramp times are **1.20 ms for Buck1**, **1.20 ms for Buck2**, **0.82 ms for Buck3**, and **1.55 ms for LDO4**. With four outputs, there are three inter-rail startup delays, so an example worst-case startup estimate with the maximum 32 ms delay is:  
>  
> `Total startup time ≈ 1 ms + (3 × 32 ms) + 1.20 ms + 1.20 ms + 0.82 ms + 1.55 ms ≈ 101.77 ms`  


### Voltage Options Reference

Values below are taken from the RAA271082 Datasheet.

| Rail | Range | Levels | Default |
|---|---|---|---|
| **Buck1** (Rail1) | 2.80V – 5.05V | 19 | 3.60V |
| **Buck2** (Rail2) | 0.85V – 3.30V | 34 | 1.80V |
| **Buck3** (Rail3) | 0.85V – 3.30V | 34 | 1.20V |
| **LDO4** (Rail4) | 2.70V – 3.40V | 13 | 3.30V |

### Threshold Options Reference

| Threshold Code | UV Threshold | OV Threshold |
|---|---|---|
| 0 | -4% | +4% |
| 1 | -6% | +6% |
| 2 | -8% (default) | +8% (default) |
| 3 | -12% | +12% |

> **Buck1 Severe UV/OV** are fixed at **-20% / +20%** and cannot be changed.

### Fault Status Reference

| Register | Address | Description |
|---|---|---|
| **FAULT_STATUS_1** | 0x80 | Buck1 faults: OT, Severe UV/OV, NOC, OC1/OC2, OV, UV |
| **FAULT_STATUS_2** | 0x81 | Buck2 + Buck3 faults: NOC, OC, OV, UV |
| **FAULT_STATUS_3** | 0x82 | LDO4 faults + BIST_FAIL |
| **FAULT_STATUS_4** | 0x83 | WDT (FAST/SLOW/RESTART), CRC, SEQ, VDAC faults |

### Example Output

The UART output below is a **format example** based on the current example flow. It is provided to illustrate the log layout and should not be treated as a fixed validation dump for every hardware setup.

Startup banner:

```
============================================================
 Renesas RH850/U2x PMIC Feature Console
============================================================
 PMIC device      : RAA271082 Automotive PMIC, ASIL-B
 PMIC instance    : g_pmic0
 Device instance  : g_pmic_device0
 Transport        : g_pmic_i2c_transport0 over I2C, 100 kHz
 Outputs          : Buck1, Buck2, Buck3, LDO4
 Console UART     : g_uart0, 9600 baud, 8N1
------------------------------------------------------------
 Startup policy   : No PMIC API is called until a menu command is selected.
 Safety policy    : No state change, watchdog start, fault clear, or raw
                    register write is performed automatically at startup.
 Confirmation     : Required before standby/reset, watchdog start,
                    fault clear, pull-down, threshold, spread-spectrum,
                    and raw write operations.
 Note             : Output voltage and threshold changes require Standby state
                    (EN ~1.2V), per RAA271082 datasheet.
 Result format    : SUCCESS, or FAIL with an FSP_ERR_* reason.
 Input format     : Enter one menu key, then press Enter. Use H to show menu.
============================================================
```