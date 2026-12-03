/***********************************************************************************************************************
 * File Name    : dpll_u2x_ep.c
 * Description  : Contains declarations of data structures and functions used in dpll_u2x_ep.c
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "hal_data.h"
#include "dpll_u2x_ep.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define TOOTH_PERIOD_TICKS    333u
#define GAP_PERIOD_TICKS      (TOOTH_PERIOD_TICKS * 3u) /* 2 missing = 3x */

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/

static void simulate_one_rotation(bool is_dual);
static void delay_ticks(uint32_t ticks);
static void dpll_sw_sync_on_gap(bool is_dual);
static void dpll_send_sw_trigger(bool is_dual);

/***********************************************************************************************************************
 * Private variables
 **********************************************************************************************************************/

static volatile uint32_t g_tooth_count = 0u;
static volatile uint32_t g_sync_done   = 0u;

/***********************************************************************************************************************
 * Public variables
 **********************************************************************************************************************/
volatile timer_callback_args_t g_timer_callbackset_args;
uint8_t test_isr_flag_dpll = 0U;
uint8_t test_isr_flag      = false;

/***********************************************************************************************************************
 * Public functions
 **********************************************************************************************************************/

void dpll_example_app (void)
{
    gtm_dpll_smc0_normal_example();
    R_BSP_SoftwareDelay(5, BSP_DELAY_UNITS_SECONDS);
}

/***********************************************************************************************************************
 * Private functions
 **********************************************************************************************************************/

void gtm_dpll_smc0_normal_example (void)
{
    static fsp_err_t         err = FSP_SUCCESS;
    static gtm_info_t        gtm_info;
    static gtm_status_t      gtm_status;
    static gtm_dpll_status_t dpll_status;
    static gtm_dpll_info_t   dpll_info;

    test_isr_flag_dpll = 0U;

    //! [R_GTM_Open]

    /* Initializes the module. */
    err = R_GTM_Open(&g_timer0_ctrl, &g_timer0_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_GTM_Open]

    //! [R_GTM_TBU_Start]

    /* Initializes the module. */
    err = R_GTM_TBU_Start(&g_timer0_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_GTM_TBU_Start]

    /* Get common info of the timer. */
    err = R_GTM_CommonInfoGet(&g_timer0_ctrl, &gtm_info);
    assert(FSP_SUCCESS == err);

    //! [R_GTM_CommonStatusGet]

    /* Get common status of the timer. */
    err = R_GTM_CommonStatusGet(&g_timer0_ctrl, &gtm_status);
    assert(FSP_SUCCESS == err);

    //! [R_GTM_CommonStatusGet]

    /* Initializes the DPLL module. */
    err = R_GTM_DPLL_Open(&g_gtm_dpll_smc0_normal_ctrl, &g_gtm_dpll_smc0_normal_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Get common status the DPLL module. */
    err = R_GTM_DPLL_ModuleStatusGet(&g_gtm_dpll_smc0_normal_ctrl, &dpll_status);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Get common infor the DPLL module. */
    err = R_GTM_DPLL_ModuleInfoGet(&g_gtm_dpll_smc0_normal_ctrl, &dpll_info);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    uint32_t cnt = 0;
    while ((cnt < 1000) && (dpll_status.ram_init_status == false))
    {
        R_GTM_DPLL_ModuleStatusGet(&g_gtm_dpll_smc0_normal_ctrl, &dpll_status);
        cnt++;
    }

    volatile uint32_t * p;
    unsigned int        i = 0;
    p = &DPLL_RR2;
    p = p + (0x00000400 / 4);
    for (i = 0; i < 57; i++)           // file profile for regular tooth
    {
        p[i] = 0x10000;                // first HALF SCALE
    }

    p[57] = 0x30000;                   // 58th is special one!
    p[58] = 0x12000;                   // gen TINT0 IRQ at the 59th tooth in FULL_SCALE
    for (i = 59; i < 116; i++)         // file profile for regular tooth
    {
        p[i] = 0x10000;                // second HALF SCALE
    }

    p[116] = 0x30000;

    err = R_GTM_DPLL_Enable(&g_gtm_dpll_smc0_normal_ctrl); // DEN=1

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    err = R_GTM_DPLL_Start(&g_gtm_dpll_smc0_normal_ctrl); // SGE1=1

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Step 4: Simulate first rotation to find gap & sync */
    simulate_one_rotation(false);

    /* Step 5: Simulate second rotation to verify lock */
    g_tooth_count = 0u;
    simulate_one_rotation(false);

    err = R_GTM_DPLL_ModuleStatusGet(&g_gtm_dpll_smc0_normal_ctrl, &dpll_status);

    /* Handle any errors. This function should be defined by the user. */
    assert(1U == dpll_status.lock1);

    assert(test_isr_flag_dpll > 0);    // interrupt

    err = R_GTM_CommonInfoGet(&g_timer0_ctrl, &gtm_info);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    err = R_GTM_DPLL_Stop(&g_gtm_dpll_smc0_normal_ctrl); // SGE1=0

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    err = R_GTM_DPLL_Disable(&g_gtm_dpll_smc0_normal_ctrl); // DEN=0

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    err = R_GTM_DPLL_Reset(&g_gtm_dpll_smc0_normal_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_GTM_Reset]

    /* Reset the whole module registers and status. */
    err = R_GTM_Reset(&g_timer0_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_GTM_Reset]
    err = R_GTM_DPLL_Close(&g_gtm_dpll_smc0_normal_ctrl); // DEN=0

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_GTM_Reset]
    //! [R_GTM_Close]

    /* De-Init the module. */
    err = R_GTM_Close(&g_timer0_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_GTM_Close]
}

