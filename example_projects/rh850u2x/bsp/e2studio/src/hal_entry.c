#include "hal_data.h"
#include "hal_data.h"
#include <stdint.h>
#include <math.h>

/***********************************************************************************************************************
 *                                                RUN MODE
 **********************************************************************************************************************/

FSP_CPP_HEADER
void R_BSP_WarmStart(bsp_warm_start_event_t event);

#if (BSP_FEATURE_CHIP_STANDBY_DEEPSTOP_IS_AVAILABLE && BSP_CYCLICRUN_MODE_ENABLE && BSP_PE0_USED)
void R_BSP_CyclicRunWarmStart(bsp_warm_start_event_t event);

#endif
FSP_CPP_FOOTER

void abort (void)
{
    while (1)
    {
        ;
    }
}

static uint32_t g_transfer_completed = 0;
void user_external_irq_callback(external_irq_callback_args_t * p_args);

void user_external_irq_callback (external_irq_callback_args_t * p_args)
{
    FSP_PARAMETER_NOT_USED(p_args);
}

//! [BSP_SOFTWARE_DELAY]
void bsp_software_delay_example (void)
{
    /* Delay at least 1 second. Depending on the number of wait states required for the region of memory
     * that the software_delay_loop has been linked in this could take longer. The default is 4 cycles per loop.
     * This can be modified by redefining DELAY_LOOP_CYCLES. BSP_DELAY_UNITS_SECONDS, BSP_DELAY_UNITS_MILLISECONDS,
     * and BSP_DELAY_UNITS_MICROSECONDS can all be used with R_BSP_SoftwareDelay. */
    R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_SECONDS);
}

//! [BSP_SOFTWARE_DELAY]

#if (BSP_FEATURE_PE1_GUARD_IS_AVAILABLE)

//! [BSP-Guard-Minimal]

/* Guard Protection */
 #define BSP_LRAM1_BASE_ADDRESS         (0xFDA00000)
 #define BSP_GUARD_ENABLE_READ_WRITE    (0x143)
 #define BSP_GUARD_ENABLE_WRITE         (0x142)
 #define BSP_GUARD_ENABLE_READ          (0x141)

/* PBG register */
/* RLIN3 */
 #define BSP_PBG_REGISTER_SIZE          (0x08U)
 #define BSP_PBG51_RLIN3_CHANNEL        (11U)
 #define PBGPROT051_CHANNEL0            ((volatile uint32_t *) (R_PBG51_BASE +             \
                                                                (BSP_PBG51_RLIN3_CHANNEL * \
                                                                 BSP_PBG_REGISTER_SIZE)))

/* BSP */
 #define PBGPROT000_CHANNEL0            ((volatile uint32_t *) (R_PBG00_BASE + \
                                                                (0 * BSP_PBG_REGISTER_SIZE)))
 #define PBGPROT001_CHANNEL0            ((volatile uint32_t *) (R_PBG01_BASE + \
                                                                (0 * BSP_PBG_REGISTER_SIZE)))
 #define PBGPROT010_CHANNEL0            ((volatile uint32_t *) (R_PBG10_BASE + \
                                                                (0 * BSP_PBG_REGISTER_SIZE)))
 #define BSP_PBG_PROTECTION_BIT         (1U << 1U)

void bsp_guard_minimal_example (void)
{
    //! [R_BSP_GuardProtectionSetting]

    volatile uint32_t * ptr       = (volatile uint32_t *) BSP_LRAM1_BASE_ADDRESS;
    uint32_t            read_var  = 0;
    uint32_t            write_var = 0x12345678;

    bsp_guard_type_t               guard_type_setting;
    bsp_guard_protection_setting_t guard_setting;

    /* Select the guard type for the resource to be protected.
     * In this example, we are protecting Local RAM CPU1 using PE Guard.
     */
    guard_type_setting = BSP_GUARD_TYPE_PE_GUARD;

    /* Configure protection settings for PE Guard:
     * - channel         : Guard channel index (0)
     * - control         : Specifies which PE Guard is being configured (PE1)
     * - protect_setting : Enable both read and write protection
     * - spid            : SPID permissions (none in this case)
     * - base_address    : Starting address of the Local RAM region
     * - valid_address   : Size of the protected region (4 KB)
     */
    guard_setting.slave_guard_protection.pegrd_setting.channel                        = 0;
    guard_setting.slave_guard_protection.pegrd_setting.control                        = BSP_PEG_CONTROL_PE1;
    guard_setting.slave_guard_protection.pegrd_setting.protect_setting                = BSP_GUARD_ENABLE_READ;
    guard_setting.slave_guard_protection.pegrd_setting.spid                           = BSP_GUARD_SET_SPID_NONE;
    guard_setting.slave_guard_protection.pegrd_setting.base_address                   = BSP_LRAM1_BASE_ADDRESS;
    guard_setting.slave_guard_protection.pegrd_setting.valid_address                  = BSP_PEG_REGION_SIZE_4KB;
    guard_setting.slave_guard_protection.pegrd_setting.protect_setting_b.guard_enable = BSP_GUARD_SETTING_ENABLE;

    /* Apply the configured protection settings to the specified guard type */
    R_BSP_GuardProtectionSetting(guard_type_setting, &guard_setting);

    /* Verify write is NOT allowed under current protection:
     * - Initialize a test value (write_var)
     * - Point to the protected Local RAM CPU1 base address in scope (4 KB region)
     * - Attempt to write and then read back
     * - Expect the read value to differ from the written value, indicating write was blocked
     */
    *ptr     = write_var;
    read_var = *ptr;

    assert(read_var != write_var);

    /* Reconfigure protection to allow both READ and WRITE:
     * - protect_setting : Enable read and write access for the specified PE
     *   This removes previous restrictions and permits full access within the 4 KB region.
     */
    guard_setting.slave_guard_protection.pegrd_setting.protect_setting = BSP_GUARD_ENABLE_READ_WRITE;
    R_BSP_GuardProtectionSetting(guard_type_setting, &guard_setting);

    /* Verify write is NOW allowed:
     * - Write the same test value to the protected address
     * - Read it back and expect the values to match, confirming write/read access
     */
    *ptr     = write_var;
    read_var = *ptr;

    assert(read_var == write_var);

    //! [R_BSP_GuardProtectionSetting]

    //! [R_BSP_GuardProtectionStatus]

    /* Query the protection status for PE Guard:
     * - guard_type_status : Specifies the guard type to check (PE Guard)
     * - control           : Indicates which PE's status to query (PE1)
     *
     * In this example, we are checking the current protection status
     * applied to Local RAM for PE Guard configuration.
     */
    bsp_guard_type_t              guard_type_status;
    bsp_guard_protection_status_t guard_status;

    guard_type_status                 = BSP_GUARD_TYPE_PE_GUARD;
    guard_status.pegrd_status.control = BSP_PEG_CONTROL_PE1;

    /* Retrieve the current protection status for the specified guard type */
    R_BSP_GuardProtectionStatus(guard_type_status, &guard_status);

    /* Validate the guard's error status under the previous protection:
     * - Under the earlier configuration (read-only protection), the attempted write
     *   should have triggered a protection fault.
     * - Check the following details about that fault:
     *   - errstatus          : Confirms an error was detected.
     *   - err_access_address : The address where the violation occurred (Local RAM1 base).
     *   - spid_error_status  : SPID-related error status (SPID 1 corresponds to CPU0)
     */
    assert(BSP_PROTECTION_STATUS_ERROR_DETECTED == guard_status.pegrd_status.peg_status[0].errstatus);
    assert(BSP_LRAM1_BASE_ADDRESS == guard_status.pegrd_status.peg_status[0].err_access_address);
    assert(1U == guard_status.pegrd_status.peg_status[0].spid_error_status);

    //! [R_BSP_GuardProtectionStatus]

    //! [R_BSP_GuardEnableAccessAll]

    uint32_t pbgprot_reg = 0;

    /* Enable Guard for all configured Guard modules */
    R_BSP_GuardEnableAccessAll();

    /* BSP PBG specific registers value checking */
    pbgprot_reg = *PBGPROT000_CHANNEL0;
    assert((pbgprot_reg | BSP_PBG_PROTECTION_BIT) == (pbgprot_reg));
    pbgprot_reg = *PBGPROT001_CHANNEL0;
    assert((pbgprot_reg | BSP_PBG_PROTECTION_BIT) == (pbgprot_reg));
    pbgprot_reg = *PBGPROT010_CHANNEL0;
    assert((pbgprot_reg | BSP_PBG_PROTECTION_BIT) == (pbgprot_reg));

 #if BSP_GUARD_RLIN3_WRITE_PROTECTION != 0

    /* Check registers setting when enable specific PGB (RLIN3) */
    pbgprot_reg = *PBGPROT051_CHANNEL0;
    assert((pbgprot_reg | BSP_PBG_PROTECTION_BIT) == (pbgprot_reg));

    /* Check registers setting when disable specific PGB (RLIN3) */
    R_BSP_GuardAccessDisable(BSP_PBG_GROUP_PBG51, (1U << BSP_PBG51_RLIN3_CHANNEL));
    pbgprot_reg = *PBGPROT051_CHANNEL0;
    assert((pbgprot_reg & ~BSP_PBG_PROTECTION_BIT) == (pbgprot_reg));

    /* Check registers setting when enable specific PGB (RLIN3) */
    R_BSP_GuardAccessEnable(BSP_PBG_GROUP_PBG51, (1U << BSP_PBG51_RLIN3_CHANNEL));
    pbgprot_reg = *PBGPROT051_CHANNEL0;
    assert((pbgprot_reg | BSP_PBG_PROTECTION_BIT) == (pbgprot_reg));
 #endif

    //! [R_BSP_GuardEnableAccessAll]
}

//! [BSP-Guard-Minimal]

//! [BSP-Guard-Function]
void bsp_guard_protection_example (void)
{
    //! [R_BSP_GuardProtectionSetting]

    volatile uint32_t * ptr;
    uint32_t            read_var  = 0;
    uint32_t            write_var = 0x12345678;

    bsp_guard_type_t               guard_type_setting;
    bsp_guard_protection_setting_t guard_setting;

    /* Use PE Guard to protect Local RAM */
    guard_type_setting = BSP_GUARD_TYPE_PE_GUARD;

    /* Configure PE Guard: Channel 0, access PE1's Local RAM, read/write permissions,
     * 4 KB region starting at Local Ram base address (CPU1) */
    guard_setting.slave_guard_protection.pegrd_setting.channel = 0;
    guard_setting.slave_guard_protection.pegrd_setting.control = BSP_PEG_CONTROL_PE1;
    guard_setting.slave_guard_protection.pegrd_setting.protect_setting_b.read_global  = BSP_GUARD_READ_ALLOW_ALL;
    guard_setting.slave_guard_protection.pegrd_setting.protect_setting_b.write_global = BSP_GUARD_WRITE_ALLOW_ALL;
    guard_setting.slave_guard_protection.pegrd_setting.spid          = BSP_GUARD_SET_SPID_NONE;
    guard_setting.slave_guard_protection.pegrd_setting.base_address  = BSP_LRAM1_BASE_ADDRESS;
    guard_setting.slave_guard_protection.pegrd_setting.valid_address = BSP_PEG_REGION_SIZE_4KB;
    guard_setting.slave_guard_protection.pegrd_setting.protect_setting_b.guard_enable = BSP_GUARD_SETTING_ENABLE;

    /* Apply protection settings */
    R_BSP_GuardProtectionSetting(guard_type_setting, &guard_setting);

    /* Test write access within protected 4KB region (0xFDA00000 - 0xFDA00FFF) */
    ptr      = (uint32_t *) BSP_LRAM1_BASE_ADDRESS;
    *ptr     = write_var;
    read_var = *ptr;

    /* Confirm that read and write access are allowed */
    assert(read_var == write_var);

    //! [R_BSP_GuardProtectionSetting]

    /* Check protection status for PE1 */
    bsp_guard_type_t              guard_type_status;
    bsp_guard_protection_status_t guard_status;

    guard_type_status                 = BSP_GUARD_TYPE_PE_GUARD;
    guard_status.pegrd_status.control = BSP_PEG_CONTROL_PE1;

    /* Retrieve the current protection status for the specified guard type */
    R_BSP_GuardProtectionStatus(guard_type_status, &guard_status);

    /* Verify no error within protected region */
    assert(BSP_PROTECTION_STATUS_ERROR_NONE == guard_status.pegrd_status.peg_status[0].errstatus);

    /* Test access outside protected region (0xFDA01000 4KB) */
    write_var = 0x98765432;
    ptr       = (uint32_t *) (BSP_LRAM1_BASE_ADDRESS + 0x1000);
    *ptr      = write_var;
    read_var  = *ptr;

    /* Confirm that access outside protected scope is not allowed */
    assert(read_var != write_var);

    /* Retrieve the current protection status for the specified guard type */
    R_BSP_GuardProtectionStatus(guard_type_status, &guard_status);

    /* Validate the guard's error status for an out-of-scope memory access:
     * - This test performs a write outside the allowed memory region,
     *   which is expected to trigger a protection violation.
     * - Verify the following details about the generated fault:
     *   - errstatus          : Confirms that an error was detected (should not be NONE).
     *   - err_access_address : The exact out-of-range address accessed (LRAM1 base + 0x1000).
     *   - spid_error_status  : Confirms SPID-related error status (SPID 1 corresponds to CPU0).
     */
    assert(BSP_PROTECTION_STATUS_ERROR_NONE != guard_status.pegrd_status.peg_status[0].errstatus);
    assert((BSP_LRAM1_BASE_ADDRESS + 0x1000) == guard_status.pegrd_status.peg_status[0].err_access_address);
    assert(1U == guard_status.pegrd_status.peg_status[0].spid_error_status);

    /* Extend protection to 8KB region (0xFDA00000 - 0xFDA01FFF) */
    guard_setting.slave_guard_protection.pegrd_setting.channel = 0;
    guard_setting.slave_guard_protection.pegrd_setting.control = BSP_PEG_CONTROL_PE1;
    guard_setting.slave_guard_protection.pegrd_setting.protect_setting_b.read_global  = BSP_GUARD_READ_ALLOW_ALL;
    guard_setting.slave_guard_protection.pegrd_setting.protect_setting_b.write_global = BSP_GUARD_WRITE_ALLOW_ALL;
    guard_setting.slave_guard_protection.pegrd_setting.spid            = BSP_GUARD_SET_SPID_NONE;
    guard_setting.slave_guard_protection.pegrd_setting.base_address    = BSP_LRAM1_BASE_ADDRESS;
    guard_setting.slave_guard_protection.pegrd_setting.valid_address   = BSP_PEG_REGION_SIZE_8KB;
    guard_setting.slave_guard_protection.pegrd_setting.protect_setting = BSP_GUARD_ENABLE_READ_WRITE;

    R_BSP_GuardProtectionSetting(guard_type_setting, &guard_setting);

    /* Confirm that read and write access are allowed in the protected area */
    write_var = 0x11112222;
    ptr       = (uint32_t *) (BSP_LRAM1_BASE_ADDRESS + 0x1000);
    *ptr      = write_var;
    read_var  = *ptr;

    /* Confirm that read and write access are allowed in area is protected  */
    assert(read_var == write_var);

    R_BSP_GuardProtectionStatus(guard_type_status, &guard_status);

    /* Verify no error within protected region */
    assert(BSP_PROTECTION_STATUS_ERROR_NONE == guard_status.pegrd_status.peg_status[0].errstatus);
}

//! [BSP-Guard-Function]

#endif

//! [BSP-Module-Standby-Minimal]
void bsp_module_standby_example (void)
{
    /* Check registers setting when enable all Module standby configured */
    R_BSP_ModuleStandbyEnableAll();

    /* Registers value checking for Modules are configured */
    assert(BSP_MODULE_STANDBY_MSR_MSPI_ENABLE == (R_SYS0_STBC->MSR_MSPI));
    assert(BSP_MODULE_STANDBY_MSR_RSENT_ENABLE == (R_SYS0_STBC->MSR_RSENT));
    assert(BSP_MODULE_STANDBY_MSR_RSCFD_ENABLE == (R_SYS0_STBC->MSR_RSCFD));

    R_BSP_ModuleStandbyEnable(BSP_MODULE_STANDBY_MSR_RLIN3, 0);

    /* Registers value checking for RLIN3 */
    assert((BSP_MODULE_STANDBY_MSR_RLIN3_ENABLE & ~(1U << 0)) == (R_SYS0_STBC->MSR_RLIN3));

    R_BSP_ModuleStandbyDisable(BSP_MODULE_STANDBY_MSR_RLIN3, 0);

    /* Registers value checking for RLIN3 */
    assert((BSP_MODULE_STANDBY_MSR_RLIN3_ENABLE | (1U << 0)) == (R_SYS0_STBC->MSR_RLIN3));

    R_BSP_ModuleStandbyEnable(BSP_MODULE_STANDBY_MSR_RLIN3, 0);

    /* Registers value checking for RLIN3 */
    assert((BSP_MODULE_STANDBY_MSR_RLIN3_ENABLE & ~(1U << 0)) == (R_SYS0_STBC->MSR_RLIN3));
}

