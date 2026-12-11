/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

/* Includes ---------------------------------------------------------------- */

#include "stm32h7rsxx_hal_flash.h"
#include "stm32h7rsxx_hal_systick.h"

/* Constants --------------------------------------------------------------- */

/* Таймаут ожидания готовности, мс */
#define FLASH_TIMEOUT_MS    (10U)

/* Значения OPTKEYR разблокировки OPTCR */
#define FLASH_OPTKEYR1      (0x08192A3BUL)
#define FLASH_OPTKEYR2      (0x4C5D6E7FUL)

/* Code -------------------------------------------------------------------- */

/*
 * Инициализация FLASH
 *
 * Параметры: config - указатель на конфигурационную структуру FLASH
 *
 * Возвращает: статус выполнения операции
 */
hal_status_t hal_flash_init(const flash_config_t * config)
{
    uint32_t tick_start;
    uint32_t tick_current;

    /* Проверка входных параметров */
    assert(config != NULL);
    if (config == NULL) {
        return HAL_ERROR;
    }

    /* Ожидание готовности */
    tick_start = hal_systick_get_ticks();
    while ((FLASH->SR & FLASH_SR_BUSY_Msk) != 0U) {
        tick_current = hal_systick_get_ticks();
        if ((tick_current - tick_start) >= FLASH_TIMEOUT_MS) {
            return HAL_TIMEOUT;
        }
    }

    /* Настройка параметров доступа */
    FLASH->ACR = config->latency;

    return HAL_OK;
}
/* ------------------------------------------------------------------------- */

/*
 * Инициализация опций FLASH
 *
 * Параметры: config - указатель на конфигурационную структуру опций FLASH
 *
 * Возвращает: статус выполнения операции
 */
hal_status_t hal_flash_opt_init(const flash_opt_config_t * config)
{
    uint32_t tick_start;
    uint32_t tick_current;
    bool is_reset = false;

    /* Проверка входных параметров */
    assert(config != NULL);
    if (config == NULL) {
        return HAL_ERROR;
    }

    /* OBW2 ---------------------------------------------------------------- */

    uint32_t FLASH_OBW2SR_Msk = FLASH_OBW2SR_ITCM_AXI_SHARE_Msk |
                                FLASH_OBW2SR_DTCM_AXI_SHARE_Msk |
                                FLASH_OBW2SR_ECC_ON_SRAM_Msk;

    uint32_t FLASH_OBW2 = config->itcm_axi_share |
                          config->dtcm_axi_share |
                          config->ecc_on_sram;

    if ((FLASH->OBW2SR & FLASH_OBW2SR_Msk) != FLASH_OBW2) {
        /* Ожидание готовности */
        tick_start = hal_systick_get_ticks();
        while ((FLASH->SR & FLASH_SR_BUSY_Msk) != 0U) {
            tick_current = hal_systick_get_ticks();
            if ((tick_current - tick_start) >= FLASH_TIMEOUT_MS) {
                return HAL_TIMEOUT;
            }
        }

        /* Снятие блокировки OPTCR */
        FLASH->OPTKEYR = FLASH_OPTKEYR1;
        FLASH->OPTKEYR = FLASH_OPTKEYR2;

        /* Ожидание снятия блокировки OPTCR */
        tick_start = hal_systick_get_ticks();
        while ((FLASH->OPTCR & FLASH_OPTCR_OPTLOCK_Msk) != 0U) {
            tick_current = hal_systick_get_ticks();
            if ((tick_current - tick_start) >= FLASH_TIMEOUT_MS) {
                return HAL_TIMEOUT;
            }
        }

        /* Включение записи опций */
        FLASH->OPTCR |= FLASH_OPTCR_PG_OPT_Msk;

        /* Изменение параметров OBW2 */
        FLASH->OBW2SRP = (FLASH->OBW2SRP & ~FLASH_OBW2SR_Msk) | FLASH_OBW2;

        /* Ожидание завершения записи */
        tick_start = hal_systick_get_ticks();
        while ((FLASH->SR & FLASH_SR_QW_Msk) != 0U) {
            tick_current = hal_systick_get_ticks();
            if ((tick_current - tick_start) >= FLASH_TIMEOUT_MS) {
                return HAL_TIMEOUT;
            }
        }

        /* Выключение записи опций */
        FLASH->OPTCR &= ~FLASH_OPTCR_PG_OPT_Msk;

        /* Блокировка OPTCR */
        FLASH->OPTCR |= FLASH_OPTCR_OPTLOCK_Msk;

        is_reset = true;
    }

    /* --------------------------------------------------------------------- */

    /* Сброс, после перезаписи параметров */
    if (is_reset) {
        NVIC_SystemReset();
    }

    return HAL_OK;
}
/* ------------------------------------------------------------------------- */
