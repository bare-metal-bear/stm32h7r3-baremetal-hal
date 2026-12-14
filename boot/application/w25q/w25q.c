/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

/* Includes ---------------------------------------------------------------- */

#include "w25q.h"

/* Constants --------------------------------------------------------------- */

/* Таймаут ожидания готовности XSPI, мс */
#define W25Q_XSPI_TIMEOUT_MS    (5000U)

/* Variables --------------------------------------------------------------- */

w25q_t w25q = {
    .xspi = &xspi1
};

/* Function prototypes ----------------------------------------------------- */

static hal_status_t w25q_read_jedec_id(void * dest);

static bool w25q_is_quad_enable(void);

/* Code -------------------------------------------------------------------- */

/*
 * Инициализация W25Q
 *
 * Возвращает: статус выполнения операции
 */
hal_status_t w25q_init(void)
{
    uint8_t jedec_id[3] = {0};

    /* Считывание JEDEC ID микросхемы */
    if (w25q_read_jedec_id(jedec_id) != HAL_OK) {
        return HAL_ERROR;
    }

    /* Проверка идентификатора производителя */
    if (jedec_id[0] != W25Q_MFR_ID) {
        return HAL_ERROR;
    }

    /* Проверка включения режима Quad SPI */
    if (!w25q_is_quad_enable()) {
        return HAL_ERROR;
    }

    /* Все проверки пройдены — инициализация успешна */
    return HAL_OK;
}
/* ------------------------------------------------------------------------- */

/*
 * Чтение JEDEC ID W25Q
 *
 * Параметры: dest - указатель на буфер данных идентификатора (3 байта)
 *
 * Возвращает: статус выполнения операции
 */
static hal_status_t w25q_read_jedec_id(void * dest)
{
    assert(dest != NULL);
    if (dest == NULL) {
        return HAL_ERROR;
    }

    xspi_command_t xspi_command = {
        .func_mode = XSPI_FUNC_MODE_INDIRECT_READ,
        .instr_mode = XSPI_INSTR_MODE_1LINE,
        .instr_size = XSPI_INSTR_SIZE_8BIT,
        .instr = W25Q_READ_JEDEC_ID,
        .data_mode = XSPI_DATA_MODE_1LINE,
        .data_size = 3U,
        .data = dest
    };

    return hal_xspi_execute_command(w25q.xspi, &xspi_command, W25Q_XSPI_TIMEOUT_MS);
}
/* ------------------------------------------------------------------------- */

/*
 * Проверка состояния режима QSPI W25Q
 *
 * Возвращает: состояние режима QSPI
 */
static bool w25q_is_quad_enable(void)
{
    uint8_t SR2 = 0U;

    xspi_command_t xspi_command = {
        .func_mode = XSPI_FUNC_MODE_INDIRECT_READ,
        .instr_mode = XSPI_INSTR_MODE_1LINE,
        .instr_size = XSPI_INSTR_SIZE_8BIT,
        .instr = W25Q_READ_SR2,
        .data_mode = XSPI_DATA_MODE_1LINE,
        .data_size = sizeof(SR2),
        .data = (void *) &SR2
    };

    if (hal_xspi_execute_command(w25q.xspi, &xspi_command, W25Q_XSPI_TIMEOUT_MS) != HAL_OK) {
        return false;
    }

    /* Проверка бита QE (Quad Enable, бит 1) в регистре SR2 */
    if ((SR2 & 0x2U) == 0U) {
        return false;
    }

    /* Бит QE установлен — режим Quad SPI активирован */
    return true;
}
/* ------------------------------------------------------------------------- */

/*
 * Настройка режима отображения в память W25Q
 *
 * Возвращает: статус выполнения операции
 */
hal_status_t w25q_setup_memory_mapped_mode(void)
{
    xspi_command_t xspi_command = {
        .instr_mode = XSPI_INSTR_MODE_1LINE,
        .instr_size = XSPI_INSTR_SIZE_8BIT,
        .instr = W25Q_FAST_READ_QIO,
        .addr_mode = XSPI_ADDR_MODE_4LINES,
        .addr_size = XSPI_ADDR_SIZE_24BIT,
        .alt_byte_mode = XSPI_ALT_BYTE_MODE_4LINES,
        .alt_byte_size = XSPI_ALT_BYTE_SIZE_8BIT,
        .alt_byte = 0xF0U,
        .data_mode = XSPI_DATA_MODE_4LINES,
        .dummy_cycles = 4U
    };

    return hal_xspi_setup_memory_mapped_mode(w25q.xspi, &xspi_command, W25Q_XSPI_TIMEOUT_MS);
}
/* ------------------------------------------------------------------------- */
