/***********************************************************************************************************************
 * File Name    : r_gtm_mcs_mutex_u2a16_ep.c
 * Description  : Contains declarations of data structures and functions used in r_gtm_mcs_mutex_u2a16_ep.c
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_gtm_mcs_mutex_u2a16_ep.h"
#include "./mcs/mcs_mutex_example.h"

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

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/
static fsp_err_t        err = FSP_SUCCESS;
static gtm_mcs_status_t g_gtm0_mcs0_mutex_example_status;
static bool             mcs_worker1_ack = false;
static bool             mcs_worker2_ack = false;
static bool             mcs_worker3_ack = false;

/***********************************************************************************************************************
 * Public functions
 **********************************************************************************************************************/

//! [R_GTM_MCS_MUTEX_EXAMPLE]

void gtm_mcs_mutex_example ()
{
    uint32_t mutex_value_addr = (R_GTM0_MCS0_MEM_BASE + MUTEX_VALUE_ADDR);

    /* Open GTM Common. */
    R_GTM_Open(&g_gtm0_mutex_example_ctrl, &g_gtm0_mutex_example_cfg);

    //! [R_GTM_MCS_Open]

    /* Initialize MCS instance. */
    err = R_GTM_MCS_Open(&g_gtm0_mcs0_mutex_example_ctrl, &g_gtm0_mcs0_mutex_example_cfg);

    //! [R_GTM_MCS_Open]

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_GTM_MCS_CallbackSet]

    /* Set callback function to notify user whenever an event occurs. */
    err = R_GTM_MCS_CallbackSet(&g_gtm0_mcs0_mutex_example_ctrl, gtm_mcs_callback, NULL, NULL);

    //! [R_GTM_MCS_CallbackSet]

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_GTM_MCS_ProgramLoad]

    /* Load MCS program C-array into MCS RAM. */
    err = R_GTM_MCS_ProgramLoad(&g_gtm0_mcs0_mutex_example_ctrl,
                                mcs_mutex_example,
                                OFFSET_MCS_MUTEX_EXAMPLE,
                                SIZE_MCS_MUTEX_EXAMPLE);

    //! [R_GTM_MCS_ProgramLoad]

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_GTM_MCS_ChannelEnable]

    /* Enable MCS channel 0 as mcs_gatekeeper. */
    err = R_GTM_MCS_ChannelEnable(&g_gtm0_mcs0_mutex_example_ctrl, GTM_MCS_CHANNEL_0);

    //! [R_GTM_MCS_ChannelEnable]

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_GTM_MCS_StatusGet]

    /* Get status of MCS instance. */
    err = R_GTM_MCS_StatusGet(&g_gtm0_mcs0_mutex_example_ctrl, &g_gtm0_mcs0_mutex_example_status);

    //! [R_GTM_MCS_StatusGet]

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* CHECKPOINT_1: Verify the mcs_gatekeeper is looping for mutex request from the workers. */
    assert(0U != g_gtm0_mcs0_mutex_example_status.ch_status[GTM_MCS_CHANNEL_0].r1);
    assert(0xFF == *((volatile uint32_t *) mutex_value_addr));

    /* Enable MCS channel 1 as mcs_worker1. */
    err = R_GTM_MCS_ChannelEnable(&g_gtm0_mcs0_mutex_example_ctrl, GTM_MCS_CHANNEL_1);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Get status of MCS instance. */
    err = R_GTM_MCS_StatusGet(&g_gtm0_mcs0_mutex_example_ctrl, &g_gtm0_mcs0_mutex_example_status);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* CHECKPOINT_2: Verify the mcs_worker1 has entered the critical region. */
    while (false == mcs_worker1_ack)
    {
        /* Do nothing. */
    }

    assert(GTM_MCS_BIT_CLEAR == g_gtm0_mcs0_mutex_example_status.ch_status[GTM_MCS_CHANNEL_1].en);
    assert(0x11 == *((volatile uint32_t *) mutex_value_addr));

    /* Enable MCS channel 2 as mcs_worker2. */
    err = R_GTM_MCS_ChannelEnable(&g_gtm0_mcs0_mutex_example_ctrl, GTM_MCS_CHANNEL_2);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Get status of MCS instance. */
    err = R_GTM_MCS_StatusGet(&g_gtm0_mcs0_mutex_example_ctrl, &g_gtm0_mcs0_mutex_example_status);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* CHECKPOINT_3: Verify the mcs_worker2 has entered the critical region. */
    while (false == mcs_worker2_ack)
    {
        /* Do nothing. */
    }

    assert(GTM_MCS_BIT_CLEAR == g_gtm0_mcs0_mutex_example_status.ch_status[GTM_MCS_CHANNEL_2].en);
    assert(0x22 == *((volatile uint32_t *) mutex_value_addr));

    /* Enable MCS channel 2 as mcs_worker2. */
    err = R_GTM_MCS_ChannelEnable(&g_gtm0_mcs0_mutex_example_ctrl, GTM_MCS_CHANNEL_3);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Get status of MCS instance. */
    err = R_GTM_MCS_StatusGet(&g_gtm0_mcs0_mutex_example_ctrl, &g_gtm0_mcs0_mutex_example_status);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* CHECKPOINT_4: Verify the mcs_worker2 has entered the critical region. */
    while (false == mcs_worker3_ack)
    {
        /* Do nothing. */
    }

    assert(GTM_MCS_BIT_CLEAR == g_gtm0_mcs0_mutex_example_status.ch_status[GTM_MCS_CHANNEL_3].en);
    assert(0x33 == *((uint32_t *) mutex_value_addr));

    //! [R_GTM_MCS_Close]

    /* De-initialize MCS instance. */
    err = R_GTM_MCS_Close(&g_gtm0_mcs0_mutex_example_ctrl);

    //! [R_GTM_MCS_Close]

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);
}

//! [R_GTM_MCS_MUTEX_EXAMPLE]

/***********************************************************************************************************************
 * Private functions
 **********************************************************************************************************************/
void gtm_mcs_callback (gtm_mcs_callback_args_t * p_args)
{
    if (GTM_MCS_EVENT_CH_IRQ == p_args->cb_event)
    {
        if (GTM_MCS_CHANNEL_1 == p_args->factor)
        {
            mcs_worker1_ack = true;
        }
        else if (GTM_MCS_CHANNEL_2 == p_args->factor)
        {
            mcs_worker2_ack = true;
        }
        else if (GTM_MCS_CHANNEL_3 == p_args->factor)
        {
            mcs_worker3_ack = true;
        }
        else
        {
            /* Do nothing. */
        }
    }
    else
    {
        /* Do nothing. */
    }
}
