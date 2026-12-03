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

/* 50% duty cycle */
#define PWM_DIAG_EXAMPLE_DUTY_CYCLE_50PCT    (0x4000U)

/* A/D trigger delay at 25% of period */
#define PWM_DIAG_EXAMPLE_AD_TRIGGER_DELAY    (0x2000U)

/* PWM output offset (counter count value) */
#define PWM_DIAG_EXAMPLE_OFFSET              (0x0010U)

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/

/* Flag set to true inside the interrupt callback to confirm an interrupt occurred */
static volatile uint8_t g_pwm_diag_isr_flag = false;

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/
void pwm_diag_callback(timer_callback_args_t * p_args);
void r_pwm_diag_basic_example(void);
void r_pwm_diag_adc_trigger_example(void);

/*******************************************************************************************************************//**
 * Stub for abort() which is called internally by assert() on failure.
 * The standard library abort() is not available in the RH850 bare-metal runtime,
 * so this empty stub satisfies the linker.
 **********************************************************************************************************************/
void abort (void)
{
    /* Do nothing */
}

/*******************************************************************************************************************//**
 * User callback function invoked by the PWM-Diag interrupt handler.
 * Sets g_pwm_diag_isr_flag so the application can detect that an interrupt occurred.
 **********************************************************************************************************************/
void pwm_diag_callback (timer_callback_args_t * p_args)
{
    FSP_PARAMETER_NOT_USED(p_args);
    g_pwm_diag_isr_flag = true;
}

/*******************************************************************************************************************//**
 * Basic PWM-Diag example using g_timer0.
 *
 * Demonstrates:
 *   - R_PWM_DIAG_Open
 *   - R_PWM_DIAG_Start
 *   - R_PWM_DIAG_StatusGet
 *   - R_PWM_DIAG_DutyCycleSet
 *   - R_PWM_DIAG_OffsetSet
 *   - R_PWM_DIAG_ForceOutputSet
 *   - R_PWM_DIAG_InfoGet
 *   - R_PWM_DIAG_CallbackSet
 *   - R_PWM_DIAG_OutputIdleSet
 *   - R_PWM_DIAG_Stop
 *   - R_PWM_DIAG_Close
 *
 * Note: R_PWM_DIAG_Reset, R_PWM_DIAG_Enable, R_PWM_DIAG_Disable, R_PWM_DIAG_PeriodSet
 *       and R_PWM_DIAG_CompareMatchSet are not supported on RH850 U2x and return FSP_ERR_UNSUPPORTED
 **********************************************************************************************************************/
