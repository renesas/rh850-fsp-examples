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
 * Private function prototypes
 **********************************************************************************************************************/
void r_psi5s_send_cmd_example(void);
void r_psi5s_send_ddsr_example(void);
void user_psi5s_callback(psi5s_callback_args_t * p_args);

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/

uint8_t psi5s0_rx_flag = 0;
uint8_t psi5s0_tx_flag = 0;

psi5s_mailbox_t p_mailbox_data[PSI5S_NUM_CHANNELS][PSI5S_NUM_PACKET_FRAMES];

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/
void abort ()
{
    /* Do nothing */
};

void user_psi5s_callback (psi5s_callback_args_t * p_args)
{
    fsp_err_t err = FSP_SUCCESS;

    if (p_args->event == PSI5S_EVENT_TX_CMD_FINISH)
    {
        ;                              /* do nothing */
    }

    if (p_args->event == PSI5S_EVENT_DDSR_FINISH)
    {
        /* Set Tx flag */
        psi5s0_tx_flag = 1;
    }

    if (p_args->event == PSI5S_EVENT_RX_FINISH)
    {
        /* Set Rx flag */
        psi5s0_rx_flag = 1;

        //! [R_PSI5S_Read]
        err = R_PSI5S_Read(&g_psi5s0_ctrl, &p_mailbox_data[0][0], p_args->channel);

        /* Handle any errors. This function should be defined by the user. */
        assert(FSP_SUCCESS == err);

        //! [R_PSI5S_Read]
    }
}

void r_psi5s_send_cmd_example ()
{
    //! [R_PSI5S_Basic_example_cmd_data]

    uint8_t p_tx_data[] = {0x02u, 0x9Cu};

    psi5s_tx_info_t tx_info =
    {
        .command_id = 0x00u,           /* TDT1 */
        .chid       = 0x00u,           /* TDT1 */
        .address    = 0x28u,           /* TDT2 */
        .data_len   = 2u,              /* data len */
        .data       = p_tx_data,       /* TDT3 -> TDT8 */

        .ddsr_trans_type = PSI5S_DDSR_TRANS_TYPE_LONG,
        .tx_data         = 0x0,
    };

    //! [R_PSI5S_Basic_example_cmd_data]

    fsp_err_t err = FSP_SUCCESS;

    //! [R_PSI5S_Open]

    /* Open PSI5S module */
    err = R_PSI5S_Open(&g_psi5s0_ctrl, &g_psi5s0_cfg);

    /* Handle errors */
    assert(FSP_SUCCESS == err);

    //! [R_PSI5S_Open]

    //! [R_PSI5S_CallbackSet]

    /* Set callback for PSI5S module */
    err = R_PSI5S_CallbackSet(&g_psi5s0_ctrl, user_psi5s_callback, NULL, NULL);

    /* Handle errors */
    assert(FSP_SUCCESS == err);

    //! [R_PSI5S_CallbackSet]

    //! [R_PSI5S_Start]

    /* Start PSI5S module */
    err = R_PSI5S_Start(&g_psi5s0_ctrl);

    /* Handle errors */
    assert(FSP_SUCCESS == err);

    //! [R_PSI5S_Start]

    //! [R_PSI5S_Write]

    /* Send R_PSI5S_Basic_example_cmd_data */
    err = R_PSI5S_Write(&g_psi5s0_ctrl, PSI5S_CHANNEL_0, &tx_info);

    /* Handle errors */
    assert(FSP_SUCCESS == err);

    //! [R_PSI5S_Write]

    while (1 != psi5s0_rx_flag)
    {
        ;
    }

    /* Check if receive correct data */
    assert(p_mailbox_data[0][0].rx_data == 0x28u);

    //! [R_PSI5S_Stop]

    /* Stop PSI5S module */
    err = R_PSI5S_Stop(&g_psi5s0_ctrl);

    /* Handle errors */
    assert(FSP_SUCCESS == err);

    //! [R_PSI5S_Stop]

    //! [R_PSI5S_Close]

    /* Close PSI5S module */
    err = R_PSI5S_Close(&g_psi5s0_ctrl);

    /* Handle errors */
    assert(FSP_SUCCESS == err);

    //! [R_PSI5S_Close]
}

void r_psi5s_send_ddsr_example ()
{
    //! [R_PSI5S_Basic_example_ddsr_data]

    uint8_t p_tx_none[] = {0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u};

    psi5s_tx_info_t tx_ddsr_xxlong =
    {
        .command_id = 0x00u,
        .chid       = 0x00u,
        .address    = 0x00u,
        .data_len   = 0u,
        .data       = p_tx_none,

        .ddsr_trans_type = PSI5S_DDSR_TRANS_TYPE_LONG, /* DDSR transmit data frames type */
        .tx_data         = 0xBB6DA3,                   /* DDSR transmit data */
    };

    //! [R_PSI5S_Basic_example_ddsr_data]

    fsp_err_t err = FSP_SUCCESS;

    //! [R_PSI5S_Open]

    /* Open PSI5S module */
    err = R_PSI5S_Open(&g_psi5s0_ctrl, &g_psi5s0_cfg);

    /* Handle errors */
    assert(FSP_SUCCESS == err);

    //! [R_PSI5S_Open]

    //! [R_PSI5S_CallbackSet]

    /* Set callback for PSI5S module */
    err = R_PSI5S_CallbackSet(&g_psi5s0_ctrl, user_psi5s_callback, NULL, NULL);

    /* Handle errors */
    assert(FSP_SUCCESS == err);

    //! [R_PSI5S_CallbackSet]

    //! [R_PSI5S_Start]

    /* Start PSI5S module */
    err = R_PSI5S_Start(&g_psi5s0_ctrl);

    /* Handle errors */
    assert(FSP_SUCCESS == err);

    //! [R_PSI5S_Start]

    //! [R_PSI5S_Write]

    /* Send R_PSI5S_Basic_example_ddsr_data */
    err = R_PSI5S_Write(&g_psi5s0_ctrl, PSI5S_CHANNEL_1, &tx_ddsr_xxlong);

    /* Handle errors */
    assert(FSP_SUCCESS == err);

    //! [R_PSI5S_Write]

    while (1 != psi5s0_tx_flag)
    {
        ;
    }

    //! [R_PSI5S_Stop]

    /* Stop PSI5S module */
    err = R_PSI5S_Stop(&g_psi5s0_ctrl);

    /* Handle errors */
    assert(FSP_SUCCESS == err);

    //! [R_PSI5S_Stop]

    //! [R_PSI5S_Close]

    /* Close PSI5S module */
    err = R_PSI5S_Close(&g_psi5s0_ctrl);

    /* Handle errors */
    assert(FSP_SUCCESS == err);

    //! [R_PSI5S_Close]
}

/*******************************************************************************************************************//**
 * main() is generated by the FSP Configuration editor and is used to generate threads if an RTOS is used.  This function
 * is called by main() when no RTOS is used.
 **********************************************************************************************************************/
#if (BSP_PE0_USED)
void hal_entry (void)
{
    /* R_PSI5S_Basic_send_cmd */
    r_psi5s_send_cmd_example();

    /* R_PSI5S_Basic_send_ddsr */
    r_psi5s_send_ddsr_example();

    while (1)
    {
        ;                              /* do nothing */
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
