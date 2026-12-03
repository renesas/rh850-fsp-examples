#include "hal_data.h"
#include "math.h"
#include "common.h"

/***********************************************************************************************************************
 *                                                RUN MODE
 **********************************************************************************************************************/

FSP_CPP_HEADER
void R_BSP_WarmStart(bsp_warm_start_event_t event);

#if (BSP_FEATURE_CHIP_STANDBY_DEEPSTOP_IS_AVAILABLE && BSP_CYCLICRUN_MODE_ENABLE && BSP_PE0_USED)
void R_BSP_CyclicRunWarmStart(bsp_warm_start_event_t event);

#endif
FSP_CPP_FOOTER
void                        ssi_basic_example(void);
static ssi_example_status_t ssi_example_verify_received_data(void);

/* Transmit and receive buffers. */
static int16_t  g_src[SSI_EXAMPLE_SAMPLES_TO_TRANSFER];
static int16_t  g_dest[SSI_EXAMPLE_SAMPLES_TO_TRANSFER];
static uint32_t g_timeout = 0;

/* Event counters incremented by the callbacks. */
static volatile uint32_t g_i2s_slave_test_idle_cntr         = 0;
static volatile uint32_t g_i2s_master_test_idle_cntr        = 0;
static volatile uint32_t g_i2s_slave_test_rx_complete_cntr  = 0;
static volatile uint32_t g_i2s_master_test_tx_complete_cntr = 0;

/* Result of the example, read it in the debugger (Expressions view) once the core reaches the final loop in hal_entry().
 * The variables are volatile so the compiler keeps them even though the application itself never reads some of them. */
static volatile ssi_example_status_t g_ssi_example_status          = SSI_EXAMPLE_STATUS_RUNNING;
static volatile uint32_t             g_ssi_mismatch_count          = 0; /* Number of samples that differ. */
static volatile uint32_t             g_ssi_first_mismatch_index    = 0; /* Index of the first differing sample. */
static volatile int16_t              g_ssi_first_mismatch_expected = 0; /* g_src[] value at the first mismatch. */
static volatile int16_t              g_ssi_first_mismatch_received = 0; /* g_dest[] value at the first mismatch. */

void i2s_master_callback (i2s_callback_args_t * p_args)
{
    switch (p_args->event)
    {
        /* Master has entered IDLE state (no active transfers). */
        case I2S_EVENT_IDLE:
        {
            g_i2s_master_test_idle_cntr++;
            break;
        }

        /* A TX buffer was fully transmitted and became empty (TX completion). */
        case I2S_EVENT_TX_EMPTY:
        {
            g_i2s_master_test_tx_complete_cntr++;
            break;
        }

        default:
        {
            /* Ignore other events. */
            break;
        }
    }
}

void i2s_slave_callback (i2s_callback_args_t * p_args)
{
    switch (p_args->event)
    {
        /* Slave has entered IDLE state (no active transfers). */
        case I2S_EVENT_IDLE:
        {
            g_i2s_slave_test_idle_cntr++;
            break;
        }

        /* A RX buffer was filled completely (RX completion). */
        case I2S_EVENT_RX_FULL:
        {
            g_i2s_slave_test_rx_complete_cntr++;
            break;
        }

        default:
        {
            /* Ignore other events. */
            break;
        }
    }
}

/*******************************************************************************************************************//**
 * Compares the data received by the slave (g_dest) with the data sent by the master (g_src).
 *
 * The master transmits the first SSI_EXAMPLE_VERIFY_SAMPLES samples of g_src. Because the receive buffer is pre-filled
 * with SSI_EXAMPLE_RX_FILL_VALUE (a value the sine generator never produces), samples that were never received are
 * reported as mismatches as well.
 *
 * On mismatch, the number of differing samples and the first differing sample are stored in the g_ssi_* variables so
 * they can be inspected in the debugger.
 *
 * @retval SSI_EXAMPLE_STATUS_PASS              All samples match.
 * @retval SSI_EXAMPLE_STATUS_ERR_DATA_MISMATCH At least one sample differs.
 **********************************************************************************************************************/
static ssi_example_status_t ssi_example_verify_received_data (void)
{
    g_ssi_mismatch_count = 0U;

    for (uint32_t i = 0U; i < SSI_EXAMPLE_VERIFY_SAMPLES; i++)
    {
        if (g_dest[i] != g_src[i])
        {
            /* Remember only the first difference: later ones are usually a consequence of it (e.g. a shifted frame). */
            if (0U == g_ssi_mismatch_count)
            {
                g_ssi_first_mismatch_index    = i;
                g_ssi_first_mismatch_expected = g_src[i];
                g_ssi_first_mismatch_received = g_dest[i];
            }

            g_ssi_mismatch_count++;
        }
    }

    return (0U == g_ssi_mismatch_count) ? SSI_EXAMPLE_STATUS_PASS : SSI_EXAMPLE_STATUS_ERR_DATA_MISMATCH;
}

