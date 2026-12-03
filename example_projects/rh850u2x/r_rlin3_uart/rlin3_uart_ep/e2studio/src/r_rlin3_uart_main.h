#ifndef R_RLIN3_UART_MAIN_H_
#define R_RLIN3_UART_MAIN_H_

#include "hal_data.h"
#define TRANSFER_LENGTH    128

/* Destination buffer */
uint8_t g_dest[TRANSFER_LENGTH];

/* Source buffer */
uint8_t g_src[TRANSFER_LENGTH];

/* Buffer for out-of-band data */
uint8_t g_out_of_band_received[TRANSFER_LENGTH];

/* Callback function for UART events */
void r_rlin3_uart_callback(uart_callback_args_t * p_args);

/* Example function for UART operation */
void r_rlin3_uart_basic_example(void);

#endif                                 /* R_RLIN3_UART_MAIN_H_ */
