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
#include "rm_stepper_motor_open_loop.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define MTR_FLG_SET    (1)             /* For flag set */
#define MTR_FLG_CLR    (0)             /* For flag clear */

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/
typedef enum e_stepper_motor_state
{
    STEPPER_MOTOR_STATE_STOP  = 0,
    STEPPER_MOTOR_STATE_RUN   = 1,
    STEPPER_MOTOR_STATE_RESET = 2,
} stepper_motor_state_t;

/***********************************************************************************************************************
 * Global variables
 **********************************************************************************************************************/
user_stepper_motor_open_loop_ctrl_t              g_mtr_ctrl;
extern const stepper_motor_open_loop_instance_t  g_stepper_motor_open_loop0;
extern stepper_motor_open_loop_instance_ctrl_t   g_stepper_motor_open_loop0_ctrl;
extern const stepper_motor_driver_extended_cfg_t g_stepper_motor_driver0_extend;
extern stepper_motor_driver_instance_ctrl_t      g_stepper_motor_driver0_ctrl;
extern tapa_instance_ctrl_t  g_tapa0_ctrl;
extern const tapa_cfg_t      g_tapa0_cfg;
extern const tapa_instance_t g_tapa0;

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
}                                      /* End of function mtr_sw_init() */

/*******************************************************************************************************************//**
 * Function Name : mtr_init
 * Description   : Initialization for Motor Vector Control open_loop
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_init (void)
{
    /* Setting system variable */
    g_mtr_ctrl.g_stepper_motor_status_get          = STEPPER_MOTOR_OPEN_LOOP_CTRL_STOP;
    g_mtr_ctrl.g_stepper_motor_error_check         = STEPPER_MOTOR_OPEN_LOOP_ERROR_NONE;
    g_mtr_ctrl.g_stepper_motor_timediv             = 0U;
    g_mtr_ctrl.g_stepper_motor_speed_set           = 0U;
    g_mtr_ctrl.g_stepper_motor_step_set            = 0U;
    g_mtr_ctrl.g_stepper_motor_phase_a_voltage_set = 0.0F;
    g_mtr_ctrl.g_stepper_motor_phase_b_voltage_set = 0.0F;
    g_mtr_ctrl.g_motor_status_flag                 = MTR_FLG_CLR;

    /* Initializes the SW structure */
    mtr_sw_init();

    /* Initializes the module */
    g_stepper_motor_open_loop0.p_api->open(g_stepper_motor_open_loop0.p_ctrl, g_stepper_motor_open_loop0.p_cfg);
}                                      /* End of function mtr_init() */

/***********************************************************************************************************************
 * Function Name : mtr_main
 * Description   : Main routine for Motor Vector Control with open_loop
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_main (char rx_command[])
{
    /* Process the received command */
    if ((strncmp(rx_command, "RUN CW ", 7) == 0) && isdigit((unsigned char) rx_command[7]))
    {
        command_run_cw(rx_command);
    }
    else if ((strncmp(rx_command, "RUN CCW ", 8) == 0) && isdigit((unsigned char) rx_command[8]))
    {
        command_run_ccw(rx_command);
    }
    else if (strncmp(rx_command, "SET VOL ", 8) == 0)
    {
        command_set_voltage(rx_command);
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
}                                      /* End of function mtr_main() */

/***********************************************************************************************************************
 * Function Name  command_help
 * Description    Process the received command 'HELP'
 * Return Value   None
 **********************************************************************************************************************/
void command_help (void)
{
    Log_Info("----------------------------- Available Commands -------------------------------\n\n");
    Log_Info("1. RUN <direction> <speed> <steps> : Run motor in CW or CCW for specified speed and steps.\n");
    Log_Info("2. SET VOL <voltage a> <voltage b> : Set voltage output for phase a and phase b.\n");
    Log_Info("3. STOP                            : Set the motor to INACTIVE state.\n");
    Log_Info("4. RESET                           : Reset motor.\n");
    Log_Info("5. GET STATUS                      : Get current status of motor.\n");
    Log_Info("6. HELP                            : Show this help message.\r\n\n");
}                                      /* End of function command_help() */

/***********************************************************************************************************************
 * Function Name : command_run_cw
 * Description   : Process the received command 'RUN CW <speed> <steps>'
 *                 Run the motor in clockwise direction with specified speed, steps.
 * @param[in]    : rx_command - Received command
 * Return Value  : None
 **********************************************************************************************************************/
