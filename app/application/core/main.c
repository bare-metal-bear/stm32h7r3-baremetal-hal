/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

/* Includes ---------------------------------------------------------------- */

#include "main.h"
#include "systick.h"
#include "FreeRTOS.h"
#include "task.h"

/* Constants --------------------------------------------------------------- */

#define SYSTEM_CLOCK    (600000000UL)

/* Function prototypes ----------------------------------------------------- */

static void system_init(void);

static void app_main(void * argv);

/* Code -------------------------------------------------------------------- */

int main(void)
{
    system_init();

    if (xTaskCreate(app_main,
                   "app_main",
                    256U,
                    NULL,
                    tskIDLE_PRIORITY + 1U,
                    NULL) != pdPASS) {
        error();
    }

    vTaskStartScheduler();
}
/* ------------------------------------------------------------------------- */

void error(void)
{
    __disable_irq();

    while (true) { }
}
/* ------------------------------------------------------------------------- */

static void app_main(void * argv)
{
    static const TickType_t frequency = pdMS_TO_TICKS(10U);

    TickType_t last_wake_time = xTaskGetTickCount();

    while (true) {
        vTaskDelayUntil(&last_wake_time, frequency);
    }

    vTaskDelete(NULL);
}
/* ------------------------------------------------------------------------- */

static void system_init(void)
{
    systick_init(SYSTEM_CLOCK);
}
/* ------------------------------------------------------------------------- */
