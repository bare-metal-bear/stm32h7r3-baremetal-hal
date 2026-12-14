/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

#ifndef W25Q_H
#define W25Q_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Includes ---------------------------------------------------------------- */

#include "xspi.h"

/* Constants --------------------------------------------------------------- */

#define W25Q_MFR_ID                 (0xEFU)

#define W25Q16_JEDEC_ID             (0x4015U)
#define W25Q32_JEDEC_ID             (0x4016U)
#define W25Q64_JEDEC_ID             (0x4017U)

#define W25Q_WRITE_ENABLE           (0x06U)
#define W25Q_WRITE_ENABLE_VSR       (0x50U)
#define W25Q_WRITE_DISABLE          (0x04U)
#define W25Q_READ_SR1               (0x05U)
#define W25Q_READ_SR2               (0x35U)
#define W25Q_READ_SR3               (0x15U)
#define W25Q_WRITE_SR1              (0x01U)
#define W25Q_WRITE_SR2              (0x31U)
#define W25Q_WRITE_SR3              (0x11U)
#define W25Q_READ_DATA              (0x03U)
#define W25Q_FAST_READ              (0x0BU)
#define W25Q_FAST_READ_DOUT         (0x3BU)
#define W25Q_FAST_READ_QOUT         (0x6BU)
#define W25Q_FAST_READ_DIO          (0xBBU)
#define W25Q_FAST_READ_QIO          (0xEBU)
#define W25Q_PAGE_PROGRAM           (0x02U)
#define W25Q_QUAD_PAGE_PROGRAM      (0x32U)
#define W25Q_SECTOR_ERASE           (0x20U)
#define W25Q_BLOCK_ERASE            (0xD8U)
#define W25Q_CHIP_ERASE             (0xC7U)
#define W25Q_READ_MFR_DEVICE_ID     (0x90U)
#define W25Q_READ_MFR_DEVICE_ID_DIO (0x92U)
#define W25Q_READ_MFR_DEVICE_ID_QIO (0x94U)
#define W25Q_READ_UNIQUE_ID         (0x4BU)
#define W25Q_READ_JEDEC_ID          (0x9FU)

#define W25Q_PAGE_SIZE              (0x100U)
#define W25Q_SECTOR_SIZE            (0x1000U)
#define W25Q_BLOCK_SIZE             (0x10000U)

/* Types ------------------------------------------------------------------- */

/* Cтруктура данных W25Q */
typedef struct {
    xspi_handle_t * xspi;       /* Указатель на структуру обработчика XSPI */
} w25q_t;

/* Variables --------------------------------------------------------------- */

extern w25q_t w25q;

/* Function prototypes ----------------------------------------------------- */

hal_status_t w25q_init(void);

hal_status_t w25q_setup_memory_mapped_mode(void);

/* ------------------------------------------------------------------------- */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* W25Q_H */
