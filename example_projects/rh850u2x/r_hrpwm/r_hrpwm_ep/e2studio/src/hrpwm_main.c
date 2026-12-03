#include "hal_data.h"
#include "hrpwm_main.h"

/***********************************************************************************************************************
 * Public function prototypes
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/
static void tsg3_cmp_e_set_all(timer_ctrl_t * const p_ctrl);
static void tsg3_cmp1e_and_enable_reload(timer_ctrl_t * const p_ctrl);

/***********************************************************************************************************************
 * hrpwm_example_app
 **********************************************************************************************************************/
void hrpwm_example_app (void)
{
    hrpwm_tsg3_sppwm_example();
}

/***********************************************************************************************************************
 * hrpwm_tsg3_sppwm_example
 **********************************************************************************************************************/
void hrpwm_tsg3_sppwm_example (void)
{
    timer_status_t g_status =
    {
        .counter = 0,
    };

    /* Initializes PIC instance */
    R_PIC_Open(&g_pic_ctrl, &g_pic_cfg);

    /* Open the TSG3 instance */
    assert(FSP_SUCCESS == R_TSG3_Open(&g_tsg3_sp_pwm_example_ctrl, &g_tsg3_sp_pwm_example_cfg));

    /* Start the TSG3 instance */
    assert(FSP_SUCCESS == R_TSG3_Start(&g_tsg3_sp_pwm_example_ctrl));

    /* Change the values of
     *  the TSG3nCMP0E and TSG3nCMP2E to
     *  TSG3nCMP12E registers.e */
    tsg3_cmp_e_set_all(&g_tsg3_sp_pwm_example_ctrl);

    /* Change the value of the TSG3nCMP1E register. */
    tsg3_cmp1e_and_enable_reload(&g_tsg3_sp_pwm_example_ctrl);

    /* Wait to view output waveform when not using HRPWM yet. User can add breakpoint here */
    R_BSP_SoftwareDelay(10, BSP_DELAY_UNITS_MILLISECONDS);

    /* Open the HRPWM instance */
    R_HRPWM_Open(&g_hrpwm_sptsg3_channel0_ctrl, &g_hrpwm_sptsg3_channel0_cfg);

    /* Start the HRPWM instance */
    R_HRPWM_Start(&g_hrpwm_sptsg3_channel0_ctrl);

    /* Wait to view output waveform when using HRPWM yet but not set delay value setting. User can add breakpoint here */
    R_BSP_SoftwareDelay(10, BSP_DELAY_UNITS_MILLISECONDS);

    assert(FSP_SUCCESS == R_HRPWM_StatusGet(&g_hrpwm_sptsg3_channel0_ctrl, &g_status));

    /* HRPnDLYRSF.RISERSFm = 0?
     *  HRPnDLYRSF.FALLRSFm = 0? */
    while (g_status.counter != 0x00000000)
    {
        ;
    }

    /* Change the values of
     *  the HRPnDLYRm.DLY and
     *  HRPnDLYFm.DLY registers. */
    R_HRPWM_PwmDelayValueSetting(&g_hrpwm_sptsg3_channel0_ctrl);

    /* Delay for updating */
    R_BSP_SoftwareDelay(10, BSP_DELAY_UNITS_MILLISECONDS);

    /* Change the values of
     *  the TSG3nCMP0E and TSG3nCMP2E to
     *  TSG3nCMP12E registers.e */
    tsg3_cmp_e_set_all(&g_tsg3_sp_pwm_example_ctrl);

    /* Change the value of the TSG3nCMP1E register. */
    tsg3_cmp1e_and_enable_reload(&g_tsg3_sp_pwm_example_ctrl);

    /* Delay to see waveform */
    R_BSP_SoftwareDelay(10, BSP_DELAY_UNITS_MILLISECONDS);

    /* Stop the TSG3 instance */
    assert(FSP_SUCCESS == R_TSG3_Stop(&g_tsg3_sp_pwm_example_ctrl));

    /* Close the TSG3 instance */
    assert(FSP_SUCCESS == R_TSG3_Close(&g_tsg3_sp_pwm_example_ctrl));

    /* Close HRPWM instance */
    R_HRPWM_Close(&g_hrpwm_sptsg3_channel0_ctrl);

    /* Close PIC instance */
    R_PIC_Close(&g_pic_ctrl);
}

/***********************************************************************************************************************
 * Private functions
 **********************************************************************************************************************/
static void tsg3_cmp_e_set_all (timer_ctrl_t * const p_ctrl)
{
    /* Get pointer to instance control structure */
    tsg3_instance_ctrl_t * p_instance_ctrl = (tsg3_instance_ctrl_t *) p_ctrl;

    /* Handle period update based on rewrite mode */
    p_instance_ctrl->p_reg->TSG3CMP0E_b.CMP0E = 8;

    p_instance_ctrl->p_reg->TSG3CMP2E_b.CMP2E = 1;
}

static void tsg3_cmp1e_and_enable_reload (timer_ctrl_t * const p_ctrl)
{
    /* Get pointer to instance control structure */
    tsg3_instance_ctrl_t * p_instance_ctrl = (tsg3_instance_ctrl_t *) p_ctrl;

    /* Change the value of the TSG3nCMP1E register */
    p_instance_ctrl->p_reg->TSG3CMP1E_b.CMP1E = 6;
}