//! [BSP-Module-Standby-Minimal]

//! [BSP-Module-Reset]

/* Module Reset */
#define MSPI0_ENABLE                                 (0x01U)
#define MSPI0_DISABLE                                (0x00U)
#define MSPI0_STANDBY_ENABLE_CLOCK_SUPPLY            (0x00U)
#define MSPI0_STANDBY_DISABLE_CLOCK_SUPPLY           (0x01U)
#define MSPI0_STANDBY_CLOCK_SUPPLY_MASK              (0x01U)
#define MODULE_RESET_MSPI_CHANNEL_0                  (0x01U)
#define MODULE_RESET_MSPI_CHANNEL_0_MSK              (0x01U)
#define MSPI0_VALUE_AFTER_MODULE_RESET               (0xFF)
#define MSPI0_VALUE_AFTER_MODULE_RESET_U2A_DEVICE    (0x00)
#define MSPI0_VALUE_AFTER_MODULE_RESET_MSK           (0xFF)

/* This function must be called first */
void bsp_software_reset_example (void)
{
    //! [R_BSP_McuResetGetFlags]

    /* Check the reset source by reading RESF register using R_BSP_McuResetGetFlags function  */
    if ((R_BSP_McuResetGetFlags() != BSP_RESET_SYSTEM) && (R_BSP_McuResetGetFlags() != BSP_RESET_APPLICATION)
#if (BSP_FEATURE_CHIP_STANDBY_DEEPSTOP_IS_AVAILABLE)
        && (R_BSP_McuResetGetFlags() != BSP_RESET_DEEPSTOP)
#endif
        )
    {
        //! [R_BSP_McuResetGetFlags]

        //! [R_BSP_McuResetClearFlags]

        /* Clear reset flag */
        R_BSP_McuResetClearFlags();

        //! [R_BSP_McuResetClearFlags]

        //! [R_BSP_McuSoftwareSystemReset]

        /* Triggers Software System Reset */
        R_BSP_McuSoftwareSystemReset();

        //! [R_BSP_McuSoftwareSystemReset]
    }

    //! [R_BSP_McuResetGetFlags]
    else if (R_BSP_McuResetGetFlags() == BSP_RESET_SYSTEM)
    {
        //! [R_BSP_McuResetGetFlags]

        //! [R_BSP_McuResetClearFlags]
        R_BSP_McuResetClearFlags();

        //! [R_BSP_McuResetClearFlags]

        //! [R_BSP_McuSoftwareApplicationReset]
        R_BSP_McuSoftwareApplicationReset();

        //! [R_BSP_McuSoftwareApplicationReset]
    }
    else if (R_BSP_McuResetGetFlags() == BSP_RESET_APPLICATION)
    {
        //! [R_BSP_McuResetClearFlags]

        /* Clear reset flag */
        R_BSP_McuResetClearFlags();

        /* Verify Clock Supply for MSPI channel 0 was enabled */
        assert((R_SYS0_STBC->MSR_MSPI & MSPI0_STANDBY_CLOCK_SUPPLY_MASK) == MSPI0_STANDBY_ENABLE_CLOCK_SUPPLY);

        //! [R_BSP_McuResetClearFlags]

        /* Verify CTL0 of MSPI0 = 0 */
        assert((R_MSPI0->CTL0 & MODULE_RESET_MSPI_CHANNEL_0_MSK) == MSPI0_DISABLE);
        R_MSPI0->CTL0 = MSPI0_ENABLE;

        /* Verify CTL0 of MSPI0 = 1 (enable) */
        assert((R_MSPI0->CTL0 & MODULE_RESET_MSPI_CHANNEL_0_MSK) == MSPI0_ENABLE);

        //! [R_BSP_MODULE_RESET]

        /* Reset module MSPI channel 0. This macro function triggers the module reset for MSPI channel 0.
         * Force the bit MSR_MSPI_0 in Module Standby Register MSR_MSPI to return to reset value
         * which equals 1 (clock supply stops) */
        R_BSP_MODULE_RESET(BSP_RESET_MODULE_MSPI, MODULE_RESET_MSPI_CHANNEL_0);

        //! [R_BSP_MODULE_RESET]

        /* After clock supply stops, register access to the module in module standby mode is prohibited.
         * Hence we can only receive value 0xFFFFFFFF when trying to read the module's register (except U2Ax devices
         * which you will receive the reset value (0x00) instead of 0xFF) */
#if (BSP_MCU_GROUP_RH850U2Ax)

        /* Verify CTL0 of MSPI0 = 0x00 (because CTL0 register is 8 bits register) after reset module execute */
        assert((R_MSPI0->CTL0 & MSPI0_VALUE_AFTER_MODULE_RESET_MSK) == MSPI0_VALUE_AFTER_MODULE_RESET_U2A_DEVICE);
#else

        /* Verify CTL0 of MSPI0 = 0xFF (because CTL0 register is 8 bits register) after reset module execute */
        assert((R_MSPI0->CTL0 & MSPI0_VALUE_AFTER_MODULE_RESET_MSK) == MSPI0_VALUE_AFTER_MODULE_RESET);
#endif

        /* Verify Clock Supply for MSPI channel 0 is now disabled */
        assert((R_SYS0_STBC->MSR_MSPI & MSPI0_STANDBY_CLOCK_SUPPLY_MASK) == MSPI0_STANDBY_DISABLE_CLOCK_SUPPLY);

        /* Enable Module Standby for MSPI channel 0 to escape the standby mode */
        R_BSP_ModuleStandbyEnable(BSP_MODULE_STANDBY_MSR_MSPI, 0);

        /* Wait for the Enable Module Standby process to occur */
        uint16_t timeout = 0xFFFFU;
        while (timeout--)
        {
            ;
        }

        /* Verify Clock Supply for MSPI channel 0 was enabled */
        assert((R_SYS0_STBC->MSR_MSPI & MSPI0_STANDBY_CLOCK_SUPPLY_MASK) == MSPI0_STANDBY_ENABLE_CLOCK_SUPPLY);
    }
    else
    {
        /* Do nothing */
    }
}

//! [BSP-Module-Reset]

//! [BSP-Module-Stop]

/* RLIN3 channel 3 register offsets (from R_RLN33_BASE) used for wake-up configuration */
#define RLIN3_WAKEUP_BAUD_SELECT_OFFSET       (0x01U)
#define RLIN3_WAKEUP_BAUD_PRESCALER_OFFSET    (0x08U)
#define RLIN3_WAKEUP_BAUD_ADJUST_OFFSET       (0x0BU)
#define RLIN3_WAKEUP_MODE_OFFSET              (0x0CU)
#define RLIN3_WAKEUP_CONTROL_OFFSET           (0x0DU)
#define RLIN3_WAKEUP_STATUS_OFFSET            (0x0EU)
#define RLIN3_WAKEUP_ENABLE_OFFSET            (0x10U)
#define RLIN3_WAKEUP_BAUD_ADJUST_VALUE        (15U << 4U)
#define RLIN3_WAKEUP_MODE_VALUE               (15U)
#define RLIN3_WAKEUP_CONTROL_VALUE            (15U | 0x80U)
#define RLIN3_WAKEUP_STATUS_MASK              (0x03U)
#define RLIN3_WAKEUP_TRIGGER_BIT              (0x01U)

void uart2_callback(uart_callback_args_t * p_args);

void uart2_callback (uart_callback_args_t * p_args)
{
    /* Handle the UART event */
    switch (p_args->event)
    {
        /* Received a character */
        case UART_EVENT_RX_CHAR:
        {
            break;
        }

        /* Receive complete */
        case UART_EVENT_RX_COMPLETE:
        {
            break;
        }

        /* Transmit complete */
        case UART_EVENT_TX_COMPLETE:
        {
            g_transfer_completed = 1;
            break;
        }

        default:
        {
        }
    }
}

void bsp_stop_example (void)
{
#if (BSP_FEATURE_CHIP_STANDBY_DEEPSTOP_IS_AVAILABLE)
    bsp_reset_t reset_flag = R_BSP_McuResetGetFlags();
    if (BSP_RESET_DEEPSTOP != reset_flag)
#endif
    {
        bsp_wk_factor_t     wk_src;
        bsp_wk_factor_cfg_t wk_factor_local;
        bsp_wk_factor_t     wk_run_local[] =
        {
            BSP_WK_FACTOR_INTDCUTDI
        };
        volatile uint32_t timeout = 0xFFFFU;

        /* TEST CASE 1: Stop with wake up source is Debugger */
        char tx_buff_start[] = "StopMode: Enter Stop Mode with wakeup factor is Debugger.\r\n";

        /* Clear reset flag */
        R_BSP_McuResetClearFlags();

        /* Open UART channel 2 */
        assert(FSP_SUCCESS == R_RLIN3_UART_Open(&g_uart2_ctrl, &g_uart2_cfg));
        assert(FSP_SUCCESS == R_RLIN3_UART_CallbackSet(&g_uart2_ctrl, uart2_callback, NULL, NULL));

        g_transfer_completed = 0;
        assert(FSP_SUCCESS ==
               R_RLIN3_UART_Write(&g_uart2_ctrl, (uint8_t *) tx_buff_start, sizeof(tx_buff_start)));

        /** Wait for a transmit event. */
        while ((0U == g_transfer_completed) && timeout)
        {
            timeout--;
            R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);
        }

        assert(1U == g_transfer_completed);
        wk_factor_local.wk_run                     = wk_run_local;
        wk_factor_local.num_of_wk_run_factor       = 1U;
        wk_factor_local.wk_cyclicrun               = NULL;
        wk_factor_local.num_of_wk_cyclicrun_factor = 0U;
        R_BSP_WakeupFactorClearAndSet(wk_factor_local);
        R_BSP_ModuleStandbyDisableAll();
        R_BSP_McuStandbyModeSet(BSP_MCU_STANDBY_MODE_STOP);

        /* Enable interrupt */
        __EI();

        /* Init clock again */
        R_BSP_InitClock();

        /* Enable standby for all modules */
        R_BSP_ModuleStandbyEnableAll();

        /* Verify whether the wake up source is Debug */
        wk_src = R_BSP_WakeUpFactorGetAndClear();
        assert(BSP_WK_FACTOR_INTDCUTDI == wk_src);

        /* TEST CASE 2: Stop with wake up source is UART */
        char tx_buff_uart[] = "StopMode: Enter Stop Mode with wakeup factor is UART.\r\n";
        g_transfer_completed = 0;
        timeout              = 0xFFFFU;
        assert(FSP_SUCCESS ==
               R_RLIN3_UART_Write(&g_uart2_ctrl, (uint8_t *) tx_buff_uart, sizeof(tx_buff_uart)));

        /* Wait for a transmit event. */
        while ((0U == g_transfer_completed) && timeout)
        {
            timeout--;
            R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);
        }

        assert(1U == g_transfer_completed);

        wk_run_local[0] = BSP_WK_FACTOR_INTRLIN33;
        R_BSP_WakeupFactorClearAndSet(wk_factor_local);

        /* Disable standby for all module except RLIN channel 3 */
        R_BSP_ModuleStandbyDisableAll();

        R_BSP_ModuleStandbyEnable(BSP_MODULE_STANDBY_MSR_RLIN3, 3);

        /* Config RLIN3 channel 3 to wake up MCU */
        *((volatile uint8_t *) (R_RLN33_BASE + RLIN3_WAKEUP_BAUD_SELECT_OFFSET))    = 0x00;
        *((volatile uint8_t *) (R_RLN33_BASE + RLIN3_WAKEUP_BAUD_PRESCALER_OFFSET)) = 0x00;
        *((volatile uint8_t *) (R_RLN33_BASE + RLIN3_WAKEUP_BAUD_ADJUST_OFFSET))    = RLIN3_WAKEUP_BAUD_ADJUST_VALUE;
        *((volatile uint8_t *) (R_RLN33_BASE + RLIN3_WAKEUP_MODE_OFFSET))           = RLIN3_WAKEUP_MODE_VALUE;
        *((volatile uint8_t *) (R_RLN33_BASE + RLIN3_WAKEUP_CONTROL_OFFSET))        = RLIN3_WAKEUP_CONTROL_VALUE;
        *((volatile uint8_t *) (R_RLN33_BASE + RLIN3_WAKEUP_STATUS_OFFSET))        |= RLIN3_WAKEUP_TRIGGER_BIT;
        while (0U == (*((volatile uint8_t *) (R_RLN33_BASE + RLIN3_WAKEUP_STATUS_OFFSET)) & RLIN3_WAKEUP_STATUS_MASK))
        {
            ;
        }

        *((volatile uint8_t *) (R_RLN33_BASE + RLIN3_WAKEUP_ENABLE_OFFSET)) |= RLIN3_WAKEUP_TRIGGER_BIT;

        R_BSP_McuStandbyModeSet(BSP_MCU_STANDBY_MODE_STOP);

        /* Enable interrupt */
        __EI();

        /* Init clock again */
        R_BSP_InitClock();

        /* Enable standby for all modules */
        R_BSP_ModuleStandbyEnableAll();

        /* End test case for STOP Mode */
        char tx_buff_end[] = "StopMode: End Stop Mode test case.\r\n";
        g_transfer_completed = 0;
        timeout              = 0xFFFFU;
        assert(FSP_SUCCESS == R_RLIN3_UART_Write(&g_uart2_ctrl, (uint8_t *) tx_buff_end, sizeof(tx_buff_end)));

        /** Wait for a transmit event. */
        while ((0U == g_transfer_completed) && timeout)
        {
            timeout--;
            R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);
        }

        assert(1U == g_transfer_completed);

        /* Close UART channel 2 */
        assert(FSP_SUCCESS == R_RLIN3_UART_Close(&g_uart2_ctrl));
    }
}

//! [BSP-Module-Stop]

#if (BSP_FEATURE_CHIP_STANDBY_DEEPSTOP_IS_AVAILABLE)
 #if (BSP_CYCLICRUN_MODE_ENABLE)

//! [BSP-Module-CyclicRun]

BSP_PRAGMA_PLACE_IN_SECTION(BSP_PRAGMA_SECTION_CRUN_ROM_DATA, BSP_PRAGMA_SECTION_CRUN_CODE_ROM_DATA)

/* This section is used for constant variables            -> const */

BSP_PRAGMA_PLACE_IN_SECTION(BSP_PRAGMA_SECTION_CRUN_ROM_DATA, BSP_PRAGMA_SECTION_DEFAULT)

BSP_PRAGMA_PLACE_IN_SECTION(BSP_PRAGMA_SECTION_CRUN_DATA, BSP_PRAGMA_SECTION_CRUN_CODE_DATA)

/* This section is used for initialized variables         -> data */

bsp_wk_factor_t CRUN_wk_run[] =
{
    BSP_WK_FACTOR_INTDCUTDI,
};

bsp_wk_factor_cfg_t CRUN_wk_factor =
{
    .wk_run                     = CRUN_wk_run,
    .num_of_wk_run_factor       = sizeof(CRUN_wk_run) / sizeof(CRUN_wk_run[0]),
    .wk_cyclicrun               = NULL,
    .num_of_wk_cyclicrun_factor = 0U
};

BSP_PRAGMA_PLACE_IN_SECTION(BSP_PRAGMA_SECTION_CRUN_DATA, BSP_PRAGMA_SECTION_DEFAULT)

BSP_PRAGMA_PLACE_IN_SECTION(BSP_PRAGMA_SECTION_CRUN_BSS, BSP_PRAGMA_SECTION_CRUN_CODE_BSS)

/* This section is used for uninitialized variables       -> bss  */

BSP_PRAGMA_PLACE_IN_SECTION(BSP_PRAGMA_SECTION_CRUN_BSS, BSP_PRAGMA_SECTION_DEFAULT)

BSP_PRAGMA_PLACE_IN_SECTION(BSP_PRAGMA_SECTION_TEXT, BSP_PRAGMA_SECTION_CRUN_CODE_TEXT)

/* This section is used for code implementation           -> text */

