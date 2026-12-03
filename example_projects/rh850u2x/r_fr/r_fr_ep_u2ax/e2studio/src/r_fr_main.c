/***********************************************************************************************************************
 * Includes   <System Includes> , "Project Includes"
 ***********************************************************************************************************************/

#include "r_fr_main.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

#define TIME_WAIT_TX    200U           // ms

/***********************************************************************************************************************
 * Private global variables and functions
 **********************************************************************************************************************/

fr_infor_t g_fr0_infor[12];
fr_infor_t g_fr1_infor[12];

static uint8_t g_tx_data_static_1_count  = 0;
static uint8_t g_tx_data_static_2_count  = 0;
static uint8_t g_tx_data_static_3_count  = 0;
static uint8_t g_rx_data_static_1_count  = 0;
static uint8_t g_rx_data_static_2_count  = 0;
static uint8_t g_rx_data_static_3_count  = 0;
static uint8_t g_tx_data_dynamic_1_count = 0;
static uint8_t g_rx_data_dynamic_1_count = 0;
static uint8_t g_tx_data_dynamic_2_count = 0;
static uint8_t g_rx_data_dynamic_2_count = 0;
fsp_err_t      err;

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

void fr_unit1_callback (fr_callback_args_t * p_args)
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

void fr_unit0_callback (fr_callback_args_t * p_args)
{
    if (p_args->status & FR_STATUS_TRANSMIT)
    {
        /* Check message buffer 1 is transmitted */
        if (FSP_SUCCESS == R_FR_TransmissionCheck(&g_fr0_ctrl, FR_FRAME_INDEX_1))
        {
            g_tx_data_static_1_count = 1;
        }

        /* Check message buffer 2 is transmitted */
        if (FSP_SUCCESS == R_FR_TransmissionCheck(&g_fr0_ctrl, FR_FRAME_INDEX_2))
        {
            g_tx_data_static_2_count = 1;
        }

        /* Check message buffer 6 is transmitted */
        if (FSP_SUCCESS == R_FR_TransmissionCheck(&g_fr0_ctrl, FR_FRAME_INDEX_6))
        {
            g_tx_data_static_3_count = 1;
        }

        /* Check message buffer 8 is transmitted */
        if (FSP_SUCCESS == R_FR_TransmissionCheck(&g_fr0_ctrl, FR_FRAME_INDEX_8))
        {
            g_tx_data_dynamic_1_count = 1;
        }

        /* Check message buffer 10 is transmitted */
        if (FSP_SUCCESS == R_FR_TransmissionCheck(&g_fr0_ctrl, FR_FRAME_INDEX_10))
        {
            g_tx_data_dynamic_2_count = 1;
        }
    }
}

static void initialize_fr0_frame(void);
static void initialize_fr1_frame(void);

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

void fr_example_open (void)
{
    /* Initialize for frame in FLXA0 */
    initialize_fr0_frame();

    /* Initialize the FLXA0 module */
    err = R_FR_Open(&g_fr0_ctrl, &g_fr0_cfg);
    handle_error(err);

    /* Initialize for frame in FLXA1 */
    initialize_fr1_frame();

    /* Initialize the FLXA1 module */
    err = R_FR_Open(&g_fr1_ctrl, &g_fr1_cfg);
    handle_error(err);
}

void fr_example_active (void)
{
    uint32_t timeout;

    /* Activate the FLXA0 module */
    err = R_FR_CommunicationStart(&g_fr0_ctrl);
    handle_error(err);

    /* Activate the FLXA1 module */
    err = R_FR_CommunicationStart(&g_fr1_ctrl);
    handle_error(err);

    /* Waiting activate the FLXA0 module */
    timeout = 200U;
    while ((FSP_SUCCESS != (err = R_FR_CommunicationActiveWait(&g_fr0_ctrl))) && (timeout > 0U))
    {
        timeout--;
        R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);
    }

    handle_error(err);

    /* Waiting activate the FLXA1 module */
    timeout = 200U;
    while ((FSP_SUCCESS != (err = R_FR_CommunicationActiveWait(&g_fr1_ctrl))) && (timeout > 0U))
    {
        timeout--;
        R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);
    }

    handle_error(err);
}

