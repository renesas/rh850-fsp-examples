#include "hal_data.h"
#include "mtr_main.h"
#include <string.h>
#include <stdio.h>
#include <ctype.h>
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

/*******************************************************************************************************************//**
 * Main routine for motor operation via UART module.
 **********************************************************************************************************************/
void user_command_handle (void)
{
    char command_string[MAX_BUFFER_SIZE];

    /* Parse and execute commands received via UART */
    if (data_receive(command_string, sizeof(command_string)))
    {
        /* Main routine of the motor control program */
        mtr_main(command_string);

        /* Clear the data of received string */
        memset(command_string, 0, sizeof(command_string));
    }
}

/***********************************************************************************************************************
 * Function Name  command_help
 * Description    Process the received command 'HELP'
 * Return Value   None
 **********************************************************************************************************************/
void command_help (void)
{
    Log_Info("----------------------------- Available Commands -------------------------------\r\n\n"
             "1. RUN <direction> <Motor index> <speed>    : Run motor in CW or CCW for \r\n"
             "                                              specific motor with specified speed.\r\n"
             "2. STOP <Motor index>                       : Set the motor to INACTIVE state.\r\n"
             "3. RESET <Motor index>                      : Reset the motor.\r\n"
             "4. GET STATUS <Motor index>                 : Get current status of motor.\r\n"
             "5. HELP                                     : Show this help message.\r\n\n");
}                                      /* End of function command_help() */

/***********************************************************************************************************************
 * Function Name : mtr_main
 * Description   : Main routine for processing the received command to control motor
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_main (char rx_command[])
{
    /* Process the received command */
    if ((strncmp(rx_command, "RUN CW 0 ", 9) == 0) && isdigit((unsigned char) rx_command[9]))
    {
        command_run_cw_0(rx_command);
    }
    else if ((strncmp(rx_command, "RUN CW 1 ", 9) == 0) && isdigit((unsigned char) rx_command[9]))
    {
        command_run_cw_1(rx_command);
    }
    else if ((strncmp(rx_command, "RUN CCW 0 ", 10) == 0) && isdigit((unsigned char) rx_command[10]))
    {
        command_run_ccw_0(rx_command);
    }
    else if ((strncmp(rx_command, "RUN CCW 1 ", 10) == 0) && isdigit((unsigned char) rx_command[10]))
    {
        command_run_ccw_1(rx_command);
    }
    else if ((strncmp(rx_command, "STOP 0", 6) == 0) && (strlen(rx_command) == 6))
    {
        command_stop_0();
    }
    else if ((strncmp(rx_command, "STOP 1", 6) == 0) && (strlen(rx_command) == 6))
    {
        command_stop_1();
    }
    else if ((strncmp(rx_command, "RESET 0", 7) == 0) && (strlen(rx_command) == 7))
    {
        command_reset_0();
    }
    else if ((strncmp(rx_command, "RESET 1", 7) == 0) && (strlen(rx_command) == 7))
    {
        command_reset_1();
    }
    else if ((strncmp(rx_command, "GET STATUS 0", 12) == 0) && (strlen(rx_command) == 12))
    {
        command_status_0();
    }
    else if ((strncmp(rx_command, "GET STATUS 1", 12) == 0) && (strlen(rx_command) == 12))
    {
        command_status_1();
    }
    else if ((strcmp(rx_command, "HELP") == 0) && (strlen(rx_command) == 4))
    {
        command_help();
    }
    else
    {
        Log_Info("Invalid Command.\n\n");
    }
}                                      /* End of function mtr_main() */

/*******************************************************************************************************************//**
 * Hi-Z control interrupt handler.
 **********************************************************************************************************************/
void hi_z_control_isr_0 (void)
{
    g_motor_sensorless0.p_api->errorSet(g_motor_sensorless0.p_ctrl, MOTOR_ERROR_OVER_CURRENT_HW);
    g_motor_control0.error_check |= MOTOR_ERROR_OVER_CURRENT_HW;
    g_tapa3.p_api->stopTrigger(&g_tapa3_ctrl);
}

void hi_z_control_isr_1 (void)
{
    g_motor_sensorless1.p_api->errorSet(g_motor_sensorless1.p_ctrl, MOTOR_ERROR_OVER_CURRENT_HW);
    g_motor_control1.error_check |= MOTOR_ERROR_OVER_CURRENT_HW;
    g_tapa4.p_api->stopTrigger(&g_tapa4_ctrl);
}

/*******************************************************************************************************************//**
 * main() is generated by the FSP Configuration editor and is used to generate threads if an RTOS is used.  This function
 * is called by main() when no RTOS is used.
 **********************************************************************************************************************/
#if (BSP_PE0_USED)
void hal_entry (void)
{
    fsp_err_t err = FSP_SUCCESS;

    /* TODO: add your own code here */
    /* Initialize the UART module */
    uart_init();

    /* PIC init */
    err = g_pic.p_api->open(&g_pic_ctrl, &g_pic_cfg);
    if (err != FSP_SUCCESS)
    {
        Log_Info(
            "Both motor has opened fail.\r\nRe-checking hardware setup and software configuration, then perform board reset.\r\n\n");
        while (1)
        {
            /* Trap core 0 here, user have to check and reset board */
            NOP();
        }
    }

    R_BSP_PESyncEnable(BSP_BARRIER_SYNC_CHANNEL_0,
                       (BSP_BARRIER_SYNC_CPU0 | BSP_BARRIER_SYNC_CPU1 | BSP_BARRIER_SYNC_CPU2));

    R_BSP_PESyncComplete(BSP_BARRIER_SYNC_CHANNEL_0, 0);

    /* Print Help command */
    command_help();

    /* Main Routine */
    while (1)
    {
        /* Process user's command in core 0 */
        user_command_handle();
    }
}

#endif

#if (BSP_PE1_USED)
void hal_entry_pe1 ()
{
    /* TODO: add your own code here */

    R_BSP_PESyncCheck(BSP_BARRIER_SYNC_CHANNEL_0);

    /* Notify that CPU0 has arrived at the barrier of channel n0 and and waiting for all CPUs has completed synchronization */
    R_BSP_PESyncComplete(BSP_BARRIER_SYNC_CHANNEL_0, 1);

    /* Initialize Motor Hall in core 1 */
    mtr_init_0();

    /* Main Routine */
    while (1)
    {
        /* Core 1 only processing motor interrupt handler: speed, current */
        NOP();
    }
}

#endif

#if (BSP_PE2_USED)
void hal_entry_pe2 ()
{
    /* TODO: add your own code here */

    R_BSP_PESyncCheck(BSP_BARRIER_SYNC_CHANNEL_0);

    /* Notify that CPU0 has arrived at the barrier of channel n0 and and waiting for all CPUs has completed synchronization */
    R_BSP_PESyncComplete(BSP_BARRIER_SYNC_CHANNEL_0, 2);

    /* Initialize Motor Hall in core 1 */
    mtr_init_1();

    /* Main Routine */
    while (1)
    {
        /* Core 1 only processing motor interrupt handler: speed, current */
        NOP();
    }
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
