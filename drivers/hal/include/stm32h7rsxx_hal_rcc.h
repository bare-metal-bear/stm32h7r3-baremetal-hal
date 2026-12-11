/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

#ifndef STM32H7RSXX_HAL_RCC_H
#define STM32H7RSXX_HAL_RCC_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Includes ---------------------------------------------------------------- */

#include "stm32h7rsxx_hal_def.h"

/* Constants --------------------------------------------------------------- */

/* Состояние HSE */
#define RCC_HSE_DISABLE             (0x00000000UL)
#define RCC_HSE_ENABLE              (0x00010000UL)

/* Состояние HSE CSS */
#define RCC_HSE_CSS_DISABLE         (0x00000000UL)
#define RCC_HSE_CSS_ENABLE          (0x00100000UL)

/* Состояние LSE */
#define RCC_LSE_DISABLE             (0x00000000UL)
#define RCC_LSE_ENABLE              (0x00000001UL)

/* Состояние LSE CSS */
#define RCC_LSE_CSS_DISABLE         (0x00000000UL)
#define RCC_LSE_CSS_ENABLE          (0x00000020UL)

/* Источник тактирования PLL */
#define RCC_PLL_CLK_SRC_HSI         (0x00000000UL)
#define RCC_PLL_CLK_SRC_CSI         (0x00000001UL)
#define RCC_PLL_CLK_SRC_HSE         (0x00000002UL)
#define RCC_PLL_CLK_SRC_NONE        (0x00000003UL)

/* Состояние PLL */
#define RCC_PLL1_DISABLE            (0x00000000UL)
#define RCC_PLL1_ENABLE             (0x01000000UL)

#define RCC_PLL2_DISABLE            (0x00000000UL)
#define RCC_PLL2_ENABLE             (0x04000000UL)

#define RCC_PLL3_DISABLE            (0x00000000UL)
#define RCC_PLL3_ENABLE             (0x10000000UL)

/* Диапазон VCO PLL */
#define RCC_PLL1_VCOH               (0x00000000UL)
#define RCC_PLL1_VCOL               (0x00000002UL)

#define RCC_PLL2_VCOH               (0x00000000UL)
#define RCC_PLL2_VCOL               (0x00001000UL)

#define RCC_PLL3_VCOH               (0x00000000UL)
#define RCC_PLL3_VCOL               (0x00800000UL)

/* Диапазон RGE PLL */
#define RCC_PLL1_RGE_1_2MHZ         (0x00000000UL)
#define RCC_PLL1_RGE_2_4MHZ         (0x00000008UL)
#define RCC_PLL1_RGE_4_8MHZ         (0x00000010UL)
#define RCC_PLL1_RGE_8_16MHZ        (0x00000018UL)

#define RCC_PLL2_RGE_1_2MHZ         (0x00000000UL)
#define RCC_PLL2_RGE_2_4MHZ         (0x00004000UL)
#define RCC_PLL2_RGE_4_8MHZ         (0x00008000UL)
#define RCC_PLL2_RGE_8_16MHZ        (0x0000C000UL)

#define RCC_PLL3_RGE_1_2MHZ         (0x00000000UL)
#define RCC_PLL3_RGE_2_4MHZ         (0x02000000UL)
#define RCC_PLL3_RGE_4_8MHZ         (0x04000000UL)
#define RCC_PLL3_RGE_8_16MHZ        (0x06000000UL)

/* Значение делителя CPU */
#define RCC_CPU_DIV1                (0x00000000UL)
#define RCC_CPU_DIV2                (0x00000008UL)
#define RCC_CPU_DIV4                (0x00000009UL)
#define RCC_CPU_DIV8                (0x0000000AUL)
#define RCC_CPU_DIV16               (0x0000000BUL)
#define RCC_CPU_DIV64               (0x0000000CUL)
#define RCC_CPU_DIV128              (0x0000000DUL)
#define RCC_CPU_DIV256              (0x0000000EUL)
#define RCC_CPU_DIV512              (0x0000000FUL)

/* Значение делителя AHB */
#define RCC_AHB_DIV1                (0x00000000UL)
#define RCC_AHB_DIV2                (0x00000008UL)
#define RCC_AHB_DIV4                (0x00000009UL)
#define RCC_AHB_DIV8                (0x0000000AUL)
#define RCC_AHB_DIV16               (0x0000000BUL)
#define RCC_AHB_DIV64               (0x0000000CUL)
#define RCC_AHB_DIV128              (0x0000000DUL)
#define RCC_AHB_DIV256              (0x0000000EUL)
#define RCC_AHB_DIV512              (0x0000000FUL)

/* Значение делителя APB1 */
#define RCC_APB1_DIV1               (0x00000000UL)
#define RCC_APB1_DIV2               (0x00000004UL)
#define RCC_APB1_DIV4               (0x00000005UL)
#define RCC_APB1_DIV8               (0x00000006UL)
#define RCC_APB1_DIV16              (0x00000007UL)

/* Значение делителя APB2 */
#define RCC_APB2_DIV1               (0x00000000UL)
#define RCC_APB2_DIV2               (0x00000040UL)
#define RCC_APB2_DIV4               (0x00000050UL)
#define RCC_APB2_DIV8               (0x00000060UL)
#define RCC_APB2_DIV16              (0x00000070UL)

