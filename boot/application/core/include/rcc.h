/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

#ifndef RCC_H
#define RCC_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Includes ---------------------------------------------------------------- */

#include "stm32h7rsxx_hal_rcc.h"

/* Constants --------------------------------------------------------------- */

#define RCC_SYS_CLK_HZ      (600000000UL)
#define RCC_AHB_CLK_HZ      (RCC_SYS_CLK_HZ / 2U)
#define RCC_APB1_CLK_HZ     (RCC_AHB_CLK_HZ / 2U)
#define RCC_APB2_CLK_HZ     (RCC_AHB_CLK_HZ / 2U)
#define RCC_APB4_CLK_HZ     (RCC_AHB_CLK_HZ / 2U)
#define RCC_APB5_CLK_HZ     (RCC_AHB_CLK_HZ / 2U)

/* Function prototypes ----------------------------------------------------- */

void rcc_init(void);

/* ------------------------------------------------------------------------- */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* RCC_H */