/*******************************************************************************************************************//**
 * Runs the SSI master/slave transfer (one-way: master transmits, slave receives) and verifies it.
 *
 * Checks performed, in order:
 *   1. Master and slave both reach I2S_EVENT_IDLE before the timeout.
 *   2. The slave reported I2S_EVENT_RX_FULL at least once (the requested number of bytes was received).
 *   3. The received samples are identical to the transmitted samples.
 *
 * The result is stored in g_ssi_example_status. If an FSP API call fails, the assert fails and the core stops in
 * abort(), in which case g_ssi_example_status is still SSI_EXAMPLE_STATUS_RUNNING.
 **********************************************************************************************************************/
void ssi_basic_example (void)
{
    fsp_err_t err = FSP_SUCCESS;
    g_ssi_example_status = SSI_EXAMPLE_STATUS_RUNNING;

    /* Create a stereo sine wave. Using formula sample = sin(2 * pi * tone_frequency * sampleIndex / sampling_frequency) */
    uint32_t freq = SSI_EXAMPLE_TONE_FREQUENCY_HZ;
    for (uint32_t sampleIndex = 0; sampleIndex < SSI_EXAMPLE_SAMPLES_TO_TRANSFER / 2; sampleIndex += 1)
    {
        float input = (((float) (freq * sampleIndex)) * (M_TWOPI)) / SSI_EXAMPLE_AUDIO_SAMPLING_FREQUENCY_HZ;
        g_src[2 * sampleIndex]     = (int16_t) ((INT16_MAX * sinf(input)));
        g_src[2 * sampleIndex + 1] = (int16_t) ((INT16_MAX * sinf(input)));
    }

    /* Open and start TAUD for clock */
    err = R_TAUD_Open(&g_timer0_ctrl, &g_timer0_cfg);
    assert(FSP_SUCCESS == err);
    err = R_TAUD_Start(&g_timer0_ctrl);
    assert(FSP_SUCCESS == err);

    /* Open and start I2S communication. */
    err = R_SSI_Open(&g_i2s_master_ctrl, &g_i2s_master_cfg);
    assert(FSP_SUCCESS == err);

    err = R_SSI_Open(&g_i2s_slave_ctrl, &g_i2s_slave_cfg);
    assert(FSP_SUCCESS == err);

    /* Clear the interrupt counters. */
    g_i2s_slave_test_idle_cntr         = 0;
    g_i2s_master_test_idle_cntr        = 0;
    g_i2s_slave_test_rx_complete_cntr  = 0;
    g_i2s_master_test_tx_complete_cntr = 0;

    /* Pre-fill the receive buffer with a value that is never transmitted, so that samples the slave did not receive
     * cannot be mistaken for valid data (e.g. a 0 from the zero-initialised buffer matches the first sine sample). */
    for (uint32_t sampleIndex = 0; sampleIndex < SSI_EXAMPLE_SAMPLES_TO_TRANSFER; sampleIndex += 1)
    {
        g_dest[sampleIndex] = SSI_EXAMPLE_RX_FILL_VALUE;
    }

    /* Receiving data in slave mode. */
    err = R_SSI_Read(&g_i2s_slave_ctrl, (uint8_t *) &g_dest[0], I2S_TEST_BYTES_TO_TRANSMIT);
    assert(FSP_SUCCESS == err);

    /* Transmitting data in master mode. */
    fsp_err_t err2 = R_SSI_Write(&g_i2s_master_ctrl, (uint8_t *) &g_src[0], I2S_TEST_BYTES_TO_TRANSMIT);
    assert(FSP_SUCCESS == err2);
    R_BSP_SoftwareDelay(I2S_TEST_COM_START_WAIT_USEC, BSP_DELAY_UNITS_MICROSECONDS);

    /* Wait for master idle. */
    I2S_TEST_WAIT_WITH_TIMEOUT(0U == g_i2s_master_test_idle_cntr);

    /* Verify the master interrupt counter was incremented in the callback. */
    if (0U == g_i2s_master_test_idle_cntr)
    {
        g_ssi_example_status = SSI_EXAMPLE_STATUS_ERR_MASTER_TIMEOUT;
    }

    /* Wait for slave idle. */
    I2S_TEST_WAIT_WITH_TIMEOUT(0U == g_i2s_slave_test_idle_cntr);

    /* Verify the slave interrupt counter was incremented in the callback. */
    if ((SSI_EXAMPLE_STATUS_RUNNING == g_ssi_example_status) && (0U == g_i2s_slave_test_idle_cntr))
    {
        g_ssi_example_status = SSI_EXAMPLE_STATUS_ERR_SLAVE_TIMEOUT;
    }

    /* Verify the slave received the requested number of bytes (I2S_EVENT_RX_FULL). */
    if ((SSI_EXAMPLE_STATUS_RUNNING == g_ssi_example_status) && (0U == g_i2s_slave_test_rx_complete_cntr))
    {
        g_ssi_example_status = SSI_EXAMPLE_STATUS_ERR_NO_RX_EVENT;
    }

    /* Verify the received data is identical to the transmitted data. */
    if (SSI_EXAMPLE_STATUS_RUNNING == g_ssi_example_status)
    {
        g_ssi_example_status = ssi_example_verify_received_data();
    }

    /* Close I2S communication. This is done even when a check failed so that the peripheral is left in a clean state. */
    err = R_SSI_Close(&g_i2s_master_ctrl);
    assert(FSP_SUCCESS == err);
    err = R_SSI_Close(&g_i2s_slave_ctrl);
    assert(FSP_SUCCESS == err);

    /* Stop and close TAUD last: it supplies the audio clock to both SSI channels. */
    err = R_TAUD_Stop(&g_timer0_ctrl);
    assert(FSP_SUCCESS == err);
    err = R_TAUD_Close(&g_timer0_ctrl);
    assert(FSP_SUCCESS == err);
}

