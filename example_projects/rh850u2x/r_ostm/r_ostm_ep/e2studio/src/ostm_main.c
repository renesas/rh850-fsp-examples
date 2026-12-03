#include "hal_data.h"
#include "ostm_main.h"

/***********************************************************************************************************************
 * Static Function prototypes
 **********************************************************************************************************************/
static void toggle_led(void);

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/
volatile uint8_t               pin_level = BSP_IO_LEVEL_HIGH;
volatile timer_callback_args_t g_timer_callbackset_args;

/***********************************************************************************************************************
 * R_OSTM example
 **********************************************************************************************************************/
void r_ostm_example (void)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Initializes the OSTM instance */
    err = R_OSTM_Open(&g_timer01_ctrl, &g_timer01_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Start the OSTM instance */
    R_OSTM_Start(&g_timer01_ctrl);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Delay to see LED toggle. */
    R_BSP_SoftwareDelay(100, BSP_DELAY_UNITS_SECONDS);

    /* Close OSTM instance */
    R_OSTM_Close(&g_timer01_ctrl);
}

void ostm_callback (timer_callback_args_t * p_args)
{
    toggle_led();                      // Toggle led when isr occcur.

    g_timer_callbackset_args.capture   = p_args->capture;
    g_timer_callbackset_args.event     = p_args->event;
    g_timer_callbackset_args.p_context = p_args->p_context;
}

static void toggle_led (void)
{
    if (pin_level == BSP_IO_LEVEL_HIGH)
    {
        R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_P11_PIN_0, BSP_IO_LEVEL_LOW);
    }
    else
    {
        R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_P11_PIN_0, BSP_IO_LEVEL_HIGH);
    }

    pin_level = ~pin_level;
}
