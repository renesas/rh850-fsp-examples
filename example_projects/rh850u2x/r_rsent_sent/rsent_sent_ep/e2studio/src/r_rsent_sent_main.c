#include "r_ioport.h"
#include "r_rsent_sent.h"
#include "hal_data.h"
#include "r_rsent_sent_main.h"

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

void r_rsent_sent_fast_channel_message_receive_example (void)
{
    /* Set tick length to 1 uS in p_extend */
    memcpy(&g_sent_tg3_cfg_extend, &g_sent0_cfg_extend, sizeof(g_sent_tg3_cfg_extend));
    g_sent_tg3_cfg_extend.com_clk_cfg.bit.tti = 0U;
    g_sent_tg3_cfg_extend.com_clk_cfg.bit.ttf = 0U;

    /* Setup callback and p_extend for config structure */
    memcpy(&g_sent_tg3_cfg, &g_sent0_cfg, sizeof(g_sent_tg3_cfg));
    g_sent_tg3_cfg.p_callback = sent_callback;
    g_sent_tg3_cfg.p_extend   = &g_sent_tg3_cfg_extend;

    /* Set num of data nibble */
    uint32_t num_of_nibble = 1U;

    /* Set tick length to 3 uS */
    uint32_t tick_length = 3U;

    /* Open simulation */
    SENT_EMU_Open();

    g_sent_tg3_cfg_extend.com_clk_cfg.bit.tti = (tick_length - 1U) & 0x7F;
    g_sent_tg3_cfg.num_of_data_nibbles        =
        (sent_num_of_data_nibbles_t) (num_of_nibble - 1U);

    /* Initialize the RSENT module. */
    fsp_err_t err = R_RSENT_SENT_Open(&g_sent0_ctrl, &g_sent_tg3_cfg);

    /* Check if the RSENT module was initialized successfully */
    assert(FSP_SUCCESS == err);

    /* Setting to read fast channel messages into g_sent_fast_msg_buff */
    err = R_RSENT_SENT_FastMsgRead(&g_sent0_ctrl, &g_sent_fast_msg_buff[0], 16U);

    /* Ensure that the fast message read operation was successful */
    assert(FSP_SUCCESS == err);

    /* Start the receiving process */
    err = R_RSENT_SENT_Start(&g_sent0_ctrl);

    /* Ensure that the receiving process started successfully */
    assert(FSP_SUCCESS == err);

    /* Wait for RSENT to enter operation active mode */
    sent_status_t current_sent_status;
    do
    {
        R_RSENT_SENT_StatusGet(&g_sent0_ctrl, &current_sent_status);
    } while (SENT_STATUS_OPERATION_ACTIVE != current_sent_status);

    /* Start to sent SENT message */
    SENT_EMU_Start(&g_sent_tg3_tick_count_arr_1_nibble[0], tick_length);

    /* Wait small amount of time for the last message to be processed */
    R_RSENT_SENT_PORT_SoftwareDelay(1U, BSP_DELAY_UNITS_MILLISECONDS);

    while (1U != g_fast_channel_rx_complete_flag)
    {
        /* Wait until the fast channel message reception is complete */
    }

    /* Stop the receiving process */
    err = R_RSENT_SENT_Stop(&g_sent0_ctrl);

    /* Ensure that the receiving process stopped successfully */
    assert(FSP_SUCCESS == err);

    /* Close the RSENT module */
    err = R_RSENT_SENT_Close(&g_sent0_ctrl);

    /* Ensure successful closing of the RSENT module */
    assert(FSP_SUCCESS == err);
}

void sent_callback (sent_callback_args_t * p_args)
{
    /* Handle the SENT events */
    switch (p_args->event)
    {
        case SENT_EVENT_FAST_CHANNEL_RX_COMPLETE:
        {
            /* Fast channel message has been completely received */
            g_fast_channel_rx_complete_flag = 1U;
            break;
        }

        case SENT_EVENT_SLOW_CHANNEL_RX_COMPLETE:
        {
            /* Slow channel message has been completely received */
            g_slow_channel_rx_complete_flag = 1U;
            break;
        }

        default:
        {
            /* Handle other unexpected or unhandled events */
        }
    }
}