void fr_example_write (void)
{
    uint32_t loop_count;
    uint16_t macro_tick;
    uint8_t  pre_cycle;
    uint8_t  cur_cycle;

    /* Prepare data for buffer 1, 2, 6, 8, 10 */
    for (uint8_t i = 0; i < 32; i++)
    {
        g_fr0_infor[1].data[i]  = i;
        g_fr0_infor[2].data[i]  = i;
        g_fr0_infor[6].data[i]  = i;
        g_fr0_infor[8].data[i]  = i;
        g_fr0_infor[10].data[i] = i;
    }

    /* Write data to buffer 1 by using normal operation */
    err = R_FR_Write(&g_fr0_ctrl, FR_FRAME_INDEX_1, &g_fr0_infor[1]);
    handle_error(err);

    /* Write data to buffer 2 by using input transfer feature */
    err = R_FR_Write(&g_fr0_ctrl, FR_FRAME_INDEX_TX_QUEUE_TABLE, &g_fr0_infor[2]);
    handle_error(err);

    /* Write data to buffer 6 by using input transfer feature */
    err = R_FR_Write(&g_fr0_ctrl, FR_FRAME_INDEX_TX_QUEUE_TABLE, &g_fr0_infor[6]);
    handle_error(err);

    /* Write data to buffer 8 by using normal operation */
    err = R_FR_Write(&g_fr0_ctrl, FR_FRAME_INDEX_8, &g_fr0_infor[8]);
    handle_error(err);

    loop_count = TIME_WAIT_TX;
    g_fr0_infor[10].user_transfer = true;

    /* Write data to buffer 10 by using user input transfer feature */
    while (--loop_count)
    {
        err = R_FR_Write(&g_fr0_ctrl, FR_FRAME_INDEX_10, &g_fr0_infor[10]);
        if (FSP_SUCCESS == err)
        {
            break;
        }

        R_BSP_SoftwareDelay(10, BSP_DELAY_UNITS_MILLISECONDS);
    }

    /* Wait 10 communication cycle */
    R_FR_GlobalTimeGet(&g_fr0_ctrl, &pre_cycle, &macro_tick);
    cur_cycle = pre_cycle;

    while ((cur_cycle - pre_cycle) < 10)
    {
        R_FR_GlobalTimeGet(&g_fr0_ctrl, &cur_cycle, &macro_tick);
    }

    assert(1 == g_tx_data_static_1_count);
    assert(1 == g_tx_data_static_2_count);
    assert(1 == g_tx_data_static_3_count);
    assert(1 == g_tx_data_dynamic_1_count);
    assert(1 == g_tx_data_dynamic_2_count);
}

void fr_example_verify_data_read (void)
{
    assert(1 == g_rx_data_static_1_count);
    assert(1 == g_rx_data_static_2_count);
    assert(1 == g_rx_data_static_3_count);
    assert(1 == g_rx_data_dynamic_1_count);
    assert(1 == g_rx_data_dynamic_2_count);

    for (uint8_t i = 0; i < 32; i++)
    {
        assert(g_fr0_infor[1].data[i] == g_fr1_infor[4].data[i]);
        assert(g_fr0_infor[2].data[i] == g_fr1_infor[5].data[i]);
        assert(g_fr0_infor[6].data[i] == g_fr1_infor[7].data[i]);
    }

    for (uint8_t i = 0; i < 24; i++)
    {
        assert(g_fr0_infor[1].data[i] == g_fr1_infor[4].data[i]);
        assert(g_fr0_infor[2].data[i] == g_fr1_infor[4].data[i]);
    }
}