/* Значение делителя APB4 */
#define RCC_APB4_DIV1               (0x00000000UL)
#define RCC_APB4_DIV2               (0x00000400UL)
#define RCC_APB4_DIV4               (0x00000500UL)
#define RCC_APB4_DIV8               (0x00000600UL)
#define RCC_APB4_DIV16              (0x00000700UL)

/* Значение делителя APB5 */
#define RCC_APB5_DIV1               (0x00000000UL)
#define RCC_APB5_DIV2               (0x00004000UL)
#define RCC_APB5_DIV4               (0x00005000UL)
#define RCC_APB5_DIV8               (0x00006000UL)
#define RCC_APB5_DIV16              (0x00007000UL)

/* Системный источник тактирования */
#define RCC_SYS_CLK_SRC_HSI         (0x00000000UL)
#define RCC_SYS_CLK_SRC_CSI         (0x00000001UL)
#define RCC_SYS_CLK_SRC_HSE         (0x00000002UL)
#define RCC_SYS_CLK_SRC_PLL1P       (0x00000003UL)

/* Источник тактирования XSPI1 */
#define RCC_XSPI1_CLK_SRC_HCLK5     (0x00000000UL)
#define RCC_XSPI1_CLK_SRC_PLL2S     (0x00000010UL)
#define RCC_XSPI1_CLK_SRC_PLL2T     (0x00000020UL)

/* Exported types ---------------------------------------------------------- */

/* Структура регистров RCC */
typedef RCC_TypeDef rcc_t;


/* Конфигурационная структура PLL */
typedef struct {
    uint32_t en;        /* Состояние, одно из RCC_PLLx*, где x = 1..3 */

    uint32_t vco;       /* Диапазон VCO (генератора, управляемого напряжением), одно из RCC_PLLx_VCO*, где x = 1..3 */

    uint32_t rge;       /* Диапазон RGE (рабочей частоты генератора), одно из RCC_PLLx_RGE*, где x = 1..3 */

    uint32_t divn;      /* Множитель DIVN, диапазон допустимых значений: 8-420 */

    uint32_t divp;      /* Делитель DIVP, диапазон допустимых значений: 1-128 */

    uint32_t divq;      /* Делитель DIVQ, диапазон допустимых значений: 1-128 */

    uint32_t divr;      /* Делитель DIVR, диапазон допустимых значений: 1-128 */

    uint32_t divs;      /* Делитель DIVS, диапазон допустимых значений: 1-8 */

    uint32_t divt;      /* Делитель DIVT, диапазон допустимых значений: 1-8 */

    uint32_t fracn;     /* Дробная часть коэффициента умножения для VCO, диапазон: 0–8191 (13 бит) */
} rcc_pll_config_t;


/* Конфигурационная структура RCC */
typedef struct {
    uint32_t hse_en;            /* Состояние HSE, одно из RCC_HSE* */

    uint32_t hse_css_en;        /* Состояние HSE CSS, одно из RCC_HSE_CSS* */

    uint32_t lse_en;            /* Состояние LSE, одно из RCC_LSE* */

    uint32_t lse_css_en;        /* Состояние LSE CSS, одно из RCC_LSE_CSS* */

    uint32_t pll_clk_src;       /* Источник тактирования PLL, одно из RCC_PLL_CLK_SRC* */

    uint32_t pll_divm1;         /* Значение делителя PLL DIVM1, диапазон: 0–63 */

    uint32_t pll_divm2;         /* Значение делителя PLL DIVM2, диапазон: 0–63 */

    uint32_t pll_divm3;         /* Значение делителя PLL DIVM3, диапазон: 0–63 */

    rcc_pll_config_t pll1;      /* Конфигурационная структура PLL1 */

    rcc_pll_config_t pll2;      /* Конфигурационная структура PLL2 */

    rcc_pll_config_t pll3;      /* Конфигурационная структура PLL3 */

    uint32_t cpu_div;           /* Значение делителя частоты для ядра CPU, одно из RCC_CPU_DIV* */

    uint32_t ahb_div;           /* Значение делителя частоты для шины AHB, одно из RCC_AHB_DIV* */

    uint32_t apb1_div;          /* Значение делителя частоты для шины APB1, одно из RCC_APB1_DIV* */

    uint32_t apb2_div;          /* Значение делителя частоты для шины APB2, одно из RCC_APB2_DIV* */

    uint32_t apb4_div;          /* Значение делителя частоты для шины APB4, одно из RCC_APB4_DIV* */

    uint32_t apb5_div;          /* Значение делителя частоты для шины APB5, одно из RCC_APB5_DIV* */

    uint32_t sys_clk_src;       /* Системный источник тактирования, одно из RCC_SYS_CLK_SRC* */

    uint32_t xspi1_clk_src;     /* Источник тактирования XSPI1, одно из RCC_XSPI1_CLK_SRC* */
} rcc_config_t;

/* Function prototypes ----------------------------------------------------- */

hal_status_t hal_rcc_init(const rcc_config_t * config);

/* Callback function prototypes -------------------------------------------- */

void hal_rcc_hserdy_timeout_callback(void);

void hal_rcc_lserdy_timeout_callback(void);

/* ------------------------------------------------------------------------- */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* STM32H7RSXX_HAL_RCC_H */
