/***********************************************************************************************************************
 * File Name   : stepper_mtr_main.c
 * Description : The main function and the processes of motor control application layer
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Includes <System Includes> , "Project Includes"
 **********************************************************************************************************************/
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include <math.h>
#include "rm_stepper_motor_resolver.h"
#include "application/stepper_mtr_main.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define STEPPER_MTR_FLG_SET                 (1) /* For flag set */
#define STEPPER_MTR_FLG_CLR                 (0) /* For flag clear */

#define STEPPER_MTR_SPEED_STOP_THRESHOLD    (10.0F)

/* rad/s -> rpm : rpm = rad/s * 60 / (2*PI) */
#define RADPS_TO_RPM(x)    ((x) * 9.5492965855137201461330258023506f)

/* rpm -> rad/s : rad/s = rpm * (2*PI) / 60 */
#define RPM_TO_RADPS(x)    ((x) * 0.10471975511965977461542144610932f)

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/
typedef enum e_stepper_motor_state
{
    STEPPER_MOTOR_STATE_STOP  = 0,
    STEPPER_MOTOR_STATE_RUN   = 1,
    STEPPER_MOTOR_STATE_RESET = 2,
    STEPPER_MOTOR_STATE_ERROR = 3
} stepper_motor_state_t;

/***********************************************************************************************************************
 * Global variables
 **********************************************************************************************************************/
user_stepper_motor_resolver_ctrl_t  g_stepper_mtr_ctrl;
stepper_motor_speed_position_data_t cmd_position_data =
{
    .e_step_mode               = STEPPER_MOTOR_SPEED_STEP_DISABLE,

    /* Choose control mode, must be the same with angle module configuration */
    .e_loop_mode               = STEPPER_MOTOR_SPEED_LOOP_MODE_POSITION,
    .position_reference_degree = 0
};

/***********************************************************************************************************************
 * Function
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name : stepper_mtr_sw_init
 * Description   : Initialization for SW structure
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void stepper_mtr_sw_init (void)
{
    /* Init 2 TAPA channel */
    fsp_err_t err = g_tapa0.p_api->open(&g_tapa0_ctrl, &g_tapa0_cfg);

    if (FSP_SUCCESS != err)
    {
        Log_Info("TAPA 0 open failed : Initial failed.\r\n");

        return;
    }
    else
    {
        err = g_tapa1.p_api->open(&g_tapa1_ctrl, &g_tapa1_cfg);
        if (FSP_SUCCESS != err)
        {
            /* De-init TAPA 0 */
            g_tapa0.p_api->close(&g_tapa0_ctrl);
            Log_Info("TAPA 1 open failed : Initial failed.\r\n");

            return;
        }
    }

    /* Enable Over-current detection ISR */
    R_BSP_IrqCfgEnable((IRQn_Type) 814U, 3U, NULL);

    /* Start 2 TAPA channel */
    err = g_tapa0.p_api->start(&g_tapa0_ctrl);

    if (FSP_SUCCESS != err)
    {
        /* Disable Over-current detection ISR */
        R_BSP_IrqDisable((IRQn_Type) 814);
        g_tapa0.p_api->close(&g_tapa0_ctrl);
        g_tapa1.p_api->close(&g_tapa1_ctrl);
        Log_Info("TAPA 0 start failed.\r\n");
    }
    else
    {
        err = g_tapa1.p_api->start(&g_tapa1_ctrl);
        if (FSP_SUCCESS != err)
        {
            /* Disable Over-current detection ISR */
            R_BSP_IrqDisable((IRQn_Type) 814);
            g_tapa0.p_api->stop(&g_tapa0_ctrl);
            g_tapa0.p_api->close(&g_tapa0_ctrl);
            g_tapa1.p_api->close(&g_tapa1_ctrl);
            Log_Info("TAPA 1 start failed.\r\n");
        }
    }
}                                      /* End of function stepper_mtr_sw_init() */

