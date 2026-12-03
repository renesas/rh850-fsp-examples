#include "hal_data.h"
#include "pmic_main.h"
#include "common_utils.h"
#include "rm_pmic.h"
#include "rm_pmic_raa271082.h"
#include "rm_pmic_raa271082_regs.h"

#include <ctype.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define UART_TX_BUFFER_SIZE       (1000U)
#define UART_RX_LINE_SIZE         (80U)
#define APP_FAULT_RECORD_COUNT    (4U)     /* RAA271082 has 4 fault status registers [1] */
#define APP_REG_ADDR_MAX          (0x0FFU) /* RAA271082 register range up to 0xFE [1] */
#define APP_REG_BYTE_MAX          (0xFFU)
#define APP_NUM_RAILS             (4U)     /* RAA271082: Buck1, Buck2, Buck3, LDO4 [4] */
#define APP_RESET_VALUE           (0U)

#if (BSP_MCU_GROUP_RH850U2Cx)
 #define APP_PMIC_STANDBY_PIN     BSP_IO_PORT_P06_PIN_0
 #define APP_PMIC_RESET_PIN       BSP_IO_PORT_P06_PIN_1
 #define APP_PMIC_GPIO_IRQ_PIN    BSP_IO_PORT_P06_PIN_2
#elif (BSP_MCU_GROUP_RH850U2Bx)
 #define APP_PMIC_STANDBY_PIN     BSP_IO_PORT_P00_PIN_0
 #define APP_PMIC_RESET_PIN       BSP_IO_PORT_P00_PIN_1
 #define APP_PMIC_GPIO_IRQ_PIN    BSP_IO_PORT_P00_PIN_3
#else
 #define APP_PMIC_STANDBY_PIN     BSP_IO_PORT_P00_PIN_0
 #define APP_PMIC_RESET_PIN       BSP_IO_PORT_P00_PIN_1
 #define APP_PMIC_GPIO_IRQ_PIN    BSP_IO_PORT_P00_PIN_2
#endif

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/
typedef struct st_app_named_register
{
    uint16_t     address;
    char const * p_name;
} app_named_register_t;

typedef struct st_app_rail_option
{
    char         option;
    char const * p_name;
    uint8_t      rail;
} app_rail_option_t;

typedef struct st_app_voltage_option
{
    char         option;
    char const * p_name;
    uint8_t      level;
} app_voltage_option_t;

typedef struct st_app_threshold_option
{
    char         option;
    char const * p_name;
    uint8_t      value;
} app_threshold_option_t;

typedef struct st_app_pull_down_option
{
    char         option;
    char const * p_name;
    uint32_t     enable_flag;
    uint32_t     disable_flag;
} app_pull_down_option_t;

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/
static void app_print_startup_banner(void);
static void app_print_menu(void);
static void app_process_command(char command);

/* Feature handlers */
static void app_feature_initialize(void);
static void app_feature_read_status(void);
static void app_feature_read_faults(void);
static void app_feature_clear_faults(void);
static void app_feature_enter_standby(void);
static void app_feature_exit_standby(void);
static void app_feature_reset_pmic(void);
static void app_feature_read_output_voltage(void);
static void app_feature_set_output_voltage(void);
static void app_feature_configure_pull_down(void);
static void app_feature_configure_threshold(void);
static void app_feature_configure_spread_spectrum(void);
static void app_feature_configure_gpio(void);
static void app_feature_configure_rstb(void);
static void app_feature_configure_start_watchdog(void);
static void app_feature_refresh_watchdog(void);
static void app_feature_stop_watchdog(void);
static void app_feature_register_tools(void);

/* GPIO interrupt handlers */
static void         app_pmic_gpio_irq_check(void);
static void         app_pmic_gpio_irq_handle_fault_mode(void);
static void         app_pmic_gpio_irq_handle_normal_mode(void);
static char const * app_gpio_mode_name(uint8_t mode);
void                pmic_gpio_irq_callback(pmic_callback_args_t * p_args);

/* Utility helpers */
static bool                           app_require_pmic_open(void);
static bool                           app_read_line(char * p_line, uint32_t line_size);
static char                         * app_trim(char * p_text);
static bool                           app_parse_uint32(char const * p_text, uint32_t max_value, uint32_t * p_value);
static bool                           app_confirm(char const * p_prompt);
static void                           app_print_result(char const * p_action, fsp_err_t err);
static char const                   * app_err_name(fsp_err_t err);
static fsp_err_t                      app_read_named_register(uint16_t reg, char const * p_name, uint8_t * p_data);
static void                           app_print_fault_records(pmic_fault_status_t const * p_status);
static char const                   * app_voltage_name(uint8_t rail, uint8_t level);
static app_rail_option_t const      * app_select_rail(void);
static app_voltage_option_t const   * app_select_voltage_for_rail(uint8_t rail);
static app_threshold_option_t const * app_select_threshold(char const * p_prompt);

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/
uint8_t          g_uart_tx_buff[UART_TX_BUFFER_SIZE];
volatile uint8_t g_uart_tx_complete = 0U;

static volatile bool     g_uart_rx_line_ready = false;
static volatile bool     g_uart_rx_overflow   = false;
static volatile uint32_t g_uart_rx_index      = 0U;
static char              g_uart_rx_line[UART_RX_LINE_SIZE];
static bool              g_uart_open      = false;
static bool              g_pmic_open      = false;
static bool              g_exit_requested = false;

/* GPIO interrupt state tracking */
static volatile bool     g_pmic_gpio_irq_pending = false;
static volatile uint32_t g_pmic_gpio_irq_count   = 0U;

/* Track current GPIO mode of PMIC (set via menu [K])
 * Default = OUT_INITIALIZATION (mode 0) per RAA271082 default [1] */
static uint8_t g_pmic_gpio_current_mode = (uint8_t) PMIC_RAA271082_GPIO_MODE_OUT_INITIALIZATION_MODE;

/* RAA271082 has 4 fault status registers (FLT_STATUS_1..4) [1] */
static pmic_fault_status_device_t g_fault_entries[APP_FAULT_RECORD_COUNT] =
{
    {.fault_status = PMIC_RAA271082_FAULT_STATUS_1, .fault_status_mask = 0xFFU, .fault_current = 0U},
    {.fault_status = PMIC_RAA271082_FAULT_STATUS_2, .fault_status_mask = 0xFFU, .fault_current = 0U},
    {.fault_status = PMIC_RAA271082_FAULT_STATUS_3, .fault_status_mask = 0x0FU, .fault_current = 0U},
    {.fault_status = PMIC_RAA271082_FAULT_STATUS_4, .fault_status_mask = 0xFFU, .fault_current = 0U},
};

/* Status registers to display in "Read PMIC status" feature [1] */
static app_named_register_t const g_status_registers[] =
{
    {RAA271082_REG_DEV_ID_LO_BYTE,     "DEV_ID_LO_BYTE"                  },
    {RAA271082_REG_DEV_ID_HI_BYTE,     "DEV_ID_HI_BYTE"                  },
    {RAA271082_REG_DEV_REV_LO_BYTE,    "DEV_REV_LO_BYTE"                 },
    {RAA271082_REG_DEV_REV_HI_BYTE,    "DEV_REV_HI_BYTE"                 },
    {RAA271082_REG_BUCK_LDO_STATUS1,   "BUCK_LDO_STATUS1"                },
    {RAA271082_REG_BUCK_LDO_STATUS2,   "BUCK_LDO_STATUS2"                },
    {RAA271082_REG_BUCK_LDO_REG_STATE, "BUCK_LDO_REG_STATE"              },
    {RAA271082_REG_BUCK_LDO_EN,        "BUCK_LDO_EN"                     },
};

/* RAA271082 output rails: Buck1, Buck2, Buck3, LDO4 [4] */
static app_rail_option_t const g_output_rails[] =
{
    {'1', "Buck1 (Rail1, 2.80V-5.05V)", (uint8_t) PMIC_RAA271082_TARGET_RAIL_1},
    {'2', "Buck2 (Rail2, 0.85V-3.30V)", (uint8_t) PMIC_RAA271082_TARGET_RAIL_2},
    {'3', "Buck3 (Rail3, 0.85V-3.30V)", (uint8_t) PMIC_RAA271082_TARGET_RAIL_3},
    {'4', "LDO4  (Rail4, 2.70V-3.40V)", (uint8_t) PMIC_RAA271082_TARGET_RAIL_4},
};

/* Rail1 (Buck1) voltage options: 2.80V .. 5.05V [3] */
static app_voltage_option_t const g_rail1_voltages[] =
{
    {'1', "2.80 V", (uint8_t) PMIC_RAA271082_RAIL1_V2_80},
    {'2', "3.00 V", (uint8_t) PMIC_RAA271082_RAIL1_V3_00},
    {'3', "3.30 V", (uint8_t) PMIC_RAA271082_RAIL1_V3_30},
    {'4', "3.60 V", (uint8_t) PMIC_RAA271082_RAIL1_V3_60},
    {'5', "3.80 V", (uint8_t) PMIC_RAA271082_RAIL1_V3_80},
    {'6', "5.00 V", (uint8_t) PMIC_RAA271082_RAIL1_V5_00},
    {'7', "5.05 V", (uint8_t) PMIC_RAA271082_RAIL1_V5_05},
};

/* Rail2 (Buck2) voltage options: 0.85V .. 3.30V [3] */
static app_voltage_option_t const g_rail2_voltages[] =
{
    {'1', "0.85 V", (uint8_t) PMIC_RAA271082_RAIL2_V0_85},
    {'2', "1.00 V", (uint8_t) PMIC_RAA271082_RAIL2_V1_00},
    {'3', "1.20 V", (uint8_t) PMIC_RAA271082_RAIL2_V1_20},
    {'4', "1.50 V", (uint8_t) PMIC_RAA271082_RAIL2_V1_50},
    {'5', "1.80 V", (uint8_t) PMIC_RAA271082_RAIL2_V1_80},
    {'6', "2.50 V", (uint8_t) PMIC_RAA271082_RAIL2_V2_50},
    {'7', "3.30 V", (uint8_t) PMIC_RAA271082_RAIL2_V3_30},
};

/* Rail3 (Buck3) voltage options: 0.85V .. 3.30V [3] */
static app_voltage_option_t const g_rail3_voltages[] =
{
    {'1', "0.85 V", (uint8_t) PMIC_RAA271082_RAIL3_V0_85},
    {'2', "1.00 V", (uint8_t) PMIC_RAA271082_RAIL3_V1_00},
    {'3', "1.20 V", (uint8_t) PMIC_RAA271082_RAIL3_V1_20},
    {'4', "1.50 V", (uint8_t) PMIC_RAA271082_RAIL3_V1_50},
    {'5', "1.80 V", (uint8_t) PMIC_RAA271082_RAIL3_V1_80},
    {'6', "2.50 V", (uint8_t) PMIC_RAA271082_RAIL3_V2_50},
    {'7', "3.30 V", (uint8_t) PMIC_RAA271082_RAIL3_V3_30},
};

