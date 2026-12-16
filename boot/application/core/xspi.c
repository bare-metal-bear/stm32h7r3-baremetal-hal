/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

/* Includes ---------------------------------------------------------------- */

#include "main.h"
#include "xspi.h"

/* Variables --------------------------------------------------------------- */

xspi_handle_t xspi1 = {
    .instance = XSPI1,
};

/* Code -------------------------------------------------------------------- */

/* Инициализация XSPI */
void xspi_init(void)
{
    xspi_config_t xspi_config = {
        .mode = XSPI_MODE_0,
        .prescaler = 2U,
        .memory_type = XSPI_MEMORY_TYPE_MACRONIX,
        .memory_size = XSPI_MEMORY_SIZE_8MB,
        .cs_high_time = 1U,
        .fifo_threshold = 4U
    };

    HAL_XSPI1_CLK_ENABLE();

    HAL_XSPI_CLK_PROTECT_ENABLE();

    if (hal_xspi_init(&xspi1, &xspi_config) != HAL_OK) {
        error();
    }
}
/* ------------------------------------------------------------------------- */
