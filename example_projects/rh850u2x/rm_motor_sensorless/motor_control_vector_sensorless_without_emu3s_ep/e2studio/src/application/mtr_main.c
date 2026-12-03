/***********************************************************************************************************************
 * File Name   : mtr_main.c
 * Description : The main function and the processes of motor control application layer
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Includes <System Includes> , "Project Includes"
 **********************************************************************************************************************/
#include "mtr_main.h"
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include <math.h>
#include "rm_motor_sensorless.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define MTR_FLG_SET                 (1) /* For flag set */
#define MTR_FLG_CLR                 (0) /* For flag clear */

#define MTR_SPEED_STOP_THRESHOLD    (100.0F)

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/
typedef enum e_motor_state
{
    MOTOR_STATE_STOP  = 0,
    MOTOR_STATE_RUN   = 1,
    MOTOR_STATE_RESET = 2,
} motor_state_t;

/***********************************************************************************************************************
 * Global variables
 **********************************************************************************************************************/
user_motor_sensorless_ctrl_t            g_mtr_ctrl;
extern const motor_instance_t           g_motor_sensorless0;
extern motor_sensorless_instance_ctrl_t g_motor_sensorless0_ctrl;
extern tapa_instance_ctrl_t             g_tapa0_ctrl;
extern const tapa_cfg_t                 g_tapa0_cfg;
extern const tapa_instance_t            g_tapa0;
extern motor_speed_instance_ctrl_t      g_motor_speed0_ctrl;

/***********************************************************************************************************************
 * Function
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name : mtr_sw_init
 * Description   : Initialization for SW structure
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_sw_init (void)
{
    g_tapa0.p_api->open(&g_tapa0_ctrl, &g_tapa0_cfg);
    R_BSP_IrqCfgEnable(INTTAPA3ESO_IRQn, 3U, NULL);
    g_tapa0.p_api->start(&g_tapa0_ctrl);
}                                      /* End of function mtr_sw_init() */

/*******************************************************************************************************************//**
 * Function Name : mtr_init
 * Description   : Initialization for Motor Vector Control sensorless
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_init (void)
{
    /* Setting system variable */
    g_mtr_ctrl.g_motor_status_get   = MOTOR_SENSORLESS_CTRL_STOP;
    g_mtr_ctrl.g_motor_error_check  = MOTOR_ERROR_NONE;
    g_mtr_ctrl.g_motor_timediv      = 0U;
    g_mtr_ctrl.g_motor_speed_get    = 0U;
    g_mtr_ctrl.g_motor_speed_set    = 0U;
    g_mtr_ctrl.g_motor_switch_state = 0U;
    g_mtr_ctrl.g_control_mode       = MOTOR_SPEED_LOOP_MODE_SPEED;

    /* Initializes the SW structure */
    mtr_sw_init();

    /* Initializes the module */
    g_motor_sensorless0.p_api->open(g_motor_sensorless0.p_ctrl, g_motor_sensorless0.p_cfg);
    g_mtr_ctrl.g_init_status = MTR_FLG_SET;
}                                      /* End of function mtr_init() */

