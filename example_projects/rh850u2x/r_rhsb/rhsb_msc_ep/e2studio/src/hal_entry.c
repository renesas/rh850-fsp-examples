/***********************************************************************************************************************
 * RHSB MSC Example Project
 *
 * Exercises both RHSB protocol variants back to back, each in internal loopback:
 *   - Channel 0 (g_rhsb0, RHSB0) : MSC Plus,     internal loopback, 16 data bits per frame
 *   - Channel 1 (g_rhsb1, RHSB1) : MSC Standard, internal loopback, 8-bit upstream frame
 *
 * Internal loopback routes the downstream transmitter straight back into the upstream receiver inside the module, so
 * no external wiring, no slave device and no pin configuration are required. Everything that is written downstream is
 * expected to come back unchanged on the upstream path.
 **********************************************************************************************************************/

#include "hal_data.h"

/***********************************************************************************************************************
 *                                                RUN MODE
 **********************************************************************************************************************/

FSP_CPP_HEADER
void R_BSP_WarmStart(bsp_warm_start_event_t event);

#if (BSP_FEATURE_CHIP_STANDBY_DEEPSTOP_IS_AVAILABLE && BSP_CYCLICRUN_MODE_ENABLE && BSP_PE0_USED)
void R_BSP_CyclicRunWarmStart(bsp_warm_start_event_t event);

#endif
FSP_CPP_FOOTER

#if (BSP_PE0_USED)

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/* Channel numbers used to tell the two instances apart inside the shared callback. */
 #define RHSB_EP_MSC_PLUS_CHANNEL        (0U)
 #define RHSB_EP_MSC_STANDARD_CHANNEL    (1U)

/* Number of frames exchanged by each loopback round. */
 #define RHSB_EP_FRAME_COUNT             (8U)

/* Payload width of one MSC Standard upstream frame. */
 #define RHSB_EP_STANDARD_DATA_BITS      (8U)

/* Upper bound of the completion polling loops */
 #define RHSB_EP_TIMEOUT                 (0x00FFFFFFU)

/* Every event that is not a normal transmit/receive completion. */
 #define RHSB_EP_ERROR_EVENTS                               \
    ((uint32_t) RHSB_EVENT_UPSTREAM_COMMAND_LOST_ERROR |    \
     (uint32_t) RHSB_EVENT_UPSTREAM_COMMAND_PARITY_ERROR |  \
     (uint32_t) RHSB_EVENT_UPSTREAM_COMMAND_FRAMING_ERROR | \
     (uint32_t) RHSB_EVENT_UPSTREAM_FRAME_LOST_ERROR |      \
     (uint32_t) RHSB_EVENT_UPSTREAM_MANCHESTER_ERROR |      \
     (uint32_t) RHSB_EVENT_UPSTREAM_FRAME_LENGTH_ERROR |    \
     (uint32_t) RHSB_EVENT_UPSTREAM_TIMEOUT |               \
     (uint32_t) RHSB_EVENT_UPSTREAM_PARITY_ERROR |          \
     (uint32_t) RHSB_EVENT_UPSTREAM_FRAMING_ERROR)

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/

/* Event masks of the two instances, accumulated inside the shared callback. */
static volatile uint32_t g_plus_events = 0U;
static volatile uint32_t g_standard_events = 0U;

/* Upstream payloads drained inside the callback, one entry per received frame. */
static volatile uint32_t g_plus_rx_count = 0U;
static volatile uint16_t g_plus_rx[RHSB_EP_FRAME_COUNT];

static volatile uint32_t g_standard_rx_count = 0U;
static volatile uint8_t  g_standard_rx[RHSB_EP_FRAME_COUNT];

/* Transmit payloads. */
static uint16_t g_plus_tx[RHSB_EP_FRAME_COUNT];
static uint8_t  g_standard_tx[RHSB_EP_FRAME_COUNT];
static uint16_t g_standard_tx_frames[RHSB_EP_FRAME_COUNT];

/* Results of each loopback round. */
static volatile fsp_err_t g_plus_result     = FSP_ERR_ASSERTION;
static volatile fsp_err_t g_standard_result = FSP_ERR_ASSERTION;