/* Rail4 (LDO4) voltage options: 2.70V .. 3.40V [3] */
static app_voltage_option_t const g_rail4_voltages[] =
{
    {'1', "2.70 V", (uint8_t) PMIC_RAA271082_RAIL4_V2_70},
    {'2', "2.80 V", (uint8_t) PMIC_RAA271082_RAIL4_V2_80},
    {'3', "3.00 V", (uint8_t) PMIC_RAA271082_RAIL4_V3_00},
    {'4', "3.20 V", (uint8_t) PMIC_RAA271082_RAIL4_V3_20},
    {'5', "3.30 V", (uint8_t) PMIC_RAA271082_RAIL4_V3_30},
    {'6', "3.40 V", (uint8_t) PMIC_RAA271082_RAIL4_V3_40},
};

/* Threshold options for Buck1/2/3 and LDO4 [3] */
static app_threshold_option_t const g_thresholds[] =
{
    {'1', "+/- 4%",  (uint8_t) PMIC_RAA271082_THRESH_4PCT   },
    {'2', "+/- 6%",  (uint8_t) PMIC_RAA271082_THRESH_6PCT   },
    {'3', "+/- 8%",  (uint8_t) PMIC_RAA271082_THRESH_8PCT   },
    {'4', "+/- 12%", (uint8_t) PMIC_RAA271082_THRESH_12PCT  },
};

/* Pull-down rails: RAA271082 supports VOUT2/3/4 [2][3] */
static app_pull_down_option_t const g_pull_down_rails[] =
{
    {'1', "VOUT2 (Buck2)", (uint32_t) PMIC_RAA271082_PULL_DOWN_VOUT2_EN,
     (uint32_t) PMIC_RAA271082_PULL_DOWN_VOUT2_DIS},
    {'2', "VOUT3 (Buck3)", (uint32_t) PMIC_RAA271082_PULL_DOWN_VOUT3_EN,
     (uint32_t) PMIC_RAA271082_PULL_DOWN_VOUT3_DIS},
    {'3', "VOUT4 (LDO4)",  (uint32_t) PMIC_RAA271082_PULL_DOWN_VOUT4_EN,
     (uint32_t) PMIC_RAA271082_PULL_DOWN_VOUT4_DIS},
};

/***********************************************************************************************************************
 * Public functions
 **********************************************************************************************************************/
void pmic_menu_run (void)
{
    fsp_err_t err = R_RLIN3_UART_Open(&g_uart0_ctrl, &g_uart0_cfg);
    if (FSP_SUCCESS != err)
    {
        return;
    }

    g_uart_open = true;

    app_print_startup_banner();
    app_print_menu();

    while (!g_exit_requested)
    {
        char command_line[UART_RX_LINE_SIZE] = {0};

        /* Check and handle pending GPIO interrupt before showing prompt.
         * This is the cooperative dispatch point - keeps ISR minimal. */
        app_pmic_gpio_irq_check();

        APP_PRINT("\r\nEnter command: ");
        if (app_read_line(command_line, sizeof(command_line)))
        {
            char * p_command = app_trim(command_line);
            if ('\0' != p_command[0])
            {
                app_process_command((char) toupper((unsigned char) p_command[0]));
            }
        }

        /* Also check after a command in case IRQ fired during processing */
        app_pmic_gpio_irq_check();
    }

    if (g_pmic_open)
    {
        fsp_err_t close_err = RM_PMIC_Close(&g_pmic0_ctrl);
        app_print_result("Close PMIC communication", close_err);
        g_pmic_open = false;
    }

    APP_PRINT("Exiting PMIC menu.\r\n");
    (void) R_RLIN3_UART_Close(&g_uart0_ctrl);
    g_uart_open = false;
}

void uart_callback (uart_callback_args_t * p_args)
{
    if (UART_EVENT_TX_COMPLETE == p_args->event)
    {
        g_uart_tx_complete = 1U;
    }
    else if (UART_EVENT_RX_CHAR == p_args->event)
    {
        char const data = (char) p_args->data;

        if (g_uart_rx_line_ready)
        {
            return;
        }

        if (('\r' == data) || ('\n' == data))
        {
            g_uart_rx_line[g_uart_rx_index] = '\0';
            g_uart_rx_index                 = 0U;
            g_uart_rx_line_ready            = true;
        }
        else if (('\b' == data) || (0x7FU == (uint8_t) data))
        {
            if (g_uart_rx_index > 0U)
            {
                g_uart_rx_index--;
            }
        }
        else if (g_uart_rx_index < (UART_RX_LINE_SIZE - 1U))
        {
            g_uart_rx_line[g_uart_rx_index++] = data;
        }
        else
        {
            g_uart_rx_line[0]    = '\0';
            g_uart_rx_index      = 0U;
            g_uart_rx_overflow   = true;
            g_uart_rx_line_ready = true;
        }
    }
    else
    {
        /* Other UART events not handled */
    }
}

void custom_printf (const char * format, ...)
{
    if (!g_uart_open)
    {
        return;
    }

    va_list args;
    va_start(args, format);

    int len = vsprintf((char *) g_uart_tx_buff, format, args);
    va_end(args);

    if (len <= 0)
    {
        return;
    }

    if ((uint32_t) len >= sizeof(g_uart_tx_buff))
    {
        len = (int) sizeof(g_uart_tx_buff) - 1;
    }

    g_uart_tx_complete = 0U;
    fsp_err_t err = R_RLIN3_UART_Write(&g_uart0_ctrl, g_uart_tx_buff, (uint32_t) len);
    if (FSP_SUCCESS != err)
    {
        return;
    }

    while (!g_uart_tx_complete)
    {
        ;
    }
}

/***********************************************************************************************************************
 * Private functions: Banner and Menu
 **********************************************************************************************************************/
static void app_print_startup_banner (void)
{
    APP_PRINT("\r\n");
    APP_PRINT("============================================================\r\n");
    APP_PRINT(" Renesas RH850/U2x PMIC Feature Console\r\n");
    APP_PRINT("============================================================\r\n");
    APP_PRINT(" PMIC device      : RAA271082 Automotive PMIC, ASIL-B\r\n");
    APP_PRINT(" PMIC instance    : g_pmic0\r\n");
    APP_PRINT(" Device instance  : g_pmic_device0\r\n");
    APP_PRINT(" Transport        : g_pmic_i2c_transport0 over I2C, 100 kHz [4]\r\n");
    APP_PRINT(" Outputs          : Buck1, Buck2, Buck3, LDO4 [4]\r\n");
    APP_PRINT(" Console UART     : g_uart0, 9600 baud, 8N1\r\n");
    APP_PRINT("------------------------------------------------------------\r\n");
    APP_PRINT(" Startup policy   : No PMIC API is called until a menu command is selected.\r\n");
    APP_PRINT(" Safety policy    : No state change, watchdog start, fault clear, or raw\r\n");
    APP_PRINT("                    register write is performed automatically at startup.\r\n");
    APP_PRINT(" Confirmation     : Required before standby/reset, watchdog start,\r\n");
    APP_PRINT("                    fault clear, pull-down, threshold, spread-spectrum,\r\n");
    APP_PRINT("                    and raw write operations.\r\n");
    APP_PRINT(" Note             : Output voltage and threshold changes require Standby state\r\n");
    APP_PRINT("                    (EN ~1.2V), per RAA271082 datasheet [4].\r\n");
    APP_PRINT(" Result format    : SUCCESS, or FAIL with an FSP_ERR_* reason.\r\n");
    APP_PRINT(" Input format     : Enter one menu key, then press Enter. Use H to show menu.\r\n");
    APP_PRINT("============================================================\r\n");
}

static void app_print_menu (void)
{
    APP_PRINT("\r\n================ PMIC Feature Menu (RAA271082) ================\r\n");
    APP_PRINT("\r\nGeneral:\r\n");
    APP_PRINT("[1] Initialize PMIC communication\r\n");
    APP_PRINT("[2] Read PMIC status\r\n");
    APP_PRINT("[3] Read fault status\r\n");
    APP_PRINT("[4] Clear selected fault record\r\n");
    APP_PRINT("\r\nPower State:\r\n");
    APP_PRINT("[5] Enter STANDBY state (EN = 1.2V)\r\n");
    APP_PRINT("[6] Exit STANDBY (return to active operation)\r\n");
    APP_PRINT("[7] Reset PMIC (toggle EN low->high)\r\n");
    APP_PRINT("\r\nOutput Control:\r\n");
    APP_PRINT("[A] Read output voltage settings\r\n");
    APP_PRINT("[B] Set output voltage (requires Standby)\r\n");
    APP_PRINT("[C] Configure output pull-down (VOUT2/3/4)\r\n");
    APP_PRINT("[D] Configure UV/OV threshold (requires Standby)\r\n");
    APP_PRINT("\r\nClock / EMI:\r\n");
    APP_PRINT("[E] Configure spread spectrum\r\n");
    APP_PRINT("\r\nPin Configuration:\r\n");
    APP_PRINT("[K] Configure GPIO pin mode\r\n");
    APP_PRINT("[L] Configure RSTB pin mode\r\n");
    APP_PRINT("\r\nWatchdog:\r\n");
    APP_PRINT("[F] Configure and start WWDT\r\n");
    APP_PRINT("[G] Refresh WWDT (I2C kick, value 0x2A)\r\n");
    APP_PRINT("[I] Stop WWDT\r\n");
    APP_PRINT("\r\nAdvanced:\r\n");
    APP_PRINT("[J] Register tools (raw read/write)\r\n");
    APP_PRINT("\r\n[H] Show menu\r\n");
    APP_PRINT("[Q] Exit\r\n");
    APP_PRINT("\r\n===============================================================\r\n");
}

static void app_process_command (char command)
{
    switch (command)
    {
        case '1':
            app_feature_initialize(); break;

        case '2':
            app_feature_read_status(); break;

        case '3':
            app_feature_read_faults(); break;

        case '4':
            app_feature_clear_faults(); break;

        case '5':
            app_feature_enter_standby(); break;

        case '6':
            app_feature_exit_standby(); break;

        case '7':
            app_feature_reset_pmic(); break;

        case 'A':
            app_feature_read_output_voltage(); break;

        case 'B':
            app_feature_set_output_voltage(); break;

        case 'C':
            app_feature_configure_pull_down(); break;

        case 'D':
            app_feature_configure_threshold(); break;

        case 'E':
            app_feature_configure_spread_spectrum(); break;

        case 'K':
            app_feature_configure_gpio(); break;

        case 'L':
            app_feature_configure_rstb(); break;

        case 'F':
            app_feature_configure_start_watchdog(); break;

        case 'G':
            app_feature_refresh_watchdog(); break;

        case 'I':
            app_feature_stop_watchdog(); break;

        case 'J':
            app_feature_register_tools(); break;

        case 'H':
            app_print_menu(); break;

        case 'Q':
            g_exit_requested = true; break;

        default:
            APP_PRINT("Invalid command. Enter H to show the menu.\r\n");
            break;
    }
}

/***********************************************************************************************************************
 * Feature Handlers
 **********************************************************************************************************************/

