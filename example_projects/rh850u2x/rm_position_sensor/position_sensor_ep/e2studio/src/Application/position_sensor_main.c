#include "hal_data.h"
#include <stdio.h>
#include <stdarg.h>
#include "position_sensor_main.h"
#include "common_utils.h"

/* UART buffer */
#define UART_TX_BUFFER_SIZE    (1000U)

/* Function to scan cell voltages */
void custom_printf(const char * format, ...);

uint8_t          g_uart_tx_buff[UART_TX_BUFFER_SIZE];
volatile uint8_t g_uart_tx_complete = 0;

/* Linearization tables (16-point) */
uint16_t p_value_x[16] = {0, 285, 494, 512, 1013, 1236, 1472, 1719, 2160, 2339, 2638, 2992, 3316, 3533, 4054, 4075};
uint16_t p_value_y[16] = {0, 288, 501, 525, 1030, 1264, 1506, 1752, 2199, 2380, 2677, 3031, 3339, 3552, 4074, 4095};

fsp_err_t position_sensor_setNVMcfg (position_sensor_ctrl_t * p_ctrl)
{
    /* Set NVM Configuration */
    return RM_POSITION_SENSOR_NVM_Configuration(p_ctrl);
}

fsp_err_t position_sensor_readposition (position_sensor_ctrl_t * p_ctrl, uint16_t * p_angle, uint16_t * p_angle_gain)
{
    /* Read the current position angle and angle gain from the position sensor. */
    return RM_POSITION_SENSOR_ReadPosition(p_ctrl, p_angle, p_angle_gain);
}

/* Set sensor position to zero */
fsp_err_t position_sensor_setzeroposition (position_sensor_ctrl_t * p_ctrl)
{
    return RM_POSITION_SENSOR_SetZeroPosition(p_ctrl);
}

/* Set linearization points for the position sensor */
fsp_err_t position_sensor_setlinearization (position_sensor_ctrl_t * p_ctrl, uint16_t * p_x, uint16_t * p_y)
{
    return RM_POSITION_SENSOR_SetLinearization(p_ctrl, p_x, p_y);
}

void position_sensor_open (void)
{
    fsp_err_t err;

    /* Open UART driver */
    err = R_RLIN3_UART_Open(&g_uart0_ctrl, &g_uart0_cfg);
    APP_ERR_TRAP(err);

    /* Open position sensor */
    err = RM_POSITION_SENSOR_Open(&g_position_sensor0_ctrl, &g_position_sensor0_cfg);
    if (err != FSP_SUCCESS)
    {
        APP_PRINT("POSITION SENSOR Open failed: %d\r\n", err);
    }

    APP_PRINT("POSITION SENSOR Example Project\r\n");
    APP_PRINT("\r\n-----------------------------------------------\r\n");
}

void position_sensor_close (void)
{
    fsp_err_t err;

    /* Close position sensor */
    err = RM_POSITION_SENSOR_Close(&g_position_sensor0_ctrl);
    if (err != FSP_SUCCESS)
    {
        APP_PRINT("POSITION SENSOR Close failed: %d\n", err);
    }

    /* Close UART */
    err = R_RLIN3_UART_Close(&g_uart0_ctrl);
    if (err != FSP_SUCCESS)
    {
        APP_PRINT("UART Close failed: %d\n", err);
    }
}

void position_sensor_example_scan_and_report (void)
{
    uint16_t angle       = 0;
    uint16_t angle_gain  = 0;
    uint16_t angle1      = 0;
    uint16_t angle_gain1 = 0;

    /* 1. Set NVM Configuration */
    if (position_sensor_setNVMcfg(&g_position_sensor0_ctrl) != FSP_SUCCESS)
    {
        APP_PRINT("Set NVM Configuration failed!\n");

        return;
    }
    else
    {
        APP_PRINT("Set NVM Configuration successfully!\r\n");
    }

    /* 2. Read current position */
    if (position_sensor_readposition(&g_position_sensor0_ctrl, &angle, &angle_gain) != FSP_SUCCESS)
    {
        APP_PRINT("Read the current position failed!\n");

        return;
    }
    else
    {
        APP_PRINT("\r\n-----------------------------------------------\r\n");
        APP_PRINT("POSITION SENSOR\r\n");
        APP_PRINT("\r\n-----------------------------------------------\r\n");
        position_sensor_send_to_uart(&angle, &angle_gain);
    }

    /* 3. Set sensor zero position */
    if (position_sensor_setzeroposition(&g_position_sensor0_ctrl) != FSP_SUCCESS)
    {
        APP_PRINT("Set sensor position to zero failed!\n");

        return;
    }
    else
    {
        APP_PRINT("Set sensor position to zero successfully!\r\n");
    }

    /* 4. Read again after zeroing */
    if (position_sensor_readposition(&g_position_sensor0_ctrl, &angle1, &angle_gain1) != FSP_SUCCESS)
    {
        APP_PRINT("Read the current position failed!\r\n");

        return;
    }
    else
    {
        APP_PRINT("\r\n-----------------------------------------------\r\n");
        APP_PRINT("POSITION SENSOR After setting to zero position\r\n");
        position_sensor_send_to_uart(&angle1, &angle_gain1);
    }

    /* 5. Set linearization points (16 points) */
    if (position_sensor_setlinearization(&g_position_sensor0_ctrl, p_value_x, p_value_y) != FSP_SUCCESS)
    {
        APP_PRINT("Set linearization points failed!\n");

        return;
    }
    else
    {
        APP_PRINT("Set linearization points successfully!\r\n");
        APP_PRINT("===============================================\r\n\r\n");
    }
}

void uart_callback (uart_callback_args_t * p_args)
{
    if (p_args->event == UART_EVENT_TX_COMPLETE)
    {
        g_uart_tx_complete = 1U;
    }
}

void custom_printf (const char * format, ...)
{
    va_list args;
    va_start(args, format);

    int len = vsprintf((char *) g_uart_tx_buff, format, args);
    g_uart_tx_complete = 0;
    R_RLIN3_UART_Write(&g_uart0_ctrl, g_uart_tx_buff, (uint32_t) len);
    while (!g_uart_tx_complete)
    {
        ;
    }

    va_end(args);
}

void position_sensor_send_to_uart (uint16_t * angle, uint16_t * angle_gain)
{
    custom_printf("Angle      : %u\r\n", (unsigned) *angle);
    custom_printf("Angle Gain : %u\r\n", (unsigned) *angle_gain);
    APP_PRINT("===============================================\r\n\r\n");
}
