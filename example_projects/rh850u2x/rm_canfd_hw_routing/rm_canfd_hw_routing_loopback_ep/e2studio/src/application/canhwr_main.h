/* ${REA_DISCLAIMER_PLACEHOLDER} */

/* Guard against multiple inclusion */
#ifndef CHW_MAIN_H
#define CHW_MAIN_H

/***********************************************************************************************************************
 * Includes <System Includes> , "Project Includes"
 **********************************************************************************************************************/
#include <stdint.h>
#include "hal_data.h"
#include "string.h"

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/
void canfd_hw_routing_example_open(void);
void canfd_hw_routing_example_write(void);
void canfd_hw_routing_example_read(void);
void canfd_hw_routing_example_getinfo(void);
void canfd_hw_routing_example_close(void);
void handle_error(fsp_err_t err);

#endif                                 /* CHW_MAIN_H */