void command_run_cw (char rx_command[])
{
    if (g_mtr_ctrl.g_motor_status_flag == MTR_FLG_CLR)
    {
        g_mtr_ctrl.g_motor_status_flag = MTR_FLG_SET;
    }

    /* Get the motor status */
    g_stepper_motor_open_loop0.p_api->statusGet(&g_stepper_motor_open_loop0_ctrl,
                                                &g_mtr_ctrl.g_stepper_motor_status_get);

    if (g_mtr_ctrl.g_stepper_motor_status_get != STEPPER_MOTOR_OPEN_LOOP_CTRL_ERROR)
    {
        /* Get speed from command line */
        if (sscanf(rx_command + 7, "%d %d", &g_mtr_ctrl.g_stepper_motor_speed_set,
                   &g_mtr_ctrl.g_stepper_motor_step_set) == 2)
        {
            if ((g_mtr_ctrl.g_stepper_motor_speed_set >= 0) && (g_mtr_ctrl.g_stepper_motor_speed_set <= 4500))
            {
                /* Update motor speed */
                g_stepper_motor_open_loop0.p_api->speedSet(&g_stepper_motor_open_loop0_ctrl,
                                                           (float) g_mtr_ctrl.g_stepper_motor_speed_set);

                /* Update steps */
                g_stepper_motor_open_loop0.p_api->stepSet(g_stepper_motor_open_loop0.p_ctrl,
                                                          (uint32_t) g_mtr_ctrl.g_stepper_motor_step_set);

                if (STEPPER_MOTOR_OPEN_LOOP_CTRL_STOP == g_mtr_ctrl.g_stepper_motor_status_get)
                {
                    g_stepper_motor_open_loop0.p_api->run(&g_stepper_motor_open_loop0_ctrl);
                }

                Log_Info("Start motor: Successfully.\r\n\n");
            }
            else
            {
                Log_Info("Start motor: Failed. Invalid Speed or Step.\r\n\n");
            }
        }
        else
        {
            Log_Info("Start motor: Failed. Invalid command format.\r\n\n");
        }
    }
    else
    {
        Log_Info("Motor status                  : Error.\r\n\n");

        /* Print error information */
        mtr_error_info(g_mtr_ctrl.g_stepper_motor_error_check);
    }
}                                      /* End of function command_run_cw() */

/***********************************************************************************************************************
 * Function Name : command_run_ccw
 * Description   : Process the received command 'RUN CCW <speed> <steps>'
 *                 Run the motor in counterclockwise direction with specified speed, steps.
 * @param[in]    : rx_command - Received command
 * Return Value  : None
 **********************************************************************************************************************/
void command_run_ccw (char rx_command[])
{
    if (g_mtr_ctrl.g_motor_status_flag == MTR_FLG_CLR)
    {
        g_mtr_ctrl.g_motor_status_flag = MTR_FLG_SET;
    }

    /* Get the motor status */
    g_stepper_motor_open_loop0.p_api->statusGet(&g_stepper_motor_open_loop0_ctrl,
                                                &g_mtr_ctrl.g_stepper_motor_status_get);

    if (g_mtr_ctrl.g_stepper_motor_status_get != STEPPER_MOTOR_OPEN_LOOP_CTRL_ERROR)
    {
        /* Get speed from command line */
        if (sscanf(rx_command + 8, "%d %d", &g_mtr_ctrl.g_stepper_motor_speed_set,
                   &g_mtr_ctrl.g_stepper_motor_step_set) == 2)
        {
            if ((g_mtr_ctrl.g_stepper_motor_speed_set > 0) && (g_mtr_ctrl.g_stepper_motor_speed_set <= 4500))
            {
                /* Negative speed for Counter-Clockwise case */
                g_mtr_ctrl.g_stepper_motor_speed_set = -(g_mtr_ctrl.g_stepper_motor_speed_set);

                /* Update motor speed */
                g_stepper_motor_open_loop0.p_api->speedSet(&g_stepper_motor_open_loop0_ctrl,
                                                           (float) g_mtr_ctrl.g_stepper_motor_speed_set);

                /* Update steps */
                g_stepper_motor_open_loop0.p_api->stepSet(g_stepper_motor_open_loop0.p_ctrl,
                                                          (uint32_t) g_mtr_ctrl.g_stepper_motor_step_set);

                if (STEPPER_MOTOR_OPEN_LOOP_CTRL_STOP == g_mtr_ctrl.g_stepper_motor_status_get)
                {
                    g_stepper_motor_open_loop0.p_api->run(&g_stepper_motor_open_loop0_ctrl);
                }

                Log_Info("Start motor: Successfully.\r\n\n");
            }
            else
            {
                Log_Info("Start motor: Failed. Invalid Speed or Step.\r\n\n");
            }
        }
        else
        {
            Log_Info("Start motor: Failed. Invalid command format.\r\n\n");
        }
    }
    else
    {
        Log_Info("Motor status                  : Error.\r\n\n");

        /* Print error information */
        mtr_error_info(g_mtr_ctrl.g_stepper_motor_error_check);
    }
}                                      /* End of function command_run_ccw() */

