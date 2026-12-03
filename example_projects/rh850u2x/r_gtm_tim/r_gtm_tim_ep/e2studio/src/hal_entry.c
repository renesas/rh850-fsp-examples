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

void Run_GTM_TIM_Example_Project();
void gtm_tim_callback(timer_callback_args_t * p_args);

uint8_t g_gtm_tim_flag = false;

void abort (void)
{
    /* TODO: add your own code here */
    while (1)
    {
    }
}

/*******************************************************************************************************************//**
 * Callback function
 **********************************************************************************************************************/
void gtm_tim_callback (timer_callback_args_t * p_args)
{
    FSP_PARAMETER_NOT_USED(p_args);
    g_gtm_tim_flag = true;
}

/*******************************************************************************************************************//**
 * GTM TIM Example Project
 **********************************************************************************************************************/
void Run_GTM_TIM_Example_Project ()
{
    fsp_err_t      status;
    gtm_tim_info_t gtm_tim_info;
    g_gtm_tim_flag = false;

    /* Open IOPORT module. */
    status = R_IOPORT_Open(&g_ioport_ctrl, &g_bsp_pin_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == status);

    /* Configure IOPORT pins */
    status = R_IOPORT_PinsCfg(&g_ioport_ctrl, &g_bsp_pin_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == status);

    /* Initializes the GTM module. */
    status = R_GTM_Open(&g_timer0_ctrl, &g_timer0_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == status);

    /* Open TIM channel. */
    status = R_GTM_TIM_Open(&g_timer1_tim_ctrl, &g_timer1_tim_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == status);

    /* Set callback function for TIM channel. */
    status = R_GTM_TIM_CallbackSet(&g_timer1_tim_ctrl, gtm_tim_callback, NULL, NULL);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == status);

    /* Start TIM channel. */
    status = R_GTM_TIM_Start(&g_timer1_tim_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == status);

    /* Open ATOM channel. */
    status = R_GTM_ATOM_Open(&g_timer2_atom_ctrl, &g_timer2_atom_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == status);

    /* Start ATOM channel. */
    status = R_GTM_ATOM_Start(&g_timer2_atom_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == status);

    /* Get Common information of TIM channel. */
    status = R_GTM_TIM_CommonInfoGet(&g_timer1_tim_ctrl, &gtm_tim_info);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == status);

    /* Wait for the TIM interrupt to occur. */
    while (!g_gtm_tim_flag)
    {
        ;
    }

    /* Handle any errors. This function should be defined by the user. */
    assert(true == g_gtm_tim_flag);

    /* Reset flag */
    g_gtm_tim_flag = false;

    /* Stop TIM channel. */
    status = R_GTM_TIM_Stop(&g_timer1_tim_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == status);

    /* Reset TIM channel. */
    status = R_GTM_TIM_Reset(&g_timer1_tim_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == status);

    /* Close TIM channel. */
    status = R_GTM_TIM_Close(&g_timer1_tim_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == status);

    /* Close GTM. */
    status = R_GTM_Close(&g_timer0_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == status);

    /* Stop ATOM Channel. */
    status = R_GTM_ATOM_Stop(&g_timer2_atom_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == status);

    /* Close ATOM Channel. */
    status = R_GTM_ATOM_Close(&g_timer2_atom_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == status);

    /* Close IOPORT module. */
    status = R_IOPORT_Close(&g_ioport_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == status);
}

/*******************************************************************************************************************//**
 * main() is generated by the FSP Configuration editor and is used to generate threads if an RTOS is used.  This function
 * is called by main() when no RTOS is used.
 **********************************************************************************************************************/
#if (BSP_PE0_USED)
void hal_entry (void)
{
    /* TODO: add your own code here */
    Run_GTM_TIM_Example_Project();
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
