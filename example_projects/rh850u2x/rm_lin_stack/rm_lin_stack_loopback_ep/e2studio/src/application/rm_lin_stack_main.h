/* ${REA_DISCLAIMER_PLACEHOLDER} */

/* Guard against multiple inclusion */
#ifndef RM_LIN_STACK_MAIN_H_
#define RM_LIN_STACK_MAIN_H_

/***********************************************************************************************************************
 * Includes <System Includes> , "Project Includes"
 **********************************************************************************************************************/
#include <stdint.h>
#include "hal_data.h"
#include "string.h"

#define RM_LIN_STACK_PDU_MAX    (5464U)

typedef enum e_lin_schedule_id
{
    LIN_SCHEDULE_ID_NULL = 0U,
    LIN_SCHEDULE_ID_NORMAL,
    LIN_SCHEDULE_ID_FLEX,
    LIN_SCHEDULE_ID_DIAG,
} lin_schedule_id_t;

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/
void lin_stack_example_open(void);
void lin_stack_example_prepare_schedule(void);
void lin_stack_example_close(void);

#endif                                 /* RM_LIN_STACK_MAIN_H_ */
