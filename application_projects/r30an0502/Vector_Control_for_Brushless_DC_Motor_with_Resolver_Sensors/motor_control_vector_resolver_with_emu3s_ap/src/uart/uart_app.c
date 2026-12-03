/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "uart_app.h"

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/
static void data_transmit(char buffer[], uint32_t len);
void        user_uart_callback(uart_callback_args_t * p_args);

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/
static volatile bool g_tx_complete_flag = false;   // Transmit status flag
static volatile bool g_rx_complete_flag = false;   // Receive status flag
static char          uart_buffer[MAX_BUFFER_SIZE]; // String buffer
static int           uart_index = 0;               // Index of buffer

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * @brief Init UART module. This function must be called first in order to use any function
 * @retval     None
 **********************************************************************************************************************/
fsp_err_t uart_init ()
{
    fsp_err_t err;

    err = LOGGING_TRANSMIT_INTERFACE.p_api->open(LOGGING_TRANSMIT_INTERFACE.p_ctrl, LOGGING_TRANSMIT_INTERFACE.p_cfg);

    return err;
}

/*******************************************************************************************************************//**
 * @brief Log Info function, use the same as printf. Logged data will come with INFO prefix
 * @param[in]  format       string format
 * @param[in]  va_arg       argument list
 * @retval     None
 **********************************************************************************************************************/
void Log_Info (const char * format, ...)
{
#if LOGGING_LEVEL <= LOG_LEVEL_INFO
    char    tx_buff[LOGGING_TRANSMIT_BUFFER_SIZE] = "";
    va_list arg;
    va_start(arg, format);
    vsprintf(tx_buff + strlen(tx_buff), format, arg);
    va_end(arg);
    data_transmit(tx_buff, strlen(tx_buff));
#endif
}

/*******************************************************************************************************************//**
 * @brief UART callback function.
 * @param[in]  p_args
 * @retval     None
 **********************************************************************************************************************/
void user_uart_callback (uart_callback_args_t * p_args)
{
    if (UART_EVENT_TX_COMPLETE == p_args->event)
    {
        g_tx_complete_flag = 1;
    }
    else if (UART_EVENT_RX_CHAR == p_args->event)
    {
        char received_char = (char) p_args->data;

        /* Check for the end character or if the buffer is full */
        if ((received_char == '\n') || (received_char == '\r') || (uart_index >= MAX_BUFFER_SIZE - 1))
        {
            uart_buffer[uart_index] = '\0'; // End string
            g_rx_complete_flag      = true; // Set receive status flag to completed
            uart_index              = 0;    // Reset index of buffer for next receive
        }
        else
        {
            /* Add a character to the buffer */
            uart_buffer[uart_index++] = received_char;
        }
    }
    else
    {
        /* Do nothing */
    }
}

/*******************************************************************************************************************//**
 * @brief      Data transmit function.
 * @param[in]  buffer       Transmit buffer
 * @param[in]  len          Transmit buffer length
 * @retval     None
 **********************************************************************************************************************/
static void data_transmit (char buffer[], uint32_t len)
{
    uint32_t  timeout_ms = 40000U;
    fsp_err_t err;

    /* Set maximum timeout for UART transaction */
    g_tx_complete_flag = 0;

    err = LOGGING_TRANSMIT_INTERFACE.p_api->write(LOGGING_TRANSMIT_INTERFACE.p_ctrl, (uint8_t *) buffer, len);

    if (FSP_SUCCESS == err)
    {
        while (!g_tx_complete_flag && timeout_ms)
        {
            /* Wait for 1 millisecond */
            R_BSP_SoftwareDelay(1U, BSP_DELAY_UNITS_MILLISECONDS);

            /* Decrement timeout counter */
            timeout_ms--;
        }
    }
}

/*******************************************************************************************************************//**
 * @brief      Data receive function.
 * @param[out] rx_buffer    Receive buffer
 * @param[in]  buffer_size  Receive buffer size
 * @retval     None
 **********************************************************************************************************************/
bool data_receive (char rx_buffer[], uint32_t buffer_size)
{
    if (g_rx_complete_flag)
    {
        /* Copy data from UART buffer into output buffer */
        strncpy(rx_buffer, uart_buffer, buffer_size);

        /* Reset receive flag */
        g_rx_complete_flag = false;

        /* Return true if received string completed*/
        return true;
    }

    /* Return false if not received string available */
    return false;
}