/* This function must be call in CRUN_hal_entry() function */
void bsp_cyclic_mode_example (void)
{
    /* Check whether it is wakeup from DeepStop */
    if (((1U << 15U) == R_SYS_RESET->RESF) && \
        (((R_WUF->WUFMON) & BSP_WAKEUP_FACTOR_1_MONITOR_MASK) != 0U))
    {
        /* After finishing this function. Wait for 1 seconds for MCU to enter DeepStop.
         * Then suspend debug or toggle breakpoint to wake-up the MCU */
        R_BSP_CyclicRunWakeupFactorClearAndSet(CRUN_wk_factor);
        R_BSP_CyclicRunMcuStandbyModeSet(BSP_MCU_STANDBY_MODE_DEEPSTOP);
    }

    while (1)
    {
        ;
    }
}

BSP_PRAGMA_PLACE_IN_SECTION(BSP_PRAGMA_SECTION_TEXT, BSP_PRAGMA_SECTION_DEFAULT)
 #endif

//! [BSP-Module-CyclicRun]

//! [BSP-Module-Deepstop]

/* This function must be called right after bsp_software_reset_example() function */
 #if (BSP_CYCLICRUN_MODE_ENABLE)

bsp_wk_factor_t wk_cyclicrun[] =
{
    BSP_WK_FACTOR_INTDCUTDI
};

bsp_wk_factor_cfg_t wk_factor =
{
    .wk_run                     = NULL,
    .num_of_wk_run_factor       = 0U,
    .wk_cyclicrun               = wk_cyclicrun,
    .num_of_wk_cyclicrun_factor = sizeof(wk_cyclicrun) / sizeof(wk_cyclicrun[0])
};
 #else
bsp_wk_factor_t wk_run[] =
{
    BSP_WK_FACTOR_INTDCUTDI
};

bsp_wk_factor_cfg_t wk_factor =
{
    .wk_run                     = wk_run,
    .num_of_wk_run_factor       = sizeof(wk_run) / sizeof(wk_run[0]),
    .wk_cyclicrun               = NULL,
    .num_of_wk_cyclicrun_factor = 0U
};
 #endif

 #if (BSP_MCU_GROUP_RH850U2Ax)
  #define FCLACTL0_INTP_0           *((volatile uint8_t *) 0xFFED4700U)
  #define INTP0_DETECTION_SELECT    0x01U // Rising edge detection
 #endif
void bsp_deepstop_example (void)
{
    bsp_reset_t     reset_flag = R_BSP_McuResetGetFlags();
    bsp_wk_factor_t wk_src     = R_BSP_WakeUpFactorGetAndClear();
    if (BSP_RESET_DEEPSTOP != reset_flag)
    {
        /* TEST CASE 1: DeepStop with wake up source is Debugger */
        char              tx_buff[] = "DeepStop: Enter DeepStop Mode with wakeup factor is Debugger.\r\n";
        volatile uint32_t timeout   = 0xFFFFU;

        /* Clear reset flag */
        R_BSP_McuResetClearFlags();

        /* Open UART channel 2 */
        assert(FSP_SUCCESS == R_RLIN3_UART_Open(&g_uart2_ctrl, &g_uart2_cfg));
        assert(FSP_SUCCESS == R_RLIN3_UART_CallbackSet(&g_uart2_ctrl, uart2_callback, NULL, NULL));

        g_transfer_completed = 0;
        assert(FSP_SUCCESS == R_RLIN3_UART_Write(&g_uart2_ctrl, (uint8_t *) tx_buff, sizeof(tx_buff)));

        /** Wait for a transmit event. */
        while ((0U == g_transfer_completed) && timeout)
        {
            timeout--;
            R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);
        }

        assert(1U == g_transfer_completed);

        /* Close UART channel 2 */
        assert(FSP_SUCCESS == R_RLIN3_UART_Close(&g_uart2_ctrl));
        R_IOPORT_Close(&g_ioport_ctrl);

        /* After finishing this function. Wait for 1 seconds for MCU to enter DeepStop.
         * Then suspend debug or toggle breakpoint to wake-up the MCU */
        R_BSP_WakeupFactorClearAndSet(wk_factor);
        R_BSP_ModuleStandbyDisableAll();
        R_BSP_McuStandbyModeSet(BSP_MCU_STANDBY_MODE_DEEPSTOP);
        while (1)
        {
            ;
        }
    }
    else if ((BSP_RESET_DEEPSTOP == reset_flag) && (BSP_WK_FACTOR_INTDCUTDI == wk_src))
    {
        /* TEST CASE 2: DeepStop with wake up source is IRQ0 */
        char tx_buff[] =
            "DeepStop: WakeUp From Debugger\r\nDeepStop: Enter DeepStop Mode with wakeup factor is IRQ0.\r\n";
        volatile uint32_t timeout = 0xFFFFU;
        R_BSP_SetIOBufferHold(BSP_IO_HOLD_CLEAR_ALL);

        /* Clear reset flag */
        R_BSP_McuResetClearFlags();

        /* Open UART channel 2 */
        assert(FSP_SUCCESS == R_RLIN3_UART_Open(&g_uart2_ctrl, &g_uart2_cfg));
        assert(FSP_SUCCESS == R_RLIN3_UART_CallbackSet(&g_uart2_ctrl, uart2_callback, NULL, NULL));

        g_transfer_completed = 0;
        assert(FSP_SUCCESS == R_RLIN3_UART_Write(&g_uart2_ctrl, (uint8_t *) tx_buff, sizeof(tx_buff)));

        /** Wait for a transmit event. */
        while ((0U == g_transfer_completed) && timeout)
        {
            timeout--;
            R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);
        }

        assert(1U == g_transfer_completed);

        /* Close UART channel 2 */
        assert(FSP_SUCCESS == R_RLIN3_UART_Close(&g_uart2_ctrl));

        /* Open External Interrupt channel 0 */
        assert(FSP_SUCCESS == R_ICU_ExternalIrqOpen(&g_external_irq_ctrl, &g_external_irq_cfg));
        assert(FSP_SUCCESS == R_ICU_ExternalIrqEnable(&g_external_irq_ctrl));
 #if (BSP_MCU_GROUP_RH850U2Ax)

        /* Enable rising edge detection for U2Ax */
        FCLACTL0_INTP_0 = INTP0_DETECTION_SELECT;
 #endif

        bsp_wk_factor_t wk_run_local[] =
        {
 #if (BSP_MCU_GROUP_RH850U2Ax)
            BSP_WK_FACTOR_INTP0
 #else
            BSP_WK_FACTOR_IRQ0
 #endif
        };
        wk_factor.wk_run                     = wk_run_local;
        wk_factor.num_of_wk_run_factor       = 1U;
        wk_factor.wk_cyclicrun               = NULL;
        wk_factor.num_of_wk_cyclicrun_factor = 0U;
        R_BSP_WakeupFactorClearAndSet(wk_factor);
        R_BSP_ModuleStandbyDisableAll();
        R_BSP_McuStandbyModeSet(BSP_MCU_STANDBY_MODE_DEEPSTOP);

        while (1)
        {
            ;
        }
    }
    else if ((BSP_RESET_DEEPSTOP == reset_flag) &&
 #if (BSP_MCU_GROUP_RH850U2Ax)
             (BSP_WK_FACTOR_INTP0 == wk_src)
 #else
             (BSP_WK_FACTOR_IRQ0 == wk_src)
 #endif
             )
    {
        /* End test case for DeepStop Mode */
        char              tx_buff[] = "DeepStop: WakeUp From IRQ \r\nDeepStop: End DeepStop Mode test case.\r\n";
        volatile uint32_t timeout   = 0xFFFFU;
        R_BSP_SetIOBufferHold(BSP_IO_HOLD_CLEAR_ALL);

        /* Clear reset flag */
        R_BSP_McuResetClearFlags();

        /* Open UART channel 2 */
        assert(FSP_SUCCESS == R_RLIN3_UART_Open(&g_uart2_ctrl, &g_uart2_cfg));
        assert(FSP_SUCCESS == R_RLIN3_UART_CallbackSet(&g_uart2_ctrl, uart2_callback, NULL, NULL));

        g_transfer_completed = 0;
        assert(FSP_SUCCESS == R_RLIN3_UART_Write(&g_uart2_ctrl, (uint8_t *) tx_buff, sizeof(tx_buff)));

        /** Wait for a transmit event. */
        while ((0U == g_transfer_completed) && timeout)
        {
            timeout--;
            R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);
        }

        assert(1U == g_transfer_completed);

        /* Close UART channel 2 */
        assert(FSP_SUCCESS == R_RLIN3_UART_Close(&g_uart2_ctrl));
    }
}

//! [BSP-Module-Deepstop]

#endif

//! [BSP-MPU]

/* MPU */
#define BSP_MPU_CODE_FLASH_AREA           0
#define BSP_MPU_LOCAL_RAM_0_AREA          1
#define BSP_MPU_CLUSTER_RAM_0_AREA        2
#define BSP_MPU_PERIPHERAL_AREA           3
#define BSP_MPU_LOCAL_RAM_SELF_AREA       4
#define BSP_MPU_PERMISSION_ENABLE         (1U)
#define BSP_MPU_PERMISSION_DISABLE        (0U)
#define BSP_MPU_PERIPHERAL_REGION_SIZE    (0xDD4000U)

#define ROOT_FUNCTION(x)    (((cos(x)) + 2.0) / 3.0)
#define MAX_ITERATION                     (255)
#define ROOT_CONVERGENCE_THRESHOLD        (0.00000001)

static bsp_mpu_region_t mpu_regions_testing[] =
{
    [BSP_MPU_CODE_FLASH_AREA] =
    {
    .name                  = "CODE FLASH",
    .start_address         = CODE_FLASH_START,
    .size                  = CODE_FLASH_LENGTH,
    .region_attr.attribute = BSP_MPU_WG_EN | BSP_MPU_RG_EN | BSP_MPU_REGION_ENABLE | BSP_MPU_SX_EN | BSP_MPU_SR_EN |
                             BSP_MPU_UX_EN | BSP_MPU_UR_EN,
    .no_of_region          = BSP_MPU_CODE_FLASH_AREA
    },
    [BSP_MPU_LOCAL_RAM_0_AREA] =
    {
    .name                  = "LOCAL RAM 0",
    .start_address         = LOCAL_RAM_CPU0_START,
    .size                  = LOCAL_RAM_CPU0_LENGTH,
    .region_attr.attribute = BSP_MPU_WG_EN | BSP_MPU_RG_EN | BSP_MPU_REGION_ENABLE | BSP_MPU_SW_EN | BSP_MPU_SR_EN |
                             BSP_MPU_UW_EN | BSP_MPU_UR_EN,
    .no_of_region          = BSP_MPU_LOCAL_RAM_0_AREA
    },
    [BSP_MPU_CLUSTER_RAM_0_AREA] =
    {
    .name                  = "CLUSTER RAM 0",
    .start_address         = CLUSTER_RAM_0_START,
    .size                  = CLUSTER_RAM_0_LENGTH,
    .region_attr.attribute = BSP_MPU_WG_EN | BSP_MPU_RG_EN | BSP_MPU_REGION_ENABLE | BSP_MPU_SW_EN | BSP_MPU_SR_EN |
                             BSP_MPU_UW_EN | BSP_MPU_UR_EN,
    .no_of_region          = BSP_MPU_CLUSTER_RAM_0_AREA
    },
    [BSP_MPU_PERIPHERAL_AREA] =
    {
    .name                  = "PERIPHERAL",
    .start_address         = DATA_FLASH_DATA_AREA_START,
    .size                  = BSP_MPU_PERIPHERAL_REGION_SIZE,
    .region_attr.attribute = BSP_MPU_WG_EN | BSP_MPU_RG_EN | BSP_MPU_REGION_ENABLE | BSP_MPU_SW_EN | BSP_MPU_SR_EN |
                             BSP_MPU_UW_EN | BSP_MPU_UR_EN,
    .no_of_region          = BSP_MPU_PERIPHERAL_AREA
    },
    [BSP_MPU_LOCAL_RAM_SELF_AREA] =
    {
    .name          = "LOCAL RAM SELF",
    .start_address = LOCAL_RAM_SELF_START,
    .size          = LOCAL_RAM_SELF_LENGTH,

    /* Note: write-global, read-global and supervisor-execute are intentionally left disabled */
    .region_attr.attribute = BSP_MPU_WMPID_VALUE(1U) | BSP_MPU_RMPID_VALUE(1U) |
                             BSP_MPU_REGION_ENABLE | BSP_MPU_SR_EN | BSP_MPU_UW_EN | BSP_MPU_UR_EN,
    .no_of_region          = BSP_MPU_LOCAL_RAM_SELF_AREA
    },
};

static bsp_mpu_config_t mpu_config_testing =
{
    .mpu_region     = mpu_regions_testing,
    .num_of_regions = sizeof(mpu_regions_testing) / sizeof(mpu_regions_testing[0])
};

static float x[MAX_ITERATION], e = 100.0;

static bsp_mpu_region_t g_region;

#if defined(__CCRH__)
 #pragma inline_asm ts_start
static void ts_start (void)
{
    stsr 2, r6, 11
    andi 0, r6, r6
    ori  1, r6, r6
    ldsr r6, 2, 11
}

 #pragma inline_asm ts_stop
static void ts_stop (void)
{
    mov  0, r6
    ldsr r6, 2, 11
}

#elif defined(__ghs__) || defined(__GNUC__) || defined(__ICCRH850__)
__STATIC_INLINE void ts_start (void)
{
    __asm__ volatile (
      "stsr 2, r6, 11       \n"
      "andi 0, r6, r6       \n"
      "ori  1, r6, r6       \n"
      "ldsr r6, 2, 11       \n"
      : : : "r6"
    );
}

__STATIC_INLINE void ts_stop (void)
{
    __asm__ volatile (
      "mov 0, r6            \n"
      "ldsr r6, 2, 11       \n"
      : : : "r6"
    );
}

#endif

#if defined(__CCRH__)

/* Read the upper 32 bits of the Time Stamp Counter */
 #pragma inline_asm read_ts_high
static uint32_t read_ts_high (void)
{
    stsr 1, r10, 11
}

#elif defined(__ghs__) || defined(__GNUC__) || defined(__ICCRH850__)

/* Read the upper 32 bits of the Time Stamp Counter */
__STATIC_INLINE uint32_t read_ts_high (void)
{
    uint32_t tsHigh;

    __asm__ volatile (
        "stsr 1, %0, 11       \n"
        : "=&r"(tsHigh)
        :
        : "memory"
    );

    return tsHigh;
}

#endif

#if defined(__CCRH__)

/* Read the lower 32 bits of the Time Stamp Counter */
 #pragma inline_asm read_ts_low
static uint32_t read_ts_low (void)
{
    stsr 0, r10, 11
}

#elif defined(__ghs__) || defined(__GNUC__) || defined(__ICCRH850__)
__STATIC_INLINE uint32_t read_ts_low (void)
{
    uint32_t tsLow;

    __asm__ volatile (
        "stsr 0, %0, 11       \n"
        : "=&r"(tsLow)
        :
        : "memory"
    );

    return tsLow;
}

#endif

static inline uint64_t read_tsc_64 (void)
{
    uint32_t high1, low, high2;
    do
    {
        high1 = read_ts_high();
        low   = read_ts_low();
        high2 = read_ts_high();
    } while (high1 != high2);

    return ((uint64_t) high2 << 32) | (uint64_t) low;
}

static float bsp_mpu_math_example (void)
{
    uint8_t j = 0;

    /* find the root of (cosx+2)/3 */
    e    = 100.0;
    x[0] = 1;
    j    = 0;
    while ((ROOT_CONVERGENCE_THRESHOLD < e) && ((MAX_ITERATION - 1) > j))
    {
        x[j + 1] = (float) ROOT_FUNCTION(x[j]);
        e        = x[j + 1] - x[j];
        e        = (float) fabs(e);
        j++;
    }

    return x[j];
}

