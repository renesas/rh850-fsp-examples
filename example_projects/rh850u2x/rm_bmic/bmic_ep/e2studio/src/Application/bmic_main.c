#include "hal_data.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "bmic_main.h"

/* Buffer to store cell voltage values */
#define VOLTAGE_BUFFER_SIZE    16
#define UART_TX_BUFFER_SIZE    (1000U)
bmic_voltages_data_t voltage_buffer[VOLTAGE_BUFFER_SIZE];
uint8_t              voltage_buffer_index = 0;

static void uart_printf(const char * format, ...);
static void uart_report_error(const char * message, fsp_err_t err);

uint8_t g_uart_tx_buff[UART_TX_BUFFER_SIZE];
uint8_t g_uart_tx_complete = 0;

fsp_err_t bmic_scan_voltage (bmic_ctrl_t * p_ctrl, uint8_t device_id)
{
    /* Scan cell voltages */
    return RM_BMIC_ExecuteScan(p_ctrl, device_id, BMIC_SCAN_EVENT_VOLTAGES);
}

fsp_err_t bmic_scan_wire (bmic_ctrl_t * p_ctrl, uint8_t device_id)
{
    /* Scan open-wire */
    return RM_BMIC_ExecuteScan(p_ctrl, device_id, BMIC_SCAN_EVENT_WIRE);
}

/* Function to read over/under voltage faults */
fsp_err_t bmic_read_voltage_fault (bmic_ctrl_t * p_ctrl, uint8_t device_id, bmic_fault_t * p_status)
{
    /* Read over-voltage fault */
    fsp_err_t err = RM_BMIC_ReadFaultStatus(p_ctrl, device_id, BMIC_FAULT_EVENT_READ_OV, p_status);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Read under-voltage fault */
    err = RM_BMIC_ReadFaultStatus(p_ctrl, device_id, BMIC_FAULT_EVENT_READ_UV, p_status);

    return err;
}

/* Function to read over/under voltage faults */
fsp_err_t bmic_read_wire_fault (bmic_ctrl_t * p_ctrl, uint8_t device_id, bmic_fault_t * p_status)
{
    /* Read open-wire fault */
    fsp_err_t err = RM_BMIC_ReadFaultStatus(p_ctrl, device_id, BMIC_FAULT_EVENT_READ_OW, p_status);

    return err;
}

/* Function to read voltage values */
fsp_err_t bmic_read_voltage (bmic_ctrl_t * p_ctrl, uint8_t device_id, bmic_voltages_data_t * p_data)
{
    return RM_BMIC_ReadVoltages(p_ctrl, device_id, p_data);
}

/* Function to store voltage data into buffer */
void bmic_store_voltage_to_buffer (bmic_voltages_data_t * p_data)
{
    voltage_buffer[voltage_buffer_index++] = *p_data;
    if (voltage_buffer_index >= VOLTAGE_BUFFER_SIZE)
    {
        voltage_buffer_index = 0;
    }
}

/* Print voltages as integer millivolts instead of float */
void bmic_send_to_uart (const bmic_voltages_data_t * p_data, const bmic_fault_t * p_status)
{
    int group_sizes[3] = {5, 5, 4};
    int max_rows       = 5;
    int pack_mv;
    int row;

    uart_printf("\r\n========== Number Device Connected ==========\r\n");
    uart_printf("Devices Connected: %d\r\n", g_bmic0_ctrl.devices_connected);
    uart_printf("===================================\r\n");
    uart_printf("\r\n========== Cell Voltages ==========\r\n");

    /* Print cell voltages in columns */
    for (row = 0; row < max_rows; row++)
    {
        int col_idx = 0;
        int g;

        for (g = 0; g < 3; g++)
        {
            if (row < group_sizes[g])
            {
                int cell_index = col_idx + row;
                int cell_mv    = (int) (p_data->cell_voltages[cell_index] * 1000.0f);
                uart_printf("Cell[%02d]: %5d mV\t", cell_index + 1, cell_mv);
            }

            col_idx += group_sizes[g];
        }

        uart_printf("\r\n");
    }

    pack_mv = (int) (p_data->pack_voltage * 1000.0f);
    uart_printf("-----------------------------------\r\n");
    uart_printf("Pack Voltage : %5d mV\r\n", pack_mv);

    /* Print Over-Voltage Faults (OV) in columns */
    uart_printf("\r\nOver-Voltage Faults (OV):\r\n");
    for (row = 0; row < max_rows; row++)
    {
        int col_idx = 0;
        int g;

        for (g = 0; g < 3; g++)
        {
            if (row < group_sizes[g])
            {
                int cell_index = col_idx + row;
                uart_printf("cell %d: %d\t", cell_index + 1, p_status->over_voltage_fault[cell_index]);
            }

            col_idx += group_sizes[g];
        }

        uart_printf("\r\n");
    }

    uart_printf("===================================\r\n\r\n");

    /* Print Under-Voltage Faults (UV) in columns */
    uart_printf("Under-Voltage Faults (UV):\r\n");
    for (row = 0; row < max_rows; row++)
    {
        int col_idx = 0;
        int g;

        for (g = 0; g < 3; g++)
        {
            if (row < group_sizes[g])
            {
                int cell_index = col_idx + row;
                uart_printf("cell %d: %d\t", cell_index + 1, p_status->under_voltage_fault[cell_index]);
            }

            col_idx += group_sizes[g];
        }

        uart_printf("\r\n");
    }

    uart_printf("===================================\r\n\r\n");

    /* Print Open-Wire Faults (OW) in columns */
    uart_printf("Open-Wire Faults (OW):\r\n");
    for (row = 0; row < max_rows; row++)
    {
        int col_idx = 0;
        int g;

        for (g = 0; g < 3; g++)
        {
            if (row < group_sizes[g])
            {
                int cell_index = col_idx + row;
                uart_printf("cell %d: %d\t", cell_index + 1, p_status->open_wire_fault[cell_index]);
            }

            col_idx += group_sizes[g];
        }

        uart_printf("\r\n");
    }

    uart_printf("===================================\r\n\r\n");
}