/***********************************************************************************************************************
 * Function Name : mtr_main
 * Description   : Main routine for Motor Vector Control with sensorless
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_main (char rx_command[])
{
    if (1U != g_mtr_ctrl.g_motor_switch_state)
    {
        if ((strncmp(rx_command, "RUN CW ", 7) == 0) && isdigit((unsigned char) rx_command[7]))
        {
            if (MOTOR_SENSORLESS_CTRL_ERROR == g_mtr_ctrl.g_motor_status_get)
            {
                command_status();
            }
            else
            {
                command_run_cw(rx_command);
            }
        }
        else if ((strncmp(rx_command, "RUN CCW ", 8) == 0) && isdigit((unsigned char) rx_command[8]))
        {
            if (MOTOR_SENSORLESS_CTRL_ERROR == g_mtr_ctrl.g_motor_status_get)
            {
                command_status();
            }
            else
            {
                command_run_ccw(rx_command);
            }
        }
        else if ((strncmp(rx_command, "STOP", 4) == 0) && (strlen(rx_command) == 4))
        {
            command_stop();
        }
        else if ((strncmp(rx_command, "RESET", 5) == 0) && (strlen(rx_command) == 5))
        {
            command_reset();
        }
        else if ((strncmp(rx_command, "GET STATUS", 10) == 0) && (strlen(rx_command) == 10))
        {
            command_status();
        }
        else if ((strncmp(rx_command, "HELP", 4) == 0) && (strlen(rx_command) == 4))
        {
            command_help();
        }
        else
        {
            Log_Info("Invalid Command.\n\n");
        }
    }
    else
    {
        Log_Info("Invalid command when step down speed.\n\n");
    }
}                                      /* End of function mtr_main() */

/***********************************************************************************************************************
 * Function Name  command_help
 * Description    Process the received command 'HELP'
 * Return Value   None
 **********************************************************************************************************************/
void command_help (void)
{
    Log_Info("----------------------------- Available Commands -------------------------------\n\n");
    Log_Info("1. RUN <direction> <speed>         : Run motor in CW or CCW for specified speed.\n");
    Log_Info("2. STOP                            : Set the motor to INACTIVE state.\n");
    Log_Info("3. RESET                           : Reset the motor.\n");
    Log_Info("4. GET STATUS                      : Get current status of motor.\n");
    Log_Info("5. HELP                            : Show this help message.\r\n\n");
}                                      /* End of function command_help() */

/***********************************************************************************************************************
 * Function Name : command_run_cw
 * Description   : Process the received command 'RUN CW <speed>'
 *                 Run the motor in clockwise direction with specified speed.
 * @param[in]    : rx_command - Received command
 * Return Value  : None
 **********************************************************************************************************************/
void command_run_cw (char rx_command[])
{
    int num;

    if (MOTOR_SPEED_LOOP_MODE_SPEED == g_mtr_ctrl.g_control_mode)
    {
        if (g_mtr_ctrl.g_init_status == MTR_FLG_CLR)
        {
            g_mtr_ctrl.g_init_status = MTR_FLG_SET;
        }

        /* Get the motor status */
        g_motor_sensorless0.p_api->statusGet(&g_motor_sensorless0_ctrl, &g_mtr_ctrl.g_motor_status_get);

        /* Get speed from command line */
        if ((sscanf(rx_command + 7, "%d%n", &g_mtr_ctrl.g_motor_speed_set, &num) == 1) && (rx_command[7 + num] == '\0'))
        {
            if ((g_mtr_ctrl.g_motor_speed_set > 0) && (g_mtr_ctrl.g_motor_speed_set <= 4500))
            {
                /* Update motor speed */
                g_motor_sensorless0.p_api->speedSet(&g_motor_sensorless0_ctrl, (float) g_mtr_ctrl.g_motor_speed_set);

                if (MOTOR_SENSORLESS_CTRL_STOP == g_mtr_ctrl.g_motor_status_get)
                {
                    g_motor_sensorless0.p_api->run(&g_motor_sensorless0_ctrl);
                }

                Log_Info("Start motor: Successfully.\r\n\n");
            }
            else
            {
                Log_Info("Start motor: Failed. Invalid Speed.\r\n\n");
            }
        }
        else
        {
            Log_Info("Start motor: Failed. Invalid Speed.\r\n\n");
        }
    }
    else
    {
        Log_Info("Start motor: Failed. Invalid control mode.\r\n\n");
    }
}                                      /* End of function command_run_cw() */

/***********************************************************************************************************************
 * Function Name : command_run_ccw
 * Description   : Process the received command 'RUN CCW <speed>'
 *                 Run the motor in counterclockwise direction with specified speed.
 * @param[in]    : rx_command - Received command
 * Return Value  : None
 **********************************************************************************************************************/
