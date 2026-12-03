/***********************************************************************************************************************
 * File Name    : r_gtm_mcs_adci_u2b6_ep.c
 * Description  : Contains declarations of data structures and functions used in r_gtm_mcs_adci_u2b6_ep.c
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_gtm_mcs_adci_u2b6_ep.h"
#include "./mcs/mcs_adci_example.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/
void gtm_mcs_callback(gtm_mcs_callback_args_t * p_args);

#if (BSP_FEATURE_EMU_IS_AVAILABLE)
static void emu3s_trigger_data(void);

#endif

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/

#if (BSP_FEATURE_EMU_IS_AVAILABLE)
static fsp_err_t        err = FSP_SUCCESS;
static gtm_mcs_status_t g_gtm0_mcs0_adci_example_status;
static bool             adci_ack = false;
#endif

/***********************************************************************************************************************
 * Public functions
 **********************************************************************************************************************/

#if (BSP_FEATURE_EMU_IS_AVAILABLE)

//! [R_GTM_MCS_ADCI_EXAMPLE]

void gtm_mcs_adci_example ()
{
    /* Open EMU3S module. */
    R_EMU3S_Open(&g_emu3s0_adci_example_ctrl, &g_emu3s0_adci_example_cfg);

    /* Open GTM Common. */
    R_GTM_Open(&g_gtm0_adci_example_ctrl, &g_gtm0_adci_example_cfg);

    /* Open ATOM submodule. */
    R_GTM_ATOM_Open(&g_gtm0_atom0_ch0_adci_example_ctrl, &g_gtm0_atom0_ch0_adci_example_cfg);
    R_GTM_ATOM_Start(&g_gtm0_atom0_ch0_adci_example_ctrl);

    //! [R_GTM_MCS_Open]

    /* Initialize MCS instance. */
    err = R_GTM_MCS_Open(&g_gtm0_mcs0_adci_example_ctrl, &g_gtm0_mcs0_adci_example_cfg);

    //! [R_GTM_MCS_Open]

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_GTM_MCS_CallbackSet]

    /* Set callback function to notify user whenever an event occurs. */
    err = R_GTM_MCS_CallbackSet(&g_gtm0_mcs0_adci_example_ctrl, gtm_mcs_callback, NULL, NULL);

    //! [R_GTM_MCS_CallbackSet]

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_GTM_MCS_ProgramLoad]

    /* Load MCS program C-array into MCS RAM. */
    err = R_GTM_MCS_ProgramLoad(&g_gtm0_mcs0_adci_example_ctrl,
                                mcs_adci_example,
                                OFFSET_MCS_ADCI_EXAMPLE,
                                SIZE_MCS_ADCI_EXAMPLE);

    //! [R_GTM_MCS_ProgramLoad]

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_GTM_MCS_ChannelEnable]

    /* Enable MCS channel. */
    err = R_GTM_MCS_ChannelEnable(&g_gtm0_mcs0_adci_example_ctrl, GTM_MCS_CHANNEL_0);

    //! [R_GTM_MCS_ChannelEnable]

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_GTM_MCS_StatusGet]

    /* Get status of MCS instance. */
    err = R_GTM_MCS_StatusGet(&g_gtm0_mcs0_adci_example_ctrl, &g_gtm0_mcs0_adci_example_status);

    //! [R_GTM_MCS_StatusGet]

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* CHECKPOINT_1: Verify R5 and R6 store the value of trigger bit and share interrupt bit. */
    assert(0x1 == g_gtm0_mcs0_adci_example_status.ch_status[GTM_MCS_CHANNEL_0].r5);
    assert(0x1 == g_gtm0_mcs0_adci_example_status.ch_status[GTM_MCS_CHANNEL_0].r6);

    /* Trigger update data on EMU3S. */
    emu3s_trigger_data();

    //! [R_GTM_MCS_TriggerSet]

    /* Set trigger bit to start MCS program. */
    err = R_GTM_MCS_TriggerSet(&g_gtm0_mcs0_adci_example_ctrl, GTM_MCS_TRIGGER_BIT_0);

    //! [R_GTM_MCS_TriggerSet]

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* CHECKPOINT_2: Waiting for notification from MCS program that EMU3S data has been read and transferred. */
    while (false == adci_ack)
    {
        /* Do nothing. */
    }

    /* Get status of MCS instance. */
    err = R_GTM_MCS_StatusGet(&g_gtm0_mcs0_adci_example_ctrl, &g_gtm0_mcs0_adci_example_status);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* CHECKPOINT_3: Verify R0 and R1 store the value of SR0 and SR1. */
    assert(0x1389 == g_gtm0_mcs0_adci_example_status.ch_status[GTM_MCS_CHANNEL_0].r0);
    assert(0x9C5 == g_gtm0_mcs0_adci_example_status.ch_status[GTM_MCS_CHANNEL_0].r1);

    //! [R_GTM_MCS_ChannelReset]

    /* Reset MCS channel. */
    err = R_GTM_MCS_ChannelReset(&g_gtm0_mcs0_adci_example_ctrl, GTM_MCS_CHANNEL_0);

    //! [R_GTM_MCS_ChannelReset]

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Get status of MCS instance. */
    err = R_GTM_MCS_StatusGet(&g_gtm0_mcs0_adci_example_ctrl, &g_gtm0_mcs0_adci_example_status);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* CHECKPOINT_4: Verify R0 and R1 are reset to zeros. */
    assert(0U == g_gtm0_mcs0_adci_example_status.ch_status[GTM_MCS_CHANNEL_0].r0);
    assert(0U == g_gtm0_mcs0_adci_example_status.ch_status[GTM_MCS_CHANNEL_0].r1);

    //! [R_GTM_MCS_RamReset]

    /* Reset RAM in case loading another MCS program. */
    err = R_GTM_MCS_RamReset(&g_gtm0_mcs0_adci_example_ctrl);

    //! [R_GTM_MCS_RamReset]

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* CHECKPOINT_5: Verify RAM is reset to zeros. */
    assert(0U == g_gtm0_mcs0_adci_example_ctrl.p_ram->MCSn_MEM);

    //! [R_GTM_MCS_Close]

    /* De-initialize MCS instance. */
    err = R_GTM_MCS_Close(&g_gtm0_mcs0_adci_example_ctrl);

    //! [R_GTM_MCS_Close]

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);
}

