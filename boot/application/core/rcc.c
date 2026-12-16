/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

/* Includes ---------------------------------------------------------------- */

#include "main.h"
#include "rcc.h"

/* Code -------------------------------------------------------------------- */

/* Инициализация RCC */
void rcc_init(void)
{
    rcc_config_t rcc_config = {
        .hse_state = RCC_HSE_ENABLE,
        .hse_css_state = RCC_HSE_CSS_ENABLE,
        .lse_state = RCC_LSE_ENABLE,
        .lse_css_state = RCC_LSE_CSS_ENABLE,

        .pll_clk_src = RCC_PLL_CLK_SRC_HSE,         /* 24 MHz */
        .pll_divm1 = 12U,                           /* 24 MHz / 12 = 2 MHz */
        .pll_divm2 = 12U,                           /* 24 MHz / 12 = 2 MHz */

        .pll1.state = RCC_PLL1_ENABLE,
        .pll1.vco = RCC_PLL1_VCOH,
        .pll1.rge = RCC_PLL1_RGE_2_4MHZ,
        .pll1.divn = 300U,                          /* 2 MHz * 300 = 600 MHz */
        .pll1.divp = 1U,                            /* 600 MHz / 1 = 600 MHz */

        .pll2.state = RCC_PLL2_ENABLE,
        .pll2.vco = RCC_PLL2_VCOH,
        .pll2.rge = RCC_PLL2_RGE_2_4MHZ,
        .pll2.divn = 300U,                          /* 2 MHz * 300 = 600 MHz */
        .pll2.divt = 3U,                            /* 600 MHz / 3 = 200 MHz */

        .cpu_div = RCC_CPU_DIV_1,                   /* 600 MHz / 1 = 600 MHz */
        .ahb_div = RCC_AHB_DIV_2,                   /* 600 MHz / 2 = 300 MHz */
        .apb1_div = RCC_APB1_DIV_2,                 /* 300 MHz / 2 = 150 MHz */
        .apb2_div = RCC_APB2_DIV_2,                 /* 300 MHz / 2 = 150 MHz */
        .apb4_div = RCC_APB4_DIV_2,                 /* 300 MHz / 2 = 150 MHz */
        .apb5_div = RCC_APB5_DIV_2,                 /* 300 MHz / 2 = 150 MHz */

        .sys_clk_src = RCC_SYS_CLK_SRC_PLL1P,
        .xspi1_clk_src = RCC_XSPI1_CLK_SRC_PLL2T
    };

    if (hal_rcc_init(&rcc_config) != HAL_OK) {
        error();
    }
}
/* ------------------------------------------------------------------------- */
