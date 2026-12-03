/* ${REA_DISCLAIMER_PLACEHOLDER} */

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <string.h>
#include "uart_app.h"
#include "r_transfer_api.h"
#include "hal_data.h"

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/
static void data_transmit(char buffer[], uint32_t len);
void        user_uart_callback(uart_callback_args_t * p_args);
void        rlin3_uart_txi_transfer_callback(transfer_callback_args_t * p_args);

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
void uart_init ()
{
    fsp_err_t err;
    err = LOGGING_TRANSMIT_INTERFACE.p_api->open(LOGGING_TRANSMIT_INTERFACE.p_ctrl, LOGGING_TRANSMIT_INTERFACE.p_cfg);

    while (err != FSP_SUCCESS)
    {
        ;
    }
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
    static char tx_buff[LOGGING_TRANSMIT_BUFFER_SIZE] = "";
    static char elimiter[83] = "";
    memset(elimiter, '-', 80);
    elimiter[80] = '\n';
    elimiter[81] = '\n';
    elimiter[82] = '\0';               // Null-terminator

    memset(tx_buff, '\0', sizeof(tx_buff));
    va_list arg;
    va_start(arg, format);
    vsprintf(tx_buff, format, arg);
    va_end(arg);
    strncat(tx_buff, elimiter, sizeof(tx_buff) - strlen(tx_buff) - 1);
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
    if (TRANSFER_EVENT_TRANS_COMPLETION == p_args->event)
    {
        g_tx_complete_flag = 1;
    }

    if (UART_EVENT_RX_CHAR == p_args->event)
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
    /* UART transaction via DMAC*/
    g_tx_complete_flag = 0;
    R_RLIN3_UART_Write(&g_uart0_ctrl, (uint8_t *) buffer, len);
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
