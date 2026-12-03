# RH850/U2Cx RAA271081 PMIC UART Feature Menu Example

## Introduction

This example ports the RAA271084 UART feature menu to the RAA271081 PMIC driver. A serial terminal sends menu commands to the application, which calls the public `RM_PMIC_*` APIs. The menu covers communication startup, status and fault reads, fault clearing, state requests, LDO voltage and pull-down settings, threshold settings, watchdog control, and raw register access.

RAA271081 shares a device family with RAA271084, but its available features and electrical ratings are not identical. This README describes the RAA271081 application and the generated configuration in this project. In particular, option `E` shows the fixed spread-spectrum behavior of 81; it does not write a spread-spectrum setting.

## Target Configuration

| Item | Current setting |
| --- | --- |
| MCU | RH850/U2C8, `R7F702600AFABB-C` |
| Active pin configuration | `R7F702600AFABB-C.pincfg` |
| PMIC device | RAA271081 ASIL-D |
| PMIC middleware instance | `g_pmic0` |
| PMIC device instance | `g_pmic_device0` / `g_pmic_raa271081_driver0` |
| PMIC transport instance | `g_pmic_protocol_transport0` |
| SPI instance | `g_spi0`, MSPI0 channel 0, 1 MHz requested baud |
| Console UART instance | `g_uart0`, RLIN30 channel 0, 115200 baud, 8N1 |

## Required Resources

### Hardware

- RH850/U2C8 target with the selected pin configuration.
- RAA271081 PMIC hardware, its specified supply, and the appropriate board wiring. A RAA271084 board may be used for limited shared-silicon bring-up, but it cannot validate all 81-specific behavior.
- E2 debugger or equivalent probe.
- USB/UART adapter connected to the configured RLIN30 pins.
- SPI connections and a common ground between the MCU target, PMIC board, and UART adapter.

Check the target and PMIC board schematics before applying power or changing rail settings. The application does not supply power to the PMIC.

### Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.
* A serial terminal such as Tera Term or PuTTY.

### Reference Documents

- RAA271081 datasheet and register map.
- RH850/U2Cx hardware manual and the target board schematic.
- PMIC board documentation for supply, SPI, state-control, and INTB wiring.

## Device Overview

The RAA271081 is an ASIL-D automotive PMIC for RH850/U2x class MCUs. The following device values come from the RAA271081 datasheet supplied with the PMIC module; they must not be copied from the 84 evaluation-board documentation.

| Feature | RAA271081 |
| --- | --- |
| Input range | Startup: 4.5 V to 42 V; operation after startup: 2.7 V to 42 V |
| DCDC1 | Buck-boost pre-regulator, nominal 5.7 V |
| DCDC2 | Buck controller, resistor-programmable 0.8 V to 5.25 V |
| Switching frequency | Fixed 2.2 MHz with pseudo-random spread spectrum |
| LDO0 | Always-on 5 V supply |
| LDO1/LDO2 | 3.3 V or 5 V, up to 250 mA each |
| LDO3/LDO4 | 3.3 V or 5 V, up to 150 mA each; tracker mode available |
| Safety functions | Windowed/Q&A watchdog, ERRB, VMONB, COREMON, INTB, SSPB, BIST |
| SPI | Four-wire interface, optional CRC-8 |

## Sample Application Block Diagram

```text
Serial terminal <--> RLIN30 UART (g_uart0) <--> pmic_main.c
                                              |
                                              v
                                       rm_pmic (g_pmic0)
                                              |
                                              v
                                 RAA271081 device implementation
                                              |
                                              v
                              PMIC SPI transport --> MSPI0 --> PMIC
                                              ^
                                  OSTM timer and optional INTB IRQ
```

All PMIC operations in the menu go through the public middleware API. The application does not call family-layer functions directly.

## Hardware Connections

The MCU assignments below are taken from this project's active `configuration.xml` pin configuration and `pmic_main.c`. Map the PMIC-side connector pins using the actual board schematic.

