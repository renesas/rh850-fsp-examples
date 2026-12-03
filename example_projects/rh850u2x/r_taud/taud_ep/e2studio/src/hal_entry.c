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

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/* Number of input pulses to count before each interrupt. */
#define EVENT_COUNT_EXAMPLE     (0x0004U)

/*
 * Counter value after each interrupt.
 * Counting goes 3 -> 2 -> 1 -> 0, and the 4th pulse generates an interrupt.
 */
#define EVENT_COUNTER_ACTUAL    (0x0003U)

static uint8_t test_isr_flag0 = false;

int         r_taud_example_main();
void        taud_external_event_count_example(void);
static void taud_callback0(timer_callback_args_t * p_args);

void abort(void);

/***********************************************************************************************************************
 * Example for External Event Count Function of TAUD module.
 **********************************************************************************************************************/
void taud_external_event_count_example (void)
{
    fsp_err_t      err = FSP_SUCCESS;
    timer_info_t   info;
    timer_status_t status;

    //! [R_TAUD_Open]

    /* Initialize External event count function */
    err = R_TAUD_Open(&g_timer0_ctrl, &g_timer0_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_TAUD_CallbackSet]

    /* Set Callback function */
    err = R_TAUD_CallbackSet(&g_timer0_ctrl, taud_callback0, NULL, NULL);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Reset callback interrupt flag */
    test_isr_flag0 = false;

    //! [R_TAUD_Start]

    /* Start External event count function */
    err = R_TAUD_Start(&g_timer0_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_TAUD_Reset]

    /* Reset External event count function */
    err = R_TAUD_Reset(&g_timer0_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_TAUD_PeriodSet]

    /* Set the timer to generate an interrupt after every 4 input pulses. */
    err = R_TAUD_PeriodSet(&g_timer0_ctrl, EVENT_COUNT_EXAMPLE);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Start the module */
    err = R_TAUD_Start(&g_timer0_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Dummy the input signal (TAUDnTTINm) */
    /* Set Pin 6 of Port P10 (P10_6) to High level - 1st waveform */
    R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_P10_PIN_6, BSP_IO_LEVEL_HIGH);
    R_BSP_SoftwareDelay(5, BSP_DELAY_UNITS_MILLISECONDS);

    /* Set Pin 6 of Port P10 (P10_6) to Low level */
    R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_P10_PIN_6, BSP_IO_LEVEL_LOW);
    R_BSP_SoftwareDelay(5, BSP_DELAY_UNITS_MILLISECONDS);

    /* Set Pin 6 of Port P10 (P10_6) to High level - 2nd waveform */
    R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_P10_PIN_6, BSP_IO_LEVEL_HIGH);
    R_BSP_SoftwareDelay(10, BSP_DELAY_UNITS_MILLISECONDS);

    /* Set Pin 6 of Port P10 (P10_6) to Low level */
    R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_P10_PIN_6, BSP_IO_LEVEL_LOW);
    R_BSP_SoftwareDelay(10, BSP_DELAY_UNITS_MILLISECONDS);

    /* Set Pin 6 of Port P10 (P10_6) to High level - 3rd waveform */
    R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_P10_PIN_6, BSP_IO_LEVEL_HIGH);
    R_BSP_SoftwareDelay(15, BSP_DELAY_UNITS_MILLISECONDS);

    /* Set Pin 6 of Port P10 (P10_6) to Low level */
    R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_P10_PIN_6, BSP_IO_LEVEL_LOW);
    R_BSP_SoftwareDelay(15, BSP_DELAY_UNITS_MILLISECONDS);

    /* Confirm callback function is not called (1st) */
    assert(false == test_isr_flag0);

    /* Set Pin 6 of Port P10 (P10_6) to High level - 4th waveform */
    R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_P10_PIN_6, BSP_IO_LEVEL_HIGH);
    R_BSP_SoftwareDelay(20, BSP_DELAY_UNITS_MILLISECONDS);

    /* Set Pin 6 of Port P10 (P10_6) to Low level. */
    R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_P10_PIN_6, BSP_IO_LEVEL_LOW);
    R_BSP_SoftwareDelay(20, BSP_DELAY_UNITS_MILLISECONDS);

    /* Confirm if interrupt has occurred (1st) */
    while (test_isr_flag0 == false)
    {
        ;
    }

    //! [R_TAUD_InfoGet]

    /* Get info of External Event Count function */
    err = R_TAUD_InfoGet(&g_timer0_ctrl, &info);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Check the timer counts 4 pulses before each interrupt. */
    assert(EVENT_COUNT_EXAMPLE == info.period_counts);

    /* Ensure callback function is called (1st) */
    assert(true == test_isr_flag0);

    /* Reset callback interrupt flag */
    test_isr_flag0 = false;

    //! [R_TAUD_StatusGet]

    /* Get status of External Event Count function */
    err = R_TAUD_StatusGet(&g_timer0_ctrl, &status);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Check the counter value is 3 after the interrupt, ready to count the next 4 pulses. */
    assert(EVENT_COUNTER_ACTUAL == status.counter);

    //! [R_TAUD_Stop]

    /* Stop External Event Count function */
    err = R_TAUD_Stop(&g_timer0_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_TAUD_Close]

    /* Close External Event Count function */
    err = R_TAUD_Close(&g_timer0_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);
}

//! [R_TAUD_External_Event_Count]

int r_taud_example_main ()
{
    taud_external_event_count_example();

    return 0;
}

/*******************************************************************************************************************//**
 * main() is generated by the FSP Configuration editor and is used to generate threads if an RTOS is used.  This function
 * is called by main() when no RTOS is used.
 **********************************************************************************************************************/
#if (BSP_PE0_USED)
void hal_entry (void)
{
    /* TODO: add your own code here */
    r_taud_example_main();
}

#endif

static void taud_callback0 (timer_callback_args_t * p_args)
{
    FSP_PARAMETER_NOT_USED(p_args);
    test_isr_flag0 = true;
}

/***********************************************************************************************************************
 * Other functions
 **********************************************************************************************************************/

void abort (void)
{
    /* TODO: add your own code here */
    while (1)
    {
    }
}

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
