#include "cgc_ep.h"

/***********************************************************************************************************************
 * File Name    : cgc_ep.c
 * Description  : Contains declarations of data structures and functions used in cgc_ep.c
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "hal_data.h"
#include "cgc_ep.h"

/***********************************************************************************************************************
 * Private variables
 **********************************************************************************************************************/
cgc_system_clock_cfg_t sys_clk_cfg =
{
    .clean_clock_gear = CGC_SYSTEM_CLOCK_BEHAVIOR_GEAR_DOWN,
    .sscg_clock_gear  = CGC_SYSTEM_CLOCK_BEHAVIOR_GEAR_DOWN,
    .sscg1_clock_gear = CGC_SYSTEM_CLOCK_BEHAVIOR_UNCHANGED,
};

cgc_clocks_cfg_t clocks_cfg =
{
    .pll_sscg_state = CGC_CLOCK_CHANGE_STOP,
    .mainosc_state  = CGC_CLOCK_CHANGE_NONE
};

cgc_clock_t clocks[BSP_FEATURE_CGC_NUM_OF_SYSTEM_CLOCK];

/***********************************************************************************************************************
 * Examples for CGC module.
 **********************************************************************************************************************/

//! [CGC-System-Clock-Gear-Set]
void cgc_example_system_clock_gear_set ()
{
    fsp_err_t err = FSP_SUCCESS;

    //! [R_CGC_Open]

    /* Initializes the CGC module */
    err = R_CGC_Open(&g_cgc0_ctrl, &g_cgc0_cfg);
    assert(FSP_SUCCESS == err);

    //! [R_CGC_Open]

    //! [R_CGC_SystemClockGearSet]

    /* Gear down the system clock.*/
    err = R_CGC_SystemClockGearSet(&g_cgc0_ctrl, &sys_clk_cfg);
    assert(FSP_SUCCESS == err);

    //! [R_CGC_SystemClockGearSet]

    //! [R_CGC_Close]

    err = R_CGC_Close(&g_cgc0_ctrl);
    assert(FSP_SUCCESS == err);

    //! [R_CGC_Close]
}

//! [CGC-System-Clock-Gear-Set]

//! [CGC-Clock-Start]
void cgc_example_clock_start ()
{
    fsp_err_t err = FSP_SUCCESS;

    //! [R_CGC_Open]

    /* Initializes the CGC module */
    err = R_CGC_Open(&g_cgc0_ctrl, &g_cgc0_cfg);
    assert(FSP_SUCCESS == err);

    //! [R_CGC_Open]

    //! [R_CGC_ClockStart]

    /* Start the PLL clock */
    err = R_CGC_ClockStart(&g_cgc0_ctrl, CGC_CLOCK_PLL, NULL);
    assert(FSP_SUCCESS == err);

    //! [R_CGC_ClockStart]

    //! [R_CGC_Close]

    err = R_CGC_Close(&g_cgc0_ctrl);
    assert(FSP_SUCCESS == err);

    //! [R_CGC_Close]
}

//! [CGC-Clock-Start]

//! [CGC-Clock-Stop]
void cgc_example_clock_stop ()
{
    fsp_err_t err = FSP_SUCCESS;

    //! [R_CGC_Open]

    /* Initializes the CGC module */
    err = R_CGC_Open(&g_cgc0_ctrl, &g_cgc0_cfg);
    assert(FSP_SUCCESS == err);

    //! [R_CGC_Open]

    //! [R_CGC_ClockStop]

    /* Stop the PLL clock */
    err = R_CGC_ClockStop(&g_cgc0_ctrl, CGC_CLOCK_PLL);
    assert(FSP_SUCCESS == err);

    //! [R_CGC_ClockStop]

    //! [R_CGC_Close]

    err = R_CGC_Close(&g_cgc0_ctrl);
    assert(FSP_SUCCESS == err);

    //! [R_CGC_Close]
}

//! [CGC-Clock-Stop]

//! [CGC-Clocks-Cfg]
void cgc_example_clock_cfg ()
{
    fsp_err_t err = FSP_SUCCESS;

    //! [R_CGC_Open]

    /* Initializes the CGC module */
    err = R_CGC_Open(&g_cgc0_ctrl, &g_cgc0_cfg);
    assert(FSP_SUCCESS == err);

    //! [R_CGC_Open]

    //! [R_CGC_ClocksCfg]

    /* Stop the PLL clock */
    err = R_CGC_ClocksCfg(&g_cgc0_ctrl, &clocks_cfg);
    assert(FSP_SUCCESS == err);

    //! [R_CGC_ClocksCfg]

    //! [R_CGC_Close]

    err = R_CGC_Close(&g_cgc0_ctrl);
    assert(FSP_SUCCESS == err);

    //! [R_CGC_Close]
}

//! [CGC-Clocks-Cfg]

//! [CGC-System-Clocks-Get]
void cgc_example_clock_get ()
{
    fsp_err_t err = FSP_SUCCESS;

    //! [R_CGC_Open]

    /* Initializes the CGC module */
    err = R_CGC_Open(&g_cgc0_ctrl, &g_cgc0_cfg);
    assert(FSP_SUCCESS == err);

    //! [R_CGC_Open]

    //! [R_CGC_SystemClockGet]

    /* Read the current system clock domain. Expect HOCO */
    err = R_CGC_SystemClockGet(&g_cgc0_ctrl, clocks, NULL);
    assert(FSP_SUCCESS == err);

    /* Confirm that the system clock domain is HOCO */
    for (size_t i = 0; i < BSP_FEATURE_CGC_NUM_OF_SYSTEM_CLOCK; i++)
    {
        assert(CGC_CLOCK_HOCO == clocks[i]);
    }

    //! [R_CGC_SystemClockGet]

    //! [R_CGC_Close]

    err = R_CGC_Close(&g_cgc0_ctrl);
    assert(FSP_SUCCESS == err);

    //! [R_CGC_Close]
}

//! [CGC-System-Clocks-Get]

//! [CGC-Clocks-Check]
void cgc_example_clock_check ()
{
    fsp_err_t err = FSP_SUCCESS;

    //! [R_CGC_Open]

    /* Initializes the CGC module */
    err = R_CGC_Open(&g_cgc0_ctrl, &g_cgc0_cfg);
    assert(FSP_SUCCESS == err);

    //! [R_CGC_Open]

    //! [R_CGC_ClockCheck]

    /* Check the current state of the Main OSC which is stabilized and active */
    err = R_CGC_ClockCheck(&g_cgc0_ctrl, CGC_CLOCK_MAIN_OSC);
    assert(FSP_SUCCESS == err);

    //! [R_CGC_ClockCheck]

    //! [R_CGC_Close]

    err = R_CGC_Close(&g_cgc0_ctrl);
    assert(FSP_SUCCESS == err);

    //! [R_CGC_Close]
}

//! [CGC-Clocks-Check]