void command_run_ccw (char rx_command[])
{
    int num;

    if (MOTOR_SPEED_LOOP_MODE_SPEED == g_mtr_ctrl.g_control_mode)
    {
        if (g_mtr_ctrl.g_init_status == MTR_FLG_CLR)
        {
            g_mtr_ctrl.g_init_status = MTR_FLG_SET;
        }

        /* Get the motor status */
        g_motor_sensorless0.p_api->statusGet(&g_motor_sensorless0_ctrl, &g_mtr_ctrl.g_motor_status_get);

        /* Get speed from command line */
        if ((sscanf(rx_command + 8, "%d%n", &g_mtr_ctrl.g_motor_speed_set, &num) == 1) && (rx_command[8 + num] == '\0'))
        {
            if ((g_mtr_ctrl.g_motor_speed_set > 0) && (g_mtr_ctrl.g_motor_speed_set <= 4500))
            {
                /* Negative speed for Counter-Clockwise case */
                g_mtr_ctrl.g_motor_speed_set = -(g_mtr_ctrl.g_motor_speed_set);

                /* Update motor speed */
                g_motor_sensorless0.p_api->speedSet(&g_motor_sensorless0_ctrl, (float) g_mtr_ctrl.g_motor_speed_set);

                if (MOTOR_SENSORLESS_CTRL_STOP == g_mtr_ctrl.g_motor_status_get)
                {
                    g_motor_sensorless0.p_api->run(&g_motor_sensorless0_ctrl);
                }

                Log_Info("Start motor: Successfully.\r\n\n");
            }
            else
            {
                Log_Info("Start motor: Failed. Invalid Speed.\r\n\n");
            }
        }
        else
        {
            Log_Info("Start motor: Failed. Invalid Speed.\r\n\n");
        }
    }
    else
    {
        Log_Info("Start motor: Failed. Invalid control mode.\r\n\n");
    }
}                                      /* End of function command_run_ccw() */

/***********************************************************************************************************************
 * Function Name : command_stop
 * Description   : Process the received command 'STOP'.
 *                 Stop the motor rotation and set the motor to INACTIVE state.
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void command_stop (void)
{
    fsp_err_t err = FSP_SUCCESS;

    if (MOTOR_SPEED_LOOP_MODE_SPEED == g_mtr_ctrl.g_control_mode)
    {
        /* Get the motor status */
        g_motor_sensorless0.p_api->statusGet(&g_motor_sensorless0_ctrl, &g_mtr_ctrl.g_motor_status_get);

        if (MOTOR_SENSORLESS_CTRL_RUN == g_mtr_ctrl.g_motor_status_get)
        {
            g_mtr_ctrl.g_motor_switch_state = 1U;

            /* Set speed reference equal zero */
            g_mtr_ctrl.g_motor_speed_set = 0;
            err = g_motor_sensorless0.p_api->speedSet(&g_motor_sensorless0_ctrl, (float) g_mtr_ctrl.g_motor_speed_set);
        }

        if (FSP_SUCCESS == err)
        {
            Log_Info("Motor is stopping, no command allowed.\r\n");
        }
        else
        {
            Log_Info("Stop motor : Failed.\r\n\n");
        }
    }
    else
    {
        Log_Info("Stop motor : Successfully.\r\n\n");
    }
}                                      /* End of function command_stop() */

