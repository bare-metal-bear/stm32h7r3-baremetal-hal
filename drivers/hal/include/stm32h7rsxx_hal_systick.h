/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

#ifndef STM32H7RSXX_HAL_SYSTICK_H
#define STM32H7RSXX_HAL_SYSTICK_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Includes ---------------------------------------------------------------- */

#include "stm32h7rsxx_hal_def.h"

/* Constants --------------------------------------------------------------- */

/* Источник тактирования SysTick */
#define SYSTICK_CLK_SRC_CPU_DIV8    (0x00000000UL)
#define SYSTICK_CLK_SRC_CPU         (0x00000004UL)

/* Types ------------------------------------------------------------------- */

/* Структура регистров SysTick */
typedef SysTick_Type systick_t;


/* Конфигурационная структура SysTick */
typedef struct {
    uint32_t clk_freq;      /* Частота тактирования, Гц */

    uint32_t clk_src;       /* Источник тактирования, одно из SYSTICK_CLK_SRC* */
} systick_config_t;

/* Function prototypes ----------------------------------------------------- */

hal_status_t hal_systick_init(const systick_config_t * config);

void hal_systick_it_handler(void);

void hal_systick_start_it(void);

void hal_systick_stop_it(void);

uint32_t hal_systick_get_ticks(void);

hal_status_t hal_systick_delay(uint32_t delay_ms);

/* Callback function prototypes -------------------------------------------- */

void hal_systick_period_elapsed_callback(void);

/* ------------------------------------------------------------------------- */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* STM32H7RSXX_HAL_SYSTICK_H */
