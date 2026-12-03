#include <Application/cadc_u2x_ep.h>

/***********************************************************************************************************************
 * File Name    : cadc_u2x_ep.c
 * Description  : Contains declarations of data structures and functions used in cadc_u2x_ep.c
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "hal_data.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define CADC_EXAMPLE_CONV_TIMEOUT_US    (100U)

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/
void r_cadc_basic_example(void);

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Public functions
 **********************************************************************************************************************/

void cadc_example_app (void)
{
    r_cadc_basic_example();

    R_BSP_SoftwareDelay(5, BSP_DELAY_UNITS_SECONDS);
}

/***********************************************************************************************************************
 * Private functions
 **********************************************************************************************************************/

void r_cadc_basic_example (void)
{
    fsp_err_t err = FSP_SUCCESS;

    //! [R_CADC_Open]

    /* Initializes the module. */
    err = R_CADC_Open(&g_adc0_ctrl, &g_adc0_cfg);
    assert(FSP_SUCCESS == err);

    //! [R_CADC_Open]

    //! [R_CADC_ScanCfg]

    err = R_CADC_ScanCfg(&g_adc0_ctrl, &g_adc0_scan_cfg);
    assert(FSP_SUCCESS == err);

    //! [R_CADC_ScanCfg]

    //! [R_CADC_ScanStart]

    /* Start by calling R_CADC_ScanStart(). */
    err = R_CADC_ScanStart(&g_adc0_ctrl);
    assert(FSP_SUCCESS == err);

    //! [R_CADC_ScanStart]

    //! [R_CADC_ScanStatusGet]

    /* Wait for conversion to complete. */
    adc_status_t status = {.state = ADC_STATE_SCAN_IN_PROGRESS};
    while (!status.state & ADC_STATE_SCAN_IN_PROGRESS)
    {
        err = R_CADC_ScanStatusGet(&g_adc0_ctrl, &status);
        assert(FSP_SUCCESS == err);
    }

    //! [R_CADC_ScanStatusGet]

    //! [R_CADC_Read]

    /* Read converted data. */
    uint16_t adc_result;
    err = R_CADC_Read(&g_adc0_ctrl, ADC_CHANNEL_0, &adc_result);
    assert(FSP_SUCCESS == err);

    //! [R_CADC_Read]

    //! [R_CADC_ScanStop]

    /* Stop convertion. */
    err = R_CADC_ScanStop(&g_adc0_ctrl);
    assert(FSP_SUCCESS == err);

    //! [R_CADC_ScanStop]

    //! [R_CADC_Close]

    /* Initializes the module. */
    err = R_CADC_Close(&g_adc0_ctrl);
    assert(FSP_SUCCESS == err);

    //! [R_CADC_Close]
}