void bsp_mpu_example (void)
{
    uint32_t attr_value;
    uint32_t attr_get;
    bsp_mpu_mem_check_status_t check_result;
    uint8_t        region_count;
    uint64_t       ticks_measured_no_cache;
    uint64_t       ticks_measured_cache;
    uint64_t       timestamp_start;
    uint64_t       timestamp_end;
    volatile float math_ccache_off = 0UL;
    volatile float math_ccache_on  = 0UL;

    /*
     * RESULT:
     +----+--------+--------------------------------------------+-------------------+
     | No | Device |                                            |Performance Result |
     +----+--------+--------------------------------------------+-------------------+
     | 1  |  U2Ax  | bsp_mpu_math_example() with Cache disabled | 1273260 ticks     |
     |    |        | bsp_mpu_math_example() with Cache enabled  | 397840 ticks      |
     +----+--------+--------------------------------------------+-------------------+
     | 2  |  U2Bx  | bsp_mpu_math_example() with Cache disabled | 1272494 ticks     |
     |    |        | bsp_mpu_math_example() with Cache enabled  | 398888 ticks      |
     +----+--------+--------------------------------------------+-------------------+
     | 3  |  U2Cx  | bsp_mpu_math_example() with Cache disabled | 1313522 ticks     |
     |    |        | bsp_mpu_math_example() with Cache enabled  | 676740 ticks      |
     +----+--------+--------------------------------------------+-------------------+
     *//* Perform bsp_mpu_math_example function without Instruction cache */
    R_BSP_InstructionCacheDisable();
    ts_start();

    /* Measure execution time */
    timestamp_start = read_tsc_64();

    /* Execute test function  */
    math_ccache_off = bsp_mpu_math_example();
    timestamp_end   = read_tsc_64();
    ts_stop();
    ticks_measured_no_cache = (timestamp_end - timestamp_start);

    /* Perform bsp_mpu_math_example function with Instruction cache */
    R_BSP_InstructionCacheEnable();
    ts_start();

    /* Measure execution time */
    timestamp_start = read_tsc_64();

    /* Execute test function  */
    math_ccache_on = bsp_mpu_math_example();
    timestamp_end  = read_tsc_64();
    ts_stop();
    ticks_measured_cache = (timestamp_end - timestamp_start);

    /* Compare results */
    assert(ticks_measured_cache < ticks_measured_no_cache);
    FSP_PARAMETER_NOT_USED(math_ccache_on);
    FSP_PARAMETER_NOT_USED(math_ccache_off);

    /* Disable current MPU config */
    R_BSP_MPUDisable();

    /* Set MPID0 = 0 */
    R_BSP_MPUSetMPIDx(0, 0);

    /* Enable MPU with testing config */
    assert(FSP_SUCCESS == R_BSP_MPUEnable(&mpu_config_testing));

    /* Get number of  enabled regions */
    region_count = R_BSP_MPURegionCountGet();
    assert(mpu_config_testing.num_of_regions == region_count);

    /* Perform Memory Protection Check feature */
    R_BSP_MPUExecuteMemProtectionCheck(0, LOCAL_RAM_SELF_START, 0x10, &check_result);
    assert(BSP_MPU_PERMISSION_ENABLE == check_result.mpu_status.mem_check_status_b.user_read_enable);
    assert(BSP_MPU_PERMISSION_ENABLE == check_result.mpu_status.mem_check_status_b.user_write_enable);
    assert(BSP_MPU_PERMISSION_DISABLE == check_result.mpu_status.mem_check_status_b.user_execute_enable);
    assert(BSP_MPU_PERMISSION_ENABLE == check_result.mpu_status.mem_check_status_b.supervisor_read_enable);
    assert(BSP_MPU_PERMISSION_DISABLE == check_result.mpu_status.mem_check_status_b.supervisor_write_enable);
    assert(BSP_MPU_PERMISSION_DISABLE == check_result.mpu_status.mem_check_status_b.supervisor_execute_enable);

    /* Disable LOCAL_RAM_SELF region and check Memory Protection */
    assert(FSP_SUCCESS == R_BSP_MPURegionDisable(&mpu_regions_testing[BSP_MPU_LOCAL_RAM_SELF_AREA]));
    R_BSP_MPUExecuteMemProtectionCheck(0, LOCAL_RAM_SELF_START, 0x10, &check_result);
    assert(BSP_MPU_PERMISSION_DISABLE == check_result.mpu_status.mem_check_status_b.user_read_enable);
    assert(BSP_MPU_PERMISSION_DISABLE == check_result.mpu_status.mem_check_status_b.user_write_enable);
    assert(BSP_MPU_PERMISSION_DISABLE == check_result.mpu_status.mem_check_status_b.user_execute_enable);
    assert(BSP_MPU_PERMISSION_DISABLE == check_result.mpu_status.mem_check_status_b.supervisor_read_enable);
    assert(BSP_MPU_PERMISSION_DISABLE == check_result.mpu_status.mem_check_status_b.supervisor_write_enable);
    assert(BSP_MPU_PERMISSION_DISABLE == check_result.mpu_status.mem_check_status_b.supervisor_execute_enable);

    /* Enable LOCAL_RAM_SELF region again and check whether the access is restored */
    assert(FSP_SUCCESS == R_BSP_MPURegionEnable(&mpu_regions_testing[BSP_MPU_LOCAL_RAM_SELF_AREA]));
    R_BSP_MPUExecuteMemProtectionCheck(0, LOCAL_RAM_SELF_START, 0x10, &check_result);
    assert(BSP_MPU_PERMISSION_ENABLE == check_result.mpu_status.mem_check_status_b.user_read_enable);
    assert(BSP_MPU_PERMISSION_ENABLE == check_result.mpu_status.mem_check_status_b.user_write_enable);
    assert(BSP_MPU_PERMISSION_DISABLE == check_result.mpu_status.mem_check_status_b.user_execute_enable);
    assert(BSP_MPU_PERMISSION_ENABLE == check_result.mpu_status.mem_check_status_b.supervisor_read_enable);
    assert(BSP_MPU_PERMISSION_DISABLE == check_result.mpu_status.mem_check_status_b.supervisor_write_enable);
    assert(BSP_MPU_PERMISSION_DISABLE == check_result.mpu_status.mem_check_status_b.supervisor_execute_enable);

    /* Set new attribute for LOCAL_RAM_SELF region */
    attr_value = BSP_MPU_WG_EN | BSP_MPU_RG_EN | BSP_MPU_SW_EN | BSP_MPU_SR_EN | BSP_MPU_UW_EN | BSP_MPU_UR_EN;
    mpu_regions_testing[BSP_MPU_LOCAL_RAM_SELF_AREA].region_attr.attribute = attr_value;
    assert(FSP_SUCCESS == R_BSP_MPURegionSet(&mpu_regions_testing[BSP_MPU_LOCAL_RAM_SELF_AREA]));
    assert(FSP_SUCCESS == R_BSP_MPURegionEnable(&mpu_regions_testing[BSP_MPU_LOCAL_RAM_SELF_AREA]));

    /* Get LOCAL_RAM_SELF region's setting */
    assert(FSP_SUCCESS == R_BSP_MPURegionGet(&g_region, BSP_MPU_LOCAL_RAM_SELF_AREA));
    assert(LOCAL_RAM_SELF_START == g_region.start_address);
    assert(LOCAL_RAM_SELF_LENGTH == g_region.size);
    attr_value |= BSP_MPU_REGION_ENABLE;
    attr_get    = g_region.region_attr.attribute;
    assert(attr_value == attr_get);
    assert(BSP_MPU_LOCAL_RAM_SELF_AREA == g_region.no_of_region);

    /* Disable current MPU config */
    R_BSP_MPUDisable();

    /* Check whether the access is restored */
    R_BSP_MPUExecuteMemProtectionCheck(0, LOCAL_RAM_SELF_START, 0x10, &check_result);
    assert(BSP_MPU_PERMISSION_ENABLE == check_result.mpu_status.mem_check_status_b.user_read_enable);
    assert(BSP_MPU_PERMISSION_ENABLE == check_result.mpu_status.mem_check_status_b.user_write_enable);
    assert(BSP_MPU_PERMISSION_ENABLE == check_result.mpu_status.mem_check_status_b.user_execute_enable);
    assert(BSP_MPU_PERMISSION_ENABLE == check_result.mpu_status.mem_check_status_b.supervisor_read_enable);
    assert(BSP_MPU_PERMISSION_ENABLE == check_result.mpu_status.mem_check_status_b.supervisor_write_enable);
    assert(BSP_MPU_PERMISSION_ENABLE == check_result.mpu_status.mem_check_status_b.supervisor_execute_enable);

    /* Enable MPU again */
    assert(FSP_SUCCESS == R_BSP_MPUEnable(&mpu_config_testing));

    /* Check whether the access is the same as the config */
    R_BSP_MPUExecuteMemProtectionCheck(0, LOCAL_RAM_SELF_START, 0x10, &check_result);
    assert(BSP_MPU_PERMISSION_ENABLE == check_result.mpu_status.mem_check_status_b.user_read_enable);
    assert(BSP_MPU_PERMISSION_ENABLE == check_result.mpu_status.mem_check_status_b.user_write_enable);
    assert(BSP_MPU_PERMISSION_DISABLE == check_result.mpu_status.mem_check_status_b.user_execute_enable);
    assert(BSP_MPU_PERMISSION_ENABLE == check_result.mpu_status.mem_check_status_b.supervisor_read_enable);
    assert(BSP_MPU_PERMISSION_ENABLE == check_result.mpu_status.mem_check_status_b.supervisor_write_enable);
    assert(BSP_MPU_PERMISSION_DISABLE == check_result.mpu_status.mem_check_status_b.supervisor_execute_enable);

    /* Enable read / write permission for SPID specified in MPID0 register */
    attr_value = BSP_MPU_WMPID_VALUE(1) | BSP_MPU_RMPID_VALUE(1) | BSP_MPU_SW_EN | BSP_MPU_SR_EN | BSP_MPU_UW_EN |
                 BSP_MPU_UR_EN | BSP_MPU_REGION_ENABLE;
    mpu_regions_testing[BSP_MPU_LOCAL_RAM_SELF_AREA].region_attr.attribute = attr_value;

    /* Set value for MPID0 register = 0 (0 is SPID default value for CPU0) */
    R_BSP_MPUSetMPIDx(0, 0);
    assert(FSP_SUCCESS == R_BSP_MPURegionSet(&mpu_regions_testing[BSP_MPU_LOCAL_RAM_SELF_AREA]));

    R_BSP_MPUExecuteMemProtectionCheck(0, LOCAL_RAM_SELF_START, 0x10, &check_result);
    assert(BSP_MPU_PERMISSION_ENABLE == check_result.mpu_status.mem_check_status_b.user_read_enable);
    assert(BSP_MPU_PERMISSION_ENABLE == check_result.mpu_status.mem_check_status_b.user_write_enable);
    assert(BSP_MPU_PERMISSION_DISABLE == check_result.mpu_status.mem_check_status_b.user_execute_enable);
    assert(BSP_MPU_PERMISSION_ENABLE == check_result.mpu_status.mem_check_status_b.supervisor_read_enable);
    assert(BSP_MPU_PERMISSION_ENABLE == check_result.mpu_status.mem_check_status_b.supervisor_write_enable);
    assert(BSP_MPU_PERMISSION_DISABLE == check_result.mpu_status.mem_check_status_b.supervisor_execute_enable);

    /* Set value for MPID0 register = 1 */
    R_BSP_MPUSetMPIDx(0, 1);

    /* The access will be disabled since the value of MPID0 is not equal the current SPID */
    R_BSP_MPUExecuteMemProtectionCheck(0, LOCAL_RAM_SELF_START, 0x10, &check_result);
    assert(BSP_MPU_PERMISSION_DISABLE == check_result.mpu_status.mem_check_status_b.user_read_enable);
    assert(BSP_MPU_PERMISSION_DISABLE == check_result.mpu_status.mem_check_status_b.user_write_enable);
    assert(BSP_MPU_PERMISSION_DISABLE == check_result.mpu_status.mem_check_status_b.user_execute_enable);
    assert(BSP_MPU_PERMISSION_DISABLE == check_result.mpu_status.mem_check_status_b.supervisor_read_enable);
    assert(BSP_MPU_PERMISSION_DISABLE == check_result.mpu_status.mem_check_status_b.supervisor_write_enable);
    assert(BSP_MPU_PERMISSION_DISABLE == check_result.mpu_status.mem_check_status_b.supervisor_execute_enable);

    /* Enable read / write permission for SPID specified in MPID1 register */
    attr_value = BSP_MPU_WMPID_VALUE(2) | BSP_MPU_RMPID_VALUE(2) | BSP_MPU_SW_EN | BSP_MPU_SR_EN | BSP_MPU_UW_EN |
                 BSP_MPU_UR_EN | BSP_MPU_REGION_ENABLE;
    mpu_regions_testing[BSP_MPU_LOCAL_RAM_SELF_AREA].region_attr.attribute = attr_value;

    /* Set value for MPID1 register = 0 */
    R_BSP_MPUSetMPIDx(1, 0);
    assert(FSP_SUCCESS == R_BSP_MPURegionSet(&mpu_regions_testing[BSP_MPU_LOCAL_RAM_SELF_AREA]));

    /* Now CPU can access this region again since the value MPID1 register = SPID */
    R_BSP_MPUExecuteMemProtectionCheck(0, LOCAL_RAM_SELF_START, 0x10, &check_result);
    assert(BSP_MPU_PERMISSION_ENABLE == check_result.mpu_status.mem_check_status_b.user_read_enable);
    assert(BSP_MPU_PERMISSION_ENABLE == check_result.mpu_status.mem_check_status_b.user_write_enable);
    assert(BSP_MPU_PERMISSION_DISABLE == check_result.mpu_status.mem_check_status_b.user_execute_enable);
    assert(BSP_MPU_PERMISSION_ENABLE == check_result.mpu_status.mem_check_status_b.supervisor_read_enable);
    assert(BSP_MPU_PERMISSION_ENABLE == check_result.mpu_status.mem_check_status_b.supervisor_write_enable);
    assert(BSP_MPU_PERMISSION_DISABLE == check_result.mpu_status.mem_check_status_b.supervisor_execute_enable);
}

static bsp_mpu_region_t mpu_regions_testing_exception[] =
{
    [0] =
    {
    .name                  = "CODE FLASH",
    .start_address         = CODE_FLASH_START,
    .size                  = CODE_FLASH_LENGTH,
    .region_attr.attribute = BSP_MPU_WG_EN | BSP_MPU_RG_EN | BSP_MPU_REGION_ENABLE | BSP_MPU_SX_EN | BSP_MPU_SR_EN |
                             BSP_MPU_UX_EN | BSP_MPU_UR_EN,
    .no_of_region          = 0
    },
    [1] =
    {
    .name                  = "LOCAL RAM 0",
    .start_address         = LOCAL_RAM_CPU0_START,
    .size                  = LOCAL_RAM_CPU0_LENGTH,
    .region_attr.attribute = BSP_MPU_WG_EN | BSP_MPU_RG_EN | BSP_MPU_REGION_ENABLE | BSP_MPU_SW_EN | BSP_MPU_SR_EN |
                             BSP_MPU_UW_EN | BSP_MPU_UR_EN,
    .no_of_region          = 1
    },
    [2] =
    {
    .name                  = "CLUSTER RAM 0",
    .start_address         = CLUSTER_RAM_0_START,
    .size                  = CLUSTER_RAM_0_LENGTH,
    .region_attr.attribute = BSP_MPU_WG_EN | BSP_MPU_RG_EN | BSP_MPU_REGION_ENABLE | BSP_MPU_SW_EN | BSP_MPU_SR_EN |
                             BSP_MPU_UW_EN | BSP_MPU_UR_EN,
    .no_of_region          = 2
    },
    [3] =
    {
    .name                  = "LOCAL RAM SELF 0",
    .start_address         = LOCAL_RAM_SELF_START,
    .size                  = 0x100,
    .region_attr.attribute = BSP_MPU_WG_EN | BSP_MPU_RG_EN |
                             BSP_MPU_REGION_ENABLE | BSP_MPU_SW_EN | BSP_MPU_SR_EN | BSP_MPU_UW_EN | BSP_MPU_UR_EN,
    .no_of_region          = 3
    },
    [4] =
    {
    .name                  = "LOCAL RAM SELF 1",
    .start_address         = LOCAL_RAM_SELF_START,
    .size                  = 0x200,
    .region_attr.attribute = BSP_MPU_WG_EN | BSP_MPU_RG_EN |
                             BSP_MPU_REGION_ENABLE | BSP_MPU_SW_EN | BSP_MPU_SR_EN | BSP_MPU_UW_EN | BSP_MPU_UR_EN,
    .no_of_region          = 4
    },
    [5] =
    {
    .name                  = "LOCAL RAM SELF 2",
    .start_address         = LOCAL_RAM_SELF_START + 0x100,
    .size                  = 0x200,
    .region_attr.attribute = BSP_MPU_WG_EN | BSP_MPU_RG_EN |
                             BSP_MPU_REGION_ENABLE | BSP_MPU_SW_EN | BSP_MPU_SR_EN | BSP_MPU_UW_EN | BSP_MPU_UR_EN,
    .no_of_region          = 5
    },
    [6] =
    {
    .name                  = "PERIPHERAL",
    .start_address         = DATA_FLASH_DATA_AREA_START,
    .size                  = BSP_MPU_PERIPHERAL_REGION_SIZE,
    .region_attr.attribute = BSP_MPU_WG_EN | BSP_MPU_RG_EN | BSP_MPU_REGION_ENABLE | BSP_MPU_SW_EN | BSP_MPU_SR_EN |
                             BSP_MPU_UW_EN | BSP_MPU_UR_EN,
    .no_of_region          = 6
    },
};

