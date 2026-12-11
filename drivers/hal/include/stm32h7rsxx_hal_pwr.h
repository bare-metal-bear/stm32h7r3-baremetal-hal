/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

#ifndef STM32H7RSXX_HAL_PWR_H
#define STM32H7RSXX_HAL_PWR_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Includes ---------------------------------------------------------------- */

#include "stm32h7rsxx_hal_def.h"

/* Constants --------------------------------------------------------------- */

/* Конфигурация источника питания */
#define PWR_SUPPLY_DEFAULT                      (0x00000006UL)
#define PWR_SUPPLY_LDO                          (0x00000002UL)
#define PWR_SUPPLY_DIRECT_SMPS                  (0x00000004UL)
#define PWR_SUPPLY_EXTERNAL_SMPS_LDO            (0x0000001EUL)
#define PWR_SUPPLY_EXTERNAL_SMPS_LDO_BYPASS     (0x0000001DUL)
#define PWR_SUPPLY_BYPASS                       (0x00000001UL)

/* Уровень масштабирования напряжения */
#define PWR_VOS_LOW                             (0x00000000UL)
#define PWR_VOS_HIGH                            (0x00000001UL)

/* Состояние XSPIM1 */
#define PWR_XSPIM1_DISABLE                      (0x00000000UL)
#define PWR_XSPIM1_ENABLE                       (0x00004000UL)

/* Types ------------------------------------------------------------------- */

/* Структура регистров PWR */
typedef PWR_TypeDef pwr_t;


/* Конфигурационная структура PWR */
typedef struct {
    uint32_t supply;        /* Конфигурация источника питания, одно из PWR_SUPPLY* */

    uint32_t vos;           /* Уровень масштабирования напряжения, одно из PWR_VOS* */

    uint32_t xspim1_en;     /* Состояние XSPIM1, одно из PWR_XSPIM1* */
} pwr_config_t;

/* Function prototypes ----------------------------------------------------- */

hal_status_t hal_pwr_init(const pwr_config_t * config);

/* ------------------------------------------------------------------------- */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* STM32H7RSXX_HAL_PWR_H */