void r_rsent_sent_slow_channel_message_receive_example (void)
{
    /* Set tick length to 1 uS in p_extend */
    memcpy(&g_sent_tg4_cfg_extend, &g_sent0_cfg_extend, sizeof(g_sent_tg4_cfg_extend));
    g_sent_tg4_cfg_extend.com_clk_cfg.bit.tti = 0U;
    g_sent_tg4_cfg_extend.com_clk_cfg.bit.ttf = 0U;

    /* Setup callback and p_extend for config structure */
    memcpy(&g_sent_tg4_cfg, &g_sent0_cfg, sizeof(g_sent_tg4_cfg));
    g_sent_tg4_cfg.p_callback = sent_callback;
    g_sent_tg4_cfg.p_extend   = &g_sent_tg4_cfg_extend;

    /* Set tick length to 3 uS */
    uint32_t tick_length = 3U;

    /* Open simulation */
    SENT_EMU_Open();

    /* Set tick length for RSENT */
    g_sent_tg4_cfg_extend.com_clk_cfg.bit.tti = (tick_length - 1U) & 0x7F;

    g_sent_tg4_cfg.serial_message_format = SENT_SERIAL_MESSAGE_FORMAT_SHORT_SERIAL_MESSAGE;

    /* Initialize the RSENT module. */
    fsp_err_t err = R_RSENT_SENT_Open(&g_sent0_ctrl, &g_sent_tg4_cfg);

    /* Verify module initialization */
    assert(FSP_SUCCESS == err);

    /* Setting to read slow channel messages into g_sent_slow_msg_buff */
    err = R_RSENT_SENT_SlowMsgRead(&g_sent0_ctrl, (void *) (&g_sent_slow_msg_buff), 1U);

    /* Verify slow message read operation success */
    assert(FSP_SUCCESS == err);

    /* Start the receiving process */
    err = R_RSENT_SENT_Start(&g_sent0_ctrl);

    /* Verify receiving process started successfully */
    assert(FSP_SUCCESS == err);

    /* Define a variable to hold the status of the RSENT module */
    sent_status_t current_sent_status;
    do
    {
        R_RSENT_SENT_StatusGet(&g_sent0_ctrl, &current_sent_status);
    } while (SENT_STATUS_OPERATION_ACTIVE != current_sent_status);

    /* Start to sent SENT message */
    SENT_EMU_Start(&g_sent_tg4_tick_count_arr_short_serial_format[0], tick_length);

    while (1U != g_slow_channel_rx_complete_flag)
    {
        /* Wait until slow channel message reception is complete */
    }

    /* Stop the receiving process */
    err = R_RSENT_SENT_Stop(&g_sent0_ctrl);

    /* Verify receiving process stopped successfully */
    assert(FSP_SUCCESS == err);

    /* Close the RSENT module */
    err = R_RSENT_SENT_Close(&g_sent0_ctrl);

    /* Verify module closed successfully */
    assert(FSP_SUCCESS == err);
}

/* Set up TAUD in PWM mode to send SENT test messages */
void SENT_EMU_Open ()
{
    /* Setting clock for TAUD0 channel 0 and TAUD0 channel 1 is 10 MHz at 40 MHz input frequency */
    R_TAUD0->TAUDnTPS_b.TAUDnPRS3               = 0U;
    R_TAUD0->TAUDnBRS                           = 7U;
    R_TAUD0->TAUDnCMOR[0U].TAUDnCMOR_b.TAUDnCKS = 0x3U;
    R_TAUD0->TAUDnCMOR[0U].TAUDnCMOR_b.TAUDnCCS = 0U;
    R_TAUD0->TAUDnCMOR[1U].TAUDnCMOR_b.TAUDnCKS = 0x3U;
    R_TAUD0->TAUDnCMOR[1U].TAUDnCMOR_b.TAUDnCCS = 0U;

    /* Setting TAUD0 channel 0 as master channel */
    R_TAUD0->TAUDnCMOR[0U].TAUDnCMOR_b.TAUDnMAS = 1U;

    /* Trigger counter using software */
    R_TAUD0->TAUDnCMOR[0U].TAUDnCMOR_b.TAUDnSTS = 0U;

    /* Interval timer mode, interrupt generate at beginning of operation */
    R_TAUD0->TAUDnCMOR[0U].TAUDnCMOR_b.TAUDnMD = 0x1U;

    /* Setting TAUD0 channel 1 as slave channel */
    R_TAUD0->TAUDnCMOR[1U].TAUDnCMOR_b.TAUDnMAS = 0U;

    /* INTTAUDnIm of master channel is a start trigger */
    R_TAUD0->TAUDnCMOR[1U].TAUDnCMOR_b.TAUDnSTS = 0x4U;

    /* Start trigger during operation is valid */
    R_TAUD0->TAUDnCMOR[1U].TAUDnCMOR_b.TAUDnMD = 0x9U;

    /* Enable output TAUD0 channel 1 */
    /* Synchronous channel operation, Operating mode 1, Negative logic, Enables independent channel output mode */
    R_TAUD0->TAUDnTOM_b.TAUDnTOM01 = 1U;
    R_TAUD0->TAUDnTOC_b.TAUDnTOC01 = 0U;
    R_TAUD0->TAUDnTOL_b.TAUDnTOL01 = 1U;
    R_TAUD0->TAUDnTO_b.TAUDnTO01   = 1U;
    R_TAUD0->TAUDnTOE_b.TAUDnTOE01 = 1U;

    /* Enable TAUD0 Channel 1 interrupt with priority 12 */
    R_BSP_IrqCfgEnable(RSENT_SENT_TAUD0_CHANNEL1_IRQ, 0U, NULL);
}