static bsp_mpu_config_t mpu_config_testing_exception =
{
    .mpu_region     = mpu_regions_testing_exception,
    .num_of_regions = sizeof(mpu_regions_testing_exception) / sizeof(mpu_regions_testing_exception[0])
};

void bsp_mpu_example_exception (void)
{
    uint8_t value;

    /* Disable current MPU config */
    R_BSP_MPUDisable();

    /* Set MPID0 = 0 */
    R_BSP_MPUSetMPIDx(0, 0);

    /* Enable MPU with testing config */
    assert(FSP_SUCCESS == R_BSP_MPUEnable(&mpu_config_testing_exception));

    /* Perform read / write for local ram self */
    *((volatile uint32_t *) mpu_regions_testing_exception[3].start_address) = 0xAA;
    value = *((volatile uint32_t *) mpu_regions_testing_exception[3].start_address);
    assert(0xAA == value);
    *((volatile uint32_t *) mpu_regions_testing_exception[4].start_address) = 0xBB;
    value = *((volatile uint32_t *) mpu_regions_testing_exception[4].start_address);
    assert(0xBB == value);
    *((volatile uint32_t *) mpu_regions_testing_exception[5].start_address) = 0xCC;
    value = *((volatile uint32_t *) mpu_regions_testing_exception[5].start_address);
    assert(0xCC == value);

    assert(FSP_SUCCESS == R_BSP_MPURegionDisable(&mpu_regions_testing_exception[3]));

    /* Region 3 still has read / write permission since it's protected by Region 4's attribute */
    *((volatile uint32_t *) mpu_regions_testing_exception[3].start_address) = 0xAA;
    value = *((volatile uint32_t *) mpu_regions_testing_exception[3].start_address);
    assert(0xAA == value);
    *((volatile uint32_t *) mpu_regions_testing_exception[4].start_address) = 0xBB;
    value = *((volatile uint32_t *) mpu_regions_testing_exception[4].start_address);
    assert(0xBB == value);
    *((volatile uint32_t *) mpu_regions_testing_exception[5].start_address) = 0xCC;
    value = *((volatile uint32_t *) mpu_regions_testing_exception[5].start_address);
    assert(0xCC == value);

    assert(FSP_SUCCESS == R_BSP_MPURegionDisable(&mpu_regions_testing_exception[4]));

    /* Still can read / write to Region 5 */
    *((volatile uint32_t *) mpu_regions_testing_exception[5].start_address) = 0xCC;
    value = *((volatile uint32_t *) mpu_regions_testing_exception[5].start_address);
    assert(0xCC == value);

    /* But will raise exception when read / write to Region 3 and 4 */
    /* These lines below will trigger MIP/MDP exception */

    // *((volatile uint32_t *)mpu_regions_testing_exception[3].start_address) = 0xAA;
    // value = *((volatile uint32_t *)mpu_regions_testing_exception[3].start_address);
    // *((volatile uint32_t *)mpu_regions_testing_exception[4].start_address) = 0xBB;
    // value = *((volatile uint32_t *)mpu_regions_testing_exception[4].start_address);

    assert(FSP_SUCCESS == R_BSP_MPURegionEnable(&mpu_regions_testing_exception[4]));
    assert(FSP_SUCCESS == R_BSP_MPURegionDisable(&mpu_regions_testing_exception[5]));
    *((volatile uint32_t *) mpu_regions_testing_exception[3].start_address) = 0xAA;
    value = *((volatile uint32_t *) mpu_regions_testing_exception[3].start_address);
    assert(0xAA == value);
    *((volatile uint32_t *) mpu_regions_testing_exception[4].start_address) = 0xBB;
    value = *((volatile uint32_t *) mpu_regions_testing_exception[4].start_address);
    assert(0xBB == value);

    /* Still can read / write to Region 5 since Region 4 overlap first half of region 5*/
    *((volatile uint32_t *) mpu_regions_testing_exception[5].start_address) = 0xCC;
    value = *((volatile uint32_t *) mpu_regions_testing_exception[5].start_address);
    assert(0xCC == value);

    /* Disable current MPU config */
    R_BSP_MPUDisable();
}

//! [BSP-MPU]

//! [BSP-SpinLock]

void bsp_access_shared_resource_example(void);

/* MEV instance for Resource A:
 * Can reference the BSP MEV table or use a fixed MEV address.
 */
#if (BSP_CFG_MEV_SIZE_BYTES > 0)

/* Option 1: Using BSP-generated MEV table */
 #define MEV_A_BASE_ADDR    (&g_mev_address[0])
#endif

/* or - required when two separate projects must synchronize across two cores */

/* Option 2: Using a fixed MEV address */
#define MEV_B_BASE_ADDR    ((uint32_t *) 0xFE000004UL)

/* Note: 0xFE000004UL is the MEV address defined in the BSP tab (appearing at
 * project creation), or an unused region in Cluster RAM reserved for MEV.
 */

void bsp_access_shared_resource_example (void)
{
#if (BSP_CFG_MEV_SIZE_BYTES > 0)

    //! [R_BSP_SpinlockGet]

    /* Acquire spinlock for Resource A.
     * If another core currently holds the lock, this API will busy-wait.
     * Once acquired, the current core has exclusive access.
     */
    R_BSP_SpinlockGet(MEV_A_BASE_ADDR);

    //! [R_BSP_SpinlockGet]

    /* ----------------------------
     * Critical section begins here
     * ----------------------------
     * Any shared resource operation requiring atomicity should be placed here.
     * Example operations:
     *   - Write to hardware registers
     *   - Update shared memory buffers
     *   - Modify system-wide state variables
     */                                // TODO: Perform actual shared resource operations here

    /* Disable clock supply for specific module. (RLIN3) */
    R_BSP_ModuleStandbyEnable(BSP_MODULE_STANDBY_MSR_RLIN3, 0);

    //! [R_BSP_SpinLockRelease]

    /* Release the spinlock so other cores may enter. */
    R_BSP_SpinLockRelease(MEV_A_BASE_ADDR);

    //! [R_BSP_SpinLockRelease]
#endif

    //! [R_BSP_SpinlockGet]

    /* Example of performing another protected operation */
    R_BSP_SpinlockGet(MEV_B_BASE_ADDR);

    //! [R_BSP_SpinlockGet]

    // TODO: Perform second protected access here

    /* Enable clock supply for specific module. (RLIN3) */
    R_BSP_ModuleStandbyEnable(BSP_MODULE_STANDBY_MSR_RLIN3, 0);

    //! [R_BSP_SpinLockRelease]
    R_BSP_SpinLockRelease(MEV_B_BASE_ADDR);

    //! [R_BSP_SpinLockRelease]
}

//! [BSP-SpinLock]

//! [BSP-Map-Mode]

/**
 * Example of Double Map Mode.
 * To use this example you first have to create 2 projects in e2studio. One for bank A and the other for bank B.
 * Then using OPBT13 bit 0 to switch between these banks.
 * Note : In e2studio you have to go to Debug Configuration -> Tab Startup -> Change the value of Offset
 * to the start address of the bank you want to flash the program.
 */

/* Project 1 */

/*
 * Blink Port 02 Pin 1
 */
void blinky_bankA (void)
{
    R_BSP_PinWrite(BSP_IO_PORT_P02_PIN_1, BSP_IO_LEVEL_LOW);
    R_BSP_SoftwareDelay(500, BSP_DELAY_UNITS_MILLISECONDS);
    R_BSP_PinWrite(BSP_IO_PORT_P02_PIN_1, BSP_IO_LEVEL_HIGH);
    R_BSP_SoftwareDelay(500, BSP_DELAY_UNITS_MILLISECONDS);
}

/*
 * Description:
 * If Bank A is currently valid area, when MCU is powered on, it performs switching to Double Map Mode
 * and choose Bank B as valid area.
 * After System Reset, the MCU will run program that was flashed to Bank B (Project 2)
 */
void hal_entry_bankA (void)
{
    if (BSP_RESET_POWER_ON == R_BSP_McuResetGetFlags())
    {
        bsp_opbt_status_t status;

        bsp_opbt_double_map_valid_area_select_t bank = BSP_OPBT_DOUBLE_MAP_VALID_AREA_SELECT_BANK_B;
        status = R_BSP_DoubleMapValidBankSelect(bank);
        if (BSP_OPBT_STATUS_SUCCESS != status)
        {
            while (1)
            {
                ;
            }
        }

        R_BSP_McuSoftwareSystemReset();
    }

    R_BSP_PinAccessEnable();
    R_BSP_PortWriteEnable(BSP_IO_PORT_P02);
    while (1)
    {
        blinky_bankA();
    }
}

/* Project 2 */

/*
 * Blink Port 02 Pin 2
 */
void blinky_bankB (void)
{
    R_BSP_PinWrite(BSP_IO_PORT_P02_PIN_2, BSP_IO_LEVEL_LOW);
    R_BSP_SoftwareDelay(500, BSP_DELAY_UNITS_MILLISECONDS);
    R_BSP_PinWrite(BSP_IO_PORT_P02_PIN_2, BSP_IO_LEVEL_HIGH);
    R_BSP_SoftwareDelay(500, BSP_DELAY_UNITS_MILLISECONDS);
}

/*
 * Description:
 * If Bank B is chosen as valid area, when MCU is powered on, it performs switching to Double Map Mode
 * and choose Bank A as valid area.
 * After System Reset, the MCU will run program that was flashed to Bank A (Project 1)
 */
void hal_entry_bankB (void)
{
    if (BSP_RESET_POWER_ON == R_BSP_McuResetGetFlags())
    {
        bsp_opbt_status_t status;

        bsp_opbt_double_map_valid_area_select_t bank = BSP_OPBT_DOUBLE_MAP_VALID_AREA_SELECT_BANK_A;
        status = R_BSP_DoubleMapValidBankSelect(bank);
        if (BSP_OPBT_STATUS_SUCCESS != status)
        {
            while (1)
            {
                ;
            }
        }

        R_BSP_McuSoftwareSystemReset();
    }

    R_BSP_PinAccessEnable();
    R_BSP_PortWriteEnable(BSP_IO_PORT_P02);
    while (1)
    {
        blinky_bankB();
    }
}

/**
 * Example of Single Map Mode.
 * To use this example you have to open Debug Configuration  -> Tab Startup -> Change offset to the start address of
 * the bank you want to use.
 * Note : You must change 'Vector Table Base Address' (in BSP tab -> Device Name -> Configuration Setting Area)
 * to start address of the chosen bank for appropriate operation.
 */
void hal_entry_single (void)
{
    R_BSP_PinAccessEnable();
    R_BSP_PortWriteEnable(BSP_IO_PORT_P02);
    while (1)
    {
        blinky_bankA();
    }
}

//! [BSP-Map-Mode]

#if (BSP_OPBT_API_USED_ENABLE)

//! [BSP-OPBT]

void bsp_opbt_configuration_example (void)
{
    bsp_opbt_status_t status;
    uint32_t          g_opbt_buff[BSP_OPBT_NUMBER_OF_OPBT_REGS];
    uint8_t           reg_index;

    /* Read OPBT value from the valid side */
    R_BSP_OPBTRead(g_opbt_buff, BSP_OPBT_NUMBER_OF_OPBT_REGS);

    /* Change the desired OPBT */
    g_opbt_buff[12U + BSP_OPBT_REGISTER_OFFSET] = 0x00U;

    /* Perform OPBT Programming operation */
    status = R_BSP_OPBTProgram((const uint32_t *) g_opbt_buff);

    /* Verify whether the operation was success */
    assert(BSP_OPBT_STATUS_SUCCESS == status);

    for (reg_index = 0U; (uint8_t) BSP_CONFIGURATION_AREA_NUMS > reg_index; reg_index++)
    {
        /* Check the OPBT valid side to confirm the input data was programmed correctly */
        status = R_BSP_OPBTVerify((bsp_configuration_area_t) reg_index, g_opbt_buff[reg_index]);

        /* Verify the result */
        assert(BSP_OPBT_STATUS_VERIFY_OK == status);
    }
}

//! [BSP-OPBT]

#endif

//! [BSP-QoS]
#if (BSP_FEATURE_QOS_IS_AVAILABLE)
 #define BSP_CLUSTER_RAM_0_TESTING_START                           (CLUSTER_RAM_0_START + (CLUSTER_RAM_0_LENGTH / 2U))
 #define BSP_BANDWIDTH_REGULATOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS    (10000U)
 #define BSP_BANDWIDTH_REGULATOR_PERIPHERAL_0_NUMBER_OF_ACCESS     (100U)
 #define BSP_BANDWIDTH_REGULATOR_NUMBER_OF_WRITE_OPERATION         (56789U)
 #define BSP_BANDWIDTH_REGULATOR_NUMBER_OF_READ_OPERATION          (12345U)
 #define BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS        (1000U)

bsp_bandwidth_regulator_cfg_t g_bandwidth_regulator_cfg =
{
    .mode         = BSP_BANDWIDTH_REGULATOR_MODE_INTERVAL,
    .unit         = BSP_QOS_UNIT_MB_PE0CL0,
    .period       = 1000U,
    .read_access  = 0U,
    .write_access = 0U,
};

/**
 * Expect:
 * The MCU can perform the core functions of a Bandwidth Regulator for CLUSTER RAM 0 region, such as:
 * - Throttling bus traffic in Interval or Threshold modes.
 * - Monitoring read/write access within specific memory regions.
 */
