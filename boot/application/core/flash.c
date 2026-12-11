/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

/* Includes ---------------------------------------------------------------- */

#include "main.h"
#include "flash.h"

/* Code -------------------------------------------------------------------- */

/* Инициализация FLASH */
void flash_init(void)
{
    flash_config_t flash_config = {
        .latency = FLASH_LATENCY_7WS
    };

    flash_opt_config_t flash_opt_config = {
        .itcm_axi_share = FLASH_ITCM_AXI_SHARE_128K,
        .dtcm_axi_share = FLASH_DTCM_AXI_SHARE_128K,
        .ecc_on_sram = FLASH_ECC_ON_SRAM_DISABLE
    };

    if (hal_flash_init(&flash_config) != HAL_OK) {
        error();
    }

    if (hal_flash_opt_init(&flash_opt_config) != HAL_OK) {
        error();
    }
}
/* ------------------------------------------------------------------------- */