/*******************************************************************************************************************//**
 * Function Name : stepper_mtr_init
 * Description   : Initialization for Motor Vector Control resolver
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void stepper_mtr_init (void)
{
    /* Setting system variable */
    g_stepper_mtr_ctrl.g_stepper_motor_status_get   = STEPPER_MOTOR_RESOLVER_CTRL_STOP;
    g_stepper_mtr_ctrl.g_stepper_motor_error_check  = STEPPER_MOTOR_ERROR_NONE;
    g_stepper_mtr_ctrl.g_stepper_motor_timediv      = 0U;
    g_stepper_mtr_ctrl.g_stepper_motor_speed_get    = 0U;
    g_stepper_mtr_ctrl.g_stepper_motor_speed_set    = 0U;
    g_stepper_mtr_ctrl.g_stepper_motor_pos_get      = 0U;
    g_stepper_mtr_ctrl.g_stepper_motor_pos_set      = 0U;
    g_stepper_mtr_ctrl.g_stepper_motor_switch_state = 0U;
    g_stepper_mtr_ctrl.g_control_mode               = cmd_position_data.e_loop_mode;

    if (g_stepper_mtr_ctrl.g_control_mode != g_stepper_motor_sense_resolver0_extend.loop_mode)
    {
        Log_Info("Motor status : Initial failed.\r\n");
        Log_Info("Mismatch control mode configured by angle module or cmd_position_data\r\n");
        Log_Info("Please re-check your configuration\r\n\n");

        return;
    }

    /* Initializes the SW structure */
    stepper_mtr_sw_init();

    /* Initializes the module */
    fsp_err_t err = g_stepper_motor_resolver0.p_api->open(g_stepper_motor_resolver0.p_ctrl,
                                                          g_stepper_motor_resolver0.p_cfg);

    if (FSP_SUCCESS != err)
    {
        g_stepper_mtr_ctrl.g_init_status              = STEPPER_MOTOR_STATE_ERROR;
        g_stepper_mtr_ctrl.g_stepper_motor_status_get = STEPPER_MOTOR_STATE_ERROR;
    }
    else
    {
        g_stepper_mtr_ctrl.g_init_status = STEPPER_MTR_FLG_SET;
    }
}                                      /* End of function stepper_mtr_init() */

