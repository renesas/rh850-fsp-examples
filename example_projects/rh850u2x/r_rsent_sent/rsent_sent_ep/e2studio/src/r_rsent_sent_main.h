#ifndef R_RSENT_SENT_MAIN_H_
#define R_RSENT_SENT_MAIN_H_

#include "hal_data.h"
#define SENT_EMU_END_NIBBLE_MARK                    (0xFFFFFFFF)
#define RSENT_FAST_MSG_BUFF_DEEP                    (16U)
#define RSENT_SLOW_MSG_BUFF_DEEP                    (3U)

/* Macros used for vlab delay */
#define RSENT_SENT_PORT_CPU_CLK_MHZ                 (240U)
#define RSENT_SENT_PORT_CPU_CYCLE_DELAY_PER_LOOP    (10U)

/* TAUD0/TAUD1 IRQ used for creates SENT test signal */
#define RSENT_SENT_TAUD0_CHANNEL1_IRQ               ((IRQn_Type) INTTAUD0I1_IRQn)

/***********************************************************************************************************************
 * Private global variables and functions
 **********************************************************************************************************************/
static void r_rsent_sent_port_delay_us(uint32_t delay_us);

/* Tick count array which is define the SENT messages is sent by TAUD */
uint32_t g_sent_tg3_tick_count_arr_1_nibble[] =
{
    56, 22, 13, 27, 56, 22, 13,
    27, 56, 22, 13, 27, 56, 22,13,  27, 56, 22, 13, 27, 56, 22, 13, 27, 56,
    22, 13, 27, 56, 22, 13, 27,56,  22, 13, 27, 56, 22, 13, 27, 56, 22, 13,
    27, 56, 22, 13, 27, 56, 22,13,  27, 56, 22, 13, 27, 56, 22, 13, 27, 56,
    22, 13, 27, 56, 56, SENT_EMU_END_NIBBLE_MARK
};

/* Tick count array which is define the SENT messages is sent by TAUD */
uint32_t g_sent_tg4_tick_count_arr_short_serial_format[] =
{
    56, 27, 12, 12, 12, 12, 12, 12, 17, \
    56, 15, 12, 12, 12, 12, 12, 13, 17, \
    56, 19, 12, 12, 12, 12, 12, 14, 17, \
    56, 15, 12, 12, 12, 12, 12, 15, 17, \
    56, 19, 12, 12, 12, 12, 12, 16, 17, \
    56, 15, 12, 12, 12, 12, 12, 17, 17, \
    56, 19, 12, 12, 12, 12, 12, 18, 17, \
    56, 19, 12, 12, 12, 12, 12, 19, 17, \
    56, 19, 12, 12, 12, 12, 12, 20, 17, \
    56, 19, 12, 12, 12, 12, 12, 21, 17, \
    56, 15, 12, 12, 12, 12, 12, 22, 17, \
    56, 15, 12, 12, 12, 12, 12, 23, 17, \
    56, 19, 12, 12, 12, 12, 12, 24, 17, \
    56, 19, 12, 12, 12, 12, 12, 25, 17, \
    56, 15, 12, 12, 12, 12, 12, 26, 17, \
    56, 19, 12, 12, 12, 12, 12, 27, 17, 56, 56, SENT_EMU_END_NIBBLE_MARK
};
rsent_sent_extended_cfg_t g_sent_tg3_cfg_extend;
sent_cfg_t                g_sent_tg3_cfg;

rsent_sent_extended_cfg_t g_sent_tg4_cfg_extend;
sent_cfg_t                g_sent_tg4_cfg;
void sent_emu_taud0_channel1_isr(void);

/* Create buffer to store RSENT_SENT_FAST_MSG_TRANSFER_LENGTH fast channel messages */
rsent_sent_fast_msg_t g_sent_fast_msg_buff[RSENT_FAST_MSG_BUFF_DEEP] = {0};

/* Create buffer to store RSENT_SENT_SLOW_MSG_TRANSFER_LENGTH fast channel messages */
rsent_sent_slow_msg_t g_sent_slow_msg_buff[RSENT_SLOW_MSG_BUFF_DEEP] = {0};

/* Flag which is set in rsent_callback when it is called with SENT_EVENT_FAST_CHANNEL_RX_COMPLETE event code */
volatile uint32_t g_fast_channel_rx_complete_flag = 0U;

/* Flag which is set in rsent_callback when it is called with SENT_EVENT_SLOW_CHANNEL_RX_COMPLETE event code */
volatile uint32_t g_slow_channel_rx_complete_flag = 0U;

/* Flag which is set to 1 when all sent messages is sent by TAUD */
volatile uint32_t g_sent_emu_tx_completed_flag = 0;

/* Flag which is set to 1 when in RSENT callback when receive complete */
volatile uint32_t g_sent_emu_counting_completed_flag = 0;

/* Array stores pulses to be sent by TAUD. This array is set in SENT_EMU_Start() and used in TAUD callback function */
const uint32_t * gp_sent_emu_pulse_array = NULL;

/* Tick count index increased everytime TAUD callback is called.
 * The value of this variable is used to get pulse width value from tick array */
volatile uint32_t g_sent_emu_tick_count_index = 0;

/* The tick length of SENT message output by TAUD is calculated by multiplied this value with 1 uS */
uint32_t g_sent_emu_tick_length = 1;

/* Example: fast/slow channel message */
void r_rsent_sent_fast_channel_message_receive_example(void);
void r_rsent_sent_slow_channel_message_receive_example(void);
void sent_callback(sent_callback_args_t * p_args);
void SENT_EMU_Open();
void SENT_EMU_Start(const uint32_t * p_tick_arr, const uint32_t tick_length);
void R_RSENT_SENT_PORT_SoftwareDelay(uint32_t delay, bsp_delay_units_t units);

#endif                                 /* R_RSENT_SENT_MAIN_H_ */
