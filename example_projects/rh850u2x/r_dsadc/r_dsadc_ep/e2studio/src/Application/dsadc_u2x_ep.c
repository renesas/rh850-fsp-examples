/***********************************************************************************************************************
 * File Name    : dsadc_u2x_ep.c
 * Description  : Contains declarations of data structures and functions used in dsadc_u2x_ep.c
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "hal_data.h"
#include "dsadc_u2x_ep.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define DSADC_EXAMPLE_CONV_TIMEOUT_US    (100U)

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/
void r_dsadc_basic_example(void);

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Public functions
 **********************************************************************************************************************/

void dsadc_example_app (void)
{
    r_dsadc_basic_example();

    R_BSP_SoftwareDelay(5, BSP_DELAY_UNITS_SECONDS);
}

/***********************************************************************************************************************
 * Private functions
 **********************************************************************************************************************/

void r_dsadc_basic_example (void)
{
    fsp_err_t err = FSP_SUCCESS;

    //! [R_DSADC_Open]

    /* Initializes the module. */
    err = R_DSADC_Open(&g_adc0_ctrl, &g_adc0_cfg);
    assert(FSP_SUCCESS == err);

    //! [R_DSADC_Open]

    //! [R_DSADC_ScanCfg]

    err = R_DSADC_ScanCfg(&g_adc0_ctrl, &g_adc0_scan_cfg);
    assert(FSP_SUCCESS == err);

    //! [R_DSADC_ScanCfg]

    //! [R_DSADC_ScanStart]

    /* Start by calling R_DSADC_ScanStart(). */
    err = R_DSADC_ScanStart(&g_adc0_ctrl);
    assert(FSP_SUCCESS == err);

    //! [R_DSADC_ScanStart]

    //! [R_DSADC_ScanStatusGet]

    /* Wait for conversion to complete. */
    adc_status_t status = {.state = ADC_STATE_SCAN_IN_PROGRESS};
    while (!status.state & ADC_STATE_SCAN_IN_PROGRESS)
    {
        err = R_DSADC_ScanStatusGet(&g_adc0_ctrl, &status);
        assert(FSP_SUCCESS == err);
    }

    //! [R_DSADC_ScanStatusGet]

    //! [R_DSADC_Read]

    /* Read converted data. */
    uint16_t adc_result;
    err = R_DSADC_Read(&g_adc0_ctrl, ADC_CHANNEL_0, &adc_result);
    assert(FSP_SUCCESS == err);

    //! [R_DSADC_Read]

    //! [R_DSADC_Close]

    /* Initializes the module. */
    err = R_DSADC_Close(&g_adc0_ctrl);
    assert(FSP_SUCCESS == err);

    //! [R_DSADC_Close]
}
