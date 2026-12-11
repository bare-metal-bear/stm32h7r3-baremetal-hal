/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

#ifndef STM32H7RSXX_HAL_FLASH_H
#define STM32H7RSXX_HAL_FLASH_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Includes ---------------------------------------------------------------- */

#include "stm32h7rsxx_hal_def.h"

/* Constants --------------------------------------------------------------- */

/* Количество тактов ожидания (LATENCY + WRHIGHFREQ) */
#define FLASH_LATENCY_0WS           (0x00000000UL)
#define FLASH_LATENCY_1WS           (0x00000001UL)
#define FLASH_LATENCY_2WS           (0x00000012UL)
#define FLASH_LATENCY_3WS           (0x00000013UL)
#define FLASH_LATENCY_4WS           (0x00000024UL)
#define FLASH_LATENCY_5WS           (0x00000025UL)
#define FLASH_LATENCY_6WS           (0x00000036UL)
#define FLASH_LATENCY_7WS           (0x00000037UL)

/* Распределение SRAM1 между ITCM или AXI SRAM */
#define FLASH_ITCM_AXI_SHARE_64K    (0x00000000UL)      /* ITCM = 64 Kb, AXI SRAM = 128 Kb */
#define FLASH_ITCM_AXI_SHARE_128K   (0x00000001UL)      /* ITCM = 128 Kb, AXI SRAM = 64 Kb */
#define FLASH_ITCM_AXI_SHARE_192K   (0x00000002UL)      /* ITCM = 192 Kb, AXI SRAM = 0 Kb */

/* Распределение SRAM3 между DTCM или AXI SRAM */
#define FLASH_DTCM_AXI_SHARE_64K    (0x00000000UL)      /* DTCM = 64 Kb, AXI SRAM = 128 Kb */
#define FLASH_DTCM_AXI_SHARE_128K   (0x00000010UL)      /* DTCM = 128 Kb, AXI SRAM = 64 Kb */
#define FLASH_DTCM_AXI_SHARE_192K   (0x00000020UL)      /* DTCM = 192 Kb, AXI SRAM = 0 Kb */

/* Распределение SRAM4 между ECC или AXI SRAM */
#define FLASH_ECC_ON_SRAM_DISABLE   (0x00000000UL)      /* ECC = 0 Kb, AXI SRAM = 72 Kb */
#define FLASH_ECC_ON_SRAM_ENABLE    (0x00000100UL)      /* ECC = 72 Kb, AXI SRAM = 0 Kb */

/* Types ------------------------------------------------------------------- */

/* Структура регистров FLASH */
typedef FLASH_TypeDef flash_t;


/* Конфигурационная структура FLASH */
typedef struct {
    uint32_t latency;   /* Количество тактов ожидания, одно из FLASH_LATENCY* */
} flash_config_t;


/* Конфигурационная структура опций FLASH */
typedef struct {
    uint32_t itcm_axi_share;    /* Распределение SRAM1 между ITCM или AXI SRAM, одно из FLASH_ITCM_AXI_SHARE* */

    uint32_t dtcm_axi_share;    /* Распределение SRAM3 между DTCM или AXI SRAM, одно из FLASH_DTCM_AXI_SHARE* */

    uint32_t ecc_on_sram;       /* Распределение SRAM4 между ECC или AXI SRAM, одно из FLASH_ECC_ON_SRAM* */
} flash_opt_config_t;

/* Function prototypes ----------------------------------------------------- */

hal_status_t hal_flash_init(const flash_config_t * config);

hal_status_t hal_flash_opt_init(const flash_opt_config_t * config);

/* ------------------------------------------------------------------------- */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* STM32H7RSXX_HAL_FLASH_H */
