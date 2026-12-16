/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

/* Includes ---------------------------------------------------------------- */

#include "main.h"
#include "pwr.h"

/* Code -------------------------------------------------------------------- */

/* Инициализация PWR */
void pwr_init(void)
{
    pwr_config_t pwr_config = {
        .supply = PWR_SUPPLY_DIRECT_SMPS,
        .vos = PWR_VOS_HIGH,
        .xspim1_state = PWR_XSPIM1_ENABLE
    };

    if (hal_pwr_init(&pwr_config) != HAL_OK) {
        error();
    }
}
/* ------------------------------------------------------------------------- */