void bsp_bandwidth_regulator_example (void)
{
    uint64_t ticks_measured_no_bandwidth_regulator;
    uint64_t ticks_measured_bandwidth_regulator;
    uint64_t timestamp_start;
    uint64_t timestamp_end;
    uint16_t total_access;

    bsp_qos_unit_t unit = g_bandwidth_regulator_cfg.unit;

    /* Disable all the Bandwidth Regulator Configuration */
    R_BSP_QoSDisableAll();

    /* Test case 1: Interval mode: Enable Bandwidth Regulator in Interval mode
     * will cause the bus to be suppressed after a period of time. */
    ts_start();

    /* Measure execution time */
    timestamp_start = read_tsc_64();

    /* Perform write access without Bandwidth Regulator */
    for (uint32_t i = 0; BSP_BANDWIDTH_REGULATOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        do
        {
            *((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START) = i;
        } while (*((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START) != i);
    }

    timestamp_end = read_tsc_64();
    ts_stop();
    ticks_measured_no_bandwidth_regulator = (timestamp_end - timestamp_start);

    (void) ticks_measured_no_bandwidth_regulator;

    /* Now enable Bandwidth Regulator */
    R_BSP_QoSBandwidthRegulatorEnable(&g_bandwidth_regulator_cfg);

    ts_start();

    /* Measure execution time */
    timestamp_start = read_tsc_64();

    /* Perform write access with Bandwidth Regulator */
    for (uint32_t i = 0; BSP_BANDWIDTH_REGULATOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        do
        {
            *((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START) = i;
        } while (*((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START) != i);
    }

    timestamp_end = read_tsc_64();
    ts_stop();
    ticks_measured_bandwidth_regulator = (timestamp_end - timestamp_start);

    (void) ticks_measured_bandwidth_regulator;

    /* Verify that accessing CLUSTER RAM in Interval Mode takes more time
     * since the access operation was suppressed for 10000 cycles */
    assert(ticks_measured_bandwidth_regulator > ticks_measured_no_bandwidth_regulator);

    /* Disable Bandwidth Regulator */
    R_BSP_QoSBandwidthRegulatorDisable(unit);

    /* Test case 2: Threshold mode: Enable Bandwidth Regulator in Threshold mode
     * will cause the bus to be suppressed after a period of time. */
    g_bandwidth_regulator_cfg.mode         = BSP_BANDWIDTH_REGULATOR_MODE_THRESHOLD;
    g_bandwidth_regulator_cfg.write_access = 3U;
    g_bandwidth_regulator_cfg.period       = 100U;

    ts_start();

    /* Measure execution time */
    timestamp_start = read_tsc_64();

    /* Perform write access without Bandwidth Regulator */
    for (uint32_t i = 0; BSP_BANDWIDTH_REGULATOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        do
        {
            *((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START) = i;
        } while (*((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START) != i);
    }

    timestamp_end = read_tsc_64();
    ts_stop();
    ticks_measured_no_bandwidth_regulator = (timestamp_end - timestamp_start);

    (void) ticks_measured_no_bandwidth_regulator;

    /* Now enable Bandwidth Regulator */
    R_BSP_QoSBandwidthRegulatorEnable(&g_bandwidth_regulator_cfg);

    ts_start();

    /* Measure execution time */
    timestamp_start = read_tsc_64();

    /* Perform write access with Bandwidth Regulator */
    for (uint32_t i = 0; BSP_BANDWIDTH_REGULATOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        do
        {
            *((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START) = i;
        } while (*((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START) != i);
    }

    timestamp_end = read_tsc_64();
    ts_stop();
    ticks_measured_bandwidth_regulator = (timestamp_end - timestamp_start);

    (void) ticks_measured_bandwidth_regulator;

    /* Verify that accessing CLUSTER RAM in Threshold Mode takes more time
     * since the access operation was suppressed for 10000 cycles after every 3 access */
    assert(ticks_measured_bandwidth_regulator > ticks_measured_no_bandwidth_regulator);

    /* Disable Bandwidth Regulator */
    R_BSP_QoSBandwidthRegulatorDisable(unit);

    /* Test case 3: Count the read/write access using Bandwidth Regulator */
    g_bandwidth_regulator_cfg.mode         = BSP_BANDWIDTH_REGULATOR_MODE_INTERVAL;
    g_bandwidth_regulator_cfg.write_access = 0U;
    g_bandwidth_regulator_cfg.period       = 1000U;

    R_BSP_QoSBandwidthRegulatorEnable(&g_bandwidth_regulator_cfg);

    /* Clear CLUSTER RAM's number of access register */
    R_BSP_QoSNumberofAccessClear(unit);

    /* Count the write access */
    for (uint32_t i = 0; BSP_BANDWIDTH_REGULATOR_NUMBER_OF_WRITE_OPERATION > i; i++)
    {
        *((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START) = i;
    }

    total_access = R_BSP_QoSTotalWriteAccessGet(unit);
    assert(BSP_BANDWIDTH_REGULATOR_NUMBER_OF_WRITE_OPERATION == total_access);

    uint32_t dummy_read;

    /* Clear CLUSTER RAM's number of access register */
    R_BSP_QoSNumberofAccessClear(unit);

    /* Count the read access */
    for (uint32_t i = 0; BSP_BANDWIDTH_REGULATOR_NUMBER_OF_READ_OPERATION > i; i++)
    {
        dummy_read = *((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START);
    }

    (void) dummy_read;

    total_access = R_BSP_QoSTotalReadAccessGet(unit);

    /* The total of actual read access fluctuates since it is affected
     * by memory cache and optimization level.
     * In order to get the correct total of read access, disable cache and set
     * optimization level to default.
     */
    assert((BSP_BANDWIDTH_REGULATOR_NUMBER_OF_READ_OPERATION) <= total_access);

    R_BSP_QoSBandwidthRegulatorDisable(unit);
}

bsp_bandwidth_regulator_cfg_t g_bandwidth_regulator_ioport_cfg =
{
    .mode         = BSP_BANDWIDTH_REGULATOR_MODE_INTERVAL,
    .unit         = BSP_QOS_UNIT_VC_PE0CL0,
    .period       = 1000U,
    .read_access  = 0U,
    .write_access = 0U,
};

/**
 * Expect:
 * The MCU can perform the core functions of a Bandwidth Regulator for CPU0 Peripheral region, such as:
 * - Throttling bus traffic in Interval or Threshold modes.
 * - Monitoring read/write access within specific memory regions.
 */
void bsp_bandwidth_regulator_ioport_example (void)
{
    uint64_t ticks_measured_no_bandwidth_regulator;
    uint64_t ticks_measured_bandwidth_regulator;
    uint64_t timestamp_start;
    uint64_t timestamp_end;

    bsp_qos_unit_t unit = g_bandwidth_regulator_ioport_cfg.unit;

    /* Disable all the Bandwidth Regulator Configuration */
    R_BSP_QoSDisableAll();

    /* Enable port for Peripheral Unit testing */
    R_BSP_PinAccessEnable();

    R_BSP_PortWriteEnable(BSP_IO_PORT_P11);

    /* Test case 1: Interval mode: Enable Bandwidth Regulator in Interval mode
     * will cause the bus to be suppressed after a period of time. */
    ts_start();

    /* Measure execution time */
    timestamp_start = read_tsc_64();

    /* Perform write/read access without Bandwidth Regulator */
    for (uint32_t i = 0; BSP_BANDWIDTH_REGULATOR_PERIPHERAL_0_NUMBER_OF_ACCESS > i; i++)
    {
        do
        {
            R_BSP_PinWrite(BSP_IO_PORT_P11_PIN_0, BSP_IO_LEVEL_HIGH);
        } while (BSP_IO_LEVEL_HIGH != R_BSP_PinRead(BSP_IO_PORT_P11_PIN_0));

        do
        {
            R_BSP_PinWrite(BSP_IO_PORT_P11_PIN_0, BSP_IO_LEVEL_LOW);
        } while (BSP_IO_LEVEL_LOW != R_BSP_PinRead(BSP_IO_PORT_P11_PIN_0));
    }

    timestamp_end = read_tsc_64();
    ts_stop();
    ticks_measured_no_bandwidth_regulator = (timestamp_end - timestamp_start);

    (void) ticks_measured_no_bandwidth_regulator;

    /* Enable Bandwidth Regulator */
    R_BSP_QoSBandwidthRegulatorEnable(&g_bandwidth_regulator_ioport_cfg);

    ts_start();

    /* Measure execution time */
    timestamp_start = read_tsc_64();

    /* Perform write/read access with Bandwidth Regulator */
    for (uint32_t i = 0; BSP_BANDWIDTH_REGULATOR_PERIPHERAL_0_NUMBER_OF_ACCESS > i; i++)
    {
        do
        {
            R_BSP_PinWrite(BSP_IO_PORT_P11_PIN_0, BSP_IO_LEVEL_HIGH);
        } while (BSP_IO_LEVEL_HIGH != R_BSP_PinRead(BSP_IO_PORT_P11_PIN_0));

        do
        {
            R_BSP_PinWrite(BSP_IO_PORT_P11_PIN_0, BSP_IO_LEVEL_LOW);
        } while (BSP_IO_LEVEL_LOW != R_BSP_PinRead(BSP_IO_PORT_P11_PIN_0));
    }

    timestamp_end = read_tsc_64();
    ts_stop();
    ticks_measured_bandwidth_regulator = (timestamp_end - timestamp_start);

    (void) ticks_measured_bandwidth_regulator;

    /* Verify that accessing IOPORT in Interval Mode takes more time
     * since the access operation was suppressed for 100 cycles */
    assert(ticks_measured_bandwidth_regulator > ticks_measured_no_bandwidth_regulator);

    /* Disable Bandwidth Regulator */
    R_BSP_QoSBandwidthRegulatorDisable(unit);

    /* Test case 2: Threshold mode: Enable Bandwidth Regulator in Threshold mode
     * will cause the bus to be suppressed after a period of time. */
    g_bandwidth_regulator_ioport_cfg.mode         = BSP_BANDWIDTH_REGULATOR_MODE_THRESHOLD;
    g_bandwidth_regulator_ioport_cfg.write_access = 3U;
    g_bandwidth_regulator_ioport_cfg.period       = 1000U;

    ts_start();

    /* Measure execution time */
    timestamp_start = read_tsc_64();

    /* Perform write/read access without Bandwidth Regulator */
    for (uint32_t i = 0; BSP_BANDWIDTH_REGULATOR_PERIPHERAL_0_NUMBER_OF_ACCESS > i; i++)
    {
        do
        {
            R_BSP_PinWrite(BSP_IO_PORT_P11_PIN_0, BSP_IO_LEVEL_HIGH);
        } while (BSP_IO_LEVEL_HIGH != R_BSP_PinRead(BSP_IO_PORT_P11_PIN_0));

        do
        {
            R_BSP_PinWrite(BSP_IO_PORT_P11_PIN_0, BSP_IO_LEVEL_LOW);
        } while (BSP_IO_LEVEL_LOW != R_BSP_PinRead(BSP_IO_PORT_P11_PIN_0));
    }

    timestamp_end = read_tsc_64();
    ts_stop();
    ticks_measured_no_bandwidth_regulator = (timestamp_end - timestamp_start);

    (void) ticks_measured_no_bandwidth_regulator;

    /* Enable Bandwidth Regulator */
    R_BSP_QoSBandwidthRegulatorEnable(&g_bandwidth_regulator_ioport_cfg);

    ts_start();

    /* Measure execution time */
    timestamp_start = read_tsc_64();

    /* Perform write/read access with Bandwidth Regulator */
    for (uint32_t i = 0; BSP_BANDWIDTH_REGULATOR_PERIPHERAL_0_NUMBER_OF_ACCESS > i; i++)
    {
        do
        {
            R_BSP_PinWrite(BSP_IO_PORT_P11_PIN_0, BSP_IO_LEVEL_HIGH);
        } while (BSP_IO_LEVEL_HIGH != R_BSP_PinRead(BSP_IO_PORT_P11_PIN_0));

        do
        {
            R_BSP_PinWrite(BSP_IO_PORT_P11_PIN_0, BSP_IO_LEVEL_LOW);
        } while (BSP_IO_LEVEL_LOW != R_BSP_PinRead(BSP_IO_PORT_P11_PIN_0));
    }

    timestamp_end = read_tsc_64();
    ts_stop();
    ticks_measured_bandwidth_regulator = (timestamp_end - timestamp_start);

    (void) ticks_measured_bandwidth_regulator;

    /* Verify that accessing IOPORT in Threshold Mode takes more time
     * since the access operation was suppressed for 100 cycles after every 3 access */
    assert(ticks_measured_bandwidth_regulator > ticks_measured_no_bandwidth_regulator);

    /* Disable Bandwidth Regulator */
    R_BSP_QoSBandwidthRegulatorDisable(unit);
}

bsp_latency_monitor_cfg_t g_latency_monitor_cfg =
{
    .minimum_address_0                      = BSP_CLUSTER_RAM_0_TESTING_START,
    .maximum_address_0                      = BSP_CLUSTER_RAM_0_TESTING_START + (CLUSTER_RAM_0_LENGTH / 2U),
    .minimum_address_1                      = BSP_CLUSTER_RAM_0_TESTING_START,
    .maximum_address_1                      = BSP_CLUSTER_RAM_0_TESTING_START + (CLUSTER_RAM_0_LENGTH / 2U),
    .cycle_read_latency_threshold           = 0x1U,
    .cycle_write_latency_threshold          = 0x1U,
    .read_latency_overflow_count_threshold  = 1000U,
    .write_latency_overflow_count_threshold = 1000U,
    .channel = 0x00U,
    .spid    = 1U << BSP_QOS_CPU0_SPID_DEFAULT_VALUE,
        .interrupt_port_bind_bit            = 0x00U,
        .ipl        = BSP_IRQ_DISABLED,
        .p_callback = NULL,
        .unit       = BSP_QOS_UNIT_MB_PE0CL0
};

volatile uint8_t qos_irq_flag  = 0U;
volatile uint8_t qos_irq_flag1 = 0U;

void qos_user_callback (void)
{
    qos_irq_flag = 1U;
}

void qos_user_callback1 (void)
{
    qos_irq_flag1 = 1U;
}

/**
 * Expect:
 * The MCU can perform the core functions of a Latency Monitor for CLUSTER RAM 0 region, such as:
 * - Recording the read / write access latency.
 * - Triggers an interrupt/notification if latency exceeds the set threshold.
 */
void bsp_latency_monitor_cpu0_example (void)
{
    uint8_t           qos_flag = 0U;
    uint32_t          dummy_read;
    volatile uint16_t access_overflow_count;
    bsp_qos_unit_t    unit    = g_latency_monitor_cfg.unit;
    uint8_t           channel = g_latency_monitor_cfg.channel;

    R_BSP_QoSDisableAll();

    /* Test case 1: Check whether Latency Monitor can detect read/write access latency.
     *  Expect: Overflow flag set when access latency exceed the threshold number */
    R_BSP_QoSLatencyMonitorEnable(&g_latency_monitor_cfg);
    R_BSP_QoSLatencyMonitorStart(unit);

    /* Write 1000 times */
    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        *((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START) = i;
    }

    /* Check whether the Monitor flag was set which notifies that the number of write latency overflow
     * access reached the threshold value */
    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg.interrupt_port_bind_bit);
    assert(1U == qos_flag);

    /* Clear the Monitor flag */
    R_BSP_QoSLatencyMonitorInterruptFlagClear(unit);
    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg.interrupt_port_bind_bit);
    assert(0U == qos_flag);

    /* Clear the access count register */
    R_BSP_QoSLatencyMonitorCountClear(unit);

    /* Read 1000 times */
    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        dummy_read = *((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START);
    }

    (void) dummy_read;

    /* Check whether the Monitor flag was set which notifies that the number of read latency overflow
     * access reached the threshold value */
    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg.interrupt_port_bind_bit);
    assert(1U == qos_flag);

    /* Clear the Monitor flag */
    R_BSP_QoSLatencyMonitorInterruptFlagClear(unit);
    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg.interrupt_port_bind_bit);
    assert(0U == qos_flag);

    /* Clear the access count register */
    R_BSP_QoSLatencyMonitorCountClear(unit);

    R_BSP_QoSLatencyMonitorStop(unit);
    R_BSP_QoSLatencyMonitorDisable(unit, channel);

    /* Test case 2: Check whether Latency Monitor can detect read/write access latency with other
     *  interrupt port bind */
    g_latency_monitor_cfg.interrupt_port_bind_bit = 0x07U;
    R_BSP_QoSLatencyMonitorEnable(&g_latency_monitor_cfg);
    R_BSP_QoSLatencyMonitorStart(unit);

    /* Write 1000 times */
    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        *((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START) = i;
    }

    /* Check whether the Monitor flag was set which notifies that the number of write latency overflow
     * access reached the threshold value */
    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg.interrupt_port_bind_bit);
    assert(1U == qos_flag);

    /* Clear the access count register */
    R_BSP_QoSLatencyMonitorCountClear(unit);

    /* Clear the Monitor flag */
    R_BSP_QoSLatencyMonitorInterruptFlagClear(unit);

    /* Read 1000 times */
    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        dummy_read = *((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START);
    }

    (void) dummy_read;

    /* Check whether the Monitor flag was set which notifies that the number of read latency overflow
     * access reached the threshold value */
    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg.interrupt_port_bind_bit);
    assert(1U == qos_flag);

    /* Clear the access count register */
    R_BSP_QoSLatencyMonitorCountClear(unit);

    /* Clear the Monitor flag */
    R_BSP_QoSLatencyMonitorInterruptFlagClear(unit);
    R_BSP_QoSLatencyMonitorStop(unit);

    /* Test case 3: Check whether Latency Monitor can detect exact number of access latencies */
    R_BSP_QoSLatencyMonitorStart(unit);

    access_overflow_count = R_BSP_QoSWriteLatencyOverflowCountGet(unit, g_latency_monitor_cfg.channel);
    assert(0U == access_overflow_count);

    /* Write 1000 times */
    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        *((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START) = i;
    }

    /* Read the total number of write access */
    access_overflow_count = R_BSP_QoSWriteLatencyOverflowCountGet(unit, g_latency_monitor_cfg.channel);
    assert(BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS == access_overflow_count);

    /* Clear the access count register */
    R_BSP_QoSLatencyMonitorCountClear(unit);

    /* Clear the Monitor flag */
    R_BSP_QoSLatencyMonitorInterruptFlagClear(unit);
    R_BSP_QoSLatencyMonitorStop(unit);
    R_BSP_QoSLatencyMonitorDisable(unit, channel);

    /* Change write cycle threshold to 0x10 */
    g_latency_monitor_cfg.cycle_write_latency_threshold = 0x10U;
    R_BSP_QoSLatencyMonitorEnable(&g_latency_monitor_cfg);
    R_BSP_QoSLatencyMonitorStart(unit);

    /* Write 1000 times */
    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        *((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START) = i;
    }

    /* No latency */
    access_overflow_count = R_BSP_QoSWriteLatencyOverflowCountGet(unit, g_latency_monitor_cfg.channel);
    assert(0U == access_overflow_count);
    R_BSP_QoSLatencyMonitorCountClear(unit);
    R_BSP_QoSLatencyMonitorInterruptFlagClear(unit);

    /* Read 1000 times */
    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        dummy_read = *((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START);
    }

    (void) dummy_read;

    access_overflow_count = R_BSP_QoSReadLatencyOverflowCountGet(unit, g_latency_monitor_cfg.channel);

    /* The total of actual read access fluctuates since it can be affected
     * by memory cache or optimization level.
     * In order to get the correct total of read access, disable cache and set
     * optimization level to default.
     */
    assert(BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS <= access_overflow_count);
    R_BSP_QoSLatencyMonitorCountClear(unit);
    R_BSP_QoSLatencyMonitorInterruptFlagClear(unit);
    R_BSP_QoSLatencyMonitorStop(unit);
    R_BSP_QoSLatencyMonitorDisable(unit, channel);

    /* Change read cycle threshold to 0x10 */
    g_latency_monitor_cfg.cycle_read_latency_threshold = 0x10U;
    R_BSP_QoSLatencyMonitorEnable(&g_latency_monitor_cfg);
    R_BSP_QoSLatencyMonitorStart(unit);

    /* Read 1000 times */
    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        dummy_read = *((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START);
    }

    (void) dummy_read;

    /* No latency */
    access_overflow_count = R_BSP_QoSReadLatencyOverflowCountGet(unit, g_latency_monitor_cfg.channel);
    assert(0U == access_overflow_count);
    R_BSP_QoSLatencyMonitorCountClear(unit);
    R_BSP_QoSLatencyMonitorInterruptFlagClear(unit);
    R_BSP_QoSLatencyMonitorStop(unit);
    R_BSP_QoSLatencyMonitorDisable(unit, channel);
}

/**
 * Expect:
 * The MCU can monitor latency for two separate regions simultaneously.
 */
void bsp_latency_monitor_cpu0_example_1 (void)
{
    uint8_t        qos_flag = 0U;
    uint32_t       dummy_read;
    bsp_qos_unit_t unit    = g_latency_monitor_cfg.unit;
    uint8_t        channel = g_latency_monitor_cfg.channel;

    R_BSP_QoSDisableAll();

    /* Test case 1: Testing whether Latency Monitor can monitor 2 specific region using 1 channel */

    /* Region 1: From (CLUSTER_RAM_0_START + (CLUSTER_RAM_0_LENGTH / 2U))
     *           to (CLUSTER_RAM_0_START + (CLUSTER_RAM_0_LENGTH / 4U * 3U) - 4U) */
    g_latency_monitor_cfg.minimum_address_0 = BSP_CLUSTER_RAM_0_TESTING_START;
    g_latency_monitor_cfg.maximum_address_0 = (BSP_CLUSTER_RAM_0_TESTING_START + (CLUSTER_RAM_0_LENGTH / 4U) - 4U);

    /* Region 2: From (CLUSTER_RAM_0_START + (CLUSTER_RAM_0_LENGTH / 4U * 3U))
     *           to (CLUSTER_RAM_0_START + CLUSTER_RAM_0_LENGTH) */
    g_latency_monitor_cfg.minimum_address_1 = BSP_CLUSTER_RAM_0_TESTING_START + (CLUSTER_RAM_0_LENGTH / 4U);
    g_latency_monitor_cfg.maximum_address_1 = BSP_CLUSTER_RAM_0_TESTING_START + (CLUSTER_RAM_0_LENGTH / 2U);
    g_latency_monitor_cfg.write_latency_overflow_count_threshold = 1000U;
    g_latency_monitor_cfg.read_latency_overflow_count_threshold  = 1000U;
    g_latency_monitor_cfg.cycle_write_latency_threshold          = 0x1U;
    g_latency_monitor_cfg.cycle_read_latency_threshold           = 0x1U;
    R_BSP_QoSLatencyMonitorEnable(&g_latency_monitor_cfg);
    R_BSP_QoSLatencyMonitorStart(unit);

    /* Write 1000 times in Region 2 */
    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        *((volatile uint32_t *) (BSP_CLUSTER_RAM_0_TESTING_START + (CLUSTER_RAM_0_LENGTH / 4U))) = i;
    }

    /* Check whether the Monitor flag was set which notifies that the number of write latency overflow
     * access reached the threshold value */
    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg.interrupt_port_bind_bit);
    assert(1U == qos_flag);

    /* Clear the Monitor flag */
    R_BSP_QoSLatencyMonitorInterruptFlagClear(unit);
    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg.interrupt_port_bind_bit);
    assert(0U == qos_flag);

    /* Clear the access count register */
    R_BSP_QoSLatencyMonitorCountClear(unit);

    /* Read 1000 times in Region 2 */
    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        dummy_read = *((volatile uint32_t *) (BSP_CLUSTER_RAM_0_TESTING_START + (CLUSTER_RAM_0_LENGTH / 4U)));
    }

    (void) dummy_read;

    /* Check whether the Monitor flag was set which notifies that the number of read latency overflow
     * access reached the threshold value */
    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg.interrupt_port_bind_bit);
    assert(1U == qos_flag);

    /* Clear the Monitor flag */
    R_BSP_QoSLatencyMonitorInterruptFlagClear(unit);
    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg.interrupt_port_bind_bit);
    assert(0U == qos_flag);

    /* Clear the access count register */
    R_BSP_QoSLatencyMonitorCountClear(unit);

    /* Write 1000 times in Region 1 */
    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        *((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START) = i;
    }

    /* Check whether the Monitor flag was set which notifies that the number of write latency overflow
     * access reached the threshold value */
    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg.interrupt_port_bind_bit);
    assert(1U == qos_flag);

    /* Clear the Monitor flag */
    R_BSP_QoSLatencyMonitorInterruptFlagClear(unit);
    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg.interrupt_port_bind_bit);
    assert(0U == qos_flag);

    /* Clear the access count register */
    R_BSP_QoSLatencyMonitorCountClear(unit);

    /* Read 1000 times in Region 1 */
    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        dummy_read = *((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START);
    }

    (void) dummy_read;

    /* Check whether the Monitor flag was set which notifies that the number of read latency overflow
     * access reached the threshold value */
    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg.interrupt_port_bind_bit);
    assert(1U == qos_flag);

    /* Clear the Monitor flag */
    R_BSP_QoSLatencyMonitorInterruptFlagClear(unit);
    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg.interrupt_port_bind_bit);
    assert(0U == qos_flag);

    /* Clear the access count register */
    R_BSP_QoSLatencyMonitorCountClear(unit);

    R_BSP_QoSLatencyMonitorStop(unit);
    R_BSP_QoSLatencyMonitorDisable(unit, channel);
}