void r_pwm_diag_basic_example (void)
{
    fsp_err_t      err;
    timer_info_t   info   = {.count_direction = TIMER_DIRECTION_UP, .clock_frequency = 0U, .period_counts = 0U};
    timer_status_t status = {.counter = 0U, .state = TIMER_STATE_STOPPED, .is_rsf_active = false};

    //! [R_PWM_DIAG_Open]

    /* Open the PWM-Diag channel */
    err = R_PWM_DIAG_Open(&g_timer0_ctrl, &g_timer0_cfg);

    //! [R_PWM_DIAG_Open]

    assert(FSP_SUCCESS == err);

    //! [R_PWM_DIAG_CallbackSet]

    /* Set the callback function */
    err = R_PWM_DIAG_CallbackSet(&g_timer0_ctrl, pwm_diag_callback, NULL, NULL);

    //! [R_PWM_DIAG_CallbackSet]

    assert(FSP_SUCCESS == err);

    //! [R_PWM_DIAG_Start]

    /* Start the PWM-Diag counter */
    err = R_PWM_DIAG_Start(&g_timer0_ctrl);

    //! [R_PWM_DIAG_Start]

    assert(FSP_SUCCESS == err);

    //! [R_PWM_DIAG_StatusGet]

    /* Read the current timer state, counter value and simultaneous-rewrite-hold flag */
    err = R_PWM_DIAG_StatusGet(&g_timer0_ctrl, &status);

    //! [R_PWM_DIAG_StatusGet]

    assert(FSP_SUCCESS == err);

    while ((g_pwm_diag_isr_flag == 0))
    {
        ;
    }

    //! [R_PWM_DIAG_Stop]

    /* Stop the PWM-Diag counter */
    err = R_PWM_DIAG_Stop(&g_timer0_ctrl);

    //! [R_PWM_DIAG_Stop]

    assert(FSP_SUCCESS == err);

    //! [R_PWM_DIAG_Close]

    /* Release all hardware resources allocated by R_PWM_DIAG_Open */
    err = R_PWM_DIAG_Close(&g_timer0_ctrl);

    //! [R_PWM_DIAG_Close]

    assert(FSP_SUCCESS == err);

    /* Re-open the channel for the next part of the example */
    err = R_PWM_DIAG_Open(&g_timer0_ctrl, &g_timer0_cfg);
    assert(FSP_SUCCESS == err);

    /* Restore the callback after re-open (Close clears it via Open's common-cfg reset) */
    err = R_PWM_DIAG_CallbackSet(&g_timer0_ctrl, pwm_diag_callback, NULL, NULL);
    assert(FSP_SUCCESS == err);

    //! [R_PWM_DIAG_DutyCycleSet]

    /* Set PWM duty cycle to 50 % */
    err = R_PWM_DIAG_DutyCycleSet(&g_timer0_ctrl, PWM_DIAG_EXAMPLE_DUTY_CYCLE_50PCT, 0U);

    //! [R_PWM_DIAG_DutyCycleSet]

    assert(FSP_SUCCESS == err);

    /* Re-start the PWM-Diag counter */
    err = R_PWM_DIAG_Start(&g_timer0_ctrl);
    assert(FSP_SUCCESS == err);

    /* Wait for any pending simultaneous rewrite to complete before calling OffsetSet */
    do
    {
        err = R_PWM_DIAG_StatusGet(&g_timer0_ctrl, &status);
        assert(FSP_SUCCESS == err);
    } while (true == status.is_rsf_active);

    /* Shift the PWM rising-edge (and A/D trigger) by an offset count value */
    err = R_PWM_DIAG_OffsetSet(&g_timer0_ctrl, PWM_DIAG_EXAMPLE_OFFSET);
    assert(FSP_SUCCESS == err);

    /* Wait for the offset write to be latched before continuing */
    do
    {
        err = R_PWM_DIAG_StatusGet(&g_timer0_ctrl, &status);
        assert(FSP_SUCCESS == err);
    } while (true == status.is_rsf_active);

    /* Run the PWM output for 500 ms */
    R_BSP_SoftwareDelay(500U, BSP_DELAY_UNITS_MILLISECONDS);

    /* Force the PWGC_TOUTn pin to a fixed level regardless of the PWM counter */
    err = R_PWM_DIAG_ForceOutputSet(&g_timer0_ctrl, PWM_DIAG_OUTPUT_LEVEL_HIGH);
    assert(FSP_SUCCESS == err);

    R_BSP_SoftwareDelay(10U, BSP_DELAY_UNITS_MILLISECONDS);

    /* Demonstrate that the forced level can be changed to drive low */
    err = R_PWM_DIAG_ForceOutputSet(&g_timer0_ctrl, PWM_DIAG_OUTPUT_LEVEL_LOW);
    assert(FSP_SUCCESS == err);

    R_BSP_SoftwareDelay(10U, BSP_DELAY_UNITS_MILLISECONDS);

    /* Stop the PWM-Diag counter */
    err = R_PWM_DIAG_Stop(&g_timer0_ctrl);
    assert(FSP_SUCCESS == err);

    //! [R_PWM_DIAG_InfoGet]

    /* Retrieve channel information: count direction, period (counts) and clock frequency */
    err = R_PWM_DIAG_InfoGet(&g_timer0_ctrl, &info);

    //! [R_PWM_DIAG_InfoGet]

    assert(FSP_SUCCESS == err);

    /* Re-read status after stop */
    err = R_PWM_DIAG_StatusGet(&g_timer0_ctrl, &status);
    assert(FSP_SUCCESS == err);

    /* Restart the channel so that the callback can be triggered */
    err = R_PWM_DIAG_Start(&g_timer0_ctrl);
    assert(FSP_SUCCESS == err);

    //! [R_PWM_DIAG_OutputIdleSet]

    /* Drive the channel output to the idle (safe) level without stopping the counter */
    err = R_PWM_DIAG_OutputIdleSet(&g_timer0_ctrl);

    //! [R_PWM_DIAG_OutputIdleSet]

    assert(FSP_SUCCESS == err);

    /* Stop the channel before closing */
    err = R_PWM_DIAG_Stop(&g_timer0_ctrl);
    assert(FSP_SUCCESS == err);

    /* Release all hardware resources allocated by R_PWM_DIAG_Open */
    err = R_PWM_DIAG_Close(&g_timer0_ctrl);
    assert(FSP_SUCCESS == err);
}

