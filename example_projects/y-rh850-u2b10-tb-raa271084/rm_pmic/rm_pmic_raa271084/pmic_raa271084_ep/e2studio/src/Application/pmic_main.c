#include "hal_data.h"
#include "pmic_main.h"
#include "common_utils.h"

#include <ctype.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define UART_TX_BUFFER_SIZE       (1000U)
#define UART_RX_LINE_SIZE         (80U)
#define APP_FAULT_RECORD_COUNT    (9U)
#define APP_REG_ADDR_MAX          (0x03FFU)
#define APP_REG_BYTE_MAX          (0xFFU)
#define APP_RESET_VALUE           (0U)

#if (BSP_MCU_GROUP_RH850U2Cx)
 #define APP_PMIC_STATE_PIN       BSP_IO_PORT_P06_PIN_0
#elif (BSP_MCU_GROUP_RH850U2Bx)
 #define APP_PMIC_STATE_PIN       BSP_IO_PORT_P00_PIN_0
#else

/* Select a default state pin for unsupported MCU groups. */
 #define APP_PMIC_STATE_PIN       BSP_IO_PORT_P00_PIN_0
#endif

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

typedef struct st_app_pull_down_option
{
    char         option;
    char const * p_name;
    uint32_t     enable_flag;
    uint32_t     disable_flag;
} app_pull_down_option_t;

typedef struct st_app_threshold_option
{
    char         option;
    char const * p_name;
    uint8_t      value;
} app_threshold_option_t;

static void app_print_startup_banner(void);
static void app_print_menu(void);
static void app_process_command(char command);
static void app_feature_initialize(void);
static void app_feature_read_status(void);
static void app_feature_read_faults(void);
static void app_feature_clear_faults(void);
static void app_feature_enter_state(uint32_t state, char const * p_name, bool requires_confirmation);
static void app_feature_read_output_voltage(void);
static void app_feature_set_output_voltage(void);
static void app_feature_configure_pull_down(void);
static void app_feature_configure_threshold(void);
static void app_feature_configure_spread_spectrum(void);
static void app_feature_configure_start_watchdog(void);
static void app_feature_refresh_watchdog(void);
static void app_feature_stop_watchdog(void);
static void app_feature_register_tools(void);
static void app_print_int_menu(void);
static void int_process_command(char command);

static bool                           app_require_pmic_open(void);
static bool                           app_read_line(char * p_line, uint32_t line_size);
static char                         * app_trim(char * p_text);
static bool                           app_parse_uint32(char const * p_text, uint32_t max_value, uint32_t * p_value);
static bool                           app_confirm(char const * p_prompt);
static void                           app_print_result(char const * p_action, fsp_err_t err);
static char const                   * app_err_name(fsp_err_t err);
static void                           app_print_watchdog_generated_config(void);
static void                           app_print_named_register(uint16_t reg, char const * p_name);
static fsp_err_t                      app_read_named_register(uint16_t reg, char const * p_name, uint8_t * p_data);
static void                           app_print_fault_records(pmic_fault_status_t const * p_status);
static char const                   * app_voltage_name(uint8_t level);
static char const                   * app_tick_name(pmic_raa271084_wdt_tick_t tick);
static char const                   * app_wdt_kick_mode_name(pmic_raa271084_wdt_kick_mode_t mode);
static char const                   * app_variant_name(pmic_raa271084_device_variant_t variant);
static app_rail_option_t const      * app_select_ldo_rail(void);
static app_voltage_option_t const   * app_select_voltage(void);
static app_pull_down_option_t const * app_select_pull_down_rail(void);
static bool                           app_select_threshold(uint8_t                         rail,
                                                           char const                    * p_prompt,
                                                           app_threshold_option_t const ** pp_selection,
                                                           bool                            severe_threshold);

uint8_t          g_uart_tx_buff[UART_TX_BUFFER_SIZE];
volatile uint8_t g_uart_tx_complete = 0U;

static volatile bool     g_uart_rx_line_ready = false;
static volatile bool     g_uart_rx_overflow   = false;
static volatile uint32_t g_uart_rx_index      = 0U;
static char              g_uart_rx_line[UART_RX_LINE_SIZE];
static bool              g_uart_open       = false;
static bool              g_pmic_open       = false;
static bool              g_exit_requested  = false;
static volatile bool     g_intb_fault      = false;
static bool              g_intb_menu_shown = false;

/* Define the fault records read and cleared by the menu. */
static pmic_fault_status_device_t g_fault_entries[APP_FAULT_RECORD_COUNT] =
{
    {.fault_status = PMIC_RAA271084_FAULT_STATUS_1, .fault_status_mask = 0xFFU, .fault_current = 0U},
    {.fault_status = PMIC_RAA271084_FAULT_STATUS_2, .fault_status_mask = 0xFFU, .fault_current = 0U},
    {.fault_status = PMIC_RAA271084_FAULT_STATUS_3, .fault_status_mask = 0xFFU, .fault_current = 0U},
    {.fault_status = PMIC_RAA271084_FAULT_STATUS_4, .fault_status_mask = 0xFFU, .fault_current = 0U},
    {.fault_status = PMIC_RAA271084_FAULT_STATUS_5, .fault_status_mask = 0xFFU, .fault_current = 0U},
    {.fault_status = PMIC_RAA271084_FAULT_STATUS_6, .fault_status_mask = 0xFFU, .fault_current = 0U},
    {.fault_status = PMIC_RAA271084_FAULT_STATUS_7, .fault_status_mask = 0xFFU, .fault_current = 0U},
    {.fault_status = PMIC_RAA271084_FAULT_STATUS_8, .fault_status_mask = 0x7FU, .fault_current = 0U},
    {.fault_status = PMIC_RAA271084_FAULT_STATUS_9, .fault_status_mask = 0x0FU, .fault_current = 0U},
};

static app_named_register_t const g_status_registers[] =
{
    {PMIC_RAA271084_DEV_ID_LO_BYTE,   "DEV_ID_LO_BYTE"              },
    {PMIC_RAA271084_DEV_ID_HI_BYTE,   "DEV_ID_HI_BYTE"              },
    {PMIC_RAA271084_DEV_REV_LO_BYTE,  "DEV_REV_LO_BYTE"             },
    {PMIC_RAA271084_DEV_REV_HI_BYTE,  "DEV_REV_HI_BYTE"             },
    {PMIC_RAA271084_CONTROLLER_STATE, "CONTROLLER_STATE"            },
    {PMIC_RAA271084_FUSA_STATE,       "FUSA_STATE"                  },
};

static app_rail_option_t const g_ldo_rails[] =
{
    {'1', "LDO1", (uint8_t) PMIC_RAA271084_OUTPUT_LDO1},
    {'2', "LDO2", (uint8_t) PMIC_RAA271084_OUTPUT_LDO2},

    /* Include tracker-capable LDO rails for runtime selection. */
    {'3', "LDO3", (uint8_t) PMIC_RAA271084_OUTPUT_LDO3},
    {'4', "LDO4", (uint8_t) PMIC_RAA271084_OUTPUT_LDO4},
};

static app_rail_option_t const g_all_output_rails[] =
{
    {'0', "LDO0",  (uint8_t) PMIC_RAA271084_OUTPUT_LDO0   },
    {'1', "LDO1",  (uint8_t) PMIC_RAA271084_OUTPUT_LDO1   },
    {'2', "LDO2",  (uint8_t) PMIC_RAA271084_OUTPUT_LDO2   },
    {'3', "LDO3",  (uint8_t) PMIC_RAA271084_OUTPUT_LDO3   },
    {'4', "LDO4",  (uint8_t) PMIC_RAA271084_OUTPUT_LDO4   },
    {'5', "DCDC1", (uint8_t) PMIC_RAA271084_OUTPUT_DCDC1  },
    {'6', "DCDC2", (uint8_t) PMIC_RAA271084_OUTPUT_DCDC2  },
};