/***********************************************************************************************************************
 * Function Name : command_set_voltage
 * Description   : Process the received command 'SET VOL <voltage_phase_a> <voltage_phase_b>'
 *                 Set voltage output for phase a and phase b.
 * @param[in]    : rx_command - Received command
 * Return Value  : None
 **********************************************************************************************************************/
void command_set_voltage (char rx_command[])
{
    float voltage_a;
    float voltage_b;

    /* Parse command: SET VOL <voltage_phase_a> <voltage_phase_b> */
    if (sscanf(rx_command + 8, "%f %f", &voltage_a, &voltage_b) == 2)
    {
        /* Range check */
        if ((voltage_a >= 0.0F) && (voltage_a <= 24.0F) &&
            (voltage_b >= 0.0F) && (voltage_b <= 24.0F))
        {
            g_mtr_ctrl.g_stepper_motor_phase_a_voltage_set = voltage_a;
            g_mtr_ctrl.g_stepper_motor_phase_b_voltage_set = voltage_b;

            /* Update voltage output */
            g_stepper_motor_open_loop0.p_api->phaseVoltageSet(&g_stepper_motor_open_loop0_ctrl,
                                                              g_mtr_ctrl.g_stepper_motor_phase_a_voltage_set,
                                                              g_mtr_ctrl.g_stepper_motor_phase_b_voltage_set);

            Log_Info("Set voltage: Successfully.\r\n\n");
        }
        else
        {
            Log_Info("Set voltage: Failed. Invalid Voltage.\r\n\n");
        }
    }
    else
    {
        Log_Info("Set voltage: Failed. Invalid command format.\r\n\n");
    }
}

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
    g_stepper_motor_open_loop0.p_api->statusGet(&g_stepper_motor_open_loop0_ctrl,
                                                &g_mtr_ctrl.g_stepper_motor_status_get);

    if (STEPPER_MOTOR_OPEN_LOOP_CTRL_RUN == g_mtr_ctrl.g_stepper_motor_status_get)
    {
        err = g_stepper_motor_open_loop0.p_api->stop(&g_stepper_motor_open_loop0_ctrl);
    }

    if (FSP_SUCCESS == err)
    {
        Log_Info("Stop motor : Successfully\r\n\n");
    }
    else
    {
        Log_Info("Stop motor : Failed.\r\n\n");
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

    /* Get the motor status */
    g_stepper_motor_open_loop0.p_api->statusGet(&g_stepper_motor_open_loop0_ctrl,
                                                &g_mtr_ctrl.g_stepper_motor_status_get);

    if (STEPPER_MOTOR_OPEN_LOOP_CTRL_RUN == g_mtr_ctrl.g_stepper_motor_status_get)
    {
        err = g_stepper_motor_open_loop0.p_api->stop(&g_stepper_motor_open_loop0_ctrl);
    }

    if (FSP_SUCCESS == err)
    {
        err = g_stepper_motor_open_loop0.p_api->reset(&g_stepper_motor_open_loop0_ctrl);
    }

    /* Reset TAPA */
    g_tapa0.p_api->stopTrigger(g_tapa0.p_ctrl);
    g_tapa1.p_api->stopTrigger(g_tapa1.p_ctrl);

    if (FSP_SUCCESS == err)
    {
        Log_Info("Reset motor : Successfully\r\n\n");
    }
    else
    {
        Log_Info("Reset motor : Failed.\r\n\n");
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
    g_stepper_motor_open_loop0.p_api->statusGet(&g_stepper_motor_open_loop0_ctrl,
                                                &g_mtr_ctrl.g_stepper_motor_status_get);

    /* Send info */
    if (STEPPER_MOTOR_OPEN_LOOP_CTRL_RUN == g_mtr_ctrl.g_stepper_motor_status_get)
    {
        Log_Info("Motor status                  : Active.\r\n");
    }
    else if (STEPPER_MOTOR_OPEN_LOOP_CTRL_STOP == g_mtr_ctrl.g_stepper_motor_status_get)
    {
        Log_Info("Motor status                  : Inactive.\r\n");
    }
    else
    {
        Log_Info("Motor status                  : Error.\r\n\n");

        /* Print error information */
        mtr_error_info(g_mtr_ctrl.g_stepper_motor_error_check);
    }

    if ((STEPPER_MOTOR_OPEN_LOOP_CTRL_RUN == g_mtr_ctrl.g_stepper_motor_status_get) ||
        (STEPPER_MOTOR_OPEN_LOOP_CTRL_STOP == g_mtr_ctrl.g_stepper_motor_status_get))
    {
        /* Get phase voltage set */
        g_mtr_ctrl.g_stepper_motor_phase_a_voltage_set = g_stepper_motor_driver0_ctrl.f_v_ref_a;
        g_mtr_ctrl.g_stepper_motor_phase_b_voltage_set = g_stepper_motor_driver0_ctrl.f_v_ref_b;

        if (STEPPER_MOTOR_DRIVER_MODE_FULLSTEP == g_stepper_motor_driver0_extend.control_mode)
        {
            Log_Info("Motor control mode            : Full-step.\r\n");
        }
        else if (STEPPER_MOTOR_DRIVER_MODE_HALFSTEP == g_stepper_motor_driver0_extend.control_mode)
        {
            Log_Info("Motor control mode            : Half-step.\r\n");
        }

        if (g_mtr_ctrl.g_stepper_motor_speed_set >= 0)
        {
            Log_Info("Direction                     : CW.\r\n");
        }
        else if (g_mtr_ctrl.g_stepper_motor_speed_set <= 0)
        {
            Log_Info("Direction                     : CCW.\r\n");
        }

        Log_Info("Motor command voltage phase a : %d\n", (int16_t) g_mtr_ctrl.g_stepper_motor_phase_a_voltage_set);
        Log_Info("Motor command voltage phase b : %d\n", (int16_t) g_mtr_ctrl.g_stepper_motor_phase_b_voltage_set);
        Log_Info("Motor command steps           : %d\n", (uint32_t) g_mtr_ctrl.g_stepper_motor_step_set);
        Log_Info("Motor command speed           : %d\n\n", (int16_t) g_mtr_ctrl.g_stepper_motor_speed_set);
    }
}                                      /* End of function command_status() */

/***********************************************************************************************************************
 * Function Name : mtr_error_info
 * Description   : Print motor error information
 * Arguments     : u2_error_info
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_error_info (uint16_t u2_error_info)
{
    switch (u2_error_info)
    {
        case STEPPER_MOTOR_OPEN_LOOP_ERROR_NONE:
        {
            Log_Info("Error                         : No Error.\r\n\n");
            break;
        }

        case STEPPER_MOTOR_OPEN_LOOP_ERROR_OVER_CURRENT_HW:
        {
            Log_Info("Error: Over Current Hardware Error.\r\n\n");
            break;
        }

        case STEPPER_MOTOR_OPEN_LOOP_ERROR_OVER_VOLTAGE:
        {
            Log_Info("Error                         : Over Voltage Error.\r\n\n");
            break;
        }

        case STEPPER_MOTOR_OPEN_LOOP_ERROR_LOW_VOLTAGE:
        {
            Log_Info("Error                         : Low Voltage Error.\r\n\n");
            break;
        }

        case STEPPER_MOTOR_OPEN_LOOP_ERROR_OVER_CURRENT_SW:
        {
            Log_Info("Error                         : Over Current Error.\r\n\n");
            break;
        }

        default:
        {
            Log_Info("Error                         : Unknown Error.\r\n\n");
            break;
        }
    }
}                                      /* End of function mtr_error_info() */

/***********************************************************************************************************************
 * Function Name : mtr_callback_open_loop
 * Description   : Callback function to handle event interrupt
 * Arguments     : p_args - Callback argument
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_callback_open_loop (stepper_motor_open_loop_callback_args_t * p_args)
{
    /* Get the motor status */
    g_stepper_motor_open_loop0.p_api->statusGet(&g_stepper_motor_open_loop0_ctrl,
                                                &g_mtr_ctrl.g_stepper_motor_status_get);

    switch (p_args->event)
    {
        case STEPPER_MOTOR_OPEN_LOOP_CALLBACK_EVENT_CURRENT_FORWARD:
        {
            if (STEPPER_MOTOR_OPEN_LOOP_CTRL_ERROR != g_mtr_ctrl.g_stepper_motor_status_get)
            {
                g_stepper_motor_open_loop0.p_api->errorCheck(g_stepper_motor_open_loop0.p_ctrl,
                                                             &g_mtr_ctrl.g_stepper_motor_error_check);
            }

            break;
        }

        default:
        {
            break;
        }
    }
}                                      /* End of function mtr_callback_open_loop() */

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

    g_stepper_motor_open_loop0.p_api->errorSet(g_stepper_motor_open_loop0.p_ctrl,
                                               STEPPER_MOTOR_OPEN_LOOP_ERROR_OVER_CURRENT_HW);
    g_mtr_ctrl.g_stepper_motor_error_check |= STEPPER_MOTOR_OPEN_LOOP_ERROR_OVER_CURRENT_HW;
}                                      /* End of function tapa_hi_z_overcurrent */
