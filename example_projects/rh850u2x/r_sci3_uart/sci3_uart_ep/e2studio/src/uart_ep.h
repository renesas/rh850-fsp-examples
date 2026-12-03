#ifndef UART_EP_H_
#define UART_EP_H_

#include "hal_data.h"

fsp_err_t uart_ep_init(void);
void      uart_ep_process(void);
void      user_uart_callback(uart_callback_args_t * p_args);

#endif                                 /* UART_EP_H_ */
