#include "hal_data.h"
#include <psm_u2b10_ep.h>
#include "bsp_api.h"
#include "r_ioport_api.h"
#include "r_ioport.h"

FSP_CPP_HEADER
void R_BSP_WarmStart(bsp_warm_start_event_t event);

FSP_CPP_FOOTER

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
static volatile uint8_t test_isr_flag = false;
void        gtm_psm_example(void);
static void gtm_psm_normal_mode_callback(timer_callback_args_t * p_args);

void abort(void);

/***********************************************************************************************************************
 * Example for GTM PSM normal mode.
 **********************************************************************************************************************/
void gtm_psm_example (void)
{
    fsp_err_t              err = FSP_SUCCESS;
    gtm_psm_status_check_t gtm_psm_status_check;

    /* Initializes the module. */
    err = R_GTM_Open(&g_timer0_ctrl, &g_timer0_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Write data to ARU. */
    err = R_GTM_ARU_WriteData(&g_timer0_ctrl, 0x00U, 0x002410U);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Open PSM module. */
    err = R_GTM_PSM_Open(&g_gtm_psm_ctrl, &g_gtm_psm_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Set callback function. */
    err = R_GTM_PSM_CallbackSet(&g_gtm_psm_ctrl, gtm_psm_normal_mode_callback, NULL, NULL);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Enable the PSM module. */
    err = R_GTM_PSM_Enable(&g_gtm_psm_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Disable F2A stream */
    err = R_GTM_F2A_Disable(&g_gtm_psm_ctrl, 0U);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Write data to AFD. */
    err = R_GTM_AFD_Write_Data(&g_gtm_psm_ctrl, 0U, 0x0012345U);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Write data to AFD. */
    err = R_GTM_AFD_Write_Data(&g_gtm_psm_ctrl, 0U, 0x0012345U);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Write data to AFD. */
    err = R_GTM_AFD_Write_Data(&g_gtm_psm_ctrl, 0U, 0x0012345U);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Write data to AFD. */
    err = R_GTM_AFD_Write_Data(&g_gtm_psm_ctrl, 0U, 0x0012345U);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Write data to AFD. */
    err = R_GTM_AFD_Write_Data(&g_gtm_psm_ctrl, 0U, 0x0012345U);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Enable the F2A module. */
    err = R_GTM_F2A_Enable(&g_gtm_psm_ctrl, 1U);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Check FIFO status. */
    err = R_GTM_PSM_CommonStatusGet(&g_gtm_psm_ctrl, &gtm_psm_status_check, 0U);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Wait for the PSM interrupt to occur. */
    while (!test_isr_flag)
    {
        ;
    }

    /* Handle any errors. This function should be defined by the user. */
    assert(true == test_isr_flag);

    /* Reset flag */
    test_isr_flag = false;

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Check data transfer from AFD. */
    err = R_GTM_ARU_ReadData(&g_timer0_ctrl, F2A0_WRADDR0);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Close the PSM module. */
    err = R_GTM_PSM_Close(&g_gtm_psm_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Close the GTM module. */
    err = R_GTM_Close(&g_timer0_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);
}

//! [R_GTM_PSM_Example]

/***********************************************************************************************************************
 * Callback function
 **********************************************************************************************************************/
static void gtm_psm_normal_mode_callback (timer_callback_args_t * p_args)
{
    FSP_PARAMETER_NOT_USED(p_args);
    test_isr_flag = true;
}
