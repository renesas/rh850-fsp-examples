#ifndef POSITION_SENSOR_MAIN_H_
#define POSITION_SENSOR_MAIN_H_

#include "hal_data.h"

/* Set NVM Configuration */
fsp_err_t position_sensor_setNVMcfg(position_sensor_ctrl_t * p_ctrl);

/* Read the current position angle and angle gain from the position sensor. */
fsp_err_t position_sensor_readposition(position_sensor_ctrl_t * p_ctrl, uint16_t * angle, uint16_t * angle_gain);

/* Set sensor position to zero */
fsp_err_t position_sensor_setzeroposition(position_sensor_ctrl_t * p_ctrl);

/* Function to read over/under voltage faults */
fsp_err_t position_sensor_setlinearization(position_sensor_ctrl_t * p_ctrl, uint16_t * p_value_x, uint16_t * p_value_y);

/* Send and fault data via J-Link (simulated by printf)*/
void position_sensor_send_to_uart(uint16_t * angle, uint16_t * angle_gain);

/* Example: scan, read, store, and send voltage/fault data */
void position_sensor_example_scan_and_report(void);
void position_sensor_open(void);
void position_sensor_close(void);

#endif                                 /* POSITION_SENSOR_H_ */
