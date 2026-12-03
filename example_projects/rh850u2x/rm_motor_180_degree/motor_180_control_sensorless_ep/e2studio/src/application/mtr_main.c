/***********************************************************************************************************************
 * File Name   : mtr_main.c
 * Description : Motor control application layer - command handling and motor state management
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Includes <System Includes> , "Project Includes"
 **********************************************************************************************************************/
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include <math.h>

#include "mtr_main.h"
#include "rm_motor_180_degree.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Global variables
 **********************************************************************************************************************/
user_motor_sensorless_ctrl_t            g_mtr_ctrl;
extern const motor_instance_t           g_motor_180_degree0;
extern motor_180_degree_instance_ctrl_t g_motor_180_degree0_ctrl;
extern tapa_instance_ctrl_t             g_tapa0_ctrl;
extern const tapa_cfg_t                 g_tapa0_cfg;
extern const tapa_instance_t            g_tapa0;

/***********************************************************************************************************************
 * Function
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Function Name : mtr_init
 * Description   : Initialization for Motor 180 Control Sensorless
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_init (void)
{
    /* Setting system variable */
    g_mtr_ctrl.g_motor_timediv     = 0U;
    g_mtr_ctrl.g_motor_speed_get   = 0U;
    g_mtr_ctrl.g_motor_speed_set   = 0U;
    g_mtr_ctrl.g_motor_error_check = MOTOR_ERROR_NONE;
    g_mtr_ctrl.g_motor_state       = MOTOR_STATE_STOP;
    g_mtr_ctrl.g_motor_status      = MOTOR_180_DEGREE_CTRL_STATUS_STOP;

    /* Initializes the motor 180 degree module */
    g_motor_180_degree0.p_api->open(g_motor_180_degree0.p_ctrl, g_motor_180_degree0.p_cfg);

    /* Enable TAPA0ESO for over current detection  */
    if (0U != g_tapa0_ctrl.open)
    {
        R_BSP_IrqCfgEnable(INTTAPA0ESO_IRQn, MTR_TAPA_IRQ_PRIORITY, NULL);
        g_tapa0.p_api->start(&g_tapa0_ctrl);
    }
    else
    {
        Log_Info("Warning: TAPA not opened, overcurrent protection disabled.\r\n\n");
    }
}                                      /* End of function mtr_init() */

/***********************************************************************************************************************
 * Function Name : mtr_main
 * Description   : Main routine for Motor 180 Control Sensorless
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_main (char rx_command[])
{
    if ((strncmp(rx_command, "RUN CW ", 7) == 0) && isdigit((unsigned char) rx_command[7]))
    {
        if (MOTOR_180_DEGREE_CTRL_STATUS_ERROR == g_mtr_ctrl.g_motor_status)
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
        if (MOTOR_180_DEGREE_CTRL_STATUS_ERROR == g_mtr_ctrl.g_motor_status)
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
        Log_Info("Invalid Command.\r\n\n");
    }
}                                      /* End of function mtr_main() */

/***********************************************************************************************************************
 * Function Name  command_help
 * Description    Process the received command 'HELP'
 * Return Value   None
 **********************************************************************************************************************/