/* [1] Initialize PMIC communication */
static void app_feature_initialize (void)
{
    APP_PRINT("\r\nFeature: Initialize PMIC communication\r\n");

    if (g_pmic_open)
    {
        APP_PRINT("PMIC communication is already initialized.\r\n");

        return;
    }

    APP_PRINT("Note: RM_PMIC_Open applies generated startup configuration including\r\n");
    APP_PRINT("      GPIO fault enable registers (FLT_GPIO_EN1/2/3) [2].\r\n");

    fsp_err_t err = RM_PMIC_Open(&g_pmic0_ctrl, &g_pmic0_cfg);
    app_print_result("Initialize PMIC communication", err);

    if (FSP_SUCCESS == err)
    {
        g_pmic_open = true;
    }

    pmic_fault_status_device_t fault_entries[4] =
    {
        [0] =
        {
        .fault_current     = 0,
        .fault_status      = PMIC_RAA271082_FAULT_STATUS_1,
        .fault_status_mask = 0xFF,
        },
        [1] =
        {
        .fault_current     = 0,
        .fault_status      = PMIC_RAA271082_FAULT_STATUS_2,
        .fault_status_mask = 0xFF,
        },
        [2] =
        {
        .fault_current     = 0,
        .fault_status      = PMIC_RAA271082_FAULT_STATUS_3,
        .fault_status_mask = 0xFF,
        },
        [3] =
        {
        .fault_current     = 0,
        .fault_status      = PMIC_RAA271082_FAULT_STATUS_4,
        .fault_status_mask = 0xFF,
        },
    };
    pmic_fault_status_t fault_status =
    {
        .fault_count  = 4,
        .p_fault_info = &fault_entries[0],
    };

    err = RM_PMIC_FaultClear(&g_pmic0_ctrl, &fault_status);
    if (FSP_SUCCESS == err)
    {
        g_pmic_open = true;
    }
}

/* [2] Read PMIC status */
static void app_feature_read_status (void)
{
    APP_PRINT("\r\nFeature: Read PMIC status\r\n");

    if (!app_require_pmic_open())
    {
        return;
    }

    for (uint32_t i = 0U; i < (sizeof(g_status_registers) / sizeof(g_status_registers[0])); i++)
    {
        uint8_t data = 0U;
        (void) app_read_named_register(g_status_registers[i].address, g_status_registers[i].p_name, &data);
    }

    /* Decode BUCK_LDO_STATUS1 PGOOD bits [1] */
    uint8_t status1 = 0U;
    if (FSP_SUCCESS == RM_PMIC_Read(&g_pmic0_ctrl, RAA271082_REG_BUCK_LDO_STATUS1, &status1))
    {
        APP_PRINT("\r\nPGOOD status decoded:\r\n");
        APP_PRINT("  Buck1 PGOOD : %s\r\n",
                  ((status1 & RAA271082_BUCK_LDO_STATUS1_BUCK1_PGOOD_Msk) != APP_RESET_VALUE) ? "GOOD" : "NOT GOOD");
        APP_PRINT("  Buck2 PGOOD : %s\r\n",
                  ((status1 & RAA271082_BUCK_LDO_STATUS1_BUCK2_PGOOD_Msk) != APP_RESET_VALUE) ? "GOOD" : "NOT GOOD");
        APP_PRINT("  Buck3 PGOOD : %s\r\n",
                  ((status1 & RAA271082_BUCK_LDO_STATUS1_BUCK3_PGOOD_Msk) != APP_RESET_VALUE) ? "GOOD" : "NOT GOOD");
        APP_PRINT("  LDO4  PGOOD : %s\r\n",
                  ((status1 & RAA271082_BUCK_LDO_STATUS1_LDO4_PGOOD_Msk) != APP_RESET_VALUE) ? "GOOD" : "NOT GOOD");
    }
}

/* [3] Read fault status */
static void app_feature_read_faults (void)
{
    APP_PRINT("\r\nFeature: Read fault status\r\n");

    if (!app_require_pmic_open())
    {
        return;
    }

    pmic_fault_status_t fault_status =
    {
        .p_fault_info = g_fault_entries,
        .fault_count  = APP_FAULT_RECORD_COUNT,
    };

    fsp_err_t err = RM_PMIC_FaultStatusGet(&g_pmic0_ctrl, &fault_status);
    app_print_result("Read fault status records 1..4", err);

    if (FSP_SUCCESS == err)
    {
        app_print_fault_records(&fault_status);
    }
}

/* [4] Clear selected fault record */
static void app_feature_clear_faults (void)
{
    char     line[UART_RX_LINE_SIZE] = {0};
    uint32_t selected_record         = 0U;

    APP_PRINT("\r\nFeature: Clear selected fault record\r\n");

    if (!app_require_pmic_open())
    {
        return;
    }

    APP_PRINT("Select fault record to clear:\r\n");
    APP_PRINT("[1] FAULT_STATUS_1 (Buck1 + OT)\r\n");
    APP_PRINT("[2] FAULT_STATUS_2 (Buck2 + Buck3)\r\n");
    APP_PRINT("[3] FAULT_STATUS_3 (LDO4 + BIST)\r\n");
    APP_PRINT("[4] FAULT_STATUS_4 (WDT + CRC + Sequence)\r\n");
    APP_PRINT("[A] All fault records\r\n");
    APP_PRINT("[B] Back\r\n");
    APP_PRINT("Enter selection: ");

    if (!app_read_line(line, sizeof(line)))
    {
        return;
    }

    char * p_selection = app_trim(line);
    char   selection   = (char) toupper((unsigned char) p_selection[0]);

    if ('B' == selection)
    {
        APP_PRINT("Clear fault canceled.\r\n");

        return;
    }

    if ('A' == selection)
    {
        if (!app_confirm("Confirm clear all fault records?"))
        {
            APP_PRINT("Clear fault canceled.\r\n");

            return;
        }

        pmic_fault_status_t fault_status =
        {
            .p_fault_info = g_fault_entries,
            .fault_count  = APP_FAULT_RECORD_COUNT,
        };

        fsp_err_t err = RM_PMIC_FaultClear(&g_pmic0_ctrl, &fault_status);
        app_print_result("Clear all fault records", err);
        if (FSP_SUCCESS == err)
        {
            app_print_fault_records(&fault_status);
        }

        return;
    }

    if (!app_parse_uint32(p_selection, APP_FAULT_RECORD_COUNT, &selected_record) ||
        (0U == selected_record))
    {
        APP_PRINT("Invalid fault record selection.\r\n");

        return;
    }

    pmic_fault_status_device_t fault_entry  = g_fault_entries[selected_record - 1U];
    pmic_fault_status_t        fault_status =
    {
        .p_fault_info = &fault_entry,
        .fault_count  = 1U,
    };

    APP_PRINT("Selected fault record: FAULT_STATUS_%u mask 0x%02X\r\n",
              (unsigned int) selected_record,
              (unsigned int) fault_entry.fault_status_mask);

    if (!app_confirm("Confirm clear selected fault record?"))
    {
        APP_PRINT("Clear fault canceled.\r\n");

        return;
    }

    fsp_err_t err = RM_PMIC_FaultClear(&g_pmic0_ctrl, &fault_status);
    app_print_result("Clear selected fault record", err);
    if (FSP_SUCCESS == err)
    {
        app_print_fault_records(&fault_status);
    }
}

/* [5] Enter STANDBY state - EN pin to ~1.2V allows I2C config changes [4] */
static void app_feature_enter_standby (void)
{
    APP_PRINT("\r\nFeature: Enter STANDBY state\r\n");

    if (!app_require_pmic_open())
    {
        return;
    }

    APP_PRINT("Target state : STANDBY_ENABLE (BYP LDO on, outputs off)\r\n");
    APP_PRINT("Control pin  : 0x%08X\r\n", (unsigned int) APP_PMIC_STANDBY_PIN);
    APP_PRINT("Behavior     : Allows I2C reconfiguration of voltage, threshold, etc. [4]\r\n");
    APP_PRINT("Warning      : All outputs will shut down per shutdown sequence.\r\n");

    if (!app_confirm("Confirm entering STANDBY state?"))
    {
        APP_PRINT("Enter STANDBY canceled.\r\n");

        return;
    }

    pmic_state_cfg_t cfg =
    {
        .pin   = APP_PMIC_STANDBY_PIN,
        .state = (uint32_t) PMIC_RAA271082_STATE_STANDBY_ENABLE,
    };

    fsp_err_t err = RM_PMIC_StateSet(&g_pmic0_ctrl, &cfg);
    app_print_result("Enter STANDBY state", err);
}

/* [6] Exit STANDBY - drive EN pin low to return to normal operation */
static void app_feature_exit_standby (void)
{
    APP_PRINT("\r\nFeature: Exit STANDBY state\r\n");

    if (!app_require_pmic_open())
    {
        return;
    }

    APP_PRINT("Target state : STANDBY_DISABLE (resume normal operation)\r\n");
    APP_PRINT("Control pin  : 0x%08X\r\n", (unsigned int) APP_PMIC_STANDBY_PIN);
    APP_PRINT("Behavior     : Driver performs CRC recalculation and clears faults [2].\r\n");
    APP_PRINT("Wait time    : ~136ms for soft-start and 4 bucks startup.\r\n");

    if (!app_confirm("Confirm exiting STANDBY state?"))
    {
        APP_PRINT("Exit STANDBY canceled.\r\n");

        return;
    }

    pmic_state_cfg_t cfg =
    {
        .pin   = APP_PMIC_STANDBY_PIN,
        .state = (uint32_t) PMIC_RAA271082_STATE_STANDBY_DISABLE,
    };

    fsp_err_t err = RM_PMIC_StateSet(&g_pmic0_ctrl, &cfg);
    app_print_result("Exit STANDBY state", err);
}

/* [7] Reset PMIC - drive EN low then high to perform full reset */
static void app_feature_reset_pmic (void)
{
    APP_PRINT("\r\nFeature: Reset PMIC\r\n");

    if (!app_require_pmic_open())
    {
        return;
    }

    APP_PRINT("Target state : RESET (toggle EN low->high)\r\n");
    APP_PRINT("Control pin  : 0x%08X\r\n", (unsigned int) APP_PMIC_RESET_PIN);
    APP_PRINT("Warning      : All outputs will shut down, then restart with default config.\r\n");
    APP_PRINT("               This includes 200ms restart lockout per datasheet [4].\r\n");

    if (!app_confirm("Confirm PMIC reset?"))
    {
        APP_PRINT("Reset PMIC canceled.\r\n");

        return;
    }

    pmic_state_cfg_t cfg =
    {
        .pin   = APP_PMIC_RESET_PIN,
        .state = (uint32_t) PMIC_RAA271082_STATE_RESET,
    };

    fsp_err_t err = RM_PMIC_StateSet(&g_pmic0_ctrl, &cfg);
    app_print_result("Reset PMIC", err);
}

