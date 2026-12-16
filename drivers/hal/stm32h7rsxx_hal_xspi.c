/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

/* Includes ---------------------------------------------------------------- */

#include "stm32h7rsxx_hal_xspi.h"
#include "stm32h7rsxx_hal_systick.h"

/* Macros ------------------------------------------------------------------ */

/* Проверка диапазона */
#define HAL_XSPI_IS_IN_RANGE(value, min, max) \
    (((value) >= (min)) && ((value) <= (max)))

/* Значение CSHT регистра DCR1 (с проверкой диапазона) */
#define HAL_XSPI_DCR1_CSHT(value) \
    ((HAL_XSPI_IS_IN_RANGE(value, 1U, 64U)) ? \
     ((value - 1U) << XSPI_DCR1_CSHT_Pos) : 0U)

/* Значение PRESCALER регистра DCR2 (с проверкой диапазона) */
#define HAL_XSPI_DCR2_PRESCALER(div) \
    ((HAL_XSPI_IS_IN_RANGE(div, 1U, 256U)) ? \
     ((div - 1U) << XSPI_DCR2_PRESCALER_Pos) : 0U)

/* Значение FTHRES регистра CR (с проверкой диапазона) */
#define HAL_XSPI_CR_FTHRES(value) \
    ((HAL_XSPI_IS_IN_RANGE(value, 1U, 32U)) ? \
     ((value - 1U) << XSPI_CR_FTHRES_Pos) : 0U)

/* Code -------------------------------------------------------------------- */

/*
 * Инициализация XSPI
 *
 * Параметры:
 *     handle - указатель на структуру обработчика XSPI
 *     config - указатель на конфигурационную структуру XSPI
 *
 * Возвращает: статус выполнения операции
 */
hal_status_t hal_xspi_init(xspi_handle_t * handle, const xspi_config_t * config)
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

    assert(config != NULL);
    if (config == NULL) {
        return HAL_ERROR;
    }

    /* Получение указателя на структуру XSPI */
    xspi_t * const instance = handle->instance;

    /* Выключение XSPI, перед настройкой */
    instance->CR &= ~XSPI_CR_EN_Msk;

    /* Настройка параметров XSPI регистра DCR1 */
    instance->DCR1 = config->mode        |
                     config->memory_type |
                     config->memory_size |
                     HAL_XSPI_DCR1_CSHT(config->cs_high_time);

    /* Настройка параметров XSPI регистра DCR2 */
    instance->DCR2 = HAL_XSPI_DCR2_PRESCALER(config->prescaler);

    /* Настройка параметров и включение XSPI */
    instance->CR = HAL_XSPI_CR_FTHRES(config->fifo_threshold) |
                   XSPI_CR_EN_Msk;

    return HAL_OK;
}
/* ------------------------------------------------------------------------- */

/*
 * Выполнение команды XSPI
 *
 * Параметры:
 *     handle - указатель на структуру обработчика XSPI
 *     command - указатель на структуру параметров команды XSPI
 *     timeout_ms - таймаут ожидания, мc
 *
 * Возвращает: статус выполнения операции
 */