| Function | MCU signal | MCU pin | External connection |
| --- | --- | --- | --- |
| UART TX | `RLIN30TX` | `P04_1` | UART adapter RX |
| UART RX | `RLIN30RX` | `P04_2` | UART adapter TX |
| SPI chip select | `MSPI0CSS0_B` | `P06_9` | PMIC SPI CS |
| SPI clock | `MSPI0SC` | `P06_6` | PMIC SPI SCK |
| SPI input | `MSPI0SI` | `P06_5` | PMIC SPI SO/MISO |
| SPI output | `MSPI0SO` | `P06_7` | PMIC SPI SI/MOSI |
| PMIC state control | Application-selected GPIO | `P06_0` | PMIC state-control input, if wired |
| PMIC interrupt | `IRQ0` / `g_external_irq0` | Confirm on target board | PMIC INTB, if wired |
| Ground | GND | Target GND | PMIC and UART adapter GND |

The application selects `P06_0` on RH850/U2Cx. Confirm its GPIO setup and the physical state-control connection before using state commands. The project contains an `IRQ0` instance, but the INTB path also requires the corresponding board wiring.

## FSP Modules Used

| Module | Instance | Purpose |
| --- | --- | --- |
| `rm_pmic` | `g_pmic0` | Public PMIC middleware API |
| `rm_pmic_raa271081` | `g_pmic_device0` / `g_pmic_raa271081_driver0` | 81 device implementation |
| `rm_pmic_transport_on_spi` | `g_pmic_protocol_transport0` | PMIC SPI framing and transport |
| `r_mspi` | `g_spi0` | MSPI0 peripheral |
| `r_rlin3_uart` | `g_uart0` | UART console |
| `r_ostm` | `g_timer0` | PMIC timing support |
| `r_icu` | `g_external_irq0` | Optional INTB interrupt path |

## Module Configuration Notes

### SPI/MSPI Configuration Notes

| Setting | Current value |
| --- | --- |
| MSPI channel | Unit 0, channel 0, master |
| Transfer mode | Transmit and receive |
| Bit order | MSB first |
| Clock idle level | Low |
| Requested MSPI baud rate | 1 MHz |
| PMIC transport timeout | 10 ms |
| PMIC CRC | Disabled |
| MSPI safe SPI | Disabled |
| MSPI parity check | Disabled |

If register access fails, check the PMIC supply, common ground, CS/SCK/MOSI/MISO wiring, SPI mode, and the PMIC's current state before changing driver settings.

### RAA271081 Extended Configuration

The generated device selection is RAA271081 ASIL-D. The device configuration also provides watchdog refresh mode, tick selections, timeout count, and optional register configuration. Option `F` supplies runtime lower- and upper-window counts; the driver validates them against the generated settings.

The 84 example's selectable switching-frequency and spread-spectrum settings are not ported as writable 81 settings. Option `E` prints the 81 behavior without issuing a PMIC write.

### UART Console Setup

Open the serial terminal with **115200 baud, 8 data bits, no parity, 1 stop bit, and no flow control**. CR, LF, or CR+LF is accepted as a line ending. Enter one menu key followed by Enter; `H` prints the menu again.

The generated configuration binds `uart_callback` and `pmic_callback`. If the banner does not appear on a different board, confirm the COM port and `P04_1`/`P04_2` wiring, that execution reaches `pmic_menu_run()`, and that `R_RLIN3_UART_Open()` succeeds.

## Verifying Operation

### Running the Example

1. Import the `e2studio` project.
2. Confirm the MCU, active pin configuration, UART, SPI, PMIC supply, and board wiring.
3. Build and load the project using the configured debugger.
4. Open the serial terminal at 115200 8N1 and reset the MCU.
5. Confirm the RAA271081 startup banner and menu appear.
6. Press `1` and Enter to initialize PMIC communication before using PMIC-dependent commands.

### Startup Behavior and Safety

At startup, the application opens the UART and prints the banner and menu. It does not automatically open PMIC communication, change PMIC state, start the watchdog, clear faults, or write PMIC registers.

The menu asks for confirmation before operations that can change system behavior, including fault clearing, power-state transitions, output pull-down, threshold changes, watchdog start, and raw register writes. The PMIC power tree and connected loads must be suitable for each requested operation.

### UART Feature Menu

```text
General:
[1] Initialize PMIC communication
[2] Read PMIC status
[3] Read fault status
[4] Clear selected fault record

Power State:
[5] Enter ACTIVE state
[6] Enter DEEPSTOP low-power state
[7] Enter PSTBY low-power state
[8] Enter EOT state
[9] Restart PMIC to ACTIVE state

Output Control:
[A] Read output voltage settings
[B] Set LDO output voltage
[C] Configure output pull-down
[D] Configure voltage threshold

Clock / EMI:
[E] Show fixed spread spectrum

Watchdog:
[F] Configure and start watchdog
[G] Refresh watchdog
[I] Stop watchdog

Advanced:
[J] Register tools

[H] Show menu
[Q] Exit
```