static void initialize_fr0_frame (void)
{
    g_fr0_frame_cfg[0].frame_id             = 1;
    g_fr0_frame_cfg[0].ppit                 = false;
    g_fr0_frame_cfg[0].cycle_code           = 0x00;
    g_fr0_frame_cfg[0].channel_filter       = FR_CHANNEL_FILTER_A;
    g_fr0_frame_cfg[0].buffer_direction     = FR_BUFFER_DIRECTION_TRANSMIT;
    g_fr0_frame_cfg[0].transmission_mode    = FR_TRANSMISSION_MODE_CONTINUOUS;
    g_fr0_frame_cfg[0].data_pointer         = 48;
    g_fr0_frame_cfg[0].payload_length       = 64;
    g_fr0_frame_cfg[0].msg_buffer_interrupt = true;
    g_fr0_frame_cfg[0].queue_table_enable   = false;

    g_fr0_frame_cfg[1].frame_id             = 2;
    g_fr0_frame_cfg[1].ppit                 = false;
    g_fr0_frame_cfg[1].cycle_code           = 0x00;
    g_fr0_frame_cfg[1].channel_filter       = FR_CHANNEL_FILTER_A;
    g_fr0_frame_cfg[1].buffer_direction     = FR_BUFFER_DIRECTION_TRANSMIT;
    g_fr0_frame_cfg[1].transmission_mode    = FR_TRANSMISSION_MODE_CONTINUOUS;
    g_fr0_frame_cfg[1].data_pointer         = 80;
    g_fr0_frame_cfg[1].payload_length       = 64;
    g_fr0_frame_cfg[1].msg_buffer_interrupt = true;
    g_fr0_frame_cfg[1].queue_table_enable   = false;

    g_fr0_frame_cfg[2].frame_id             = 3;
    g_fr0_frame_cfg[2].ppit                 = false;
    g_fr0_frame_cfg[2].cycle_code           = 0x00;
    g_fr0_frame_cfg[2].channel_filter       = FR_CHANNEL_FILTER_A;
    g_fr0_frame_cfg[2].buffer_direction     = FR_BUFFER_DIRECTION_TRANSMIT;
    g_fr0_frame_cfg[2].transmission_mode    = FR_TRANSMISSION_MODE_CONTINUOUS;
    g_fr0_frame_cfg[2].data_pointer         = 112;
    g_fr0_frame_cfg[2].payload_length       = 64;
    g_fr0_frame_cfg[2].msg_buffer_interrupt = true;
    g_fr0_frame_cfg[2].queue_table_enable   = true;

    g_fr0_frame_cfg[3].frame_id             = 4;
    g_fr0_frame_cfg[3].ppit                 = false;
    g_fr0_frame_cfg[3].cycle_code           = 0x00;
    g_fr0_frame_cfg[3].channel_filter       = FR_CHANNEL_FILTER_A;
    g_fr0_frame_cfg[3].buffer_direction     = FR_BUFFER_DIRECTION_RECEIVE;
    g_fr0_frame_cfg[3].transmission_mode    = FR_TRANSMISSION_MODE_CONTINUOUS;
    g_fr0_frame_cfg[3].data_pointer         = 144;
    g_fr0_frame_cfg[3].payload_length       = 64;
    g_fr0_frame_cfg[3].msg_buffer_interrupt = true;
    g_fr0_frame_cfg[3].queue_table_enable   = false;

    g_fr0_frame_cfg[4].frame_id             = 5;
    g_fr0_frame_cfg[4].ppit                 = false;
    g_fr0_frame_cfg[4].cycle_code           = 0x00;
    g_fr0_frame_cfg[4].channel_filter       = FR_CHANNEL_FILTER_A;
    g_fr0_frame_cfg[4].buffer_direction     = FR_BUFFER_DIRECTION_RECEIVE;
    g_fr0_frame_cfg[4].transmission_mode    = FR_TRANSMISSION_MODE_CONTINUOUS;
    g_fr0_frame_cfg[4].data_pointer         = 176;
    g_fr0_frame_cfg[4].payload_length       = 64;
    g_fr0_frame_cfg[4].msg_buffer_interrupt = true;
    g_fr0_frame_cfg[4].queue_table_enable   = false;

    g_fr0_frame_cfg[5].frame_id             = 6;
    g_fr0_frame_cfg[5].ppit                 = false;
    g_fr0_frame_cfg[5].cycle_code           = 0x00;
    g_fr0_frame_cfg[5].channel_filter       = FR_CHANNEL_FILTER_A;
    g_fr0_frame_cfg[5].buffer_direction     = FR_BUFFER_DIRECTION_RECEIVE;
    g_fr0_frame_cfg[5].transmission_mode    = FR_TRANSMISSION_MODE_CONTINUOUS;
    g_fr0_frame_cfg[5].data_pointer         = 208;
    g_fr0_frame_cfg[5].payload_length       = 64;
    g_fr0_frame_cfg[5].msg_buffer_interrupt = true;
    g_fr0_frame_cfg[5].queue_table_enable   = false;

    g_fr0_frame_cfg[6].frame_id             = 7;
    g_fr0_frame_cfg[6].ppit                 = false;
    g_fr0_frame_cfg[6].cycle_code           = 0x00;
    g_fr0_frame_cfg[6].channel_filter       = FR_CHANNEL_FILTER_A;
    g_fr0_frame_cfg[6].buffer_direction     = FR_BUFFER_DIRECTION_TRANSMIT;
    g_fr0_frame_cfg[6].transmission_mode    = FR_TRANSMISSION_MODE_CONTINUOUS;
    g_fr0_frame_cfg[6].data_pointer         = 240;
    g_fr0_frame_cfg[6].payload_length       = 64;
    g_fr0_frame_cfg[6].msg_buffer_interrupt = true;
    g_fr0_frame_cfg[6].queue_table_enable   = true;

    g_fr0_frame_cfg[7].frame_id             = 8;
    g_fr0_frame_cfg[7].ppit                 = false;
    g_fr0_frame_cfg[7].cycle_code           = 0x00;
    g_fr0_frame_cfg[7].channel_filter       = FR_CHANNEL_FILTER_A;
    g_fr0_frame_cfg[7].buffer_direction     = FR_BUFFER_DIRECTION_RECEIVE;
    g_fr0_frame_cfg[7].transmission_mode    = FR_TRANSMISSION_MODE_CONTINUOUS;
    g_fr0_frame_cfg[7].data_pointer         = 272;
    g_fr0_frame_cfg[7].payload_length       = 64;
    g_fr0_frame_cfg[7].msg_buffer_interrupt = true;
    g_fr0_frame_cfg[7].queue_table_enable   = false;

    g_fr0_frame_cfg[8].frame_id             = 17;
    g_fr0_frame_cfg[8].ppit                 = false;
    g_fr0_frame_cfg[8].cycle_code           = 0x00;
    g_fr0_frame_cfg[8].channel_filter       = FR_CHANNEL_FILTER_A;
    g_fr0_frame_cfg[8].buffer_direction     = FR_BUFFER_DIRECTION_TRANSMIT;
    g_fr0_frame_cfg[8].transmission_mode    = FR_TRANSMISSION_MODE_CONTINUOUS;
    g_fr0_frame_cfg[8].data_pointer         = 304;
    g_fr0_frame_cfg[8].payload_length       = 47;
    g_fr0_frame_cfg[8].msg_buffer_interrupt = true;
    g_fr0_frame_cfg[8].queue_table_enable   = false;

    g_fr0_frame_cfg[9].frame_id             = 18;
    g_fr0_frame_cfg[9].ppit                 = false;
    g_fr0_frame_cfg[9].cycle_code           = 0x00;
    g_fr0_frame_cfg[9].channel_filter       = FR_CHANNEL_FILTER_A;
    g_fr0_frame_cfg[9].buffer_direction     = FR_BUFFER_DIRECTION_RECEIVE;
    g_fr0_frame_cfg[9].transmission_mode    = FR_TRANSMISSION_MODE_CONTINUOUS;
    g_fr0_frame_cfg[9].data_pointer         = 328;
    g_fr0_frame_cfg[9].payload_length       = 47;
    g_fr0_frame_cfg[9].msg_buffer_interrupt = true;
    g_fr0_frame_cfg[9].queue_table_enable   = false;

    g_fr0_frame_cfg[10].frame_id             = 19;
    g_fr0_frame_cfg[10].ppit                 = false;
    g_fr0_frame_cfg[10].cycle_code           = 0x00;
    g_fr0_frame_cfg[10].channel_filter       = FR_CHANNEL_FILTER_A;
    g_fr0_frame_cfg[10].buffer_direction     = FR_BUFFER_DIRECTION_TRANSMIT;
    g_fr0_frame_cfg[10].transmission_mode    = FR_TRANSMISSION_MODE_CONTINUOUS;
    g_fr0_frame_cfg[10].data_pointer         = 352;
    g_fr0_frame_cfg[10].payload_length       = 48;
    g_fr0_frame_cfg[10].msg_buffer_interrupt = true;
    g_fr0_frame_cfg[10].queue_table_enable   = false;

    g_fr0_frame_cfg[11].frame_id             = 20;
    g_fr0_frame_cfg[11].ppit                 = false;
    g_fr0_frame_cfg[11].cycle_code           = 0x00;
    g_fr0_frame_cfg[11].channel_filter       = FR_CHANNEL_FILTER_A;
    g_fr0_frame_cfg[11].buffer_direction     = FR_BUFFER_DIRECTION_RECEIVE;
    g_fr0_frame_cfg[11].transmission_mode    = FR_TRANSMISSION_MODE_CONTINUOUS;
    g_fr0_frame_cfg[11].data_pointer         = 376;
    g_fr0_frame_cfg[11].payload_length       = 48;
    g_fr0_frame_cfg[11].msg_buffer_interrupt = true;
    g_fr0_frame_cfg[11].queue_table_enable   = false;
}

