/*
 * Copyright (c) 2025 - 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "hal_data.h"

/***********************************************************************************************************************
 *                                                RUN MODE
 **********************************************************************************************************************/
FSP_CPP_HEADER
void R_BSP_WarmStart(bsp_warm_start_event_t event);

FSP_CPP_FOOTER

/*******************************************************************************************************************//**
 * This function is called at various points during the startup process.  This implementation uses the event that is
 * called right before main() to set up the pins.
 *
 * @param[in]  event    Where at in the start up process the code is currently at
 **********************************************************************************************************************/
void R_BSP_WarmStart (bsp_warm_start_event_t event)
{
    uint8_t coreID;
#if (BSP_CFG_SMP_MODE_ENABLED)
    uint8_t primary_core_id;
#endif

    /* Get the current coreID */
    coreID = R_BSP_GetCoreID();

    if (BSP_WARM_START_RESET == event)
    {
        /* Pre clock initialization */
    }

    if (BSP_WARM_START_POST_C == event)
    {
        /* C runtime environment and system clocks are setup. */

        /* This step is performed only on CPU0; other cores should skip it.
         * Note: Guard Protection is configurable only on CPU0
         * due to default access permissions assigned exclusively to CPU0.
         */
        if (!coreID)
        {
            /* Enable Guard write access for all configured modules */
            R_BSP_GuardEnableAccessAll();

            /* Enable clock supply for all configured modules */
            R_BSP_ModuleStandbyEnableAll();
        }

#if (BSP_CFG_SMP_MODE_ENABLED)

        /* Get the primary core on the SMP project */
        primary_core_id = (uint8_t) (SCH1R(BSP_PE_USED) - 1);

        /* The PORT initialization is only on CPU0 or on the primary core in an SMP project */
        if ((BSP_CPU0 == coreID) || (coreID == primary_core_id))
#endif
        {
            /* Configure pins. */
            R_IOPORT_Open(&g_ioport_ctrl, &g_bsp_pin_cfg);
        }
    }
}

/***********************************************************************************************************************
 *                                                RTOS INITIALIZATION (For User configuration)
 **********************************************************************************************************************/
void rtos_user_init(void);

/*******************************************************************************************************************//**
 * This function is called from rtos_main() during RTOS startup,
 * before RTOS task/object initialization and before the scheduler is started.
 *
 * It is provided as a user hook for early RTOS initialization.
 * In particular, this function can be used to initialize FreeRTOS heap_5 by calling vPortDefineHeapRegions();
 * so that the heap is defined before any RTOS object creation that may internally use pvPortMalloc().
 *
 * When using heap_5, the heap region table passed to vPortDefineHeapRegions() must be terminated by { NULL, 0 }
 * and the regions must be ordered from low address to high address.
 *
 * For more details, please refer to FreeRTOS documentation:
 * https://www.freertos.org/Documentation/02-Kernel/02-Kernel-features/09-Memory-management/01-Memory-management
 *
 * Usage example:
 * #include "FreeRTOS.h" //Included to use HeapRegion_t, which is defined in "portable.h".
 *
 * void rtos_user_init (void)
 * {
 *     //Blocks of memory.
 *     static uint8_t Region_A[8 * 1024];
 *     static uint8_t Region_B[5 * 1024];
 *
 *     const HeapRegion_t xHeapRegions[] =
 *     {
 *        //Region_n: Start address of region n; sizeof(Region_n): Size of region n.
 *        { Region_A, sizeof(Region_A) },
 *        { Region_B, sizeof(Region_B) },
 *        { NULL, 0 }                     //Terminates the array.
 *     };
 *
 *     vPortDefineHeapRegions(xHeapRegions);
 * }
 **********************************************************************************************************************/
void rtos_user_init (void)
{
    /* TODO: add your own code here */
}
