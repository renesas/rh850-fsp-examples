#include "hal_data.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define EMU3S_SECTOR_NUM    (6U)
/***********************************************************************************************************************
 * Function prototypes
 **********************************************************************************************************************/

void emu3s_vector_control_basic_example(void);
void emu3s_rectangle_wave_basic_example(void);
void emu3s_ip3_rectangle_wave_basic_example(void);

static void emu3s_vector_control_callback(emu3s_callback_args_t * p_args);
static void emu3s_rectangle_wave_callback(emu3s_callback_args_t * p_args);
static void emu3s_ip3_rectangle_wave_callback(emu3s_callback_args_t * p_args);

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/
static volatile uint8_t g_isr_flag   = 0U;
static volatile uint8_t g_cmp0_index = 0U;
static volatile uint8_t g_phase_rot  = 0U;
static uint16_t         g_sw_angle   = 0U;

static emu3s_rect_pattern_t g_rect_pattern[6] =
{
    /* Step 0 */ {EMU3S_RECTANGLE_LOW_LEVEL,  EMU3S_RECTANGLE_HIGH_LEVEL,  EMU3S_RECTANGLE_LOW_LEVEL    },

    /* Step 1 */ {EMU3S_RECTANGLE_LOW_LEVEL,  EMU3S_RECTANGLE_HIGH_LEVEL,  EMU3S_RECTANGLE_HIGH_LEVEL   },

    /* Step 2 */ {EMU3S_RECTANGLE_LOW_LEVEL,  EMU3S_RECTANGLE_LOW_LEVEL,   EMU3S_RECTANGLE_HIGH_LEVEL   },

    /* Step 3 */ {EMU3S_RECTANGLE_HIGH_LEVEL, EMU3S_RECTANGLE_LOW_LEVEL,   EMU3S_RECTANGLE_HIGH_LEVEL   },

    /* Step 4 */ {EMU3S_RECTANGLE_HIGH_LEVEL, EMU3S_RECTANGLE_LOW_LEVEL,   EMU3S_RECTANGLE_LOW_LEVEL    },

    /* Step 5 */ {EMU3S_RECTANGLE_HIGH_LEVEL, EMU3S_RECTANGLE_HIGH_LEVEL,  EMU3S_RECTANGLE_LOW_LEVEL    },
};

static uint16_t g_cmp0_table[] =
{
    0x0D55,
    0x0000,
    0x02AA,
    0x0555,
    0x0800,
    0x0AAA,
};