/* List the output voltages supported by the PMIC source. */
static app_voltage_option_t const g_output_voltages[] =
{
    {'1', "3.3 V", (uint8_t) PMIC_RAA271084_VOUT_3V3},
    {'2', "5.0 V", (uint8_t) PMIC_RAA271084_VOUT_5V0},
};

static app_pull_down_option_t const g_pull_down_rails[] =
{
    {'1', "DCDC1", PMIC_RAA271084_PULL_DOWN_FLAG_DCDC1_PULLDOWN_EN, PMIC_RAA271084_PULL_DOWN_FLAG_DCDC1_PULLDOWN_DIS  },
    {'2', "DCDC2", PMIC_RAA271084_PULL_DOWN_FLAG_DCDC2_PULLDOWN_EN, PMIC_RAA271084_PULL_DOWN_FLAG_DCDC2_PULLDOWN_DIS  },
    {'3', "LDO1",  PMIC_RAA271084_PULL_DOWN_FLAG_LDO1_PULLDOWN_EN,  PMIC_RAA271084_PULL_DOWN_FLAG_LDO1_PULLDOWN_DIS   },
    {'4', "LDO2",  PMIC_RAA271084_PULL_DOWN_FLAG_LDO2_PULLDOWN_EN,  PMIC_RAA271084_PULL_DOWN_FLAG_LDO2_PULLDOWN_DIS   },
    {'5', "LDO3",  PMIC_RAA271084_PULL_DOWN_FLAG_LDO3_PULLDOWN_EN,  PMIC_RAA271084_PULL_DOWN_FLAG_LDO3_PULLDOWN_DIS   },
    {'6', "LDO4",  PMIC_RAA271084_PULL_DOWN_FLAG_LDO4_PULLDOWN_EN,  PMIC_RAA271084_PULL_DOWN_FLAG_LDO4_PULLDOWN_DIS   },
};

static app_threshold_option_t const g_regular_warn_thresholds[] =
{
    {'1', "+/- 4%",  (uint8_t) PMIC_RAA271084_WARN_THRESH_4   },
    {'2', "+/- 8%",  (uint8_t) PMIC_RAA271084_WARN_THRESH_8   },
    {'3', "+/- 12%", (uint8_t) PMIC_RAA271084_WARN_THRESH_12  },
};

static app_threshold_option_t const g_dcdc1_warn_thresholds[] =
{
    {'1', "+/- 4%", (uint8_t) PMIC_RAA271084_WARN_THRESH_4},
    {'2', "+/- 6%", (uint8_t) PMIC_RAA271084_WARN_THRESH_6},
    {'3', "+/- 8%", (uint8_t) PMIC_RAA271084_WARN_THRESH_8},
};

static app_threshold_option_t const g_regular_severe_thresholds[] =
{
    {'1', "+/- 10%", (uint8_t) PMIC_RAA271084_SEV_THRESH_10},
    {'2', "+/- 14%", (uint8_t) PMIC_RAA271084_SEV_THRESH_14},
};

static app_threshold_option_t const g_dcdc1_severe_thresholds[] =
{
    {'1', "+/- 8%",  (uint8_t) PMIC_RAA271084_SEV_THRESH_8   },
    {'2', "+/- 10%", (uint8_t) PMIC_RAA271084_SEV_THRESH_10  },
};

void pmic_menu_run (void)
{
    /* Open the console before showing PMIC menu actions. */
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

        if (g_intb_fault && !g_intb_menu_shown)
        {
            app_print_int_menu();
            g_intb_menu_shown = true;
        }

        APP_PRINT("\r\nEnter command: ");

        if (app_read_line(command_line, sizeof(command_line)))
        {
            char * p_command = app_trim(command_line);

            if ('\0' != p_command[0])
            {
                if (g_intb_fault)
                {
                    int_process_command((char) toupper((unsigned char) p_command[0]));
                }
                else
                {
                    app_process_command((char) toupper((unsigned char) p_command[0]));
                }
            }
        }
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
    /* Buffer UART bytes and leave PMIC work to the menu loop. */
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
    }
}

