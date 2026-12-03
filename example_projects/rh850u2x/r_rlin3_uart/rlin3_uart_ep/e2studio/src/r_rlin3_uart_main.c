#include "bsp_api.h"
#include "bsp_irq.h"
#include "common_data.h"
#include "r_ioport_api.h"
#include "r_ioport.h"
#include "r_rlin3_uart.h"
#include "r_uart_api.h"
#include "hal_data.h"
#include <string.h>
#include "r_rlin3_uart_main.h"

/* Status of transfer */
uint32_t          g_out_of_band_index  = 0;
volatile uint32_t g_transfer_completed = 0;
volatile uint32_t g_receive_completed  = 0;

void r_rlin3_uart_basic_example (void)
{
    /* Initialize p_src to known data */
    for (uint32_t i = 0; i < TRANSFER_LENGTH; i++)
    {
        g_src[i] = (uint8_t) ('A' + (i % 26));
    }

    /* Open the transfer instance with initial configuration. */
    fsp_err_t err = R_RLIN3_UART_Open(&g_uart0_ctrl, &g_uart0_cfg);
    assert(FSP_SUCCESS == err);

    /* Read data from UART. */
    err = R_RLIN3_UART_Read(&g_uart0_ctrl, g_dest, TRANSFER_LENGTH);
    assert(FSP_SUCCESS == err);

    /* Write data to UART. */
    err = R_RLIN3_UART_Write(&g_uart0_ctrl, g_src, TRANSFER_LENGTH);
    assert(FSP_SUCCESS == err);

    /* Wait for transfer completion */
    while (!g_transfer_completed)
    {
    }

    /* Wait for reception completion */
    while (!g_receive_completed)
    {
    }

    /* Check that received data equals transmitted data */
    assert(0 == memcmp(g_dest, g_src, TRANSFER_LENGTH));

    /* Close UART */
    err = R_RLIN3_UART_Close(&g_uart0_ctrl);
    assert(FSP_SUCCESS == err);
}

void r_rlin3_uart_callback (uart_callback_args_t * p_args)
{
    /* Handle the UART event */
    switch (p_args->event)
    {
        /* Received a character */
        case UART_EVENT_RX_CHAR:
        {
            /* Only put the next character in the receive buffer if there is space for it */
            if (sizeof(g_out_of_band_received) > g_out_of_band_index)
            {
                /* Write either the next one or two bytes depending on the receive data size */
                if (UART_DATA_BITS_8 >= g_uart0_cfg.data_bits)
                {
                    g_out_of_band_received[g_out_of_band_index++] = (uint8_t) p_args->data;
                }
                else
                {
                    uint16_t * p_dest = (uint16_t *) &g_out_of_band_received[g_out_of_band_index];
                    *p_dest              = (uint16_t) p_args->data;
                    g_out_of_band_index += 2;
                }
            }

            break;
        }

        /* Receive complete */
        case UART_EVENT_RX_COMPLETE:
        {
            g_receive_completed = 1;
            break;
        }

        /* Transmit complete */
        case UART_EVENT_TX_COMPLETE:
        {
            g_transfer_completed = 1;
            break;
        }

        default:
        {
        }
    }
}
