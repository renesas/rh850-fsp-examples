#include "bsp_api.h"
#include "bsp_irq.h"
#include "common_data.h"
#include "r_ioport_api.h"
#include "r_ioport.h"
#include "r_rhsif_api.h"
#include "hal_data.h"
#include "r_rhsif_main.h"

/* Transmit data buffer */
uint8_t data_write[2];

/* Receive data buffer */
uint8_t data_read[2];

/* Reference buffer used for zero-content verification */
uint8_t zeros[2] = {0};

/* Status of transfer */
volatile uint32_t g_finish_read;
volatile uint32_t g_finish_write;

/* RHSIF data write structure */
rhsif_data_write_t data_write_reg =
{
    .tx_data       = &data_write,
    .tx_address    = TX_ADDRESS_TARGET,
    .data_length   = DATA_LENGTH,
    .offset        = 0x1,
    .cct_cmd_write = RHSIF_CCT_CMD_WRITE_8BIT
};

/* RHSIF data read structure */
rhsif_data_read_t data_read_reg =
{
    .rx_data      = &data_read,
    .rx_address   = RX_ADDRESS_TARGET,
    .data_length  = DATA_LENGTH,
    .offset       = 0x1,
    .cct_cmd_read = RHSIF_CCT_CMD_READ_8BIT
};

/* RHSIF example */
void r_rhsif_basic_example (void)
{
    /* Prepare data to be written via RHSIF */
    data_write[0] = 0x0C;
    data_write[1] = 0x18;

    /* Open the RHSIF driver */
    fsp_err_t err = R_RHSIF_Open(&g_rhsif0_ctrl, &g_rhsif0_cfg);
    assert(FSP_SUCCESS == err);

    /* Start initial read operation */
    err = R_RHSIF_Read(&g_rhsif0_ctrl, &data_read_reg);
    assert(FSP_SUCCESS == err);

    /* Wait until read operation is complete */
    while (!g_finish_read)
    {
    }

    /* Verify that read data is zero */
    assert(0 == memcmp(zeros, data_read, DATA_LENGTH));

    /* Clear read completion flag */
    g_finish_read = 0;

    /* Start write operation */
    err = R_RHSIF_Write(&g_rhsif0_ctrl, &data_write_reg);
    assert(FSP_SUCCESS == err);

    /* Wait until write operation is complete */
    while (!g_finish_write)
    {
    }

    /* Start read operation to verify written data */
    err = R_RHSIF_Read(&g_rhsif0_ctrl, &data_read_reg);
    assert(FSP_SUCCESS == err);

    /* Wait until read operation is complete */
    while (!g_finish_read)
    {
    }

    /* Verify that written data matches read data */
    assert(0 == memcmp(data_write, data_read, DATA_LENGTH));

    /* Close the RHSIF driver */
    err = R_RHSIF_Close(&g_rhsif0_ctrl);
    assert(FSP_SUCCESS == err);
}

void rhsif_callback (rhsif_callback_args_t * p_args)
{
    /* RHSIF callback function */
    if (RHSIF_EVENT_CHANNEL_READ_COMPLETE == p_args->event)
    {
        /* Indicate that the read operation has completed */
        g_finish_read = 1;
    }
    else if (RHSIF_EVENT_CHANNEL_WRITE_COMPLETE == p_args->event)
    {
        /* Indicate that the write operation has completed */
        g_finish_write = 1;
    }
}