/* Result of the example round. */
static volatile fsp_err_t g_example_result = FSP_ERR_ASSERTION;

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/

void r_rhsb_callback(rhsb_callback_args_t * p_args);

static uint16_t  msc_standard_build_frame(uint8_t data);
static void      rhsb_ep_buffers_init(void);
static fsp_err_t rhsb_ep_wait(volatile uint32_t const * p_rx_count,
                              volatile uint32_t const * p_events,
                              uint32_t                  expected_rx,
                              uint32_t                  required_events);
static fsp_err_t rhsb_ep_stop_close(rhsb_ctrl_t * const p_ctrl);
static fsp_err_t rhsb_ep_msc_plus_loopback(void);
static fsp_err_t rhsb_ep_msc_standard_loopback(void);

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Builds the 12-bit MSC Standard downstream element that carries one 8-bit upstream frame.
 *
 * Bit layout, LSB first: start bit (0), 8 data bits, even parity over the data bits, 2 stop bits (1).
 *
 * @param[in]  data    8-bit payload to encode.
 *
 * @return     Encoded downstream element, right-aligned in a 16-bit word.
 **********************************************************************************************************************/
static uint16_t msc_standard_build_frame (uint8_t data)
{
    uint16_t parity = 0U;

    /* Calculate even parity over the data bits. */
    for (uint32_t bit = 0U; bit < RHSB_EP_STANDARD_DATA_BITS; bit++)
    {
        parity ^= (uint16_t) ((data >> bit) & 0x01U);
    }

    return (uint16_t) (((uint16_t) data << 1U) | (uint16_t) (parity << 9U) | (uint16_t) (0x3U << 10U));
}

/*******************************************************************************************************************//**
 * Fills the transmit buffers with distinct patterns and clears the receive buffers and counters.
 **********************************************************************************************************************/
static void rhsb_ep_buffers_init (void)
{
    for (uint32_t i = 0U; i < RHSB_EP_FRAME_COUNT; i++)
    {
        g_plus_tx[i] = (uint16_t) (0xA500U + i);

        g_standard_tx[i]        = (uint8_t) (0x50U + i);
        g_standard_tx_frames[i] = msc_standard_build_frame(g_standard_tx[i]);

        /* These buffers are written by the callback, so clear them through volatile accesses. */
        g_plus_rx[i]     = 0U;
        g_standard_rx[i] = 0U;
    }

    g_plus_rx_count     = 0U;
    g_standard_rx_count = 0U;
    g_plus_events       = 0U;
    g_standard_events   = 0U;
}

/*******************************************************************************************************************//**
 * Waits until the receive counter reaches the expected frame count and every required event has been reported.
 *
 * The wait is bounded so a misconfigured loopback path returns an error instead of hanging forever, and it aborts
 * early if the driver reports an upstream error.
 *
 * @param[in]  p_rx_count         Receive counter incremented by the callback.
 * @param[in]  p_events           Accumulated event mask of the same instance.
 * @param[in]  expected_rx        Receive count the wait must reach.
 * @param[in]  required_events    Event bits that must all be set before the wait completes.
 *
 * @retval     FSP_SUCCESS       Every expected frame arrived and every required event fired.
 * @retval     FSP_ERR_ABORTED   The driver reported an upstream error event.
 * @retval     FSP_ERR_TIMEOUT   The polling loop expired first.
 **********************************************************************************************************************/
