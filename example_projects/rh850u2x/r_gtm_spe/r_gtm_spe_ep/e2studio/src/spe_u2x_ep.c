#include "hal_data.h"
#include "bsp_api.h"
#include "r_ioport_api.h"
#include "r_ioport.h"
#include "spe_u2x_ep.h"

FSP_CPP_HEADER
void R_BSP_WarmStart(bsp_warm_start_event_t event);

FSP_CPP_FOOTER

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
volatile uint8_t test_isr_flag = false;
void        gtm_spe_example(void);
static void gtm_spe_input_callback(timer_callback_args_t * p_args);

void abort(void);

/***********************************************************************************************************************
 * Example for External Event Count Function of TAUD module.
 **********************************************************************************************************************/
void gtm_spe_example (void)
{
    fsp_err_t    err = FSP_SUCCESS;
    gtm_status_t gtm_status;

    /* Initializes the module. */
    err = R_GTM_Open(&g_timer0_ctrl, &g_timer0_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Get common status of the timer. */
    err = R_GTM_CommonStatusGet(&g_timer0_ctrl, &gtm_status);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Open SPE module. */
    err = R_GTM_SPE_Open(&g_gtm_spe_ctrl, &g_gtm_spe_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Set callback function. */
    err = R_GTM_SPE_CallbackSet(&g_gtm_spe_ctrl, gtm_spe_input_callback, NULL, NULL);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Enable input*/
    err = R_GTM_SPE_Enable(&g_gtm_spe_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Open TIM channel 0. */
    err = R_GTM_TIM_Open(&g_tim0_ctrl, &g_tim0_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Start TIM channel 0. */
    err = R_GTM_TIM_Start(&g_tim0_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Open TIM channel 1. */
    err = R_GTM_TIM_Open(&g_tim1_ctrl, &g_tim1_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Start TIM channel 1. */
    err = R_GTM_TIM_Start(&g_tim1_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Open TIM channel 2. */
    err = R_GTM_TIM_Open(&g_tim2_ctrl, &g_tim2_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Start TIM channel 2. */
    err = R_GTM_TIM_Start(&g_tim2_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Dummy the TIM input signal. */
    R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_P00_PIN_3, BSP_IO_LEVEL_HIGH);
    R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_P00_PIN_4, BSP_IO_LEVEL_HIGH);
    R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_P00_PIN_5, BSP_IO_LEVEL_HIGH);

    R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_P00_PIN_3, BSP_IO_LEVEL_LOW);
    R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_P00_PIN_4, BSP_IO_LEVEL_LOW);
    R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_P00_PIN_5, BSP_IO_LEVEL_LOW);

    R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_P00_PIN_5, BSP_IO_LEVEL_HIGH);
    R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_P00_PIN_4, BSP_IO_LEVEL_HIGH);
    R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_P00_PIN_3, BSP_IO_LEVEL_HIGH);

    R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_P00_PIN_5, BSP_IO_LEVEL_LOW);
    R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_P00_PIN_4, BSP_IO_LEVEL_LOW);
    R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_P00_PIN_3, BSP_IO_LEVEL_LOW);

    /* Wait for the SPE interrupt to occur. */
    while (!test_isr_flag)
    {
        ;
    }

    /* Handle any errors. This function should be defined by the user. */
    assert(true == test_isr_flag);

    /* Reset flag */
    test_isr_flag = false;

    /* Reset Revolution Counter Compare Value */
    err = R_GTM_SPE_Reset(&g_gtm_spe_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Disable SPE input*/
    err = R_GTM_SPE_Disable(&g_gtm_spe_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Stop SPE module*/
    err = R_GTM_SPE_Close(&g_gtm_spe_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Stop TIM channel 0. */
    err = R_GTM_TIM_Stop(&g_tim0_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Close TIM channel 0. */
    err = R_GTM_TIM_Close(&g_tim0_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Stop TIM channel 1. */
    err = R_GTM_TIM_Stop(&g_tim1_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Close TIM channel 1. */
    err = R_GTM_TIM_Close(&g_tim1_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Stop TIM channel 2. */
    err = R_GTM_TIM_Stop(&g_tim2_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Close TIM channel 2. */
    err = R_GTM_TIM_Close(&g_tim2_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Close IOPORT module. */
    err = R_IOPORT_Close(&g_ioport_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Close the GTM. */
    err = R_GTM_Close(&g_timer0_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);
}

//! [R_TSPE_External_Event_Count]

/***********************************************************************************************************************
 * Callback function
 **********************************************************************************************************************/
static void gtm_spe_input_callback (timer_callback_args_t * p_args)
{
    FSP_PARAMETER_NOT_USED(p_args);
    test_isr_flag = true;
}
