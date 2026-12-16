/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

/* Includes ---------------------------------------------------------------- */

#include "main.h"
#include "systick.h"

/* Code -------------------------------------------------------------------- */

/*
 * Инициализация SysTick
 *
 * Параметры: clk_freq_hz - частота тактирования, Гц
 */
void systick_init(uint32_t clk_freq_hz)
{
    systick_config_t systick_config = {
        .clk_freq_hz = clk_freq_hz,
        .clk_src = SYSTICK_CLK_SRC_CPU
    };

    hal_systick_stop_it();

    if (hal_systick_init(&systick_config) != HAL_OK) {
        error();
    }

    hal_systick_start_it();
}
/* ------------------------------------------------------------------------- */
