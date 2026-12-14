/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

/* Includes ---------------------------------------------------------------- */

#include "FreeRTOS.h"
#include "task.h"

/* Variables --------------------------------------------------------------- */

#if defined(DEBUG)

/* Счетчик вызовов Idle Hook */
static uint32_t appl_idle_hook_counter = 0U;

/* Текущий размер свободной кучи, байт */
static size_t free_heap_size = 0U;

/* Минимум свободной кучи за все время, байт */
static size_t minimum_ever_free_heap_size = 0U;

#endif /* DEBUG */

/* Code -------------------------------------------------------------------- */

void vApplicationIdleHook(void)
{
#if defined(DEBUG)

    appl_idle_hook_counter++;
    free_heap_size = xPortGetFreeHeapSize();
    minimum_ever_free_heap_size = xPortGetMinimumEverFreeHeapSize();

#endif /* DEBUG */
}
/* ------------------------------------------------------------------------- */
