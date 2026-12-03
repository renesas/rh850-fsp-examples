/***********************************************************************************************************************
 * SCI3 SPI Example Project
 *
 * Board-level loopback between two SCI3 units in Simple SPI mode:
 *   - Unit 0 (SCI30, g_spi0) : master, drives SCK
 *   - Unit 1 (SCI31, g_spi1) : slave
 *
 * External wiring required (device R7F702300BEBBC-C):
 *   P06_3 SCI30TXD --> P06_5 SCI31RXD   (MOSI)
 *   P06_6 SCI31TXD --> P06_2 SCI30RXD   (MISO)
 *   P06_4 SCI30SCK --> P06_7 SCI31SCK   (SCK)
 *
 * Transactions: master write / slave read, slave write / master read, then full duplex in 8-bit and 16-bit.
 *
 * There is no chip-select; the slave only shifts on SCK from the master, so the slave transfer is always started
 * before the master transfer.
 *
 * Every step reports through fsp_err_t, so a failure leaves the cause readable from the debugger.
 **********************************************************************************************************************/

#include "hal_data.h"
#include <string.h>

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

/* Channel numbers, used to tell master and slave apart in the shared callback. */
 #define SCI3_SPI_EP_MASTER_CHANNEL    (0U)
 #define SCI3_SPI_EP_SLAVE_CHANNEL     (1U)

/* Frames per transaction. */
 #define SCI3_SPI_EP_FRAME_COUNT       (16U)

/* Bound of the completion polling loop, in loop iterations. */
 #define SCI3_SPI_EP_TIMEOUT           (0x00FFFFFFU)

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/

/* Set by the callback on SPI_EVENT_TRANSFER_COMPLETE. */
static volatile uint32_t g_master_transfer_complete = 0U;
static volatile uint32_t g_slave_transfer_complete = 0U;

/* Set by the callback on any other event; holds the event code. */
static volatile spi_event_t g_master_error_event = (spi_event_t) 0;
static volatile spi_event_t g_slave_error_event  = (spi_event_t) 0;

/* Result of each transaction. Every one must read FSP_SUCCESS. */
static volatile fsp_err_t g_master_write_result  = FSP_ERR_ASSERTION;
static volatile fsp_err_t g_slave_write_result   = FSP_ERR_ASSERTION;
static volatile fsp_err_t g_full_duplex8_result  = FSP_ERR_ASSERTION;
static volatile fsp_err_t g_full_duplex16_result = FSP_ERR_ASSERTION;

/* First failure seen by hal_entry(), or FSP_SUCCESS when everything passed. */
static volatile fsp_err_t g_example_result = FSP_ERR_ASSERTION;

/* 8-bit working buffers. */
static uint8_t g_master_tx8[SCI3_SPI_EP_FRAME_COUNT];
static uint8_t g_master_rx8[SCI3_SPI_EP_FRAME_COUNT];
static uint8_t g_slave_tx8[SCI3_SPI_EP_FRAME_COUNT];
static uint8_t g_slave_rx8[SCI3_SPI_EP_FRAME_COUNT];

/* 16-bit working buffers. */
static uint16_t g_master_tx16[SCI3_SPI_EP_FRAME_COUNT];
static uint16_t g_master_rx16[SCI3_SPI_EP_FRAME_COUNT];
static uint16_t g_slave_tx16[SCI3_SPI_EP_FRAME_COUNT];
static uint16_t g_slave_rx16[SCI3_SPI_EP_FRAME_COUNT];

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/

void sci3_spi_callback(spi_callback_args_t * p_args);

static void      sci3_spi_ep_buffers_init(void);
static void      sci3_spi_ep_events_reset(void);
static fsp_err_t sci3_spi_ep_wait_both(void);

static fsp_err_t sci3_spi_ep_master_write_slave_read(void);
static fsp_err_t sci3_spi_ep_slave_write_master_read(void);
static fsp_err_t sci3_spi_ep_full_duplex_8bit(void);
static fsp_err_t sci3_spi_ep_full_duplex_16bit(void);

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Fills the transmit buffers and clears the receive buffers.
 *
 * Master and slave patterns differ so full duplex can be checked in both directions.
 **********************************************************************************************************************/
