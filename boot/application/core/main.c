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

/* Constants --------------------------------------------------------------- */

#define HSI_CLK_HZ  (64000000UL)

/* Function prototypes ----------------------------------------------------- */

static void system_init(void);

static void app_main(void);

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
    while (true) { }
}
/* ------------------------------------------------------------------------- */

static void system_init(void)
{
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
