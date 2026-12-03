#ifndef R_RLIN3_LIN_MAIN_H_
#define R_RLIN3_LIN_MAIN_H_

#include "hal_data.h"

/* Example */
void r_rlin3_lin_basic_master_write_slave_read_example(void);
void r_rlin3_lin_basic_master_read_slave_write_example(void);

/* Clear flag irs */
void r_rlin3_clear_flags(void);

/* Callback irs */
void master_lin_callback(lin_callback_args_t * p_args);
void slave_lin_callback(lin_callback_args_t * p_args);

#endif                                 /* R_RLIN3_LIN_MAIN_H_ */
