/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "bsp_api.h"
#include "hal_data.h"
#include "common_data.h"
#include "r_ioport_api.h"
#include "r_ioport.h"
#include "r_rlin3_lin.h"
#include "r_lin_api.h"
#include "r_rlin3_lin_main.h"
#include <string.h>

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define TRANSFER_LENGTH    (8U)
#define FRAME_ID           (48U)
#define PID_RECEIVED       (240U)
#define LIN_TEST_MAX_ID    (63U)

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/
rlin3_lin_instance_ctrl_t g_master_ctrl;
rlin3_lin_instance_ctrl_t g_slave_ctrl;

/* Channels to use for the master and slave instance (required). */
#define LIN_TESTS_MASTER_CHANNEL    (0U)
#define LIN_TESTS_SLAVE_CHANNEL     (1U)

static volatile bool g_master_start_frame_tx_complete       = false;
static volatile bool g_master_information_frame_rx_complete = false;
static volatile bool g_master_information_frame_tx_complete = false;

static volatile bool g_slave_start_frame_rx_complete       = false;
static volatile bool g_slave_information_frame_rx_complete = false;
static volatile bool g_slave_information_frame_tx_complete = false;

/* Data buffers for example */
uint8_t g_rx_buf[TRANSFER_LENGTH];
uint8_t g_tx_buf[TRANSFER_LENGTH];

/* Frame read/write API parameters for example */
lin_transfer_params_t g_write_params;
lin_transfer_params_t g_read_params;

/* Example master configuration */
const lin_cfg_t g_master_cfg =
{
    .channel    = LIN_TESTS_MASTER_CHANNEL,
    .mode       = LIN_MODE_MASTER,
    .p_callback = master_lin_callback,
    .p_context  = NULL,
    .p_extend   = &g_lin0_cfg_extend,
};

/* Example slave configuration*/
const lin_cfg_t g_slave_cfg =
{
    .channel    = LIN_TESTS_SLAVE_CHANNEL,
    .mode       = LIN_MODE_SLAVE,
    .p_callback = slave_lin_callback,
    .p_context  = NULL,
    .p_extend   = &g_lin1_cfg_extend,
};

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

void master_lin_callback (lin_callback_args_t * p_args) {
    /* Handle the LIN event */
    switch (p_args->event)
    {
        case LIN_EVENT_RX_DATA_COMPLETE:
        {
            g_master_information_frame_rx_complete = true;
            break;
        }

        case LIN_EVENT_TX_HEADER_COMPLETE:
        {
            g_master_start_frame_tx_complete = true;
            break;
        }

        case LIN_EVENT_TX_DATA_COMPLETE:
        {
            g_master_information_frame_tx_complete = true;
            break;
        }

        case LIN_EVENT_ERR_BUS_COLLISION_DETECTED:
        {
            break;
        }

        case LIN_EVENT_ERR_PHYSICAL_BUS:
        {
            break;
        }

        case LIN_EVENT_ERR_FRAMING:
        {
            break;
        }

        case LIN_EVENT_ERR_TIMEOUT:
        {
            break;
        }

        case LIN_EVENT_ERR_SYNC:
        {
            break;
        }

        case LIN_EVENT_ERR_INVALID_CHECKSUM:
        {
            break;
        }

        case LIN_EVENT_ERR_PARITY:
        {
            break;
        }

        case LIN_EVENT_ERR_RESPONSE_PREPARE:
        {
            break;
        }

        default:
        {
            /* Handle error */
            break;
        }
    }
};

void slave_lin_callback (lin_callback_args_t * p_args) {
    switch (p_args->event)
    {
        case LIN_EVENT_RX_DATA_COMPLETE:
        {
            g_slave_information_frame_rx_complete = true;
            break;
        }

        case LIN_EVENT_RX_HEADER_COMPLETE:
        {
            g_slave_start_frame_rx_complete = true;
            break;
        }

        case LIN_EVENT_TX_DATA_COMPLETE:
        {
            g_slave_information_frame_tx_complete = true;
            break;
        }

        case LIN_EVENT_ERR_BUS_COLLISION_DETECTED:
        {
            break;
        }

        case LIN_EVENT_ERR_PHYSICAL_BUS:
        {
            break;
        }

        case LIN_EVENT_ERR_FRAMING:
        {
            break;
        }

        case LIN_EVENT_ERR_TIMEOUT:
        {
            break;
        }

        case LIN_EVENT_ERR_SYNC:
        {
            break;
        }

        case LIN_EVENT_ERR_INVALID_CHECKSUM:
        {
            break;
        }

        case LIN_EVENT_ERR_PARITY:
        {
            break;
        }

        case LIN_EVENT_ERR_RESPONSE_PREPARE:
        {
            break;
        }

        default:
        {
            /* Handle error */
            break;
        }
    }
};

