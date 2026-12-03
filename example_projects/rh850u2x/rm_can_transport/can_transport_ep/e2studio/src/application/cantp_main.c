#include <application/cantp_main.h>
#include "bsp_cfg.h"
#include "rm_can_transport.h"
#include "rm_can_transport_api.h"
#include <assert.h>

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/
void can_transport_example_callback(can_transport_callback_args_t * p_args);
void can_transport_example_tick_schedule_callback(timer_callback_args_t * p_args);

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define CAN_TRANSPORT_MAX_CONNECTIONS                (4U)
#define CAN_TRANSPORT_CONNECTION_ID_0                (0U)
#define CAN_TRANSPORT_CONNECTION_ID_1                (1U)
#define CAN_TRANSPORT_PAYLOAD_NON_ESCAPE_SEQUENCE    (4095U)
#define CAN_TRANSPORT_PAYLOAD_LENGTH                 (7800U)
#define CAN_TRANSPORT_TEST_DELAY_200                 (200U)
#define CAN_TRANSPORT_TEST_TIMEOUT_WAIT              (50000U)

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/

uint8_t  g_can_tx_data[CAN_TRANSPORT_PAYLOAD_NON_ESCAPE_SEQUENCE]        = {0};
uint8_t  g_can_transport_data[CAN_TRANSPORT_PAYLOAD_NON_ESCAPE_SEQUENCE] = {0};
uint32_t g_can_transport_tx_complete_cnt[CAN_TRANSPORT_MAX_CONNECTIONS]  = {0};
uint32_t g_can_transport_rx_complete_cnt[CAN_TRANSPORT_MAX_CONNECTIONS]  = {0};
uint32_t g_can_transport_rx_length = 0;

const canfd_afl_entry_t p_g_can_transport0_afl[CANFD_CFG_AFL_U0_CH0_RULE_NUM] =
{
    [0] =  {.id.id_b                   =
           {
           .id         = 0x000,
           .frame_type = CAN_FRAME_TYPE_DATA,
           .id_mode    = CAN_ID_MODE_STANDARD
           },
            .mask.mask_b               =
           {
           .mask_id         = 0x000,
           .mask_frame_type = 0,
           .mask_id_mode    = 0,
           },
            .destination.destination_b =
           {
           .minimum_dlc     = CANFD_MINIMUM_DLC_0,
           .rx_buffer       = CANFD_RX_MB_0,
           .rx_select_flags = CANFD_RX_TARGET_FIFO_0,
           }},
};

void can_transport_example_callback (can_transport_callback_args_t * p_args)
{
    if (CAN_TRANSPORT_EVENT_TX_COMPLETE == p_args->event)
    {
        g_can_transport_tx_complete_cnt[p_args->connection_id]++;
    }
    else if (CAN_TRANSPORT_EVENT_RX_COMPLETE == p_args->event)
    {
        g_can_transport_rx_complete_cnt[p_args->connection_id]++;
    }
    else
    {
        __NOP();
    }
}

void can_transport_example_tick_schedule_callback (timer_callback_args_t * p_args)
{
    RM_CAN_TRANSPORT_MainFunction(&g_can_transport0_ctrl);
}

void can_transport_example_open (void)
{
    fsp_err_t err;

    /* Initialize the CAN_TP module */
    err = RM_CAN_TRANSPORT_Open(&g_can_transport0_ctrl, &g_can_transport0_cfg);
    assert(FSP_SUCCESS == err);

    /* Configure callback function */
    err = RM_CAN_TRANSPORT_CallbackSet(&g_can_transport0_ctrl, can_transport_example_callback, NULL, NULL);
    assert(FSP_SUCCESS == err);

    /* Open timer stack */
    err = g_timer0.p_api->open(&g_timer0_ctrl, &g_timer0_cfg);
    assert(FSP_SUCCESS == err);

    err = g_timer0.p_api->callbackSet(&g_timer0_ctrl, can_transport_example_tick_schedule_callback, NULL, NULL);
    assert(FSP_SUCCESS == err);
}

void can_transport_example_write (void)
{
    fsp_err_t err;
    uint32_t  timeout = 0;

    /* Switch selected channels to internal loopback mode */
    err = RM_CAN_TRANSPORT_ModeTransition(&g_can_transport0_ctrl,
                                          CAN_OPERATION_MODE_NORMAL,
                                          CAN_TEST_MODE_LOOPBACK_INTERNAL);
    assert(FSP_SUCCESS == err);

    /* Write some data to the transmit frame */
    for (uint32_t data = 1; data < CAN_TRANSPORT_PAYLOAD_NON_ESCAPE_SEQUENCE; data++)
    {
        g_can_tx_data[data] = data;
    }

    /* Send data on the bus */
    err = RM_CAN_TRANSPORT_Write(&g_can_transport0_ctrl,
                                 CAN_TRANSPORT_CONNECTION_ID_0,
                                 g_can_tx_data,
                                 CAN_TRANSPORT_PAYLOAD_NON_ESCAPE_SEQUENCE);
    assert(FSP_SUCCESS == err);

    err = g_timer0.p_api->start(&g_timer0_ctrl);
    assert(FSP_SUCCESS == err);

    err = g_timer0.p_api->reset(&g_timer0_ctrl);
    assert(FSP_SUCCESS == err);

    /* Wait for transmit complete */
    timeout = CAN_TRANSPORT_TEST_TIMEOUT_WAIT;
    while ((!g_can_transport_rx_complete_cnt[CAN_TRANSPORT_CONNECTION_ID_1]) && (--timeout))
    {
        R_BSP_SoftwareDelay(CAN_TRANSPORT_TEST_DELAY_200, BSP_DELAY_UNITS_MICROSECONDS);
    }

    /* Verify the frame
     *  1 Tx message from Connection 0
     *  1 Rx message from Connection 1  */
    assert(1 == g_can_transport_tx_complete_cnt[CAN_TRANSPORT_CONNECTION_ID_0]);
    assert(1 == g_can_transport_rx_complete_cnt[CAN_TRANSPORT_CONNECTION_ID_1]);
}

void can_transport_example_read (void)
{
    fsp_err_t err;

    /* Read received data */
    err = RM_CAN_TRANSPORT_Read(&g_can_transport0_ctrl,
                                CAN_TRANSPORT_CONNECTION_ID_1,
                                g_can_transport_data,
                                &g_can_transport_rx_length);
    assert(FSP_SUCCESS == err);

    assert(0 == memcmp(g_can_transport_data, g_can_tx_data, g_can_transport_rx_length));
}

void can_transport_example_close (void)
{
    fsp_err_t err;

    /* Close the CAN_TP module */
    err = RM_CAN_TRANSPORT_Close(&g_can_transport0_ctrl);
    assert(FSP_SUCCESS == err);

    /* Close timer stack */
    err = g_timer0.p_api->close(&g_timer0_ctrl);
    assert(FSP_SUCCESS == err);
}
