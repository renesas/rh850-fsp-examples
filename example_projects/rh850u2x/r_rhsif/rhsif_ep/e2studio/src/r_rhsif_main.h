#ifndef R_RHSIF_MAIN_H_
#define R_RHSIF_MAIN_H_

#include "hal_data.h"

/* Transmit data buffer */
extern uint8_t data_write[2];

/* Receive data buffer */
extern uint8_t data_read[2];

/* Reference buffer used for zero-content verification */
extern uint8_t zeros[2];

/* Status of transfer */
extern volatile uint32_t g_finish_read;
extern volatile uint32_t g_finish_write;

/* Number of bytes transferred per RHSIF transaction */
#define DATA_LENGTH          (2U)

/* Target address used for RHSIF read operation */
#define RX_ADDRESS_TARGET    (0xFFC7C018U)

/* Target address used for RHSIF write operation */
#define TX_ADDRESS_TARGET    (0xFFC7C018U)

/* RHSIF data write structure */
extern rhsif_data_write_t data_write_reg;

/* RHSIF data read structure */
extern rhsif_data_read_t data_read_reg;

/* Callback function for RHSIF events */
void rhsif_callback(rhsif_callback_args_t * p_args);

/* Example function for RHSIF operation */
void r_rhsif_basic_example(void);

#endif                                 /* R_RHSIF_MAIN_H_ */