hal_status_t hal_xspi_execute_command(xspi_handle_t * handle, const xspi_command_t * command, uint32_t timeout_ms)
{
    uint32_t tick_start;
    uint32_t tick_current;

    /* Проверка входных параметров */
    assert(handle != NULL);
    if (handle == NULL) {
        return HAL_ERROR;
    }

    assert(handle->instance != NULL);
    if (handle->instance == NULL) {
        return HAL_ERROR;
    }

    assert(command != NULL);
    if (command == NULL) {
        return HAL_ERROR;
    }

    /* Получение указателя на структуру XSPI */
    xspi_t * const instance = handle->instance;

    /* Размер передаваемых/принимаемых данных */
    size_t data_size = command->data_size;

    /* Указатель на буфер данных */
    uint8_t * data = (uint8_t *) command->data;

    /* Указатель на регистр данных XSPI */
    volatile uint8_t * xspi_data = (volatile uint8_t *) &instance->DR;

    /* Ожидание готовности */
    tick_start = hal_systick_get_ticks();
    while ((instance->SR & XSPI_SR_BUSY_Msk) != 0U) {
        tick_current = hal_systick_get_ticks();
        if ((tick_current - tick_start) >= timeout_ms) {
            return HAL_BUSY;
        }
    }

    /* Настройка функционального режима (с сохранением остальных битов CR) */
    instance->CR = (instance->CR & ~XSPI_CR_FMODE_Msk) | command->func_mode;

    /* Настройка длины данных, если фаза данных присутствует */
    if (command->data_mode != XSPI_DATA_MODE_NONE && command->data_size > 0U) {
        instance->DLR = data_size - 1U;
    }

    /* Настройка количества фиктивных циклов */
    instance->TCR = command->dummy_cycles | command->dhqc_state;

    /* Настройка регистра команд/конфигурации (CCR) */
    instance->CCR = command->instr_mode         |
                    command->instr_size         |
                    command->instr_dtr_state    |
                    command->addr_mode          |
                    command->addr_size          |
                    command->addr_dtr_state     |
                    command->alt_byte_mode      |
                    command->alt_byte_size      |
                    command->alt_byte_dtr_state |
                    command->data_mode          |
                    command->data_dtr_state     |
                    command->dqs_state;

    /* Запись инструкции (если требуется) */
    if (command->instr_mode != XSPI_INSTR_MODE_NONE) {
        instance->IR = command->instr;
    }

    /* Запись альтернативных данных (если требуется) */
    if (command->alt_byte_mode != XSPI_ALT_BYTE_MODE_NONE) {
        instance->ABR = command->alt_byte;
    }

    /* Запись адреса (если требуется) */
    if (command->addr_mode != XSPI_ADDR_MODE_NONE) {
        instance->AR = command->addr;
    }

    /* Режим косвенной записи */
    if (command->func_mode == XSPI_FUNC_MODE_INDIRECT_WRITE) {
        /* Передача данных в FIFO */
        while (data_size > 0U) {
            /* Ожидание освобождения места в FIFO */
            tick_start = hal_systick_get_ticks();
            while ((instance->SR & XSPI_SR_FTF_Msk) == 0U) {
                tick_current = hal_systick_get_ticks();
                if ((tick_current - tick_start) >= timeout_ms) {
                    return HAL_TIMEOUT;
                }
            }

            /* Запись байта данных */
            *xspi_data = *data;

            /* Продвижение указателя и уменьшение счетчика */
            data++;
            data_size--;
        }

        /* Ожидание завершения передачи */
        tick_start = hal_systick_get_ticks();
        while ((instance->SR & XSPI_SR_TCF_Msk) == 0U) {
            tick_current = hal_systick_get_ticks();
            if ((tick_current - tick_start) >= timeout_ms) {
                return HAL_TIMEOUT;
            }
        }

        /* Сброс флага завершения передачи */
        instance->FCR = XSPI_FCR_CTCF_Msk;
    }

    /* Режим косвенного чтения */
    if (command->func_mode == XSPI_FUNC_MODE_INDIRECT_READ) {
        /* Прием данных из FIFO */
        while (data_size > 0U) {
            /* Ожидание поступления данных в FIFO */
            tick_start = hal_systick_get_ticks();
            while ((instance->SR & (XSPI_SR_FTF_Msk | XSPI_SR_TCF_Msk)) == 0U) {
                tick_current = hal_systick_get_ticks();
                if ((tick_current - tick_start) >= timeout_ms) {
                    return HAL_TIMEOUT;
                }
            }

            /* Чтение байта данных */
            *data = *xspi_data;

            /* Продвижение указателя и уменьшение счетчика */
            data++;
            data_size--;
        }

        /* Ожидание завершения передачи */
        tick_start = hal_systick_get_ticks();
        while ((instance->SR & XSPI_SR_TCF_Msk) == 0U) {
            tick_current = hal_systick_get_ticks();
            if ((tick_current - tick_start) >= timeout_ms) {
                return HAL_TIMEOUT;
            }
        }

        /* Сброс флага завершения передачи */
        instance->FCR = XSPI_FCR_CTCF_Msk;
    }

    return HAL_OK;
}
/* ------------------------------------------------------------------------- */

/*
 * Настройка режима отображения в память
 *
 * Параметры:
 *     handle - указатель на структуру обработчика XSPI
 *     command - указатель на структуру параметров команды XSPI
 *     timeout_ms - таймаут ожидания, мc
 *
 * Возвращает: статус выполнения операции
 */
hal_status_t hal_xspi_setup_memory_mapped_mode(xspi_handle_t * handle, const xspi_command_t * command, uint32_t timeout_ms)
{
    uint32_t tick_start;
    uint32_t tick_current;

    /* Проверка входных параметров */
    assert(handle != NULL);
    if (handle == NULL) {
        return HAL_ERROR;
    }

    assert(handle->instance != NULL);
    if (handle->instance == NULL) {
        return HAL_ERROR;
    }

    assert(command != NULL);
    if (command == NULL) {
        return HAL_ERROR;
    }

    /* Получение указателя на структуру XSPI */
    xspi_t * const instance = handle->instance;

    /* Ожидание готовности */
    tick_start = hal_systick_get_ticks();
    while ((instance->SR & XSPI_SR_BUSY_Msk) != 0U) {
        tick_current = hal_systick_get_ticks();
        if ((tick_current - tick_start) >= timeout_ms) {
            return HAL_BUSY;
        }
    }

    /* Сброс функционального режима */
    instance->CR &= ~XSPI_CR_FMODE_Msk;

    /* Настройка количества фиктивных циклов */
    instance->TCR = command->dummy_cycles | command->dhqc_state;

    /* Настройка регистра команд/конфигурации (CCR) */
    instance->CCR = command->instr_mode         |
                    command->instr_size         |
                    command->instr_dtr_state    |
                    command->addr_mode          |
                    command->addr_size          |
                    command->addr_dtr_state     |
                    command->alt_byte_mode      |
                    command->alt_byte_size      |
                    command->alt_byte_dtr_state |
                    command->data_mode          |
                    command->data_dtr_state     |
                    command->dqs_state;

    /* Запись инструкции (если требуется) */
    if (command->instr_mode != XSPI_INSTR_MODE_NONE) {
        instance->IR = command->instr;
    }

    /* Запись альтернативных данных (если требуется) */
    if (command->alt_byte_mode != XSPI_ALT_BYTE_MODE_NONE) {
        instance->ABR = command->alt_byte;
    }

    /* Ожидание готовности */
    tick_start = hal_systick_get_ticks();
    while ((instance->SR & XSPI_SR_BUSY_Msk) != 0U) {
        tick_current = hal_systick_get_ticks();
        if ((tick_current - tick_start) >= timeout_ms) {
            return HAL_BUSY;
        }
    }

    /* Переключение режима на отображение в память */
    instance->CR |= XSPI_FUNC_MODE_MEMORY_MAPPED;

    return HAL_OK;
}
/* ------------------------------------------------------------------------- */
