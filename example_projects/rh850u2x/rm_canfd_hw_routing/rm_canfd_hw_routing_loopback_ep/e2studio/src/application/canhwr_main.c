#include "rm_canfd_hw_routing.h"
#include "rm_can_routing_api.h"
#include "r_canfd.h"
#include "r_can_api.h"
#include <string.h>
#include "bsp_api.h"
#include "common_data.h"
#include "r_ioport_api.h"
#include "r_ioport.h"
#include "hal_data.h"
#include <assert.h>
#include "application/canhwr_main.h"

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/
void canfd_routing_callback(can_routing_callback_args_t * p_args);
void canfd_hw_routing_example_open(void);
void canfd_hw_routing_example_write(void);
void canfd_hw_routing_example_read(void);
void canfd_hw_routing_example_getinfo(void);
void canfd_hw_routing_example_close(void);
void handle_error(fsp_err_t err);

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

#define CAN_FRAME_SIZE_BYTES               (64U)
#define CAN_ROUTING_TEST_TIMEOUT_X100US    (2000)
#define CAN_ROUTING_TEST_NUM_CHANNEL       (2)

#define CANFD_TESTING_CHANNEL_0            (0)
#define CANFD_TESTING_CHANNEL_1            (1)

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/

#define CAN_EXAMPLE_64_BYTES               64
#define CAN_EXAMPLE_ID                     (0x40)

can_frame_t   g_can_tx_frame;
can_frame_t   g_can_rx_frame;
canfd_error_t g_err_status;
uint8_t       g_can_routing_tx_complete_cnt[CAN_ROUTING_TEST_NUM_CHANNEL] = {0};
uint8_t       g_can_routing_rx_complete_cnt[CAN_ROUTING_TEST_NUM_CHANNEL] = {0};

/* Error handler */
void handle_error (fsp_err_t err)
{
    /* Halt the debugger. */
    if (FSP_SUCCESS != err)
    {
        while (1)
        {
            __NOP();
        }
    }
}

void canfd_routing_callback (can_routing_callback_args_t * p_args)
{
    switch (p_args->event)
    {
        case CAN_EVENT_RX_COMPLETE:    /* Receive complete event. */
        {
            g_can_routing_rx_complete_cnt[p_args->driver]++;

            /* Handle event */

            break;
        }

        case CAN_EVENT_TX_COMPLETE:    /* Transmit complete event. */
        {
            /* Handle event */
            g_can_routing_tx_complete_cnt[p_args->driver]++;
            break;
        }

        case CAN_EVENT_ERR_GLOBAL:                        /* Global error. */
        case CAN_EVENT_ERR_CHANNEL:                       /* Channel error. */
        {
            /* Get error status */
            g_err_status = (canfd_error_t) p_args->error; /* Check error code with canfd_error_t. */

            /* Handle event */

            break;
        }

        default:
        {
            break;
        }
    }
}

void canfd_hw_routing_example_open (void)
{
    fsp_err_t err;

    /* Initialize the CAN module */
    err = RM_CANFD_HW_ROUTING_Open(&g_can_routing0_ctrl, &g_can_routing0_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);
}

void canfd_hw_routing_example_write (void)
{
    fsp_err_t err;
    uint32_t  timeout = 0;

    /* Switch selected channels to internal loopback mode */
    err =
        RM_CANFD_HW_ROUTING_ModeTransition(&g_can_routing0_ctrl,
                                           (can_routing_mask_t) (CAN_ROUTING_MASK_DRIVER_0 | CAN_ROUTING_MASK_DRIVER_1),
                                           CAN_OPERATION_MODE_NORMAL,
                                           CAN_TEST_MODE_LOOPBACK_INTERNAL);
    handle_error(err);

    /* Configure a frame to write 64 bytes with bitrate switching (BRS) enabled */
    g_can_tx_frame.id               = CAN_EXAMPLE_ID;
    g_can_tx_frame.id_mode          = CAN_ID_MODE_STANDARD;
    g_can_tx_frame.type             = CAN_FRAME_TYPE_DATA;
    g_can_tx_frame.data_length_code = CAN_EXAMPLE_64_BYTES;
    g_can_tx_frame.format           = CAN_FRAME_FORMAT_FD;
    g_can_tx_frame.options          = CAN_FRAME_OPTIONS_BRS;

    /* Write some data to the transmit frame */
    for (uint32_t i = 0; i < CAN_FRAME_SIZE_BYTES; i++)
    {
        g_can_tx_frame.data[i] = (uint8_t) i;
    }

    /* Send data on the bus */
    err = RM_CANFD_HW_ROUTING_Write(&g_can_routing0_ctrl,
                                    CAN_ROUTING_MASK_DRIVER_0,
                                    CAN_BUFFER_TX_SINGLE_0,
                                    &g_can_tx_frame);
    handle_error(err);

    /* Wait for transmit complete */
    timeout = CAN_ROUTING_TEST_TIMEOUT_X100US;
    while (--timeout)
    {
        R_BSP_SoftwareDelay(500, BSP_DELAY_UNITS_MICROSECONDS);
    }
}

void canfd_hw_routing_example_read (void)
{
    fsp_err_t err;

    /* Check received frame from channel 0 */
    err = RM_CANFD_HW_ROUTING_Read(&g_can_routing0_ctrl,
                                   CAN_ROUTING_MASK_DRIVER_0,
                                   CAN_BUFFER_RX_FIFO_0,
                                   &g_can_rx_frame);
    handle_error(err);

    /* Check received frame from channel 1 */
    err = RM_CANFD_HW_ROUTING_Read(&g_can_routing0_ctrl,
                                   CAN_ROUTING_MASK_DRIVER_1,
                                   CAN_BUFFER_RX_FIFO_1,
                                   &g_can_rx_frame);
    handle_error(err);
}

void canfd_hw_routing_example_getinfo (void)
{
    fsp_err_t          err;
    can_routing_info_t info;
    err = RM_CANFD_HW_ROUTING_InfoGet(&g_can_routing0_ctrl, &info);
    assert(FSP_SUCCESS == err);

    /* Check status is still ready for communication channel 0 */
    assert(CANFD_STATUS_READY == info.status[CANFD_TESTING_CHANNEL_0]);
    assert(00 == info.error_count_transmit[CANFD_TESTING_CHANNEL_0]);
    assert(00 == info.error_count_receive[CANFD_TESTING_CHANNEL_0]);

    /* Channel Bus is locking*/
    assert(00 == info.error_code[CANFD_TESTING_CHANNEL_0]);

    /* Check status is still ready for communication channel 1 */
    assert(CANFD_STATUS_READY == info.status[CANFD_TESTING_CHANNEL_1]);
    assert(00 == info.error_count_transmit[CANFD_TESTING_CHANNEL_1]);
    assert(00 == info.error_count_receive[CANFD_TESTING_CHANNEL_1]);

    /* Channel Bus is not locking*/
    assert(00 == info.error_code[CANFD_TESTING_CHANNEL_1]);
}

void canfd_hw_routing_example_close (void)
{
    fsp_err_t err;

    /* Close CANFD channel */
    err = RM_CANFD_HW_ROUTING_Close(&g_can_routing0_ctrl);
    assert(FSP_SUCCESS == err);
}
