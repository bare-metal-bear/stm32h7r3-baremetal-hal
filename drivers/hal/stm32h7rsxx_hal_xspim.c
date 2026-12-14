/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

/* Includes ---------------------------------------------------------------- */

#include "stm32h7rsxx_hal_xspim.h"

/* Macros ------------------------------------------------------------------ */

/* Значение времени между транзакциями регистра CR */
#define HAL_XSPIM_CR_REQ2ACK_TIME(time) \
    (((time) << XSPIM_CR_REQ2ACK_TIME_Pos) & XSPIM_CR_REQ2ACK_TIME_Msk)

/* Code -------------------------------------------------------------------- */

/*
 * Инициализация XSPIM
 *
 * Параметры: config - указатель на конфигурационную структуру XSPIM
 *
 * Возвращает: статус выполнения операции
 */
hal_status_t hal_xspim_init(const xspim_config_t * config)
{
    /* Проверка входных параметров */
    assert(config != NULL);
    if (config == NULL) {
        return HAL_ERROR;
    }

    /* Настройка параметров XSPIM */
    XSPIM->CR = config->mux_en             |
                config->mode               |
                config->override_ncs_en    |
                config->override_ncs_xspi1 |
                config->override_ncs_xspi2 |
                HAL_XSPIM_CR_REQ2ACK_TIME(config->req2ack_time);

    return HAL_OK;
}
/* ------------------------------------------------------------------------- */