void custom_printf (const char * format, ...)
{
    /* Ignore prints until the UART console is open. */
    if (!g_uart_open)
    {
        return;
    }

    va_list args;
    va_start(args, format);

    /* Format the UART message into the transmit buffer. */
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

static void app_print_startup_banner (void)
{
    APP_PRINT("\r\n");
    APP_PRINT("============================================================\r\n");
    APP_PRINT(" Renesas RH850/U2x PMIC Feature Console\r\n");
    APP_PRINT("============================================================\r\n");
    APP_PRINT(" PMIC device      : RAA271084 ASIL-D\r\n");
    APP_PRINT(" PMIC instance    : g_pmic0\r\n");
    APP_PRINT(" Device instance  : g_pmic_device0\r\n");
    APP_PRINT(" Transport        : g_pmic_transport0 over SPI/MSPI, 2 MHz\r\n");
    APP_PRINT(" Console UART     : g_uart0, 115200 baud, 8 data bits, no parity, 1 stop bit\r\n");
    APP_PRINT("------------------------------------------------------------\r\n");
    APP_PRINT(" Startup policy   : No PMIC API is called until a menu command is selected.\r\n");
    APP_PRINT(" Safety policy    : No state change, watchdog start, fault clear, or raw\r\n");
    APP_PRINT("                    register write is performed automatically at startup.\r\n");
    APP_PRINT(" Confirmation     : Required before watchdog start, low-power/reset,\r\n");
    APP_PRINT("                    fault clear, pull-down, threshold, spread-spectrum,\r\n");
    APP_PRINT("                    and raw write operations.\r\n");
    APP_PRINT(" Result format    : SUCCESS, or FAIL with an FSP_ERR_* reason.\r\n");
    APP_PRINT(" Input format     : Enter one menu key, then press Enter. Use H to show menu.\r\n");
    APP_PRINT("============================================================\r\n");
}

static void app_print_menu (void)
{
    APP_PRINT("\r\n================ PMIC Feature Menu ================\r\n");
    APP_PRINT("\r\nGeneral:\r\n");
    APP_PRINT("[1] Initialize PMIC communication\r\n");
    APP_PRINT("[2] Read PMIC status\r\n");
    APP_PRINT("[3] Read fault status\r\n");
    APP_PRINT("[4] Clear selected fault record\r\n");
    APP_PRINT("\r\nPower State:\r\n");
    APP_PRINT("[5] Enter ACTIVE state\r\n");
    APP_PRINT("[6] Enter DEEPSTOP low-power state\r\n");
    APP_PRINT("[7] Enter PSTBY low-power state\r\n");
    APP_PRINT("[8] Enter EOT state\r\n");
    APP_PRINT("[9] Restart PMIC to ACTIVE state\r\n");
    APP_PRINT("\r\nOutput Control:\r\n");
    APP_PRINT("[A] Read output voltage settings\r\n");
    APP_PRINT("[B] Set LDO output voltage\r\n");
    APP_PRINT("[C] Configure output pull-down\r\n");
    APP_PRINT("[D] Configure voltage threshold\r\n");
    APP_PRINT("\r\nClock / EMI:\r\n");
    APP_PRINT("[E] Configure spread spectrum\r\n");
    APP_PRINT("\r\nWatchdog:\r\n");
    APP_PRINT("[F] Configure and start watchdog\r\n");
    APP_PRINT("[G] Refresh watchdog\r\n");
    APP_PRINT("[I] Stop watchdog\r\n");
    APP_PRINT("\r\nAdvanced:\r\n");
    APP_PRINT("[J] Register tools\r\n");
    APP_PRINT("\r\n[H] Show menu\r\n");
    APP_PRINT("[Q] Exit\r\n");
    APP_PRINT("\r\n===================================================\r\n");
}

static void app_print_int_menu (void)
{
    APP_PRINT("\r\n");
    APP_PRINT("+------------------------------------------------+\r\n");
    APP_PRINT("| PMIC INTB asserted low - fault detected        |\r\n");
    APP_PRINT("+------------------------------------------------+\r\n");
    APP_PRINT("| 1. Get fault status                            |\r\n");
    APP_PRINT("| 2. Clear fault status                          |\r\n");
    APP_PRINT("| 3. Restart PMIC                                |\r\n");
    APP_PRINT("+------------------------------------------------+\r\n");
}

static void int_process_command (char command)
{
    switch (command)
    {
        case '1':
        {
            app_feature_read_faults();
            break;
        }

        case '2':
        {
            app_feature_clear_faults();
            g_intb_fault      = false;
            g_intb_menu_shown = false;
            break;
        }

        case '3':
        {
            app_feature_enter_state((uint32_t) PMIC_RAA271084_STATE_ACTIVE, "ACTIVE", true);
            app_feature_enter_state((uint32_t) PMIC_RAA271084_STATE_PMIC_OFF, "PMIC_OFF restart to ACTIVE", true);
            g_intb_fault      = false;
            g_intb_menu_shown = false;
            break;
        }

        default:
        {
            APP_PRINT("Invalid command.\r\n");
            break;
        }
    }
}

static void app_process_command (char command)
{
    switch (command)
    {
        case '1':
        {
            app_feature_initialize();
            break;
        }

        case '2':
        {
            app_feature_read_status();
            break;
        }

        case '3':
        {
            app_feature_read_faults();
            break;
        }

        case '4':
        {
            app_feature_clear_faults();
            break;
        }

        case '5':
        {
            app_feature_enter_state((uint32_t) PMIC_RAA271084_STATE_ACTIVE, "ACTIVE", true);
            break;
        }

        case '6':
        {
            app_feature_enter_state((uint32_t) PMIC_RAA271084_STATE_DEEPSTOP, "DEEPSTOP", true);
            break;
        }

        case '7':
        {
            APP_PRINT("Warning: MCU will enter PSTBY mode.\r\n");
            app_feature_enter_state((uint32_t) PMIC_RAA271084_STATE_PSTBY, "PSTBY", true);
            break;
        }

        case '8':
        {
            app_feature_enter_state((uint32_t) PMIC_RAA271084_STATE_EOT, "EOT", true);
            break;
        }

        case '9':
        {
            APP_PRINT(
                "Warning: PMIC_OFF cannot transition directly from the EOT state; it must first pass through another state before entering PMIC_OFF.\r\n");
            app_feature_enter_state((uint32_t) PMIC_RAA271084_STATE_PMIC_OFF, "PMIC_OFF restart to ACTIVE", true);
            break;
        }

        case 'A':
        {
            app_feature_read_output_voltage();
            break;
        }

        case 'B':
        {
            app_feature_set_output_voltage();
            break;
        }

        case 'C':
        {
            app_feature_configure_pull_down();
            break;
        }

        case 'D':
        {
            app_feature_configure_threshold();
            break;
        }

        case 'E':
        {
            app_feature_configure_spread_spectrum();
            break;
        }

        case 'F':
        {
            app_feature_configure_start_watchdog();
            break;
        }

        case 'G':
        {
            app_feature_refresh_watchdog();
            break;
        }

        case 'I':
        {
            app_feature_stop_watchdog();
            break;
        }

        case 'J':
        {
            app_feature_register_tools();
            break;
        }

        case 'H':
        {
            app_print_menu();
            break;
        }

        case 'Q':
        {
            g_exit_requested = true;
            break;
        }

        default:
        {
            APP_PRINT("Invalid command. Enter H to show the menu.\r\n");
            break;
        }
    }
}

static void app_feature_initialize (void)
{
    APP_PRINT("\r\nFeature: Initialize PMIC communication\r\n");

    /* Open PMIC communication only after the user selects this feature. */
    if (g_pmic_open)
    {
        APP_PRINT("PMIC communication is already initialized.\r\n");

        return;
    }

    APP_PRINT("Note: RM_PMIC_Open applies generated startup configuration and may clear PMIC fault records.\r\n");

    fsp_err_t err = RM_PMIC_Open(&g_pmic0_ctrl, &g_pmic0_cfg);
    app_print_result("Initialize PMIC communication", err);

    err = RM_PMIC_Write(&g_pmic0_ctrl, PMIC_RAA271084_PWR_MODE_CTRL, 0x01U);

    if (FSP_SUCCESS == err)
    {
        g_pmic_open = true;
    }
}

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

    /* Decode SEQ_STATUS ENABLE bits [1] */
    uint8_t seq_status = 0U;
    if (FSP_SUCCESS == RM_PMIC_Read(&g_pmic0_ctrl, PMIC_RAA271084_SEQ_STATUS, &seq_status))
    {
        APP_PRINT("\r\nseq status decoded:\r\n");
        APP_PRINT("  Sequencer status for LDO4 : %s\r\n",
                  ((seq_status & PMIC_RAA271084_SEQ_STATUS_LDO4_ENABLED_MSK) !=
                   APP_RESET_VALUE) ? "Enable" : "Disable");
        APP_PRINT("  Sequencer status for LDO3 : %s\r\n",
                  ((seq_status & PMIC_RAA271084_SEQ_STATUS_LDO3_ENABLED_MSK) !=
                   APP_RESET_VALUE) ? "Enable" : "Disable");
        APP_PRINT("  Sequencer status for LDO2 : %s\r\n",
                  ((seq_status & PMIC_RAA271084_SEQ_STATUS_LDO2_ENABLED_MSK) !=
                   APP_RESET_VALUE) ? "Enable" : "Disable");
        APP_PRINT("  Sequencer status for LDO1 : %s\r\n",
                  ((seq_status & PMIC_RAA271084_SEQ_STATUS_LDO1_ENABLED_MSK) !=
                   APP_RESET_VALUE) ? "Enable" : "Disable");
        APP_PRINT("  Sequencer status for DCDC2 : %s\r\n",
                  ((seq_status & PMIC_RAA271084_SEQ_STATUS_DCDC2_ENABLED_MSK) !=
                   APP_RESET_VALUE) ? "Enable" : "Disable");
        APP_PRINT("  Sequencer status for DCDC1 : %s\r\n",
                  ((seq_status & PMIC_RAA271084_SEQ_STATUS_DCDC1_ENABLED_MSK) !=
                   APP_RESET_VALUE) ? "Enable" : "Disable");
    }

    /* Decode PG_STATUS PG bits [1] */
    uint8_t pg_status = 0U;
    if (FSP_SUCCESS == RM_PMIC_Read(&g_pmic0_ctrl, PMIC_RAA271084_PG_STATUS, &pg_status))
    {
        APP_PRINT("\r\nPG status decoded:\r\n");
        APP_PRINT("  LDO0 power-good status : %s\r\n",
                  ((pg_status & PMIC_RAA271084_PG_STATUS_LDO0_PG_MSK) != APP_RESET_VALUE) ? "Good" : "Not good");
        APP_PRINT("  LDO4 power-good status : %s\r\n",
                  ((pg_status & PMIC_RAA271084_PG_STATUS_LDO4_PG_MSK) != APP_RESET_VALUE) ? "Good" : "Not good");
        APP_PRINT("  LDO3 power-good status : %s\r\n",
                  ((pg_status & PMIC_RAA271084_PG_STATUS_LDO3_PG_MSK) != APP_RESET_VALUE) ? "Good" : "Not good");
        APP_PRINT("  LDO2 power-good status : %s\r\n",
                  ((pg_status & PMIC_RAA271084_PG_STATUS_LDO2_PG_MSK) != APP_RESET_VALUE) ? "Good" : "Not good");
        APP_PRINT("  LDO1 power-good status : %s\r\n",
                  ((pg_status & PMIC_RAA271084_PG_STATUS_LDO1_PG_MSK) != APP_RESET_VALUE) ? "Good" : "Not good");
        APP_PRINT("  DCDC2 power-good status : %s\r\n",
                  ((pg_status & PMIC_RAA271084_PG_STATUS_DCDC2_PG_MSK) != APP_RESET_VALUE) ? "Good" : "Not good");
        APP_PRINT("  DCDC1 power-good status : %s\r\n",
                  ((pg_status & PMIC_RAA271084_PG_STATUS_DCDC1_PG_MSK) != APP_RESET_VALUE) ? "Good" : "Not good");
    }
}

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
    app_print_result("Read fault status records 1..9", err);

    if (FSP_SUCCESS == err)
    {
        app_print_fault_records(&fault_status);
    }
}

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
    APP_PRINT("[1] FAULT_STATUS_1 mask 0xFF\r\n");
    APP_PRINT("[2] FAULT_STATUS_2 mask 0xFF\r\n");
    APP_PRINT("[3] FAULT_STATUS_3 mask 0xFF\r\n");
    APP_PRINT("[4] FAULT_STATUS_4 mask 0xFF\r\n");
    APP_PRINT("[5] FAULT_STATUS_5 mask 0xFF\r\n");
    APP_PRINT("[6] FAULT_STATUS_6 mask 0xFF\r\n");
    APP_PRINT("[7] FAULT_STATUS_7 mask 0xFF\r\n");
    APP_PRINT("[8] FAULT_STATUS_8 mask 0x7F\r\n");
    APP_PRINT("[9] FAULT_STATUS_9 mask 0x0F\r\n");
    APP_PRINT("[A] All fault records\r\n");
    APP_PRINT("[B] Back\r\n");
    APP_PRINT("Enter selection: ");

    /* Ask the user which retained fault record should be cleared. */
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

    if (!app_parse_uint32(p_selection, APP_FAULT_RECORD_COUNT, &selected_record) || (0U == selected_record))
    {
        APP_PRINT("Invalid fault record selection.\r\n");

        return;
    }

    /* Use a local entry so clearing one record does not modify the shared menu table. */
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

