/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

/* Includes ---------------------------------------------------------------- */

#include "stm32h7rsxx_hal_mpu.h"

/* Code -------------------------------------------------------------------- */

/*
 * Инициализация области MPU
 *
 * Параметры: config - указатель на конфигурационную структуру области MPU
 *
 * Возвращает: статус выполнения операции
 */
hal_status_t hal_mpu_region_init(const mpu_region_config_t * config)
{
    /* Проверка входных параметров */
    assert(config != NULL);
    if (config == NULL) {
        return HAL_ERROR;
    }

    /* Установка номера области */
    MPU->RNR = config->number;

    /* Выключение области перед настройкой */
    MPU->RASR &= ~MPU_RASR_ENABLE_Msk;

    /* Установка адреса области */
    MPU->RBAR = config->base_address;

    /* Настройка параметров области */
    MPU->RASR = config->execute_enable       |
                config->access_permission    |
                config->type_extension_level |
                config->is_shareable         |
                config->is_cacheable         |
                config->is_bufferable        |
                config->subregion_disable    |
                config->size                 |
                config->enable;

    return HAL_OK;
}
/* ------------------------------------------------------------------------- */

/*
 * Включение MPU
 *
 * Параметры: mpu_control - управление режимом HFNMI и доступом привилегированного режима
 */
void hal_mpu_enable(uint32_t mpu_control)
{
    /* Настройка и включение MPU */
    MPU->CTRL = mpu_control | MPU_CTRL_ENABLE_Msk;

    /* Включение обработчиков ошибок */
    SCB->SHCSR |= SCB_SHCSR_MEMFAULTENA_Msk;

    /* Синхронизация */
    __DSB();
    __ISB();
}
/* ------------------------------------------------------------------------- */

/* Выключение MPU */
void hal_mpu_disable(void)
{
    /* Сброс конвейера данных */
    __DMB();

    /* Отключение обработчиков ошибок */
    SCB->SHCSR &= ~SCB_SHCSR_MEMFAULTENA_Msk;

    /* Выключение MPU и сброс регистра управления */
    MPU->CTRL = 0U;
}
/* ------------------------------------------------------------------------- */
