/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

/* Includes ---------------------------------------------------------------- */

#include "main.h"
#include "systick.h"
#include "pwr.h"
#include "flash.h"
#include "rcc.h"
#include "gpio.h"
#include "xspim.h"
#include "xspi.h"
#include "w25q.h"

/* Constants --------------------------------------------------------------- */

#define HSI_CLK_HZ  (64000000UL)

#define APP_ADDR    (0x90000000UL)

/* Function prototypes ----------------------------------------------------- */

static void system_init(void);

static void app_main(void);

static void jump_app(void);

/* Code -------------------------------------------------------------------- */

int main(void)
{
    system_init();
    app_main();

    return 0U;
}
/* ------------------------------------------------------------------------- */

void error(void)
{
    __disable_irq();

    while (true) { }
}
/* ------------------------------------------------------------------------- */

static void app_main(void)
{
    /* Инициализация W25Q */
    if (w25q_init() != HAL_OK) {
        error();
    }

    /* Настройка режима Memory Mapped для W25Q */
    if (w25q_setup_memory_mapped_mode() != HAL_OK) {
        error();
    }

    /* Передача управления приложению */
    jump_app();
}
/* ------------------------------------------------------------------------- */

static void system_init(void)
{
    __enable_irq();

    systick_init(HSI_CLK_HZ);
    pwr_init();
    flash_init();
    rcc_init();
    systick_init(RCC_SYS_CLK_HZ);
    gpio_init();
    xspim_init();
    xspi_init();
}
/* ------------------------------------------------------------------------- */

static void jump_app(void)
{
    /* Запрет прерываний (приложение должно будет после перехода включить прерывания) */
    __disable_irq();

    /* Синхронизация */
    __DSB();
    __ISB();

    /* Определение указателя reset_handler приложения */
    typedef void (*ptr_func)(void);

    ptr_func app = (ptr_func)(*(volatile uint32_t *)(APP_ADDR + sizeof(uint32_t)));

    /* Переключение MSP на стек приложения */
    __set_MSP(*(volatile uint32_t *)(APP_ADDR));

    /* Переход в приложение */
    app();

    while (true) { }
}
/* ------------------------------------------------------------------------- */
