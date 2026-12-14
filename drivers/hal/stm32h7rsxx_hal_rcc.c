/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

/* Includes ---------------------------------------------------------------- */

#include "stm32h7rsxx_hal_rcc.h"
#include "stm32h7rsxx_hal_systick.h"

/* Macros ------------------------------------------------------------------ */

/* Проверка диапазона */
#define HAL_RCC_IS_IN_RANGE(value, min, max) \
    (((value) >= (min)) && ((value) <= (max)))

/* Значение PLL DIVM1 регистра PLLCKSELR (с проверкой диапазона) */
#define HAL_RCC_PLLCKSELR_DIVM1(div) \
    ((HAL_RCC_IS_IN_RANGE(div, 0U, 63U)) ? \
     ((div) << RCC_PLLCKSELR_DIVM1_Pos) : 0U)

/* Значение PLL DIVM2 регистра PLLCKSELR (с проверкой диапазона) */
#define HAL_RCC_PLLCKSELR_DIVM2(div) \
    ((HAL_RCC_IS_IN_RANGE(div, 0U, 63U)) ? \
     ((div) << RCC_PLLCKSELR_DIVM2_Pos) : 0U)

/* Значение PLL DIVM3 регистра PLLCKSELR (с проверкой диапазона) */
#define HAL_RCC_PLLCKSELR_DIVM3(div) \
    ((HAL_RCC_IS_IN_RANGE(div, 0U, 63U)) ? \
     ((div) << RCC_PLLCKSELR_DIVM3_Pos) : 0U)

/* Constants --------------------------------------------------------------- */

/* Таймаут ожидания готовности HSE/LSE, мс */
#define RCC_HSE_RDY_TIMEOUT_MS      (100U)
#define RCC_LSE_RDY_TIMEOUT_MS      (5000U)

/* Таймаут ожидания готовности PLL, мс */
#define RCC_PLL_RDY_TIMEOUT_MS      (10U)

/* Таймаут ожидания готовности системных часов, мс */
#define RCC_SYS_CLK_RDY_TIMEOUT_MS  (10U)

/* Code -------------------------------------------------------------------- */

/*
 * Инициализация RCC
 *
 * Параметры: config - указатель на конфигурационную структуру RCC
 *
 * Возвращает: статус выполнения операции
 */
