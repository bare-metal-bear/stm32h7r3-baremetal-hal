/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

/* Includes ---------------------------------------------------------------- */

#include "main.h"
#include "gpio.h"

/* Function prototypes ----------------------------------------------------- */

static void gpio_qspi_init(void);

/* Code -------------------------------------------------------------------- */

/* Инициализация GPIO */
void gpio_init(void)
{
    HAL_GPIOA_CLK_ENABLE();
    HAL_GPIOO_CLK_ENABLE();
    HAL_GPIOP_CLK_ENABLE();

    gpio_qspi_init();
}
/* ------------------------------------------------------------------------- */

/* Инициализация GPIO QSPI */
static void gpio_qspi_init(void)
{
    gpio_config_t gpio_config = {
        .mode = GPIO_MODE_AF,
        .otype = GPIO_OTYPE_PUSH_PULL,
        .ospeed = GPIO_OSPEED_VERY_HIGH,
        .pupd = GPIO_PUPD_NO_PULL,
        .af = 9U
    };

    gpio_handle_t gpio_qspi_ncs = {
        .instance = GPIOO,
        .pin = GPIO_PIN_0
    };

    gpio_handle_t gpio_qspi_clk = {
        .instance = GPIOO,
        .pin = GPIO_PIN_4
    };

    gpio_handle_t gpio_qspi_io0 = {
        .instance = GPIOP,
        .pin = GPIO_PIN_0
    };

    gpio_handle_t gpio_qspi_io1 = {
        .instance = GPIOP,
        .pin = GPIO_PIN_1
    };

    gpio_handle_t gpio_qspi_io2 = {
        .instance = GPIOP,
        .pin = GPIO_PIN_2
    };

    gpio_handle_t gpio_qspi_io3 = {
        .instance = GPIOP,
        .pin = GPIO_PIN_3
    };

    if (hal_gpio_init(&gpio_qspi_ncs, &gpio_config) != HAL_OK) {
        error();
    }

    if (hal_gpio_init(&gpio_qspi_clk, &gpio_config) != HAL_OK) {
        error();
    }

    if (hal_gpio_init(&gpio_qspi_io0, &gpio_config) != HAL_OK) {
        error();
    }

    if (hal_gpio_init(&gpio_qspi_io1, &gpio_config) != HAL_OK) {
        error();
    }

    if (hal_gpio_init(&gpio_qspi_io2, &gpio_config) != HAL_OK) {
        error();
    }

    if (hal_gpio_init(&gpio_qspi_io3, &gpio_config) != HAL_OK) {
        error();
    }
}
/* ------------------------------------------------------------------------- */