static emu3s_ip3_cmp_table_t g_phase_u_cmp_table =
{
    .phase_entry =
    {
        {0 * 128,  EMU3S_RECTANGLE_LOW_LEVEL   },
        {1 * 128,  EMU3S_RECTANGLE_HIGH_LEVEL  },
        {2 * 128,  EMU3S_RECTANGLE_LOW_LEVEL   },
        {3 * 128,  EMU3S_RECTANGLE_HIGH_LEVEL  },
        {4 * 128,  EMU3S_RECTANGLE_LOW_LEVEL   },
        {5 * 128,  EMU3S_RECTANGLE_HIGH_LEVEL  },
        {6 * 128,  EMU3S_RECTANGLE_LOW_LEVEL   },
        {7 * 128,  EMU3S_RECTANGLE_HIGH_LEVEL  },
        {8 * 128,  EMU3S_RECTANGLE_LOW_LEVEL   },
        {9 * 128,  EMU3S_RECTANGLE_HIGH_LEVEL  },
        {10 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {11 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },
        {12 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {13 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },
        {14 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {15 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },
        {16 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {17 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },
        {18 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {19 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },
        {20 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {21 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },
        {22 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {23 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },
        {24 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {25 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },
        {26 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {27 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },
        {28 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {29 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },
        {30 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {31 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  }
    }
};

static emu3s_ip3_cmp_table_t g_phase_v_cmp_table =
{
    .phase_entry =
    {
        {0 * 128,  EMU3S_RECTANGLE_LOW_LEVEL   },
        {1 * 128,  EMU3S_RECTANGLE_LOW_LEVEL   },
        {2 * 128,  EMU3S_RECTANGLE_HIGH_LEVEL  },
        {3 * 128,  EMU3S_RECTANGLE_HIGH_LEVEL  },

        {4 * 128,  EMU3S_RECTANGLE_LOW_LEVEL   },
        {5 * 128,  EMU3S_RECTANGLE_LOW_LEVEL   },
        {6 * 128,  EMU3S_RECTANGLE_HIGH_LEVEL  },
        {7 * 128,  EMU3S_RECTANGLE_HIGH_LEVEL  },

        {8 * 128,  EMU3S_RECTANGLE_LOW_LEVEL   },
        {9 * 128,  EMU3S_RECTANGLE_LOW_LEVEL   },
        {10 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },
        {11 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },

        {12 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {13 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {14 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },
        {15 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },

        {16 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {17 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {18 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },
        {19 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },

        {20 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {21 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {22 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },
        {23 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },

        {24 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {25 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {26 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },
        {27 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },

        {28 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {29 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {30 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },
        {31 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  }
    }
};

static emu3s_ip3_cmp_table_t g_phase_w_cmp_table =
{
    .phase_entry =
    {
        {0 * 128,  EMU3S_RECTANGLE_LOW_LEVEL   },
        {1 * 128,  EMU3S_RECTANGLE_LOW_LEVEL   },
        {2 * 128,  EMU3S_RECTANGLE_LOW_LEVEL   },
        {3 * 128,  EMU3S_RECTANGLE_LOW_LEVEL   },

        {4 * 128,  EMU3S_RECTANGLE_HIGH_LEVEL  },
        {5 * 128,  EMU3S_RECTANGLE_HIGH_LEVEL  },
        {6 * 128,  EMU3S_RECTANGLE_HIGH_LEVEL  },
        {7 * 128,  EMU3S_RECTANGLE_HIGH_LEVEL  },

        {8 * 128,  EMU3S_RECTANGLE_LOW_LEVEL   },
        {9 * 128,  EMU3S_RECTANGLE_LOW_LEVEL   },
        {10 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {11 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },

        {12 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },
        {13 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },
        {14 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },
        {15 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },

        {16 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {17 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {18 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {19 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },

        {20 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },
        {21 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },
        {22 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },
        {23 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },

        {24 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {25 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {26 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },
        {27 * 128, EMU3S_RECTANGLE_LOW_LEVEL   },

        {28 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },
        {29 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },
        {30 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  },
        {31 * 128, EMU3S_RECTANGLE_HIGH_LEVEL  }
    }
};

tsg3_instance_ctrl_t g_tsg30_example_ctrl;

/** TSG3 extended configuration */
const tsg3_extended_cfg_t g_tsg30_example_extended_cfg =
{
    .unit           = TSG3_UNIT_0,
    .operation_mode = TSG3_OPERATION_MODE_HT_PWM,
    .count_clock    = TSG3_COUNT_CLOCK_PCLK,

    .period_counts    = 10000,
    .deadtime_forward = 500,
    .deadtime_reverse = 500,

    /* Output Pin Configuration */
    .output_pin_o6                       =
    {
        .output_control = TSG3_OUTPUT_CONTROL_DISABLE,
        .output_level   = TSG3_OUTPUT_LEVEL_NORMAL,
        .active_level   = TSG3_ACTIVE_LEVEL_HIGH,
        .latch_level    = TSG3_LATCH_LEVEL_LOW
    },
    .output_pin_o5                       =
    {
        .output_control = TSG3_OUTPUT_CONTROL_DISABLE,
        .output_level   = TSG3_OUTPUT_LEVEL_NORMAL,
        .active_level   = TSG3_ACTIVE_LEVEL_HIGH,
        .latch_level    = TSG3_LATCH_LEVEL_LOW
    },
    .output_pin_o4                       =
    {
        .output_control = TSG3_OUTPUT_CONTROL_DISABLE,
        .output_level   = TSG3_OUTPUT_LEVEL_NORMAL,
        .active_level   = TSG3_ACTIVE_LEVEL_HIGH,
        .latch_level    = TSG3_LATCH_LEVEL_LOW
    },
    .output_pin_o3                       =
    {
        .output_control = TSG3_OUTPUT_CONTROL_DISABLE,
        .output_level   = TSG3_OUTPUT_LEVEL_NORMAL,
        .active_level   = TSG3_ACTIVE_LEVEL_HIGH,
        .latch_level    = TSG3_LATCH_LEVEL_LOW
    },
    .output_pin_o2                       =
    {
        .output_control = TSG3_OUTPUT_CONTROL_DISABLE,
        .output_level   = TSG3_OUTPUT_LEVEL_NORMAL,
        .active_level   = TSG3_ACTIVE_LEVEL_HIGH,
        .latch_level    = TSG3_LATCH_LEVEL_LOW
    },
    .output_pin_o1                       =
    {
        .output_control = TSG3_OUTPUT_CONTROL_DISABLE,
        .output_level   = TSG3_OUTPUT_LEVEL_NORMAL,
        .active_level   = TSG3_ACTIVE_LEVEL_HIGH,
        .latch_level    = TSG3_LATCH_LEVEL_LOW
    },

    /* Special Output Pin Configuration (TSG3nO7 and TSG3nO0) */
    .output_pin_o7_adc_signal      = TSG3_O7_SIGNAL_ADC_TRIGGER,
    .output_pin_o0_counter_signal  = TSG3_O0_SIGNAL_18BIT_COUNTER,
    .diagnostic_output_pulse_width = TSG3_DIAGNOSTIC_PULSE_WIDTH_8_CLOCK,

    /* Error/Warning Interrupt Configuration */
    .error_interrupt_enable              = TSG3_INTERRUPT_CONTROL_DISABLE,
    .warning_interrupt_enable            = TSG3_INTERRUPT_CONTROL_DISABLE,
    .o5_o6_simultaneous_active_detection = TSG3_INTERRUPT_CONTROL_DISABLE,
    .o3_o4_simultaneous_active_detection = TSG3_INTERRUPT_CONTROL_DISABLE,
    .o1_o2_simultaneous_active_detection = TSG3_INTERRUPT_CONTROL_DISABLE,

    /* Peak/Valley Interrupt Configuration */
    .peak_interrupt_enable         = TSG3_INTERRUPT_CONTROL_DISABLE,
    .valley_interrupt_enable       = TSG3_INTERRUPT_CONTROL_DISABLE,
    .peak_valley_int_skipping_rate = TSG3_INT_SKIPPING_RATE_1_1,

    /* Rewrite Mode Configuration */
    .rewrite_method_selection = TSG3_REWRITE_MODE_SIMULTANEOUS,
    .reload_timing_selection  = TSG3_RELOAD_TIMING_PEAK_VALLEY,
    .peak_reload_enable       = TSG3_RELOAD_CONTROL_ENABLE,
    .valley_reload_enable     = TSG3_RELOAD_CONTROL_DISABLE,

    /* A/D Conversion Trigger Configuration */
    .adc_trigger_0_events        = (tsg3_adc_trigger_t) (TSG3_ADC_TRIGGER_NONE),
    .adc_trigger_1_events        = (tsg3_adc_trigger_t) (TSG3_ADC_TRIGGER_NONE),
    .adc_trigger_0_skipping_rate = TSG3_ADC_SKIPPING_RATE_1_1,
    .adc_trigger_1_skipping_rate = TSG3_ADC_SKIPPING_RATE_1_1,
    .dcmp0e_value                = 0,
    .dcmp1e_value                = 0,
    .dcmp2e_value                = 0,

    /* Compare Match Configuration */
    .compare_match_values                =
    {
        .cmp1e_value  = 0,
        .cmp2e_value  = 0,
        .cmp3e_value  = 0,
        .cmp4e_value  = 0,
        .cmp5e_value  = 0,
        .cmp6e_value  = 0,
        .cmp7e_value  = 0,
        .cmp8e_value  = 0,
        .cmp9e_value  = 0,
        .cmp10e_value = 0,
        .cmp11e_value = 0,
        .cmp12e_value = 0,
    },

    /* Duty Cycle Configuration */
    .u_phase_duty_cycle = 0,
    .v_phase_duty_cycle = 0,
    .w_phase_duty_cycle = 0,

    /* Triangular Wave Control Mode Configuration */
    .triangular_wave_mode                = TSG3_TRIANGULAR_WAVE_SYMMETRIC,

    /* Asymmetric Duty Cycle Configuration (used when triangular_wave_mode = asymmetric) */
    .u_phase_asymmetric_duty             =
    {
        .cmp_odd_timing  = 0,
        .cmp_even_timing = 0,
    },
    .v_phase_asymmetric_duty             =
    {
        .cmp_odd_timing  = 0,
        .cmp_even_timing = 0,
    },
    .w_phase_asymmetric_duty             =
    {
        .cmp_odd_timing  = 0,
        .cmp_even_timing = 0,
    },

    /* Compare Match Interrupt Skipping Configuration */
    .compare_match_i3_skipping_rate = TSG3_INT_SKIPPING_RATE_1_1,
    .compare_match_i4_skipping_rate = TSG3_INT_SKIPPING_RATE_1_1,

    /* Interrupt Configuration */
#if (BSP_IRQ_DISABLED != (BSP_IRQ_DISABLED))
    .cmp_match_0_irq                     = (VECTOR_NUMBER_INTTSG30I0),
#else
    .cmp_match_0_irq                     = FSP_INVALID_VECTOR,
#endif
    .cmp_match_0_ipl                     = (BSP_IRQ_DISABLED),
#if (BSP_IRQ_DISABLED != (BSP_IRQ_DISABLED))
    .cmp_match_1_irq                     = (VECTOR_NUMBER_INTTSG30I1),
#else
    .cmp_match_1_irq                     = FSP_INVALID_VECTOR,
#endif
    .cmp_match_1_ipl                     = (BSP_IRQ_DISABLED),
#if (BSP_IRQ_DISABLED != (BSP_IRQ_DISABLED))
    .cmp_match_2_irq                     = (VECTOR_NUMBER_INTTSG30I2),
#else
    .cmp_match_2_irq                     = FSP_INVALID_VECTOR,
#endif
    .cmp_match_2_ipl                     = (BSP_IRQ_DISABLED),
#if (BSP_IRQ_DISABLED != (BSP_IRQ_DISABLED))
    .cmp_match_3_irq                     = (VECTOR_NUMBER_INTTSG30I3),
#else
    .cmp_match_3_irq                     = FSP_INVALID_VECTOR,
#endif
    .cmp_match_3_ipl                     = (BSP_IRQ_DISABLED),
#if (BSP_IRQ_DISABLED != (BSP_IRQ_DISABLED))
    .cmp_match_4_irq                     = (VECTOR_NUMBER_INTTSG30I4),
#else
    .cmp_match_4_irq                     = FSP_INVALID_VECTOR,
#endif
    .cmp_match_4_ipl                     = (BSP_IRQ_DISABLED),
#if (BSP_IRQ_DISABLED != (BSP_IRQ_DISABLED))
    .cmp_match_5_irq                     = (VECTOR_NUMBER_INTTSG30I5),
#else
    .cmp_match_5_irq                     = FSP_INVALID_VECTOR,
#endif
    .cmp_match_5_ipl                     = (BSP_IRQ_DISABLED),
#if (BSP_IRQ_DISABLED != (BSP_IRQ_DISABLED))
    .cmp_match_6_irq                     = (VECTOR_NUMBER_INTTSG30I6),
#else
    .cmp_match_6_irq                     = FSP_INVALID_VECTOR,
#endif
    .cmp_match_6_ipl                     = (BSP_IRQ_DISABLED),
#if (BSP_IRQ_DISABLED != (BSP_IRQ_DISABLED))
    .cmp_match_7_irq                     = (VECTOR_NUMBER_INTTSG30I7),
#else
    .cmp_match_7_irq                     = FSP_INVALID_VECTOR,
#endif
    .cmp_match_7_ipl                     = (BSP_IRQ_DISABLED),
#if (BSP_IRQ_DISABLED != (BSP_IRQ_DISABLED))
    .cmp_match_8_irq                     = (VECTOR_NUMBER_INTTSG30I8),
#else
    .cmp_match_8_irq                     = FSP_INVALID_VECTOR,
#endif
    .cmp_match_8_ipl                     = (BSP_IRQ_DISABLED),
#if (BSP_IRQ_DISABLED != (BSP_IRQ_DISABLED))
    .cmp_match_9_irq                     = (VECTOR_NUMBER_INTTSG30I9),
#else
    .cmp_match_9_irq                     = FSP_INVALID_VECTOR,
#endif
    .cmp_match_9_ipl                     = (BSP_IRQ_DISABLED),
#if (BSP_IRQ_DISABLED != (BSP_IRQ_DISABLED))
    .cmp_match_10_irq                    = (VECTOR_NUMBER_INTTSG30I10),
#else
    .cmp_match_10_irq                    = FSP_INVALID_VECTOR,
#endif
    .cmp_match_10_ipl                    = (BSP_IRQ_DISABLED),
#if (BSP_IRQ_DISABLED != (BSP_IRQ_DISABLED))
    .cmp_match_11_irq                    = (VECTOR_NUMBER_INTTSG30I11),
#else
    .cmp_match_11_irq                    = FSP_INVALID_VECTOR,
#endif
    .cmp_match_11_ipl                    = (BSP_IRQ_DISABLED),
#if (BSP_IRQ_DISABLED != (BSP_IRQ_DISABLED))
    .cmp_match_12_irq                    = (VECTOR_NUMBER_INTTSG30I12),
#else
    .cmp_match_12_irq                    = FSP_INVALID_VECTOR,
#endif
    .cmp_match_12_ipl                    = (BSP_IRQ_DISABLED),
#if (BSP_IRQ_DISABLED != (BSP_IRQ_DISABLED))
    .peak_irq                            = (VECTOR_NUMBER_INTTSG30IPEK),
#else
    .peak_irq                            = FSP_INVALID_VECTOR,
#endif
    .peak_ipl                            = (BSP_IRQ_DISABLED),
#if (BSP_IRQ_DISABLED != (BSP_IRQ_DISABLED))
    .valley_irq                          = (VECTOR_NUMBER_INTTSG30IVLY),
#else
    .valley_irq                          = FSP_INVALID_VECTOR,
#endif
    .valley_ipl                          = (BSP_IRQ_DISABLED),
#if (BSP_IRQ_DISABLED != (BSP_IRQ_DISABLED))
    .error_irq                           = (VECTOR_NUMBER_INTTSG30IER),
#else
    .error_irq                           = FSP_INVALID_VECTOR,
#endif
    .error_ipl                           = (BSP_IRQ_DISABLED),
#if (BSP_IRQ_DISABLED != (BSP_IRQ_DISABLED))
    .warning_irq                         = (VECTOR_NUMBER_INTTSG30IWN),
#else
    .warning_irq                         = FSP_INVALID_VECTOR,
#endif
    .warning_ipl                         = (BSP_IRQ_DISABLED),

#if ((1) == TSG3_CFG_RELOAD_BY_DMA_ENABLE)
    .p_transfer                          = &FSP_NOT_DEFINED,
#endif
};

/** TSG3 interface configuration */
const timer_cfg_t g_tsg30_example_cfg =
{
    .p_callback = NULL,
    .p_context  = NULL,
    .p_extend   = &g_tsg30_example_extended_cfg
};

/** Instance structure to use this module. */
const timer_instance_t g_tsg30_example =
{
    .p_ctrl = &g_tsg30_example_ctrl,
    .p_cfg  = &g_tsg30_example_cfg,
    .p_api  = &g_timer_on_tsg3
};
emu3s_design_parameter_t g_emu3s0_example_design =
{
    .f_current_omega       = 300.0F,
    .f_current_zeta        = 0.707F,
    .f_current_ctrl_period = (1.0F) / (20.0F * 1000.0F),
};

emu3s_motor_parameter_t g_emu3s0_example_motor =
{
    .u2_mtr_pp = 4,
    .f4_mtr_r  = 1.25F,
    .f4_mtr_ld = 0.0013F,
    .f4_mtr_lq = 0.0013F,
    .f4_mtr_m  = 0.01119F,
    .f4_mtr_j  = 0.000003666F,
};

emu3s_pi_params_t g_emu3s0_example_pi_params =
{
    .d_axis_kp0          = 1,
    .d_axis_kp           = 0,
    .d_axis_ki           = 0,
    .d_axis_max_integral = 12000,
    .d_axis_max_voltage  = 13860,
    .q_axis_kp0          = 1,
    .q_axis_kp           = 0,
    .q_axis_ki           = 0,
    .q_axis_max_integral = 12000,
    .q_axis_max_voltage  = 13860,
};

emu3s_encd_param_t g_emu3s0_example_encd_param =
{
    .u2_encd_ppr     = 1024,
    .u2_encd_cpr     = 1024 * 4U,
    .u2_encd_max_cnt = 4096,
    .f_encd_ratio    = (1024.0F * 4.0F) / 4096.0F,
};

emu3s_iir_params_t g_emu3s0_example_iir_ch0_params =
{
    .iir_input_coefficient               = (int32_t) 65536,
    .iir_input_feedforward_coefficient_0 = (int16_t) 16384,
    .iir_input_feedforward_coefficient_1 = (int16_t) 16384,
    .iir_input_feedforward_coefficient_2 = (int16_t) 16384,
    .iir_input_feedback_coefficient_0    = (int16_t) 16384,
    .iir_input_feedback_coefficient_1    = (int16_t) 16384,
    .iir_output_coefficient              = (int32_t) 65536,
};

emu3s_iir_params_t g_emu3s0_example_iir_ch1_params =
{
    .iir_input_coefficient               = (int32_t) 65536,
    .iir_input_feedforward_coefficient_0 = (int16_t) 16384,
    .iir_input_feedforward_coefficient_1 = (int16_t) 16384,
    .iir_input_feedforward_coefficient_2 = (int16_t) 16384,
    .iir_input_feedback_coefficient_0    = (int16_t) 16384,
    .iir_input_feedback_coefficient_1    = (int16_t) 16384,
    .iir_output_coefficient              = (int32_t) 65536,
};

emu3s_iir_params_t g_emu3s0_example_iir_ch2_params =
{
    .iir_input_coefficient               = (int32_t) 65536,
    .iir_input_feedforward_coefficient_0 = (int16_t) 16384,
    .iir_input_feedforward_coefficient_1 = (int16_t) 16384,
    .iir_input_feedforward_coefficient_2 = (int16_t) 16384,
    .iir_input_feedback_coefficient_0    = (int16_t) 16384,
    .iir_input_feedback_coefficient_1    = (int16_t) 16384,
    .iir_output_coefficient              = (int32_t) 65536,
};

const emu3s_extended_cfg_t g_emu3s0_example_cfg_extend =
{
    /* Common control setting. */
    /* IP Startup Trigger Control. */
    .ip_startup_trigger_skip_en  = EMU3S_IP_STARTUP_TRIGGER_SKIP_DISABLE,
    .num_skip_pwm_ip_trigger     = 0,
    .num_skip_pi_control_trigger = 0,
    .num_skip_input_ip_trigger   = 0,
    .num_skip_ad_startup_trigger = 0,
    .rectangle_ip_startup_src    = EMU3S_RECTANGLE_STARTUP_TRIGGER_SOFTWARE,
    .err_detection_check         = EMU3S_EDC_ENABLE,
    .clk_hbus_cmp_err            = EMU3S_ERR_NOTIFY_ENABLE,
    .clk_hsb_cmp_err             = EMU3S_ERR_NOTIFY_ENABLE,
    .edc_2bit_err                = EMU3S_ERR_NOTIFY_ENABLE,
    .edc_1bit_err                = EMU3S_ERR_NOTIFY_ENABLE,

    /* A/D Conversion Control and Angle Value Latch Control. */
    .ad_startup_src_select           = ((1U << 8) | 0U),
    .ad_sampling_start_select        = (0U),
    .mofs_counter                    = 0,
    .mtrg_counter                    = 0,
    .number_of_startup               = 1,
    .ad_startup_trigger_mask         = (0U),
    .angle_latch_delay_counter       = 550,
    .ad_conversion_delay_counter     = 550,
    .ad_completion_resume_select     = EMU3S_AD_COMPLETION_RESUME_AD_CONVERTER_COMPLETED_SIGNAL,
    .f_ad_resolution                 = 4096,
    .ad_completion_trigger_mask_ctrl = EMU3S_AD_COMPLETION_TRIGGER_CONTROL_DISABLE,
    .ad_completion_trigger_mask      = (0U),
    .ad_completion_trigger_skip      = EMU3S_AD_COMPLETION_TRIGGER_SKIP_DISABLE,
    .adtrg0_skip_cycles              = 0,
    .adtrg1_skip_cycles              = 0,
    .adtrg0_trigger_source_use       = EMU3S_ADTRG0_TRIGGER_SOURCE_USE_AD_COMPLETION_TRIGGER,
    .ad_completion_trigger_output    = EMU3S_AD_COMPLETION_TRIGGER_OUTPUT_AD_COMPLETION_TRIGGER_AFTER_MASKING,
    .ad_data0_input                  = EMU3S_AD_DATA_0_INPUT_SELECT_AD0_DATA,
    .ad_data1_input                  = EMU3S_AD_DATA_1_INPUT_SELECT_AD1_DATA,
    .ad_data2_input                  = EMU3S_AD_DATA_2_INPUT_SELECT_AD2_DATA,

    /* ABZ Encoder counter. */
    .abz_signal                                     = EMU3S_ABZ_SIGNAL_FROM_EXTERNAL_PORT,

    /* Resolver Angle Measurement Timer. */
    .resolver_measure_timer_interval_setting        = EMU3S_CAPTURE_RISING_Z_PHASE,

    /* Angle generation IP. */
    .angle_ip_src_select     = EMU3S_ANGLE_INFO_SELECT_SOFTWARE_INPUT,
    .input_mech_angle_offset = 0,
    .resolver_pole_pairs     = 1,

    /* IIR Filter. */
    .input_ip_iir_filter_select                     = EMU3S_INPUT_IP_IIR_FILTER_APPLY_AD_VALUE,

    /* Configuration for dq currents filter. */
    .iir_filter_ch0_currents_startup_trigger_select = EMU3S_IIR_FILTER_CH0_STARTUP_SOFTWARE_OF_IIR_FILTER,
    .iir_filter_ch0_currents_data_select            = EMU3S_IIR_FILTER_CURRENTS_DATA_FROM_D_AXIS_CURRENT,
    .iir_filter_ch1_currents_startup_trigger_select = EMU3S_IIR_FILTER_CH1_STARTUP_SOFTWARE_OF_IIR_FILTER,
    .iir_filter_ch1_currents_data_select            = EMU3S_IIR_FILTER_CURRENTS_DATA_FROM_Q_AXIS_CURRENT,

    /* Configuration for UVW AD values filter. */
    .iir_filter_ad0_startup_trigger_select = EMU3S_IIR_FILTER_AD_STARTUP_SOFTWARE_OF_IIR_FILTER,
    .iir_filter_ad0_data_select            = EMU3S_IIR_FILTER_DATA_AD_FROM_AD_DATA_CH0,
    .iir_filter_ad1_startup_trigger_select = EMU3S_IIR_FILTER_AD_STARTUP_SOFTWARE_OF_IIR_FILTER,
    .iir_filter_ad1_data_select            = EMU3S_IIR_FILTER_DATA_AD_FROM_AD_DATA_CH1,
    .iir_filter_ad2_startup_trigger_select = EMU3S_IIR_FILTER_AD_STARTUP_SOFTWARE_OF_IIR_FILTER,
    .iir_filter_ad2_data_select            = EMU3S_IIR_FILTER_DATA_AD_FROM_AD_DATA_CH2,

    /* Coefficient configuration structure for IIR filter. */
    .p_iir_ch0_params = &g_emu3s0_example_iir_ch0_params,
    .p_iir_ch1_params = &g_emu3s0_example_iir_ch1_params,
    .p_iir_ch2_params = &g_emu3s0_example_iir_ch2_params,

    /* Input IP. */
    .input_ip_startup_trigger_select        = EMU3S_INPUT_IP_STARTUP_TRIGGER_SOFTWARE,
    .ad_conversion_completion_event         = EMU3S_AD_CONVERSION_COMPLETION_AD_CHANNEL_2,
    .phase_measure_select                   = EMU3S_PHASE_MEASURE_EXTENDED_PHASE,
    .extended_phase_measure_select          = EMU3S_EXTENDED_PHASE_MEASURE_U_W_Phase,
    .input_ip_elec_angle_input              = EMU3S_ELECTRICAL_ANGLE_DATA_ANGLE_GEN_IP,
    .input_ip_startup_trigger_timing_select = EMU3S_INPUT_IP_STARTUP_TRIGGER_AT_AD_CONVERSION_COMPLETION,
    .input_ip_angle_response_delay          = 0,
    .current_u_offset        = 0,
    .current_v_offset        = 0,
    .current_w_offset        = 0,
    .current_conversion_gain = 4.0283,
    .kirchhoff_law_enable    = EMU3S_KIRCHHOFF_DISABLE,

    /* PI Control IP. */
    .pi_control_ip_startup_trigger    = EMU3S_PI_CONTROL_IP_STARTUP_TRIGGER_HARDWARE,
    .pi_control_ip_internal_buffer_en = EMU3S_PI_CONTROL_IP_BUFFER_ENABLE,
    .pi_control_ip_d_axis_input       = EMU3S_INPUT_CURRENT_VALUE_FROM_INPUT_IP,
    .pi_control_ip_q_axis_input       = EMU3S_INPUT_CURRENT_VALUE_FROM_INPUT_IP,
    .id_src_select   = EMU3S_INTEGRAL_VALUE_FROM_PI_CONTROL_IP,
    .iq_src_select   = EMU3S_INTEGRAL_VALUE_FROM_PI_CONTROL_IP,
    .pi_gains_select = EMU3S_PI_GAIN_SOURCE_AUTO,
    .p_pi_params     = &g_emu3s0_example_pi_params,

    /* PWM IP. */
    .pwm_ip_startup_trigger                   = EMU3S_PWM_IP_STARTUP_TRIGGER_SOFTWARE,
    .pwm_ip_internal_buffer_en                = EMU3S_PWM_IP_INTERNAL_BUFFER_ENABLE,
    .carrier_cycle_count                      = 4000,
    .decoupling_control_select                = EMU3S_DECOUPLING_CONTROL_DISABLE,
    .pwm_ip_angle_velocity_input              = EMU3S_ANGLE_VELOCITY_FROM_SOFTWARE_INPUT,
    .decoupling_voltage_dq_axis_current_input = EMU3S_DECOUPLING_VOLTAGE_DQ_AXIS_CURRENT_FROM_SOFTWARE_INPUT,
    .elec_angle_vel_gain                      = 65536,
    .vd_axis_max                  = 13860,
    .vq_axis_max                  = 13860,
    .d_axis_correction_voltage    = 0,
    .q_axis_correction_voltage    = 0,
    .pwm_ip_elec_angle_select     = EMU3S_PWM_IP_ELEC_ANGLE_FROM_INPUT_IP,
    .pwm_ip_elec_angle_offset     = 0,
    .pwm_ip_angle_gain            = 0,
    .three_phases_vol_scale       = 123575,
    .dq_axis_voltage_input        = EMU3S_DQ_AXIS_VOLTAGE_INPUT_FROM_DQ_VOLTAGE,
    .pwm_modulation_mode          = EMU3S_PWM_MODULATION_MIDDLE_POINT_METHOD,
    .vbus_input                   = 24000,
    .duty_voltage_scale           = 65536000,
    .u_phase_duty_offset          = 0,
    .v_phase_duty_offset          = 0,
    .w_phase_duty_offset          = 0,
    .duty_upper_lim               = (int32_t) (925),
    .duty_lower_lim               = (int32_t) (-925),
    .pwm_ref_value_select         = EMU3S_PWM_ON_CARRIER_CYCLE,
    .pwm_directive_value_select   = EMU3S_HALF_DUTY_MINUS_VOL_DIRECTIVE_VAL,
    .pwm_ip_pos_align2            = 4294967,
    .pwm_deadtime_compensation_en = EMU3S_DEADTIME_COMPENSATION_DISABLE,
    .pwm_deadtime_count           = 0,
    .deadtime_current_threshold   = 0,
    .deadtime_add_pos             = 0,
    .deadtime_add_neg             = 0,
    .pwm_count_upper_lim          = 100,
    .pwm_count_lower_lim          = 100,
    .pwm_compare_val_select       = EMU3S_COMPARISION_VALUE_BY_PWM_IP,
    .pwm_compare_value_shift      = EMU3S_PWM_COMPARE_VALUE_SHIFT_NO_SHIFT,

    /* Rectangle IP and Batch Rectangle IP. */
    .rect_wave_output   = EMU3S_RECTANGLE_WAVE_OUTPUT_BATCH_RECTANGLE,
    .rect_rotation_dir  = EMU3S_RECTANGLE_POSITIVE_ROTATION,
    .rect_switch_source = EMU3S_RECTANGLE_SWITCH_BY_HARDWARE,
    .rect_cmp0_source   = EMU3S_RECTANGLE_CMP0_SOURCE_SOFTWARE,
    .rect_batch_select  = EMU3S_RECTANGLE_BATCH_BY_SOFTWARE,

    /* Independent Rectangle IP3. */
    .ip3_comp_mode                 = EMU3S_IP3_COMPARE_MODE_INDEPENDENT,
    .ip3_ad_conv_int_transfer_mode = EMU3S_IP3_TRANSFER_MODE_IMMEDIATE,
    .ip3_int_transfer_mode         = EMU3S_IP3_TRANSFER_MODE_IMMEDIATE,
    .ip3_offset_reg_transfer_mode  = EMU3S_IP3_TRANSFER_MODE_IMMEDIATE,
    .ip3_comp_val_transfer_mode    = EMU3S_IP3_TRANSFER_MODE_IMMEDIATE,
    .ip3_int_phase_select          = EMU3S_IP3_PHASE_W,

    /* Verification buffers */
    .buffering_type   = EMU3S_BUFFERING_ENABLE_ALWAYS_ENABLE_BUFFERING,
    .buffering_timing = (0U),

    /* Memory Write Interface */
    .memory_write_trigger               = EMU3S_MEMORY_WRITE_TRIGGER_ALL_AD_CONVERSION_COMPLETED,
    .memory_write_base_address          = 0xFDC00000,
    .memory_write_offset_address        = 0x0000,
    .memory_write_number_of_times_write = 0,
    .memory_write_angle_select          = EMU3S_MEMORY_WRITE_ELECTRICAL_ANGLE,

    /* Motor Configuration. */
    .p_motor_parameter  = &g_emu3s0_example_motor,
    .p_design_parameter = &g_emu3s0_example_design,
    .p_encd_params      = &g_emu3s0_example_encd_param,

    /* Interrupt source select. */
    .int_src_sel_0 = ((1U << 0) | 0U),
    .int_src_sel_1 = ((1U << 7) | 0U),
    .int_src_sel_2 = ((1U << 19) | 0U),
    .int_src_sel_3 = (0U),
    .int_src_sel_4 = (0U),
    .int_src_sel_5 = (0U),
    .int_src_sel_6 = (0U),
    .int_src_sel_7 = (0U),

    /* Error interrupt source select. */
    .err_int_src_sel_0 = (0U),
    .err_int_src_sel_1 = (0U),
    .err_int_src_sel_2 = (0U),
    .err_int_src_sel_3 = (0U),
    .err_int_src_sel_4 = (0U),
    .err_int_src_sel_5 = (0U),
    .err_int_src_sel_6 = (0U),
    .err_int_src_sel_7 = (0U),

    /* Interlinked Operation. */
    .idle_startup_mode                              =
    {
        EMU3S_SW_STARTUP_DISABLE,
        EMU3S_SW_STARTUP_DISABLE,
        EMU3S_SW_STARTUP_DISABLE,
    },
    .idle_block_enable                              =
    {
        EMU3S_SPECIFY_BLOCK_ENABLE,
        EMU3S_SPECIFY_BLOCK_ENABLE,
        EMU3S_SPECIFY_BLOCK_ENABLE,
    },
    .idle_ip_block                                  =
    {
        .input_block = EMU3S_IDLE_INPUT_0,
        .pi_block    = EMU3S_IDLE_PI_0,
        .pwm_block   = EMU3S_IDLE_PWM_0,
    },
    .input_ip_transition_mode                       =
    {
        EMU3S_BLOCK_TRANS_NEXT,
        EMU3S_BLOCK_TRANS_NEXT,
        EMU3S_BLOCK_TRANS_NEXT,
        EMU3S_BLOCK_TRANS_NEXT,
    },
    .pi_control_ip_transition_mode                  =
    {
        EMU3S_BLOCK_TRANS_NEXT,
        EMU3S_BLOCK_TRANS_NEXT,
    },
    .pwm_ip_transition_mode                         =
    {
        EMU3S_BLOCK_TRANS_NEXT,
        EMU3S_BLOCK_TRANS_NEXT,
        EMU3S_BLOCK_TRANS_NEXT,
        EMU3S_BLOCK_TRANS_NEXT,
        EMU3S_BLOCK_TRANS_NEXT,
        EMU3S_BLOCK_TRANS_NEXT,
        EMU3S_BLOCK_TRANS_NEXT,
        EMU3S_BLOCK_TRANS_NEXT,
        EMU3S_BLOCK_TRANS_NEXT,
        EMU3S_BLOCK_TRANS_NEXT,
        EMU3S_BLOCK_TRANS_NEXT,
    },
};

emu3s_instance_ctrl_t g_emu3s0_example_ctrl;

/* Interrupt configuration for 8 sources. */
emu3s_interrupt_cfg_t g_emu3s0_example_interrupt_cfg[8] =
{
    {
        /* Interrupt source 0 configuration. */
        .p_callback    = NULL,
        .p_context     = NULL,
        .cycle_end_ipl = (15),
#if ((15) != (BSP_IRQ_DISABLED))
        .cycle_end_irq = VECTOR_NUMBER_EMU0_INT_0,
#else
        .cycle_end_irq = FSP_INVALID_VECTOR,
#endif
    },

    {
        /* Interrupt source 1 configuration. */
        .p_callback    = NULL,
        .p_context     = NULL,
        .cycle_end_ipl = (15),
#if ((15) != (BSP_IRQ_DISABLED))
        .cycle_end_irq = VECTOR_NUMBER_EMU0_INT_1,
#else
        .cycle_end_irq = FSP_INVALID_VECTOR,
#endif
    },

    {
        /* Interrupt source 2 configuration. */
        .p_callback    = NULL,
        .p_context     = NULL,
        .cycle_end_ipl = (15),
#if ((15) != (BSP_IRQ_DISABLED))
        .cycle_end_irq = VECTOR_NUMBER_EMU0_INT_2,
#else
        .cycle_end_irq = FSP_INVALID_VECTOR,
#endif
    },

    {
        /* Interrupt source 3 configuration. */
        .p_callback    = NULL,
        .p_context     = NULL,
        .cycle_end_ipl = (BSP_IRQ_DISABLED),
#if ((BSP_IRQ_DISABLED) != (BSP_IRQ_DISABLED))
        .cycle_end_irq = VECTOR_NUMBER_EMU0_INT_3,
#else
        .cycle_end_irq = FSP_INVALID_VECTOR,
#endif
    },

    {
        /* Interrupt source 4 configuration. */
        .p_callback    = NULL,
        .p_context     = NULL,
        .cycle_end_ipl = (BSP_IRQ_DISABLED),
#if ((BSP_IRQ_DISABLED) != (BSP_IRQ_DISABLED))
        .cycle_end_irq = VECTOR_NUMBER_EMU0_INT_4,
#else
        .cycle_end_irq = FSP_INVALID_VECTOR,
#endif
    },

    {
        /* Interrupt source 5 configuration. */
        .p_callback    = NULL,
        .p_context     = NULL,
        .cycle_end_ipl = (BSP_IRQ_DISABLED),
#if ((BSP_IRQ_DISABLED) != (BSP_IRQ_DISABLED))
        .cycle_end_irq = VECTOR_NUMBER_EMU0_INT_5,
#else
        .cycle_end_irq = FSP_INVALID_VECTOR,
#endif
    },

    {
        /* Interrupt source 6 configuration. */
        .p_callback    = NULL,
        .p_context     = NULL,
        .cycle_end_ipl = (BSP_IRQ_DISABLED),
#if ((BSP_IRQ_DISABLED) != (BSP_IRQ_DISABLED))
        .cycle_end_irq = VECTOR_NUMBER_EMU0_INT_6,
#else
        .cycle_end_irq = FSP_INVALID_VECTOR,
#endif
    },

    {
        /* Interrupt source 7 configuration. */
        .p_callback    = NULL,
        .p_context     = NULL,
        .cycle_end_ipl = (BSP_IRQ_DISABLED),
#if ((BSP_IRQ_DISABLED) != (BSP_IRQ_DISABLED))
        .cycle_end_irq = VECTOR_NUMBER_EMU0_INT_7,
#else
        .cycle_end_irq = FSP_INVALID_VECTOR,
#endif
    }
};

/* EMU3S interface configuration. */
const emu3s_cfg_t g_emu3s0_example_cfg =
{
    .unit            = EMU3S_UNIT0,
    .p_interrupt_cfg = g_emu3s0_example_interrupt_cfg,
    .p_extend        = &g_emu3s0_example_cfg_extend,
};

/* Instance structure to use this module. */
const emu3s_instance_t g_emu3s0_example =
{
    .p_ctrl = &g_emu3s0_example_ctrl,
    .p_cfg  = &g_emu3s0_example_cfg,
    .p_api  = &g_emu3s_on_emu3s
};
/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

//! [R_EMU3S_Vector_Control_Basic_Operation]

/***********************************************************************************************************************
 * Example for Vector Control Operation of EMU3S module.
 **********************************************************************************************************************/
void emu3s_vector_control_basic_example (void)
{
    fsp_err_t      err = FSP_SUCCESS;
    emu3s_status_t status;

    //! [R_EMU3S_Open]

    /* Initializes the EMU3S module. */
    err = R_EMU3S_Open(&g_emu3s0_example_ctrl, &g_emu3s0_example_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_EMU3S_CallbackSet]

    /* Set the callback function. */
    err = R_EMU3S_CallbackSet(&g_emu3s0_example_ctrl,
                              EMU3S_HW_CORE_INTERRUPT_SRC_0,
                              emu3s_vector_control_callback,
                              NULL,
                              NULL);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_EMU3S_Start]

    /* Start module EMU3S. */
    err = R_EMU3S_Start(&g_emu3s0_example_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_EMU3S_StatusGet]

    /* Get the status of module EMU3S (Active or Inactive). */
    err = R_EMU3S_StatusGet(&g_emu3s0_example_ctrl, &status);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_EMU3S_SoftwareStart]

    /* Start module EMU3S by software trigger. */
    err = R_EMU3S_SoftwareStart(&g_emu3s0_example_ctrl, EMU3S_SOFTWARE_STARTUP_INPUT_IP);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Delay 1 ms */
    R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);

    /* Check interrupt flag. */
    assert(g_isr_flag == 1U);

    //! [R_EMU3S_Stop]

    /* Stop module EMU3S. Not generate an A/D startup trigger. */
    err = R_EMU3S_Stop(&g_emu3s0_example_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_EMU3S_StatusGet]

    /* Get the status of module EMU3S (Active or Inactive). */
    err = R_EMU3S_StatusGet(&g_emu3s0_example_ctrl, &status);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_EMU3S_Close]

    /* Close the EMU3S module. */
    err = R_EMU3S_Close(&g_emu3s0_example_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);
}

//! [R_EMU3S_Vector_Control_Basic_Operation]

//! [R_EMU3S_Rectangle_Wave_Basic_Operation]

/***********************************************************************************************************************
 * Example for Rectangle Wave Operation of EMU3S module.
 **********************************************************************************************************************/
void emu3s_rectangle_wave_basic_example (void)
{
    fsp_err_t err = FSP_SUCCESS;

    //! [R_EMU3S_Open]

    /* Initializes the EMU3S module. */
    err = R_EMU3S_Open(&g_emu3s0_example_ctrl, &g_emu3s0_example_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_TSG3_Open]

    /* Initializes the TSG3 module. */
    err = R_TSG3_Open(&g_tsg30_example_ctrl, &g_tsg30_example_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_EMU3S_CallbackSet]

    /* Set the callback function. */
    err = R_EMU3S_CallbackSet(&g_emu3s0_example_ctrl,
                              EMU3S_HW_CORE_INTERRUPT_SRC_1,
                              emu3s_rectangle_wave_callback,
                              NULL,
                              NULL);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_EMU3S_RectOutputModeSet]

    /* Select output wave to TSG3. */
    err = R_EMU3S_RectOutputModeSet(&g_emu3s0_example_ctrl, EMU3S_RECTANGLE_WAVE_OUTPUT_BATCH_RECTANGLE);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_EMU3S_RectPatternSet]

    /* Set pattern begin. */
    err = R_EMU3S_RectSwPatternSet(&g_emu3s0_example_ctrl, g_rect_pattern[0]);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_EMU3S_AngleCmp0Set]

    /* Set compare match value begin. */
    err = R_EMU3S_AngleCmp0Set(&g_emu3s0_example_ctrl, g_cmp0_table[0]);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_TSG3_Start]

    /* Start the TSG3 module. */
    err = R_TSG3_Start(&g_tsg30_example_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_TSG3_ESWFunctionEnable]

    /* Enable ESW function. */
    err = R_TSG3_ESWFunctionEnable(&g_tsg30_example_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    while (1)
    {
        R_BSP_SoftwareDelay(10, BSP_DELAY_UNITS_MICROSECONDS);

        //! [R_EMU3S_AngGenRslvSoftwareAngleSet]

        /* Set angle by API. */
        err = R_EMU3S_AngGenRslvSoftwareAngleSet(&g_emu3s0_example_ctrl, g_sw_angle);

        /* Handle any errors. This function should be defined by the user. */
        assert(FSP_SUCCESS == err);

        /* 12-bit angle wrap-around */
        if (g_sw_angle < EMU3S_MASK_12BIT)
        {
            g_sw_angle += 1;
        }
        else
        {
            g_sw_angle = 0;
        }
    }
}

//! [R_EMU3S_Rectangle_Wave_Basic_Operation]

//! [R_EMU3S_IP3_Rectangle_Wave_Basic_Operation]

/***********************************************************************************************************************
 * Example for IP3 Rectangle Wave Operation of EMU3S module.
 **********************************************************************************************************************/
void emu3s_ip3_rectangle_wave_basic_example (void)
{
    fsp_err_t err = FSP_SUCCESS;

    emu3s_ip3_valid_zone_t valid_zone =
    {
        .common_zone_num        = 96,
        .u_phase_valid_zone_num = 32,
        .v_phase_valid_zone_num = 32,
        .w_phase_valid_zone_num = 32
    };

    emu3s_ip3_zone_cfg_t int_zone_cfg =
    {
        .zone =
        {
            [31] = EMU3S_IP3_ZONE_ENABLE,
        }
    };

    //! [R_EMU3S_Open]

    /* Initializes the EMU3S module. */
    err = R_EMU3S_Open(&g_emu3s0_example_ctrl, &g_emu3s0_example_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_TSG3_Open]

    /* Initializes the TSG3 module. */
    err = R_TSG3_Open(&g_tsg30_example_ctrl, &g_tsg30_example_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_EMU3S_CallbackSet]

    /* Set the callback function. */
    err = R_EMU3S_CallbackSet(&g_emu3s0_example_ctrl,
                              EMU3S_HW_CORE_INTERRUPT_SRC_2,
                              emu3s_ip3_rectangle_wave_callback,
                              NULL,
                              NULL);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_EMU3S_RectOutputModeSet]

    /* Select output wave to TSG3. */
    err = R_EMU3S_RectOutputModeSet(&g_emu3s0_example_ctrl, EMU3S_RECTANGLE_WAVE_OUTPUT_INDEPENDENT_RECTANGLE);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_EMU3S_Ip3InterruptSet]

    /* Set interrupt output for IP3. */
    err = R_EMU3S_Ip3InterruptSet(&g_emu3s0_example_ctrl, EMU3S_IP3_PHASE_U, &int_zone_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_EMU3S_Ip3ValidZoneSet]

    /* Set the number of zone valid. */
    err = R_EMU3S_Ip3ValidZoneSet(&g_emu3s0_example_ctrl, &valid_zone);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_EMU3S_Ip3CompareValueSet]

    /* Set compare value and output pattern (phase u). */
    err = R_EMU3S_Ip3CompareValueSet(&g_emu3s0_example_ctrl, EMU3S_IP3_PHASE_U, &g_phase_u_cmp_table);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Set compare value and output pattern (phase v). */
    err = R_EMU3S_Ip3CompareValueSet(&g_emu3s0_example_ctrl, EMU3S_IP3_PHASE_V, &g_phase_v_cmp_table);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Set compare value and output pattern (phase w). */
    err = R_EMU3S_Ip3CompareValueSet(&g_emu3s0_example_ctrl, EMU3S_IP3_PHASE_W, &g_phase_w_cmp_table);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_EMU3S_Ip3Start]

    /* Start independent rectangle IP3. */
    err = R_EMU3S_Ip3Start(&g_emu3s0_example_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_TSG3_Start]

    /* Start the TSG3 module. */
    err = R_TSG3_Start(&g_tsg30_example_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_TSG3_ESWFunctionEnable]

    /* Enable ESW function. */
    err = R_TSG3_ESWFunctionEnable(&g_tsg30_example_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    while (1)
    {
        R_BSP_SoftwareDelay(10, BSP_DELAY_UNITS_MICROSECONDS);

        //! [R_EMU3S_AngGenRslvSoftwareAngleSet]

        /* Set angle by API. */
        err = R_EMU3S_AngGenRslvSoftwareAngleSet(&g_emu3s0_example_ctrl, g_sw_angle);

        /* Handle any errors. This function should be defined by the user. */
        assert(FSP_SUCCESS == err);

        /* 12-bit angle wrap-around */
        if (g_sw_angle < EMU3S_MASK_12BIT)
        {
            g_sw_angle += 1;
        }
        else
        {
            g_sw_angle = 0;
        }
    }
}

//! [R_EMU3S_IP3_Rectangle_Wave_Basic_Operation]

//! [R_EMU3S_Callback]

/* Callback function. */
static void emu3s_vector_control_callback (emu3s_callback_args_t * p_args)
{
    if (p_args->interrupt_event.bits.input_complete == INT_GENERATED)
    {
        /* Update state of interrupt flag. */
        g_isr_flag = 1U;
    }
}

static void emu3s_rectangle_wave_callback (emu3s_callback_args_t * p_args)
{
    if (p_args->interrupt_event.bits.cmp0_match == INT_GENERATED)
    {
        /* Next sector */
        g_cmp0_index++;
        if (g_cmp0_index >= EMU3S_SECTOR_NUM)
        {
            g_cmp0_index = 0;
        }

        /* Update pattern */
        R_EMU3S_RectSwPatternSet(&g_emu3s0_example_ctrl, g_rect_pattern[g_cmp0_index]);

        /* Update compare value */
        R_EMU3S_AngleCmp0Set(&g_emu3s0_example_ctrl, g_cmp0_table[g_cmp0_index]);
    }
}

static void emu3s_ip3_rectangle_wave_callback (emu3s_callback_args_t * p_args)
{
    if (p_args->ip3_event.interrupt.phase_u == EMU3S_IP3_ZONE_31)
    {
        /* Rotate phase mapping each interrupt */
        switch (g_phase_rot)
        {
            case 0:
            {
                R_EMU3S_Ip3CompareValueSet(&g_emu3s0_example_ctrl, EMU3S_IP3_PHASE_U, &g_phase_u_cmp_table);
                R_EMU3S_Ip3CompareValueSet(&g_emu3s0_example_ctrl, EMU3S_IP3_PHASE_V, &g_phase_v_cmp_table);
                R_EMU3S_Ip3CompareValueSet(&g_emu3s0_example_ctrl, EMU3S_IP3_PHASE_W, &g_phase_w_cmp_table);
                break;
            }

            case 1:
            {
                R_EMU3S_Ip3CompareValueSet(&g_emu3s0_example_ctrl, EMU3S_IP3_PHASE_U, &g_phase_v_cmp_table);
                R_EMU3S_Ip3CompareValueSet(&g_emu3s0_example_ctrl, EMU3S_IP3_PHASE_V, &g_phase_w_cmp_table);
                R_EMU3S_Ip3CompareValueSet(&g_emu3s0_example_ctrl, EMU3S_IP3_PHASE_W, &g_phase_u_cmp_table);
                break;
            }

            case 2:
            {
                R_EMU3S_Ip3CompareValueSet(&g_emu3s0_example_ctrl, EMU3S_IP3_PHASE_U, &g_phase_w_cmp_table);
                R_EMU3S_Ip3CompareValueSet(&g_emu3s0_example_ctrl, EMU3S_IP3_PHASE_V, &g_phase_u_cmp_table);
                R_EMU3S_Ip3CompareValueSet(&g_emu3s0_example_ctrl, EMU3S_IP3_PHASE_W, &g_phase_v_cmp_table);
                break;
            }
        }

        /* Next rotation */
        g_phase_rot++;
        if (g_phase_rot >= EMU3S_PHASE_NUM)
        {
            g_phase_rot = 0;
        }
    }
}

//! [R_EMU3S_Callback]

void abort (void)
{
    while (1)
    {
        ;
    }
}