/**
 * Expect:
 * The MCU can perform Latency Monitor feature with more than 1 channel.
 */
void bsp_latency_monitor_cpu0_example_2 (void)
{
    uint8_t           qos_flag = 0U;
    volatile uint32_t dummy_read;
    volatile uint16_t access_overflow_count;
    uint32_t          address_1;
    uint32_t          address_2;
    bsp_qos_unit_t    unit = g_latency_monitor_cfg.unit;

    R_BSP_QoSDisableAll();

    /* Test case: Testing whether Latency Monitor can monitor 2 channel */
    /* Configure for channel 0 to force write access to be overflow but not for read access */
    g_latency_monitor_cfg.minimum_address_0 = BSP_CLUSTER_RAM_0_TESTING_START;
    g_latency_monitor_cfg.maximum_address_0 = (BSP_CLUSTER_RAM_0_TESTING_START + (CLUSTER_RAM_0_LENGTH / 4U) - 4U);
    g_latency_monitor_cfg.minimum_address_1 = BSP_CLUSTER_RAM_0_TESTING_START;
    g_latency_monitor_cfg.maximum_address_1 = (BSP_CLUSTER_RAM_0_TESTING_START + (CLUSTER_RAM_0_LENGTH / 4U) - 4U);
    address_1 = g_latency_monitor_cfg.minimum_address_0;
    g_latency_monitor_cfg.write_latency_overflow_count_threshold = 1000U;
    g_latency_monitor_cfg.read_latency_overflow_count_threshold  = 1000U;
    g_latency_monitor_cfg.cycle_write_latency_threshold          = 0x1U;
    g_latency_monitor_cfg.cycle_read_latency_threshold           = 0x10U;
    g_latency_monitor_cfg.channel = 0U;
    R_BSP_QoSLatencyMonitorEnable(&g_latency_monitor_cfg);

    /* Configure for channel 3 to force read access to be overflow but not for write access */
    g_latency_monitor_cfg.minimum_address_0 = BSP_CLUSTER_RAM_0_TESTING_START + (CLUSTER_RAM_0_LENGTH / 4U);
    g_latency_monitor_cfg.maximum_address_0 = BSP_CLUSTER_RAM_0_TESTING_START + (CLUSTER_RAM_0_LENGTH / 2U);
    g_latency_monitor_cfg.minimum_address_1 = BSP_CLUSTER_RAM_0_TESTING_START + (CLUSTER_RAM_0_LENGTH / 4U);
    g_latency_monitor_cfg.maximum_address_1 = BSP_CLUSTER_RAM_0_TESTING_START + (CLUSTER_RAM_0_LENGTH / 2U);
    address_2 = g_latency_monitor_cfg.minimum_address_0;
    g_latency_monitor_cfg.write_latency_overflow_count_threshold = 1000U;
    g_latency_monitor_cfg.read_latency_overflow_count_threshold  = 1000U;
    g_latency_monitor_cfg.cycle_write_latency_threshold          = 0x10U;
    g_latency_monitor_cfg.cycle_read_latency_threshold           = 0x1U;
    g_latency_monitor_cfg.channel = 3U;
    R_BSP_QoSLatencyMonitorEnable(&g_latency_monitor_cfg);

    R_BSP_QoSLatencyMonitorStart(unit);

    /* Perform channel 0 first */
    /* Write 1000 times */
    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        *((volatile uint32_t *) address_1) = i;
    }

    /* Check whether the Monitor flag was set which notifies that the number of write latency overflow
     * access reached the threshold value */
    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg.interrupt_port_bind_bit);
    assert(1U == qos_flag);

    /* Clear the Monitor flag */
    R_BSP_QoSLatencyMonitorInterruptFlagClear(unit);
    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg.interrupt_port_bind_bit);
    assert(0U == qos_flag);

    /* Read the total number of write access */
    access_overflow_count = R_BSP_QoSWriteLatencyOverflowCountGet(unit, 0U);
    assert(BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS == access_overflow_count);

    /* Clear the access count register */
    R_BSP_QoSLatencyMonitorCountClear(unit);

    /* Read 1000 times */
    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        dummy_read = *((volatile uint32_t *) address_1);
    }

    (void) dummy_read;

    /* Check whether the Monitor flag wasn't set which notifies that the number of read latency overflow
     * access didn't reach the threshold value */
    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg.interrupt_port_bind_bit);
    assert(0U == qos_flag);

    /* Clear the Monitor flag */
    R_BSP_QoSLatencyMonitorInterruptFlagClear(unit);

    /* Read the total number of read access */
    access_overflow_count = R_BSP_QoSReadLatencyOverflowCountGet(unit, 0U);
    assert(0U == access_overflow_count);

    /* Clear the access count register */
    R_BSP_QoSLatencyMonitorCountClear(unit);

    /* Perform channel 3 */
    /* Write 1000 times */
    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        *((volatile uint32_t *) address_2) = i;
    }

    /* Check whether the Monitor flag wasn't set which notifies that the number of write latency overflow
     * access didn't reach the threshold value */
    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg.interrupt_port_bind_bit);
    assert(0U == qos_flag);

    /* Clear the Monitor flag */
    R_BSP_QoSLatencyMonitorInterruptFlagClear(unit);

    /* Read the total number of write access */
    access_overflow_count = R_BSP_QoSWriteLatencyOverflowCountGet(unit, 3U);
    assert(0U == access_overflow_count);

    /* Clear the access count register */
    R_BSP_QoSLatencyMonitorCountClear(unit);

    /* Dummy read the local ram CPU0 to flush the cache */
    dummy_read = *((volatile uint32_t *) LOCAL_RAM_CPU0_START);

    /* Read 1000 times */
    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        dummy_read = *((volatile uint32_t *) address_2);
    }

    (void) dummy_read;

    /* Check whether the Monitor flag was set which notifies that the number of read latency overflow
     * access reached the threshold value */
    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg.interrupt_port_bind_bit);
    assert(1U == qos_flag);

    /* Clear the Monitor flag */
    R_BSP_QoSLatencyMonitorInterruptFlagClear(unit);

    /* Read the total number of read access */
    access_overflow_count = R_BSP_QoSReadLatencyOverflowCountGet(unit, 3U);
    assert(BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS <= access_overflow_count);

    /* Clear the access count register */
    R_BSP_QoSLatencyMonitorCountClear(unit);

    R_BSP_QoSLatencyMonitorStop(unit);
    R_BSP_QoSLatencyMonitorDisable(unit, 0U);
    R_BSP_QoSLatencyMonitorDisable(unit, 3U);
}

bsp_latency_monitor_cfg_t g_latency_monitor_interrupt_cfg =
{
    .minimum_address_0                      = BSP_CLUSTER_RAM_0_TESTING_START,
    .maximum_address_0                      = BSP_CLUSTER_RAM_0_TESTING_START + (CLUSTER_RAM_0_LENGTH / 2U),
    .minimum_address_1                      = BSP_CLUSTER_RAM_0_TESTING_START,
    .maximum_address_1                      = BSP_CLUSTER_RAM_0_TESTING_START + (CLUSTER_RAM_0_LENGTH / 2U),
    .cycle_read_latency_threshold           = 0x1U,
    .cycle_write_latency_threshold          = 0x1U,
    .read_latency_overflow_count_threshold  = 1000U,
    .write_latency_overflow_count_threshold = 1000U,
    .channel = 0x00U,
    .spid    = 1U << BSP_QOS_CPU0_SPID_DEFAULT_VALUE,
        .interrupt_port_bind_bit            = 0x00U,
        .ipl        = BSP_IRQ_DISABLED,
        .p_callback = NULL,
        .unit       = BSP_QOS_UNIT_MB_PE0CL0
};

 #define CPU_PERI_CPU0_TESTING_START     0xFFD90000U
 #define CPU_PERI_CPU0_TESTING_LENGTH    0x6A40U

bsp_latency_monitor_cfg_t g_latency_monitor_interrupt_cfg1 =
{
    .minimum_address_0                      = CPU_PERI_CPU0_TESTING_START,
    .maximum_address_0                      = CPU_PERI_CPU0_TESTING_START + (CPU_PERI_CPU0_TESTING_LENGTH),
    .minimum_address_1                      = CPU_PERI_CPU0_TESTING_START,
    .maximum_address_1                      = CPU_PERI_CPU0_TESTING_START + (CPU_PERI_CPU0_TESTING_LENGTH),
    .cycle_read_latency_threshold           = 0x10U,
    .cycle_write_latency_threshold          = 0x1U,
    .read_latency_overflow_count_threshold  = 1000U,
    .write_latency_overflow_count_threshold = 1000U,
    .channel = 0x00U,
    .spid    = 1U << BSP_QOS_CPU0_SPID_DEFAULT_VALUE,
        .interrupt_port_bind_bit            = 0x07U,
        .ipl        = BSP_IRQ_DISABLED,
        .p_callback = NULL,
        .unit       = BSP_QOS_UNIT_VC_PE0CL0
};

extern const IRQn_Type bsp_qos_irq_num_lookup[BSP_QOS_IRQ_NUM_TOTAL];

/**
 * Expect:
 * The MCU can trigger an interrupt when read/write latency exceeds the threshold value.
 */