static void simulate_one_rotation (bool is_dual)
{
    uint32_t i;

    for (i = 0u; i < PROFILE_TOTAL_TEETH; i++)
    {
        /* Send SW trigger for each tooth */
        dpll_send_sw_trigger(is_dual);

        /* Simulate tooth period timing */
        if ((i == 57u) || (i == 116u))
        {
            /* Gap tooth: longer period (3x normal) */
            delay_ticks(GAP_PERIOD_TICKS);

            /* Perform sync on first gap (tooth 57) */
            if ((i == 57u) && (g_sync_done == 0u))
            {
                dpll_sw_sync_on_gap(is_dual);
            }
        }
        else
        {
            /* Normal tooth period */
            delay_ticks(TOOTH_PERIOD_TICKS);
        }
    }
}

static void delay_ticks (uint32_t ticks)
{
    volatile uint32_t i;
    for (i = 0u; i < ticks; i++)
    {
        __asm("nop");
    }
}

static void dpll_sw_sync_on_gap (bool is_dual)
{
    if (is_dual)
    {
        /* Not available. */
    }
    else
    {
        /* Set APT_2C to synchronize DPLL position pointer
         * Value = (57 + 2) * 4 = 236 (same formula as AN011) [2]
         * Points to: first gap position + 2 teeth offset
         */
        R_GTM_DPLL_SetPointer(&g_gtm_dpll_smc0_normal_ctrl, DPLL_INPUT_EVENT_TRIGGER, (57u + 2u) * 4u);

        /* Enable SUB_INC1C generation after sync
         * Add PIT=1 to enable profile-based trigger [2]
         */
        DPLL_CTRL_1 = 0x0002003B;      /* DEN=1, PIT=1, SGE1=1, SYN_NT=2 */

        g_sync_done = 1u;
    }
}

static void dpll_send_sw_trigger (bool is_dual)
{
    if (is_dual)
    {
        /* Not available. */
    }
    else
    {
        /* Set SWR bit to generate SW trigger event
         * Keep all other CTRL_1 bits unchanged
         */
        R_GTM_DPLL_SetSwInputEvent(&g_gtm_dpll_smc0_normal_ctrl, DPLL_INPUT_EVENT_TRIGGER, true);

        /* SWR is auto-cleared by hardware after trigger is accepted
         * Add small delay to ensure hardware processes the trigger
         */
        delay_ticks(10u);
        R_GTM_DPLL_SetSwInputEvent(&g_gtm_dpll_smc0_normal_ctrl, DPLL_INPUT_EVENT_TRIGGER, false);
    }

    g_tooth_count++;
}

/***********************************************************************************************************************
 * Callback function
 **********************************************************************************************************************/
void gtm_callback (timer_callback_args_t * p_args)
{
    test_isr_flag = true;
    g_timer_callbackset_args.capture   = p_args->capture;
    g_timer_callbackset_args.event     = p_args->event;
    g_timer_callbackset_args.p_context = p_args->p_context;
}

void gtm_dpll_isr_gl1i13_gl2i16 (timer_callback_args_t * p_args)
{
    test_isr_flag_dpll++;
    uint32_t icm_irq1 = GTM_ICM_IRQG_1;
    g_timer_callbackset_args.capture   = p_args->capture;
    g_timer_callbackset_args.event     = p_args->event;
    g_timer_callbackset_args.p_context = p_args->p_context;

    /* Check LOCK1 status [2] */
    if (((icm_irq1 >> GTM_DPLL_GL1I_INTR) & 0x1) == 1U)
    {
        /* [ISR] GL1I asserted : DPLL locked! */
    }
    else if (((icm_irq1 >> GTM_DPLL_GL2I_INTR) & 0x1) == 1U)
    {
        /* [ISR] GL2I asserted : DPLL locked! */
    }
    else
    {
        /* [ISR] GL1I not asserted :  Not locked yet. */
    }
}

void gtm_dpll_isr_gl1i_13 (timer_callback_args_t * p_args)
{
    test_isr_flag_dpll++;
    uint32_t icm_irq1 = GTM_ICM_IRQG_1;
    g_timer_callbackset_args.capture   = p_args->capture;
    g_timer_callbackset_args.event     = p_args->event;
    g_timer_callbackset_args.p_context = p_args->p_context;

    /* Check LOCK1 status [2] */
    if (((icm_irq1 >> GTM_DPLL_GL1I_INTR) & 0x1) == 1U)
    {
        /* [ISR] GL1I asserted : DPLL locked! */
    }
    else
    {
        /* [ISR] GL1I not asserted :  Not locked yet.*/
    }
}