/* [A] Read output voltage settings*/
static void app_feature_read_output_voltage (void)
{
    APP_PRINT("\r\nFeature: Read output voltage settings\r\n");

    if (!app_require_pmic_open())
    {
        return;
    }

    /* Sequentially read each rail among the four rails (Buck1, Buck2, Buck3, LDO4) [3] */
    for (uint32_t i = 0U; i < (sizeof(g_output_rails) / sizeof(g_output_rails[0])); i++)
    {
        pmic_output_voltage_t rail =
        {
            .rail  = g_output_rails[i].rail,
            .level = 0U,
        };

        pmic_output_voltage_cfg_t cfg =
        {
            .rail_count = 1U,
            .p_rails    = &rail,
        };

        fsp_err_t err = RM_PMIC_OutputVoltageGet(&g_pmic0_ctrl, &cfg);
        if (FSP_SUCCESS == err)
        {
            APP_PRINT("Rail: %-30s, result: SUCCESS, level code: 0x%02X (%s)\r\n", g_output_rails[i].p_name,
                      (unsigned int) rail.level, app_voltage_name(g_output_rails[i].rail, rail.level));
        }
        else
        {
            APP_PRINT("Rail: %-30s, result: FAIL, error: %s\r\n", g_output_rails[i].p_name, app_err_name(err));
        }
    }

    /* Additionally read the BUCK_LDO_REG_STATE register to display the regulator state. [1] */
    uint8_t reg_state = 0U;
    if (FSP_SUCCESS == RM_PMIC_Read(&g_pmic0_ctrl, RAA271082_REG_BUCK_LDO_REG_STATE, &reg_state))
    {
        APP_PRINT("\r\nRegulator states (from BUCK_LDO_REG_STATE 0x66):\r\n");

        char const * p_state_names[] = {"DISABLED", "SOFT_START", "HICCUP/LATCH_OFF", "ENABLED"};

        uint8_t buck1_st = (reg_state & RAA271082_BUCK_LDO_REG_STATE_BUCK1_STATE_Msk) >>
                           RAA271082_BUCK_LDO_REG_STATE_BUCK1_STATE_Pos;
        uint8_t buck2_st = (reg_state & RAA271082_BUCK_LDO_REG_STATE_BUCK2_STATE_Msk) >>
                           RAA271082_BUCK_LDO_REG_STATE_BUCK2_STATE_Pos;
        uint8_t buck3_st = (reg_state & RAA271082_BUCK_LDO_REG_STATE_BUCK3_STATE_Msk) >>
                           RAA271082_BUCK_LDO_REG_STATE_BUCK3_STATE_Pos;
        uint8_t ldo4_st = (reg_state & RAA271082_BUCK_LDO_REG_STATE_LDO4_STATE_Msk) >>
                          RAA271082_BUCK_LDO_REG_STATE_LDO4_STATE_Pos;

        APP_PRINT("  Buck1: %s\r\n", p_state_names[buck1_st]);
        APP_PRINT("  Buck2: %s\r\n", p_state_names[buck2_st]);
        APP_PRINT("  Buck3: %s\r\n", p_state_names[buck3_st]);
        APP_PRINT("  LDO4 : %s\r\n", p_state_names[ldo4_st]);
    }
}

/* [B] Set output voltage (requires Standby) */
static void app_feature_set_output_voltage (void)
{
    APP_PRINT("\r\nFeature: Set output voltage\r\n");
    APP_PRINT("Note: RAA271082 requires STANDBY state (EN ~1.2V) to change voltage [4].\r\n");
    APP_PRINT("      Make sure to enter STANDBY first via menu [5], then exit via [6] after.\r\n");

    if (!app_require_pmic_open())
    {
        return;
    }

    app_rail_option_t const * p_rail = app_select_rail();
    if (NULL == p_rail)
    {
        APP_PRINT("Set output voltage canceled.\r\n");

        return;
    }

    app_voltage_option_t const * p_voltage = app_select_voltage_for_rail(p_rail->rail);
    if (NULL == p_voltage)
    {
        APP_PRINT("Set output voltage canceled.\r\n");

        return;
    }

    APP_PRINT("Selected rail: %s, voltage: %s (level code: 0x%02X)\r\n", p_rail->p_name, p_voltage->p_name,
              (unsigned int) p_voltage->level);

    if (!app_confirm("Confirm output voltage change?"))
    {
        APP_PRINT("Set output voltage canceled.\r\n");

        return;
    }

    pmic_output_voltage_t rail_cfg =
    {
        .rail  = p_rail->rail,
        .level = p_voltage->level,
    };

    pmic_output_voltage_cfg_t cfg =
    {
        .rail_count = 1U,
        .p_rails    = &rail_cfg,
    };

    fsp_err_t err = RM_PMIC_OutputVoltageSet(&g_pmic0_ctrl, &cfg);
    app_print_result("Set output voltage", err);
}

/* [C] Configure output pull-down (VOUT2/3/4) */
static void app_feature_configure_pull_down (void)
{
    APP_PRINT("\r\nFeature: Configure output pull-down\r\n");
    APP_PRINT("Note: RAA271082 supports pull-down only for VOUT2 (Buck2), VOUT3 (Buck3), VOUT4 (LDO4) [2][3].\r\n");
    APP_PRINT("      Buck1 does not support output pull-down.\r\n");

    if (!app_require_pmic_open())
    {
        return;
    }

    char line[UART_RX_LINE_SIZE] = {0};

    APP_PRINT("Select pull-down configuration for each rail.\r\n");
    APP_PRINT("Each rail: [E]nable / [D]isable / [S]kip (no change)\r\n\r\n");

    uint32_t pull_down_config = 0U;

    /* Iterate through the three rails that support pull-down. */
    for (uint32_t i = 0U; i < (sizeof(g_pull_down_rails) / sizeof(g_pull_down_rails[0])); i++)
    {
        APP_PRINT("%s pull-down [E/D/S]: ", g_pull_down_rails[i].p_name);
        if (!app_read_line(line, sizeof(line)))
        {
            return;
        }

        char selection = (char) toupper((unsigned char) app_trim(line)[0]);
        if ('E' == selection)
        {
            pull_down_config |= g_pull_down_rails[i].enable_flag;
            APP_PRINT("  -> %s pull-down: ENABLED\r\n", g_pull_down_rails[i].p_name);
        }
        else if ('D' == selection)
        {
            pull_down_config |= g_pull_down_rails[i].disable_flag;
            APP_PRINT("  -> %s pull-down: DISABLED\r\n", g_pull_down_rails[i].p_name);
        }
        else
        {
            APP_PRINT("  -> %s pull-down: SKIPPED\r\n", g_pull_down_rails[i].p_name);
        }
    }

    if (0U == pull_down_config)
    {
        APP_PRINT("No pull-down changes selected. Canceled.\r\n");

        return;
    }

    APP_PRINT("\r\nFinal pull-down config bitmask: 0x%08X\r\n", (unsigned int) pull_down_config);

    if (!app_confirm("Confirm pull-down configuration?"))
    {
        APP_PRINT("Configure output pull-down canceled.\r\n");

        return;
    }

    fsp_err_t err = RM_PMIC_OutputPullDownSet(&g_pmic0_ctrl, (pmic_output_pull_down_cfg_t) pull_down_config);
    app_print_result("Configure output pull-down", err);
}

/* [D] Configure UV/OV threshold (requires Standby) */
static void app_feature_configure_threshold (void)
{
    APP_PRINT("\r\nFeature: Configure UV/OV threshold\r\n");
    APP_PRINT("Note: RAA271082 threshold options: +/-4%%, +/-6%%, +/-8%%, +/-12%% [4].\r\n");
    APP_PRINT("      Threshold change typically requires STANDBY state.\r\n");

    if (!app_require_pmic_open())
    {
        return;
    }

    app_rail_option_t const * p_rail = app_select_rail();
    if (NULL == p_rail)
    {
        APP_PRINT("Configure threshold canceled.\r\n");

        return;
    }

    app_threshold_option_t const * p_warn_uv = app_select_threshold("Select UV warning threshold");
    if (NULL == p_warn_uv)
    {
        APP_PRINT("Configure threshold canceled.\r\n");

        return;
    }

    app_threshold_option_t const * p_warn_ov = app_select_threshold("Select OV warning threshold");
    if (NULL == p_warn_ov)
    {
        APP_PRINT("Configure threshold canceled.\r\n");

        return;
    }

    APP_PRINT("\r\nSelected rail: %s\r\n", p_rail->p_name);
    APP_PRINT("  UV warning threshold: %s\r\n", p_warn_uv->p_name);
    APP_PRINT("  OV warning threshold: %s\r\n", p_warn_ov->p_name);

    if (!app_confirm("Confirm threshold change?"))
    {
        APP_PRINT("Configure threshold canceled.\r\n");

        return;
    }

    pmic_threshold_cfg_t threshold_cfg =
    {
        .rail    = p_rail->rail,
        .warn_uv = p_warn_uv->value,
        .warn_ov = p_warn_ov->value,
        .sev_uv  = (uint8_t) PMIC_RAA271082_RAIL_THRESH_12PCT, /* RAA271082 severe UV fixed -20% */
        .sev_ov  = (uint8_t) PMIC_RAA271082_RAIL_THRESH_12PCT, /* RAA271082 severe OV fixed +20% */
    };

    pmic_threshold_t list =
    {
        .rail_count   = 1U,
        .p_thresholds = &threshold_cfg,
    };

    fsp_err_t err = RM_PMIC_ThresholdSet(&g_pmic0_ctrl, &list);
    app_print_result("Configure threshold", err);
}

/* [E] Configure spread spectrum */
static void app_feature_configure_spread_spectrum (void)
{
    char     line[UART_RX_LINE_SIZE] = {0};
    uint32_t selection               = 0U;

    APP_PRINT("\r\nFeature: Configure spread spectrum\r\n");
    APP_PRINT("RAA271082 supports 8 spread-spectrum options at 2.2 MHz switching freq [4]:\r\n");

    if (!app_require_pmic_open())
    {
        return;
    }

    APP_PRINT("[0] Disabled (fixed 2.2 MHz)\r\n");
    APP_PRINT("[1] Two-slope modulation, 9.13 kHz\r\n");
    APP_PRINT("[2] Pseudo-random dwell 1..8 cycles\r\n");
    APP_PRINT("[3] Pseudo-random dwell 4..32 cycles, 4-cycle increments\r\n");
    APP_PRINT("[4] Triangular modulation, 8.85 kHz\r\n");
    APP_PRINT("[5] Fixed dwell of 4 cycles, pseudo-random frequency\r\n");
    APP_PRINT("[6] Fixed dwell of 8 cycles, pseudo-random frequency\r\n");
    APP_PRINT("[7] Fixed dwell of 24 cycles, pseudo-random frequency\r\n");
    APP_PRINT("[B] Back\r\n");
    APP_PRINT("Enter selection: ");

    if (!app_read_line(line, sizeof(line)))
    {
        return;
    }

    char * p_selection = app_trim(line);
    if ('B' == (char) toupper((unsigned char) p_selection[0]))
    {
        APP_PRINT("Configure spread spectrum canceled.\r\n");

        return;
    }

    if (!app_parse_uint32(p_selection, 7U, &selection))
    {
        APP_PRINT("Invalid spread-spectrum selection.\r\n");

        return;
    }

    APP_PRINT("Selected spread-spectrum mode: %u\r\n", (unsigned int) selection);
    if (!app_confirm("Confirm spread-spectrum change?"))
    {
        APP_PRINT("Configure spread spectrum canceled.\r\n");

        return;
    }

    fsp_err_t err = RM_PMIC_SpreadSpectrumSet(&g_pmic0_ctrl, (pmic_algorithm_t) selection);
    app_print_result("Configure spread spectrum", err);
}

