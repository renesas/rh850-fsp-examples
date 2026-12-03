/***********************************************************************************************************************
 * File Name    : adcj_u2x_ep.c
 * Description  : Contains declarations of data structures and functions used in adcj_u2x_ep.c
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "hal_data.h"
#include "adcj_u2x_ep.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define ADCJ_EXAMPLE_CONV_TIMEOUT_US    (100U)

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/
void deinit_adc_module(void);
void r_adcj_basic_example(void);
void r_adcj_scan_end_interrupt_example(void);
void r_adcj_example_callback(adc_callback_args_t * p_args);

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/
volatile uint32_t g_adcj_tsn_example_scan_end_flag = 0U;
volatile uint32_t g_adcj_example_scan_end_flag     = 0U;
extern const adcj_sg_generic_cfg_t g_adc0_sg0_cfg;

/***********************************************************************************************************************
 * Public functions
 **********************************************************************************************************************/

void adcj_example_app (void)
{
    r_adcj_scan_end_interrupt_example();

    R_BSP_SoftwareDelay(5, BSP_DELAY_UNITS_SECONDS);
}

/***********************************************************************************************************************
 * Private functions
 **********************************************************************************************************************/

void r_adcj_basic_example (void)
{
    fsp_err_t err = FSP_SUCCESS;

    //! [R_ADCJ_Open]

    /* Initializes the module. */
    err = R_ADCJ_Open(&g_adc0_ctrl, &g_adc0_cfg);
    assert(FSP_SUCCESS == err);

    //! [R_ADCJ_Open]

    //! [R_ADCJ_ScanCfg]

    err = R_ADCJ_ScanCfg(&g_adc0_ctrl, &g_adc0_sg_cfg);
    assert(FSP_SUCCESS == err);

    //! [R_ADCJ_ScanCfg]

    //! [R_ADCJ_ScanGroupStart]

    /* Start scan group 0 by calling R_ADCJ_ScanGroupStart(). Only one scan group can be start at a time */
    err = R_ADCJ_ScanGroupStart(&g_adc0_ctrl, ADC_GROUP_MASK_0);
    assert(FSP_SUCCESS == err);

    //! [R_ADCJ_ScanGroupStart]

    //! [R_ADCJ_ScanGroupStatusGet]

    /* Wait for conversion to complete. */
    adcj_sg_status_t sg_status = ADCJ_SG_STATUS_ACTIVE;
    while ((ADCJ_SG_STATUS_IDLE != sg_status))
    {
        err = R_ADCJ_ScanGroupStatusGet(&g_adc0_ctrl, ADC_GROUP_MASK_0, &sg_status);
        assert(FSP_SUCCESS == err);
    }

    //! [R_ADCJ_ScanGroupStatusGet]

    //! [R_ADCJ_Read]

    /* Read converted data. */
    uint16_t adc_result;
    err = R_ADCJ_Read(&g_adc0_ctrl, ADC_CHANNEL_0, &adc_result);
    assert(FSP_SUCCESS == err);

    //! [R_ADCJ_Read]

    //! [R_ADCJ_Close]

    /* Initializes the module. */
    err = R_ADCJ_Close(&g_adc0_ctrl);
    assert(FSP_SUCCESS == err);

    //! [R_ADCJ_Close]
}

void r_adcj_scan_end_interrupt_example (void)
{
    fsp_err_t             err = FSP_SUCCESS;
    adcj_extended_cfg_t   g_adc0_test_cfg_extend = g_adc0_cfg_extend;
    adc_cfg_t             g_adc0_test_cfg        = g_adc0_cfg;
    adcj_sg_generic_cfg_t g_adc0_test_sg0_cfg    = g_adc0_sg0_cfg;
    adcj_sg_cfg_t         g_adc0_test_sg_cfg     = g_adc0_sg_cfg;

    /* Enable scan group 0 scan end interrupt */
    g_adc0_test_cfg_extend.int_cfg.scan_group_0_end_irq = VECTOR_NUMBER_INTADCJ0I0;
    g_adc0_test_cfg_extend.int_cfg.scan_group_0_end_ipl = 12U;
    g_adc0_test_sg0_cfg.sg_ctrl.sgcr_b.end_int          = ADCJ_SG_END_INT_ENABLE;
    g_adc0_test_cfg.p_extend = &g_adc0_test_cfg_extend;
    g_adc0_test_sg_cfg.p_sg_cfg[ADCJ_SCAN_GROUP_SG0] = &g_adc0_test_sg0_cfg;

    //! [R_ADCJ_Open]

    /* Initializes the module. */
    err = R_ADCJ_Open(&g_adc0_ctrl, &g_adc0_test_cfg);
    assert(FSP_SUCCESS == err);

    //! [R_ADCJ_Open]

    //! [R_ADCJ_CallbackSet]

    err = R_ADCJ_CallbackSet(&g_adc0_ctrl, r_adcj_example_callback, NULL, NULL);
    assert(FSP_SUCCESS == err);

    //! [R_ADCJ_CallbackSet]

    //! [R_ADCJ_ScanCfg]

    err = R_ADCJ_ScanCfg(&g_adc0_ctrl, &g_adc0_test_sg_cfg);
    assert(FSP_SUCCESS == err);

    //! [R_ADCJ_ScanCfg]

    //! [R_ADCJ_ScanGroupStart]

    /* Start scan group 0 by calling R_ADCJ_ScanGroupStart(). Only one scan group can be start at a time */
    err = R_ADCJ_ScanGroupStart(&g_adc0_ctrl, ADC_GROUP_MASK_0);
    assert(FSP_SUCCESS == err);

    //! [R_ADCJ_ScanGroupStart]

    /* Wait for conversion to complete. */
    R_BSP_SoftwareDelay(ADCJ_EXAMPLE_CONV_TIMEOUT_US, BSP_DELAY_UNITS_MICROSECONDS);

    assert(1U == g_adcj_example_scan_end_flag);

    //! [R_ADCJ_Read]

    /* Read converted data. */
    uint16_t adc_result;
    err = R_ADCJ_Read(&g_adc0_ctrl, ADC_CHANNEL_0, &adc_result);
    assert(FSP_SUCCESS == err);

    //! [R_ADCJ_Read]

    //! [R_ADCJ_Close]

    /* Initializes the module. */
    err = R_ADCJ_Close(&g_adc0_ctrl);
    assert(FSP_SUCCESS == err);

    //! [R_ADCJ_Close]
}

void deinit_adc_module (void)
{
    fsp_err_t err = FSP_SUCCESS;

    /* close the ADC driver */
    err = R_ADCJ_Close(&g_adc0_ctrl);
    assert(FSP_SUCCESS == err);
}

void r_adcj_example_callback (adc_callback_args_t * p_args)
{
    switch (p_args->event)
    {
        case ADC_EVENT_SCAN_COMPLETE_GROUP_0:
        {
            g_adcj_example_scan_end_flag = 1U;
            break;
        }

        default:
        {
            break;
        }
    }
}
