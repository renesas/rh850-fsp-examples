/* ${REA_DISCLAIMER_PLACEHOLDER} */

/* Guard against multiple inclusion */
#ifndef CANTP_MAIN_H
#define CANTP_MAIN_H

/***********************************************************************************************************************
 * Includes <System Includes> , "Project Includes"
 **********************************************************************************************************************/
#include <stdint.h>
#include "hal_data.h"
#include "string.h"

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/
void can_transport_example_open(void);
void can_transport_example_write(void);
void can_transport_example_read(void);
void can_transport_example_close(void);

#endif                                 /* CANTP_MAIN_H */
