# Introduction

This example demonstrates the use of the Renesas RTCA (Real-Time Clock) driver on Renesas RH850 U2Ax microcontroller. The project initializes the RTC module and allows the user to set and retrieve the RTC calendar time. It is intended as a reference for integrating RTCA into embedded applications.

> **Note:** This example is for reference only. Please evaluate it thoroughly in your target environment. This example uses Frequency selection mode. For other configurations, please refer to the FSP User Manual.

---
## Required Resources

### Hardware

- Renesas RH850 U2Ax MCUs (R7F702300BEBBC-C)
- Piggyback Board: Y-RH850-U2A-516PIN-PB-T1-V1.
- Main board: Y-COMMON-MB-T1-V1 (optional).
- E2 debugger or Jlink debugger (for flashing and debugging)

### Software

- FSP version v1.1.0 or later.
- e2studio 2026-10.1 or later.
- Compiler CCRH V2.08.00
- Example project: rtca_ep

---

## FSP Modules Used

| Module Name   | Usage                                                                                  | Searchable Keyword |
|---------------|----------------------------------------------------------------------------------------|--------------------|
| r_rtca        | RTCA driver for set and get RTC Calendar time                                          | RTCA

---

## Main Features Demonstrated

- **Frequency selection mode:**
  * Demonstrates the selection of the count clock at Frequency selection mode.
  * Operates in 24-hour format.
  * Initialize RTC.
  * Set the calendar time.
  * Get the calendar time.
---

## Operation

### Hardware Connections

None.

### Module Configuration Notes

This example uses the following RTCA configurations:

**RTCA Configuration:**
- **Operating Mode:** Frequency selection mode
- **Format hours:** 24 hour
- **One Hz pulse output:** Disables
- **One second interrupt request generation:** Disables
- **Automatic Adjustment Period:** 20 Seconds
- **Error Adjustment Value:** 0
- **Adjustment Type (Plus-Minus):** 0

### Running the Example

1. Import project to E2Studio.

2. Configure the RTCA stack as shown in the figure below.
  ![Project Configuration](images/rtca_example_project_configuration_1.png "Project Configuration")

3. Build project.
  ![Build project](images/rtca_example_build_project_1.png "Build project")

4. Flash the project to the U2A16 board.

5. Reset or power-cycle the board.

6. Start the example.

7. Set the calendar time.

  ![RTCA Set](images/rtca_example_result_project_1.png "Set calendar")

8. Get the correct calendar time after 5 seconds.

  ![RTCA Get](images/rtca_example_result_project_2.png "Get calendar")

---

## Troubleshooting

**Get time fails:**
- Check the hardware connections.
- Verify that the SubOSC clock is enabled and selected for RTCA.