hal_status_t hal_rcc_init(const rcc_config_t * config)
{
    uint32_t tick_start;
    uint32_t tick_current;

    /* Проверка входных параметров */
    assert(config != NULL);
    if (config == NULL) {
        return HAL_ERROR;
    }

    /* HSE ----------------------------------------------------------------- */

    /* Сброс состояния HSE и CSS */
    RCC->CR &= ~(RCC_CR_HSEON_Msk | RCC_CR_HSECSSON_Msk);

    /* Включение HSE, HSE CSS */
    if (config->hse_en == RCC_HSE_ENABLE) {
        RCC->CR |= config->hse_en;

        /* Ожидание готовности */
        tick_start = hal_systick_get_ticks();
        while ((RCC->CR & RCC_CR_HSERDY_Msk) == 0U) {
            tick_current = hal_systick_get_ticks();
            if ((tick_current - tick_start) >= RCC_HSE_RDY_TIMEOUT_MS) {
                hal_rcc_hserdy_timeout_callback();
                return HAL_TIMEOUT;
            }
        }

        /* Установка состояния CSS */
        RCC->CR |= config->hse_css_en;
    }

    /* LSE ----------------------------------------------------------------- */

    /* Сброс состояния LSE и CSS */
    RCC->BDCR &= ~(RCC_BDCR_LSEON_Msk | RCC_BDCR_LSECSSON_Msk);

    /* Включение LSE, LSE CSS */
    if (config->lse_en == RCC_LSE_ENABLE) {
        RCC->BDCR |= config->lse_en;

        /* Ожидание готовности */
        tick_start = hal_systick_get_ticks();
        while ((RCC->BDCR & RCC_BDCR_LSERDY_Msk) == 0U) {
            tick_current = hal_systick_get_ticks();
            if ((tick_current - tick_start) >= RCC_LSE_RDY_TIMEOUT_MS) {
                hal_rcc_lserdy_timeout_callback();
                return HAL_TIMEOUT;
            }
        }

        /* Установка состояния CSS */
        RCC->BDCR |= config->lse_css_en;
    }

    /* PLL ----------------------------------------------------------------- */

    /* Сброс состояний PLLs */
    RCC->CR &= ~(RCC_CR_PLL1ON_Msk | RCC_CR_PLL2ON_Msk | RCC_CR_PLL3ON_Msk);

    /* Проверка соответствия источника тактирования PLL и состояния HSE */
    if (config->pll_clk_src == RCC_PLL_CLK_SRC_HSE) {
        assert(config->hse_en == RCC_HSE_ENABLE);
        if (config->hse_en != RCC_HSE_ENABLE) {
            return HAL_ERROR;
        }
    }

    /* Настройка источника тактирования, значения делителей PLL DIVM1..3 */
    RCC->PLLCKSELR = config->pll_clk_src                        |
                     HAL_RCC_PLLCKSELR_DIVM1(config->pll_divm1) |
                     HAL_RCC_PLLCKSELR_DIVM2(config->pll_divm2) |
                     HAL_RCC_PLLCKSELR_DIVM2(config->pll_divm3);

    /* Настройка диапазонов VCO и RGE, отключение делителей PLL */
    RCC->PLLCFGR = config->pll1.vco |
                   config->pll1.rge |
                   config->pll2.vco |
                   config->pll2.rge |
                   config->pll3.vco |
                   config->pll3.rge;

    /* PLL1 ---------------------------------------------------------------- */

    /* Сброс PLL1DIVR1 и PLL1DIVR2 */
    RCC->PLL1DIVR1 = 0U;
    RCC->PLL1DIVR2 = 0U;

    /* DIVN */
    if (config->pll1.divn < 8U || config->pll1.divn > 420U) {
        /* Установка значения DIVN по умолчанию */
        RCC->PLL1DIVR1 |= 0x80U;
    } else {
        /* Установка значения DIVN */
        RCC->PLL1DIVR1 |= ((config->pll1.divn - 1U) << RCC_PLL1DIVR1_DIVN_Pos);
    }

    /* DIVP */
    if (config->pll1.divp == 0U || config->pll1.divp == 3U || config->pll1.divp > 128U) {
        /* Установка значения DIVP по умолчанию */
        RCC->PLL1DIVR1 |= 0x200U;
    } else {
        /* Установка значения DIVP */
        RCC->PLL1DIVR1 |= ((config->pll1.divp - 1U) << RCC_PLL1DIVR1_DIVP_Pos);

        /* Включение DIVP */
        RCC->PLLCFGR |= RCC_PLLCFGR_PLL1PEN_Msk;
    }

    /* DIVQ */
    if (config->pll1.divq == 0U || config->pll1.divq > 128U) {
        /* Установка значения DIVQ по умолчанию */
        RCC->PLL1DIVR1 |= 0x10000U;
    } else {
        /* Установка значения DIVQ */
        RCC->PLL1DIVR1 |= ((config->pll1.divq - 1U) << RCC_PLL1DIVR1_DIVQ_Pos);

        /* Включение DIVQ */
        RCC->PLLCFGR |= RCC_PLLCFGR_PLL1QEN_Msk;
    }

    /* DIVS */
    if (config->pll1.divs == 0U || config->pll1.divs > 8U) {
        /* Установка значения DIVS по умолчанию */
        RCC->PLL1DIVR2 |= 0x1U;
    } else {
        /* Установка значения DIVS */
        RCC->PLL1DIVR2 |= ((config->pll1.divs - 1U) << RCC_PLL1DIVR2_DIVS_Pos);

        /* Включение DIVS */
        RCC->PLLCFGR |= RCC_PLLCFGR_PLL1SEN_Msk;
    }

    /* Установка значения и включение дробной части коэффициента умножения для VCO */
    RCC->PLL1FRACR = (config->pll1.fracn << RCC_PLL1FRACR_FRACN_Pos);

    /* Включение дробной части коэффициента умножения для VCO */
    if (config->pll1.fracn != 0U) {
        RCC->PLLCFGR |= RCC_PLLCFGR_PLL1FRACEN_Msk;
    }

    /* Небольшая задержка после включения */
    hal_systick_delay(1U);

    /* Включение PLL1 */
    if (config->pll1.en == RCC_PLL1_ENABLE) {
        RCC->CR |= config->pll1.en;

        /* Ожидание готовности */
        tick_start = hal_systick_get_ticks();
        while ((RCC->CR & RCC_CR_PLL1RDY_Msk) == 0U) {
            tick_current = hal_systick_get_ticks();
            if ((tick_current - tick_start) >= RCC_PLL_RDY_TIMEOUT_MS) {
                return HAL_TIMEOUT;
            }
        }
    }

    /* PLL2 ---------------------------------------------------------------- */

    /* Сброс PLL2DIVR1 и PLL2DIVR2 */
    RCC->PLL2DIVR1 = 0U;
    RCC->PLL2DIVR2 = 0U;

    /* DIVN */
    if (config->pll2.divn < 8U || config->pll2.divn > 420U) {
        /* Установка значения DIVN по умолчанию */
        RCC->PLL2DIVR1 |= 0x80U;
    } else {
        /* Установка значения DIVN */
        RCC->PLL2DIVR1 |= ((config->pll2.divn - 1U) << RCC_PLL2DIVR1_DIVN_Pos);
    }

    /* DIVP */
    if (config->pll2.divp == 0U || config->pll2.divp > 128U) {
        /* Установка значения DIVP по умолчанию */
        RCC->PLL2DIVR1 |= 0x200U;
    } else {
        /* Установка значения DIVP */
        RCC->PLL2DIVR1 |= ((config->pll2.divp - 1U) << RCC_PLL2DIVR1_DIVP_Pos);

        /* Включение DIVP */
        RCC->PLLCFGR |= RCC_PLLCFGR_PLL2PEN_Msk;
    }

    /* DIVQ */
    if (config->pll2.divq == 0U || config->pll2.divq > 128U) {
        /* Установка значения DIVQ по умолчанию */
        RCC->PLL2DIVR1 |= 0x10000U;
    } else {
        /* Установка значения DIVQ */
        RCC->PLL2DIVR1 |= ((config->pll2.divq - 1U) << RCC_PLL2DIVR1_DIVQ_Pos);

        /* Включение DIVQ */
        RCC->PLLCFGR |= RCC_PLLCFGR_PLL2QEN_Msk;
    }

    /* DIVR */
    if (config->pll2.divr == 0U || config->pll2.divr > 128U) {
        /* Установка значения DIVR по умолчанию */
        RCC->PLL2DIVR1 |= 0x1000000U;
    } else {
        /* Установка значения DIVR */
        RCC->PLL2DIVR1 |= ((config->pll2.divr - 1U) << RCC_PLL2DIVR1_DIVR_Pos);

        /* Включение DIVR */
        RCC->PLLCFGR |= RCC_PLLCFGR_PLL2REN_Msk;
    }

    /* DIVS */
    if (config->pll2.divs == 0U || config->pll2.divs > 8U) {
        /* Установка значения DIVS по умолчанию */
        RCC->PLL2DIVR2 |= 0x1U;
    } else {
        /* Установка значения DIVS */
        RCC->PLL2DIVR2 |= ((config->pll2.divs - 1U) << RCC_PLL2DIVR2_DIVS_Pos);

        /* Включение DIVS */
        RCC->PLLCFGR |= RCC_PLLCFGR_PLL2SEN_Msk;
    }

    /* DIVT */
    if (config->pll2.divt == 0U || config->pll2.divt > 8U) {
        /* Установка значения DIVT по умолчанию */
        RCC->PLL2DIVR2 |= 0x100U;
    } else {
        /* Установка значения DIVT */
        RCC->PLL2DIVR2 |= ((config->pll2.divt - 1U) << RCC_PLL2DIVR2_DIVT_Pos);

        /* Включение DIVT */
        RCC->PLLCFGR |= RCC_PLLCFGR_PLL2TEN_Msk;
    }

    /* Установка значения и включение дробной части коэффициента умножения для VCO */
    RCC->PLL2FRACR = (config->pll2.fracn << RCC_PLL2FRACR_FRACN_Pos);

    /* Включение дробной части коэффициента умножения для VCO */
    if (config->pll2.fracn != 0U) {
        RCC->PLLCFGR |= RCC_PLLCFGR_PLL2FRACEN_Msk;
    }

    /* Небольшая задержка после включения */
    hal_systick_delay(1U);

    /* Включение PLL2 */
    if (config->pll2.en == RCC_PLL2_ENABLE) {
        RCC->CR |= config->pll2.en;

        /* Ожидание готовности */
        tick_start = hal_systick_get_ticks();
        while ((RCC->CR & RCC_CR_PLL2RDY_Msk) == 0U) {
            tick_current = hal_systick_get_ticks();
            if ((tick_current - tick_start) >= RCC_PLL_RDY_TIMEOUT_MS) {
                return HAL_TIMEOUT;
            }
        }
    }

    /* PLL3 ---------------------------------------------------------------- */

    /* Сброс PLL3DIVR1 и PLL3DIVR2 */
    RCC->PLL3DIVR1 = 0U;
    RCC->PLL3DIVR2 = 0U;

    /* DIVN */
    if (config->pll3.divn < 8U || config->pll3.divn > 420U) {
        /* Установка значения DIVN по умолчанию */
        RCC->PLL3DIVR1 |= 0x80U;
    } else {
        /* Установка значения DIVN */
        RCC->PLL3DIVR1 |= ((config->pll3.divn - 1U) << RCC_PLL3DIVR1_DIVN_Pos);
    }

    /* DIVP */
    if (config->pll3.divp == 0U || config->pll3.divp > 128U) {
        /* Установка значения DIVP по умолчанию */
        RCC->PLL3DIVR1 |= 0x200U;
    } else {
        /* Установка значения DIVP */
        RCC->PLL3DIVR1 |= ((config->pll3.divp - 1U) << RCC_PLL3DIVR1_DIVP_Pos);

        /* Включение DIVP */
        RCC->PLLCFGR |= RCC_PLLCFGR_PLL3PEN_Msk;
    }

    /* DIVQ */
    if (config->pll3.divq == 0U || config->pll3.divq > 128U) {
        /* Установка значения DIVQ по умолчанию */
        RCC->PLL3DIVR1 |= 0x10000U;
    } else {
        /* Установка значения DIVQ */
        RCC->PLL3DIVR1 |= ((config->pll3.divq - 1U) << RCC_PLL3DIVR1_DIVQ_Pos);

        /* Включение DIVQ */
        RCC->PLLCFGR |= RCC_PLLCFGR_PLL3QEN_Msk;
    }

    /* DIVR */
    if (config->pll3.divr == 0U || config->pll3.divr > 128U) {
        /* Установка значения DIVR по умолчанию */
        RCC->PLL3DIVR1 |= 0x1000000U;
    } else {
        /* Установка значения DIVR */
        RCC->PLL3DIVR1 |= ((config->pll3.divr - 1U) << RCC_PLL3DIVR1_DIVR_Pos);

        /* Включение DIVR */
        RCC->PLLCFGR |= RCC_PLLCFGR_PLL3REN_Msk;
    }

    /* DIVS */
    if (config->pll3.divs == 0U || config->pll3.divs > 8U) {
        /* Установка значения DIVS по умолчанию */
        RCC->PLL3DIVR2 |= 0x1U;
    } else {
        /* Установка значения DIVS */
        RCC->PLL3DIVR2 |= ((config->pll3.divs - 1U) << RCC_PLL3DIVR2_DIVS_Pos);

        /* Включение DIVS */
        RCC->PLLCFGR |= RCC_PLLCFGR_PLL3SEN_Msk;
    }

    /* Установка значения и включение дробной части коэффициента умножения для VCO */
    RCC->PLL3FRACR = (config->pll3.fracn << RCC_PLL3FRACR_FRACN_Pos);

    /* Включение дробной части коэффициента умножения для VCO */
    if (config->pll3.fracn != 0U) {
        RCC->PLLCFGR |= RCC_PLLCFGR_PLL3FRACEN_Msk;
    }

    /* Небольшая задержка после включения */
    hal_systick_delay(1U);

    /* Включение PLL3 */
    if (config->pll3.en == RCC_PLL3_ENABLE) {
        RCC->CR |= config->pll3.en;

        /* Ожидание готовности */
        tick_start = hal_systick_get_ticks();
        while ((RCC->CR & RCC_CR_PLL3RDY_Msk) == 0U) {
            tick_current = hal_systick_get_ticks();
            if ((tick_current - tick_start) >= RCC_PLL_RDY_TIMEOUT_MS) {
                return HAL_TIMEOUT;
            }
        }
    }

    /* BUS ----------------------------------------------------------------- */

    /* Установка значения делителя ядра CPU */
    RCC->CDCFGR = config->cpu_div;

    /* Установка значения делителя шины AHB */
    RCC->BMCFGR = config->ahb_div;

    /* Установка значения делителя шины APB1, APB2, APB4, APB5 */
    RCC->APBCFGR = config->apb1_div |
                   config->apb2_div |
                   config->apb4_div |
                   config->apb5_div;

    /* SYSTEM -------------------------------------------------------------- */

    /* Проверка соответствия системного источника тактирования и состояния HSE/PLL */
    if (config->sys_clk_src == RCC_SYS_CLK_SRC_HSI) {
        /* HSI включен по умолчанию */
    } else if (config->sys_clk_src == RCC_SYS_CLK_SRC_HSE) {
        assert(config->hse_en == RCC_HSE_ENABLE);
        if (config->hse_en != RCC_HSE_ENABLE) {
            return HAL_ERROR;
        }
    } else if (config->sys_clk_src == RCC_SYS_CLK_SRC_PLL1P) {
        assert(config->pll1.en == RCC_PLL1_ENABLE);
        if (config->pll1.en != RCC_PLL1_ENABLE) {
            return HAL_ERROR;
        }
    } else {
        /* Неизвестный источник тактирования */
        return HAL_ERROR;
    }

    /* Настройка системного источника тактирования */
    RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_SW_Msk) | config->sys_clk_src;

    /* Ожидание готовности системного источника тактирования */
    tick_start = hal_systick_get_ticks();
    while (((RCC->CFGR & RCC_CFGR_SWS_Msk) >> RCC_CFGR_SWS_Pos) != config->sys_clk_src) {
        tick_current = hal_systick_get_ticks();
        if ((tick_current - tick_start) >= RCC_SYS_CLK_RDY_TIMEOUT_MS) {
            return HAL_TIMEOUT;
        }
    }

    /* Настройка источника тактирования XSPI2 */
    RCC->CCIPR1 = (RCC->CCIPR1 & ~RCC_CCIPR1_XSPI1SEL_Msk) | config->xspi1_clk_src;

    return HAL_OK;
}
/* ------------------------------------------------------------------------- */

__attribute__((weak))
void hal_rcc_hserdy_timeout_callback(void) { }
/* ------------------------------------------------------------------------- */

__attribute__((weak))
void hal_rcc_lserdy_timeout_callback(void) { }
/* ------------------------------------------------------------------------- */
