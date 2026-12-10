/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

/* Includes ---------------------------------------------------------------- */

#include "main.h"
#include "systick.h"
#include "FreeRTOS.h"
#include "task.h"

/* Constants --------------------------------------------------------------- */

#define SYSTICK_IRQ_PRIORITY    (15U)

/* Code -------------------------------------------------------------------- */

/*
 * Инициализация SysTick
 *
 * Параметры: clk_freq - частота тактирования, Гц
 */
void systick_init(uint32_t clk_freq)
{
    systick_config_t systick_config = {
        .clk_freq = clk_freq,
        .clk_src = SYSTICK_CLK_SRC_CPU,
    };

    hal_systick_stop_it();

    if (hal_systick_init(&systick_config) != HAL_OK) {
        error();
    }

    hal_systick_start_it();
}
/* ------------------------------------------------------------------------- */

void hal_systick_period_elapsed_callback(void)
{
    if (xTaskGetSchedulerState() != taskSCHEDULER_NOT_STARTED) {
        xPortSysTickHandler();
    }
}
/* ------------------------------------------------------------------------- */
