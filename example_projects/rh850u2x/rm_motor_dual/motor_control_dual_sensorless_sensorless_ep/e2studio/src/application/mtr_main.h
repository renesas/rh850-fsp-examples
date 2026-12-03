/***********************************************************************************************************************
 * File Name   : mtr_main.h
 * Description : Definitions for the application layer
 * Algorithm   : Motor Vector Control with Hall sensors
 * Version     : 1.0.0
 **********************************************************************************************************************/
#ifndef MTR_MAIN_H
#define MTR_MAIN_H

/***********************************************************************************************************************
 * Includes <System Includes> , "Project Includes"
 **********************************************************************************************************************/
#include <stdint.h>
#include "string.h"
#include "hal_data.h"
#include <uart_app.h>
#include "rm_motor_api.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define MTR_SPEED_STOP_THRESHOLD    (20.0F)

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/* Motor control data structure */
typedef struct motor_control_data
{
    uint16_t         error_check;      /* Motor errors */
    uint8_t          status_get;       /* Motor status */
    volatile uint8_t init_status;      /* Motor init state */
    float            speed_get;        /* Motor speed getting */
    int              speed_set;        /* Motor speed setting */
    volatile uint8_t timediv;          /* Motor time division for communicate */
} motor_control_data_t;

/***********************************************************************************************************************
 * Function prototypes
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Global variables
 **********************************************************************************************************************/

/* Motor control data instance */
extern motor_control_data_t g_motor_control0;
extern motor_control_data_t g_motor_control1;

/***********************************************************************************************************************
 * Function
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name : mtr_init_0, mtr_init_1
 * Description   : Initialize the motor control program
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_init_0(void);
void mtr_init_1(void);

/***********************************************************************************************************************
 * Function Name : mtr_main
 * Description   : Main routine for processing the received command to control motor
 * @param[in]    : rx_command       Received command
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_main(char rx_command[]);

/***********************************************************************************************************************
 * Function Name : mtr_callback_event
 * Description   : Callback function of the motor control program
 * Arguments     : p_args - Callback argument
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_callback_sensorless_0(motor_callback_args_t * p_args);
void mtr_callback_sensorless_1(motor_callback_args_t * p_args);

/***********************************************************************************************************************
 * Function Name : command_run_cw
 * Description   : Process the received command 'RUN CW <speed>'
 *                 Run the motor in clockwise direction with specified speed.
 * @param[in]    : rx_command - Received command
 * Return Value  : None
 **********************************************************************************************************************/
void command_run_cw_0(char rx_command[]);
void command_run_cw_1(char rx_command[]);

/***********************************************************************************************************************
 * Function Name : command_run_ccw
 * Description   : Process the received command 'RUN CCW <speed>'
 *                 Run the motor in counterclockwise direction with specified speed.
 * @param[in]    : rx_command - Received command
 * Return Value  : None
 **********************************************************************************************************************/
void command_run_ccw_0(char rx_command[]);
void command_run_ccw_1(char rx_command[]);

/***********************************************************************************************************************
 * Function Name : command_stop_0
 * Description   : Process the received command 'STOP'.
 *                 Stop the motor rotation and set the motor to INACTIVE state.
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void command_stop_0(void);
void command_stop_1(void);

/***********************************************************************************************************************
 * Function Name : command_reset
 * Description   : Process the received command 'RESET'.
 *                 Reset the motor control.
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void command_reset_0(void);
void command_reset_1(void);

/***********************************************************************************************************************
 * Function Name : command_status
 * Description   : Process the received command 'GET STATUS'.
 *                 Get the current status of the motor.
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void command_status_0(void);
void command_status_1(void);

/***********************************************************************************************************************
 * Function Name : command_help
 * Description   : Process the received command 'HELP'
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void command_help(void);

/***********************************************************************************************************************
 * Function Name : mtr_error_info_0
 * Description   : Print motor error information
 * Arguments     : u2_error_info
 * Return Value  : None
 **********************************************************************************************************************/
void mtr_error_info_0(uint16_t u2_error_info);
void mtr_error_info_1(uint16_t u2_error_info);

#endif                                 /* MTR_MAIN_H */