/***********************************************************************************************************************
 * Function Name : stepper_mtr_main
 * Description   : Main routine for Motor Vector Control with resolver
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void stepper_mtr_main (char rx_command[])
{
    /* Check early init status */
    if (g_stepper_mtr_ctrl.g_init_status == STEPPER_MOTOR_STATE_ERROR)
    {
        /* Motor init failed */
        Log_Info("Motor status : Initial failed.\r\n");
        Log_Info("Please verify software structure before run this application again.\n\n");

        return;
    }

    /* Motor init successfully */
    if (1U != g_stepper_mtr_ctrl.g_stepper_motor_switch_state) // Only receive command when not in decrease speed state
    {
        /* Process the received command */
        if (STEPPER_MOTOR_RESOLVER_CTRL_ERROR == g_stepper_mtr_ctrl.g_stepper_motor_status_get)
        {
            /* Only RESET and GET STATUS are allowed when motor is in error state */
            if ((strncmp(rx_command, "RESET", 5) == 0) && (strlen(rx_command) == 5))
            {
                command_reset();
            }
            else if ((strncmp(rx_command, "GET STATUS", 10) == 0) && (strlen(rx_command) == 10))
            {
                command_status();
            }
            else
            {
                Log_Info("This command is not allowed when motor is in error state.\n\n");
            }

            return;
        }

        /* Normal state */
        if ((strncmp(rx_command, "RUN P POS ", 10) == 0) && isdigit((unsigned char) rx_command[10]))
        {
            command_run_positive_pos(rx_command);
        }
        else if ((strncmp(rx_command, "RUN N POS ", 10) == 0) && isdigit((unsigned char) rx_command[10]))
        {
            command_run_negative_pos(rx_command);
        }
        else if ((strncmp(rx_command, "RUN CW ", 7) == 0) && isdigit((unsigned char) rx_command[7]))
        {
            command_run_cw(rx_command);
        }
        else if ((strncmp(rx_command, "RUN CCW ", 8) == 0) && isdigit((unsigned char) rx_command[8]))
        {
            command_run_ccw(rx_command);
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
        else if ((strncmp(rx_command, "GET SPEED", 9) == 0) && (strlen(rx_command) == 9))
        {
            command_get_speed();
        }
        else if ((strncmp(rx_command, "GET POS", 7) == 0) && (strlen(rx_command) == 7))
        {
            command_get_pos();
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
}                                      /* End of function stepper_mtr_main() */

/***********************************************************************************************************************
 * Function Name  command_help
 * Description    Process the received command 'HELP'
 * Return Value   None
 **********************************************************************************************************************/
void command_help (void)
{
    Log_Info("----------------------------- Available Commands -------------------------------\n\n");
    Log_Info("1. RUN <direction> <speed>         : Run motor in CW or CCW for specified speed.\n");
    Log_Info("2. RUN P POS <position>            : Run motor with positive position.\n");
    Log_Info("3. RUN N POS <position>            : Run motor with negative position.\n");
    Log_Info("4. GET SPEED                       : Get current speed of motor.\n");
    Log_Info("5. GET POS                         : Get current position of motor.\n");
    Log_Info("6. STOP                            : Set the motor to INACTIVE state.\n");
    Log_Info("7. RESET                           : Reset the motor.\n");
    Log_Info("8. GET STATUS                      : Get current status of motor.\n");
    Log_Info("9. HELP                            : Show this help message.\r\n\n");
}                                      /* End of function command_help() */

/***********************************************************************************************************************
 * Function Name : command_run_positive_pos
 * Description   : Process the received command 'RUN P POS <position>'
 *                 Run the motor to target positive position
 * @param[in]    : rx_command - Received command
 * Return Value  : None
 **********************************************************************************************************************/
void command_run_positive_pos (char rx_command[])
{
    int num;

    /* Get current control mode */
    g_stepper_mtr_ctrl.g_control_mode =
        (stepper_motor_speed_loop_mode_t) g_stepper_motor_speed0_ctrl.st_position_data.e_loop_mode;

    if (STEPPER_MOTOR_SPEED_LOOP_MODE_POSITION == g_stepper_mtr_ctrl.g_control_mode)
    {
        /* Get the motor status */
        g_stepper_motor_resolver0.p_api->statusGet(g_stepper_motor_resolver0.p_ctrl,
                                                   &g_stepper_mtr_ctrl.g_stepper_motor_status_get);

        /* Get position from command line */
        if ((sscanf(rx_command + 10, "%d%n", &g_stepper_mtr_ctrl.g_stepper_motor_pos_set,
                    &num) == 1) && (rx_command[10 + num] == '\0'))
        {
            if (32767 < g_stepper_mtr_ctrl.g_stepper_motor_pos_set)
            {
                g_stepper_mtr_ctrl.g_stepper_motor_pos_set = 32767;
                Log_Info("Max position exceeded, capped command value at 32767.\r\n");
            }

            cmd_position_data.position_reference_degree = (int16_t) (g_stepper_mtr_ctrl.g_stepper_motor_pos_set);

            /* Update motor position */
            g_stepper_motor_resolver0.p_api->positionSet(g_stepper_motor_resolver0.p_ctrl, &cmd_position_data);

            if (STEPPER_MOTOR_RESOLVER_CTRL_STOP == g_stepper_mtr_ctrl.g_stepper_motor_status_get)
            {
                g_stepper_motor_resolver0.p_api->run(g_stepper_motor_resolver0.p_ctrl);
                Log_Info("Start motor: OK.\r\n\n");
            }
            else if (STEPPER_MOTOR_RESOLVER_CTRL_RUN == g_stepper_mtr_ctrl.g_stepper_motor_status_get)
            {
                Log_Info("Updated position: OK.\r\n\n");
            }
            else if (STEPPER_MOTOR_RESOLVER_CTRL_ERROR == g_stepper_mtr_ctrl.g_stepper_motor_status_get)
            {
                Log_Info("Start motor: Failed. Error.\r\n\n");
            }
        }
        else
        {
            Log_Info("Start motor: Failed. Invalid Position.\r\n\n");
        }
    }
    else
    {
        Log_Info("Start motor: Failed. Invalid control mode.\r\n\n");
    }
}                                      /* End of function command_run_positive_pos() */

/***********************************************************************************************************************
 * Function Name : command_run_negative_pos
 * Description   : Process the received command 'RUN N POS <position>'
 *                 Run the motor to target negative position
 * @param[in]    : rx_command - Received command
 * Return Value  : None
 **********************************************************************************************************************/
void command_run_negative_pos (char rx_command[])
{
    int num;

    /* Get current control mode */
    g_stepper_mtr_ctrl.g_control_mode =
        (stepper_motor_speed_loop_mode_t) g_stepper_motor_speed0_ctrl.st_position_data.e_loop_mode;

    if (STEPPER_MOTOR_SPEED_LOOP_MODE_POSITION == g_stepper_mtr_ctrl.g_control_mode)
    {
        /* Get the motor status */
        g_stepper_motor_resolver0.p_api->statusGet(g_stepper_motor_resolver0.p_ctrl,
                                                   &g_stepper_mtr_ctrl.g_stepper_motor_status_get);

        /* Get position from command line */
        if ((sscanf(rx_command + 10, "%d%n", &g_stepper_mtr_ctrl.g_stepper_motor_pos_set,
                    &num) == 1) && (rx_command[10 + num] == '\0'))
        {
            if (32768 < g_stepper_mtr_ctrl.g_stepper_motor_pos_set)
            {
                g_stepper_mtr_ctrl.g_stepper_motor_pos_set = 32768;
                Log_Info("Max position exceeded, capped command value at -32768.\r\n");
            }

            cmd_position_data.position_reference_degree = (int16_t) -(g_stepper_mtr_ctrl.g_stepper_motor_pos_set);
            g_stepper_mtr_ctrl.g_stepper_motor_pos_set  = (int16_t) -g_stepper_mtr_ctrl.g_stepper_motor_pos_set;

            /* Update motor position */
            g_stepper_motor_resolver0.p_api->positionSet(g_stepper_motor_resolver0.p_ctrl, &cmd_position_data);

            if (STEPPER_MOTOR_RESOLVER_CTRL_STOP == g_stepper_mtr_ctrl.g_stepper_motor_status_get)
            {
                g_stepper_motor_resolver0.p_api->run(g_stepper_motor_resolver0.p_ctrl);
                Log_Info("Start motor: OK.\r\n\n");
            }
            else if (STEPPER_MOTOR_RESOLVER_CTRL_RUN == g_stepper_mtr_ctrl.g_stepper_motor_status_get)
            {
                Log_Info("Updated position: OK.\r\n\n");
            }
            else if (STEPPER_MOTOR_RESOLVER_CTRL_ERROR == g_stepper_mtr_ctrl.g_stepper_motor_status_get)
            {
                Log_Info("Start motor: Failed. Error.\r\n\n");
            }
        }
        else
        {
            Log_Info("Start motor: Failed. Invalid Position.\r\n\n");
        }
    }
    else
    {
        Log_Info("Start motor: Failed. Invalid control mode.\r\n\n");
    }
}                                      /* End of function command_run_negative_pos() */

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

    /* Get current control mode */
    g_stepper_mtr_ctrl.g_control_mode =
        (stepper_motor_speed_loop_mode_t) g_stepper_motor_speed0_ctrl.st_position_data.e_loop_mode;

    if (STEPPER_MOTOR_SPEED_LOOP_MODE_SPEED == g_stepper_mtr_ctrl.g_control_mode)
    {
        /* Get the motor status */
        g_stepper_motor_resolver0.p_api->statusGet(g_stepper_motor_resolver0.p_ctrl,
                                                   &g_stepper_mtr_ctrl.g_stepper_motor_status_get);

        /* Get speed from command line */
        if ((sscanf(rx_command + 7, "%d%n", &g_stepper_mtr_ctrl.g_stepper_motor_speed_set,
                    &num) == 1) && (rx_command[7 + num] == '\0'))
        {
            float f4_mech_speed_ref_limit = g_stepper_motor_speed0_extend.f_max_speed_rad /
                                            (float) g_stepper_motor_speed0_extend.mtr_param.u2_mtr_pp;

            if (g_stepper_mtr_ctrl.g_stepper_motor_speed_set <= f4_mech_speed_ref_limit)
            {
                /* Update motor speed */
                g_stepper_motor_resolver0.p_api->speedSet(g_stepper_motor_resolver0.p_ctrl,
                                                          (float) g_stepper_mtr_ctrl.g_stepper_motor_speed_set);

                if (STEPPER_MOTOR_RESOLVER_CTRL_STOP == g_stepper_mtr_ctrl.g_stepper_motor_status_get)
                {
                    g_stepper_motor_resolver0.p_api->run(g_stepper_motor_resolver0.p_ctrl);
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

    /* Get current control mode */
    g_stepper_mtr_ctrl.g_control_mode =
        (stepper_motor_speed_loop_mode_t) g_stepper_motor_speed0_ctrl.st_position_data.e_loop_mode;

    if (STEPPER_MOTOR_SPEED_LOOP_MODE_SPEED == g_stepper_mtr_ctrl.g_control_mode)
    {
        /* Get the motor status */
        g_stepper_motor_resolver0.p_api->statusGet(g_stepper_motor_resolver0.p_ctrl,
                                                   &g_stepper_mtr_ctrl.g_stepper_motor_status_get);

        /* Get speed from command line */
        if ((sscanf(rx_command + 8, "%d%n", &g_stepper_mtr_ctrl.g_stepper_motor_speed_set,
                    &num) == 1) && (rx_command[8 + num] == '\0'))
        {
            float f4_mech_speed_ref_limit = g_stepper_motor_speed0_extend.f_max_speed_rad /
                                            (float) g_stepper_motor_speed0_extend.mtr_param.u2_mtr_pp;

            if (g_stepper_mtr_ctrl.g_stepper_motor_speed_set <= f4_mech_speed_ref_limit)
            {
                /* Negative speed for Counter-Clockwise case */
                g_stepper_mtr_ctrl.g_stepper_motor_speed_set = -(g_stepper_mtr_ctrl.g_stepper_motor_speed_set);

                /* Update motor speed */
                g_stepper_motor_resolver0.p_api->speedSet(g_stepper_motor_resolver0.p_ctrl,
                                                          (float) g_stepper_mtr_ctrl.g_stepper_motor_speed_set);

                if (STEPPER_MOTOR_RESOLVER_CTRL_STOP == g_stepper_mtr_ctrl.g_stepper_motor_status_get)
                {
                    g_stepper_motor_resolver0.p_api->run(g_stepper_motor_resolver0.p_ctrl);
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

    /* Get the motor status */
    g_stepper_motor_resolver0.p_api->statusGet(g_stepper_motor_resolver0.p_ctrl,
                                               &g_stepper_mtr_ctrl.g_stepper_motor_status_get);

    if ((STEPPER_MOTOR_SPEED_LOOP_MODE_SPEED == g_stepper_mtr_ctrl.g_control_mode) &&
        (g_stepper_mtr_ctrl.g_stepper_motor_status_get == STEPPER_MOTOR_RESOLVER_CTRL_RUN))
    {
        g_stepper_mtr_ctrl.g_stepper_motor_switch_state = 1U;

        /* Set speed reference equal zero */
        g_stepper_mtr_ctrl.g_stepper_motor_speed_set = 0;
        err = g_stepper_motor_resolver0.p_api->speedSet(g_stepper_motor_resolver0.p_ctrl,
                                                        (float) g_stepper_mtr_ctrl.g_stepper_motor_speed_set);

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
    g_stepper_motor_resolver0.p_api->speedGet(g_stepper_motor_resolver0.p_ctrl,
                                              &g_stepper_mtr_ctrl.g_stepper_motor_speed_get);

    if (fabsf(g_stepper_mtr_ctrl.g_stepper_motor_speed_get) < STEPPER_MTR_SPEED_STOP_THRESHOLD)
    {
        err = g_stepper_motor_resolver0.p_api->stop(g_stepper_motor_resolver0.p_ctrl);

        err = g_stepper_motor_resolver0.p_api->reset(g_stepper_motor_resolver0.p_ctrl);

        /* Reset speed set and position set */
        g_stepper_mtr_ctrl.g_stepper_motor_speed_set = 0;
        g_stepper_mtr_ctrl.g_stepper_motor_pos_set   = 0;

        /* Reset status */
        g_stepper_mtr_ctrl.g_stepper_motor_error_check = STEPPER_MOTOR_ERROR_NONE;
        g_stepper_mtr_ctrl.g_stepper_motor_status_get  = STEPPER_MOTOR_RESOLVER_CTRL_STOP;

        /* Reset TAPA */
        g_tapa0.p_api->stopTrigger(g_tapa0.p_ctrl);
        g_tapa1.p_api->stopTrigger(g_tapa1.p_ctrl);

        /* Setting control mode
         * Change control mode in cmd_position_data struct
         */
        g_stepper_motor_resolver0.p_api->speedSet(g_stepper_motor_resolver0.p_ctrl, 0.0F);
        g_stepper_motor_resolver0.p_api->positionSet(g_stepper_motor_resolver0.p_ctrl, &cmd_position_data);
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
    if (g_stepper_mtr_ctrl.g_init_status == STEPPER_MOTOR_STATE_ERROR)
    {
        /* Motor init failed */
        Log_Info("Motor status : Initial failed.\r\n");
        Log_Info("Please verify sw and hw before run this application again.\r\n");

        return;
    }

    /* Get the motor status */
    g_stepper_motor_resolver0.p_api->statusGet(g_stepper_motor_resolver0.p_ctrl,
                                               &g_stepper_mtr_ctrl.g_stepper_motor_status_get);

    if ((g_stepper_mtr_ctrl.g_init_status == STEPPER_MTR_FLG_SET) &&
        (STEPPER_MOTOR_RESOLVER_CTRL_RUN == g_stepper_mtr_ctrl.g_stepper_motor_status_get))
    {
        /* Motor init successfully and running */
        Log_Info("Motor status : Active.\r\n");
    }
    else if ((g_stepper_mtr_ctrl.g_init_status == STEPPER_MTR_FLG_SET) &&
             (STEPPER_MOTOR_RESOLVER_CTRL_STOP == g_stepper_mtr_ctrl.g_stepper_motor_status_get))
    {
        /* Motor init successfully but not run yet */
        Log_Info("Motor status : Inactive.\r\n");
    }
    else if ((g_stepper_mtr_ctrl.g_init_status == STEPPER_MTR_FLG_SET) &&
             (STEPPER_MOTOR_RESOLVER_CTRL_ERROR == g_stepper_mtr_ctrl.g_stepper_motor_status_get))
    {
        /* Motor init successfully but runtime error occurred */
        Log_Info("Motor status : Error.\r\n\n");

        /* Print error information */
        stepper_mtr_error_info(g_stepper_mtr_ctrl.g_stepper_motor_error_check);
    }
    else
    {

        /* Do nothing */
        return;
    }

    /* Send info */

    if ((STEPPER_MOTOR_RESOLVER_CTRL_RUN == g_stepper_mtr_ctrl.g_stepper_motor_status_get) ||
        (STEPPER_MOTOR_RESOLVER_CTRL_STOP == g_stepper_mtr_ctrl.g_stepper_motor_status_get))
    {
        /* Get current control mode */
        g_stepper_mtr_ctrl.g_control_mode =
            (stepper_motor_speed_loop_mode_t) g_stepper_motor_speed0_ctrl.st_position_data.e_loop_mode;

        if (STEPPER_MOTOR_SPEED_LOOP_MODE_SPEED == g_stepper_mtr_ctrl.g_control_mode)
        {
            /* Get latest speed */
            g_stepper_motor_resolver0.p_api->speedGet(g_stepper_motor_resolver0.p_ctrl,
                                                      &g_stepper_mtr_ctrl.g_stepper_motor_speed_get);

            Log_Info("Current control mode: Speed\r\n");
            Log_Info("Motor measure speed : %d\n", (int16_t) g_stepper_mtr_ctrl.g_stepper_motor_speed_get);
            Log_Info("Motor command speed : %d\n\n", (int16_t) g_stepper_mtr_ctrl.g_stepper_motor_speed_set);
        }
        else
        {
            Log_Info("Current control mode: Position\r\n");

            /* Get latest position */
            int16_t temp_pos_get = 0;
            g_stepper_motor_position0.p_api->positionGet(&g_stepper_motor_position0_ctrl, &temp_pos_get);
            g_stepper_mtr_ctrl.g_stepper_motor_pos_get = (float) temp_pos_get;
            Log_Info("Motor measure position : %d\n", (int16_t) g_stepper_mtr_ctrl.g_stepper_motor_pos_get);
            Log_Info("Motor command position : %d\n\n", (int16_t) g_stepper_mtr_ctrl.g_stepper_motor_pos_set);
        }
    }
}                                      /* End of function command_status() */

/***********************************************************************************************************************
 * Function Name : command_get_speed
 * Description   : Process the received command 'GET SPEED'.
 *                 Get speed of the motor.
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void command_get_speed (void)
{
    /* Get the motor speed */
    g_stepper_motor_resolver0.p_api->speedGet(g_stepper_motor_resolver0.p_ctrl,
                                              &g_stepper_mtr_ctrl.g_stepper_motor_speed_get);

    if (g_stepper_mtr_ctrl.g_stepper_motor_speed_get >= (float) 0)
    {
        Log_Info("Motor direction : CW.\r\nMotor speed : %d\n\n",
                 (int16_t) g_stepper_mtr_ctrl.g_stepper_motor_speed_get);
    }
    else
    {
        Log_Info("Motor direction : CCW.\r\nMotor speed : %d\n\n",
                 (int16_t) g_stepper_mtr_ctrl.g_stepper_motor_speed_get);
    }
}                                      /* End of function command_get_speed() */

/***********************************************************************************************************************
 * Function Name : command_get_pos
 * Description   : Process the received command 'GET POS'.
 *                 Get position of the motor.
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void command_get_pos (void)
{
    /* Get latest position */
    int16_t temp_pos_get = 0;
    g_stepper_motor_position0.p_api->positionGet(&g_stepper_motor_position0_ctrl, &temp_pos_get);
    g_stepper_mtr_ctrl.g_stepper_motor_pos_get = (float) temp_pos_get;

    Log_Info("Motor position : %d\n\n", (int16_t) g_stepper_mtr_ctrl.g_stepper_motor_pos_get);
}                                      /* End of function command_get_pos() */

/***********************************************************************************************************************
 * Function Name : stepper_mtr_error_info
 * Description   : Print motor error information
 * Arguments     : u2_error_info
 * Return Value  : None
 **********************************************************************************************************************/
void stepper_mtr_error_info (uint16_t u2_error_info)
{
    switch (u2_error_info)
    {
        case STEPPER_MOTOR_ERROR_NONE:
        {
            Log_Info("Error: No Error.\r\n\n");
            break;
        }

        case STEPPER_MOTOR_ERROR_OVER_CURRENT_HW:
        {
            Log_Info("Error: Over Current Hardware Error.\r\n\n");
            break;
        }

        case STEPPER_MOTOR_ERROR_OVER_VOLTAGE:
        {
            Log_Info("Error: Over Voltage Error.\r\n\n");
            break;
        }

        case STEPPER_MOTOR_ERROR_OVER_SPEED:
        {
            Log_Info("Error: Over SPEED Error.\r\n\n");
            break;
        }

        case STEPPER_MOTOR_ERROR_LOW_VOLTAGE:
        {
            Log_Info("Error: Low Voltage Error.\r\n\n");
            break;
        }

        case STEPPER_MOTOR_ERROR_OVER_CURRENT_SW:
        {
            Log_Info("Error: Over Current Error.\r\n\n");
            break;
        }

        default:
        {
            Log_Info("Error: Unknown Error.\r\n\n");
            break;
        }
    }
}                                      /* End of function stepper_mtr_error_info() */

/***********************************************************************************************************************
 * Function Name : stepper_mtr_callback_resolver
 * Description   : Callback function of Motor Vector Control with resolver
 * Arguments     : p_args - Callback argument
 * Return Value  : None
 **********************************************************************************************************************/
void stepper_mtr_callback_resolver (stepper_motor_callback_args_t * p_args)
{
    switch (p_args->event)
    {
        case STEPPER_MOTOR_CALLBACK_EVENT_SPEED_FORWARD:
        {
            break;
        }

        case STEPPER_MOTOR_CALLBACK_EVENT_SPEED_BACKWARD:
        {
            if (1U == g_stepper_mtr_ctrl.g_stepper_motor_switch_state)
            {
                /* In switch state transition, check speed is settle down to zero */
                g_stepper_motor_resolver0.p_api->speedGet(g_stepper_motor_resolver0.p_ctrl,
                                                          &g_stepper_mtr_ctrl.g_stepper_motor_speed_get);

                if (fabsf(g_stepper_mtr_ctrl.g_stepper_motor_speed_get) < STEPPER_MTR_SPEED_STOP_THRESHOLD)
                {
                    /* Speed is near zero */
                    Log_Info("Stop motor : Successfully.\r\n\n");

                    g_stepper_mtr_ctrl.g_stepper_motor_switch_state = 0U;
                }
            }

            if ((g_stepper_mtr_ctrl.g_stepper_motor_error_check != STEPPER_MOTOR_ERROR_NONE) &&
                (g_stepper_mtr_ctrl.g_stepper_motor_status_get != STEPPER_MOTOR_RESOLVER_CTRL_ERROR))
            {
                /* Error occurred */
                Log_Info("Motor error occurred. Stop for safety.\r\n\n");

                g_stepper_mtr_ctrl.g_stepper_motor_status_get = STEPPER_MOTOR_RESOLVER_CTRL_ERROR;
            }

            break;
        }

        case STEPPER_MOTOR_CALLBACK_EVENT_CURRENT_FORWARD:
        {
            if ((STEPPER_MOTOR_RESOLVER_CTRL_ERROR != g_stepper_mtr_ctrl.g_stepper_motor_status_get) &&
                (g_stepper_motor_resolver0_ctrl.u1_run_mode == STEPPER_MOTOR_MODE_DRIVE))
            {
                g_stepper_motor_resolver0.p_api->errorCheck(g_stepper_motor_resolver0.p_ctrl,
                                                            &g_stepper_mtr_ctrl.g_stepper_motor_error_check);
            }

            break;
        }

        case STEPPER_MOTOR_CALLBACK_EVENT_CURRENT_BACKWARD:
        {
            break;
        }

        default:
        {
            break;
        }
    }
}                                      /* End of function stepper_mtr_callback_resolver() */

/***********************************************************************************************************************
 * Function Name : tapa_hi_z_overcurrent
 * Description   : TAPA HI-Z Interrupt callback function
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void tapa_hi_z_overcurrent (void)
{
    /* Trigger HI-Z for TAPA 1 */
    g_tapa1.p_api->startTrigger(g_tapa1.p_ctrl);

    /* Set error for stepper motor control module */
    g_stepper_motor_resolver0.p_api->errorSet(g_stepper_motor_resolver0.p_ctrl, STEPPER_MOTOR_ERROR_OVER_CURRENT_HW);
    g_stepper_mtr_ctrl.g_stepper_motor_error_check |= STEPPER_MOTOR_ERROR_OVER_CURRENT_HW;
}                                      /* End of function tapa_hi_z_overcurrent */