/***********************************************************************************************************************
 * Function Name : command_reset
 * Description   : Process the received command 'RESET'.
 *                 Reset the motor control.
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void command_reset (void)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Get the motor speed */
    g_motor_sensorless0.p_api->speedGet(&g_motor_sensorless0_ctrl, &g_mtr_ctrl.g_motor_speed_get);

    if (fabsf(g_mtr_ctrl.g_motor_speed_get) < MTR_SPEED_STOP_THRESHOLD)
    {
        g_mtr_ctrl.g_motor_status_get   = MOTOR_SENSORLESS_CTRL_STOP;
        g_mtr_ctrl.g_motor_error_check  = MOTOR_ERROR_NONE;
        g_mtr_ctrl.g_motor_timediv      = 0U;
        g_mtr_ctrl.g_motor_speed_get    = 0U;
        g_mtr_ctrl.g_motor_speed_set    = 0U;
        g_mtr_ctrl.g_motor_switch_state = 0U;
        g_mtr_ctrl.g_control_mode       = MOTOR_SPEED_LOOP_MODE_SPEED;
        g_mtr_ctrl.g_init_status        = MTR_FLG_SET;

        err = g_motor_sensorless0.p_api->stop(&g_motor_sensorless0_ctrl);

        err = g_motor_sensorless0.p_api->reset(&g_motor_sensorless0_ctrl);

        g_tapa0.p_api->stopTrigger(&g_tapa0_ctrl);

        /* Reset speed set */
        g_mtr_ctrl.g_motor_speed_set = 0;
        g_motor_sensorless0.p_api->speedSet(g_motor_sensorless0.p_ctrl, 0.0F);

        if (FSP_SUCCESS == err)
        {
            Log_Info("Reset motor : Successfully.\r\n\n");
        }
        else
        {
            Log_Info("Reset motor : Failed.\r\n\n");
        }
    }
    else
    {
        Log_Info("Reset motor : Failed. Please stop motor before reset.\r\n\n");
    }
}                                      /* End of function command_reset() */

/***********************************************************************************************************************
 * Function Name : command_status
 * Description   : Process the received command 'GET STATUS'.
 *                 Get status of the motor.
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void command_status (void)
{
    /* Get the motor status */
    g_motor_sensorless0.p_api->statusGet(&g_motor_sensorless0_ctrl, &g_mtr_ctrl.g_motor_status_get);

    /* Send info */
    if (MOTOR_SENSORLESS_CTRL_RUN == g_mtr_ctrl.g_motor_status_get)
    {
        Log_Info("Motor status : Active.\r\n");
    }
    else if (MOTOR_SENSORLESS_CTRL_STOP == g_mtr_ctrl.g_motor_status_get)
    {
        Log_Info("Motor status : Inactive.\r\n");
    }
    else
    {
        Log_Info("Motor status : Error.\r\n");

        /* Print error information */
        mtr_error_info(g_mtr_ctrl.g_motor_error_check);
    }

    /* Get latest speed */
    g_motor_sensorless0.p_api->speedGet(&g_motor_sensorless0_ctrl, &g_mtr_ctrl.g_motor_speed_get);

    Log_Info("Current control mode: Speed\r\n");
    Log_Info("Motor measure speed : %d\n", (int16_t) g_mtr_ctrl.g_motor_speed_get);
    Log_Info("Motor command speed : %d\n\n", (int16_t) g_mtr_ctrl.g_motor_speed_set);
}                                      /* End of function command_status() */

/***********************************************************************************************************************
 * Function Name : mtr_error_info
 * Description   : Print motor error information
 * Arguments     : u2_error_info
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_error_info (uint16_t u2_error_info)
{
    const char * p_error_log_table[12] =
    {
        "Error: MOTOR_ERROR_OVER_CURRENT_HW.\r\n",
        "Error: MOTOR_ERROR_OVER_VOLTAGE.\r\n",
        "Error: MOTOR_ERROR_OVER_SPEED.\r\n",
        "Error: MOTOR_ERROR_HALL_TIMEOUT.\r\n",
        "Error: MOTOR_ERROR_BEMF_TIMEOUT.\r\n",
        "Error: MOTOR_ERROR_HALL_PATTERN.\r\n",
        "Error: MOTOR_ERROR_BEMF_PATTERN.\r\n",
        "Error: MOTOR_ERROR_LOW_VOLTAGE.\r\n",
        "Error: MOTOR_ERROR_OVER_CURRENT_SW.\r\n",
        "Error: MOTOR_ERROR_INDUCTION_CORRECT.\r\n",
        "Error: MOTOR_ERROR_ENCODER_Z_TIMEOUT.\r\n",
        "Error: MOTOR_ERROR_UNKNOWN.\r\n",
    };

    if (MOTOR_ERROR_NONE == u2_error_info)
    {
        Log_Info("Error: No Error.\r\n\n");
    }
    else
    {
        uint8_t u1_error_bit_mask;

        for (u1_error_bit_mask = 0U; u1_error_bit_mask < 12U; u1_error_bit_mask++)
        {
            if (1U == ((u2_error_info >> u1_error_bit_mask) & 0x1U))
            {
                Log_Info(p_error_log_table[u1_error_bit_mask]);
            }
        }
    }
}                                      /* End of function mtr_error_info() */

