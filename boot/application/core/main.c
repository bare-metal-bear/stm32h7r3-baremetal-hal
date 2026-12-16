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

static void mpu_init(void);

static void cahce_init(void);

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

    mpu_init();
    cahce_init();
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

static void mpu_init(void)
{
    mpu_region_config_t region_config = {0U};

    /* Выключение MPU */
    hal_mpu_disable();

    /* AXISRAM */
    region_config.enable = MPU_REGION_ENABLE;
    region_config.number = MPU_REGION_NUMBER_0;
    region_config.base_address = 0x24010000UL;
    region_config.size = MPU_REGION_SIZE_512KB;
    region_config.subregion_disable = 0x00U;
    region_config.type_extension_level = MPU_TEX_LEVEL_1;
    region_config.access_permission = MPU_REGION_FULL_ACCESS;
    region_config.execute_enable = MPU_REGION_EXECUTE_ENABLE;
    region_config.is_shareable = MPU_REGION_NOT_SHAREABLE;
    region_config.is_cacheable = MPU_REGION_CACHEABLE;
    region_config.is_bufferable = MPU_REGION_BUFFERABLE;

    hal_mpu_region_init(&region_config);

    /* XSPI1 */
    region_config.enable = MPU_REGION_ENABLE;
    region_config.number = MPU_REGION_NUMBER_1;
    region_config.base_address = 0x90000000UL;
    region_config.size = MPU_REGION_SIZE_8MB;
    region_config.subregion_disable = 0x00U;
    region_config.type_extension_level = MPU_TEX_LEVEL_0;
    region_config.access_permission = MPU_REGION_FULL_ACCESS;
    region_config.execute_enable = MPU_REGION_EXECUTE_ENABLE;
    region_config.is_shareable = MPU_REGION_NOT_SHAREABLE;
    region_config.is_cacheable = MPU_REGION_CACHEABLE;
    region_config.is_bufferable = MPU_REGION_NOT_BUFFERABLE;

    hal_mpu_region_init(&region_config);

    /* Включение MPU */
    hal_mpu_enable(MPU_PRIVILEGED_DEFAULT);
}
/* ------------------------------------------------------------------------- */

static void cahce_init(void)
{
    SCB_InvalidateICache();
    SCB_InvalidateDCache();

    SCB_EnableICache();
    SCB_EnableDCache();
}
/* ------------------------------------------------------------------------- */

static void jump_app(void)
{
    /* Запрет прерываний (приложение должно будет после перехода включить прерывания) */
    __disable_irq();

    /* Очистка и инвалидация кэша */
    SCB_CleanInvalidateDCache();
    SCB_InvalidateICache();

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
