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

#define EXAMPLE_BCR_SETTING               (0)
#define EXAMPLE_DCR_SETTING               (0)
#define EXAMPLE_MASTER_STATIC_ADDRESS     (0x25)
#define EXAMPLE_MASTER_DYNAMIC_ADDRESS    (0x40)
#define EXAMPLE_STATIC_ADDRESS            (0x10)
#define EXAMPLE_DYNAMIC_ADDRESS           (0x20)
#define MAX_IBI_PAYLOAD_SIZE              (32)

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/
static uint8_t g_ibi_read_data[MAX_IBI_PAYLOAD_SIZE];
volatile i3c_event_t i3c_master_event = I3C_EVENT_ENTDAA_ADDRESS_PHASE;
static uint8_t       read_buffer[64];
i3c_event_t          i3c_slave_event = I3C_EVENT_ENTDAA_ADDRESS_PHASE;
fsp_err_t            status          = FSP_SUCCESS;

void abort ()
{
    // do nothing
}

void i3c_app_event_notify (i3c_event_t i3c_event)
{
    FSP_PARAMETER_NOT_USED(i3c_event);
}

fsp_err_t i3c_slave_app_event_wait (i3c_event_t i3c_event)
{
    fsp_err_t         status  = FSP_SUCCESS;
    volatile uint16_t timeout = 0xFFFF;
    while ((i3c_slave_event != i3c_event) && (timeout))
    {
        timeout--;
    }

    i3c_slave_event = I3C_EVENT_ENTDAA_ADDRESS_PHASE;
    if (0 == timeout)
    {
        status = FSP_ERR_ABORTED;
    }

    return status;
}

fsp_err_t i3c_master_app_event_wait (i3c_event_t i3c_event)
{
    fsp_err_t         status  = FSP_SUCCESS;
    volatile uint16_t timeout = 0xFFFF;
    while ((i3c_master_event != i3c_event) && (timeout))
    {
        timeout--;
    }

    i3c_master_event = I3C_EVENT_ENTDAA_ADDRESS_PHASE;
    if (0 == timeout)
    {
        status = FSP_ERR_ABORTED;
    }

    return status;
}