static void app_feature_enter_state (uint32_t state, char const * p_name, bool requires_confirmation)
{
    APP_PRINT("\r\nFeature: Enter %s state\r\n", p_name);

    if (!app_require_pmic_open())
    {
        return;
    }

    APP_PRINT("Target state: %s, control pin: 0x%08X\r\n", p_name, (unsigned int) APP_PMIC_STATE_PIN);

    /* Print the state-change warning before requesting confirmation. */
    if ((uint32_t) PMIC_RAA271084_STATE_ACTIVE == state)
    {
        APP_PRINT("\r\n"
                  "Warning: The RAA271084 ACTIVE transition path clears "
                  "PMIC fault records in the driver.\r\n");
    }
    else if ((uint32_t) PMIC_RAA271084_STATE_PSTBY == state)
    {
        APP_PRINT("\r\n"
                  "Warning: The PMIC PSTBY state causes the MCU to enter "
                  "Power Off Standby mode.\r\n");

        APP_PRINT("In this mode, MCU software execution stops, the oscillators "
                  "are stopped,\r\n");

        APP_PRINT("and only RAM retention may be maintained.\r\n");

        APP_PRINT("\r\n"
                  "To restart the system:\r\n");

        APP_PRINT("1. Press both WAKE buttons simultaneously to drive WAKE1 "
                  "and WAKE2 LOW.\r\n");

        APP_PRINT("2. Release both buttons to return WAKE1 and WAKE2 HIGH.\r\n");

        APP_PRINT("\r\n"
                  "The PMIC will perform its initialization and power-up sequence ");

        APP_PRINT("and return to the ACTIVE state.\r\n");
    }
    else if ((uint32_t) PMIC_RAA271084_STATE_EOT == state)
    {
        APP_PRINT("\r\n"
                  "Warning: The PMIC EOT state causes the MCU to enter "
                  "Power Off Standby mode.\r\n");

        APP_PRINT("In this mode, MCU software execution stops, the oscillators "
                  "are stopped,\r\n");

        APP_PRINT("and only RAM retention may be maintained.\r\n");

        APP_PRINT("\r\n"
                  "To enter the PMIC EOT state:\r\n");

        APP_PRINT("1. Press and hold the WAKE2 button to drive WAKE2 LOW.\r\n");

        APP_PRINT("2. The PMIC remains in the EOT state while WAKE2 is LOW.\r\n");

        APP_PRINT("\r\n"
                  "To restart the system:\r\n");

        APP_PRINT("1. Release the WAKE2 button to return WAKE2 HIGH.\r\n");

        APP_PRINT("\r\n"
                  "The PMIC will perform its initialization and power-up sequence ");

        APP_PRINT("and return to the ACTIVE state.\r\n");
    }
    else if ((uint32_t) PMIC_RAA271084_STATE_PMIC_OFF == state)
    {
        APP_PRINT("\r\n"
                  "Warning: The PMIC_OFF state causes the MCU to be fully "
                  "powered down.\r\n");

        APP_PRINT("The PMIC registers are also reset in this state.\r\n");

        APP_PRINT("\r\n"
                  "To enter the PMIC_OFF state:\r\n");

        APP_PRINT("1. Press the WAKE2 button to drive WAKE2 LOW.\r\n");

        APP_PRINT("2. The PMIC will automatically restart and return to the "
                  "ACTIVE state.\r\n");

        APP_PRINT("\r\n"
                  "To remain in the PMIC_OFF state:\r\n");

        APP_PRINT("1. Press and hold both WAKE buttons simultaneously to drive "
                  "WAKE1 and WAKE2 LOW.\r\n");

        APP_PRINT("\r\n"
                  "To restart the system:\r\n");

        APP_PRINT("1. Release either WAKE button to return at least one WAKE "
                  "signal HIGH.\r\n");

        APP_PRINT("\r\n"
                  "The PMIC will perform its initialization and power-up sequence ");

        APP_PRINT("and return to the ACTIVE state.\r\n");
    }
    else
    {
        APP_PRINT("Warning: Low-power state changes can affect board power "
                  "behavior.\r\n");
    }

    if (requires_confirmation && !app_confirm("Confirm state transition?"))
    {
        APP_PRINT("State transition canceled.\r\n");

        return;
    }

    pmic_state_cfg_t cfg =
    {
        .pin   = APP_PMIC_STATE_PIN,
        .state = state,
    };

    fsp_err_t err = RM_PMIC_StateSet(&g_pmic0_ctrl, &cfg);
    app_print_result("Set PMIC state", err);
}