void abort (void) {
    while (1)
    {
        ;
    }
}

/*******************************************************************************************************************//**
 * main() is generated by the FSP Configuration editor and is used to generate threads if an RTOS is used.  This function
 * is called by main() when no RTOS is used.
 **********************************************************************************************************************/
#if (BSP_PE0_USED)
void hal_entry (void)
{
    ssi_basic_example();

    /* Example finished: halt the debugger here and read g_ssi_example_status (see the readme). */
    while (1)
    {
        ;
    }
}

#endif

#if (BSP_PE1_USED)
void hal_entry_pe1 ()
{
    /* TODO: add your own code here */
}

#endif

#if (BSP_PE2_USED)
void hal_entry_pe2 ()
{
    /* TODO: add your own code here */
}

#endif

#if (BSP_PE3_USED)
void hal_entry_pe3 ()
{
    /* TODO: add your own code here */
}

#endif

#if (BSP_PE4_USED)
void hal_entry_pe4 ()
{
    /* TODO: add your own code here */
}

#endif

#if (BSP_PE5_USED)
void hal_entry_pe5 ()
{
    /* TODO: add your own code here */
}

#endif

#if (BSP_PE6_USED)
void hal_entry_pe6 ()
{
    /* TODO: add your own code here */
}

#endif

/*******************************************************************************************************************//**
 * This function is called at various points during the startup process.  This implementation uses the event that is
 * called right before main() to set up the pins.
 *
 * @param[in]  event    Where at in the start up process the code is currently at
 **********************************************************************************************************************/
void R_BSP_WarmStart (bsp_warm_start_event_t event)
{
    uint8_t coreID;
#if (BSP_CFG_SMP_MODE_ENABLED)
    uint8_t primary_core_id;
#endif

    /* Get the current coreID */
    coreID = R_BSP_GetCoreID();

    if (BSP_WARM_START_RESET == event)
    {
        /* Pre clock initialization */
    }

    if (BSP_WARM_START_POST_C == event)
    {
        /* C runtime environment and system clocks are setup. */

        /* This step is performed only on CPU0; other cores should skip it.
         * Note: Guard Protection is configurable only on CPU0
         * due to default access permissions assigned exclusively to CPU0.
         */
        if (!coreID)
        {
            /* Enable Guard write access for all configured modules */
            R_BSP_GuardEnableAccessAll();

            /* Enable clock supply for all configured modules */
            R_BSP_ModuleStandbyEnableAll();
        }

#if (BSP_CFG_SMP_MODE_ENABLED)

        /* Get the primary core on the SMP project */
        primary_core_id = (uint8_t) (SCH1R(BSP_PE_USED) - 1);

        /* The PORT initialization is only on CPU0 or on the primary core in an SMP project */
        if ((BSP_CPU0 == coreID) || (coreID == primary_core_id))
#endif
        {
            /* Configure pins. */
            R_IOPORT_Open(&g_ioport_ctrl, &g_bsp_pin_cfg);
        }
    }
}

/***********************************************************************************************************************
 *                                                CYCLIC RUN MODE
 **********************************************************************************************************************/

#if (BSP_FEATURE_CHIP_STANDBY_DEEPSTOP_IS_AVAILABLE && BSP_CYCLICRUN_MODE_ENABLE && BSP_PE0_USED)
BSP_PRAGMA_PLACE_IN_SECTION(BSP_PRAGMA_SECTION_TEXT, BSP_PRAGMA_SECTION_CRUN_CODE_TEXT)

/*******************************************************************************************************************//**
 * This function is called by CyclicRun_main() when enter Cyclic Run Mode
 **********************************************************************************************************************/
void CyclicRun_hal_entry (void)
{
    /* TODO: add your own code here */
}

/*******************************************************************************************************************//**
 * This function is called at various points during the Cyclic startup process.
 *
 * @param[in]  event    Where at in the start up process the code is currently at
 **********************************************************************************************************************/
void R_BSP_CyclicRunWarmStart (bsp_warm_start_event_t event)
{
    if (BSP_WARM_START_RESET == event)
    {
        /* Pre clock initialization */
    }

    if (BSP_WARM_START_POST_C == event)
    {
        /* C runtime environment and system clocks are setup. */

        /* Enable clock supply for all configured modules */
        R_BSP_CyclicRunModuleStandbyEnableAll();
    }
}

BSP_PRAGMA_PLACE_IN_SECTION(BSP_PRAGMA_SECTION_TEXT, BSP_PRAGMA_SECTION_DEFAULT)
#endif