static void sci3_spi_ep_buffers_init (void)
{
    for (uint32_t i = 0U; i < SCI3_SPI_EP_FRAME_COUNT; i++)
    {
        g_master_tx8[i]  = (uint8_t) (0xA0U + i);
        g_slave_tx8[i]   = (uint8_t) (0x50U + i);
        g_master_tx16[i] = (uint16_t) (0xA500U + i);
        g_slave_tx16[i]  = (uint16_t) (0x5A00U + i);
    }

    memset(g_master_rx8, 0, sizeof(g_master_rx8));
    memset(g_slave_rx8, 0, sizeof(g_slave_rx8));
    memset(g_master_rx16, 0, sizeof(g_master_rx16));
    memset(g_slave_rx16, 0, sizeof(g_slave_rx16));
}

/*******************************************************************************************************************//**
 * Clears the completion and error flags of both instances.
 **********************************************************************************************************************/
static void sci3_spi_ep_events_reset (void)
{
    g_master_transfer_complete = 0U;
    g_slave_transfer_complete  = 0U;
    g_master_error_event       = (spi_event_t) 0;
    g_slave_error_event        = (spi_event_t) 0;
}

/*******************************************************************************************************************//**
 * Waits for both instances to report transfer complete.
 *
 * Bounded, so a miswired board reports an error instead of hanging.
 *
 * @retval     FSP_SUCCESS       Both transfers completed.
 * @retval     FSP_ERR_ABORTED   The driver reported a non-completion event.
 * @retval     FSP_ERR_TIMEOUT   The polling loop expired first.
 **********************************************************************************************************************/
