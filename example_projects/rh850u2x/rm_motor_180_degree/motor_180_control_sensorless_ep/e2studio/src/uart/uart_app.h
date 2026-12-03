#ifndef UART_APP_H
#define UART_APP_H

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "hal_data.h"
#include "uart_config_app.h"
#include <stdarg.h>
#include <stdio.h>

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

#define LOG_LEVEL_INFO                (1)
#define LOG_LEVEL_WARNING             (2)
#define LOG_LEVEL_ERROR               (3)
#define LOG_LEVEL_NONE                (4)
#define LOG_TRANSACTION_BUSY_DELAY    (1000U) /* 1000 ms */

#define MAX_BUFFER_SIZE               (256)   /* Buffer size */

/***********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/
void uart_init();
void Log_Info(const char *, ...);
bool data_receive(char rx_buffer[], uint32_t buffer_size);

/***********************************************************************************************************************
 * Function Name : uart_command_handle
 * Description   : Main routine for motor operation via UART module.
 * Arguments     : None
 * Return Value  : None
 **********************************************************************************************************************/
void uart_command_handle(void);

#endif                                 /* UART_APP_H */