void r_rlin3_lin_basic_master_write_slave_read_example (void)
{
    /* Initialize transmit buffer to known data. */
    for (uint8_t i = 0U; i < TRANSFER_LENGTH; i++)
    {
        g_tx_buf[i] = (uint8_t) ('A' + (i % 26U));
    }

    /* Open master and slave */

    /* Open the LIN instance with initial configuration. */
    fsp_err_t err = R_RLIN3_LIN_Open(&g_master_ctrl, &g_master_cfg);

    assert(FSP_SUCCESS == err);

    err = R_RLIN3_LIN_Open(&g_slave_ctrl, &g_slave_cfg);

    assert(FSP_SUCCESS == err);

    lin_transfer_params_t write_params =
    {
        .checksum_type   = LIN_CHECKSUM_TYPE_ENHANCED,
        .id              = FRAME_ID,
        .num_bytes       = TRANSFER_LENGTH,
        .p_buffer.p_data = g_tx_buf
    };

    lin_transfer_params_t read_params =
    {
        .checksum_type   = LIN_CHECKSUM_TYPE_ENHANCED,
        .id              = FRAME_ID,
        .num_bytes       = TRANSFER_LENGTH,
        .p_buffer.p_data = g_rx_buf
    };

    /* Master send ID and data to slave */
    err = R_RLIN3_LIN_Write(&g_master_ctrl, &write_params);
    assert(FSP_SUCCESS == err);

    /* Wait for both start frame transmission and reception to complete */
    while (!(g_master_start_frame_tx_complete && g_slave_start_frame_rx_complete))
    {
        /* Do nothing */
    }

    /* Slave read data
     * Begin reception of the data frame */
    err = R_RLIN3_LIN_Read(&g_slave_ctrl, &read_params);
    assert(FSP_SUCCESS == err);

    while (!g_master_information_frame_tx_complete)
    {
        /* Wait for data frame transmission to complete */
    }

    /* Wait for data frame reception to complete. The application is responsible for
     * timing out if data is not received within the expected time interval*/
    while (!g_slave_information_frame_rx_complete)
    {
        /* Wait for data frame reception to complete */
    }

    /* Verify the read data */
    if (0U != memcmp(read_params.p_buffer.p_data, write_params.p_buffer.p_data, TRANSFER_LENGTH))
    {
        assert(0);
    }

    /* close master and slave */

    /* Close the driver  */
    err = R_RLIN3_LIN_Close(&g_master_ctrl);

    assert(FSP_SUCCESS == err);

    err = R_RLIN3_LIN_Close(&g_slave_ctrl);

    assert(FSP_SUCCESS == err);
}

void r_rlin3_lin_basic_master_read_slave_write_example (void)
{
    /* Initialize transmit buffer to known data. */
    for (uint8_t i = 0U; i < TRANSFER_LENGTH; i++)
    {
        g_tx_buf[i] = (uint8_t) ('A' + (i % 26U));
    }

    /* Open the LIN instance with initial configuration. */
    fsp_err_t err = R_RLIN3_LIN_Open(&g_master_ctrl, &g_master_cfg);

    assert(FSP_SUCCESS == err);

    err = R_RLIN3_LIN_Open(&g_slave_ctrl, &g_slave_cfg);

    assert(FSP_SUCCESS == err);

    lin_transfer_params_t write_params =
    {
        .checksum_type   = LIN_CHECKSUM_TYPE_ENHANCED,
        .id              = FRAME_ID,
        .num_bytes       = TRANSFER_LENGTH,
        .p_buffer.p_data = g_tx_buf
    };

    lin_transfer_params_t read_params =
    {
        .checksum_type   = LIN_CHECKSUM_TYPE_ENHANCED,
        .id              = FRAME_ID,
        .num_bytes       = TRANSFER_LENGTH,
        .p_buffer.p_data = g_rx_buf
    };

    /* Begin reception of the data frame data */
    err = R_RLIN3_LIN_Read(&g_master_ctrl, &read_params);
    assert(FSP_SUCCESS == err);

    /* Wait for both start frame transmission and reception to complete */
    while (!(g_master_start_frame_tx_complete && g_slave_start_frame_rx_complete))
    {
        /* Do nothing */
    }

    /* Send the data frame */
    err = R_RLIN3_LIN_Write(&g_slave_ctrl, &write_params);
    assert(FSP_SUCCESS == err);

    while (!g_slave_information_frame_tx_complete)
    {
        /* Wait for data frame transmission to complete */
    }

    /* Wait for data frame reception to complete. The application is responsible for
     * timing out if data is not received within the expected time interval*/
    while (!g_master_information_frame_rx_complete)
    {
        /* Wait for data frame reception to complete */
    }

    /* Verify the read data */
    if (0U != memcmp(read_params.p_buffer.p_data, write_params.p_buffer.p_data, TRANSFER_LENGTH))
    {
        assert(0);
    }

    /* Close the driver  */
    err = R_RLIN3_LIN_Close(&g_master_ctrl);

    assert(FSP_SUCCESS == err);

    err = R_RLIN3_LIN_Close(&g_slave_ctrl);

    assert(FSP_SUCCESS == err);
}

void r_rlin3_clear_flags (void)
{
    memset(g_tx_buf, 0, sizeof(g_tx_buf));
    memset(g_rx_buf, 0, sizeof(g_rx_buf));
    g_master_start_frame_tx_complete       = false;
    g_master_information_frame_rx_complete = false;
    g_master_information_frame_tx_complete = false;
    g_slave_start_frame_rx_complete        = false;
    g_slave_information_frame_rx_complete  = false;
    g_slave_information_frame_tx_complete  = false;
}