static fsp_err_t sci3_spi_ep_wait_both (void)
{
    volatile uint32_t timeout = SCI3_SPI_EP_TIMEOUT;

    while (((0U == g_master_transfer_complete) || (0U == g_slave_transfer_complete)) &&
           ((spi_event_t) 0 == g_master_error_event) && ((spi_event_t) 0 == g_slave_error_event) &&
           (0U != timeout))
    {
        timeout--;
    }

    /* If the loop exited because of timeout, the error flags are still clear. */
    if (((spi_event_t) 0 != g_master_error_event) || ((spi_event_t) 0 != g_slave_error_event))
    {
        return FSP_ERR_ABORTED;
    }

    if ((0U == g_master_transfer_complete) || (0U == g_slave_transfer_complete))
    {
        return FSP_ERR_TIMEOUT;
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Master transmits, slave receives. 8-bit frames.
 *
 * @retval     FSP_SUCCESS            The slave received what the master sent.
 * @retval     FSP_ERR_INVALID_DATA   The received data did not match.
 * @return     Any error reported by the driver, or by sci3_spi_ep_wait_both().
 **********************************************************************************************************************/
static fsp_err_t sci3_spi_ep_master_write_slave_read (void)
{
    fsp_err_t err;

    sci3_spi_ep_events_reset();
    memset(g_slave_rx8, 0, sizeof(g_slave_rx8));

    /* Read from slave */
    err = R_SCI3_SPI_Read(&g_spi1_ctrl, g_slave_rx8, SCI3_SPI_EP_FRAME_COUNT, SPI_BIT_WIDTH_8_BITS);

    if (FSP_SUCCESS == err)
    {
        /* Write to master */
        err = R_SCI3_SPI_Write(&g_spi0_ctrl, g_master_tx8, SCI3_SPI_EP_FRAME_COUNT, SPI_BIT_WIDTH_8_BITS);
    }

    if (FSP_SUCCESS == err)
    {
        err = sci3_spi_ep_wait_both();
    }

    if (FSP_SUCCESS == err)
    {
        if (0 != memcmp(g_master_tx8, g_slave_rx8, sizeof(g_master_tx8)))
        {
            err = FSP_ERR_INVALID_DATA;
        }
    }

    return err;
}

/*******************************************************************************************************************//**
 * Slave transmits, master receives. 8-bit frames.
 *
 * The master read still drives SCK and shifts dummy data on MOSI; the payload travels on MISO.
 *
 * @retval     FSP_SUCCESS            The master received what the slave sent.
 * @retval     FSP_ERR_INVALID_DATA   The received data did not match.
 * @return     Any error reported by the driver, or by sci3_spi_ep_wait_both().
 **********************************************************************************************************************/
static fsp_err_t sci3_spi_ep_slave_write_master_read (void)
{
    fsp_err_t err;

    sci3_spi_ep_events_reset();
    memset(g_master_rx8, 0, sizeof(g_master_rx8));

    /* Write to slave */
    err = R_SCI3_SPI_Write(&g_spi1_ctrl, g_slave_tx8, SCI3_SPI_EP_FRAME_COUNT, SPI_BIT_WIDTH_8_BITS);

    if (FSP_SUCCESS == err)
    {
        /* Read from master */
        err = R_SCI3_SPI_Read(&g_spi0_ctrl, g_master_rx8, SCI3_SPI_EP_FRAME_COUNT, SPI_BIT_WIDTH_8_BITS);
    }

    if (FSP_SUCCESS == err)
    {
        err = sci3_spi_ep_wait_both();
    }

    if (FSP_SUCCESS == err)
    {
        if (0 != memcmp(g_slave_tx8, g_master_rx8, sizeof(g_slave_tx8)))
        {
            err = FSP_ERR_INVALID_DATA;
        }
    }

    return err;
}

/*******************************************************************************************************************//**
 * Simultaneous exchange in both directions. 8-bit frames.
 *
 * @retval     FSP_SUCCESS            Both directions matched.
 * @retval     FSP_ERR_INVALID_DATA   One of the directions did not match.
 * @return     Any error reported by the driver, or by sci3_spi_ep_wait_both().
 **********************************************************************************************************************/
static fsp_err_t sci3_spi_ep_full_duplex_8bit (void)
{
    fsp_err_t err;

    sci3_spi_ep_events_reset();
    memset(g_master_rx8, 0, sizeof(g_master_rx8));
    memset(g_slave_rx8, 0, sizeof(g_slave_rx8));

    /* Write to slave, read from slave */
    err = R_SCI3_SPI_WriteRead(&g_spi1_ctrl, g_slave_tx8, g_slave_rx8, SCI3_SPI_EP_FRAME_COUNT, SPI_BIT_WIDTH_8_BITS);

    if (FSP_SUCCESS == err)
    {
        /* Write to master, read from master */
        err = R_SCI3_SPI_WriteRead(&g_spi0_ctrl,
                                   g_master_tx8,
                                   g_master_rx8,
                                   SCI3_SPI_EP_FRAME_COUNT,
                                   SPI_BIT_WIDTH_8_BITS);
    }

    if (FSP_SUCCESS == err)
    {
        err = sci3_spi_ep_wait_both();
    }

    if (FSP_SUCCESS == err)
    {
        if ((0 != memcmp(g_master_tx8, g_slave_rx8, sizeof(g_master_tx8))) ||
            (0 != memcmp(g_slave_tx8, g_master_rx8, sizeof(g_slave_tx8))))
        {
            err = FSP_ERR_INVALID_DATA;
        }
    }

    return err;
}

/*******************************************************************************************************************//**
 * Simultaneous exchange in both directions. 16-bit frames.
 *
 * @retval     FSP_SUCCESS            Both directions matched.
 * @retval     FSP_ERR_INVALID_DATA   One of the directions did not match.
 * @return     Any error reported by the driver, or by sci3_spi_ep_wait_both().
 **********************************************************************************************************************/
static fsp_err_t sci3_spi_ep_full_duplex_16bit (void)
{
    fsp_err_t err;

    sci3_spi_ep_events_reset();
    memset(g_master_rx16, 0, sizeof(g_master_rx16));
    memset(g_slave_rx16, 0, sizeof(g_slave_rx16));

    /* Write to slave, read from slave */
    err =
        R_SCI3_SPI_WriteRead(&g_spi1_ctrl, g_slave_tx16, g_slave_rx16, SCI3_SPI_EP_FRAME_COUNT, SPI_BIT_WIDTH_16_BITS);

    if (FSP_SUCCESS == err)
    {
        /* Write to master, read from master */
        err = R_SCI3_SPI_WriteRead(&g_spi0_ctrl,
                                   g_master_tx16,
                                   g_master_rx16,
                                   SCI3_SPI_EP_FRAME_COUNT,
                                   SPI_BIT_WIDTH_16_BITS);
    }

    if (FSP_SUCCESS == err)
    {
        err = sci3_spi_ep_wait_both();
    }

    if (FSP_SUCCESS == err)
    {
        if ((0 != memcmp(g_master_tx16, g_slave_rx16, sizeof(g_master_tx16))) ||
            (0 != memcmp(g_slave_tx16, g_master_rx16, sizeof(g_slave_tx16))))
        {
            err = FSP_ERR_INVALID_DATA;
        }
    }

    return err;
}

/*******************************************************************************************************************//**
 * SPI event callback shared by both instances.
 *
 * Channel 0 is the master (SCI30), channel 1 is the slave (SCI31).
 *
 * @param[in]  p_args    Callback arguments provided by the driver.
 **********************************************************************************************************************/
void sci3_spi_callback (spi_callback_args_t * p_args)
{
    if (SCI3_SPI_EP_MASTER_CHANNEL == p_args->channel)
    {
        if (SPI_EVENT_TRANSFER_COMPLETE == p_args->event)
        {
            g_master_transfer_complete = 1U;
        }
        else
        {
            g_master_error_event = p_args->event;
        }
    }
    else
    {
        if (SPI_EVENT_TRANSFER_COMPLETE == p_args->event)
        {
            g_slave_transfer_complete = 1U;
        }
        else
        {
            g_slave_error_event = p_args->event;
        }
    }
}

/*******************************************************************************************************************//**
 * main() is generated by the FSP Configuration editor and is used to generate threads if an RTOS is used.  This function
 * is called by main() when no RTOS is used.
 **********************************************************************************************************************/
void hal_entry (void)
{
    fsp_err_t err;

    sci3_spi_ep_buffers_init();

    /* Slave first, so it is ready as soon as the master can drive SCK. */
    err = R_SCI3_SPI_Open(&g_spi1_ctrl, &g_spi1_cfg);

    if (FSP_SUCCESS == err)
    {
        err = R_SCI3_SPI_Open(&g_spi0_ctrl, &g_spi0_cfg);

        if (FSP_SUCCESS != err)
        {
            (void) R_SCI3_SPI_Close(&g_spi1_ctrl);
        }
    }

    if (FSP_SUCCESS == err)
    {
        /* Every transaction runs even if one fails, so a single broken direction does not hide the rest. */
        g_master_write_result  = sci3_spi_ep_master_write_slave_read();
        g_slave_write_result   = sci3_spi_ep_slave_write_master_read();
        g_full_duplex8_result  = sci3_spi_ep_full_duplex_8bit();
        g_full_duplex16_result = sci3_spi_ep_full_duplex_16bit();

        fsp_err_t const master_close_err = R_SCI3_SPI_Close(&g_spi0_ctrl);
        fsp_err_t const slave_close_err  = R_SCI3_SPI_Close(&g_spi1_ctrl);

        /* Report the first failure in transaction order, then any close failure. */
        if (FSP_SUCCESS != g_master_write_result)
        {
            err = g_master_write_result;
        }
        else if (FSP_SUCCESS != g_slave_write_result)
        {
            err = g_slave_write_result;
        }
        else if (FSP_SUCCESS != g_full_duplex8_result)
        {
            err = g_full_duplex8_result;
        }
        else if (FSP_SUCCESS != g_full_duplex16_result)
        {
            err = g_full_duplex16_result;
        }
        else if (FSP_SUCCESS != master_close_err)
        {
            err = master_close_err;
        }
        else
        {
            err = slave_close_err;
        }
    }

    g_example_result = err;

    while (1)
    {
        /* Example finished. Inspect g_example_result, the per-transaction results and the receive buffers. */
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