//! [I3C-Master-Minimal]
void i3c_master_basic_example (void)
{
    /* Initialize the module. */
    fsp_err_t status = R_I3C_Open(&g_i3c_master_ctrl, &g_i3c_master_cfg);
    assert(FSP_SUCCESS == status);

    static i3c_device_cfg_t master_device_cfg =
    {
        /* This is the Static I3C / I2C Legacy address defined by the device manufacturer. */
        .static_address  = EXAMPLE_MASTER_STATIC_ADDRESS,

        /* If the device is a main master, it must configure its own dynamic address. */
        .dynamic_address = EXAMPLE_MASTER_DYNAMIC_ADDRESS,
    };

    status = R_I3C_DeviceCfgSet(&g_i3c_master_ctrl, &master_device_cfg);
    assert(FSP_SUCCESS == status);

    static i3c_device_table_cfg_t device_table_cfg =
    {
        /* This is the Static I3C / I2C Legacy address defined by the device manufacturer. */
        .static_address        = EXAMPLE_STATIC_ADDRESS,

        /* Dynamic address is not used in I2C. */
        .dynamic_address       = EXAMPLE_DYNAMIC_ADDRESS,

        /* This is the type of device. It may be either an I2C device or an I3C device. */
        .device_protocol       = I3C_DEVICE_PROTOCOL_I3C,

        .ibi_accept            = false, ///< The master can either accept IBI requests or NACK them.

        /* Depending on the device the IBI requests may have a data payload.
         * Note that this field will be automatically updated if the device is configured using ENTDAA.
         */
        .ibi_payload           = false,

        /* Master requests cannot be accepted because Secondary Master is not supported. */
        .master_request_accept = false,
    };

    /* Set the device configuration in the master device table. */
    status = R_I3C_MasterDeviceTableSet(&g_i3c_master_ctrl, 0, &device_table_cfg);
    assert(FSP_SUCCESS == status);

    /* Enable the I3C device. */
    status = R_I3C_Enable(&g_i3c_master_ctrl);
    assert(FSP_SUCCESS == status);

    /* Set the buffer for storing IBI data that is read from the slave. */
    status = R_I3C_IbiRead(&g_i3c_master_ctrl, g_ibi_read_data, MAX_IBI_PAYLOAD_SIZE);
    assert(FSP_SUCCESS == status);
    status = R_I3C_IbiWrite(&g_i3c_slave_ctrl, I3C_IBI_TYPE_HOT_JOIN, NULL, 0);
    assert(FSP_SUCCESS == status);
    status = i3c_master_app_event_wait(I3C_EVENT_IBI_READ_COMPLETE);
    assert(FSP_SUCCESS == status);

    /* Wait for dynamic address assignment to complete. */
    status = i3c_slave_app_event_wait(I3C_EVENT_ADDRESS_ASSIGNMENT_COMPLETE);
    assert(FSP_SUCCESS == status);
    status = i3c_master_app_event_wait(I3C_EVENT_ADDRESS_ASSIGNMENT_COMPLETE);
    assert(FSP_SUCCESS == status);

    /* Select the configured device and bitrate mode for the following operations. */
    status = R_I3C_DeviceSelect(&g_i3c_master_ctrl, 0, I3C_BITRATE_MODE_I3C_SDR0_STDBR);
    assert(FSP_SUCCESS == status);

    /* Start a write transfer. */
    static uint8_t p_write_buffer[] = {1, 2, 3, 4, 5};
    status = R_I3C_Write(&g_i3c_master_ctrl, p_write_buffer, sizeof(p_write_buffer), false);
    assert(FSP_SUCCESS == status);

    /* Wait for the write transfer to complete. */
    status = i3c_master_app_event_wait(I3C_EVENT_WRITE_COMPLETE);
    assert(FSP_SUCCESS == status);

    /* Start a read transfer. */
    static uint8_t p_read_buffer[16];
    status = R_I3C_Read(&g_i3c_master_ctrl, p_read_buffer, sizeof(p_read_buffer), false);
    assert(FSP_SUCCESS == status);

    /* Wait for the read transfer to complete. */
    status = i3c_master_app_event_wait(I3C_EVENT_READ_COMPLETE);
    assert(0U == memcmp(p_write_buffer, p_read_buffer, sizeof(p_write_buffer)));
    assert(FSP_SUCCESS == status);
}

/* This function is called by the I3C driver from ISRs in order to notify the application of I3C events. */
void i3c_master_callback (i3c_callback_args_t const * const p_args)
{
    i3c_master_event = p_args->event;
    switch (p_args->event)
    {
        case I3C_EVENT_ENTDAA_ADDRESS_PHASE:
        {
            /* The device PID, DCR, and BCR registers will be available in i3c_callback_args_t::p_slave_info. */
            break;
        }

        case I3C_EVENT_ADDRESS_ASSIGNMENT_COMPLETE:
        {
            i3c_app_event_notify(I3C_EVENT_ADDRESS_ASSIGNMENT_COMPLETE);
            break;
        }

        case I3C_EVENT_WRITE_COMPLETE:
        {
            i3c_app_event_notify(I3C_EVENT_WRITE_COMPLETE);
            break;
        }

        case I3C_EVENT_READ_COMPLETE:
        {
            /* The number of bytes read from the slave will be available in i3c_callback_args_t::transfer_size. */
            i3c_app_event_notify(I3C_EVENT_READ_COMPLETE);
            break;
        }

        case I3C_EVENT_IBI_READ_COMPLETE:
        {
            /* When an IBI is completed, the transfer_size, ibi_type, and ibi_address will be available in p_args. */
            if (I3C_IBI_TYPE_HOT_JOIN == p_args->ibi_type)
            {
                R_I3C_DynamicAddressAssignmentStart(&g_i3c_master_ctrl, I3C_ADDRESS_ASSIGNMENT_MODE_ENTDAA, 0, 1);
            }

            break;
        }

        default:
        {
            break;
        }
    }
}