void command_help (void)
{
    Log_Info("----------------------------- Available Commands -------------------------------\r\n\n");
    Log_Info("1. RUN <direction> <speed>         : Run motor in CW or CCW for specified speed.\r\n");
    Log_Info("2. STOP                            : Set the motor to INACTIVE state.\r\n");
    Log_Info("3. RESET                           : Reset the motor.\r\n");
    Log_Info("4. GET STATUS                      : Get current status and speed of motor.\r\n");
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

    /* Get the motor status */
    g_motor_180_degree0.p_api->statusGet(&g_motor_180_degree0_ctrl, &g_mtr_ctrl.g_motor_status);

    /* Get speed from command line */
    if ((sscanf(rx_command + 7, "%d%n", &g_mtr_ctrl.g_motor_speed_set, &num) == 1) && (rx_command[7 + num] == '\0'))
    {
        if ((g_mtr_ctrl.g_motor_speed_set > 0) && (g_mtr_ctrl.g_motor_speed_set <= 4500))
        {
            /* Update motor speed */
            g_motor_180_degree0.p_api->speedSet(&g_motor_180_degree0_ctrl, (float) g_mtr_ctrl.g_motor_speed_set);

            if (MOTOR_180_DEGREE_CTRL_STATUS_STOP == g_mtr_ctrl.g_motor_status)
            {
                g_motor_180_degree0.p_api->run(&g_motor_180_degree0_ctrl);
            }

            g_mtr_ctrl.g_motor_state = MOTOR_STATE_RUN;
            Log_Info("Start motor : Successfully.\r\n\n");
        }
        else
        {
            Log_Info("Start motor : Failed. Invalid Speed.\r\n\n");
        }
    }
    else
    {
        Log_Info("Start motor : Failed. Invalid Speed.\r\n\n");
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

    /* Get the motor status */
    g_motor_180_degree0.p_api->statusGet(&g_motor_180_degree0_ctrl, &g_mtr_ctrl.g_motor_status);

    /* Get speed from command line */
    if ((sscanf(rx_command + 8, "%d%n", &g_mtr_ctrl.g_motor_speed_set, &num) == 1) && (rx_command[8 + num] == '\0'))
    {
        if ((g_mtr_ctrl.g_motor_speed_set > 0) && (g_mtr_ctrl.g_motor_speed_set <= 4500))
        {
            /* Negative speed for Counter-Clockwise case */
            g_mtr_ctrl.g_motor_speed_set = -(g_mtr_ctrl.g_motor_speed_set);

            /* Update motor speed */
            g_motor_180_degree0.p_api->speedSet(&g_motor_180_degree0_ctrl, (float) g_mtr_ctrl.g_motor_speed_set);

            if (MOTOR_180_DEGREE_CTRL_STATUS_STOP == g_mtr_ctrl.g_motor_status)
            {
                g_motor_180_degree0.p_api->run(&g_motor_180_degree0_ctrl);
            }

            g_mtr_ctrl.g_motor_state = MOTOR_STATE_RUN;
            Log_Info("Start motor : Successfully.\r\n\n");
        }
        else
        {
            Log_Info("Start motor : Failed. Invalid Speed.\r\n\n");
        }
    }
    else
    {
        Log_Info("Start motor : Failed. Invalid Speed.\r\n\n");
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
    g_motor_180_degree0.p_api->statusGet(&g_motor_180_degree0_ctrl, &g_mtr_ctrl.g_motor_status);

    if (MOTOR_180_DEGREE_CTRL_STATUS_ERROR == g_mtr_ctrl.g_motor_status)
    {
        Log_Info("Stop motor : Failed. Motor is in error state.\r\n\n");
    }
    else if (MOTOR_180_DEGREE_CTRL_STATUS_STOP == g_mtr_ctrl.g_motor_status)
    {
        Log_Info("Stop motor : Motor is already stopped.\r\n\n");
    }
    else
    {
        err = g_motor_180_degree0.p_api->stop(&g_motor_180_degree0_ctrl);

        if (FSP_SUCCESS == err)
        {
            g_mtr_ctrl.g_motor_state = MOTOR_STATE_STOP;
            Log_Info("Stop motor : Successfully.\r\n\n");
        }
        else
        {
            Log_Info("Stop motor : Failed.\r\n\n");
        }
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

    g_mtr_ctrl.g_motor_status      = MOTOR_180_DEGREE_CTRL_STATUS_STOP;
    g_mtr_ctrl.g_motor_error_check = MOTOR_ERROR_NONE;
    g_mtr_ctrl.g_motor_state       = MOTOR_STATE_RESET;
    g_mtr_ctrl.g_motor_timediv     = 0U;
    g_mtr_ctrl.g_motor_speed_get   = 0U;
    g_mtr_ctrl.g_motor_speed_set   = 0U;

    err = g_motor_180_degree0.p_api->stop(&g_motor_180_degree0_ctrl);

    if (FSP_SUCCESS != err)
    {
        Log_Info("Reset motor : Failed (stop stage).\r\n\n");

        return;
    }

    err = g_motor_180_degree0.p_api->reset(&g_motor_180_degree0_ctrl);

    g_tapa0.p_api->stopTrigger(&g_tapa0_ctrl);

    if (FSP_SUCCESS == err)
    {
        /* Reset speed set */
        g_motor_180_degree0.p_api->speedSet(&g_motor_180_degree0_ctrl, (float) g_mtr_ctrl.g_motor_speed_set);

        Log_Info("Reset motor : Successfully.\r\n\n");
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
    g_motor_180_degree0.p_api->statusGet(&g_motor_180_degree0_ctrl, &g_mtr_ctrl.g_motor_status);

    /* Send info */
    if (MOTOR_180_DEGREE_CTRL_STATUS_RUN == g_mtr_ctrl.g_motor_status)
    {
        Log_Info("Motor status : Active.\r\n");
    }
    else if (MOTOR_180_DEGREE_CTRL_STATUS_STOP == g_mtr_ctrl.g_motor_status)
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
    g_motor_180_degree0.p_api->speedGet(&g_motor_180_degree0_ctrl, &g_mtr_ctrl.g_motor_speed_get);

    Log_Info("Motor measure speed : %d\r\n", (int16_t) g_mtr_ctrl.g_motor_speed_get);
    Log_Info("Motor command speed : %d\r\n\n", (int16_t) g_mtr_ctrl.g_motor_speed_set);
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
        Log_Info("Error : No Error.\r\n\n");
    }
    else
    {
        uint8_t u1_error_bit_mask;

        for (u1_error_bit_mask = 0U; u1_error_bit_mask < 13U; u1_error_bit_mask++)
        {
            if (1U == ((u2_error_info >> u1_error_bit_mask) & 0x1U))
            {
                Log_Info(p_error_log_table[u1_error_bit_mask]);
            }
        }
    }
}                                      /* End of function mtr_error_info() */

/***********************************************************************************************************************
 * Function Name : mtr_callback_event
 * Description   : Callback function of Motor 180 Control Sensorless
 * Arguments     : p_args - Callback argument
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_callback_event (motor_callback_args_t * p_args)
{
    switch (p_args->event)
    {
        case MOTOR_CALLBACK_EVENT_ADC_FORWARD:
        {
            break;
        }

        case MOTOR_CALLBACK_EVENT_ADC_BACKWARD:
        {
            break;
        }

        case MOTOR_CALLBACK_EVENT_CYCLE_FORWARD:
        {
            if (MOTOR_180_DEGREE_CTRL_STATUS_ERROR != g_mtr_ctrl.g_motor_status)
            {
                g_motor_180_degree0.p_api->errorCheck(g_motor_180_degree0.p_ctrl, &g_mtr_ctrl.g_motor_error_check);
            }

            break;
        }

        case MOTOR_CALLBACK_EVENT_CYCLE_BACKWARD:
        {
            break;
        }

        default:
        {
            break;
        }
    }
}                                      /* End of function mtr_callback_event() */

/***********************************************************************************************************************
 * Function Name : tapa_hi_z_overcurrent
 * Description   : TAPA HI-Z Interrupt callback function
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void tapa_hi_z_overcurrent (void)
{
    /* Return active interrupt number value */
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

    g_motor_180_degree0.p_api->errorSet(g_motor_180_degree0.p_ctrl, MOTOR_ERROR_OVER_CURRENT_HW);
    g_mtr_ctrl.g_motor_error_check |= MOTOR_ERROR_OVER_CURRENT_HW;
}                                      /* End of function tapa_hi_z_overcurrent */
