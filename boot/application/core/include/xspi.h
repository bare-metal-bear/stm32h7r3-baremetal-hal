/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

#ifndef XSPI_H
#define XSPI_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Includes ---------------------------------------------------------------- */

#include "stm32h7rsxx_hal_xspi.h"

/* Variables --------------------------------------------------------------- */

extern xspi_handle_t xspi1;

/* Function prototypes ----------------------------------------------------- */

void xspi_init(void);

/* ------------------------------------------------------------------------- */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* XSPI_H */
