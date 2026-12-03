# RH850/U2x RAA271084 PMIC UART Feature Menu Example

## Introduction

This example demonstrates a UART-driven feature menu for the Renesas RAA271084 PMIC middleware on an RH850/U2x target. The application exposes user-facing PMIC actions through a serial console, including PMIC communication initialization, status and fault reads, selected fault clearing, PMIC state requests, output voltage controls, output pull-down controls, threshold configuration, spread-spectrum configuration, watchdog control, and advanced raw register tools.

The example is intended as reference code. Confirm all PMIC, board, and power-rail behavior in a suitable hardware environment before using the menu on a live system.

## Target Configuration

| Item | Current setting |
| --- | --- |
| MCU family | RH850/U2Bx |
| Target device | `R7F70254xAFABG-C` |
| Board | Custom User Board (Any Device) |
| Active pin configuration | `R7F70254xAFABG-C.pincfg` |
| PMIC device | RAA271084 ASIL-D |
| PMIC middleware instance | `g_pmic0` |
| PMIC device interface instance | `g_pmic_device0` |
| PMIC device driver instance | `g_pmic_raa271084_driver0` (RAA271084 ASIL-D) |
| PMIC middleware callback | `pmic_callback` |
| PMIC transport instance | `g_pmic_spi_transport0` |
| SPI instance | `g_spi0` on MSPI0 (unit 0), channel 0, 1 MHz |
| PMIC timer instance | `g_timer0` on OSTM0, periodic 1 µs |
| PMIC interrupt instance | `g_external_irq0` (r_icu), channel 0, falling edge |
| Console UART instance | `g_uart0` on RLIN3 channel 0 |
| UART terminal setting | 115200 baud, 8 data bits, no parity, 1 stop bit |

## Required Resources

### Hardware

* Renesas RH850 U2B10 468 Pin MCU.
* RAA271084 PMIC Evaluation Board: **RTKA271084DE0000BU**
* E2 debugger or equivalent debug probe.
* USB/UART connection for the serial console.
* External wiring between the MCU-side SPI pins and the corresponding RAA271084 PMIC board SPI signals.
* Common ground between the MCU target, PMIC board, debugger, and UART adapter.

### Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.
* Serial terminal program, for example Tera Term, PuTTY, or an equivalent terminal.

### Reference Documents

