/*
 * Copyright (c) 2026 NXP Semiconductor
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef __MCUBOOT_LOGGING_H__
#define __MCUBOOT_LOGGING_H__

#include "fsl_debug_console.h"

extern int SerialRecoveryActive;

#ifdef NDEBUG
#undef assert
#define assert(x) ((void)(x))
#endif

#define MCUBOOT_LOG_MODULE_DECLARE(domain)
#define MCUBOOT_LOG_MODULE_REGISTER(domain)

#define LOG_LEVEL_NONE    0 /* logs disabled */
#define LOG_LEVEL_ERR     1
#define LOG_LEVEL_WRN     2
#define LOG_LEVEL_INF     3
#define LOG_LEVEL_DBG     4

#ifndef CONFIG_BOOT_LOG_LEVEL
#define CONFIG_BOOT_LOG_LEVEL LOG_LEVEL_DBG /* Default log level */
#endif

#define MCUBOOT_LOG_COMMON(level, ...)     \
    {                                      \
        if(!SerialRecoveryActive &&        \
           level <= CONFIG_BOOT_LOG_LEVEL) \
        {                                  \
            PRINTF(__VA_ARGS__);           \
            PRINTF("\r\n");                \
        }                                  \
    }

#define MCUBOOT_LOG_ERR(...) MCUBOOT_LOG_COMMON(LOG_LEVEL_ERR, __VA_ARGS__)
#define MCUBOOT_LOG_WRN(...) MCUBOOT_LOG_COMMON(LOG_LEVEL_WRN, __VA_ARGS__)
#define MCUBOOT_LOG_INF(...) MCUBOOT_LOG_COMMON(LOG_LEVEL_INF, __VA_ARGS__)
#define MCUBOOT_LOG_DBG(...) MCUBOOT_LOG_COMMON(LOG_LEVEL_DBG, __VA_ARGS__)

#endif /* __MCUBOOT_LOGGING_H__ */
