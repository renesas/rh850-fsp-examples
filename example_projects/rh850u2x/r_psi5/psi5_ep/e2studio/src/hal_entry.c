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

//! [R_PSI5_Basic]
uint8_t psi51_rx_flag = 0;

void        r_psi5_example(void);
void        psi5_taud0_channel0_isr(void);
static void user_psi5_callback(psi5_callback_args_t * p_args);

void (* p_taud_callback)(void);

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define BIT0                   0, 1
#define BIT1                   1, 0

#define TAUD_CHANNEL0          0
#define TAUD_UNIT10            10
#define TAUD_ISR_NUMB          24
#define TAUD_PERIOD            4
#define TAUD_ISR_PRIORITY_1    1

/**
 * \brief   Open TAUD module
 * \param[in] unit       TAUD unit
 * \param[in] channel    TAUD channel
 * \param[in] us_period  Duration of the period (in microseconds)
 * \return               None
 */
#define R_TAUD_OPEN(unit, channel, us_period)                                                                    \
    {                                                                                                            \
        R_TAUD ## unit->TAUDnTPS_b.TAUDnPRS0         = 0;                                                        \
        R_TAUD ## unit->TAUDnCMOR[channel].TAUDnCMOR = 0;                                                        \
        R_TAUD ## unit->TAUDnCDR[channel].TAUDnCDR   = (((us_period * BSP_CFG_CLOCK_CLK_HSB_HZ) / 1000000) - 1); \
        R_TAUD ## unit->TAUDnCMUR[channel].TAUDnCMUR = 0;                                                        \
        R_TAUD ## unit->TAUDnTOE &= (uint16_t) (~(1 << channel));                                                \
        R_TAUD ## unit->TAUDnTRC &= (uint16_t) (~(1 << channel));                                                \
        R_TAUD ## unit->TAUDnRDE &= (uint16_t) (~(1 << channel));                                                \
    }

/**
 * \brief   Close TAUD module
 * \param[in] unit       TAUD unit
 * \param[in] channel    TAUD channel
 * \return               None
 */
#define R_TAUD_CLOSE(unit, channel)                               \
    {                                                             \
        R_TAUD ## unit->TAUDnTPS_b.TAUDnPRS0         = 0;         \
        R_TAUD ## unit->TAUDnCMOR[channel].TAUDnCMOR = 0;         \
        R_TAUD ## unit->TAUDnCDR[channel].TAUDnCDR   = 0;         \
        R_TAUD ## unit->TAUDnCMUR[channel].TAUDnCMUR = 0;         \
        R_TAUD ## unit->TAUDnTOE &= (uint16_t) (~(1 << channel)); \
        R_TAUD ## unit->TAUDnTRC &= (uint16_t) (~(1 << channel)); \
        R_TAUD ## unit->TAUDnRDE &= (uint16_t) (~(1 << channel)); \
    }

#define P_R_TAUD_OPEN(unit, channel, us_period)    R_TAUD_OPEN(unit, channel, us_period)
#define P_R_TAUD_CLOSE(unit, channel)              R_TAUD_CLOSE(unit, channel)
#define P_R_TAUD_SET_ISR(isr_id, priority)         R_TAUD_SET_ISR(isr_id, priority)
#define P_R_TAUD_START(unit, channel)              R_TAUD_START(unit, channel)
#define P_R_TAUD_STOP(unit, channel)               R_TAUD_STOP(unit, channel)

/**
 * \brief   Set interrupt ID and priority
 * \param[in] isr_id      Interrupt number
 * \param[in] priority    Priority of interrupt
 * \return                None
 */
#define R_TAUD_SET_ISR(isr_id, priority) \
    R_BSP_IrqCfgEnable((IRQn_Type) isr_id, priority, NULL)

/**
 * \brief   Trigger start TAUD
 * \param[in] unit        TAUD unit
 * \param[in] channel     TAUD channel
 * \return                None
 */
#define R_TAUD_START(unit, channel) \
    R_TAUD ## unit->TAUDnTS = (1 << (channel))

/**
 * \brief   Trigger stop TAUD
 * \param[in] unit       TAUD unit
 * \param[in] channel    TAUD channel
 * \return               None
 */
