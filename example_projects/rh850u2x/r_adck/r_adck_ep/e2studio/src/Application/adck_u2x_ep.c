/***********************************************************************************************************************
 * File Name    : adck_u2x_ep.c
 * Description  : Contains declarations of data structures and functions used in adck_u2x_ep.c
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "hal_data.h"
#include "adck_u2x_ep.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define ADCK_EXAMPLE_CONV_TIMEOUT_US    (100U)

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/
void deinit_adc_module(void);
void r_adck_basic_example(void);
void r_adck_scan_end_interrupt_example(void);
void r_adck_example_callback(adc_callback_args_t * p_args);

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/
volatile uint32_t g_adck_tsn_example_scan_end_flag = 0U;
volatile uint32_t g_adck_example_scan_end_flag     = 0U;
extern const adck_sg_generic_cfg_t g_adc0_sg0_cfg;

/***********************************************************************************************************************
 * Public functions
 **********************************************************************************************************************/

void adck_example_app (void)
{
    r_adck_scan_end_interrupt_example();

    R_BSP_SoftwareDelay(5, BSP_DELAY_UNITS_SECONDS);
}

/***********************************************************************************************************************
 * Private functions
 **********************************************************************************************************************/

void r_adck_basic_example (void)
{
    fsp_err_t err = FSP_SUCCESS;

    //! [R_ADCK_Open]

    /* Initializes the module. */
    err = R_ADCK_Open(&g_adc0_ctrl, &g_adc0_cfg);
    assert(FSP_SUCCESS == err);

    //! [R_ADCK_Open]

    //! [R_ADCK_ScanCfg]

    err = R_ADCK_ScanCfg(&g_adc0_ctrl, &g_adc0_sg_cfg);
    assert(FSP_SUCCESS == err);

    //! [R_ADCK_ScanCfg]

    //! [R_ADCK_ScanGroupStart]

    /* Start scan group 0 by calling R_ADCK_ScanGroupStart(). Only one scan group can be start at a time */
    err = R_ADCK_ScanGroupStart(&g_adc0_ctrl, ADC_GROUP_MASK_0);
    assert(FSP_SUCCESS == err);

    //! [R_ADCK_ScanGroupStart]

    //! [R_ADCK_ScanGroupStatusGet]

    /* Wait for conversion to complete. */
    adck_sg_status_t sg_status = ADCK_SG_STATUS_ACTIVE;
    while ((ADCK_SG_STATUS_IDLE != sg_status))
    {
        err = R_ADCK_ScanGroupStatusGet(&g_adc0_ctrl, ADC_GROUP_MASK_0, &sg_status);
        assert(FSP_SUCCESS == err);
    }

    //! [R_ADCK_ScanGroupStatusGet]

    //! [R_ADCK_Read]

    /* Read converted data. */
    uint16_t adc_result;
    err = R_ADCK_Read(&g_adc0_ctrl, ADC_CHANNEL_0, &adc_result);
    assert(FSP_SUCCESS == err);

    //! [R_ADCK_Read]

    //! [R_ADCK_Close]

    /* Initializes the module. */
    err = R_ADCK_Close(&g_adc0_ctrl);
    assert(FSP_SUCCESS == err);

    //! [R_ADCK_Close]
}

void r_adck_scan_end_interrupt_example (void)
{
    fsp_err_t             err = FSP_SUCCESS;
    adck_extended_cfg_t   g_adc0_test_cfg_extend = g_adc0_cfg_extend;
    adc_cfg_t             g_adc0_test_cfg        = g_adc0_cfg;
    adck_sg_generic_cfg_t g_adc0_test_sg0_cfg    = g_adc0_sg0_cfg;
    adck_sg_cfg_t         g_adc0_test_sg_cfg     = g_adc0_sg_cfg;

    /* Enable scan group 0 scan end interrupt */
    g_adc0_test_cfg_extend.int_cfg.scan_group_0_end_irq = VECTOR_NUMBER_INTADCKAI0;
    g_adc0_test_cfg_extend.int_cfg.scan_group_0_end_ipl = 12U;
    g_adc0_test_sg0_cfg.sg_ctrl.sgcr_b.end_int          = ADCK_SG_END_INT_ENABLE;
    g_adc0_test_sg_cfg.tsn0_measure_cfg                 = ADCK_TSN0_MEASURE_CFG_ENABLE;
    g_adc0_test_cfg.p_extend = &g_adc0_test_cfg_extend;
    g_adc0_test_sg_cfg.p_sg_cfg[ADCK_SCAN_GROUP_SG0] = &g_adc0_test_sg0_cfg;

    //! [R_ADCK_Open]

    /* Initializes the module. */
    err = R_ADCK_Open(&g_adc0_ctrl, &g_adc0_test_cfg);
    assert(FSP_SUCCESS == err);

    //! [R_ADCK_Open]

    //! [R_ADCK_CallbackSet]

    err = R_ADCK_CallbackSet(&g_adc0_ctrl, r_adck_example_callback, NULL, NULL);
    assert(FSP_SUCCESS == err);

    //! [R_ADCK_CallbackSet]

    //! [R_ADCK_ScanCfg]

    err = R_ADCK_ScanCfg(&g_adc0_ctrl, &g_adc0_test_sg_cfg);
    assert(FSP_SUCCESS == err);

    //! [R_ADCK_ScanCfg]

    //! [R_ADCK_ScanGroupStart]

    /* Start scan group 0 by calling R_ADCK_ScanGroupStart(). Only one scan group can be start at a time */
    err = R_ADCK_ScanGroupStart(&g_adc0_ctrl, ADC_GROUP_MASK_0);
    assert(FSP_SUCCESS == err);

    //! [R_ADCK_ScanGroupStart]

    /* Wait for conversion to complete. */
    R_BSP_SoftwareDelay(ADCK_EXAMPLE_CONV_TIMEOUT_US, BSP_DELAY_UNITS_MICROSECONDS);

    assert(1U == g_adck_example_scan_end_flag);

    //! [R_ADCK_Read]

    /* Read converted data. */
    uint16_t adc_result;
    err = R_ADCK_Read(&g_adc0_ctrl, ADC_CHANNEL_0, &adc_result);
    assert(FSP_SUCCESS == err);

    //! [R_ADCK_Read]

    //! [R_ADCK_Close]

    /* Initializes the module. */
    err = R_ADCK_Close(&g_adc0_ctrl);
    assert(FSP_SUCCESS == err);

    //! [R_ADCK_Close]
}

void deinit_adc_module (void)
{
    fsp_err_t err = FSP_SUCCESS;

    /* close the ADC driver */
    err = R_ADCK_Close(&g_adc0_ctrl);
    assert(FSP_SUCCESS == err);
}

void r_adck_example_callback (adc_callback_args_t * p_args)
{
    switch (p_args->event)
    {
        case ADC_EVENT_SCAN_COMPLETE_GROUP_0:
        {
            g_adck_example_scan_end_flag = 1U;
            break;
        }

        default:
        {
            break;
        }
    }
}