/* [K] Configure GPIO pin mode */
static void app_feature_configure_gpio (void)
{
    char line[UART_RX_LINE_SIZE] = {0};

    APP_PRINT("\r\nFeature: Configure GPIO pin mode\r\n");
    APP_PRINT("RAA271082 GPIO supports 6 modes [3]:\r\n");

    if (!app_require_pmic_open())
    {
        return;
    }

    APP_PRINT("[0] Output: Initialization status\r\n");
    APP_PRINT("[1] Output: Low\r\n");
    APP_PRINT("[2] Output: High\r\n");
    APP_PRINT("[3] Output: Fault indicator\r\n");
    APP_PRINT("[4] Output: 2.2 MHz clock\r\n");
    APP_PRINT("[5] Input: WWDT kick input\r\n");
    APP_PRINT("[B] Back\r\n");
    APP_PRINT("Enter selection: ");

    if (!app_read_line(line, sizeof(line)))
    {
        return;
    }

    char * p_selection = app_trim(line);
    if ('B' == (char) toupper((unsigned char) p_selection[0]))
    {
        APP_PRINT("Configure GPIO canceled.\r\n");

        return;
    }

    uint32_t mode_value = 0U;
    if (!app_parse_uint32(p_selection, 5U, &mode_value))
    {
        APP_PRINT("Invalid GPIO mode selection.\r\n");

        return;
    }

    char const * p_mode_names[] =
    {
        "OUT_INITIALIZATION", "OUT_LOW",                   "OUT_HIGH",
        "OUT_FAULT",          "OUT_CLOCK_2_2MHZ",          "IN_KICK_WWDT"
    };

    APP_PRINT("Selected GPIO mode: [%u] %s\r\n", (unsigned int) mode_value, p_mode_names[mode_value]);

    if (!app_confirm("Confirm GPIO configuration?"))
    {
        APP_PRINT("Configure GPIO canceled.\r\n");

        return;
    }

    pmic_pin_config_t pin_cfg =
    {
        .pin   = PMIC_PIN_GPIO,
        .value = (uint8_t) mode_value,
    };

    fsp_err_t err = RM_PMIC_PinConfig(&g_pmic0_ctrl, &pin_cfg);
    app_print_result("Configure GPIO pin", err);

    /* Cache GPIO mode for interrupt handler to decide warning vs normal */
    if (FSP_SUCCESS == err)
    {
        g_pmic_gpio_current_mode = (uint8_t) mode_value;
        APP_PRINT("Note: GPIO mode cached for IRQ handler. Falling-edge events\r\n");
        APP_PRINT("      on MCU pin 0x%08X will be reported via UART.\r\n", (unsigned int) APP_PMIC_GPIO_IRQ_PIN);
    }
}

/* [L] Configure RSTB pin mode */
static void app_feature_configure_rstb (void)
{
    char line[UART_RX_LINE_SIZE] = {0};

    APP_PRINT("\r\nFeature: Configure RSTB pin mode\r\n");
    APP_PRINT("RAA271082 RSTB supports 2 modes [3]:\r\n");

    if (!app_require_pmic_open())
    {
        return;
    }

    APP_PRINT("[0] RST_FAULT - RSTB asserts low on configured faults\r\n");
    APP_PRINT("[1] RST_TRIGGER - Immediately trigger reset via RSTB pulse\r\n");
    APP_PRINT("[B] Back\r\n");
    APP_PRINT("Enter selection: ");

    if (!app_read_line(line, sizeof(line)))
    {
        return;
    }

    char * p_selection = app_trim(line);
    if ('B' == (char) toupper((unsigned char) p_selection[0]))
    {
        APP_PRINT("Configure RSTB canceled.\r\n");

        return;
    }

    uint32_t mode_value = 0U;
    if (!app_parse_uint32(p_selection, 1U, &mode_value))
    {
        APP_PRINT("Invalid RSTB mode selection.\r\n");

        return;
    }

    char const * p_mode_name = (0U == mode_value) ? "RST_FAULT" : "RST_TRIGGER";
    APP_PRINT("Selected RSTB mode: [%u] %s\r\n", (unsigned int) mode_value, p_mode_name);

    if (1U == mode_value)
    {
        APP_PRINT("Warning: RST_TRIGGER will immediately reset the PMIC!\r\n");
    }

    if (!app_confirm("Confirm RSTB configuration?"))
    {
        APP_PRINT("Configure RSTB canceled.\r\n");

        return;
    }

    pmic_pin_config_t pin_cfg =
    {
        .pin   = PMIC_PIN_RSTB,
        .value = (uint8_t) mode_value,
    };

    fsp_err_t err = RM_PMIC_PinConfig(&g_pmic0_ctrl, &pin_cfg);
    app_print_result("Configure RSTB pin", err);
}

/* [F] Configure and start WWDT */
static void app_feature_configure_start_watchdog (void)
{
    char     line[UART_RX_LINE_SIZE] = {0};
    uint32_t fast_count              = 0U;
    uint32_t slow_count              = 0U;

    APP_PRINT("\r\nFeature: Configure and start WWDT (Window Watchdog Timer)\r\n");

    if (!app_require_pmic_open())
    {
        return;
    }

    APP_PRINT("RAA271082 WWDT configuration [4]:\r\n");
    APP_PRINT("  - Lower-window count (too-fast threshold): 0-15 ticks\r\n");
    APP_PRINT("  - Upper-window count (too-slow threshold): 0-15 ticks\r\n");
    APP_PRINT("  - Restart fault triggered at 2x upper window period\r\n");
    APP_PRINT("  - Tick units configured via generated config (10us/100us/1ms/10ms/100ms/1s)\r\n\r\n");

    APP_PRINT("Enter lower-window count (too-fast), 0-15: ");
    if (!app_read_line(line, sizeof(line)))
    {
        return;
    }

    if (!app_parse_uint32(app_trim(line), 15U, &fast_count))
    {
        APP_PRINT("Invalid lower-window count.\r\n");

        return;
    }

    APP_PRINT("Enter upper-window count (too-slow), 0-15: ");
    if (!app_read_line(line, sizeof(line)))
    {
        return;
    }

    if (!app_parse_uint32(app_trim(line), 15U, &slow_count))
    {
        APP_PRINT("Invalid upper-window count.\r\n");

        return;
    }

    if (fast_count >= slow_count)
    {
        APP_PRINT("Error: lower-window count must be less than upper-window count.\r\n");

        return;
    }

    pmic_wdt_mode_t cfg =
    {
        .slow_count_tick = (uint8_t) slow_count,
        .fast_count_tick = (uint8_t) fast_count,
        .enable_wdt      = true,
    };

    APP_PRINT("\r\nSelected WWDT parameters:\r\n");
    APP_PRINT("  Lower-window count : %u\r\n", (unsigned int) cfg.fast_count_tick);
    APP_PRINT("  Upper-window count : %u\r\n", (unsigned int) cfg.slow_count_tick);
    APP_PRINT("  Kick mode          : as generated config (GPIO falling/rising or I2C kick)\r\n");
    APP_PRINT("Warning: after WWDT start, refresh it inside the window or stop it via [I].\r\n");

    if (!app_confirm("Confirm WWDT start?"))
    {
        APP_PRINT("Configure and start WWDT canceled.\r\n");

        return;
    }

    fsp_err_t err = RM_PMIC_WdtConfigure(&g_pmic0_ctrl, &cfg);
    app_print_result("Configure and start WWDT", err);
}

/* [G] Refresh WWDT (I2C kick = 0x2A) */
static void app_feature_refresh_watchdog (void)
{
    APP_PRINT("\r\nFeature: Refresh WWDT\r\n");
    APP_PRINT("Writes 0x2A to KICK_REG (0xA3) - only valid in I2C kick mode [1].\r\n");

    if (!app_require_pmic_open())
    {
        return;
    }

    fsp_err_t err = RM_PMIC_WdtRefresh(&g_pmic0_ctrl);
    app_print_result("Refresh WWDT", err);
}

/* [I] Stop WWDT */
static void app_feature_stop_watchdog (void)
{
    APP_PRINT("\r\nFeature: Stop WWDT\r\n");

    if (!app_require_pmic_open())
    {
        return;
    }

    if (!app_confirm("Confirm stop WWDT?"))
    {
        APP_PRINT("Stop WWDT canceled.\r\n");

        return;
    }

    pmic_wdt_mode_t cfg =
    {
        .slow_count_tick = 0U,
        .fast_count_tick = 0U,
        .enable_wdt      = false,
    };

    fsp_err_t err = RM_PMIC_WdtConfigure(&g_pmic0_ctrl, &cfg);
    app_print_result("Stop WWDT", err);
}