static void app_feature_read_output_voltage (void)
{
    APP_PRINT("\r\nFeature: Read output voltage settings\r\n");

    if (!app_require_pmic_open())
    {
        return;
    }

    /* Read each rail separately so unsupported rails still print their own result. */
    for (uint32_t i = 0U; i < (sizeof(g_all_output_rails) / sizeof(g_all_output_rails[0])); i++)
    {
        pmic_output_voltage_t rail =
        {
            .rail  = g_all_output_rails[i].rail,
            .level = (uint8_t) PMIC_RAA271084_VOUT_NONE,
        };

        pmic_output_voltage_cfg_t cfg =
        {
            .rail_count = 1U,
            .p_rails    = &rail,
        };

        fsp_err_t err = RM_PMIC_OutputVoltageGet(&g_pmic0_ctrl, &cfg);
        if (FSP_SUCCESS == err)
        {
            APP_PRINT("Rail: %s, result: SUCCESS, setting: %s", g_all_output_rails[i].p_name,
                      app_voltage_name(rail.level));
        }
        else
        {
            APP_PRINT("Rail: %s, result: FAIL, error: %s", g_all_output_rails[i].p_name, app_err_name(err));
        }

        APP_PRINT("\r\n");
    }
}

static void app_feature_set_output_voltage (void)
{
    APP_PRINT("\r\nFeature: Set LDO output voltage\r\n");
    APP_PRINT("Voltage options are derived from RAA271084 source: 3.3 V and 5.0 V.\r\n");

    if (!app_require_pmic_open())
    {
        return;
    }

    app_rail_option_t const * p_rail = app_select_ldo_rail();
    if (NULL == p_rail)
    {
        APP_PRINT("Set LDO output voltage canceled.\r\n");

        return;
    }

    app_voltage_option_t const * p_voltage = app_select_voltage();
    if (NULL == p_voltage)
    {
        APP_PRINT("Set LDO output voltage canceled.\r\n");

        return;
    }

    APP_PRINT("Selected rail: %s, voltage: %s\r\n", p_rail->p_name, p_voltage->p_name);
    APP_PRINT("Note: LDO3/LDO4 return FSP_ERR_UNSUPPORTED when configured in tracker mode.\r\n");

    if (!app_confirm("Confirm output voltage change?"))
    {
        APP_PRINT("Set LDO output voltage canceled.\r\n");

        return;
    }

    pmic_output_voltage_t rail =
    {
        .rail  = p_rail->rail,
        .level = p_voltage->level,
    };

    pmic_output_voltage_cfg_t cfg =
    {
        .rail_count = 1U,
        .p_rails    = &rail,
    };

    fsp_err_t err = RM_PMIC_OutputVoltageSet(&g_pmic0_ctrl, &cfg);
    app_print_result("Set LDO output voltage", err);
}

static void app_feature_configure_pull_down (void)
{
    char line[UART_RX_LINE_SIZE] = {0};

    APP_PRINT("\r\nFeature: Configure output pull-down\r\n");

    if (!app_require_pmic_open())
    {
        return;
    }

    app_pull_down_option_t const * p_rail = app_select_pull_down_rail();
    if (NULL == p_rail)
    {
        APP_PRINT("Configure output pull-down canceled.\r\n");

        return;
    }

    APP_PRINT("Select pull-down action for %s:\r\n", p_rail->p_name);
    APP_PRINT("[1] Enable pull-down when regulator is off\r\n");
    APP_PRINT("[2] Disable pull-down when regulator is off\r\n");
    APP_PRINT("[B] Back\r\n");
    APP_PRINT("Enter selection: ");

    if (!app_read_line(line, sizeof(line)))
    {
        return;
    }

    char * p_selection = app_trim(line);
    char   selection   = (char) toupper((unsigned char) p_selection[0]);

    uint32_t config = 0U;
    if ('1' == selection)
    {
        config = p_rail->enable_flag;
    }
    else if ('2' == selection)
    {
        config = p_rail->disable_flag;
    }
    else
    {
        APP_PRINT("Configure output pull-down canceled.\r\n");

        return;
    }

    /* The pull-down API expects the selected OPT bit value. */
    APP_PRINT("Selected rail: %s, pull-down config value: 0x%08X\r\n", p_rail->p_name, (unsigned int) config);

    if (!app_confirm("Confirm output pull-down change?"))
    {
        APP_PRINT("Configure output pull-down canceled.\r\n");

        return;
    }

    fsp_err_t err = RM_PMIC_OutputPullDownSet(&g_pmic0_ctrl, (pmic_output_pull_down_cfg_t) config);
    app_print_result("Configure output pull-down", err);
}

static void app_feature_configure_threshold (void)
{
    char line[UART_RX_LINE_SIZE] = {0};

    APP_PRINT("\r\nFeature: Configure voltage threshold\r\n");
    APP_PRINT("Warning: threshold changes alter PMIC fault detection behavior.\r\n");

    if (!app_require_pmic_open())
    {
        return;
    }

    APP_PRINT("Select output rail:\r\n");
    for (uint32_t i = 0U; i < (sizeof(g_all_output_rails) / sizeof(g_all_output_rails[0])); i++)
    {
        APP_PRINT("[%c] %s\r\n", g_all_output_rails[i].option, g_all_output_rails[i].p_name);
    }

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
        APP_PRINT("Configure voltage threshold canceled.\r\n");

        return;
    }

    app_rail_option_t const * p_rail = NULL;
    for (uint32_t i = 0U; i < (sizeof(g_all_output_rails) / sizeof(g_all_output_rails[0])); i++)
    {
        if (selection == g_all_output_rails[i].option)
        {
            p_rail = &g_all_output_rails[i];
            break;
        }
    }

    if (NULL == p_rail)
    {
        APP_PRINT("Invalid rail selection.\r\n");

        return;
    }

    app_threshold_option_t const * p_warn_uv = NULL;
    app_threshold_option_t const * p_warn_ov = NULL;
    app_threshold_option_t const * p_sev_uv  = NULL;
    app_threshold_option_t const * p_sev_ov  = NULL;

    /* Configure all four monitor thresholds in one PMIC call. */
    if (!app_select_threshold(p_rail->rail, "Select warning UV threshold", &p_warn_uv, false) ||
        !app_select_threshold(p_rail->rail, "Select warning OV threshold", &p_warn_ov, false) ||
        !app_select_threshold(p_rail->rail, "Select severe UV threshold", &p_sev_uv, true) ||
        !app_select_threshold(p_rail->rail, "Select severe OV threshold", &p_sev_ov, true))
    {
        APP_PRINT("Configure voltage threshold canceled.\r\n");

        return;
    }

    pmic_threshold_cfg_t threshold =
    {
        .rail    = p_rail->rail,
        .warn_uv = p_warn_uv->value,
        .warn_ov = p_warn_ov->value,
        .sev_uv  = p_sev_uv->value,
        .sev_ov  = p_sev_ov->value,
    };

    APP_PRINT("Selected rail: %s, warn UV: %s, warn OV: %s, severe UV: %s, severe OV: %s\r\n",
              p_rail->p_name,
              p_warn_uv->p_name,
              p_warn_ov->p_name,
              p_sev_uv->p_name,
              p_sev_ov->p_name);

    if (!app_confirm("Confirm voltage threshold change?"))
    {
        APP_PRINT("Configure voltage threshold canceled.\r\n");

        return;
    }

    pmic_threshold_t cfg =
    {
        .rail_count   = 1U,
        .p_thresholds = &threshold,
    };

    fsp_err_t err = RM_PMIC_ThresholdSet(&g_pmic0_ctrl, &cfg);
    app_print_result("Configure voltage threshold", err);
}