static fsp_err_t rhsb_ep_wait (volatile uint32_t const * p_rx_count,
                               volatile uint32_t const * p_events,
                               uint32_t                  expected_rx,
                               uint32_t                  required_events)
{
    volatile uint32_t timeout = RHSB_EP_TIMEOUT;

    while (((*p_rx_count < expected_rx) || (required_events != (*p_events & required_events))) &&
           (0U == (*p_events & RHSB_EP_ERROR_EVENTS)) && (0U != timeout))
    {
        /* Waiting for the frames to loop back into the upstream receiver. */
        timeout--;
    }

    if (0U != (*p_events & RHSB_EP_ERROR_EVENTS))
    {
        return FSP_ERR_ABORTED;
    }

    if ((*p_rx_count < expected_rx) || (required_events != (*p_events & required_events)))
    {
        return FSP_ERR_TIMEOUT;
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Stops and closes an instance, returning the first failure of the two.
 *
 * Close is attempted even when Stop fails, so a failed round still releases the instance for the next one.
 *
 * @param[in]  p_ctrl    Instance to release.
 *
 * @return     FSP_SUCCESS, or the first error reported by Stop or Close.
 **********************************************************************************************************************/
static fsp_err_t rhsb_ep_stop_close (rhsb_ctrl_t * const p_ctrl)
{
    fsp_err_t stop_err  = R_RHSB_Stop(p_ctrl);
    fsp_err_t close_err = R_RHSB_Close(p_ctrl);

    if (FSP_SUCCESS != stop_err)
    {
        return stop_err;
    }
    else
    {
        return close_err;
    }
}

/*******************************************************************************************************************//**
 * MSC Plus internal loopback on channel 0.
 *
 * Writes RHSB_EP_FRAME_COUNT 16-bit payloads downstream and checks each one is read back unchanged from the upstream
 * receiver.
 *
 * @retval     FSP_SUCCESS            Every payload looped back unchanged.
 * @retval     FSP_ERR_INVALID_DATA   A looped-back payload did not match, or the transmit-complete event was missing.
 * @return     Any error reported by the driver, or by rhsb_ep_wait_rx().
 **********************************************************************************************************************/
static fsp_err_t rhsb_ep_msc_plus_loopback (void)
{
    fsp_err_t err;

    err = R_RHSB_Open(&g_rhsb0_ctrl, &g_rhsb0_cfg);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    err = R_RHSB_Start(&g_rhsb0_ctrl);

    if (FSP_SUCCESS == err)
    {
        /* Write the downstream payloads. */
        err = R_RHSB_DownstreamWrite(&g_rhsb0_ctrl, g_plus_tx, RHSB_EP_FRAME_COUNT);
    }

    if (FSP_SUCCESS == err)
    {
        /* Wait for the downstream data to be transmitted. */
        err = rhsb_ep_wait(&g_plus_rx_count,
                           &g_plus_events,
                           RHSB_EP_FRAME_COUNT,
                           (uint32_t) RHSB_EVENT_DOWNSTREAM_DATA_TX_COMPLETE);
    }

    if (FSP_SUCCESS == err)
    {
        /* Every looped-back payload must match; read the callback-owned buffer as volatile. */
        for (uint32_t i = 0U; i < RHSB_EP_FRAME_COUNT; i++)
        {
            if (g_plus_tx[i] != g_plus_rx[i])
            {
                err = FSP_ERR_INVALID_DATA;
                break;
            }
        }
    }

    /* Release the instance. */
    fsp_err_t const release_err = rhsb_ep_stop_close(&g_rhsb0_ctrl);

    if (FSP_SUCCESS != err)
    {
        return err;
    }
    else
    {
        return release_err;
    }
}

/*******************************************************************************************************************//**
 * MSC Standard internal loopback on channel 1.
 *
 * Writes RHSB_EP_FRAME_COUNT pre-framed 12-bit downstream elements and checks the upstream receiver decodes the
 * original 8-bit payloads.
 *
 * Frames are written one per call rather than as a single batch. MSC Standard arms the frame-done interrupt for a
 * batch only when the frames do not overlap on the wire (r_rhsb.c, data_tx_no_overlap), which never holds in
 * triggered mode - so a batched write completes the data but never reports RHSB_EVENT_DOWNSTREAM_DATA_TX_COMPLETE.
 * A single-frame write arms the frame-done interrupt directly, so the event is reported per frame. This is the same
 * pattern the driver's own MSC Standard loopback tests use.
 *
 * @retval     FSP_SUCCESS            Every payload looped back unchanged.
 * @retval     FSP_ERR_INVALID_DATA   A decoded payload did not match.
 * @return     Any error reported by the driver, or by rhsb_ep_wait().
 **********************************************************************************************************************/
static fsp_err_t rhsb_ep_msc_standard_loopback (void)
{
    fsp_err_t err;

    err = R_RHSB_Open(&g_rhsb1_ctrl, &g_rhsb1_cfg);
    if (FSP_SUCCESS != err)
    {
        return err;
    }

    /* Start the RHSB instance. */
    err = R_RHSB_Start(&g_rhsb1_ctrl);

    for (uint32_t i = 0U; (FSP_SUCCESS == err) && (i < RHSB_EP_FRAME_COUNT); i++)
    {
        /* Clear the event mask. */
        g_standard_events &= ~((uint32_t) RHSB_EVENT_DOWNSTREAM_DATA_TX_COMPLETE);

        /* Write the downstream payload. */
        err = R_RHSB_DownstreamWrite(&g_rhsb1_ctrl, &g_standard_tx_frames[i], 1U);

        if (FSP_SUCCESS == err)
        {
            err = rhsb_ep_wait(&g_standard_rx_count,
                               &g_standard_events,
                               i + 1U,
                               (uint32_t) RHSB_EVENT_DOWNSTREAM_DATA_TX_COMPLETE);
        }
    }

    if (FSP_SUCCESS == err)
    {
        /* Every decoded payload must match; read the callback-owned buffer as volatile. */
        for (uint32_t i = 0U; i < RHSB_EP_FRAME_COUNT; i++)
        {
            if (g_standard_tx[i] != g_standard_rx[i])
            {
                err = FSP_ERR_INVALID_DATA;
                break;
            }
        }
    }

    fsp_err_t const release_err = rhsb_ep_stop_close(&g_rhsb1_ctrl);

    if (FSP_SUCCESS != err)
    {
        return err;
    }
    else
    {
        return release_err;
    }
}

/*******************************************************************************************************************//**
 * RHSB event callback shared by both instances.
 *
 * The instance that raised the event is identified by the channel number carried in the callback arguments: channel 0
 * is the MSC Plus instance and channel 1 is the MSC Standard instance. Upstream data is drained here because the
 * receiver holds only one frame at a time.
 *
 * @param[in]  p_args    Callback arguments provided by the driver.
 **********************************************************************************************************************/
void r_rhsb_callback (rhsb_callback_args_t * p_args)
{
    if (RHSB_EP_MSC_PLUS_CHANNEL == p_args->channel)
    {
        /* MSC Plus instance. */
        g_plus_events |= (uint32_t) p_args->event;

        if (RHSB_EVENT_UPSTREAM_DATA_RX_COMPLETE == p_args->event)
        {
            uint16_t frame = 0U;

            if ((FSP_SUCCESS == R_RHSB_UpstreamRead(&g_rhsb0_ctrl, &frame)) &&
                (g_plus_rx_count < RHSB_EP_FRAME_COUNT))
            {
                g_plus_rx[g_plus_rx_count] = frame;
                g_plus_rx_count++;
            }
        }
    }
    else
    {
        /* MSC Standard instance. */
        g_standard_events |= (uint32_t) p_args->event;

        if (RHSB_EVENT_UPSTREAM_DATA_RX_COMPLETE == p_args->event)
        {
            /* Read the upstream data. */
            uint8_t frame[2] = {0U, 0U};

            if ((FSP_SUCCESS == R_RHSB_UpstreamRead(&g_rhsb1_ctrl, frame)) &&
                (g_standard_rx_count < RHSB_EP_FRAME_COUNT))
            {
                g_standard_rx[g_standard_rx_count] = frame[0];
                g_standard_rx_count++;
            }
        }
    }
}

/*******************************************************************************************************************//**
 * main() is generated by the FSP Configuration editor and is used to generate threads if an RTOS is used.  This function
 * is called by main() when no RTOS is used.
 **********************************************************************************************************************/
void hal_entry (void)
{
    rhsb_ep_buffers_init();

    /* MSC Plus internal loopback on channel 0. */
    g_plus_result = rhsb_ep_msc_plus_loopback();

    /* MSC Standard internal loopback on channel 1. */
    g_standard_result = rhsb_ep_msc_standard_loopback();

    /* Report the first failure, or success when both rounds passed. */
    if (FSP_SUCCESS != g_plus_result)
    {
        g_example_result = g_plus_result;
    }
    else
    {
        g_example_result = g_standard_result;
    }

    while (1)
    {
        /* Example finished. Inspect g_example_result, g_plus_result, g_standard_result, the event masks and the
         * receive buffers from the debugger. */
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
