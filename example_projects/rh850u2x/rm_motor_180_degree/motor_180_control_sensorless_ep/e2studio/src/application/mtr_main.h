/***********************************************************************************************************************
 * File Name   : mtr_main.h
 * Description : Definitions for the application layer
 **********************************************************************************************************************/

#ifndef MTR_MAIN_H
#define MTR_MAIN_H

/***********************************************************************************************************************
 * Includes <System Includes> , "Project Includes"
 **********************************************************************************************************************/
#include <stdint.h>
#include <string.h>

#include "hal_data.h"
#include "uart_app.h"
#include "rm_motor_api.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define MTR_TAPA_IRQ_PRIORITY    (2U)  /* Interrupt priority level for TAPA overcurrent */

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/
typedef enum e_motor_state
{
    MOTOR_STATE_STOP  = 0U,
    MOTOR_STATE_RUN   = 1U,
    MOTOR_STATE_RESET = 2U,
} motor_state_t;

typedef struct user_motor_sensorless_ctrl
{
    volatile uint8_t g_motor_timediv;     /* Motor time division for communicate */
    float            g_motor_speed_get;   /* Motor measured speed */
    int              g_motor_speed_set;   /* Motor speed command by user */
    uint8_t          g_motor_status;      /* Motor status */
    uint16_t         g_motor_error_check; /* Motor errors */
    motor_state_t    g_motor_state;       /* Flag for motor state */
} user_motor_sensorless_ctrl_t;

/***********************************************************************************************************************
 * Function prototypes
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Global variables
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name : mtr_init
 * Description   : Initialization for Motor 180 Control Sensorless
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_init(void);

/***********************************************************************************************************************
 * Function Name : mtr_main
 * Description   : Main command dispatcher for motor control
 * Arguments     : rx_command - Received command
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_main(char rx_command[]);

/***********************************************************************************************************************
 * Function Name : mtr_callback_event
 * Description   : Callback function of Motor 180 Control Sensorless
 * Arguments     : p_args - Callback argument
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_callback_event(motor_callback_args_t * p_args);

/***********************************************************************************************************************
 * Function Name : command_run_cw
 * Description   : Process the received command 'RUN CW <speed>'
 *                 Run the motor in clockwise direction with specified speed.
 * Arguments     : rx_command - Received command
 * Return Value  : None
 **********************************************************************************************************************/
void command_run_cw(char rx_command[]);

/***********************************************************************************************************************
 * Function Name : command_run_ccw
 * Description   : Process the received command 'RUN CCW <speed>'
 *                 Run the motor in counterclockwise direction with specified speed.
 * Arguments     : rx_command - Received command
 * Return Value  : None
 **********************************************************************************************************************/
void command_run_ccw(char rx_command[]);

/***********************************************************************************************************************
 * Function Name : command_stop
 * Description   : Process the received command 'STOP'.
 *                 Stop the motor rotation and set the motor to INACTIVE state.
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void command_stop(void);

/***********************************************************************************************************************
 * Function Name : command_reset
 * Description   : Process the received command 'RESET'.
 *                 Reset the motor control.
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void command_reset(void);

/***********************************************************************************************************************
 * Function Name : command_status
 * Description   : Process the received command 'GET STATUS'.
 *                 Get the current status of the motor.
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void command_status(void);

/***********************************************************************************************************************
 * Function Name : command_help
 * Description   : Process the received command 'HELP'
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void command_help(void);

/***********************************************************************************************************************
 * Function Name : mtr_error_info
 * Description   : Print motor error information
 * Arguments     : u2_error_info
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_error_info(uint16_t u2_error_info);

/***********************************************************************************************************************
 * Function Name : tapa_hi_z_overcurrent
 * Description   : TAPA HI-Z Interrupt callback function
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void tapa_hi_z_overcurrent(void);

#endif                                 /* MTR_MAIN_H */
