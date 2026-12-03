/***********************************************************************************************************************
 * File Name    : enca_u2cx_ep.c
 * Description  : This example demonstrates:
 *                Down-count, underflow, loading of the counter upon underflow and compare match.
 *                Up-count and overflow.
 *                Capture of the counter on the capture trigger input.
 *                Clear of the counter on the encoder clear input.
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "enca_u2cx_ep.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/* Value loaded into the counter upon underflow and compared with the counter. */
#define ENCA_MATCH_VALUE                  ((uint16_t) 0xA5A5U)

/* Down-count to 0000H, one more cycle for the underflow (counter loaded with ENCA_MATCH_VALUE) and one more for
 * the compare match with ENCA_MATCH_VALUE. */
#define ENCA_COUNT_DOWN_START_VALUE       ((uint16_t) 10U)
#define ENCA_COUNT_DOWN_CYCLES            (ENCA_COUNT_DOWN_START_VALUE + 2U)
#define ENCA_COUNT_DOWN_EXPECTED_VALUE    ((uint16_t) (ENCA_MATCH_VALUE - 1U))

/* Up-count from FFFEH to FFFFH, one more cycle for the overflow (counter wraps to 0000H) and one more to confirm
 * that counting continues after the overflow (0001H). */
#define ENCA_COUNT_UP_START_VALUE         ((uint16_t) 0xFFFEU)
#define ENCA_COUNT_UP_CYCLES              (3U)
#define ENCA_COUNT_UP_EXPECTED_VALUE      ((uint16_t) 0x0001U)

/* Upper limit for waiting on ENCA events after the stub signal is complete. */
#define ENCA_EVENT_TIMEOUT_US             (1000U)

/* GPIO stub outputs wired to the ENCA0 inputs. */
#define STUB_OUTPUT_TO_ENCA0E0            (BSP_IO_PORT_P06_PIN_6)
#define STUB_OUTPUT_TO_ENCA0E1            (BSP_IO_PORT_P06_PIN_7)
#define STUB_OUTPUT_TO_ENCA0EC            (BSP_IO_PORT_P06_PIN_3)
#define STUB_OUTPUT_TO_ENCA0TIN1          (BSP_IO_PORT_P17_PIN_1)

/* Duration of one stub signal step. One encoder cycle has four steps (60 ms per cycle). */
#define STUB_STEP_TIME_US                 (15000U)

#define STUB_STEP_COUNT(steps)    ((uint32_t) (sizeof(steps) / sizeof((steps)[0])))

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/
typedef struct st_stub_step
{
    bsp_io_port_pin_t pin;
    bsp_io_level_t    level;
} stub_step_t;

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/
static void      enca_callback_func(enca_callback_args_t * p_args);
static fsp_err_t stub_signal_generate(stub_step_t const * p_steps, uint32_t step_count, uint32_t cycle_count);

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/

/* Counter mode 0 counts on rising edges of ENCA0E0: down-count while ENCA0E1 is high, up-count while it is low. */
static const stub_step_t count_down_cycle[] =
{
    {STUB_OUTPUT_TO_ENCA0E1, BSP_IO_LEVEL_HIGH},
    {STUB_OUTPUT_TO_ENCA0E0, BSP_IO_LEVEL_HIGH},
    {STUB_OUTPUT_TO_ENCA0E1, BSP_IO_LEVEL_LOW },
    {STUB_OUTPUT_TO_ENCA0E0, BSP_IO_LEVEL_LOW },
};

static const stub_step_t count_up_cycle[] =
{
    {STUB_OUTPUT_TO_ENCA0E0, BSP_IO_LEVEL_HIGH},
    {STUB_OUTPUT_TO_ENCA0E1, BSP_IO_LEVEL_HIGH},
    {STUB_OUTPUT_TO_ENCA0E0, BSP_IO_LEVEL_LOW },
    {STUB_OUTPUT_TO_ENCA0E1, BSP_IO_LEVEL_LOW },
};

/* The falling edge of ENCA0EC clears the counter (Clear Mode 0, falling edge). */
static const stub_step_t clear_pulse[] =
{
    {STUB_OUTPUT_TO_ENCA0EC, BSP_IO_LEVEL_HIGH},
    {STUB_OUTPUT_TO_ENCA0EC, BSP_IO_LEVEL_LOW },
};

/* The rising edge of ENCA0TIN1 captures the counter into capture/compare register 1. */
static const stub_step_t capture_1_pulse[] =
{
    {STUB_OUTPUT_TO_ENCA0TIN1, BSP_IO_LEVEL_HIGH},
    {STUB_OUTPUT_TO_ENCA0TIN1, BSP_IO_LEVEL_LOW },
};

