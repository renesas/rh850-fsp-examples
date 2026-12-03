# FLXA Sample Program for Renesas U2x MCU

## Introduction

This example code describes the sample program for **FLXA Renesas U2x microcontroller**.

> **Note**: The targeted software for this application is only to be used as reference purposes only.
> Renesas Electronics Corporation does not guarantee the operations. Please use this after carrying out a thorough evaluation in a suitable environment.

---

## Required Resources

To build and run the FLXA example project, the following resources are needed.

### Hardware
- Renesas RH850 U2A16 MCU (R7F702300BEBBC-C)
- Common Main board: Y-COMMON-MB-T1-V1
- Piggyback Board: Y-RH850-U2A-516PIN-PB-T1-V1
- E2 debugger
- USB cable

### Software

- FSP version **v1.1.0** or later.
- e2studio **2026-10.1** or later.
- Compiler **CCRH v2.08.00**.

---

## Related Collateral References

---

## Project Notes

### Sample Application Block Diagram

In this example, FLXA0 send frame and FLXA1 receive frame.


## FSP Modules Used

| Module Name | Usage                                                   | Keyword        |
|-------------|---------------------------------------------------------|----------------|
| r_fr        | FlexRay driver for transmit and receive channel message | Connectivity   |

---

## Module Configuration Notes

**FLXA 0:**

| Module | Parameter                                                              | Value                     |
|--------|------------------------------------------------------------------------|---------------------------|
| r_fr   | General > Unit                                                         | 0                         |
| r_fr   | Communication Controller Control > Bus Channel(pChannels)              | CHANNEL A                 |
| r_fr   | Global Timing > Number of Sync Frame                                   | MAX SYNC FRAME 2          |
| r_fr   | Message RAM > Number Static-Dynamic Buffer                             | 12                        |
| r_fr   | Data Transfer > Input > Configuration                                  | Enable                    |
| r_fr   | Data Transfer > Input > User Transfer                                  | Enable                    |
| r_fr   | Data Transfer > Input > Number Entry Queue Table                       | 2                         |
| r_fr   | Data Transfer > Input > Pointer Table List Array                       | g_fr0_input_pointer_table |
| r_fr   | Data Transfer > Input > Header and Data Section List Array             | g_fr0_input_transfer_str  |
| r_fr   | Data Transfer > Input > Data Section List Array                        | g_fr0_input_transfer_data |
| r_fr   | Unit Interrupt > Line Interrupt > FlexRay line 0                       | Enable                    |
| r_fr   | Unit Interrupt > Status Interrupt > Receive Interrupt > Configuration  | Enable                    |
| r_fr   | Unit Interrupt > Status Interrupt > Transmit Interrupt > Configuration | Enable                    |
| r_fr   | Interrupts > Callback                                                  | fr_unit0_callback         |

**FLXA 1:**

| Module | Parameter                                                              | Value                     |
|--------|------------------------------------------------------------------------|---------------------------|
| r_fr   | General > Unit                                                         | 1                         |
| r_fr   | Communication Controller Control > Bus Channel(pChannels)              | CHANNEL A                 |
| r_fr   | Global Timing > Number of Sync Frame                                   | MAX SYNC FRAME 2          |
| r_fr   | Message RAM > Number Static-Dynamic Buffer                             | 12                        |
| r_fr   | Unit Interrupt > Line Interrupt > FlexRay line 0                       | Enable                    |
| r_fr   | Unit Interrupt > Status Interrupt > Receive Interrupt > Configuration  | Enable                    |
| r_fr   | Unit Interrupt > Status Interrupt > Transmit Interrupt > Configuration | Enable                    |
| r_fr   | Interrupts > Callback                                                  | fr_unit1_callback         |

> **Note**: On U2A16, the FLXA1 interrupts use fixed interrupt vectors. The "FLXA1 Interrupt Selection" settings are not available for this device.

---

## Function Usage

| Function Name               | Description                           |
|-----------------------------|---------------------------------------|
| fr_example_open             | Initialize FLXA0 and FLXA1 Driver     |
| fr_example_active           | Activate FLXA0 and FLXA1 Driver       |
| fr_example_write            | Write message from FLXA0 Driver       |
| fr_example_verify_data_read | Verify message read from FLXA1 Driver |

