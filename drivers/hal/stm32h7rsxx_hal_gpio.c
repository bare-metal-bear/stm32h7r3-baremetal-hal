/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

/* Includes ---------------------------------------------------------------- */

#include "stm32h7rsxx_hal_gpio.h"

/* Code -------------------------------------------------------------------- */

/*
 * Инициализация вывода GPIO
 *
 * Параметры:
 *     handle - указатель на структуру обработчика вывода GPIO
 *     config - указатель на конфигурационную структуру вывода GPIO
 *
 * Возвращает: статус выполнения операции
 */
hal_status_t hal_gpio_init(gpio_handle_t * handle, const gpio_config_t * config)
{
    /* Проверка входных параметров */
    assert(handle != NULL);
    if (handle == NULL) {
        return HAL_ERROR;
    }

    assert(handle->instance != NULL);
    if (handle->instance == NULL) {
        return HAL_ERROR;
    }

    assert(handle->pin <= GPIO_PIN_15);
    if (handle->pin > GPIO_PIN_15) {
        return HAL_ERROR;
    }

    assert(config != NULL);
    if (config == NULL) {
        return HAL_ERROR;
    }

    assert(config->af <= 15);
    if (config->af > 15) {
        return HAL_ERROR;
    }

    /* Получение указателя на структуру GPIO */
    gpio_t * const instance = handle->instance;

    /* Получение номера вывода */
    const uint32_t pin = handle->pin;

    /* Настройка режима работы вывода */
    instance->MODER = (instance->MODER & ~(0x3U << (pin * 2U))) | (config->mode << (pin * 2U));

    /* Настройка типа вывода */
    instance->OTYPER = (instance->OTYPER & ~(0x1U << (pin * 1U))) | (config->otype << (pin * 1U));

    /* Настройка скорости переключения вывода */
    instance->OSPEEDR = (instance->OSPEEDR & ~(0x3U << (pin * 2U))) | (config->ospeed << (pin * 2U));

    /* Настройка типа подтяжки вывода */
    instance->PUPDR = (instance->PUPDR & ~(0x3U << (pin * 2U))) | (config->pupd << (pin * 2U));

    /* Настройка номера альтернативной функции вывода */
    if (pin < GPIO_PIN_8) {
        instance->AFR[0] = (instance->AFR[0] & ~(0xFU << (pin * 4U))) | (config->af << (pin * 4U));
    } else {
        instance->AFR[1] = (instance->AFR[1] & ~(0xFU << ((pin - 8U) * 4U))) | (config->af << ((pin - 8U) * 4U));
    }

    return HAL_OK;
}
/* ------------------------------------------------------------------------- */

/*
 * Установка состояния SET вывода GPIO
 *
 * Параметры: handle - указатель на структуру обработчика вывода GPIO
 */
void hal_gpio_set(gpio_handle_t * handle)
{
    /* Проверка входных параметров */
    assert(handle != NULL);
    if (handle == NULL) {
        return;
    }

    assert(handle->instance != NULL);
    if (handle->instance == NULL) {
        return;
    }

    assert(handle->pin <= GPIO_PIN_15);
    if (handle->pin > GPIO_PIN_15) {
        return;
    }

    /* Получение указателя на структуру GPIO */
    gpio_t * const instance = handle->instance;

    /* Получение номера вывода */
    const uint32_t pin = handle->pin;

    /* Установка состояния SET вывода GPIO */
    instance->BSRR = (0x1UL << pin);
}
/* ------------------------------------------------------------------------- */

/*
 * Установка состояния RESET вывода GPIO
 *
 * Параметры: handle - указатель на структуру обработчика вывода GPIO
 */
void hal_gpio_reset(gpio_handle_t * handle)
{
    /* Проверка входных параметров */
    assert(handle != NULL);
    if (handle == NULL) {
        return;
    }

    assert(handle->instance != NULL);
    if (handle->instance == NULL) {
        return;
    }

    assert(handle->pin <= GPIO_PIN_15);
    if (handle->pin > GPIO_PIN_15) {
        return;
    }

    /* Получение указателя на структуру GPIO */
    gpio_t * const instance = handle->instance;

    /* Получение номера вывода */
    const uint32_t pin = handle->pin;

    /* Установка состояния RESET вывода GPIO */
    instance->BSRR = (0x10000UL << pin);
}
/* ------------------------------------------------------------------------- */

/*
 * Установка состояния вывода GPIO
 *
 * Параметры:
 *     handle - указатель на структуру обработчика вывода GPIO
 *     state - состояние вывода GPIO, одно из GPIO_RESET/GPIO_SET
 */
void hal_gpio_write(gpio_handle_t * handle, uint32_t state)
{
    if (state == GPIO_SET) {
        hal_gpio_set(handle);
    } else {
        hal_gpio_reset(handle);
    }
}
/* ------------------------------------------------------------------------- */

/*
 * Чтение состояния вывода GPIO
 *
 * Параметры: handle - указатель на структуру обработчика вывода GPIO
 *
 * Возвращает: состояние вывода GPIO, одно из GPIO_RESET/GPIO_SET
 */
uint32_t hal_gpio_read(gpio_handle_t * handle)
{
    /* Проверка входных параметров */
    assert(handle != NULL);
    if (handle == NULL) {
        return GPIO_RESET;
    }

    assert(handle->instance != NULL);
    if (handle->instance == NULL) {
        return GPIO_RESET;
    }

    assert(handle->pin <= GPIO_PIN_15);
    if (handle->pin > GPIO_PIN_15) {
        return GPIO_RESET;
    }

    /* Получение указателя на структуру GPIO */
    gpio_t * const instance = handle->instance;

    /* Получение номера вывода */
    const uint32_t pin = handle->pin;

    return (instance->IDR & (0x1UL << pin)) ? GPIO_SET : GPIO_RESET;
}
/* ------------------------------------------------------------------------- */

/*
 * Переключение состояния вывода GPIO (инвертирование)
 *
 * Параметры: handle - указатель на структуру обработчика вывода GPIO
 */
void hal_gpio_toggle(gpio_handle_t * handle)
{
    if (hal_gpio_read(handle) == GPIO_RESET) {
        hal_gpio_set(handle);
    } else {
        hal_gpio_reset(handle);
    }
}
/* ------------------------------------------------------------------------- */
