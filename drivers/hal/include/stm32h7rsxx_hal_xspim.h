/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

#ifndef STM32H7RSXX_HAL_XSPIM_H
#define STM32H7RSXX_HAL_XSPIM_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Includes ---------------------------------------------------------------- */

#include "stm32h7rsxx_hal_def.h"

/* Macros ------------------------------------------------------------------ */

/* Включение тактирования XSPIM */
#define HAL_XSPIM_CLK_ENABLE() \
    do { RCC->AHB5ENR |= RCC_AHB5ENR_XSPIMEN_Msk; } while (0)

/* Constants --------------------------------------------------------------- */

/* Состояние режима мультиплексирования */
#define XSPIM_MUX_DISABLE           (0x00000000UL)
#define XSPIM_MUX_ENABLE            (0x00000001UL)

/* Режим мультиплексирования XSPIM */
#define XSPIM_MODE_DIRECT           (0x00000000UL)
#define XSPIM_MODE_SWAPPED          (0x00000002UL)
#define XSPIM_MODE_ARB_OUTPUT_P1    (0x00000000UL)
#define XSPIM_MODE_ARB_OUTPUT_P2    (0x00000002UL)

/* Состояние переопределение NCS */
#define XSPIM_OVR_NCS_DISABLE       (0x00000000UL)
#define XSPIM_OVR_NCS_ENABLE        (0x00000010UL)

/* Сигнал переопределения NCS */
#define XSPIM_OVR_NCS1_XSPI1        (0x00000000UL)
#define XSPIM_OVR_NCS2_XSPI1        (0x00000020UL)

#define XSPIM_OVR_NCS1_XSPI2        (0x00000000UL)
#define XSPIM_OVR_NCS2_XSPI2        (0x00000040UL)

/* Types ------------------------------------------------------------------- */

/* Структура регистров XSPIM */
typedef XSPIM_TypeDef xspim_t;


/* Конфигурационная структура XSPIM */
typedef struct {
    uint32_t mux_en;                /* Состояние режима мультиплексирования, одно из XSPIM_MUX* */

    uint32_t mode;                  /* Режим мультиплексирования, одно из XSPIM_MODE* */

    uint32_t override_ncs_en;       /* Состояние переопределение NCS, одно из XSPIM_OVR_NCS* */

    uint32_t override_ncs_xspi1;    /* Переопределение NCS для XSPI1, одно из XSPIM_OVR_NCSx_XSPI1 */

    uint32_t override_ncs_xspi2;    /* Переопределение NCS для XSPI2, одно из XSPIM_OVR_NCSx_XSPI2 */

    uint32_t req2ack_time;          /* Время между транзакциями в режиме мультиплексирования */
} xspim_config_t;

/* Function prototypes ----------------------------------------------------- */

hal_status_t hal_xspim_init(const xspim_config_t * config);

/* ------------------------------------------------------------------------- */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* STM32H7RSXX_HAL_XSPIM_H */