#define R_TAUD_STOP(unit, channel) \
    R_TAUD ## unit->TAUDnTT = (1 << (channel))

/**
 * \brief   Set callback function
 * \param[in] p_callback   User callback function
 * \return                 None
 */
#define R_TAUD_SET_CALLBACK(p_callback) \
    p_taud_callback = (p_callback)

/***********************************************************************************************************************
 * Private global variables and functions
 **********************************************************************************************************************/

/* Simulation data from sensor */
uint8_t psi5_input_data_frame[] =
{
    BIT0, BIT0, BIT1, BIT1, BIT1, BIT0, BIT0, BIT1, BIT1, BIT1, BIT1, BIT0, BIT1, 0xFF // 0x1e7
};

const uint8_t   * psi5_emu_pulse_array_frame = NULL;
volatile uint32_t psi5_count_index_frame     = 0;
psi5_data_frame_t psi5_read_buffer;
psi5_status_t     psi5_status;

void taud_isr_stub (void)
{
    /* Jump to callback function */
    p_taud_callback();
}

static void user_psi5_callback (psi5_callback_args_t * p_args)
{
    if (p_args->event == PSI5_EVENT_RX_DATA_EXIST)
    {
        /* Set Rx flag */
        psi51_rx_flag = 1;
    }
}

void psi5_taud0_channel0_isr (void)
{
    uint8_t bit = psi5_emu_pulse_array_frame[psi5_count_index_frame];

    if (0xFF == bit)
    {
        /* Stop TAUD0 channel 0 */
        P_R_TAUD_STOP(TAUD_CHANNEL0, TAUD_UNIT10);

        psi5_count_index_frame = 0;
    }
    else if (1U == bit)
    {
        R_BSP_PinWrite(BSP_IO_PORT_P22_PIN_0, BSP_IO_LEVEL_HIGH);
    }
    else
    {
        R_BSP_PinWrite(BSP_IO_PORT_P22_PIN_0, BSP_IO_LEVEL_LOW);
    }

    psi5_count_index_frame++;
}

/*******************************************************************************************************************//**
 * main() is generated by the FSP Configuration editor and is used to generate threads if an RTOS is used.  This function
 * is called by main() when no RTOS is used.
 **********************************************************************************************************************/
#if (BSP_PE0_USED)
void hal_entry (void)
{
    /* TODO: add your own code here */
    /* Assign input TAUD frame */
    psi5_emu_pulse_array_frame = psi5_input_data_frame;

    //! [R_TAUD_Open]

    /* Open TAUD module */
    P_R_TAUD_OPEN(TAUD_CHANNEL0, TAUD_UNIT10, TAUD_PERIOD);

    /* Set callback for TAUD */
    R_TAUD_SET_CALLBACK(psi5_taud0_channel0_isr);

    /* Set TAUD0 interrupt */
    P_R_TAUD_SET_ISR(TAUD_ISR_NUMB, TAUD_ISR_PRIORITY_1);

    //! [R_TAUD_Open]

    //! [R_PSI5_Open]

    /* PSI5 is opened only once (here). */
    g_psi5_on_psi5.open(&g_psi51_ctrl, &g_psi51_cfg);

    /* Set callback fucntion for PSI5 */
    g_psi5_on_psi5.callbackSet(&g_psi51_ctrl, user_psi5_callback, NULL, NULL);

    //! [R_PSI5_Open]

    //! [R_PSI5_Start]

    g_psi5_on_psi5.start(&g_psi51_ctrl);

    //! [R_PSI5_Start]

    /* Start TAUD channel 0 */
    P_R_TAUD_START(TAUD_CHANNEL0, TAUD_UNIT10);

    while (0U == psi51_rx_flag)
    {
        /* Wait until PSI5 interrupt happens */
    }

    //! [R_PSI5_Read]

    g_psi5_on_psi5.dataFrameRead(&g_psi51_ctrl, &psi5_read_buffer, 1);

    //! [R_PSI5_Read]

    g_psi5_on_psi5.statusGet(&g_psi51_ctrl, &psi5_status);

    g_psi5_on_psi5.close(&g_psi51_ctrl);

    /* TAUD close */
    P_R_TAUD_CLOSE(TAUD_CHANNEL0, TAUD_UNIT10);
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
