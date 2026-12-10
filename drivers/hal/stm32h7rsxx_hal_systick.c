/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

/* Includes ---------------------------------------------------------------- */

#include "stm32h7rsxx_hal_systick.h"

/* Constants --------------------------------------------------------------- */

/* Частота прерываний SysTick */
#define SYSTICK_TICK_FREQUENCY_HZ   (1000U)

/* Максимальное значение перезагрузки счетчика SysTick */
#define SYSTICK_MAX_LOAD_VALUE      (0xFFFFFFUL)

/* Variables --------------------------------------------------------------- */

/* Системный счетчик, мс */
__attribute__((section(".dtcm_data")))
static volatile uint32_t ticks = 0U;

/* Code -------------------------------------------------------------------- */

/*
 * Инициализация SysTick
 *
 * Параметры: config - указатель на конфигурационную структуру SysTick
 *
 * Возвращает: статус выполнения операции
 */
hal_status_t hal_systick_init(const systick_config_t * config)
{
    /* Проверка входных параметров */
    assert(config != NULL);
    if (config == NULL) {
        return HAL_ERROR;
    }

    assert(config->clk_freq >= SYSTICK_TICK_FREQUENCY_HZ);
    if (config->clk_freq < SYSTICK_TICK_FREQUENCY_HZ) {
        return HAL_ERROR;
    }

    /* Вычисление и проверка значения перезагрузки счетчика SysTick */
    uint32_t load_value = (config->clk_freq / SYSTICK_TICK_FREQUENCY_HZ) - 1U;
    assert(load_value <= SYSTICK_MAX_LOAD_VALUE);
    if (load_value > SYSTICK_MAX_LOAD_VALUE) {
        return HAL_ERROR;
    }

    /* Сброс регистра управления SysTick */
    SysTick->CTRL = 0U;

    /* Сброс счетчика SysTick */
    SysTick->VAL = 0U;

    /* Установка значения перезагрузки счетчика SysTick */
    SysTick->LOAD = load_value;

    /* Настройка параметров SysTick */
    SysTick->CTRL = config->clk_src;

    return HAL_OK;
}
/* ------------------------------------------------------------------------- */

/* Обработка прерываний SysTick */
void hal_systick_it_handler(void)
{
    /* Увеличение значения системного счетчика */
    ticks++;

    /* Вызов пользовательского callback */
    hal_systick_period_elapsed_callback();
}
/* ------------------------------------------------------------------------- */

/* Запуск SysTick */
void hal_systick_start_it(void)
{
    /* Сброс счетчика SysTick */
    SysTick->VAL = 0U;

    /* Включение прерываний и запуск SysTick */
    SysTick->CTRL |= SysTick_CTRL_TICKINT_Msk | SysTick_CTRL_ENABLE_Msk;
}
/* ------------------------------------------------------------------------- */

/* Останов SysTick */
void hal_systick_stop_it(void)
{
    /* Выключение прерываний и останов SysTick */
    SysTick->CTRL &= ~(SysTick_CTRL_TICKINT_Msk | SysTick_CTRL_ENABLE_Msk);
}
/* ------------------------------------------------------------------------- */

/*
 * Текущее значение системного счетчика
 *
 * Возвращает: количество тиков с момента запуска системы (32-битное значение)
 */
uint32_t hal_systick_get_ticks(void)
{
    /* Переменная резмещена в DTCM, что гарантирует атомарность 32-бит */
    return ticks;
}
/* ------------------------------------------------------------------------- */

/*
 * Задержка выполнения программы (блокирующая задержка)
 *
 * Параметры: delay_ms - значение задержки, мс
 *
 * Возвращает: статус выполнения операции
 */
hal_status_t hal_systick_delay(uint32_t delay_ms)
{
    uint32_t tick_start;
    uint32_t tick_current;

    /* Проверка входного параметра */
    if (delay_ms == 0U) {
        return HAL_OK;
    }

    /* Проверка состояния таймера */
    if ((SysTick->CTRL & SysTick_CTRL_ENABLE_Msk) == 0U) {
        return HAL_ERROR;
    }

    /* Проверка состояния глобальных прерываний */
    if (__get_PRIMASK() != 0U) {
        return HAL_ERROR;
    }

    /* Задержка выполнения программы */
    tick_start = hal_systick_get_ticks();
    do {
        tick_current = hal_systick_get_ticks();
    } while ((tick_current - tick_start) < delay_ms);

    return HAL_OK;
}
/* ------------------------------------------------------------------------- */

__attribute__((weak))
void hal_systick_period_elapsed_callback(void) { }
/* ------------------------------------------------------------------------- */