static volatile bool     overflow_occurred  = false;
static volatile bool     underflow_occurred = false;
static volatile bool     compare_0_occurred = false;
static volatile bool     capture_1_occurred = false;
static volatile bool     clear_occurred     = false;
static volatile uint16_t enca_capture_1     = 0U;

/***********************************************************************************************************************
 * Public functions
 **********************************************************************************************************************/
void enca_u2cx_ep (void)
{
    fsp_err_t     err        = FSP_SUCCESS;
    enca_status_t status     = {0};
    uint32_t      elapsed_us = 0U;

    enca_extended_cfg_t const * p_extend = (enca_extended_cfg_t const *) g_enca0_cfg.p_extend;

    /* Initialize ENCAn module. */
    err = R_ENCA_Open(&g_enca0_ctrl, &g_enca0_cfg);

    /* Handle any errors. This function should be defined by the user. */
    assert(FSP_SUCCESS == err);

    /* Set callback function triggered whenever an event occurs. */
    err = R_ENCA_CallbackSet(&g_enca0_ctrl, enca_callback_func, NULL, NULL);
    assert(FSP_SUCCESS == err);

    /* Set the value to be loaded into the counter upon underflow and compared with the counter. */
    err = R_ENCA_CompareMatchSet(&g_enca0_ctrl, ENCA_MATCH_VALUE, ENCA_CCR0);
    assert(FSP_SUCCESS == err);

    /* Set the start value of the down-count. The counter can be written only while it is stopped. */
    err = R_ENCA_CounterSet(&g_enca0_ctrl, ENCA_COUNT_DOWN_START_VALUE);
    assert(FSP_SUCCESS == err);

    /* Enable ENCAn operation. */
    err = R_ENCA_Start(&g_enca0_ctrl);
    assert(FSP_SUCCESS == err);

    /* Down-count until underflow: the counter is loaded with ENCA_MATCH_VALUE, then matches it. */
    err = stub_signal_generate(count_down_cycle, STUB_STEP_COUNT(count_down_cycle), ENCA_COUNT_DOWN_CYCLES);
    assert(FSP_SUCCESS == err);

    /* Wait for the events. The wait is bounded in case an ENCA input is not connected. */
    elapsed_us = 0U;
    while (((false == underflow_occurred) || (false == compare_0_occurred)) && (elapsed_us < ENCA_EVENT_TIMEOUT_US))
    {
        R_BSP_SoftwareDelay(1U, BSP_DELAY_UNITS_MICROSECONDS);
        elapsed_us++;
    }

    assert(true == underflow_occurred);
    assert(true == compare_0_occurred);

    err = R_ENCA_StatusGet(&g_enca0_ctrl, &status);
    assert(FSP_SUCCESS == err);

    /* Checkpoint 1: Verify underflow, loading of the counter upon underflow and compare match. */
    assert(ENCA_COUNT_DOWN_EXPECTED_VALUE == status.counter);
    assert(ENCA_DIRECTION_DOWN == status.direction);
    assert(false == status.overflow);
    assert(true == status.underflow);

    /* Clear the underflow flag. */
    err = R_ENCA_Clear(&g_enca0_ctrl, ENCA_UDF_FLAG);
    assert(FSP_SUCCESS == err);

    err = R_ENCA_StatusGet(&g_enca0_ctrl, &status);
    assert(FSP_SUCCESS == err);
    assert(false == status.underflow);

    /* Set the start value of the up-count. The counter can be written only while it is stopped. */
    err = R_ENCA_Stop(&g_enca0_ctrl);
    assert(FSP_SUCCESS == err);

    err = R_ENCA_CounterSet(&g_enca0_ctrl, ENCA_COUNT_UP_START_VALUE);
    assert(FSP_SUCCESS == err);

    err = R_ENCA_Start(&g_enca0_ctrl);
    assert(FSP_SUCCESS == err);

    /* Up-count until overflow. */
    err = stub_signal_generate(count_up_cycle, STUB_STEP_COUNT(count_up_cycle), ENCA_COUNT_UP_CYCLES);
    assert(FSP_SUCCESS == err);

    elapsed_us = 0U;
    while ((false == overflow_occurred) && (elapsed_us < ENCA_EVENT_TIMEOUT_US))
    {
        R_BSP_SoftwareDelay(1U, BSP_DELAY_UNITS_MICROSECONDS);
        elapsed_us++;
    }

    assert(true == overflow_occurred);

    err = R_ENCA_StatusGet(&g_enca0_ctrl, &status);
    assert(FSP_SUCCESS == err);

    /* Checkpoint 2: Verify overflow and clearing of the overflow flag. */
    assert(ENCA_COUNT_UP_EXPECTED_VALUE == status.counter);
    assert(ENCA_DIRECTION_UP == status.direction);
    assert(true == status.overflow);
    assert(false == status.underflow);

    err = R_ENCA_Clear(&g_enca0_ctrl, ENCA_OVF_FLAG);
    assert(FSP_SUCCESS == err);

    err = R_ENCA_StatusGet(&g_enca0_ctrl, &status);
    assert(FSP_SUCCESS == err);
    assert(false == status.overflow);

    /* Reset the counter to the configured Counter Initial Value. Like the counter, it can be reset only while it is
     * stopped. */
    err = R_ENCA_Stop(&g_enca0_ctrl);
    assert(FSP_SUCCESS == err);

    err = R_ENCA_Reset(&g_enca0_ctrl);
    assert(FSP_SUCCESS == err);

    err = R_ENCA_Start(&g_enca0_ctrl);
    assert(FSP_SUCCESS == err);

    /* Capture on the rising edge of capture trigger input 1 only. The configurator sets Capture Trigger Edge
     * Detection of Capture/Compare Function 1 to Both edges; this call changes it at runtime so that the capture
     * pulse below (rising edge, then falling edge) captures the counter once. The edge selection can be changed
     * while the counter is running. */
    err = R_ENCA_InputEdgeCaptureSelect(&g_enca0_ctrl, ENCA_EDGE_DETECTION_RISING, ENCA_CCR1);
    assert(FSP_SUCCESS == err);

    err = stub_signal_generate(capture_1_pulse, STUB_STEP_COUNT(capture_1_pulse), 1U);
    assert(FSP_SUCCESS == err);

    elapsed_us = 0U;
    while ((false == capture_1_occurred) && (elapsed_us < ENCA_EVENT_TIMEOUT_US))
    {
        R_BSP_SoftwareDelay(1U, BSP_DELAY_UNITS_MICROSECONDS);
        elapsed_us++;
    }

    assert(true == capture_1_occurred);

    err = R_ENCA_StatusGet(&g_enca0_ctrl, &status);
    assert(FSP_SUCCESS == err);

    /* Checkpoint 3: Verify the captured value equals the counter (Counter Initial Value, no count input). */
    assert(p_extend->counter_init_value == status.counter);
    assert(enca_capture_1 == status.counter);

    /* Clear the counter on the falling edge of the encoder clear input. */
    err = stub_signal_generate(clear_pulse, STUB_STEP_COUNT(clear_pulse), 1U);
    assert(FSP_SUCCESS == err);

    elapsed_us = 0U;
    while ((false == clear_occurred) && (elapsed_us < ENCA_EVENT_TIMEOUT_US))
    {
        R_BSP_SoftwareDelay(1U, BSP_DELAY_UNITS_MICROSECONDS);
        elapsed_us++;
    }

    assert(true == clear_occurred);

    err = R_ENCA_StatusGet(&g_enca0_ctrl, &status);
    assert(FSP_SUCCESS == err);

    /* Checkpoint 4: Verify the counter is cleared. */
    assert(0U == status.counter);

    /* Stop ENCAn counter. */
    err = R_ENCA_Stop(&g_enca0_ctrl);
    assert(FSP_SUCCESS == err);

    /* De-initialize ENCAn module. */
    err = R_ENCA_Close(&g_enca0_ctrl);
    assert(FSP_SUCCESS == err);
}