/***********************************************************************************************************************
 * Function Name : mtr_callback_sensorless
 * Description   : Callback function of Motor Vector Control with sensorless
 * Arguments     : p_args - Callback argument
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_callback_sensorless (motor_callback_args_t * p_args)
{
    switch (p_args->event)
    {
        case MOTOR_CALLBACK_EVENT_SPEED_FORWARD:
        {
            break;
        }

        case MOTOR_CALLBACK_EVENT_SPEED_BACKWARD:
        {
            if (1U == g_mtr_ctrl.g_motor_switch_state)
            {
                /* In switch state transition, check speed is settle down to zero */
                g_motor_sensorless0.p_api->speedGet(&g_motor_sensorless0_ctrl, &g_mtr_ctrl.g_motor_speed_get);

                if (fabsf(g_mtr_ctrl.g_motor_speed_get) < MTR_SPEED_STOP_THRESHOLD)
                {
                    g_motor_sensorless0.p_api->stop(&g_motor_sensorless0_ctrl);

                    /* Speed is near zero */
                    Log_Info("Stop motor : Successfully.\r\n\n");

                    g_mtr_ctrl.g_motor_switch_state = 0U;
                }
            }

            break;
        }

        case MOTOR_CALLBACK_EVENT_CURRENT_FORWARD:
        {
            g_motor_sensorless0.p_api->errorCheck(g_motor_sensorless0.p_ctrl, &g_mtr_ctrl.g_motor_error_check);
            g_motor_sensorless0.p_api->speedGet(&g_motor_sensorless0_ctrl, &g_mtr_ctrl.g_motor_speed_get);
            break;
        }

        case MOTOR_CALLBACK_EVENT_CURRENT_BACKWARD:
        {
            break;
        }

        default:
        {
            break;
        }
    }
}                                      /* End of function mtr_callback_sensorless() */

/***********************************************************************************************************************
 * Function Name : tapa_hi_z_overcurrent
 * Description   : TAPA HI-Z Interrupt callback function
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void tapa_hi_z_overcurrent (void)
{
    /* Return active interrupt vector number value */
    IRQn_Type irq = R_FSP_CurrentIrqGet();

    /* Clear pending IRQ to make sure it doesn't fire again after exiting */
    R_BSP_IrqStatusClear(irq);

    tapa_status_t hiz_status;
    g_tapa0.p_api->statusGet(&g_tapa0_ctrl, &hiz_status);

    if (TAPA_OUTPUT_LEVEL_LOW == hiz_status.u_phase_output_level)
    {
        if (MOTOR_ERROR_OVER_CURRENT_HW != (g_mtr_ctrl.g_motor_error_check & MOTOR_ERROR_OVER_CURRENT_HW))
        {
            Log_Info("Motor stopped due to Hi-z signal has been triggered.\r\n\n");
        }
    }

    g_motor_sensorless0.p_api->errorSet(g_motor_sensorless0.p_ctrl, MOTOR_ERROR_OVER_CURRENT_HW);
    g_mtr_ctrl.g_motor_error_check |= MOTOR_ERROR_OVER_CURRENT_HW;
}                                      /* End of function tapa_hi_z_overcurrent */
