/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

/* Includes ---------------------------------------------------------------- */

#include "main.h"
#include "systick.h"
#include "FreeRTOS.h"
#include "task.h"

/* Code -------------------------------------------------------------------- */

void hal_systick_period_elapsed_callback(void)
{
    if (xTaskGetSchedulerState() != taskSCHEDULER_NOT_STARTED) {
        xPortSysTickHandler();
    }
}
/* ------------------------------------------------------------------------- */