static void app_feature_configure_spread_spectrum (void)
{
    char     line[UART_RX_LINE_SIZE] = {0};
    uint32_t selection               = 0U;

    APP_PRINT("\r\nFeature: Configure spread spectrum\r\n");

    if (!app_require_pmic_open())
    {
        return;
    }

    APP_PRINT("Select spread-spectrum algorithm:\r\n");
    APP_PRINT("[0] Disabled / fixed switching frequency\r\n");
    APP_PRINT("[1] Two-slope modulation\r\n");
    APP_PRINT("[2] Random dwell from 1 to 8 cycles\r\n");
    APP_PRINT("[3] Random dwell from 4 to 32 cycles\r\n");
    APP_PRINT("[4] Triangular modulation\r\n");
    APP_PRINT("[5] Fixed dwell of 4 cycles\r\n");
    APP_PRINT("[6] Fixed dwell of 8 cycles\r\n");
    APP_PRINT("[7] Fixed dwell of 24 cycles\r\n");
    APP_PRINT("[B] Back\r\n");
    APP_PRINT("Enter selection: ");

    /* The numeric menu value maps directly to pmic_algorithm_t. */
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

static void app_feature_configure_start_watchdog (void)
{
    char     line[UART_RX_LINE_SIZE] = {0};
    uint32_t fast_count              = 0U;
    uint32_t slow_count              = 0U;

    APP_PRINT("\r\nFeature: Configure and start watchdog\r\n");

    if (!app_require_pmic_open())
    {
        return;
    }

    app_print_watchdog_generated_config();

    /* Print generated timing before asking for runtime window counts. */
    APP_PRINT("Runtime counts are user-provided. The driver validates lower < upper < timeout.\r\n");
    APP_PRINT("Enter lower-window count, 0-255: ");
    if (!app_read_line(line, sizeof(line)))
    {
        return;
    }

    if (!app_parse_uint32(app_trim(line), APP_REG_BYTE_MAX, &fast_count))
    {
        APP_PRINT("Invalid lower-window count.\r\n");

        return;
    }

    APP_PRINT("Enter upper-window count, 0-255: ");
    if (!app_read_line(line, sizeof(line)))
    {
        return;
    }

    if (!app_parse_uint32(app_trim(line), APP_REG_BYTE_MAX, &slow_count))
    {
        APP_PRINT("Invalid upper-window count.\r\n");

        return;
    }

    pmic_wdt_mode_t cfg =
    {
        .slow_count_tick = (uint8_t) slow_count,
        .fast_count_tick = (uint8_t) fast_count,
        .enable_wdt      = true,
    };

    APP_PRINT("Selected watchdog start parameters:\r\n");
    APP_PRINT("  Lower-window count: %u (%s tick)\r\n", (unsigned int) cfg.fast_count_tick,
              app_tick_name(g_pmic_device_driver0_wdt_cfg.fast_tick));
    APP_PRINT("  Upper-window count: %u (%s tick)\r\n", (unsigned int) cfg.slow_count_tick,
              app_tick_name(g_pmic_device_driver0_wdt_cfg.slow_tick));
    APP_PRINT("  Timeout count: %u (%s tick, generated)\r\n",
              (unsigned int) g_pmic_device_driver0_wdt_cfg.timeout_count,
              app_tick_name(g_pmic_device_driver0_wdt_cfg.timeout_tick));
    APP_PRINT("  Refresh mode: %s\r\n", app_wdt_kick_mode_name(g_pmic_device_driver0_wdt_cfg.kick_mode));
    APP_PRINT("Warning: after watchdog start, refresh it inside the configured window or stop it.\r\n");

    if (!app_confirm("Confirm watchdog start?"))
    {
        APP_PRINT("Configure and start watchdog canceled.\r\n");

        return;
    }

    fsp_err_t err = RM_PMIC_WdtConfigure(&g_pmic0_ctrl, &cfg);
    app_print_result("Configure and start watchdog", err);
}

static void app_feature_refresh_watchdog (void)
{
    APP_PRINT("\r\nFeature: Refresh watchdog\r\n");

    if (!app_require_pmic_open())
    {
        return;
    }

    fsp_err_t err = RM_PMIC_WdtRefresh(&g_pmic0_ctrl);
    app_print_result("Refresh watchdog", err);
}

static void app_feature_stop_watchdog (void)
{
    APP_PRINT("\r\nFeature: Stop watchdog\r\n");

    if (!app_require_pmic_open())
    {
        return;
    }

    pmic_wdt_mode_t cfg =
    {
        .slow_count_tick = 0U,
        .fast_count_tick = 0U,
        .enable_wdt      = false,
    };

    fsp_err_t err = RM_PMIC_WdtConfigure(&g_pmic0_ctrl, &cfg);
    app_print_result("Stop watchdog", err);
}

static void app_feature_register_tools (void)
{
    if (!app_require_pmic_open())
    {
        return;
    }

    while (true)
    {
        char line[UART_RX_LINE_SIZE] = {0};

        APP_PRINT("\r\nAdvanced Register Tools:\r\n");
        APP_PRINT("[1] Read register\r\n");
        APP_PRINT("[2] Write register\r\n");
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

            APP_PRINT("Enter register address 0x000-0x3FF: ");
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
                APP_PRINT("Feature: Read register, address: 0x%03X, result: SUCCESS, data: 0x%02X",
                          (unsigned int) reg,
                          (unsigned int) data);
            }
            else
            {
                APP_PRINT("Feature: Read register, address: 0x%03X, result: FAIL, error: %s",
                          (unsigned int) reg,
                          app_err_name(err));
            }

            APP_PRINT("\r\n");
        }
        else if ('2' == selection)
        {
            uint32_t reg  = 0U;
            uint32_t data = 0U;

            APP_PRINT("Enter register address 0x000-0x3FF: ");
            if (!app_read_line(line, sizeof(line)))
            {
                return;
            }

            if (!app_parse_uint32(app_trim(line), APP_REG_ADDR_MAX, &reg))
            {
                APP_PRINT("Invalid register address.\r\n");
                continue;
            }

            APP_PRINT("Enter byte value 0x00-0xFF: ");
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

            /* Confirm before writing a raw PMIC register. */
            if (!app_confirm("Confirm raw register write?"))
            {
                APP_PRINT("Register write canceled.\r\n");
                continue;
            }

            fsp_err_t err = RM_PMIC_Write(&g_pmic0_ctrl, (uint16_t) reg, (uint8_t) data);
            app_print_result("Write register", err);
        }
        else
        {
            APP_PRINT("Invalid register tool selection.\r\n");
        }
    }
}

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

    /* Wait for a complete line assembled by the UART callback. */
    while (!g_uart_rx_line_ready)
    {
        if (g_intb_fault && !g_intb_menu_shown)
        {
            app_print_int_menu();
            g_intb_menu_shown = true;
        }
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

    char * end_ptr = NULL;

    /* Accept decimal and 0x-prefixed values from the UART menu. */
    unsigned long parsed = strtoul(p_text, &end_ptr, 0);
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

    /* Treat any answer except Y as No. */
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
    static char const * const app_err_name_map[] =
    {
        [FSP_SUCCESS]                   = "FSP_SUCCESS",
        [FSP_ERR_ASSERTION]             = "FSP_ERR_ASSERTION",
        [FSP_ERR_INVALID_POINTER]       = "FSP_ERR_INVALID_POINTER",
        [FSP_ERR_INVALID_ARGUMENT]      = "FSP_ERR_INVALID_ARGUMENT",
        [FSP_ERR_INVALID_CHANNEL]       = "FSP_ERR_INVALID_CHANNEL",
        [FSP_ERR_INVALID_MODE]          = "FSP_ERR_INVALID_MODE",
        [FSP_ERR_UNSUPPORTED]           = "FSP_ERR_UNSUPPORTED",
        [FSP_ERR_NOT_OPEN]              = "FSP_ERR_NOT_OPEN",
        [FSP_ERR_IN_USE]                = "FSP_ERR_IN_USE",
        [FSP_ERR_OUT_OF_MEMORY]         = "FSP_ERR_OUT_OF_MEMORY",
        [FSP_ERR_HW_LOCKED]             = "FSP_ERR_HW_LOCKED",
        [FSP_ERR_IRQ_BSP_DISABLED]      = "FSP_ERR_IRQ_BSP_DISABLED",
        [FSP_ERR_OVERFLOW]              = "FSP_ERR_OVERFLOW",
        [FSP_ERR_UNDERFLOW]             = "FSP_ERR_UNDERFLOW",
        [FSP_ERR_ALREADY_OPEN]          = "FSP_ERR_ALREADY_OPEN",
        [FSP_ERR_APPROXIMATION]         = "FSP_ERR_APPROXIMATION",
        [FSP_ERR_CLAMPED]               = "FSP_ERR_CLAMPED",
        [FSP_ERR_INVALID_RATE]          = "FSP_ERR_INVALID_RATE",
        [FSP_ERR_ABORTED]               = "FSP_ERR_ABORTED",
        [FSP_ERR_NOT_ENABLED]           = "FSP_ERR_NOT_ENABLED",
        [FSP_ERR_TIMEOUT]               = "FSP_ERR_TIMEOUT",
        [FSP_ERR_INVALID_BLOCKS]        = "FSP_ERR_INVALID_BLOCKS",
        [FSP_ERR_INVALID_ADDRESS]       = "FSP_ERR_INVALID_ADDRESS",
        [FSP_ERR_INVALID_SIZE]          = "FSP_ERR_INVALID_SIZE",
        [FSP_ERR_WRITE_FAILED]          = "FSP_ERR_WRITE_FAILED",
        [FSP_ERR_ERASE_FAILED]          = "FSP_ERR_ERASE_FAILED",
        [FSP_ERR_INVALID_CALL]          = "FSP_ERR_INVALID_CALL",
        [FSP_ERR_INVALID_HW_CONDITION]  = "FSP_ERR_INVALID_HW_CONDITION",
        [FSP_ERR_INVALID_FACTORY_FLASH] = "FSP_ERR_INVALID_FACTORY_FLASH",
        [FSP_ERR_INVALID_STATE]         = "FSP_ERR_INVALID_STATE",
        [FSP_ERR_NOT_ERASED]            = "FSP_ERR_NOT_ERASED",
        [FSP_ERR_SECTOR_RELEASE_FAILED] = "FSP_ERR_SECTOR_RELEASE_FAILED",
        [FSP_ERR_NOT_INITIALIZED]       = "FSP_ERR_NOT_INITIALIZED",
        [FSP_ERR_NOT_FOUND]             = "FSP_ERR_NOT_FOUND",
        [FSP_ERR_NO_CALLBACK_MEMORY]    = "FSP_ERR_NO_CALLBACK_MEMORY",
        [FSP_ERR_BUFFER_EMPTY]          = "FSP_ERR_BUFFER_EMPTY",
        [FSP_ERR_INVALID_DATA]          = "FSP_ERR_INVALID_DATA",
        [FSP_ERR_FRAMING]               = "FSP_ERR_FRAMING",
        [FSP_ERR_BREAK_DETECT]          = "FSP_ERR_BREAK_DETECT",
        [FSP_ERR_PARITY]                = "FSP_ERR_PARITY",
        [FSP_ERR_RXBUF_OVERFLOW]        = "FSP_ERR_RXBUF_OVERFLOW",
        [FSP_ERR_QUEUE_UNAVAILABLE]     = "FSP_ERR_QUEUE_UNAVAILABLE",
        [FSP_ERR_INSUFFICIENT_SPACE]    = "FSP_ERR_INSUFFICIENT_SPACE",
        [FSP_ERR_INSUFFICIENT_DATA]     = "FSP_ERR_INSUFFICIENT_DATA",
        [FSP_ERR_TRANSFER_ABORTED]      = "FSP_ERR_TRANSFER_ABORTED",
        [FSP_ERR_MODE_FAULT]            = "FSP_ERR_MODE_FAULT",
        [FSP_ERR_READ_OVERFLOW]         = "FSP_ERR_READ_OVERFLOW",
        [FSP_ERR_SPI_PARITY]            = "FSP_ERR_SPI_PARITY",
        [FSP_ERR_OVERRUN]               = "FSP_ERR_OVERRUN",
    };

    if ((err >= 0) && ((size_t) err < (sizeof(app_err_name_map) / sizeof(app_err_name_map[0]))) &&
        (NULL != app_err_name_map[err]))
    {
        return app_err_name_map[err];
    }
    else
    {
        return "FSP_ERR_UNKNOWN";
    }
}

