# Introduction

This example demonstrates the use of the Renesas SENT (Single Edge Nibble Transmission) driver on the RH850 MCUs platform. The project showcases communication using the SENT module, including data reception, and validation. It is intended as a reference for integrating SENT communication into embedded applications.

> **Note:** This example is for reference only. Please evaluate thoroughly in your target environment. This example uses channel 0 to receive fast/slow channel message. For other configurations, please refer to the FSP User Manual.

---
## Required Resources

### Hardware

- Renesas RH850 U2A16 MCU (e.g., R7F702300AEBBC-C)
- Piggyback Board: Y-RH850-U2A-516PIN-PB-T1-V1
- E2 Debugger

### Software

* FSP version **v1.1.0** or later.
* e2studio **2026-10.1** or later.
* Compiler **CCRH v2.08.00**.

---

## Sample Application Block Diagram

![SENT Block Diagram](images/sent_block_diagram.png)

## FSP Modules Used

| Module Name  | Usage                                                            | Searchable Keyword |
|--------------|------------------------------------------------------------------|---------------------|
| r_rsent_sent | SENT driver for receive fast/slow channel message                | SENT                |
| r_ioport     | Pin configuration and initialization                             | IOPORT              |
---

## Main Features Demonstrated

- **Fast channel message reception processing**  
   + Initialize RSENT.
   + Configure and read fast channel messages.
   + Start and monitor the reception process.
   + Use callbacks for completion notification.
   + Stop and close the module after completion.

- **Slow channel message reception processing**  
   + Initialize RSENT.
   + Configure and read fast channel messages.
   + Start and monitor the reception process.
   + Use callbacks for completion notification.
   + Stop and close the module after completion.
---

## Operation

### Hardware Connections

For this example, onboard connections are required:

| SENT                   | Hardware Transmit Single Edge Nibble Data          |
|------------------------|----------------------------------------------------|
| SENT0 (CN16_B29)       | Single Edge Nibble Transmission Pin (CN15_A23)     |

### Module Configuration Notes

This example uses the following SENT configurations:

**SENT Channel Configuration:**
- **Channel:** 0
- **Number Of Data Nibble**: 6 Nibbles
- **Serial Message Format**: No Serial Message
- **Frame Check Method**: 	Check Against Next Calibration Pulse

 **Note:**
This example uses **TAUD (Timer Array Unit D)** to **simulate** the signal from a sensor.
When a real sensor is used, the TAUD signal can be replaced by the actual sensor signal.

### Running the Example

1. Flash the project to the RH850 MCUs board
2. Set up hardware connections as described above
3. The example will automatically run and perform the following sequence:
   - Perform fast channel message reception processing
   - Perform slow channel message reception processing
![Receive Data](images/sent_data.png)
---

### Callback Functions
- `sent_callback()`: Handles reception completion
