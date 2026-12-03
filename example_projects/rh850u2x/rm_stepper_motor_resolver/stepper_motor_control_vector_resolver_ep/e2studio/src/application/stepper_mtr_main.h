/***********************************************************************************************************************
 * File Name   : stepper_mtr_main.h
 * Description : Definitions for the application layer
 **********************************************************************************************************************/

#ifndef STEPPER_MTR_MAIN_H
#define STEPPER_MTR_MAIN_H

/***********************************************************************************************************************
 * Includes <System Includes> , "Project Includes"
 **********************************************************************************************************************/
#include <stdint.h>
#include "string.h"
#include "hal_data.h"
#include "rm_stepper_motor_api.h"
#include "uart/uart_app.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/
typedef struct user_stepper_motor_resolver_ctrl
{
    uint16_t                        g_stepper_motor_error_check;  /* Stepper Motor errors */
    uint8_t                         g_stepper_motor_status_get;   /* Stepper Motor status */
    volatile uint8_t                g_init_status;                /* Stepper Motor initial state */
    volatile uint8_t                g_stepper_motor_timediv;      /* Stepper Motor time division for communicate */
    float                           g_stepper_motor_speed_get;    /* Stepper Motor measured speed */
    int                             g_stepper_motor_speed_set;    /* Stepper Motor speed command by user */
    int                             g_stepper_motor_pos_set;      /* Stepper Motor position command by user */
    float                           g_stepper_motor_pos_get;      /* Stepper Motor measured position (mechanical absolute) */
    stepper_motor_speed_loop_mode_t g_control_mode;               /* Stepper Motor control mode */
    volatile uint8_t                g_stepper_motor_switch_state; /* Flag for switch state */
} user_stepper_motor_resolver_ctrl_t;

/***********************************************************************************************************************
 * Function prototypes
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Global variables
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Function Name : stepper_mtr_init
 * Description   : Initialization for Motor Vector Control Encoder sensors
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void stepper_mtr_init(void);

/***********************************************************************************************************************
 * Function Name : stepper_mtr_main
 * Description   : Initialization and main routine
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void stepper_mtr_main(char rx_command[]);

/***********************************************************************************************************************
 * Function Name : stepper_mtr_sw_init
 * Description   : Initialization for SW structure
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void stepper_mtr_sw_init(void);

/***********************************************************************************************************************
 * Function Name : stepper_mtr_callback_resolver
 * Description   : Callback function of Motor Vector Control with Resolver
 * Arguments     : p_args - Callback argument
 * Return Value  : None
 **********************************************************************************************************************/
void stepper_mtr_callback_resolver(stepper_motor_callback_args_t * p_args);

/***********************************************************************************************************************
 * Function Name : command_run_positive_pos
 * Description   : Process the received command 'RUN P POS <position>'
 *                 Run the motor in positive direction with specified position.
 * @param[in]    : rx_command - Received command
 * Return Value  : None
 **********************************************************************************************************************/
void command_run_positive_pos(char rx_command[]);

/***********************************************************************************************************************
 * Function Name : command_run_negative_pos
 * Description   : Process the received command 'RUN N POS <position>'
 *                 Run the motor in negative direction with specified position.
 * @param[in]    : rx_command - Received command
 * Return Value  : None
 **********************************************************************************************************************/
void command_run_negative_pos(char rx_command[]);

/***********************************************************************************************************************
 * Function Name : command_run_cw
 * Description   : Process the received command 'RUN CW <speed>'
 *                 Run the motor in clockwise direction with specified speed.
 * @param[in]    : rx_command - Received command
 * Return Value  : None
 **********************************************************************************************************************/
void command_run_cw(char rx_command[]);

/***********************************************************************************************************************
 * Function Name : command_run_ccw
 * Description   : Process the received command 'RUN CCW <speed>'
 *                 Run the motor in counterclockwise direction with specified speed.
 * @param[in]    : rx_command - Received command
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
 * Function Name : command_get_speed
 * Description   : Process the received command 'GET SPEED'.
 *                 Get speed of the motor.
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void command_get_speed(void);

/***********************************************************************************************************************
 * Function Name : command_get_pos
 * Description   : Process the received command 'GET POS'.
 *                 Get position of the motor.
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void command_get_pos(void);

/***********************************************************************************************************************
 * Function Name : command_help
 * Description   : Process the received command 'HELP'
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void command_help(void);

/***********************************************************************************************************************
 * Function Name : stepper_mtr_error_info
 * Description   : Print motor error information
 * Arguments     : u2_error_info
 * Return Value  : None
 **********************************************************************************************************************/
void stepper_mtr_error_info(uint16_t u2_error_info);

/*******************************************************************************************************************//**
 * Function Name : uart_command_handle
 * Description  Main routine for motor operation via UART module.
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void uart_command_handle(void);

/***********************************************************************************************************************
 * Function Name : tapa_hi_z_overcurrent
 * Description   : TAPA HI-Z Interrupt callback function
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void tapa_hi_z_overcurrent(void);

#endif                                 /* STEPPER_MTR_MAIN_H */
