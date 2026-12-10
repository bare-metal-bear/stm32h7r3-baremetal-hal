/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

#ifndef STM32H7RSXX_HAL_DEF_H
#define STM32H7RSXX_HAL_DEF_H

#ifdef __cplusplus
extern "C" {
#endif  /* __cplusplus */

/* Includes ---------------------------------------------------------------- */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include <assert.h>
#include "stm32h7r3xx.h"

/* Macros ------------------------------------------------------------------ */

/* Атомарное чтение/запись переменной */
#define HAL_ATOMIC_READ(var, ret) \
    do {  \
        uint32_t primask = __get_PRIMASK(); \
        __disable_irq(); \
        (ret) = (var); \
        __set_PRIMASK(primask); \
    } while (0)

#define HAL_ATOMIC_WRITE(var, value) \
    do { \
        uint32_t primask = __get_PRIMASK(); \
        __disable_irq(); \
        (var) = (value); \
        __set_PRIMASK(primask); \
    } while (0)

/* Types ------------------------------------------------------------------- */

/* Код возврата */
typedef enum {
    HAL_OK      = 0U,
    HAL_ERROR   = 1U,
    HAL_BUSY    = 2U,
    HAL_TIMEOUT = 3U
} hal_status_t;

/* ------------------------------------------------------------------------- */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* STM32H7RSXX_HAL_DEF_H */
