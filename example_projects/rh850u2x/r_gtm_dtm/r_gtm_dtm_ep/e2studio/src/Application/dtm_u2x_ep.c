/***********************************************************************************************************************
 * File Name    : dtm_u2x_ep.c
 * Description  : Contains declarations of data structures and functions used in dtm_u2x_ep.c
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "hal_data.h"
#include "dtm_u2x_ep.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private variables
 **********************************************************************************************************************/

/* Pointer to the value used to update the dead time shadow register. */
gtm_dtm_dead_time_shadow_t g_gtm_dtm0_dead_time_update =
{
    .rising_trigger_edge     = GTM_DTM_DEAD_TIME_UPDATE_TRIGGER_EDGE_RISING,
    .falling_trigger_edge    = GTM_DTM_DEAD_TIME_UPDATE_TRIGGER_EDGE_FALLING,
    .dead_time_relrise_ticks = 400,
    .dead_time_relfall_ticks = 400,
};

gtm_dtm_shadow_register_t g_gtm_dtm0_dead_time_shadow_register =
{
    .dead_time_path_output_0   = GTM_DTM_DEAD_TIME_PATH_ENABLE,
    .dead_time_path_output_1   = GTM_DTM_DEAD_TIME_PATH_ENABLE,
    .polarity_output_0         = GTM_DTM_POLARITY_OUTPUT_NOT_INVERTED,
    .polarity_output_1         = GTM_DTM_POLARITY_OUTPUT_NOT_INVERTED,
    .output_0_mode_control     = GTM_DTM_OUTPUT_MODE_CONTROL_FUNCTIONAL_OUTPUT,
    .output_1_mode_control     = GTM_DTM_OUTPUT_MODE_CONTROL_FUNCTIONAL_OUTPUT,
    .output_0_signal_level_1st = GTM_DTM_OUTPUT_SIGNAL_LEVEL_0,
    .output_1_signal_level_1st = GTM_DTM_OUTPUT_SIGNAL_LEVEL_1,
    .output_0_signal_level_2nd = GTM_DTM_OUTPUT_SIGNAL_LEVEL_0,
    .output_1_signal_level_2nd = GTM_DTM_OUTPUT_SIGNAL_LEVEL_1,
};

/***********************************************************************************************************************
 * Public functions
 **********************************************************************************************************************/

void dtm_example_app (void)
{
    r_dtm_basic_example();

    R_BSP_SoftwareDelay(5, BSP_DELAY_UNITS_SECONDS);
}

/***********************************************************************************************************************
 * Private functions
 **********************************************************************************************************************/

void r_dtm_basic_example (void)
{
    fsp_err_t err = FSP_SUCCESS;

    //! [R_GTM_Open]

    /* Initialize GTM common. */
    err = R_GTM_Open(&g_timer0_ctrl, &g_timer0_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_GTM_ATOM_Open]

    /* Initialize ATOM Unit 0 Channel 0. */
    err = R_GTM_ATOM_Open(&g_somp_UD_ch0_ctrl, &g_somp_UD_ch0_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Initialize ATOM Unit 0 Channel 1. */
    err = R_GTM_ATOM_Open(&g_somp_UD_ch1_ctrl, &g_somp_UD_ch1_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Delay to view the wave. */
    R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);

    //! [R_GMT_DTM_Open]

    /* Initializes the DTM module. */
    /* CDTM0 DTM Unit 4 Channel 1 used for ATOM Unit 0 Channel 1. */
    err = R_GTM_DTM_Open(&g_gtm_dtm0_ctrl, &g_gtm_dtm0_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_GTM_DTM_SynchronousUpdate]

    /* Update Synchronous DTM Unit 4 Channel 1. */
    err = R_GTM_DTM_SynchronousUpdate(&g_gtm_dtm0_ctrl, &g_gtm_dtm0_dead_time_shadow_register);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_GTM_DTM_DeadTimeSet]

    /* Update Dead time DTM Unit 4 Channel 1. */
    err = R_GTM_DTM_DeadTimeSet(&g_gtm_dtm0_ctrl, &g_gtm_dtm0_dead_time_update);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_GTM_ATOM_Start]

    /* Start ATOM Unit 0 Channel 0 to begin synchronization for the 2 ATOM channels. */
    err = R_GTM_ATOM_Start(&g_somp_UD_ch0_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Delay to view the wave. */
    R_BSP_SoftwareDelay(1U, BSP_DELAY_UNITS_SECONDS);

    //! [R_GTM_ATOM_DutyCycleSet]

    /* Set duty cycle ATOM Unit 0 Channel 1 to 75%. */
    err = R_GTM_ATOM_DutyCycleSet(&g_somp_UD_ch1_ctrl, 7500U, 0);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Delay to view the wave. */
    R_BSP_SoftwareDelay(1U, BSP_DELAY_UNITS_MILLISECONDS);

    //! [R_GTM_ATOM_Stop]

    /* Stop ATOM Unit 0 Channel 0 (Channel Synchronization). */
    err = R_GTM_ATOM_Stop(&g_somp_UD_ch0_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_GTM_ATOM_Close]

    /* Close ATOM Unit 0 Channel 0 (Channel Synchronization). */
    err = R_GTM_ATOM_Close(&g_somp_UD_ch0_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Close ATOM Unit 0 Channel 1. */
    err = R_GTM_ATOM_Close(&g_somp_UD_ch1_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_GTM_DTM_Close]

    /* Close DTM Channel synchronization. */
    err = R_GTM_DTM_Close(&g_gtm_dtm0_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    //! [R_GTM_Close]

    /* Close GTM Common */
    err = R_GTM_Close(&g_timer0_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);
}