static void app_print_watchdog_generated_config (void)
{
    APP_PRINT("Generated watchdog configuration:\r\n");
    APP_PRINT("  Device variant: %s\r\n", app_variant_name(g_pmic_device_driver0_wdt_cfg.device_variant));
    APP_PRINT("  Refresh mode: %s\r\n", app_wdt_kick_mode_name(g_pmic_device_driver0_wdt_cfg.kick_mode));
    APP_PRINT("  Lower-window tick: %s\r\n", app_tick_name(g_pmic_device_driver0_wdt_cfg.fast_tick));
    APP_PRINT("  Upper-window tick: %s\r\n", app_tick_name(g_pmic_device_driver0_wdt_cfg.slow_tick));
    APP_PRINT("  Timeout tick: %s\r\n", app_tick_name(g_pmic_device_driver0_wdt_cfg.timeout_tick));
    APP_PRINT("  Timeout count: %u\r\n", (unsigned int) g_pmic_device_driver0_wdt_cfg.timeout_count);
}

static void app_print_named_register (uint16_t reg, char const * p_name)
{
    APP_PRINT("%s (0x%03X)", p_name, (unsigned int) reg);
}

static fsp_err_t app_read_named_register (uint16_t reg, char const * p_name, uint8_t * p_data)
{
    fsp_err_t err = RM_PMIC_Read(&g_pmic0_ctrl, reg, p_data);

    APP_PRINT("Read ");
    app_print_named_register(reg, p_name);
    if (FSP_SUCCESS == err)
    {
        APP_PRINT(", result: SUCCESS, data: 0x%02X", (unsigned int) *p_data);
    }
    else
    {
        APP_PRINT(", result: FAIL, error: %s", app_err_name(err));
    }

    APP_PRINT("\r\n");

    return err;
}