/* [J] Register tools (raw read/write) */
static void app_feature_register_tools (void)
{
    if (!app_require_pmic_open())
    {
        return;
    }

    while (true)
    {
        char line[UART_RX_LINE_SIZE] = {0};

        APP_PRINT("\r\nAdvanced Register Tools (RAA271082 address range 0x60-0xFE) [1]:\r\n");
        APP_PRINT("[1] Read register\r\n");
        APP_PRINT("[2] Write register\r\n");
        APP_PRINT("[3] Read register block (range)\r\n");
        APP_PRINT("[B] Back\r\n");
        APP_PRINT("Enter selection: ");

        if (!app_read_line(line, sizeof(line)))
        {
            return;
        }

        char * p_selection = app_trim(line);
        char   selection   = (char) toupper((unsigned char) p_selection[0]);

        if ('B' == selection)
        {
            return;
        }
        else if ('1' == selection)
        {
            uint32_t reg = 0U;

            APP_PRINT("Enter register address (0x60-0xFE): ");
            if (!app_read_line(line, sizeof(line)))
            {
                return;
            }

            if (!app_parse_uint32(app_trim(line), APP_REG_ADDR_MAX, &reg))
            {
                APP_PRINT("Invalid register address.\r\n");
                continue;
            }

            uint8_t   data = 0U;
            fsp_err_t err  = RM_PMIC_Read(&g_pmic0_ctrl, (uint16_t) reg, &data);
            if (FSP_SUCCESS == err)
            {
                APP_PRINT("Read register 0x%03X = 0x%02X (bin: ", (unsigned int) reg, (unsigned int) data);
                for (int b = 7; b >= 0; b--)
                {
                    APP_PRINT("%c", (data & (1U << b)) ? '1' : '0');
                }

                APP_PRINT(")\r\n");
            }
            else
            {
                APP_PRINT("Read register 0x%03X FAILED: %s\r\n", (unsigned int) reg, app_err_name(err));
            }
        }
        else if ('2' == selection)
        {
            uint32_t reg  = 0U;
            uint32_t data = 0U;

            APP_PRINT("Enter register address (0x60-0xFE): ");
            if (!app_read_line(line, sizeof(line)))
            {
                return;
            }

            if (!app_parse_uint32(app_trim(line), APP_REG_ADDR_MAX, &reg))
            {
                APP_PRINT("Invalid register address.\r\n");
                continue;
            }

            APP_PRINT("Enter byte value (0x00-0xFF): ");
            if (!app_read_line(line, sizeof(line)))
            {
                return;
            }

            if (!app_parse_uint32(app_trim(line), APP_REG_BYTE_MAX, &data))
            {
                APP_PRINT("Invalid byte value.\r\n");
                continue;
            }

            APP_PRINT("Selected write: register 0x%03X = 0x%02X\r\n", (unsigned int) reg, (unsigned int) data);

            APP_PRINT("Warning: raw register write may affect CRC and trigger faults [4].\r\n");
            if (!app_confirm("Confirm raw register write?"))
            {
                APP_PRINT("Register write canceled.\r\n");
                continue;
            }

            fsp_err_t err = RM_PMIC_Write(&g_pmic0_ctrl, (uint16_t) reg, (uint8_t) data);
            app_print_result("Write register", err);
        }
        else if ('3' == selection)
        {
            uint32_t start_reg = 0U;
            uint32_t end_reg   = 0U;

            APP_PRINT("Enter start address (0x60-0xFE): ");
            if (!app_read_line(line, sizeof(line)))
            {
                return;
            }

            if (!app_parse_uint32(app_trim(line), APP_REG_ADDR_MAX, &start_reg))
            {
                APP_PRINT("Invalid start address.\r\n");
                continue;
            }

            APP_PRINT("Enter end address (>= start, 0x60-0xFE): ");
            if (!app_read_line(line, sizeof(line)))
            {
                return;
            }

            if (!app_parse_uint32(app_trim(line), APP_REG_ADDR_MAX, &end_reg))
            {
                APP_PRINT("Invalid end address.\r\n");
                continue;
            }

            if (end_reg < start_reg)
            {
                APP_PRINT("End address must be >= start address.\r\n");
                continue;
            }

            APP_PRINT("\r\nRegister block dump 0x%03X..0x%03X:\r\n", (unsigned int) start_reg, (unsigned int) end_reg);
            APP_PRINT("  Addr | Hex  | Binary\r\n");
            APP_PRINT("  -----+------+----------\r\n");

            for (uint32_t r = start_reg; r <= end_reg; r++)
            {
                uint8_t   data = 0U;
                fsp_err_t err  = RM_PMIC_Read(&g_pmic0_ctrl, (uint16_t) r, &data);
                if (FSP_SUCCESS == err)
                {
                    APP_PRINT("  0x%03X| 0x%02X | ", (unsigned int) r, (unsigned int) data);
                    for (int b = 7; b >= 0; b--)
                    {
                        APP_PRINT("%c", (data & (1U << b)) ? '1' : '0');
                    }

                    APP_PRINT("\r\n");
                }
                else
                {
                    APP_PRINT("  0x%03X| FAIL | %s\r\n", (unsigned int) r, app_err_name(err));
                }
            }
        }
        else
        {
            APP_PRINT("Invalid register tool selection.\r\n");
        }
    }
}

/***********************************************************************************************************************
 * Utility Helpers
 **********************************************************************************************************************/

static bool app_require_pmic_open (void)
{
    if (!g_pmic_open)
    {
        APP_PRINT("PMIC communication is not initialized. Run [1] Initialize PMIC communication first.\r\n");

        return false;
    }

    return true;
}

static bool app_read_line (char * p_line, uint32_t line_size)
{
    if ((NULL == p_line) || (0U == line_size))
    {
        return false;
    }

    while (!g_uart_rx_line_ready)
    {
        app_pmic_gpio_irq_check();
    }

    uint32_t i = 0U;
    for ( ; (i < (line_size - 1U)) && ('\0' != g_uart_rx_line[i]); i++)
    {
        p_line[i] = g_uart_rx_line[i];
    }

    p_line[i] = '\0';

    g_uart_rx_line_ready = false;

    if (g_uart_rx_overflow)
    {
        g_uart_rx_overflow = false;
        APP_PRINT("\r\nWarning: command buffer overflow. Input was reset.\r\n");

        return false;
    }

    APP_PRINT("\r\n");

    return true;
}

static char * app_trim (char * p_text)
{
    if (NULL == p_text)
    {
        return p_text;
    }

    while (isspace((unsigned char) *p_text))
    {
        p_text++;
    }

    char * p_end = p_text + strlen(p_text);
    while ((p_end > p_text) && isspace((unsigned char) p_end[-1]))
    {
        p_end--;
    }

    *p_end = '\0';

    return p_text;
}

static bool app_parse_uint32 (char const * p_text, uint32_t max_value, uint32_t * p_value)
{
    if ((NULL == p_text) || (NULL == p_value) || ('\0' == p_text[0]))
    {
        return false;
    }

    char        * end_ptr = NULL;
    unsigned long parsed  = strtoul(p_text, &end_ptr, 0);
    if (end_ptr == p_text)
    {
        return false;
    }

    while (isspace((unsigned char) *end_ptr))
    {
        end_ptr++;
    }

    if (('\0' != *end_ptr) || (parsed > (unsigned long) max_value))
    {
        return false;
    }

    *p_value = (uint32_t) parsed;

    return true;
}

static bool app_confirm (char const * p_prompt)
{
    char line[UART_RX_LINE_SIZE] = {0};

    APP_PRINT("%s [y/N]: ", p_prompt);
    if (!app_read_line(line, sizeof(line)))
    {
        return false;
    }

    char * p_answer = app_trim(line);

    return 'Y' == (char) toupper((unsigned char) p_answer[0]);
}

static void app_print_result (char const * p_action, fsp_err_t err)
{
    if (FSP_SUCCESS == err)
    {
        APP_PRINT("%s result: SUCCESS\r\n", p_action);
    }
    else
    {
        APP_PRINT("%s result: FAIL, error: %s\r\n", p_action, app_err_name(err));
    }
}

static char const * app_err_name (fsp_err_t err)
{
    switch (err)
    {
        case FSP_SUCCESS:

            return "FSP_SUCCESS";

        case FSP_ERR_ASSERTION:

            return "FSP_ERR_ASSERTION";

        case FSP_ERR_INVALID_POINTER:

            return "FSP_ERR_INVALID_POINTER";

        case FSP_ERR_INVALID_ARGUMENT:

            return "FSP_ERR_INVALID_ARGUMENT";

        case FSP_ERR_INVALID_CHANNEL:

            return "FSP_ERR_INVALID_CHANNEL";

        case FSP_ERR_INVALID_MODE:

            return "FSP_ERR_INVALID_MODE";

        case FSP_ERR_UNSUPPORTED:

            return "FSP_ERR_UNSUPPORTED";

        case FSP_ERR_NOT_OPEN:

            return "FSP_ERR_NOT_OPEN";

        case FSP_ERR_IN_USE:

            return "FSP_ERR_IN_USE";

        case FSP_ERR_OUT_OF_MEMORY:

            return "FSP_ERR_OUT_OF_MEMORY";

        case FSP_ERR_HW_LOCKED:

            return "FSP_ERR_HW_LOCKED";

        case FSP_ERR_TIMEOUT:

            return "FSP_ERR_TIMEOUT";

        case FSP_ERR_ABORTED:

            return "FSP_ERR_ABORTED";

        case FSP_ERR_WRITE_FAILED:

            return "FSP_ERR_WRITE_FAILED";

        case FSP_ERR_NOT_INITIALIZED:

            return "FSP_ERR_NOT_INITIALIZED";

        case FSP_ERR_ALREADY_OPEN:

            return "FSP_ERR_ALREADY_OPEN";

        case FSP_ERR_INVALID_ADDRESS:

            return "FSP_ERR_INVALID_ADDRESS";

        case FSP_ERR_INVALID_DATA:

            return "FSP_ERR_INVALID_DATA";

        case FSP_ERR_OVERFLOW:

            return "FSP_ERR_OVERFLOW";

        case FSP_ERR_UNDERFLOW:

            return "FSP_ERR_UNDERFLOW";

        default:

            return "FSP_ERR_UNKNOWN";
    }
}

static fsp_err_t app_read_named_register (uint16_t reg, char const * p_name, uint8_t * p_data)
{
    fsp_err_t err = RM_PMIC_Read(&g_pmic0_ctrl, reg, p_data);

    if (FSP_SUCCESS == err)
    {
        APP_PRINT("Read %-22s (0x%03X), result: SUCCESS, data: 0x%02X\r\n",
                  p_name,
                  (unsigned int) reg,
                  (unsigned int) *p_data);
    }
    else
    {
        APP_PRINT("Read %-22s (0x%03X), result: FAIL, error: %s\r\n", p_name, (unsigned int) reg, app_err_name(err));
    }

    return err;
}

/***********************************************************************************************************************
 * Utility: Print the fault records in a table format.
 **********************************************************************************************************************/