void bmic_open ()
{
    fsp_err_t err;

    /* Open UART driver */
    err = R_RLIN3_UART_Open(&g_uart0_ctrl, &g_uart0_cfg);
    if (FSP_SUCCESS != err)
    {
        return;
    }

    /* Open the BMIC control structure */
    err = RM_BMIC_Open(&g_bmic0_ctrl, &g_bmic0_cfg);
    if (FSP_SUCCESS != err)
    {
        uart_report_error("BMIC Open failed", err);
    }

    uart_printf("BMIC Example Project\r\n");
    uart_printf("\r\n----------------------------------------\r\n");
}

void bmic_close (void)
{
    /* Close the BMIC control structure */
    fsp_err_t err = RM_BMIC_Close(&g_bmic0_ctrl);
    if (FSP_SUCCESS != err)
    {
        uart_report_error("BMIC Close failed", err);
    }

    /* Close UART driver */
    err = R_RLIN3_UART_Close(&g_uart0_ctrl);
    if (FSP_SUCCESS != err)
    {
        uart_report_error("UART Close failed", err);
    }
}

/* Example function to scan and report voltages and faults */
void bmic_example_scan_and_report ()
{
    uint8_t              device_id = 1U;
    bmic_voltages_data_t volt_data;
    bmic_fault_t         fault_status;

    memset(&volt_data, 0, sizeof(volt_data));
    memset(&fault_status, 0, sizeof(fault_status));

    /* 1. Scan voltages */
    if (FSP_SUCCESS != bmic_scan_voltage(&g_bmic0_ctrl, device_id))
    {
        uart_printf("Scan voltage failed!\n");

        return;
    }

    /* 2. Read voltage faults */
    if (FSP_SUCCESS != bmic_read_voltage_fault(&g_bmic0_ctrl, device_id, &fault_status))
    {
        uart_printf("Read voltage fault failed!\n");

        return;
    }

    /* 3. Read voltage values */
    if (FSP_SUCCESS != bmic_read_voltage(&g_bmic0_ctrl, device_id, &volt_data))
    {
        uart_printf("Read voltage failed!\n");

        return;
    }

    if (FSP_SUCCESS != bmic_scan_wire(&g_bmic0_ctrl, device_id))
    {
        uart_printf("Scan wire failed!\n");

        return;
    }

    if (FSP_SUCCESS != bmic_read_wire_fault(&g_bmic0_ctrl, device_id, &fault_status))
    {
        uart_printf("Read wire fault failed!\n");

        return;
    }

    /* 4. Store into buffer */
    bmic_store_voltage_to_buffer(&volt_data);

    /* 5. Send via uart  */
    bmic_send_to_uart(&volt_data, &fault_status);
}

void uart_callback (uart_callback_args_t * p_args)
{
    if (UART_EVENT_TX_COMPLETE == p_args->event)
    {
        g_uart_tx_complete = 1;
    }
}

static void uart_printf (const char * format, ...)
{
    va_list args;
    int     len;

    va_start(args, format);

    len = vsprintf((char *) g_uart_tx_buff, format, args);
    va_end(args);

    if (len <= 0)
    {
        return;
    }

    if (len >= (int) UART_TX_BUFFER_SIZE)
    {
        len = (int) UART_TX_BUFFER_SIZE - 1;
    }

    g_uart_tx_complete = 0;
    if (FSP_SUCCESS != R_RLIN3_UART_Write(&g_uart0_ctrl, g_uart_tx_buff, (uint32_t) len))
    {
        return;
    }

    while (!g_uart_tx_complete)
    {
        ;
    }
}

static void uart_report_error (const char * message, fsp_err_t err)
{
    uart_printf("%s: %d\r\n", message, err);
}