//! [I3C-Master-Minimal]

//! [I3C-Slave-Minimal]
void i3c_slave_basic_example (void)
{
    /* Initializes the module. */
    status = R_I3C_Open(&g_i3c_slave_ctrl, &g_i3c_slave_cfg);
    assert(FSP_SUCCESS == status);

    static i3c_device_cfg_t slave_device_cfg =
    {
        /* This is the Static I3C / I2C Legacy address defined by the device manufacturer. */
        .static_address                        = EXAMPLE_STATIC_ADDRESS,

        /* The dynamic address will be automatically updated when the master configures this device using ENTDAA. */
        .dynamic_address                       = 0,

        /* Device Registers that are read by the master. */
        .slave_info                            =
        {
            .dcr = EXAMPLE_DCR_SETTING,
            .pid =
            {
                0, 1, 2, 3, 4, 5
            },
            .bcr_cfg.bcr_b.ibi_payload         = true,
            .bcr_cfg.bcr_b.ibi_request_capable = true,
            .bcr_cfg.bcr_b.device_role         = false,
        }
    };

    /* Set the device configuration for this device. */
    status = R_I3C_DeviceCfgSet(&g_i3c_slave_ctrl, &slave_device_cfg);
    assert(FSP_SUCCESS == status);

    /* Enable Slave Mode. */
    status = R_I3C_Enable(&g_i3c_slave_ctrl);
    assert(FSP_SUCCESS == status);
}

/* This function is called by the I3C driver from ISRs in order to notify the application of I3C events. */
void i3c_slave_callback (i3c_callback_args_t const * const p_args)
{
    i3c_slave_event = p_args->event;
    switch (p_args->event)
    {
        case I3C_EVENT_ENTDAA_ADDRESS_PHASE:
        {
            /* The device PID, DCR, and BCR registers will be available in i3c_callback_args_t::p_slave_info. */
            break;
        }

        case I3C_EVENT_ADDRESS_ASSIGNMENT_COMPLETE:
        {
            i3c_app_event_notify(I3C_EVENT_ADDRESS_ASSIGNMENT_COMPLETE);
            break;
        }

        case I3C_EVENT_WRITE_COMPLETE:
        {
            i3c_app_event_notify(I3C_EVENT_WRITE_COMPLETE);
            break;
        }

        case I3C_EVENT_READ_COMPLETE:
        {
            /* The number of bytes read from the slave will be available in i3c_callback_args_t::transfer_size. */
            status = R_I3C_Write(&g_i3c_slave_ctrl, &read_buffer[0], p_args->transfer_size, false);
            assert(FSP_SUCCESS == status);
            break;
        }

        case I3C_EVENT_READ_BUFFER_FULL:
        {
            status = R_I3C_Read(&g_i3c_slave_ctrl, &read_buffer[0], 64U, false);
            assert(FSP_SUCCESS == status);
            break;
        }

        case I3C_EVENT_IBI_WRITE_COMPLETE:
        {
            /* Notify the application that the IBI write is complete. */
            i3c_app_event_notify(I3C_EVENT_IBI_WRITE_COMPLETE);
            break;
        }

        default:
        {
            break;
        }
    }
}

//! [I3C-Slave-Minimal]

/*******************************************************************************************************************//**
 * main() is generated by the FSP Configuration editor and is used to generate threads if an RTOS is used.  This function
 * is called by main() when no RTOS is used.
 **********************************************************************************************************************/
#if (BSP_PE0_USED)
void hal_entry (void)
{
    /* Slave basic example of I3C */
    i3c_slave_basic_example();

    /* Master basic example of I3C */
    i3c_master_basic_example();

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
