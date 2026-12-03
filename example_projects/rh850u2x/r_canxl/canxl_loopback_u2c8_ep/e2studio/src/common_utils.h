/***********************************************************************************************************************
 * File Name    : common_utils.h
 * Description  : Contains macros, data structures and functions used  common to the EP
 ***********************************************************************************************************************/

/***********************************************************************************************************************
 * Copyright (c) 2020 - 2024 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 ***********************************************************************************************************************/

#ifndef COMMON_UTILS_H_
#define COMMON_UTILS_H_

/* generic headers */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "hal_data.h"
#include <stdarg.h>

#define LVL_ERR        (1u)

void custom_printf(const char * format, ...);

#define BIT_SHIFT_8    (8u)
#define SIZE_64        (64u)

#define LVL_ERR        (1u)            /* error conditions   */

#define RESET_VALUE    (0x00)

#define MODULE_NAME    "r_canxl"
#define BANNER_INFO    "\r\n******************************************************************"                                                          \
                       "\r\n*   Renesas FSP Example Project for "MODULE_NAME " Module                 *"                                                 \
                                                                             "\r\n*   Example Project Version %s                                  *"     \
                                                                             "\r\n*   Flex Software Pack Version  %d.%d.%d                            *" \
                                                                             "\r\n******************************************************************"    \
                                                                             "\r\nRefer to readme.txt file for more details on Example Project and"      \
                                                                             "\r\nFSP User's Manual for more information about "MODULE_NAME              \
                                                                             " driver\r\n"

#define APP_PRINT(...)        custom_printf(__VA_ARGS__)

#define APP_ERR_PRINT(...)    do {                                    \
        if (LVL_ERR) {                                                \
            custom_printf("[ERR] In Function: %s(), ", __FUNCTION__); \
            custom_printf(__VA_ARGS__);                               \
        }                                                             \
} while (0)

#define APP_ERR_TRAP(err)     do {                                       \
        if (err) {                                                       \
            custom_printf("\r\nReturned Error Code: 0x%x  \r\n", (err)); \
            __DBCP();                                                    \
        }                                                                \
} while (0)

#endif                                 /* COMMON_UTILS_H_ */
