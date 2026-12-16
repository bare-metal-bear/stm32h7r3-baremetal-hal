/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

/* Includes ---------------------------------------------------------------- */

#include "stm32h7rsxx_hal_pwr.h"
#include "stm32h7rsxx_hal_systick.h"

/* Constants --------------------------------------------------------------- */

/* Таймаут ожидания готовности, мс */
#define PWR_TIMEOUT_MS  (10U)

/* Code -------------------------------------------------------------------- */

/*
 * Инициализация PWR
 *
 * Параметры: config - указатель на конфигурационную структуру PWR
 *
 * Возвращает: статус выполнения операции
 */
hal_status_t hal_pwr_init(const pwr_config_t * config)
{
    uint32_t tick_start;
    uint32_t tick_current;

    /* Проверка входных параметров */
    assert(config != NULL);
    if (config == NULL) {
        return HAL_ERROR;
    }

    /* Отключение защиты записи резервного домена */
    PWR->CR1 |= PWR_CR1_DBP_Msk;

    /* Настройка источника питания */
    PWR->CSR2 = config->supply;

    /* Ожидание готовности источника питания */
    tick_start = hal_systick_get_ticks();
    while ((PWR->SR1 & PWR_SR1_ACTVOSRDY_Msk) == 0U) {
        tick_current = hal_systick_get_ticks();
        if ((tick_current - tick_start) >= PWR_TIMEOUT_MS) {
            return HAL_TIMEOUT;
        }
    }

    /* Настройка VOS */
    PWR->CSR4 = config->vos;

    /* Ожидание готовности VOS */
    tick_start = hal_systick_get_ticks();
    while ((PWR->CSR4 & PWR_CSR4_VOSRDY_Msk) == 0U) {
        tick_current = hal_systick_get_ticks();
        if ((tick_current - tick_start) >= PWR_TIMEOUT_MS) {
            return HAL_TIMEOUT;
        }
    }

    /* Настройка состояния XSPIM1 */
    PWR->CSR2 = config->xspim1_state;

    return HAL_OK;
}
/* ------------------------------------------------------------------------- */
