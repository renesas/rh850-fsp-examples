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
#include "rm_motor_api.h"
#include "uart_app.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/
typedef struct user_motor_resolver_ctrl
{
    uint16_t                g_motor_error_check;  /* Motor errors */
    uint8_t                 g_motor_status_get;   /* Motor status */
    fsp_err_t               g_motor_init_status;  /* Motor initial state */
    fsp_err_t               g_uart_init_status;   /* Uart initial state */
    volatile uint8_t        g_motor_timediv;      /* Motor time division for communicate */
    float                   g_motor_speed_get;    /* Motor measured speed */
    int                     g_motor_speed_set;    /* Motor speed command by user */
    int                     g_motor_pos_set;      /* Motor position command by user */
    float                   g_motor_pos_get;      /* Motor measured position (mechanical absolute) */
    motor_speed_loop_mode_t g_control_mode;       /* Motor control mode */
    volatile uint8_t        g_motor_switch_state; /* Flag for switch state */
} user_motor_resolver_ctrl_t;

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
 * Description   : Initialization for Motor Vector Control Resolver sensors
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
 * Function Name : mtr_callback_resolver
 * Description   : Callback function of Motor Vector Control with Resolver
 * Arguments     : p_args - Callback argument
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_callback_resolver(motor_callback_args_t * p_args);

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