/*******************************************************************************************************************//**
 * PWM-Diag A/D trigger example using g_timer1.
 *
 * Demonstrates:
 *   - R_PWM_DIAG_Open
 *   - R_PWM_DIAG_TriggerDelaySet
 *   - R_PWM_DIAG_ADTriggerEnable
 *   - R_PWM_DIAG_Start
 *   - R_PWM_DIAG_DutyCycleSet
 *   - R_PWM_DIAG_ADConvResultRead
 *   - R_PWM_DIAG_ADTriggerDisable
 *   - R_PWM_DIAG_OutputIdleSet
 *   - R_PWM_DIAG_Stop
 *   - R_PWM_DIAG_Close
 **********************************************************************************************************************/
void r_pwm_diag_adc_trigger_example (void)
{
    fsp_err_t err;
    uint16_t  adc_result = 0U;

    /* Open the PWM-Diag channel 1 */
    err = R_PWM_DIAG_Open(&g_timer1_ctrl, &g_timer1_cfg);
    assert(FSP_SUCCESS == err);

    /* Set the A/D trigger output delay time */
    err = R_PWM_DIAG_TriggerDelaySet(&g_timer1_ctrl, PWM_DIAG_EXAMPLE_AD_TRIGGER_DELAY);
    assert(FSP_SUCCESS == err);

    /* Enable A/D trigger output for the channel */
    err = R_PWM_DIAG_ADTriggerEnable(&g_timer1_ctrl);
    assert(FSP_SUCCESS == err);

    /* Start the channel */
    err = R_PWM_DIAG_Start(&g_timer1_ctrl);
    assert(FSP_SUCCESS == err);

    /* Set duty cycle to 0 % (output always low) to establish a known initial state */
    err = R_PWM_DIAG_DutyCycleSet(&g_timer1_ctrl, 0x0U, 0U);
    assert(FSP_SUCCESS == err);

    /* Attempt to update duty cycle while a simultaneous rewrite may be pending.
     * The driver returns FSP_ERR_HW_LOCKED when RSF=1; the application must wait and retry. */
    err = R_PWM_DIAG_DutyCycleSet(&g_timer1_ctrl, PWM_DIAG_EXAMPLE_DUTY_CYCLE_50PCT, 0U);

    if (FSP_ERR_HW_LOCKED == err)
    {
        /* Wait for RSF to clear (rewrite complete) then retry */
        R_BSP_SoftwareDelay(100U, BSP_DELAY_UNITS_MILLISECONDS);
        err = R_PWM_DIAG_DutyCycleSet(&g_timer1_ctrl, PWM_DIAG_EXAMPLE_DUTY_CYCLE_50PCT, 0U);
    }

    assert(FSP_SUCCESS == err);

    /* Allow a few PWM periods to pass so the PWSD can capture an A/D result */
    R_BSP_SoftwareDelay(100U, BSP_DELAY_UNITS_MILLISECONDS);

    /* Read the latest A/D conversion result captured by the PWSD unit */
    err = R_PWM_DIAG_ADConvResultRead(&g_timer1_ctrl, &adc_result);
    assert(FSP_SUCCESS == err);

    /* Disable A/D trigger output for the channel */
    err = R_PWM_DIAG_ADTriggerDisable(&g_timer1_ctrl);
    assert(FSP_SUCCESS == err);

    /* Drive output to idle level before stopping */
    err = R_PWM_DIAG_OutputIdleSet(&g_timer1_ctrl);
    assert(FSP_SUCCESS == err);

    /* Stop and close the channel */
    err = R_PWM_DIAG_Stop(&g_timer1_ctrl);
    assert(FSP_SUCCESS == err);

    err = R_PWM_DIAG_Close(&g_timer1_ctrl);
    assert(FSP_SUCCESS == err);
}

/*******************************************************************************************************************//**
 * main() is generated by the FSP Configuration editor and is used to generate threads if an RTOS is used.  This function
 * is called by main() when no RTOS is used.
 **********************************************************************************************************************/
#if (BSP_PE0_USED)
void hal_entry (void)
{
    /* Basic PWM-Diag operation: open, start, duty-cycle, offset, force-output, stop, close */
    r_pwm_diag_basic_example();

    /* A/D trigger operation: open, trigger delay, enable ADC trigger, read result, close */
    r_pwm_diag_adc_trigger_example();

    while (1)
    {
        ;
    }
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