void bsp_latency_monitor_cpu0_interrupt (void)
{
    /* Test case: Check interrupt feature */
    volatile uint16_t timeout;
    bsp_qos_unit_t    unit    = g_latency_monitor_interrupt_cfg.unit;
    uint8_t           channel = g_latency_monitor_interrupt_cfg.channel;

    /* Disable all the Bandwidth Regulator Configuration */
    R_BSP_QoSDisableAll();

    qos_irq_flag = 0U;
    g_latency_monitor_interrupt_cfg.ipl        = 12U;
    g_latency_monitor_interrupt_cfg.p_callback = qos_user_callback;
    R_BSP_QoSLatencyMonitorEnable(&g_latency_monitor_interrupt_cfg);
    R_BSP_QoSLatencyMonitorStart(unit);

    /* Write 1000 times */
    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        *((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START) = i;
    }

    /* Check whether the user callback function can be reached within 100ms */
    timeout = 100U;
    while ((1U != qos_irq_flag) && (timeout))
    {
        R_BSP_SoftwareDelay(1U, BSP_DELAY_UNITS_MILLISECONDS);
        timeout--;
    }

    assert(timeout);
    assert(1U == qos_irq_flag);

    /* Clear the access count register */
    R_BSP_QoSLatencyMonitorCountClear(unit);
    R_BSP_QoSLatencyMonitorStop(unit);

    /* Test case: Check multi interrupt with different interrupt port */
    bsp_qos_unit_t unit1    = g_latency_monitor_interrupt_cfg1.unit;
    uint8_t        channel1 = g_latency_monitor_interrupt_cfg1.channel;

    qos_irq_flag  = 0U;
    qos_irq_flag1 = 0U;
    g_latency_monitor_interrupt_cfg1.ipl        = 12U;
    g_latency_monitor_interrupt_cfg1.p_callback = qos_user_callback1;
    R_BSP_QoSLatencyMonitorEnable(&g_latency_monitor_interrupt_cfg1);

    R_BSP_QoSLatencyMonitorStart(unit);
    R_BSP_QoSLatencyMonitorStart(unit1);

    /* Write 1000 times */
    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        *((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START) = i;
        R_BSP_PinWrite(BSP_IO_PORT_P11_PIN_0, BSP_IO_LEVEL_HIGH);
    }

    /* Check whether the two user callback function which have different irq number
     * can be reached within 100ms */
    timeout = 100U;
    while (((1U != qos_irq_flag) || (1U != qos_irq_flag1)) && (timeout))
    {
        R_BSP_SoftwareDelay(1U, BSP_DELAY_UNITS_MILLISECONDS);
        timeout--;
    }

    assert(timeout);
    assert(1U == qos_irq_flag);
    assert(1U == qos_irq_flag1);

    /* Clear the access count register of CPU0 Cluster RAM */
    R_BSP_QoSLatencyMonitorCountClear(unit);
    R_BSP_QoSLatencyMonitorStop(unit);

    /* Clear the access count register of CPU0 Peripheral */
    R_BSP_QoSLatencyMonitorCountClear(unit1);
    R_BSP_QoSLatencyMonitorStop(unit1);

    /* Disable interrupt and Monitor feature */
    R_BSP_IrqDisable(bsp_qos_irq_num_lookup[g_latency_monitor_interrupt_cfg.interrupt_port_bind_bit]);
    R_BSP_IrqDisable(bsp_qos_irq_num_lookup[g_latency_monitor_interrupt_cfg1.interrupt_port_bind_bit]);
    R_BSP_QoSLatencyOverflowIrqDisable(unit, g_latency_monitor_interrupt_cfg.interrupt_port_bind_bit);
    R_BSP_QoSLatencyMonitorDisable(unit, channel);
    R_BSP_QoSLatencyOverflowIrqDisable(unit1, g_latency_monitor_interrupt_cfg1.interrupt_port_bind_bit);
    R_BSP_QoSLatencyMonitorDisable(unit1, channel1);

    /* Test case: Check multi interrupt with same interrupt port */
    qos_irq_flag  = 0U;
    qos_irq_flag1 = 0U;
    g_latency_monitor_interrupt_cfg1.interrupt_port_bind_bit = 0x00U;
    R_BSP_QoSLatencyMonitorEnable(&g_latency_monitor_interrupt_cfg);
    R_BSP_QoSLatencyMonitorEnable(&g_latency_monitor_interrupt_cfg1);

    R_BSP_QoSLatencyMonitorStart(unit);
    R_BSP_QoSLatencyMonitorStart(unit1);

    /* Write 1000 times */
    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        *((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START) = i;
        R_BSP_PinWrite(BSP_IO_PORT_P11_PIN_0, BSP_IO_LEVEL_HIGH);
    }

    /* Check whether the two user callback function which have same irq number
     * can be reached within 100ms */
    timeout = 100U;
    while (((1U != qos_irq_flag) || (1U != qos_irq_flag1)) && (timeout))
    {
        R_BSP_SoftwareDelay(1U, BSP_DELAY_UNITS_MILLISECONDS);
        timeout--;
    }

    assert(timeout);
    assert(1U == qos_irq_flag);
    assert(1U == qos_irq_flag1);

    /* Clear the access count register of CPU0 Cluster RAM */
    R_BSP_QoSLatencyMonitorCountClear(unit);
    R_BSP_QoSLatencyMonitorStop(unit);

    /* Clear the access count register of CPU0 Peripheral */
    R_BSP_QoSLatencyMonitorCountClear(unit1);
    R_BSP_QoSLatencyMonitorStop(unit1);

    /* Disable interrupt and Monitor feature */
    R_BSP_IrqDisable(bsp_qos_irq_num_lookup[g_latency_monitor_interrupt_cfg.interrupt_port_bind_bit]);
    R_BSP_IrqDisable(bsp_qos_irq_num_lookup[g_latency_monitor_interrupt_cfg1.interrupt_port_bind_bit]);
    R_BSP_QoSLatencyOverflowIrqDisable(unit, g_latency_monitor_interrupt_cfg.interrupt_port_bind_bit);
    R_BSP_QoSLatencyMonitorDisable(unit, channel);
    R_BSP_QoSLatencyOverflowIrqDisable(unit1, g_latency_monitor_interrupt_cfg1.interrupt_port_bind_bit);
    R_BSP_QoSLatencyMonitorDisable(unit1, channel1);
}

 #if (BSP_PE1_USED)

bsp_latency_monitor_cfg_t g_latency_monitor_cfg_1 =
{
    .minimum_address_0                      = BSP_CLUSTER_RAM_0_TESTING_START,
    .maximum_address_0                      = BSP_CLUSTER_RAM_0_TESTING_START + (CLUSTER_RAM_0_LENGTH / 2U),
    .minimum_address_1                      = BSP_CLUSTER_RAM_0_TESTING_START,
    .maximum_address_1                      = BSP_CLUSTER_RAM_0_TESTING_START + (CLUSTER_RAM_0_LENGTH / 2U),
    .cycle_read_latency_threshold           = 0x1U,
    .cycle_write_latency_threshold          = 0x1U,
    .read_latency_overflow_count_threshold  = 1000U,
    .write_latency_overflow_count_threshold = 1000U,
    .channel = 0x00U,
    .spid    = 1U << BSP_QOS_CPU1_SPID_DEFAULT_VALUE, /* must match the SPID of CPU1 */
        .interrupt_port_bind_bit            = 0x00U,
        .ipl        = BSP_IRQ_DISABLED,
        .p_callback = NULL,
        .unit       = BSP_QOS_UNIT_MB_PE1CL0          /* CPU1 Cluster RAM bus */
};

/**
 * Expect:
 * Other cores can reconfigure the QoS setting and perform the functionalities of QoS like Core 0.
 */
void bsp_latency_monitor_cpu1_example (void)
{
    /* Check whether other core can run Latency Monitor */
    uint8_t           qos_flag = 0U;
    uint32_t          dummy_read;
    volatile uint16_t access_count;
    bsp_qos_unit_t    unit    = g_latency_monitor_cfg_1.unit;
    uint8_t           channel = g_latency_monitor_cfg_1.channel;

    R_BSP_QoSLatencyMonitorDisable(unit, channel);

    /*  Test case 1: Check whether Latency Monitor can detect read/write access latency.
     *  Expect: Overflow flag set when access latency exceed the threshold number */
    R_BSP_QoSLatencyMonitorEnable(&g_latency_monitor_cfg_1);
    R_BSP_QoSLatencyMonitorStart(unit);

    /* Write 1000 times */
    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        *((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START) = i;
    }

    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg_1.interrupt_port_bind_bit);
    assert(1U == qos_flag);
    R_BSP_QoSLatencyMonitorInterruptFlagClear(unit);
    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg_1.interrupt_port_bind_bit);
    assert(0U == qos_flag);
    R_BSP_QoSLatencyMonitorCountClear(unit);

    /* Read 1000 times */
    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        dummy_read = *((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START);
    }

    (void) dummy_read;

    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg_1.interrupt_port_bind_bit);
    assert(1U == qos_flag);
    R_BSP_QoSLatencyMonitorInterruptFlagClear(unit);
    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg_1.interrupt_port_bind_bit);
    assert(0U == qos_flag);
    R_BSP_QoSLatencyMonitorCountClear(unit);
    R_BSP_QoSLatencyMonitorStop(unit);
    R_BSP_QoSLatencyMonitorDisable(unit, channel);

    /*  Test case 2: Check whether Latency Monitor can detect read/write access latency with other
     *  interrupt port bind */
    g_latency_monitor_cfg_1.interrupt_port_bind_bit = 0x07U;
    R_BSP_QoSLatencyMonitorEnable(&g_latency_monitor_cfg_1);
    R_BSP_QoSLatencyMonitorStart(unit);

    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        *((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START) = i;
    }

    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg_1.interrupt_port_bind_bit);
    assert(1U == qos_flag);
    R_BSP_QoSLatencyMonitorCountClear(unit);
    R_BSP_QoSLatencyMonitorInterruptFlagClear(unit);
    R_BSP_QoSLatencyMonitorStop(unit);

    /* Test case 3: Check whether Latency Monitor can detect exact number of access latencies */
    R_BSP_QoSLatencyMonitorStart(unit);

    access_count = R_BSP_QoSWriteLatencyOverflowCountGet(unit, g_latency_monitor_cfg_1.channel);
    assert(0U == access_count);

    /* Write 1000 times */
    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        *((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START) = i;
    }

    access_count = R_BSP_QoSWriteLatencyOverflowCountGet(unit, g_latency_monitor_cfg_1.channel);
    assert(BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS == access_count);
    R_BSP_QoSLatencyMonitorCountClear(unit);
    R_BSP_QoSLatencyMonitorInterruptFlagClear(unit);
    R_BSP_QoSLatencyMonitorStop(unit);
    R_BSP_QoSLatencyMonitorDisable(unit, channel);

    /* Change write cycle threshold to 0x10 */
    g_latency_monitor_cfg_1.cycle_write_latency_threshold = 0x10U;
    R_BSP_QoSLatencyMonitorEnable(&g_latency_monitor_cfg_1);
    R_BSP_QoSLatencyMonitorStart(unit);

    /* Write 1000 times */
    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        *((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START) = i;
    }

    /* No latency */
    access_count = R_BSP_QoSWriteLatencyOverflowCountGet(unit, g_latency_monitor_cfg_1.channel);
    assert(0U == access_count);
    R_BSP_QoSLatencyMonitorStop(unit);
    R_BSP_QoSLatencyMonitorDisable(unit, channel);
}

/**
 * Expect:
 * Other cores can reconfigure the QoS setting and perform the functionalities of QoS like Core 0.
 */
void bsp_latency_monitor_cpu1_example_1 (void)
{
    uint8_t        qos_flag = 0U;
    uint32_t       dummy_read;
    bsp_qos_unit_t unit    = g_latency_monitor_cfg_1.unit;
    uint8_t        channel = g_latency_monitor_cfg_1.channel;

    R_BSP_QoSLatencyMonitorDisable(unit, channel);

    /* Test case 1: Testing whether Latency Monitor can monitor 2 specific region using 1 channel */

    /* Region 1: From (CLUSTER_RAM_0_START + (CLUSTER_RAM_0_LENGTH / 2U))
     *           to (CLUSTER_RAM_0_START + (CLUSTER_RAM_0_LENGTH / 4U * 3U) - 4U) */
    g_latency_monitor_cfg_1.minimum_address_0 = BSP_CLUSTER_RAM_0_TESTING_START;
    g_latency_monitor_cfg_1.maximum_address_0 = (BSP_CLUSTER_RAM_0_TESTING_START + (CLUSTER_RAM_0_LENGTH / 4U) - 4U);

    /* Region 2: From (CLUSTER_RAM_0_START + (CLUSTER_RAM_0_LENGTH / 4U * 3U))
     *           to (CLUSTER_RAM_0_START + CLUSTER_RAM_0_LENGTH) */
    g_latency_monitor_cfg_1.minimum_address_1 = BSP_CLUSTER_RAM_0_TESTING_START + (CLUSTER_RAM_0_LENGTH / 4U);
    g_latency_monitor_cfg_1.maximum_address_1 = BSP_CLUSTER_RAM_0_TESTING_START + (CLUSTER_RAM_0_LENGTH / 2U);
    g_latency_monitor_cfg_1.write_latency_overflow_count_threshold = 1000U;
    g_latency_monitor_cfg_1.cycle_write_latency_threshold          = 0x1U;
    R_BSP_QoSLatencyMonitorEnable(&g_latency_monitor_cfg_1);
    R_BSP_QoSLatencyMonitorStart(unit);

    /* Write 1000 times */
    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        *((volatile uint32_t *) (BSP_CLUSTER_RAM_0_TESTING_START + (CLUSTER_RAM_0_LENGTH / 4U))) = i;
    }

    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg_1.interrupt_port_bind_bit);
    assert(1U == qos_flag);
    R_BSP_QoSLatencyMonitorInterruptFlagClear(unit);
    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg_1.interrupt_port_bind_bit);
    assert(0U == qos_flag);
    R_BSP_QoSLatencyMonitorCountClear(unit);

    /* Read 1000 times */
    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        dummy_read = *((volatile uint32_t *) (BSP_CLUSTER_RAM_0_TESTING_START + (CLUSTER_RAM_0_LENGTH / 4U)));
    }

    (void) dummy_read;

    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg_1.interrupt_port_bind_bit);
    assert(1U == qos_flag);
    R_BSP_QoSLatencyMonitorInterruptFlagClear(unit);
    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg_1.interrupt_port_bind_bit);
    assert(0U == qos_flag);
    R_BSP_QoSLatencyMonitorCountClear(unit);

    /* Write 1000 times */
    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        *((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START) = i;
    }

    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg_1.interrupt_port_bind_bit);
    assert(1U == qos_flag);
    R_BSP_QoSLatencyMonitorInterruptFlagClear(unit);
    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg_1.interrupt_port_bind_bit);
    assert(0U == qos_flag);
    R_BSP_QoSLatencyMonitorCountClear(unit);

    /* Read 1000 times */
    for (uint32_t i = 0; BSP_LATENCY_MONITOR_CLUSTER_RAM_0_NUMBER_OF_ACCESS > i; i++)
    {
        dummy_read = *((volatile uint32_t *) BSP_CLUSTER_RAM_0_TESTING_START);
    }

    (void) dummy_read;

    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg_1.interrupt_port_bind_bit);
    assert(1U == qos_flag);
    R_BSP_QoSLatencyMonitorInterruptFlagClear(unit);
    qos_flag = R_BSP_QoSLatencyMonitorInterruptFlagGet(unit, g_latency_monitor_cfg_1.interrupt_port_bind_bit);
    assert(0U == qos_flag);
    R_BSP_QoSLatencyMonitorCountClear(unit);

    R_BSP_QoSLatencyMonitorStop(unit);
    R_BSP_QoSLatencyMonitorDisable(unit, channel);
}

 #endif

#endif                                 /* #if (BSP_FEATURE_QOS_IS_AVAILABLE)  */

//! [BSP-QoS]

/*******************************************************************************************************************//**
 * main() is generated by the FSP Configuration editor and is used to generate threads if an RTOS is used.  This function
 * is called by main() when no RTOS is used.
 **********************************************************************************************************************/
#if (BSP_PE0_USED)
void hal_entry (void)
{
    /* TODO: add your own code here */
    bsp_software_reset_example();
    bsp_stop_example();
 #if (BSP_FEATURE_CHIP_STANDBY_DEEPSTOP_IS_AVAILABLE)
    bsp_deepstop_example();
 #endif
    bsp_module_standby_example();
    bsp_mpu_example();
    bsp_mpu_example_exception();
 #if (BSP_FEATURE_QOS_IS_AVAILABLE)
    bsp_bandwidth_regulator_example();
    bsp_bandwidth_regulator_ioport_example();
    bsp_latency_monitor_cpu0_example();
    bsp_latency_monitor_cpu0_example_1();
    bsp_latency_monitor_cpu0_example_2();
    bsp_latency_monitor_cpu0_interrupt();
 #endif
 #if (BSP_FEATURE_PE1_GUARD_IS_AVAILABLE)
    bsp_guard_minimal_example();
    bsp_guard_protection_example();
 #endif
    bsp_access_shared_resource_example();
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

    while (1)
    {
        ;
    }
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
    bsp_cyclic_mode_example();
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