static void app_print_fault_records (pmic_fault_status_t const * p_status)
{
    APP_PRINT("\r\nFault Status Records:\r\n");
    APP_PRINT("  Index | Reg ID | Mask | Current | Decoded\r\n");
    APP_PRINT("  ------+--------+------+---------+----------------------------\r\n");

    for (uint32_t i = 0U; i < p_status->fault_count; i++)
    {
        uint8_t flt_id  = (uint8_t) p_status->p_fault_info[i].fault_status;
        uint8_t mask    = p_status->p_fault_info[i].fault_status_mask;
        uint8_t current = p_status->p_fault_info[i].fault_current;

        APP_PRINT("  %5u | FLT_%-2u | 0x%02X | 0x%02X    | ", (unsigned int) (i + 1U), (unsigned int) (flt_id + 1U),
                  (unsigned int) mask, (unsigned int) current);

        if (0U == current)
        {
            APP_PRINT("No active faults\r\n");
            continue;
        }

        /* Decode according to each fault register of the RAA271082. [1] */
        switch ((pmic_raa271082_fault_status_t) flt_id)
        {
            case PMIC_RAA271082_FAULT_STATUS_1:
            {
                /* FAULT_STATUS_1 (0x80): Buck1 + OT [1] */
                if ((current & RAA271082_FLT_STATUS_1_OT_FAULT_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("OT ");
                }

                if ((current & RAA271082_FLT_STATUS_1_BUCK1_SEVERE_UV_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("B1_SEV_UV ");
                }

                if ((current & RAA271082_FLT_STATUS_1_BUCK1_SEVERE_OV_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("B1_SEV_OV ");
                }

                if ((current & RAA271082_FLT_STATUS_1_BUCK1_NOC_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("B1_NOC ");
                }

                if ((current & RAA271082_FLT_STATUS_1_BUCK1_OC2_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("B1_OC2 ");
                }

                if ((current & RAA271082_FLT_STATUS_1_BUCK1_OC1_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("B1_OC1 ");
                }

                if ((current & RAA271082_FLT_STATUS_1_BUCK1_OV_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("B1_OV ");
                }

                if ((current & RAA271082_FLT_STATUS_1_BUCK1_UV_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("B1_UV ");
                }

                break;
            }

            case PMIC_RAA271082_FAULT_STATUS_2:
            {
                /* FAULT_STATUS_2 (0x81): Buck2 + Buck3 [1] */
                if ((current & RAA271082_FLT_STATUS_2_BUCK3_NOC_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("B3_NOC ");
                }

                if ((current & RAA271082_FLT_STATUS_2_BUCK3_OC_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("B3_OC ");
                }

                if ((current & RAA271082_FLT_STATUS_2_BUCK3_OV_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("B3_OV ");
                }

                if ((current & RAA271082_FLT_STATUS_2_BUCK3_UV_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("B3_UV ");
                }

                if ((current & RAA271082_FLT_STATUS_2_BUCK2_NOC_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("B2_NOC ");
                }

                if ((current & RAA271082_FLT_STATUS_2_BUCK2_OC_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("B2_OC ");
                }

                if ((current & RAA271082_FLT_STATUS_2_BUCK2_OV_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("B2_OV ");
                }

                if ((current & RAA271082_FLT_STATUS_2_BUCK2_UV_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("B2_UV ");
                }

                break;
            }

            case PMIC_RAA271082_FAULT_STATUS_3:
            {
                /* FAULT_STATUS_3 (0x82): LDO4 + BIST [1] */
                if ((current & RAA271082_FLT_STATUS_3_BIST_FAIL_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("BIST_FAIL ");
                }

                if ((current & RAA271082_FLT_STATUS_3_LDO4_OC_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("LDO4_OC ");
                }

                if ((current & RAA271082_FLT_STATUS_3_LDO4_OV_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("LDO4_OV ");
                }

                if ((current & RAA271082_FLT_STATUS_3_LDO4_UV_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("LDO4_UV ");
                }

                break;
            }

            case PMIC_RAA271082_FAULT_STATUS_4:
            {
                /* FAULT_STATUS_4 (0x83): WDT + CRC + Sequence + VDAC [1] */
                if ((current & RAA271082_FLT_STATUS_4_VDAC21_GT90_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("VDAC21>90 ");
                }

                if ((current & RAA271082_FLT_STATUS_4_VDAC12_GT90_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("VDAC12>90 ");
                }

                if ((current & RAA271082_FLT_STATUS_4_I2C_CRC_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("I2C_CRC ");
                }

                if ((current & RAA271082_FLT_STATUS_4_CRC_RECHECK_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("CRC_RECHECK ");
                }

                if ((current & RAA271082_FLT_STATUS_4_SEQ_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("SEQ ");
                }

                if ((current & RAA271082_FLT_STATUS_4_WDT_RESTART_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("WDT_RESTART ");
                }

                if ((current & RAA271082_FLT_STATUS_4_WDT_SLOW_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("WDT_SLOW ");
                }

                if ((current & RAA271082_FLT_STATUS_4_WDT_FAST_Msk) != APP_RESET_VALUE)
                {
                    APP_PRINT("WDT_FAST ");
                }

                break;
            }

            default:
            {
                APP_PRINT("Unknown fault register");
                break;
            }
        }

        APP_PRINT("\r\n");
    }
}

/***********************************************************************************************************************
 * Utility: Return the voltage name based on the rail and level code.
 **********************************************************************************************************************/
static char const * app_voltage_name (uint8_t rail, uint8_t level)
{
    switch ((pmic_raa271082_target_rail_t) rail)
    {
        case PMIC_RAA271082_TARGET_RAIL_1:
        {
            /* Rail 1 (Buck1): 2.80V .. 5.05V [3] */
            switch ((pmic_raa271082_rail1_t) level)
            {
                case PMIC_RAA271082_RAIL1_V2_80:

                    return "2.80 V";

                case PMIC_RAA271082_RAIL1_V2_85:

                    return "2.85 V";

                case PMIC_RAA271082_RAIL1_V2_90:

                    return "2.90 V";

                case PMIC_RAA271082_RAIL1_V2_95:

                    return "2.95 V";

                case PMIC_RAA271082_RAIL1_V3_00:

                    return "3.00 V";

                case PMIC_RAA271082_RAIL1_V3_05:

                    return "3.05 V";

                case PMIC_RAA271082_RAIL1_V3_10:

                    return "3.10 V";

                case PMIC_RAA271082_RAIL1_V3_15:

                    return "3.15 V";

                case PMIC_RAA271082_RAIL1_V3_20:

                    return "3.20 V";

                case PMIC_RAA271082_RAIL1_V3_25:

                    return "3.25 V";

                case PMIC_RAA271082_RAIL1_V3_30:

                    return "3.30 V";

                case PMIC_RAA271082_RAIL1_V3_35:

                    return "3.35 V";

                case PMIC_RAA271082_RAIL1_V3_40:

                    return "3.40 V";

                case PMIC_RAA271082_RAIL1_V3_50:

                    return "3.50 V";

                case PMIC_RAA271082_RAIL1_V3_60:

                    return "3.60 V (default)";

                case PMIC_RAA271082_RAIL1_V3_70:

                    return "3.70 V";

                case PMIC_RAA271082_RAIL1_V3_80:

                    return "3.80 V";

                case PMIC_RAA271082_RAIL1_V5_00:

                    return "5.00 V";

                case PMIC_RAA271082_RAIL1_V5_05:

                    return "5.05 V";

                default:

                    return "Unknown level";
            }
        }

        case PMIC_RAA271082_TARGET_RAIL_2:
        {
            /* Rail 2 (Buck2): 0.85V .. 3.30V [3] */
            switch ((pmic_raa271082_rail2_t) level)
            {
                case PMIC_RAA271082_RAIL2_V0_85:

                    return "0.85 V";

                case PMIC_RAA271082_RAIL2_V1_00:

                    return "1.00 V";

                case PMIC_RAA271082_RAIL2_V1_20:

                    return "1.20 V";

                case PMIC_RAA271082_RAIL2_V1_50:

                    return "1.50 V";

                case PMIC_RAA271082_RAIL2_V1_80:

                    return "1.80 V (default)";

                case PMIC_RAA271082_RAIL2_V2_50:

                    return "2.50 V";

                case PMIC_RAA271082_RAIL2_V3_30:

                    return "3.30 V";

                default:

                    return "Other level";
            }
        }

        case PMIC_RAA271082_TARGET_RAIL_3:
        {
            /* Rail 3 (Buck3): 0.85V .. 3.30V [3] */
            switch ((pmic_raa271082_rail3_t) level)
            {
                case PMIC_RAA271082_RAIL3_V0_85:

                    return "0.85 V";

                case PMIC_RAA271082_RAIL3_V1_00:

                    return "1.00 V";

                case PMIC_RAA271082_RAIL3_V1_20:

                    return "1.20 V (default)";

                case PMIC_RAA271082_RAIL3_V1_50:

                    return "1.50 V";

                case PMIC_RAA271082_RAIL3_V1_80:

                    return "1.80 V";

                case PMIC_RAA271082_RAIL3_V2_50:

                    return "2.50 V";

                case PMIC_RAA271082_RAIL3_V3_30:

                    return "3.30 V";

                default:

                    return "Other level";
            }
        }

        case PMIC_RAA271082_TARGET_RAIL_4:
        {
            /* Rail 4 (LDO4): 2.70V .. 3.40V [3] */
            switch ((pmic_raa271082_rail4_t) level)
            {
                case PMIC_RAA271082_RAIL4_V2_70:

                    return "2.70 V";

                case PMIC_RAA271082_RAIL4_V2_80:

                    return "2.80 V";

                case PMIC_RAA271082_RAIL4_V3_00:

                    return "3.00 V";

                case PMIC_RAA271082_RAIL4_V3_20:

                    return "3.20 V";

                case PMIC_RAA271082_RAIL4_V3_30:

                    return "3.30 V (default)";

                case PMIC_RAA271082_RAIL4_V3_40:

                    return "3.40 V";

                default:

                    return "Other level";
            }
        }

        default:
        {
            return "Unknown rail";
        }
    }
}

/***********************************************************************************************************************
 * Utility: Select a rail (Buck1/2/3 or LDO4).
 **********************************************************************************************************************/
static app_rail_option_t const * app_select_rail (void)
{
    char line[UART_RX_LINE_SIZE] = {0};

    APP_PRINT("\r\nSelect output rail:\r\n");
    for (uint32_t i = 0U; i < (sizeof(g_output_rails) / sizeof(g_output_rails[0])); i++)
    {
        APP_PRINT("[%c] %s\r\n", g_output_rails[i].option, g_output_rails[i].p_name);
    }

    APP_PRINT("[B] Back\r\n");
    APP_PRINT("Enter selection: ");

    if (!app_read_line(line, sizeof(line)))
    {
        return NULL;
    }

    char selection = (char) toupper((unsigned char) app_trim(line)[0]);
    if ('B' == selection)
    {
        return NULL;
    }

    for (uint32_t i = 0U; i < (sizeof(g_output_rails) / sizeof(g_output_rails[0])); i++)
    {
        if (selection == g_output_rails[i].option)
        {
            return &g_output_rails[i];
        }
    }

    APP_PRINT("Invalid rail selection.\r\n");

    return NULL;
}

/***********************************************************************************************************************
 * Utility: Select the voltage corresponding to each rail
 * Each rail has a different voltage table according to the RAA271082 datasheet [4]
 **********************************************************************************************************************/
static app_voltage_option_t const * app_select_voltage_for_rail (uint8_t rail)
{
    char line[UART_RX_LINE_SIZE]           = {0};
    app_voltage_option_t const * p_options = NULL;
    uint32_t     count       = 0U;
    char const * p_rail_name = "";

    switch ((pmic_raa271082_target_rail_t) rail)
    {
        case PMIC_RAA271082_TARGET_RAIL_1:
        {
            p_options   = g_rail1_voltages;
            count       = sizeof(g_rail1_voltages) / sizeof(g_rail1_voltages[0]);
            p_rail_name = "Buck1 (2.80V-5.05V)";
            break;
        }

        case PMIC_RAA271082_TARGET_RAIL_2:
        {
            p_options   = g_rail2_voltages;
            count       = sizeof(g_rail2_voltages) / sizeof(g_rail2_voltages[0]);
            p_rail_name = "Buck2 (0.85V-3.30V)";
            break;
        }

        case PMIC_RAA271082_TARGET_RAIL_3:
        {
            p_options   = g_rail3_voltages;
            count       = sizeof(g_rail3_voltages) / sizeof(g_rail3_voltages[0]);
            p_rail_name = "Buck3 (0.85V-3.30V)";
            break;
        }

        case PMIC_RAA271082_TARGET_RAIL_4:
        {
            p_options   = g_rail4_voltages;
            count       = sizeof(g_rail4_voltages) / sizeof(g_rail4_voltages[0]);
            p_rail_name = "LDO4 (2.70V-3.40V)";
            break;
        }

        default:
        {
            APP_PRINT("Invalid rail for voltage selection.\r\n");

            return NULL;
        }
    }

    APP_PRINT("\r\nSelect voltage for %s:\r\n", p_rail_name);
    for (uint32_t i = 0U; i < count; i++)
    {
        APP_PRINT("[%c] %s\r\n", p_options[i].option, p_options[i].p_name);
    }

    APP_PRINT("[B] Back\r\n");
    APP_PRINT("Enter selection: ");

    if (!app_read_line(line, sizeof(line)))
    {
        return NULL;
    }

    char selection = (char) toupper((unsigned char) app_trim(line)[0]);
    if ('B' == selection)
    {
        return NULL;
    }

    for (uint32_t i = 0U; i < count; i++)
    {
        if (selection == p_options[i].option)
        {
            return &p_options[i];
        }
    }

    APP_PRINT("Invalid voltage selection.\r\n");

    return NULL;
}

/***********************************************************************************************************************
 * Utility: Select threshold option (UV/OV)
 * RAA271082 support 4 level: ±4%, ±6%, ±8%, ±12% [4]
 **********************************************************************************************************************/
static app_threshold_option_t const * app_select_threshold (char const * p_prompt)
{
    char line[UART_RX_LINE_SIZE] = {0};

    APP_PRINT("\r\n%s:\r\n", p_prompt);
    for (uint32_t i = 0U; i < (sizeof(g_thresholds) / sizeof(g_thresholds[0])); i++)
    {
        APP_PRINT("[%c] %s\r\n", g_thresholds[i].option, g_thresholds[i].p_name);
    }

    APP_PRINT("[B] Back\r\n");
    APP_PRINT("Enter selection: ");

    if (!app_read_line(line, sizeof(line)))
    {
        return NULL;
    }

    char selection = (char) toupper((unsigned char) app_trim(line)[0]);
    if ('B' == selection)
    {
        return NULL;
    }

    for (uint32_t i = 0U; i < (sizeof(g_thresholds) / sizeof(g_thresholds[0])); i++)
    {
        if (selection == g_thresholds[i].option)
        {
            return &g_thresholds[i];
        }
    }

    APP_PRINT("Invalid threshold selection.\r\n");

    return NULL;
}

void pmic_gpio_irq_callback (pmic_callback_args_t * p_args)
{
    FSP_PARAMETER_NOT_USED(p_args);

    /* Keep ISR minimal: just signal main loop. UART printing is not safe here. */
    g_pmic_gpio_irq_pending = true;
    g_pmic_gpio_irq_count++;
}

static char const * app_gpio_mode_name (uint8_t mode)
{
    switch ((pmic_raa271082_gpio_mode_t) mode)
    {
        case PMIC_RAA271082_GPIO_MODE_OUT_INITIALIZATION_MODE:

            return "OUT_INITIALIZATION";

        case PMIC_RAA271082_GPIO_MODE_OUT_LOW_MODE:

            return "OUT_LOW";

        case PMIC_RAA271082_GPIO_MODE_OUT_HIGH_MODE:

            return "OUT_HIGH";

        case PMIC_RAA271082_GPIO_MODE_OUT_FAULT_MODE:

            return "OUT_FAULT (Fault indicator)";

        case PMIC_RAA271082_GPIO_MODE_OUT_CLOCK_MODE:

            return "OUT_CLOCK_2_2MHZ";

        case PMIC_RAA271082_GPIO_MODE_IN_KICK_WWDT_MODE:

            return "IN_KICK_WWDT";

        default:

            return "UNKNOWN";
    }
}

/* Called periodically from main loop to check and dispatch pending GPIO IRQ */
static void app_pmic_gpio_irq_check (void)
{
    if (!g_pmic_gpio_irq_pending)
    {
        return;
    }

    /* Clear flag first to avoid losing a back-to-back edge while handling */
    g_pmic_gpio_irq_pending = false;

    APP_PRINT("\r\n");
    APP_PRINT("############################################################\r\n");
    APP_PRINT("# PMIC GPIO INTERRUPT detected (falling edge HIGH -> LOW)  #\r\n");
    APP_PRINT("# IRQ count           : %u\r\n", (unsigned int) g_pmic_gpio_irq_count);
    APP_PRINT("# Cached GPIO mode    : [%u] %s\r\n", (unsigned int) g_pmic_gpio_current_mode,
              app_gpio_mode_name(g_pmic_gpio_current_mode));
    APP_PRINT("############################################################\r\n");

    if (!g_pmic_open)
    {
        APP_PRINT("PMIC is not open. Interrupt noted but cannot inspect PMIC.\r\n");
        APP_PRINT("Run [1] Initialize PMIC, then re-trigger or wait for next event.\r\n");

        return;
    }

    /* Branch by current GPIO mode [1]:
     *  - OUT_FAULT_MODE  -> WARNING, allow user to inspect/clear faults.
     *  - Other modes     -> NORMAL informational notice. */
    if ((uint8_t) PMIC_RAA271082_GPIO_MODE_OUT_FAULT_MODE == g_pmic_gpio_current_mode)
    {
        app_pmic_gpio_irq_handle_fault_mode();
    }
    else
    {
        app_pmic_gpio_irq_handle_normal_mode();
    }
}

/* Mode != Fault indicator: just inform the user */
static void app_pmic_gpio_irq_handle_normal_mode (void)
{
    APP_PRINT("\r\n[INTERRUPT - NORMAL]\r\n");
    APP_PRINT("GPIO is NOT in Fault indicator mode. This edge is informational only.\r\n");
    APP_PRINT("Possible causes depending on current mode:\r\n");

    switch ((pmic_raa271082_gpio_mode_t) g_pmic_gpio_current_mode)
    {
        case PMIC_RAA271082_GPIO_MODE_OUT_INITIALIZATION_MODE:
            APP_PRINT("  - PMIC just completed initialization (GPIO drives low) [1].\r\n");
            break;

        case PMIC_RAA271082_GPIO_MODE_OUT_LOW_MODE:
            APP_PRINT("  - GPIO explicitly driven low via register 0xA4.\r\n");
            break;

        case PMIC_RAA271082_GPIO_MODE_OUT_HIGH_MODE:
            APP_PRINT("  - Unexpected: GPIO is configured high but a falling edge occurred.\r\n");
            APP_PRINT("    Check external pull-up and wiring.\r\n");
            break;

        case PMIC_RAA271082_GPIO_MODE_OUT_CLOCK_MODE:
            APP_PRINT("  - 2.2 MHz clock output (periodic edges expected) [1].\r\n");
            break;

        case PMIC_RAA271082_GPIO_MODE_IN_KICK_WWDT_MODE:
            APP_PRINT("  - GPIO configured as WWDT kick input (driven by MCU side).\r\n");
            break;

        default:
            APP_PRINT("  - Unknown mode. Check menu [K] configuration.\r\n");
            break;
    }

    APP_PRINT("No action required. Returning to main menu.\r\n");
}

/* Mode == Fault indicator: WARNING + sub-menu for inspect/clear */
static void app_pmic_gpio_irq_handle_fault_mode (void)
{
    APP_PRINT("\r\n");
    APP_PRINT("************************************************************\r\n");
    APP_PRINT("*  [INTERRUPT - WARNING]                                   *\r\n");
    APP_PRINT("*  GPIO is in FAULT INDICATOR mode.                        *\r\n");
    APP_PRINT("*  A fault has been asserted by RAA271082 [1].             *\r\n");
    APP_PRINT("*  Check FLT_GPIO_EN1/2/3 (0x8A..0x8C) to see which        *\r\n");
    APP_PRINT("*  faults are routed to GPIO [1].                          *\r\n");
    APP_PRINT("************************************************************\r\n");

    /* Sub-menu loop: 1=inspect, 2=clear, B=back */
    while (true)
    {
        char line[UART_RX_LINE_SIZE] = {0};

        APP_PRINT("\r\nGPIO Fault Interrupt Actions:\r\n");
        APP_PRINT("  [1] Inspect fault status registers (find which fault triggered)\r\n");
        APP_PRINT("  [2] Clear fault records\r\n");
        APP_PRINT("  [B] Back to main menu\r\n");
        APP_PRINT("Enter selection: ");

        if (!app_read_line(line, sizeof(line)))
        {
            return;
        }

        char selection = (char) toupper((unsigned char) app_trim(line)[0]);

        if ('B' == selection)
        {
            APP_PRINT("Returning to main menu. Note: fault remains asserted until cleared.\r\n");

            return;
        }
        else if ('1' == selection)
        {
            /* Option 1: Inspect - reuse existing fault read logic */
            APP_PRINT("\r\n--- Reading all fault status registers ---\r\n");

            pmic_fault_status_t fault_status =
            {
                .p_fault_info = g_fault_entries,
                .fault_count  = APP_FAULT_RECORD_COUNT,
            };

            fsp_err_t err = RM_PMIC_FaultStatusGet(&g_pmic0_ctrl, &fault_status);
            app_print_result("Inspect fault status (IRQ context)", err);

            if (FSP_SUCCESS == err)
            {
                app_print_fault_records(&fault_status);

                /* Hint: also check FLT_GPIO_ENx to know which faults are GPIO-routed */
                APP_PRINT("\r\nRouted-to-GPIO fault enable registers:\r\n");
                uint8_t gpio_en = 0U;
                (void) app_read_named_register(RAA271082_REG_FLT_GPIO_EN1, "FLT_GPIO_EN1", &gpio_en);
                (void) app_read_named_register(RAA271082_REG_FLT_GPIO_EN2, "FLT_GPIO_EN2", &gpio_en);
                (void) app_read_named_register(RAA271082_REG_FLT_GPIO_EN3, "FLT_GPIO_EN3", &gpio_en);
            }
        }
        else if ('2' == selection)
        {
            /* Option 2: Clear all fault records */
            APP_PRINT("\r\n--- Clear all fault records ---\r\n");
            APP_PRINT("Warning: Some faults auto-recover; others (latch-off) need EN cycle [1].\r\n");

            if (!app_confirm("Confirm clear all fault records?"))
            {
                APP_PRINT("Clear fault canceled.\r\n");
                continue;
            }

            pmic_fault_status_t fault_status =
            {
                .p_fault_info = g_fault_entries,
                .fault_count  = APP_FAULT_RECORD_COUNT,
            };

            fsp_err_t err = RM_PMIC_FaultClear(&g_pmic0_ctrl, &fault_status);
            app_print_result("Clear all fault records (IRQ context)", err);

            if (FSP_SUCCESS == err)
            {
                app_print_fault_records(&fault_status);
                APP_PRINT("\r\nNote: If GPIO is still low after clearing, the underlying\r\n");
                APP_PRINT("      condition (e.g. UV/OV) still persists. Address the root cause.\r\n");
            }
        }
        else
        {
            APP_PRINT("Invalid selection. Use [1], [2], or [B].\r\n");
        }
    }
}

/***********************************************************************************************************************
 * End of pmic_main.c
 **********************************************************************************************************************/