* [RAA271084 Datasheet](https://www.renesas.com/en/document/dst/raa271084-datasheet?r=25574111)
* [RTKA271084DE0000BU Evaluation Board Manual](https://www.renesas.com/en/document/mat/rtka271084de0000bu-evaluation-board-manual)

## Device Overview

The **RAA271084 (ASIL-D)** and **RAA271084-B (ASIL-B)** are general-purpose Power Management Integrated Circuits (PMIC) with high voltage front-end, optimized for providing MCU power in automotive applications (e.g., Renesas RH850 U2x MCUs). Key features:

| Feature | Specification |
|---------|---------------|
| **VIN Operating Range** | 2.7V to 42V (Startup: 4.5V to 42V), including cold crank |
| **Switching Frequency** | RAA271084: 440kHz / 2.2MHz selectable with optional pseudo-random spread spectrum; RAA271084-B: 2.2MHz with pseudo-random fixed 4-cycle dwell spread spectrum |
| **DCDC1 (Buck-Boost)** | 5.7V pre-regulator output (VPREREG), with integrated FET drivers (1.0A source / 1.5A sink) |
| **DCDC2 (Buck)** | Resistor programmable, 0.8V to 5.25V output |
| **LDO0 (Always-on)** | 5V, up to 130mA (HVLDO) / 220mA (LVLDO) |
| **LDO1–LDO2** | Programmable 3.3V / 5V, up to 350mA each |
| **LDO3–LDO4** | Programmable 3.3V / 5V, up to 200mA each; configurable as Trackers with short-to-battery/GND & reverse current block |
| **UV/OV Thresholds** | Warning: ±4%, ±6%, ±8%, ±12%; Severe: ±8%, ±10%, ±14% (OTP configurable) |
| **Low IQ Modes** | Power-off Standby: 16µA; DeepSTOP: 160µA; EOT (Engine Off Timer): 25µA |
| **Safety Features** | Windowed QA watchdog (ASIL-D) or basic windowed watchdog via SPI; ERRb pin; VMONB; External core voltage monitor (ASIL-D only); SSPB safety output |
| **Communication** | 4-pin SPI (up to 8 MHz) with optional CRC-8 |
| **Package** | RAA271084: 48-lead SCQFN (7×7mm) or 48-lead LQFP-EP (7×7mm); RAA271084-B: 48-lead SCQFN (7×7mm) |
| **Temperature Range** | -40°C to +125°C (AEC-Q100 Grade 1) |

## Sample Application Block Diagram

![rm_pmic](images/rm_pmic_block_diagram.png "The PMIC Sample Application Source Project")


## Hardware Connections

Connect the MCU pins below to the matching signals on the PMIC board. Connector names and pin headers depend on the PMIC board revision, so use the board manual to map the PMIC-side signal names.

| Function | MCU signal | MCU pin | Connect to PMIC-side signal |
| --- | --- | --- | --- |
| UART TX | `RLIN30TX` | `P02_6` | UART adapter RX |
| UART RX | `RLIN30RX` | `P02_5` | UART adapter TX |
| SPI chip select | `MSPI0CSS0` | `P11_7` | PMIC SPI CS |
| SPI clock | `MSPI0SC` | `P11_5` | PMIC SPI SCK |
| SPI input | `MSPI0SI` | `P11_4` | PMIC SPI SO/MISO |
| SPI output | `MSPI0SO` | `P11_9` | PMIC SPI SI/MOSI |
| PMIC state control | GPIO | `P00_0` | PMIC WAKE2 |
| External interrupt control | `g_external_irq0` (r_icu) | — | PMIC INTB |
| Ground | GND | Board GND | PMIC board GND and UART adapter GND |

The PMIC state-control pin is selected by the application for RH850/U2Bx. If the project is moved to an RH850/U2x Device, review the application pin selection and the board schematic before running state-control commands.

## FSP Modules Used
List all the various modules that are used in this example project. Refer to the FSP User Manual for further details on each module listed below.

| Module | Instance | Purpose |
| --- | --- | --- |
| `rm_pmic` | `g_pmic0` | Public PMIC middleware API used by the application menu. |
| `rm_pmic_device` | `g_pmic_device0` | PMIC device interface layer between `g_pmic0` and the concrete driver. |
| `rm_pmic_raa271084` | `g_pmic_raa271084_driver0` | RAA271084 device implementation (ASIL-D variant). |
| RAA271084 OPT Shadow Config | `g_pmic_raa271084_opt_shadow0` | OPT shadow register table (disabled in this project). |
| `rm_pmic_transport_on_spi` | `g_pmic_spi_transport0` | PMIC transport over SPI. |
| `r_mspi` | `g_spi0` | MSPI0 channel 0 used for PMIC register access. |
| `r_rlin3_uart` | `g_uart0` | UART console (RLIN3 channel 0) for the feature menu. |
| `r_ostm` | `g_timer0` | OSTM0, 1 µs periodic timer used by the PMIC device layer. |
| `r_icu` | `g_external_irq0` | PMIC INTB interrupt input, channel 0, falling edge, callback `rm_pmic_irq_callback`. |

## Module Configuration Notes

This section describes FSP Configurator properties which are important or different than those selected by default.

These values were chosen based on the Renesas RH850 MCU hardware user manual, the RAA271084 hardware specifications, and observed behavior when running the sample application.

### SPI/MSPI Configuration Notes

The PMIC transport uses `g_pmic_spi_transport0` over `g_spi0`.

| Setting | Current value |
| --- | --- |
| SPI peripheral mode | MSPI0 (unit 0), channel 0, master |
| Transfer mode | Transmit and receive (TX/RX), direct access memory mode |
| Bit order | MSB first |
| Clock polarity / idle level | `MSPInSCK` low during idle time |
| Data phase | TX on even edge, RX on odd edge |
| Chip select | Active low, chip select of this channel activated |
| Chip-select behavior / Set up time | 0xa (n × MSPI clock) |
| Chip-select behavior / Hold time | 0xa (n × MSPI clock) |
| Chip-select behavior / Idle time | 0xa (n × MSPI clock) |
| Chip-select behavior / Inter-data time | 0xa (n × MSPI clock) |
| MSPI baud rate | 1 MHz (1000000) |
| Interrupt priority (TX / RX / frame end / error) | Priority 15 |
| SPI callback | `rm_pmic_spi_callback` |
| PMIC SPI transport timeout | 10 ms |
| Safe SPI | Disabled |
| MSPI parity check | Disabled |
| PMIC protocol CRC | Disabled in the current generated PMIC configuration |

If SPI communication fails, check the physical wiring first, then confirm that the PMIC board expects the same SPI mode, clock rate, chip-select polarity, and power state.

### RAA271084 Extended Configuration

| Setting | Description | Value |
|---|---|---|
| General / Device Variant | Selected RAA271084 safety variant | RAA271084 ASIL-D |
| General / Protocol CRC Enable | Append and check CRC-8 on PMIC SPI frames | Disabled |
| Watchdog / Refresh Mode | Watchdog kick method | Basic Windowed Kick |
| Watchdog / Window / Lower Period Limit Tick | The tick period for the lower window limit that detects a kick frequency that is too fast | 10 us |
| Watchdog / Window / Upper Period Limit Tick | The tick period for the upper window limit that detects a kick frequency that is too slow | 10 us |
| Watchdog / Timeout / Error Timeout Tick | Tick period of the watchdog error timeout | 10 us |
| Watchdog / Timeout / Error Timeout Count | Watchdog error timeout count | 0 |
| Watchdog / Challenge-Response / Question Update Mode | Question generation mode | Random Question |
| Watchdog / WDENB Pin Kick / Enable | Kick the watchdog through the WDENB pin | Disabled |
| Watchdog / Fault Response | Error / timeout accumulator response | Ignore / Ignore |
| Watchdog / Accumulator / Clear During Configure | Clear error and timeout accumulators when configuring | Enabled / Enabled |
| COREMON Control | OV/UV warning and severe monitors | All disabled |
| Power / DCDC Frequency / Frequency Configuration Enable | Write DCDC switching frequency (DCDC1/DCDC2 2.2 MHz) | Disabled |
| Power / EOT | Count down timer and engine off timer | Disabled |
| Safety Monitor / ERRB, VMONB, SST, RSTB count check | Safety monitor configuration | Disabled |
| Safety Monitor / Fault Response, Shutdown; Power / Sequencer, LDO Mode | Device registers | Keep device default (not written) |
| Pin config / WDENB | WDENB pin direction | Output |
| Pin config / INTB, RSTB, SSPB mode | Pin operating mode | Mission mode |
| Pin config / WAKE pin control | WAKE pin controlled by the driver | WAKE1 |
| Pin config / VDDIO externally connected | VDDIO supply | Always-powered external supply |
| OPT Shadow Config | Generate raw OPT shadow register entries (all entries, including OPT_VDDIO, are disabled) | Disabled |

### External IRQ (INTB) Configuration Notes

| Setting | Current value |
| --- | --- |
| `g_external_irq0` channel | Channel 0 |
| Trigger | Falling edge |
| Callback | `rm_pmic_irq_callback` |
| Pin interrupt priority | Priority 12 |

### UART and Timer Configuration Notes

| Setting | Current value |
| --- | --- |
| `g_uart0` channel | RLIN3 channel 0 |
| `g_uart0` format | 115200 baud, 8 data bits, no parity, 1 stop bit, LSB first |
| `g_uart0` operation | TX and RX, noise filter disabled, error detection disabled |
| `g_uart0` interrupt priority (TX / RX / error) | Priority 12 |
| `g_uart0` callback | `uart_callback` |
| `g_timer0` channel | OSTM0 |
| `g_timer0` mode | Periodic, interval timer mode, period 1 µs |
| `g_timer0` interrupt priority | Priority 12 |
| `g_timer0` callback | NULL |

### UART Console Setup

Open a serial terminal with:

| Setting | Value |
| --- | --- |
| Baud rate | 115200 |
| Data bits | 8 |
| Parity | None |
| Stop bits | 1 |
| Flow control | None |
| Line ending | CR, LF, or CR+LF accepted by the terminal |

The menu accepts one command key followed by Enter. Use `H` at any time to print the menu again.

## Verifying operation

### Running the Example

1. Import or open the `e2studio` project in e2 studio.
2. Confirm the active target, pin configuration, and generated FSP configuration match the hardware.
3. Build the project.
4. Flash or debug the image on the RH850/U2Bx target.
5. Open the UART terminal at 115200 8N1.
6. Reset or power-cycle the target.
7. Confirm the startup banner is printed.
8. Press `H` to show the menu if needed.
9. Press `1` to initialize PMIC communication before using PMIC-dependent features.

Most PMIC features require the PMIC middleware instance to be opened first. If a feature is selected before initialization, the console asks the user to select command `1`.

### Startup Behavior And Safety

At startup, the application opens the UART console and prints the banner and feature menu. It does not automatically perform PMIC control operations.

The application does not automatically:

* Change PMIC state.
* Start the watchdog.
* Clear PMIC faults.
* Write raw PMIC registers.

The menu requests confirmation before operations that can materially affect the system:

* Watchdog start.
* Low-power or reset-like PMIC state requests.
* Fault clearing.
* Output pull-down changes.
* Threshold changes.
* Spread-spectrum changes.
* Raw register writes.

All feature actions print the selected parameters and the `fsp_err_t` result as either `SUCCESS` or `FAIL, error: FSP_ERR_*`.

### UART Feature Menu

```text
================ PMIC Feature Menu ================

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
[E] Configure spread spectrum

Watchdog:
[F] Configure and start watchdog
[G] Refresh watchdog
[I] Stop watchdog

Advanced:
[J] Register tools

[H] Show menu
[Q] Exit

===================================================
```

### Menu Usage Notes

### General

Use `[1] Initialize PMIC communication` before PMIC operations. This calls the public PMIC open API using the generated instance configuration.

Use `[2] Read PMIC status` to read selected device/status registers such as device ID, revision, power-good status, controller state, and FUSA state.

Use `[3] Read fault status` to read the configured RAA271084 fault-status records.

Use `[4] Clear selected fault record` to clear one selected fault record or all records. This command asks for confirmation before clearing.

### Power State

The Power State commands request state transitions through the public PMIC state API. These commands ask for confirmation before execution.

Use these commands only when the board power tree and connected loads can tolerate the requested state.

### Output Control

Use `[A] Read output voltage settings` to query output-voltage settings for the supported rails.

Use `[B] Set LDO output voltage` to select an LDO rail and voltage. The current source exposes:

```text
Select LDO rail:
[1] LDO1
[2] LDO2
[3] LDO3
[4] LDO4

Select voltage:
[1] 3.3 V
[2] 5.0 V
```

Use `[C] Configure output pull-down` and `[D] Configure voltage threshold` only after confirming the target board and attached load can tolerate the change.

### Clock / EMI

Use `[E] Configure spread spectrum` to select a spread-spectrum algorithm value. The command asks for confirmation before writing the configuration.

### Watchdog

Use `[F] Configure and start watchdog` to enter runtime watchdog lower-window and upper-window counts. The generated watchdog configuration supplies device variant, refresh mode, tick settings, timeout tick, and timeout count. The runtime command supplies:

* lower-window count
* upper-window count
* `enable_wdt = true`

The driver validates the timing relationship. If the generated watchdog configuration is invalid for the selected runtime counts, the command prints a failure such as:

```text
Configure and start watchdog result: FAIL, error: FSP_ERR_INVALID_ARGUMENT
```

Use `[G] Refresh watchdog` only after a watchdog has been configured and started. Refreshing outside the configured window can cause watchdog faults depending on PMIC configuration.

Use `[I] Stop watchdog` to request watchdog stop with `enable_wdt = false`.

### INTB Interrupt Handler

The **INTB** pin of the RAA271084 PMIC is an interrupt output that signals faults to the MCU. When any unmasked fault occurs (UV/OV, OC, TSD, ERRB, VMONB, WDT timeout, etc.), the PMIC asserts INTB low, triggering an **External Interrupt** on the MCU and entering the fault handler menu.

#### Operation Flow
PMIC (fault) ──INTB low──► pmic_callback() ──► Fault Menu

1. PMIC detects a fault → asserts `INTB` low.
2. MCU captures the signal on the GPIO connected to INTB.
3. ISR invokes `pmic_callback()` → sets the `g_intb_fault` flag.
4. Main loop detects the flag → displays the **Fault Handler Menu** on UART console.

#### Menu Options

- **`1` – Get fault status**
  Reads the 9 fault status registers `FAULT_STATUS_1` → `FAULT_STATUS_9` (`0x100` – `0x108`) to identify the fault source (which rail's UV/OV, OC, TSD, WDT, ERRB, VMONB, etc.) and prints the decoded result to UART [1].

- **`2` – Clear fault status**
  Writes `0` to the `*_FAULT_RECORD` bits (**RW0C** – Read/Write-0-to-Clear type) to clear the fault records [1]. If the physical fault has been resolved, `INTB` automatically returns high and the system goes back to the main menu.

- **`3` – Restart PMIC**
  Executes the state transition sequence `ACTIVE → PMIC_OFF → ACTIVE` to fully reset the PMIC [1]. Used for severe faults (Case 3) that put the PMIC into the **FAULTED state**, which cannot be recovered by simply clearing fault records.

#### Notes
- If the physical fault persists (e.g., short circuit), clearing the fault has no effect — the `*_FAULT_RECORD` bit re-asserts immediately and INTB remains low.

### Advanced Register Tools

Use `[J] Register tools` to open the advanced register submenu:

```text
Advanced Register Tools:
[1] Read register
[2] Write register
[B] Back
```

Register read asks for a PMIC register address from `0x000` to `0x3D0`.

Register write asks for address and byte value, then requires confirmation before calling the public raw write API. Raw register writes can alter PMIC behavior immediately. Use this only when the target register, mask, reset value, and side effects are understood.

## Public PMIC APIs Used

The application uses feature-level handlers internally, but the PMIC middleware access goes through public APIs:

| API | Used by menu feature |
| --- | --- |
| `RM_PMIC_Open` | Initialize PMIC communication |
| `RM_PMIC_Close` | Exit and close PMIC communication |
| `RM_PMIC_Read` | Status reads and register read tool |
| `RM_PMIC_Write` | Register write tool |
| `RM_PMIC_FaultStatusGet` | Read fault status |
| `RM_PMIC_FaultClear` | Clear selected or all fault records |
| `RM_PMIC_StateSet` | PMIC state requests |
| `RM_PMIC_OutputVoltageGet` | Read output voltage settings |
| `RM_PMIC_OutputVoltageSet` | Set LDO output voltage |
| `RM_PMIC_ThresholdSet` | Configure voltage threshold |
| `RM_PMIC_OutputPullDownSet` | Configure output pull-down |
| `RM_PMIC_SpreadSpectrumSet` | Configure spread spectrum |
| `RM_PMIC_WdtConfigure` | Configure/start/stop watchdog |
| `RM_PMIC_WdtRefresh` | Refresh watchdog |

## Example Console Output

Startup banner:

![rm_pmic](images/rm_pmic_startup_banner.png "Startup banner")


Initialize PMIC communication before PMIC operations:

![rm_pmic](images/rm_pmic_init.png "Initialize")


Read PMIC status:

![rm_pmic](images/rm_get_status.png "Read PMIC status")


Read fault status:

![rm_pmic](images/rm_get_fault_status.png "Read fault status")


Clear all fault record:

![rm_pmic](images/rm_clear_fault.png "Clear all fault record")


Read output voltage settings:

![rm_pmic](images/rm_get_vout.png "Read output voltage")


Set LDO output voltage:

![rm_pmic](images/rm_set_vout.png "Set LDO output voltage")