void SENT_EMU_Start (const uint32_t * p_tick_arr, const uint32_t tick_length)
{
    g_sent_emu_tx_completed_flag = 0;

    /* Set pulse array pointer */
    gp_sent_emu_pulse_array     = p_tick_arr;
    g_sent_emu_tick_count_index = 1U;

    /* Setup SENT tick length */
    g_sent_emu_tick_length = tick_length;

    /* Setup initial pulse */
    R_TAUD0->TAUDnCDR[0].TAUDnCDR = (uint16_t) (gp_sent_emu_pulse_array[0] * tick_length * 10U - 1U);
    R_TAUD0->TAUDnCDR[1].TAUDnCDR = (uint16_t) (5U * tick_length * 10U - 1U);

    /* Start to sent SENT message */
    /* Simultaneous start TAUD0 channel 0 and TAUD0 channel 1 */
    R_TAUD0->TAUDnTS = 0x3U;

    while (1U != g_sent_emu_tx_completed_flag)
    {
        ;
    }
}

/**
 * @brief This function is used to archive the same effect as R_BSP_SoftwareDelay in vlab
 *
 * @param delay number of delay needed
 * @param units delay unit
 */
void R_RSENT_SENT_PORT_SoftwareDelay (uint32_t delay, bsp_delay_units_t units)
{
    switch (units)
    {
        case BSP_DELAY_UNITS_MICROSECONDS:
        {
            r_rsent_sent_port_delay_us(delay);
            break;
        }

        case BSP_DELAY_UNITS_MILLISECONDS:
        {
            r_rsent_sent_port_delay_us(delay * 1000U);
            break;
        }

        default:
        {
            /* Not support units */
        }
    }
}

/**
 * @brief This function is used to delay approximately 1 us
 *
 * @param delay_us number of us to delay
 */
__STATIC_INLINE void r_rsent_sent_port_delay_us (uint32_t delay_us)
{
    for (uint32_t i = 0U; i < delay_us; i++)
    {
        /* This loop is intended to achieve 1 uS every loop cycle */
        for (uint32_t j = 0U; j < RSENT_SENT_PORT_CPU_CLK_MHZ / RSENT_SENT_PORT_CPU_CYCLE_DELAY_PER_LOOP; j++)
        {
            volatile uint32_t tmp = 0;
            tmp++;
            (void) tmp;
        }
    }
}

/* ISR for TAUD0 channel 1 used to reload new pulse length and stop the TAUD when
 * encounter SENT_EMU_END_NIBBLE_MARK in tick count array */
void sent_emu_taud0_channel1_isr (void)
{
    /* Clear pending IRQ to make sure it doesn't fire again after exiting */
    R_BSP_IrqStatusClear(RSENT_SENT_TAUD0_CHANNEL1_IRQ);

    uint32_t current_pulse_length = gp_sent_emu_pulse_array[g_sent_emu_tick_count_index];

    /* Stop when all SENT frame are sent */
    if (SENT_EMU_END_NIBBLE_MARK == current_pulse_length)
    {
        /* Simultaneous stop TAUD0 channel 0 and TAUD0 channel 1 */
        R_TAUD0->TAUDnTS = 0x3U;

        /* Set tx completed flag to notify all frames had sent and start to check received SENT frame */
        g_sent_emu_tx_completed_flag = 1U;
    }

    /* Set tick count to TAUD0 channel 0 CDR register */
    R_TAUD0->TAUDnCDR[0].TAUDnCDR = (uint16_t) (current_pulse_length * g_sent_emu_tick_length * 10U - 1U);

    /* Increase tick count index */
    g_sent_emu_tick_count_index++;
}