static void initialize_fr1_frame (void)
{
    g_fr1_frame_cfg[0].frame_id             = 4;
    g_fr1_frame_cfg[0].ppit                 = false;
    g_fr1_frame_cfg[0].cycle_code           = 0x00;
    g_fr1_frame_cfg[0].channel_filter       = FR_CHANNEL_FILTER_A;
    g_fr1_frame_cfg[0].buffer_direction     = FR_BUFFER_DIRECTION_TRANSMIT;
    g_fr1_frame_cfg[0].transmission_mode    = FR_TRANSMISSION_MODE_CONTINUOUS;
    g_fr1_frame_cfg[0].data_pointer         = 48;
    g_fr1_frame_cfg[0].payload_length       = 64;
    g_fr1_frame_cfg[0].msg_buffer_interrupt = true;
    g_fr1_frame_cfg[0].queue_table_enable   = false;

    g_fr1_frame_cfg[1].frame_id             = 5;
    g_fr1_frame_cfg[1].ppit                 = false;
    g_fr1_frame_cfg[1].cycle_code           = 0x00;
    g_fr1_frame_cfg[1].channel_filter       = FR_CHANNEL_FILTER_A;
    g_fr1_frame_cfg[1].buffer_direction     = FR_BUFFER_DIRECTION_TRANSMIT;
    g_fr1_frame_cfg[1].transmission_mode    = FR_TRANSMISSION_MODE_CONTINUOUS;
    g_fr1_frame_cfg[1].data_pointer         = 80;
    g_fr1_frame_cfg[1].payload_length       = 64;
    g_fr1_frame_cfg[1].msg_buffer_interrupt = true;
    g_fr1_frame_cfg[1].queue_table_enable   = false;

    g_fr1_frame_cfg[2].frame_id             = 6;
    g_fr1_frame_cfg[2].ppit                 = false;
    g_fr1_frame_cfg[2].cycle_code           = 0x00;
    g_fr1_frame_cfg[2].channel_filter       = FR_CHANNEL_FILTER_A;
    g_fr1_frame_cfg[2].buffer_direction     = FR_BUFFER_DIRECTION_TRANSMIT;
    g_fr1_frame_cfg[2].transmission_mode    = FR_TRANSMISSION_MODE_CONTINUOUS;
    g_fr1_frame_cfg[2].data_pointer         = 112;
    g_fr1_frame_cfg[2].payload_length       = 64;
    g_fr1_frame_cfg[2].msg_buffer_interrupt = true;
    g_fr1_frame_cfg[2].queue_table_enable   = false;

    g_fr1_frame_cfg[3].frame_id             = 1;
    g_fr1_frame_cfg[3].ppit                 = false;
    g_fr1_frame_cfg[3].cycle_code           = 0x00;
    g_fr1_frame_cfg[3].channel_filter       = FR_CHANNEL_FILTER_A;
    g_fr1_frame_cfg[3].buffer_direction     = FR_BUFFER_DIRECTION_RECEIVE;
    g_fr1_frame_cfg[3].transmission_mode    = FR_TRANSMISSION_MODE_CONTINUOUS;
    g_fr1_frame_cfg[3].data_pointer         = 144;
    g_fr1_frame_cfg[3].payload_length       = 64;
    g_fr1_frame_cfg[3].msg_buffer_interrupt = true;
    g_fr1_frame_cfg[3].queue_table_enable   = false;

    g_fr1_frame_cfg[4].frame_id             = 2;
    g_fr1_frame_cfg[4].ppit                 = false;
    g_fr1_frame_cfg[4].cycle_code           = 0x00;
    g_fr1_frame_cfg[4].channel_filter       = FR_CHANNEL_FILTER_A;
    g_fr1_frame_cfg[4].buffer_direction     = FR_BUFFER_DIRECTION_RECEIVE;
    g_fr1_frame_cfg[4].transmission_mode    = FR_TRANSMISSION_MODE_CONTINUOUS;
    g_fr1_frame_cfg[4].data_pointer         = 176;
    g_fr1_frame_cfg[4].payload_length       = 64;
    g_fr1_frame_cfg[4].msg_buffer_interrupt = true;
    g_fr1_frame_cfg[4].queue_table_enable   = false;

    g_fr1_frame_cfg[5].frame_id             = 3;
    g_fr1_frame_cfg[5].ppit                 = false;
    g_fr1_frame_cfg[5].cycle_code           = 0x00;
    g_fr1_frame_cfg[5].channel_filter       = FR_CHANNEL_FILTER_A;
    g_fr1_frame_cfg[5].buffer_direction     = FR_BUFFER_DIRECTION_RECEIVE;
    g_fr1_frame_cfg[5].transmission_mode    = FR_TRANSMISSION_MODE_CONTINUOUS;
    g_fr1_frame_cfg[5].data_pointer         = 208;
    g_fr1_frame_cfg[5].payload_length       = 64;
    g_fr1_frame_cfg[5].msg_buffer_interrupt = true;
    g_fr1_frame_cfg[5].queue_table_enable   = false;

    g_fr1_frame_cfg[6].frame_id             = 8;
    g_fr1_frame_cfg[6].ppit                 = false;
    g_fr1_frame_cfg[6].cycle_code           = 0x00;
    g_fr1_frame_cfg[6].channel_filter       = FR_CHANNEL_FILTER_A;
    g_fr1_frame_cfg[6].buffer_direction     = FR_BUFFER_DIRECTION_TRANSMIT;
    g_fr1_frame_cfg[6].transmission_mode    = FR_TRANSMISSION_MODE_CONTINUOUS;
    g_fr1_frame_cfg[6].data_pointer         = 240;
    g_fr1_frame_cfg[6].payload_length       = 64;
    g_fr1_frame_cfg[6].msg_buffer_interrupt = true;
    g_fr1_frame_cfg[6].queue_table_enable   = false;

    g_fr1_frame_cfg[7].frame_id             = 7;
    g_fr1_frame_cfg[7].ppit                 = false;
    g_fr1_frame_cfg[7].cycle_code           = 0x00;
    g_fr1_frame_cfg[7].channel_filter       = FR_CHANNEL_FILTER_A;
    g_fr1_frame_cfg[7].buffer_direction     = FR_BUFFER_DIRECTION_RECEIVE;
    g_fr1_frame_cfg[7].transmission_mode    = FR_TRANSMISSION_MODE_CONTINUOUS;
    g_fr1_frame_cfg[7].data_pointer         = 272;
    g_fr1_frame_cfg[7].payload_length       = 64;
    g_fr1_frame_cfg[7].msg_buffer_interrupt = true;
    g_fr1_frame_cfg[7].queue_table_enable   = false;

    g_fr1_frame_cfg[8].frame_id             = 18;
    g_fr1_frame_cfg[8].ppit                 = false;
    g_fr1_frame_cfg[8].cycle_code           = 0x00;
    g_fr1_frame_cfg[8].channel_filter       = FR_CHANNEL_FILTER_A;
    g_fr1_frame_cfg[8].buffer_direction     = FR_BUFFER_DIRECTION_TRANSMIT;
    g_fr1_frame_cfg[8].transmission_mode    = FR_TRANSMISSION_MODE_CONTINUOUS;
    g_fr1_frame_cfg[8].data_pointer         = 304;
    g_fr1_frame_cfg[8].payload_length       = 47;
    g_fr1_frame_cfg[8].msg_buffer_interrupt = true;
    g_fr1_frame_cfg[8].queue_table_enable   = false;

    g_fr1_frame_cfg[9].frame_id             = 17;
    g_fr1_frame_cfg[9].ppit                 = false;
    g_fr1_frame_cfg[9].cycle_code           = 0x00;
    g_fr1_frame_cfg[9].channel_filter       = FR_CHANNEL_FILTER_A;
    g_fr1_frame_cfg[9].buffer_direction     = FR_BUFFER_DIRECTION_RECEIVE;
    g_fr1_frame_cfg[9].transmission_mode    = FR_TRANSMISSION_MODE_CONTINUOUS;
    g_fr1_frame_cfg[9].data_pointer         = 328;
    g_fr1_frame_cfg[9].payload_length       = 47;
    g_fr1_frame_cfg[9].msg_buffer_interrupt = true;
    g_fr1_frame_cfg[9].queue_table_enable   = false;

    g_fr1_frame_cfg[10].frame_id             = 20;
    g_fr1_frame_cfg[10].ppit                 = false;
    g_fr1_frame_cfg[10].cycle_code           = 0x00;
    g_fr1_frame_cfg[10].channel_filter       = FR_CHANNEL_FILTER_A;
    g_fr1_frame_cfg[10].buffer_direction     = FR_BUFFER_DIRECTION_TRANSMIT;
    g_fr1_frame_cfg[10].transmission_mode    = FR_TRANSMISSION_MODE_CONTINUOUS;
    g_fr1_frame_cfg[10].data_pointer         = 352;
    g_fr1_frame_cfg[10].payload_length       = 48;
    g_fr1_frame_cfg[10].msg_buffer_interrupt = true;
    g_fr1_frame_cfg[10].queue_table_enable   = false;

    g_fr1_frame_cfg[11].frame_id             = 19;
    g_fr1_frame_cfg[11].ppit                 = false;
    g_fr1_frame_cfg[11].cycle_code           = 0x00;
    g_fr1_frame_cfg[11].channel_filter       = FR_CHANNEL_FILTER_A;
    g_fr1_frame_cfg[11].buffer_direction     = FR_BUFFER_DIRECTION_RECEIVE;
    g_fr1_frame_cfg[11].transmission_mode    = FR_TRANSMISSION_MODE_CONTINUOUS;
    g_fr1_frame_cfg[11].data_pointer         = 376;
    g_fr1_frame_cfg[11].payload_length       = 48;
    g_fr1_frame_cfg[11].msg_buffer_interrupt = true;
    g_fr1_frame_cfg[11].queue_table_enable   = false;
}