/***********************************************************************************************************************
 * Private functions
 **********************************************************************************************************************/
static void enca_callback_func (enca_callback_args_t * p_args)
{
    if (ENCA_EVENT_OVERFLOW == p_args->event)
    {
        overflow_occurred = true;
    }
    else if (ENCA_EVENT_UNDERFLOW == p_args->event)
    {
        underflow_occurred = true;
    }
    else if (ENCA_EVENT_COMPARE_0 == p_args->event)
    {
        compare_0_occurred = true;
    }
    else if (ENCA_EVENT_CAPTURE_1 == p_args->event)
    {
        enca_capture_1     = p_args->capture;
        capture_1_occurred = true;
    }
    else if (ENCA_EVENT_CLEAR == p_args->event)
    {
        clear_occurred = true;
    }
    else
    {
        /* Do nothing. */
    }
}

/* Generate a stub signal by applying the steps of one cycle cycle_count times, one step per STUB_STEP_TIME_US. */
static fsp_err_t stub_signal_generate (stub_step_t const * p_steps, uint32_t step_count, uint32_t cycle_count)
{
    fsp_err_t err = FSP_SUCCESS;

    for (uint32_t cycle = 0U; (cycle < cycle_count) && (FSP_SUCCESS == err); cycle++)
    {
        for (uint32_t step = 0U; (step < step_count) && (FSP_SUCCESS == err); step++)
        {
            err = R_IOPORT_PinWrite(&g_ioport_ctrl, p_steps[step].pin, p_steps[step].level);
            R_BSP_SoftwareDelay(STUB_STEP_TIME_US, BSP_DELAY_UNITS_MICROSECONDS);
        }
    }

    return err;
}