static void app_print_fault_records (pmic_fault_status_t const * p_status)
{
    for (uint32_t i = 0U; i < p_status->fault_count; i++)
    {
        APP_PRINT("FAULT_STATUS_%u address 0x%03X mask 0x%02X current 0x%02X\r\n",
                  (unsigned int) ((p_status->p_fault_info[i].fault_status - PMIC_RAA271084_FAULT_STATUS_1) + 1U),
                  (unsigned int) p_status->p_fault_info[i].fault_status,
                  (unsigned int) p_status->p_fault_info[i].fault_status_mask,
                  (unsigned int) p_status->p_fault_info[i].fault_current);
    }
}

static char const * app_voltage_name (uint8_t level)
{
    switch ((pmic_raa271084_vout_t) level)
    {
        case PMIC_RAA271084_VOUT_3V3:
        {
            return "3.3 V";
        }

        case PMIC_RAA271084_VOUT_5V0:
        {
            return "5.0 V";
        }

        case PMIC_RAA271084_VOUT_NONE:
        {
            return "not software-selectable";
        }

        default:
        {
            return "unknown";
        }
    }
}

static char const * app_tick_name (pmic_raa271084_wdt_tick_t tick)
{
    switch (tick)
    {
        case PMIC_RAA271084_WDT_TICK_10_US:
        {
            return "10 us";
        }

        case PMIC_RAA271084_WDT_TICK_100_US:
        {
            return "100 us";
        }

        case PMIC_RAA271084_WDT_TICK_1_MS:
        {
            return "1 ms";
        }

        case PMIC_RAA271084_WDT_TICK_10_MS:
        {
            return "10 ms";
        }

        case PMIC_RAA271084_WDT_TICK_100_MS:
        {
            return "100 ms";
        }

        case PMIC_RAA271084_WDT_TICK_1_S:
        {
            return "1 s";
        }

        default:
        {
            return "unknown";
        }
    }
}

static char const * app_wdt_kick_mode_name (pmic_raa271084_wdt_kick_mode_t mode)
{
    switch (mode)
    {
        case PMIC_RAA271084_WDT_KICK_BASIC:
        {
            return "basic";
        }

        case PMIC_RAA271084_WDT_KICK_4QA:
        {
            return "4-question challenge-response";
        }

        case PMIC_RAA271084_WDT_KICK_16QA:
        {
            return "16-question challenge-response";
        }

        default:
        {
            return "unknown";
        }
    }
}

static char const * app_variant_name (pmic_raa271084_device_variant_t variant)
{
    switch (variant)
    {
        case PMIC_RAA271084_VARIANT_ASIL_D:
        {
            return "RAA271084 ASIL-D";
        }

        case PMIC_RAA271084_VARIANT_ASIL_B:
        {
            return "RAA271084-B ASIL-B";
        }

        default:
        {
            return "unknown";
        }
    }
}

static app_rail_option_t const * app_select_ldo_rail (void)
{
    char line[UART_RX_LINE_SIZE] = {0};

    APP_PRINT("\r\nSet LDO output voltage\r\n");
    APP_PRINT("Select LDO rail:\r\n");
    for (uint32_t i = 0U; i < (sizeof(g_ldo_rails) / sizeof(g_ldo_rails[0])); i++)
    {
        APP_PRINT("[%c] %s\r\n", g_ldo_rails[i].option, g_ldo_rails[i].p_name);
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

    for (uint32_t i = 0U; i < (sizeof(g_ldo_rails) / sizeof(g_ldo_rails[0])); i++)
    {
        if (selection == g_ldo_rails[i].option)
        {
            return &g_ldo_rails[i];
        }
    }

    APP_PRINT("Invalid LDO rail selection.\r\n");

    return NULL;
}

static app_voltage_option_t const * app_select_voltage (void)
{
    char line[UART_RX_LINE_SIZE] = {0};

    APP_PRINT("\r\nSelect voltage:\r\n");
    for (uint32_t i = 0U; i < (sizeof(g_output_voltages) / sizeof(g_output_voltages[0])); i++)
    {
        APP_PRINT("[%c] %s\r\n", g_output_voltages[i].option, g_output_voltages[i].p_name);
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

    for (uint32_t i = 0U; i < (sizeof(g_output_voltages) / sizeof(g_output_voltages[0])); i++)
    {
        if (selection == g_output_voltages[i].option)
        {
            return &g_output_voltages[i];
        }
    }

    APP_PRINT("Invalid voltage selection.\r\n");

    return NULL;
}

static app_pull_down_option_t const * app_select_pull_down_rail (void)
{
    char line[UART_RX_LINE_SIZE] = {0};

    APP_PRINT("Select output rail:\r\n");
    for (uint32_t i = 0U; i < (sizeof(g_pull_down_rails) / sizeof(g_pull_down_rails[0])); i++)
    {
        APP_PRINT("[%c] %s\r\n", g_pull_down_rails[i].option, g_pull_down_rails[i].p_name);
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

    for (uint32_t i = 0U; i < (sizeof(g_pull_down_rails) / sizeof(g_pull_down_rails[0])); i++)
    {
        if (selection == g_pull_down_rails[i].option)
        {
            return &g_pull_down_rails[i];
        }
    }

    APP_PRINT("Invalid pull-down rail selection.\r\n");

    return NULL;
}

static bool app_select_threshold (uint8_t                         rail,
                                  char const                    * p_prompt,
                                  app_threshold_option_t const ** pp_selection,
                                  bool                            severe_threshold)
{
    char line[UART_RX_LINE_SIZE] = {0};

    bool const is_dcdc1 = ((uint8_t) PMIC_RAA271084_OUTPUT_DCDC1 == rail);

    app_threshold_option_t const * p_options = NULL;
    uint32_t count = 0U;

    /* DCDC1 has a different threshold table from the other outputs. */
    if (is_dcdc1 && severe_threshold)
    {
        p_options = g_dcdc1_severe_thresholds;
        count     = sizeof(g_dcdc1_severe_thresholds) / sizeof(g_dcdc1_severe_thresholds[0]);
    }
    else if (is_dcdc1)
    {
        p_options = g_dcdc1_warn_thresholds;
        count     = sizeof(g_dcdc1_warn_thresholds) / sizeof(g_dcdc1_warn_thresholds[0]);
    }
    else if (severe_threshold)
    {
        p_options = g_regular_severe_thresholds;
        count     = sizeof(g_regular_severe_thresholds) / sizeof(g_regular_severe_thresholds[0]);
    }
    else
    {
        p_options = g_regular_warn_thresholds;
        count     = sizeof(g_regular_warn_thresholds) / sizeof(g_regular_warn_thresholds[0]);
    }

    APP_PRINT("\r\n%s:\r\n", p_prompt);
    for (uint32_t i = 0U; i < count; i++)
    {
        APP_PRINT("[%c] %s\r\n", p_options[i].option, p_options[i].p_name);
    }

    APP_PRINT("[B] Back\r\n");
    APP_PRINT("Enter selection: ");

    if (!app_read_line(line, sizeof(line)))
    {
        return false;
    }

    char selection = (char) toupper((unsigned char) app_trim(line)[0]);
    if ('B' == selection)
    {
        return false;
    }

    for (uint32_t i = 0U; i < count; i++)
    {
        if (selection == p_options[i].option)
        {
            *pp_selection = &p_options[i];

            return true;
        }
    }

    APP_PRINT("Invalid threshold selection.\r\n");

    return false;
}

/*******************************************************************************************************************//**
 * pmic callback
 *
 * @param[in] p_args                   Pointer to PMIC callback arguments.
 **********************************************************************************************************************/
void pmic_callback (pmic_callback_args_t * p_args)
{
    if ((NULL != p_args) && (PMIC_EVENT_INTERRUPT == p_args->event))
    {
        g_intb_fault = true;
    }
}