---

## Verifying Operation

### Hardware Connections

Required Hardware:
- RH850 U2A16 MCU
- Common Main board: Y-COMMON-MB-T1-V1
- E2 debugger

**Pin Configuration:**

| Name       | Description                    | Remark |
|------------|--------------------------------|--------|
| FLXA0RXDA  | Channel A receive data input   | P20_2  |
| FLXA0TXDA  | Channel A transmit data output | P20_7  |
| FLXA0TXENA | Channel A transmit enable      | P20_5  |
| FLXA1RXDA  | Channel A receive data input   | P21_7  |
| FLXA1TXDA  | Channel A transmit data output | P21_5  |
| FLXA1TXENA | Channel A transmit enable      | P21_6  |

**Main Board Configuration:**

![FLXA Main Board Configuration](images/main_board_cfg.png)

**Wire Connection:**

| Piggy Board | Main Board |
|-------------|------------|
| CN14_2      | CN19_4     |
| CN14_3      | CN19_5     |
| CN14_4      | CN19_6     |

> **Note**: The Piggy Board must be configured to operate at 5V.

---

### Operation Example Project

#### Step-by-step Instructions:

1. **Build the project**

    To build the imported project, right click and select build:

![Build Project](images/build_prj.png)

2. **Check build result**

    If the build is successful, the console will display as below:

![Build Project Successful](images/build_prj_success.png)

3. **Start debugger**

    The debug screen will initially display as below after Start debug:

![Start Debug](images/start_debug.png)

4. **FLXA Open Successfully**

    Debug ran into function fr_example_open(), err return value is success, open FLXA successful:

![Open Successful](images/open_success.png)

5. **FLXA Activate Successfully**

    Debug ran into function fr_example_active(), err return value is success, open FLXA successful:

![Activate Successful](images/activate_success.png)

6. **Write transmit messages**

    Write data to buffer by 3 methods:

| Operation of frame configuration | Message Buffer     |
|----------------------------------|--------------------|
| Normal operation                 | BUFFER 1, BUFFER 8 |
| Input transfer                   | BUFFER 2, BUFFER 6 |
| User input transfer              | BUFFER 10          |

    When the debugger reaches this point, it means that the message writing was successful, no errors appeared:

![Write Successful](images/write_success.png)

1. **Verify data received read buffers**

    All read data to execute in callback in FLXA1:

```c
void fr_unit1_callback(fr_callback_args_t *p_args)
{
    if (p_args->status & FR_STATUS_RECEIVE)
    {
        /* Read data from message buffer 4 */
        if (FSP_SUCCESS == R_FR_Read(&g_fr1_ctrl, FR_FRAME_INDEX_4, &g_fr1_infor[4]))
        {
            g_rx_data_static_1_count = 1;
        }

        /* Read data from message buffer 5 */
        if (FSP_SUCCESS == R_FR_Read(&g_fr1_ctrl, FR_FRAME_INDEX_5, &g_fr1_infor[5]))
        {
            g_rx_data_static_2_count = 1;
        }

        /* Read data from message buffer 7 */
        if (FSP_SUCCESS == R_FR_Read(&g_fr1_ctrl, FR_FRAME_INDEX_7, &g_fr1_infor[7]))
        {
            g_rx_data_static_3_count = 1;
        }

        /* Read data from message buffer 9 */
        if (FSP_SUCCESS == R_FR_Read(&g_fr1_ctrl, FR_FRAME_INDEX_9, &g_fr1_infor[9]))
        {
            g_rx_data_dynamic_1_count = 1;
        }

        /* Read data from message buffer 11 */
        if (FSP_SUCCESS == R_FR_Read(&g_fr1_ctrl, FR_FRAME_INDEX_11, &g_fr1_infor[11]))
        {
            g_rx_data_dynamic_2_count = 1;
        }
    }
}
```

    When the debugger reaches this point, it means that the message reading was successful, no errors appeared:

![Read Successful](images/read_success.png)

---
