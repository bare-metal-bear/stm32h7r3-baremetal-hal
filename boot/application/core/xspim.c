/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

/* Includes ---------------------------------------------------------------- */

#include "main.h"
#include "xspim.h"

/* Code -------------------------------------------------------------------- */

/* Инициализация XSPIM */
void xspim_init(void)
{
    xspim_config_t xspim_config = {
        .mux_state = XSPIM_MUX_DISABLE
    };

    HAL_XSPIM_CLK_ENABLE();

    if (hal_xspim_init(&xspim_config) != HAL_OK) {
        error();
    }
}
/* ------------------------------------------------------------------------- */
