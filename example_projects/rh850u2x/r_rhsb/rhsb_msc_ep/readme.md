# Introduction

This example demonstrates the use of the Renesas High Speed Serial Bus (RHSB) driver in MSC mode on the RH850 MCUs platform. The project exercises both RHSB protocol variants back to back, each in internal loopback: MSC Plus on channel 0 and MSC Standard on channel 1. Internal loopback routes the downstream transmitter straight back into the upstream receiver inside the module, so every payload written downstream is expected to come back unchanged on the upstream path. It is intended as a reference for integrating RHSB communication into embedded applications.

> **Note:** This example is for reference only. Please evaluate thoroughly in your target environment. This example uses RHSB units 0 and 1 in internal loopback. For other configurations, please refer to the FSP User Manual.

---

## Required Resources

### Hardware

- Renesas RH850 U2Bx MCU (e.g., R7F70254xAFABG-C)
- Piggyback Board matching the target MCU
- E2 Debugger

No external wiring, slave device or pin configuration is required, because both channels use internal loopback.

### Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.

---

## FSP Modules Used

| Module Name          | Usage                          | Searchable Keyword |
|----------------------|--------------------------------|--------------------|
| r_rhsb (MSC on RHSB) | RHSB driver in MSC mode        | RHSB               |
| r_ioport             | I/O pin configuration          | IOPORT             |

---

## Main Features Demonstrated

- **Initialization and Configuration**
  Open and start each RHSB instance using `R_RHSB_Open` and `R_RHSB_Start`.

- **Downstream Write**
  Send frames on the downstream path using `R_RHSB_DownstreamWrite`. MSC Plus sends the whole batch in one call; MSC Standard sends one pre-framed element per call.

- **Upstream Read**
  Drain each received frame inside the callback using `R_RHSB_UpstreamRead`, because the upstream receiver holds only one frame at a time.

- **MSC Standard Frame Encoding**
  Build the 12-bit downstream element that carries one 8-bit upstream frame: start bit (0), 8 data bits, even parity over the data bits, 2 stop bits.

- **Completion Monitoring**
  Poll the receive counters and the accumulated event masks. The wait is bounded and aborts early on any upstream error event.

- **Data Validation**
  Compare the received buffer against the transmitted buffer for each channel.

- **RHSB Closure**
  `R_RHSB_Stop` and `R_RHSB_Close` release each instance after its round.

---

## Operation

### Hardware Connections

No external connections are required. Both channels are configured with downstream loopback enabled, so the downstream transmitter is routed internally back into the upstream receiver. If you wish to test with an external slave device, please refer to the FSP User Manual for the correct pin configuration and wiring.

### Module Configuration Notes

This example uses the following RHSB configurations:

**MSC Plus Configuration (`g_rhsb0`, RHSB unit 0):**
- **Protocol Mode:** MSC Plus
- **Downstream Loopback:** Enabled
- **Downstream Mode:** Enabled
- **Upstream Mode:** Enabled
- **Downstream Data Mode:** Triggered
- **Downstream Data Encoding:** Manchester
- **Downstream Frequency Divisor:** Div 16
- **Downstream Data Bits per Frame:** 16
- **Downstream Parity:** Enabled, even
- **Downstream Stop Bits:** 1
- **Upstream Data Encoding:** Manchester
- **Upstream Clock Ratio:** Div 4
- **Upstream Sampling Time:** Div 12
- **Upstream Data Bits per Frame:** 16
- **Upstream Parity:** Enabled, even
- **Upstream Stop Bits:** 1
- **Callback:** `r_rhsb_callback`
- **Interrupt Priority:** 12

**MSC Standard Configuration (`g_rhsb1`, RHSB unit 1):**
- **Protocol Mode:** MSC Standard
- **Downstream Loopback:** Enabled
- **Downstream Mode:** Enabled
- **Upstream Mode:** Enabled
- **Downstream Mode Select:** Triggered
- **Downstream Bit Rate:** Div 8 (encoding 7, required when loopback is enabled)
- **Downstream Passive Length:** 64
- **Downstream Repetition Period Length:** 512
- **Downstream Command Bit Count:** 16
- **Downstream Command Insertion Method:** Immediate
- **Downstream Data Element DFTE0 Number of Data Bits:** 12 (carries one 8-bit upstream frame plus start, parity and 2 stop bits)
- **Upstream Mode Select:** Dedicated
- **Upstream Channel 0 Frame Type:** 8 data bits
- **Upstream Channel 0 Bit Rate:** Div 1 (required when loopback is enabled)
- **Callback:** `r_rhsb_callback`
- **Interrupt Priority:** 12

### Running the Example

1. Flash the project to the RH850 MCUs board
2. The example will automatically run and perform the following sequence:
   - Perform Initialization and Configuration of the MSC Plus instance: Open and start `g_rhsb0`.
   ![r_rhsb_msc_plus_open](images/r_rhsb_msc_plus_open.png "Open MSC Plus")
   - Write to the downstream path: Send 8 payloads from `g_plus_tx` using `R_RHSB_DownstreamWrite`.
   ![r_rhsb_msc_plus_downstream_write](images/r_rhsb_msc_plus_downstream_write.png "MSC Plus Downstream Write")
   - Perform Data Reception: Each looped-back frame is read into `g_plus_rx` using `R_RHSB_UpstreamRead` inside the callback.
   ![r_rhsb_msc_plus_rec_data](images/r_rhsb_msc_plus_rec_data.png "MSC Plus Upstream Read")
   - Close the MSC Plus instance: Stop and close `g_rhsb0` using `R_RHSB_Stop` and `R_RHSB_Close`.
   ![r_rhsb_msc_plus_close](images/r_rhsb_msc_plus_close.png "MSC Plus Close")
   - Perform Initialization and Configuration of the MSC Standard instance: Open and start `g_rhsb1`.
   ![r_rhsb_msc_standard_open](images/r_rhsb_msc_standard_open.png "Open MSC Standard")
   - Write to the downstream path: Send 8 pre-framed 12-bit elements from `g_standard_tx_frames`, one per call.
   ![r_rhsb_msc_standard_downstream_write](images/r_rhsb_msc_standard_downstream_write.png "MSC Standard Downstream Write")
   - Perform Data Reception: Each decoded 8-bit payload is read into `g_standard_rx` inside the callback.
   ![r_rhsb_msc_standard_rec_data](images/r_rhsb_msc_standard_rec_data.png "MSC Standard Upstream Read")
   - Close the MSC Standard instance: Stop and close `g_rhsb1`.
   ![r_rhsb_msc_standard_close](images/r_rhsb_msc_standarrd_close.png "MSC Standard Close")
   - Monitor Completion of Operations: `g_plus_rx` matches `g_plus_tx` and `g_standard_rx` matches `g_standard_tx`, so `g_example_result` is `FSP_SUCCESS`.
   ![r_rhsb_final_result](images/r_rhsb_msc_plus_and_mcs_standard_final_result.png "RHSB Final Result")
3. Inspect `g_example_result`, `g_plus_result`, `g_standard_result`, the event masks and the receive buffers from the debugger.

---

### Callback Functions

- `r_rhsb_callback()`: Shared by both instances. Identifies the instance by the channel number in the callback arguments (channel 0 is MSC Plus, channel 1 is MSC Standard), accumulates the event mask and drains the upstream data on `RHSB_EVENT_UPSTREAM_DATA_RX_COMPLETE`.
