#ifndef BMIC_MAIN_H_
#define BMIC_MAIN_H_

#include "hal_data.h"

/*Scan cell voltages */
fsp_err_t bmic_scan_voltage(bmic_ctrl_t * p_ctrl, uint8_t device_id);

/* Read over/under voltage faults */
fsp_err_t bmic_read_voltage_fault(bmic_ctrl_t * p_ctrl, uint8_t device_id, bmic_fault_t * p_status);

/* Read voltage values */
fsp_err_t bmic_read_voltage(bmic_ctrl_t * p_ctrl, uint8_t device_id, bmic_voltages_data_t * p_data);
fsp_err_t bmic_read_wire(bmic_ctrl_t * p_ctrl, uint8_t device_id, bmic_voltages_data_t * p_data);
fsp_err_t bmic_read_wire_fault(bmic_ctrl_t * p_ctrl, uint8_t device_id, bmic_fault_t * p_status);

/* Store voltage data into buffer */
void bmic_store_voltage_to_buffer(bmic_voltages_data_t * p_data);

/* Send voltage and fault data via J-Link (simulated by printf)*/
void      bmic_send_to_uart(const bmic_voltages_data_t * p_data, const bmic_fault_t * p_status);
fsp_err_t bmic_scan_wire(bmic_ctrl_t * p_ctrl, uint8_t device_id);

/* Example: scan, read, store, and send voltage/fault data */
void bmic_example_scan_and_report();
void bmic_open(void);
void bmic_close(void);

#endif                                 /* BMIC_MAIN_H_ */
