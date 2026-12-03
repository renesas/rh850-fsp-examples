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
#include "string.h"
#include "hal_data.h"
#include "rm_stepper_motor_open_loop_api.h"
#include "uart/uart_app.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/
typedef struct user_stepper_motor_open_loop_ctrl
{
    uint16_t         g_stepper_motor_error_check;                     /* Motor errors */
    uint8_t          g_stepper_motor_status_get;                      /* Motor status */
    volatile uint8_t g_stepper_motor_timediv;                         /* Motor time division for communicate */
    float            g_stepper_motor_speed_get;                       /* Motor measured speed */
    int              g_stepper_motor_speed_set;                       /* Motor speed command by user */
    uint32_t         g_stepper_motor_step_set;                        /* Motor step command by user */
    float            g_stepper_motor_phase_a_voltage_set;             /* Motor speed step by user */
    float            g_stepper_motor_phase_b_voltage_set;             /* Motor position command by user */
    stepper_motor_driver_control_mode_t g_stepper_motor_control_mode; /* Motor control mode set by user */
    uint8_t g_motor_status_flag;                                      /* Status flag */
} user_stepper_motor_open_loop_ctrl_t;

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
 * Function Name : mtr_init
 * Description   : Initialization for Motor Vector Control Encoder sensors
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_init(void);

/***********************************************************************************************************************
 * Function Name : mtr_main
 * Description   : Initialization and main routine
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_main(char rx_command[]);

/***********************************************************************************************************************
 * Function Name : mtr_sw_init
 * Description   : Initialization for SW structure
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_sw_init(void);

/***********************************************************************************************************************
 * Function Name : mtr_callback_open_loop
 * Description   : Callback function of Motor Vector Control with open_loop
 * Arguments     : p_args - Callback argument
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_callback_open_loop(stepper_motor_open_loop_callback_args_t * p_args);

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
 * Function Name : command_set_voltage
 * Description   : Process the received command 'SET VOL <voltage_phase_a> <voltage_phase_b>'.
 *                 Set voltage output.
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void command_set_voltage(char rx_command[]);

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

#endif                                 /* MTR_MAIN_H */