//! [R_GTM_MCS_ADCI_EXAMPLE]

#endif                                 // (BSP_FEATURE_EMU_IS_AVAILABLE)

/***********************************************************************************************************************
 * Private functions
 **********************************************************************************************************************/
void gtm_mcs_callback (gtm_mcs_callback_args_t * p_args)
{
#if (BSP_FEATURE_EMU_IS_AVAILABLE)
    if (GTM_MCS_EVENT_S_IRQ == p_args->cb_event)
    {
        adci_ack = true;
    }
    else
    {
        /* Do nothing. */
    }
#endif
}

#if (BSP_FEATURE_EMU_IS_AVAILABLE)
static void emu3s_trigger_data (void)
{
    R_EMU3S0_Type * p_emu3s0_reg = R_EMU3S0;

    /* Select SW trigger as start-up source for PWM-IP. */
    p_emu3s0_reg->EMU3nIPTRG_b.PWMIPTRG = 0;

    /* Simulate data for EMU3S module.
     * EMU3S: CARR = 4000
     *        PWMUIP = PWMVIP = PWMWIP = 2000
     * ATOM: SR0 = (4000 * 2.5)/2 + 1 = 5001 = 0x1389
     *       SR1 = 5001 - ((2000 * 2.5) + 1)/2 = 2501 = 0x9C5
     */
    p_emu3s0_reg->EMU3nCARR = 4000U;
    R_EMU3S_PwmOutputModeSet(&g_emu3s0_adci_example_ctrl, EMU3S_COMPARISION_VALUE_BY_SOFTWARE_INPUT);
    R_EMU3S_PwmSoftwareDutyCycleSet(&g_emu3s0_adci_example_ctrl, 0.5F, 0.5F, 0.5F);
    R_EMU3S_PwmSoftwareDataTransfer(&g_emu3s0_adci_example_ctrl);

    /* SW trigger. */
    R_EMU3S_SoftwareStart(&g_emu3s0_adci_example_ctrl, EMU3S_SOFTWARE_STARTUP_PWM_IP);
}

#endif                                 // ((BSP_FEATURE_EMU_IS_AVAILABLE))
