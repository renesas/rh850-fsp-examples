#include "hal_data.h"

/***********************************************************************************************************************
 *                                                RUN MODE
 **********************************************************************************************************************/

FSP_CPP_HEADER
void R_BSP_WarmStart(bsp_warm_start_event_t event);

#if (BSP_FEATURE_CHIP_STANDBY_DEEPSTOP_IS_AVAILABLE && BSP_CYCLICRUN_MODE_ENABLE && BSP_PE0_USED)
void R_BSP_CyclicRunWarmStart(bsp_warm_start_event_t event);

#endif
FSP_CPP_FOOTER

/* The variable used for interrupt confirmation occurs. */
static volatile uint8_t test_isr_intr_tio_ch0 = 0U;
static volatile uint8_t test_isr_rising_edge  = false;
static void gtm_tio_inputpattern_callback_ch0(timer_callback_args_t * p_args);
static void gtm_tio_input_pattern_example(void);

/***********************************************************************************************************************
 * Example for TIO Basic input-selection behavior using a simple input-pattern chain.
 **********************************************************************************************************************/
void gtm_tio_input_pattern_example (void)
{
    fsp_err_t                  err = FSP_SUCCESS;
    timer_info_t               p_tio_info;
    gtm_tio_interrupt_status_t p_tio_interrupt_casue;

    /* Open IOPORT module */
    err = R_IOPORT_Open(&g_ioport_ctrl, &g_bsp_pin_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Configure IOPORT pins */
    err = R_IOPORT_PinsCfg(&g_ioport_ctrl, &g_bsp_pin_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Initialize GTM common module. */
    err = R_GTM_Open(&g_timer0_ctrl, &g_timer0_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Open TIO channel 0. */
    err = R_GTM_TIO_Open(&g_gtm_tio_ch0_ctrl, &g_gtm_tio_ch0_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Open TIO channel 4. */
    err = R_GTM_TIO_Open(&g_gtm_tio_ch4_ctrl, &g_gtm_tio_ch4_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Set callback function. */
    err = R_GTM_TIO_CallbackSet(&g_gtm_tio_ch0_ctrl, gtm_tio_inputpattern_callback_ch0, NULL, NULL);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Open ATOM stub as stimulus for TIO channel 0. */
    err = R_GTM_ATOM_Open(&g_atom_stub_signal_for_tio_ch0_ctrl, &g_atom_stub_signal_for_tio_ch0_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Start TIO channel 0. */
    err = R_GTM_TIO_Start(&g_gtm_tio_ch0_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Start TIO channel 4. */
    err = R_GTM_TIO_Start(&g_gtm_tio_ch4_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Start ATOM channel 0. */
    err = R_GTM_ATOM_Start(&g_atom_stub_signal_for_tio_ch0_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    while (!test_isr_rising_edge)
    {
        ;
    }

    /* Capture last SW-latched state. */
    err = R_GTM_TIO_InterruptCauseGet(&g_gtm_tio_ch0_ctrl, &p_tio_interrupt_casue, false);
    assert(FSP_SUCCESS == err);

    /* At least one O_RE happened during the run. */
    assert(0u != (p_tio_interrupt_casue.accumulated & GTM_TIO_INTERRUPT_CAUSE_O_RE));

    /* Assert the latest snapshot contained O_RE, use bit-wise check (not equality). */
    assert(0u == p_tio_interrupt_casue.latest ||
           0u != (p_tio_interrupt_casue.latest & GTM_TIO_INTERRUPT_CAUSE_O_RE));

    /* For the example, assert that the ISR condition was met before timeout (3 O_RE hits reached). */
    assert(true == test_isr_rising_edge);

    /* Reset the flag. */
    test_isr_rising_edge = false;

    /* Ensure the flag was actually reset. */
    assert(false == test_isr_rising_edge);

    /* Get TIO info. */
    err = R_GTM_TIO_InfoGet(&g_gtm_tio_ch0_ctrl, &p_tio_info);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    assert(200000000U == p_tio_info.clock_frequency);

    /* Stop TIO channel 0. */
    err = R_GTM_TIO_Stop(&g_gtm_tio_ch0_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Stop TIO channel 4. */
    err = R_GTM_TIO_Stop(&g_gtm_tio_ch4_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Close IOPORT module */
    err = R_IOPORT_Close(&g_ioport_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Close TIO channel 0. */
    err = R_GTM_TIO_Close(&g_gtm_tio_ch0_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Close TIO channel 4. */
    err = R_GTM_TIO_Close(&g_gtm_tio_ch4_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Close ATOM stub signal for TIO channel 0. */
    err = R_GTM_ATOM_Close(&g_atom_stub_signal_for_tio_ch0_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Close the GTM common module. */
    err = R_GTM_Close(&g_timer0_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);
}

void abort (void)
{
    while (1)
    {
        ;
    }
}

/*******************************************************************************************************************//**
 * main() is generated by the FSP Configuration editor and is used to generate threads if an RTOS is used.  This function
 * is called by main() when no RTOS is used.
 **********************************************************************************************************************/
#if (BSP_PE0_USED)
void hal_entry (void)
{
    /* TODO: add your own code here */
    gtm_tio_input_pattern_example();
}

#endif

#if (BSP_PE1_USED)
void hal_entry_pe1 ()
{
    /* TODO: add your own code here */
}

#endif

#if (BSP_PE2_USED)
void hal_entry_pe2 ()
{
    /* TODO: add your own code here */
}

#endif

#if (BSP_PE3_USED)
void hal_entry_pe3 ()
{
    /* TODO: add your own code here */
}

#endif

#if (BSP_PE4_USED)
void hal_entry_pe4 ()
{
    /* TODO: add your own code here */
}

#endif

#if (BSP_PE5_USED)
void hal_entry_pe5 ()
{
    /* TODO: add your own code here */
}

#endif

#if (BSP_PE6_USED)
void hal_entry_pe6 ()
{
    /* TODO: add your own code here */
}

#endif

static void gtm_tio_inputpattern_callback_ch0 (timer_callback_args_t * p_args)
{
    test_isr_intr_tio_ch0++;
    if (3U == test_isr_intr_tio_ch0)
    {
        test_isr_rising_edge = true;
        R_GTM_ATOM_Stop(&g_atom_stub_signal_for_tio_ch0_ctrl);
    }
}

/*******************************************************************************************************************//**
 * This function is called at various points during the startup process.  This implementation uses the event that is
 * called right before main() to set up the pins.
 *
 * @param[in]  event    Where at in the start up process the code is currently at
 **********************************************************************************************************************/
void R_BSP_WarmStart (bsp_warm_start_event_t event)
{
    uint8_t coreID;
#if (BSP_CFG_SMP_MODE_ENABLED)
    uint8_t primary_core_id;
#endif

    /* Get the current coreID */
    coreID = R_BSP_GetCoreID();

    if (BSP_WARM_START_RESET == event)
    {
        /* Pre clock initialization */
    }

    if (BSP_WARM_START_POST_C == event)
    {
        /* C runtime environment and system clocks are setup. */

        /* This step is performed only on CPU0; other cores should skip it.
         * Note: Guard Protection is configurable only on CPU0
         * due to default access permissions assigned exclusively to CPU0.
         */
        if (!coreID)
        {
            /* Enable Guard write access for all configured modules */
            R_BSP_GuardEnableAccessAll();

            /* Enable clock supply for all configured modules */
            R_BSP_ModuleStandbyEnableAll();
        }

#if (BSP_CFG_SMP_MODE_ENABLED)

        /* Get the primary core on the SMP project */
        primary_core_id = (uint8_t) (SCH1R(BSP_PE_USED) - 1);

        /* The PORT initialization is only on CPU0 or on the primary core in an SMP project */
        if ((BSP_CPU0 == coreID) || (coreID == primary_core_id))
#endif
        {
            /* Configure pins. */
            R_IOPORT_Open(&g_ioport_ctrl, &g_bsp_pin_cfg);
        }
    }
}

/***********************************************************************************************************************
 *                                                CYCLIC RUN MODE
 **********************************************************************************************************************/

#if (BSP_FEATURE_CHIP_STANDBY_DEEPSTOP_IS_AVAILABLE && BSP_CYCLICRUN_MODE_ENABLE && BSP_PE0_USED)
BSP_PRAGMA_PLACE_IN_SECTION(BSP_PRAGMA_SECTION_TEXT, BSP_PRAGMA_SECTION_CRUN_CODE_TEXT)

/*******************************************************************************************************************//**
 * This function is called by CyclicRun_main() when enter Cyclic Run Mode
 **********************************************************************************************************************/
void CyclicRun_hal_entry (void)
{
    /* TODO: add your own code here */
}

/*******************************************************************************************************************//**
 * This function is called at various points during the Cyclic startup process.
 *
 * @param[in]  event    Where at in the start up process the code is currently at
 **********************************************************************************************************************/
void R_BSP_CyclicRunWarmStart (bsp_warm_start_event_t event)
{
    if (BSP_WARM_START_RESET == event)
    {
        /* Pre clock initialization */
    }

    if (BSP_WARM_START_POST_C == event)
    {
        /* C runtime environment and system clocks are setup. */

        /* Enable clock supply for all configured modules */
        R_BSP_CyclicRunModuleStandbyEnableAll();
    }
}

BSP_PRAGMA_PLACE_IN_SECTION(BSP_PRAGMA_SECTION_TEXT, BSP_PRAGMA_SECTION_DEFAULT)
#endif
