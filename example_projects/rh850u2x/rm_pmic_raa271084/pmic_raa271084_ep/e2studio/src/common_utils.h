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

#define APP_PRINT(...)        custom_printf(__VA_ARGS__)

#define APP_ERR_PRINT(...)    do {                                \
        if (LVL_ERR) {                                            \
            custom_printf("[ERR] In Function: %s(), ", __func__); \
            custom_printf(__VA_ARGS__);                           \
        }                                                         \
} while (0)

#define APP_ERR_TRAP(err)     do {                                     \
        if ((err) != FSP_SUCCESS) {                                    \
            custom_printf("\r\nReturned Error Code: 0x%x\r\n", (err)); \
            for ( ; ; ) {}                                             \
        }                                                              \
} while (0)

#endif                                 /* COMMON_UTILS_H_ */