### Menu Usage Notes

#### General

Use `[1]` to call `RM_PMIC_Open` with the generated 81 configuration. Subsequent PMIC commands require a successful open. `[2]` reads device and status registers, including power-good information. `[3]` reads the configured fault records. `[4]` clears a selected record or all records after confirmation.

#### Power State

Commands `[5]` through `[9]` request PMIC state changes. Verify the board power tree before using them. A `PMIC_OFF` request may disable SPI, so a power cycle can be required before further communication. The menu text for `[9]` should not be treated as a guarantee that the code can recover from `PMIC_OFF` without external power control.

#### Output Control

`[A]` queries output-voltage settings. `[B]` selects LDO1, LDO2, LDO3, or LDO4 and requests either 3.3 V or 5 V. LDO3/4 may be configured as trackers on the hardware; check the current mode before requesting a voltage. `[C]` changes output pull-down and `[D]` changes a voltage threshold after confirmation.

#### Clock / EMI

`[E]` displays the fixed RAA271081 switching and spread-spectrum description. It performs no runtime register write.

#### Watchdog

`[F]` accepts lower- and upper-window counts and requests watchdog enable. The remaining watchdog mode and timing fields come from the generated configuration. `[G]` refreshes the running watchdog; refreshing outside its valid window can cause a fault. `[I]` requests watchdog stop.

#### INTB Interrupt Handler

When the optional PMIC INTB path is connected and an interrupt arrives, `pmic_callback()` sets a flag and the main loop shows a fault menu:

```text
[1] Get fault status
[2] Clear fault status
[3] Restart PMIC
```

The status command reads the fault records. Clear only after resolving the physical fault; otherwise a record may immediately reassert. A PMIC restart path can interrupt SPI and board power and may require external recovery.

#### Advanced Register Tools

`[J]` opens the register tools to read or write a PMIC register. Raw writes request confirmation and can change PMIC behavior immediately. Use the RAA271081 register map to check address validity, access type, reserved bits, and side effects.

## Public PMIC APIs Used

| API | Menu feature |
| --- | --- |
| `RM_PMIC_Open`, `RM_PMIC_Close` | Communication initialization and exit |
| `RM_PMIC_Read`, `RM_PMIC_Write` | Status and raw register tools |
| `RM_PMIC_FaultStatusGet`, `RM_PMIC_FaultClear` | Fault inspection and clearing |
| `RM_PMIC_StateSet` | State requests |
| `RM_PMIC_OutputVoltageGet`, `RM_PMIC_OutputVoltageSet` | Output-voltage controls |
| `RM_PMIC_OutputPullDownSet`, `RM_PMIC_ThresholdSet` | Output and threshold controls |
| `RM_PMIC_WdtConfigure`, `RM_PMIC_WdtRefresh` | Watchdog controls |

## Example Console Output

The banner identifies `RAA271081 ASIL-D`, `g_pmic0`, and `g_uart0`. After selecting `[1]`, the menu prints the `RM_PMIC_Open` result. Status and fault commands print their data or a named `FSP_ERR_*` failure. The exact register values depend on the PMIC board state.

The images below are copied unchanged from the RAA271084 source example. They illustrate the source menu and board setup only. Labels, pin connections, SPI speed, feature choices, and displayed values in these images are **not** the RAA271081 project configuration. Use the 81 tables and application source above for this project.

### Reference Architecture and Wiring (RAA271084)

![RAA271084 source application block diagram](images/rm_pmic_block_diagram.png)

### Reference Console Screenshots (RAA271084)

![RAA271084 source startup banner](images/rm_pmic_startup_banner.png)

![RAA271084 source PMIC initialization](images/rm_pmic_init.png)

![RAA271084 source status read](images/rm_get_status.png)

![RAA271084 source fault status read](images/rm_get_fault_status.png)

![RAA271084 source fault clear](images/rm_clear_fault.png)

![RAA271084 source output voltage read](images/rm_get_vout.png)

![RAA271084 source output voltage setting](images/rm_set_vout.png)

![RAA271084 source example output](images/rm_pmic_output.png)
