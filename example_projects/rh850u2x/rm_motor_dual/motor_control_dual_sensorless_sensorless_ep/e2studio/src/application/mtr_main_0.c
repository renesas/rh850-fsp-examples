#include <application/mtr_main.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define MTR_FLG_SET    (1)             /* For flag set */
#define MTR_FLG_CLR    (0)             /* For flag clear */

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function prototypes
 **********************************************************************************************************************/
extern void user_command_handle(void);

/***********************************************************************************************************************
 * Global variables
 **********************************************************************************************************************/
motor_control_data_t g_motor_control0 =
{
    .error_check = 0U,                 /* Motor errors */
    .status_get  = 0U,                 /* Motor status */
    .speed_get   = 0.0F,               /* Motor speed getting */
    .speed_set   = 0U,                 /* Motor speed setting */
    .timediv     = 0U,                 /* Motor time division for communicate */
};

/***********************************************************************************************************************
 * Function
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Function Name : mtr_init_0
 * Description   : Initialization for Motor Vector Control Hall sensors
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_init_0 (void)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Setting the system variables */
    g_motor_control0.status_get = MOTOR_SENSORLESS_CTRL_STOP;

    /* Over current detection initialize */
    g_tapa3.p_api->open(&g_tapa3_ctrl, &g_tapa3_cfg);
    R_BSP_IrqCfgEnable((IRQn_Type) 814U, 2U, NULL);
    g_tapa3.p_api->start(&g_tapa3_ctrl);

    /* Initializes the module */
    err = g_motor_sensorless0.p_api->open(&g_motor_sensorless0_ctrl, &g_motor_sensorless0_cfg);

    if (err != FSP_SUCCESS)
    {
        Log_Info(
            "Motor 0 has opened fail.\r\nRe-checking hardware setup and software configuration, then perform board reset.\r\n\n");
    }
}                                      /* End of function mtr_init_0() */

/***********************************************************************************************************************
 * Function Name : command_run_cw_0
 * Description   : Process the received command 'RUN CW <speed>'
 *                 Run the motor in clockwise direction with specified speed.
 * @param[in]    : rx_command - Received command
 * Return Value  : None
 **********************************************************************************************************************/
void command_run_cw_0 (char rx_command[])
{
    int num;

    /* Get the motor status */
    g_motor_sensorless0.p_api->statusGet(&g_motor_sensorless0_ctrl, &g_motor_control0.status_get);

    /* Get speed from command line */
    if ((sscanf(rx_command + 9, "%d%n", &g_motor_control0.speed_set, &num) == 1) && (rx_command[9 + num] == '\0'))
    {
        if ((g_motor_control0.speed_set > 0) && (g_motor_control0.speed_set <= 4500))
        {
            /* Update motor speed */
            g_motor_sensorless0.p_api->speedSet(&g_motor_sensorless0_ctrl, (float) g_motor_control0.speed_set);

            if (MOTOR_SENSORLESS_CTRL_STOP == g_motor_control0.status_get)
            {
                g_motor_sensorless0.p_api->run(&g_motor_sensorless0_ctrl);
                Log_Info("Start motor: Successfully.\r\n\n");
            }
            else if (MOTOR_SENSORLESS_CTRL_RUN == g_motor_control0.status_get)
            {
                Log_Info("Motor has started, speed is updated.\r\n\n");
            }
            else if (MOTOR_SENSORLESS_CTRL_ERROR == g_motor_control0.status_get)
            {
                Log_Info("Start motor: failed.\r\n\n");

                /* Print error information */
                mtr_error_info_0(g_motor_control0.error_check);
            }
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
}                                      /* End of function command_run_cw_0() */

/***********************************************************************************************************************
 * Function Name : command_run_ccw_0
 * Description   : Process the received command 'RUN CCW <speed>'
 *                 Run the motor in counterclockwise direction with specified speed.
 * @param[in]    : rx_command - Received command
 * Return Value  : None
 **********************************************************************************************************************/
void command_run_ccw_0 (char rx_command[])
{
    int num;

    /* Get the motor status */
    g_motor_sensorless0.p_api->statusGet(&g_motor_sensorless0_ctrl, &g_motor_control0.status_get);

    /* Get speed from command line */
    if ((sscanf(rx_command + 10, "%d%n", &g_motor_control0.speed_set, &num) == 1) && (rx_command[10 + num] == '\0'))
    {
        if ((g_motor_control0.speed_set > 0) && (g_motor_control0.speed_set <= 4500))
        {
            /* Negative speed for Counter-Clockwise case */
            g_motor_control0.speed_set = -(g_motor_control0.speed_set);

            /* Update motor speed */
            g_motor_sensorless0.p_api->speedSet(&g_motor_sensorless0_ctrl, (float) g_motor_control0.speed_set);

            if (MOTOR_SENSORLESS_CTRL_STOP == g_motor_control0.status_get)
            {
                g_motor_sensorless0.p_api->run(&g_motor_sensorless0_ctrl);
                Log_Info("Start motor: Successfully.\r\n\n");
            }
            else if (MOTOR_SENSORLESS_CTRL_RUN == g_motor_control0.status_get)
            {
                Log_Info("Motor has started, speed is updated.\r\n\n");
            }
            else if (MOTOR_SENSORLESS_CTRL_ERROR == g_motor_control0.status_get)
            {
                Log_Info("Start motor: failed.\r\n\n");

                /* Print error information */
                mtr_error_info_0(g_motor_control0.error_check);
            }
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
}                                      /* End of function command_run_ccw_0() */

/***********************************************************************************************************************
 * Function Name : command_stop_0
 * Description   : Process the received command 'STOP'.
 *                 Stop the motor rotation and set the motor to INACTIVE state.
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void command_stop_0 (void)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Get the motor status */
    g_motor_sensorless0.p_api->statusGet(&g_motor_sensorless0_ctrl, &g_motor_control0.status_get);

    err = g_motor_sensorless0.p_api->stop(&g_motor_sensorless0_ctrl);
    if (FSP_SUCCESS == err)
    {
        Log_Info("Stop motor: Successfully.\r\n\n");
    }
    else
    {
        Log_Info("Stop motor : Failed.\r\n\n");
    }
}                                      /* End of function command_stop_0() */

/***********************************************************************************************************************
 * Function Name : command_reset
 * Description   : Process the received command 'RESET'.
 *                 Reset the motor control.
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void command_reset_0 (void)
{
    fsp_err_t err = FSP_SUCCESS;
    err = g_motor_sensorless0.p_api->stop(&g_motor_sensorless0_ctrl);
    if (FSP_SUCCESS != err)
    {
        Log_Info("Command failed. \r\n\n");

        return;
    }

    err = g_motor_sensorless0.p_api->reset(&g_motor_sensorless0_ctrl);
    if (FSP_SUCCESS != err)
    {
        Log_Info("Command failed. \r\n\n");

        return;
    }

    err = g_motor_sensorless0.p_api->close(&g_motor_sensorless0_ctrl);
    if (FSP_SUCCESS != err)
    {
        Log_Info("Command failed. \r\n\n");

        return;
    }

    /* Initialize the module */
    err = g_motor_sensorless0.p_api->open(&g_motor_sensorless0_ctrl, &g_motor_sensorless0_cfg);

    if (FSP_SUCCESS == err)
    {
        Log_Info("Reset motor : Successfully.\r\n\n");
    }
    else
    {
        Log_Info("Reset motor : Failed.\r\n\n");
    }
}                                      /* End of function command_reset() */

/***********************************************************************************************************************
 * Function Name : command_status_0
 * Description   : Process the received command 'GET STATUS'.
 *                 Get the current status of the motor.
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void command_status_0 (void)
{
    /* Get the motor status */
    g_motor_sensorless0.p_api->statusGet(&g_motor_sensorless0_ctrl, &g_motor_control0.status_get);

    /* Get latest speed */
    g_motor_sensorless0.p_api->speedGet(&g_motor_sensorless0_ctrl, &g_motor_control0.speed_get);

    /* Send info */
    if (MOTOR_SENSORLESS_CTRL_RUN == g_motor_control0.status_get)
    {
        Log_Info("Motor status : Active.\r\n"
                 "Motor measure speed : %d\n"
                 "Motor command speed : %d\n\n",
                 (int16_t) g_motor_control0.speed_get,
                 g_motor_control0.speed_set);
    }
    else if (MOTOR_SENSORLESS_CTRL_STOP == g_motor_control0.status_get)
    {
        Log_Info("Motor status : Inactive.\r\n"
                 "Motor measure speed : %d\n"
                 "Motor command speed : %d\n\n",
                 (int16_t) g_motor_control0.speed_get,
                 g_motor_control0.speed_set);
    }
    else
    {
        /* Print error information */
        mtr_error_info_0(g_motor_control0.error_check);
    }
}                                      /* End of function command_status_0() */

/***********************************************************************************************************************
 * Function Name : mtr_error_info_0
 * Description   : Print motor error information
 * Arguments     : u2_error_info, msg_to_merge, max_length
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_error_info_0 (uint16_t u2_error_info)
{
    switch (u2_error_info)
    {
        case MOTOR_ERROR_OVER_VOLTAGE:
        {
            Log_Info("Motor status : Error.\r\n"
                     "Error: Over Voltage Error.\r\n\n");
            break;
        }

        case MOTOR_ERROR_OVER_SPEED:
        {
            Log_Info("Motor status : Error.\r\n"
                     "Error: Over SPEED Error.\r\n\n");
            break;
        }

        case MOTOR_ERROR_LOW_VOLTAGE:
        {
            Log_Info("Motor status : Error.\r\n"
                     "Error: Low Voltage Error.\r\n\n");

            break;
        }

        case MOTOR_ERROR_OVER_CURRENT_SW:
        {
            Log_Info("Motor status : Error.\r\n"
                     "Error: Over Current Software Error.\r\n\n");
            break;
        }

        case MOTOR_ERROR_OVER_CURRENT_HW:
        {
            Log_Info("Motor status : Error.\r\n"
                     "Error: Over Current Hardware Error.\r\n\n");
            break;
        }

        default:
        {
            Log_Info("Motor status : Error.\r\n"
                     "Error: Unknown Error.\r\n\n");
            break;
        }
    }
}                                      /* End of function mtr_error_info_0() */

/***********************************************************************************************************************
 * Function Name : mtr_callback_sensorless_0
 * Description   : Callback function of Motor Vector Control Hall sensors
 * Arguments     : p_args - Callback argument
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_callback_sensorless_0 (motor_callback_args_t * p_args)
{
    switch (p_args->event)
    {
        case MOTOR_CALLBACK_EVENT_SPEED_FORWARD:
        {
            break;
        }

        case MOTOR_CALLBACK_EVENT_SPEED_BACKWARD:
        {
            break;
        }

        case MOTOR_CALLBACK_EVENT_HW_ENHANCED_FORWARD:
        {
            g_motor_sensorless0.p_api->errorCheck(g_motor_sensorless0.p_ctrl, &g_motor_control0.error_check);
            break;
        }

        case MOTOR_CALLBACK_EVENT_HW_ENHANCED_BACKWARD:
        {
            break;
        }

        default:
        {
            break;
        }
    }
}                                      /* End of function mtr_callback_event_0() */
