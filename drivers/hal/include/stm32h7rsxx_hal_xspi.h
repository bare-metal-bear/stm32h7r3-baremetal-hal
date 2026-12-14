/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

#ifndef STM32H7RSXX_HAL_XSPI_H
#define STM32H7RSXX_HAL_XSPI_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Includes ---------------------------------------------------------------- */

#include "stm32h7rsxx_hal_def.h"

/* Macros ------------------------------------------------------------------ */

/* Включение тактирования XSPI1 */
#define HAL_XSPI1_CLK_ENABLE() \
    do { RCC->AHB5ENR |= RCC_AHB5ENR_XSPI1EN_Msk; } while (0)

/* Включение тактирования XSPI2 */
#define HAL_XSPI2_CLK_ENABLE() \
    do { RCC->AHB5ENR |= RCC_AHB5ENR_XSPI2EN_Msk; } while (0)

/* Включение защиты тактирования XSPI */
#define HAL_XSPI_CLK_PROTECT_ENABLE() \
    do { RCC->CKPROTR |= RCC_CKPROTR_XSPICKP_Msk; } while (0)

/* Constants --------------------------------------------------------------- */

/* Режим работы XSPI */
#define XSPI_MODE0                          (0x00000000UL)
#define XSPI_MODE3                          (0x00000001UL)

/* Тип внешней памяти, подключенной к XSPI */
#define XSPI_MEMORY_TYPE_MICRON             (0x00000000UL)
#define XSPI_MEMORY_TYPE_MACRONIX           (0x01000000UL)
#define XSPI_MEMORY_TYPE_STANDARD           (0x02000000UL)

/* Размер внешней памяти, подключенной к XSPI */
#define XSPI_MEMORY_SIZE_16B                (0x00000000UL)
#define XSPI_MEMORY_SIZE_32B                (0x00010000UL)
#define XSPI_MEMORY_SIZE_64B                (0x00020000UL)
#define XSPI_MEMORY_SIZE_128B               (0x00030000UL)
#define XSPI_MEMORY_SIZE_256B               (0x00040000UL)
#define XSPI_MEMORY_SIZE_512B               (0x00050000UL)
#define XSPI_MEMORY_SIZE_1KB                (0x00060000UL)
#define XSPI_MEMORY_SIZE_2KB                (0x00070000UL)
#define XSPI_MEMORY_SIZE_4KB                (0x00080000UL)
#define XSPI_MEMORY_SIZE_8KB                (0x00090000UL)
#define XSPI_MEMORY_SIZE_16KB               (0x000A0000UL)
#define XSPI_MEMORY_SIZE_32KB               (0x000B0000UL)
#define XSPI_MEMORY_SIZE_64KB               (0x000C0000UL)
#define XSPI_MEMORY_SIZE_128KB              (0x000D0000UL)
#define XSPI_MEMORY_SIZE_256KB              (0x000E0000UL)
#define XSPI_MEMORY_SIZE_512KB              (0x000F0000UL)
#define XSPI_MEMORY_SIZE_1MB                (0x00100000UL)
#define XSPI_MEMORY_SIZE_2MB                (0x00110000UL)
#define XSPI_MEMORY_SIZE_4MB                (0x00120000UL)
#define XSPI_MEMORY_SIZE_8MB                (0x00130000UL)
#define XSPI_MEMORY_SIZE_16MB               (0x00140000UL)
#define XSPI_MEMORY_SIZE_32MB               (0x00150000UL)
#define XSPI_MEMORY_SIZE_64MB               (0x00160000UL)
#define XSPI_MEMORY_SIZE_128MB              (0x00170000UL)
#define XSPI_MEMORY_SIZE_256MB              (0x00180000UL)
#define XSPI_MEMORY_SIZE_512MB              (0x00190000UL)
#define XSPI_MEMORY_SIZE_1GB                (0x001A0000UL)
#define XSPI_MEMORY_SIZE_2GB                (0x001B0000UL)
#define XSPI_MEMORY_SIZE_4GB                (0x001C0000UL)
#define XSPI_MEMORY_SIZE_8GB                (0x001D0000UL)
#define XSPI_MEMORY_SIZE_16GB               (0x001E0000UL)
#define XSPI_MEMORY_SIZE_32GB               (0x001F0000UL)

/* Функциональный режим */
#define XSPI_FUNC_MODE_INDIRECT_WRITE       (0x00000000UL)
#define XSPI_FUNC_MODE_INDIRECT_READ        (0x10000000UL)
#define XSPI_FUNC_MODE_AUTO_STATUS_POLL     (0x20000000UL)
#define XSPI_FUNC_MODE_MEMORY_MAPPED        (0x30000000UL)

/* Режим фазы инструкции (количество линий) */
#define XSPI_INSTR_MODE_NONE                (0x00000000UL)
#define XSPI_INSTR_MODE_1LINE               (0x00000001UL)
#define XSPI_INSTR_MODE_2LINES              (0x00000002UL)
#define XSPI_INSTR_MODE_4LINES              (0x00000003UL)
#define XSPI_INSTR_MODE_8LINES              (0x00000004UL)

/* Состояние DTR фазы инструкции */
#define XSPI_INSTR_DTR_DISABLE              (0x00000000UL)
#define XSPI_INSTR_DTR_ENABLE               (0x00000008UL)

/* Размер инструкции в битах */
#define XSPI_INSTR_SIZE_8BIT                (0x00000000UL)
#define XSPI_INSTR_SIZE_16BIT               (0x00000010UL)
#define XSPI_INSTR_SIZE_24BIT               (0x00000020UL)
#define XSPI_INSTR_SIZE_32BIT               (0x00000030UL)

/* Режим фазы адреса (количество линий) */
#define XSPI_ADDR_MODE_NONE                 (0x00000000UL)
#define XSPI_ADDR_MODE_1LINE                (0x00000100UL)
#define XSPI_ADDR_MODE_2LINES               (0x00000200UL)
#define XSPI_ADDR_MODE_4LINES               (0x00000300UL)
#define XSPI_ADDR_MODE_8LINES               (0x00000400UL)

/* Состояние DTR фазы адреса */
#define XSPI_ADDR_DTR_DISABLE               (0x00000000UL)
#define XSPI_ADDR_DTR_ENABLE                (0x00000800UL)

/* Размер адреса в битах */
#define XSPI_ADDR_SIZE_8BIT                 (0x00000000UL)
#define XSPI_ADDR_SIZE_16BIT                (0x00001000UL)
#define XSPI_ADDR_SIZE_24BIT                (0x00002000UL)
#define XSPI_ADDR_SIZE_32BIT                (0x00003000UL)

/* Режим фазы альтернативных данных (количество линий) */
#define XSPI_ALT_BYTE_MODE_NONE             (0x00000000UL)
#define XSPI_ALT_BYTE_MODE_1LINE            (0x00010000UL)
#define XSPI_ALT_BYTE_MODE_2LINES           (0x00020000UL)
#define XSPI_ALT_BYTE_MODE_4LINES           (0x00030000UL)
#define XSPI_ALT_BYTE_MODE_8LINES           (0x00040000UL)

/* Состояние DTR фазы альтернативных данных */
#define XSPI_ALT_BYTE_DTR_DISABLE           (0x00000000UL)
#define XSPI_ALT_BYTE_DTR_ENABLE            (0x00080000UL)

/* Размер альтернативных данных в битах */
#define XSPI_ALT_BYTE_SIZE_8BIT             (0x00000000UL)
#define XSPI_ALT_BYTE_SIZE_16BIT            (0x00100000UL)
#define XSPI_ALT_BYTE_SIZE_24BIT            (0x00200000UL)
#define XSPI_ALT_BYTE_SIZE_32BIT            (0x00300000UL)

/* Режим фазы данных (количество линий) */
#define XSPI_DATA_MODE_NONE                 (0x00000000UL)
#define XSPI_DATA_MODE_1LINE                (0x01000000UL)
#define XSPI_DATA_MODE_2LINES               (0x02000000UL)
#define XSPI_DATA_MODE_4LINES               (0x03000000UL)
#define XSPI_DATA_MODE_8LINES               (0x04000000UL)
#define XSPI_DATA_MODE_16LINES              (0x05000000UL)

/* Состояние DTR фазы данных */
#define XSPI_DATA_DTR_DISABLE               (0x00000000UL)
#define XSPI_DATA_DTR_ENABLE                (0x08000000UL)

/* Состояние DQS */
#define XSPI_DQS_DISABLE                    (0x00000000UL)
#define XSPI_DQS_ENABLE                     (0x20000000UL)

/* Состояние задержки на четверть такта/периода */
#define XSPI_DHQC_DISABLE                   (0x00000000UL)
#define XSPI_DHQC_ENABLE                    (0x10000000UL)

/* Types ------------------------------------------------------------------- */

/* Структура регистров XSPI */
typedef XSPI_TypeDef xspi_t;


/* Конфигурационная структура XSPI */
typedef struct {
    uint32_t mode;              /* Режим работы, одно из XSPI_MODE* */

    uint32_t prescaler;         /* Делитель часов, диапазон значений: 1-256 */

    uint32_t memory_type;       /* Тип внешней памяти, одно из XSPI_MEMORY_TYPE* */

    uint32_t memory_size;       /* Размер внешней памяти, одно из XSPI_MEMORY_SIZE* */

    uint32_t cs_high_time;      /* Длительность сигнала выбора, диапазон значение: 1-64 */

    uint32_t fifo_threshold;    /* Порог заполнения буфера FIFO, диапазон значений: 1-32 */
} xspi_config_t;


/* Структура параметров команды XSPI */
typedef struct {
    uint32_t func_mode;             /* Функциональный режим, одно из XSPI_FUNC_MODE* */

    uint32_t instr_mode;            /* Режим фазы инструкции, одно из XSPI_INSTR_MODE* */

    uint32_t instr_size;            /* Размер инструкции, одно из XSPI_INSTR_SIZE* */

    uint32_t instr_dtr_en;          /* Состояние DTR фазы инструкции, одно из XSPI_INSTR_DTR* */

    uint32_t instr;                 /* Код инструкции */

    uint32_t addr_mode;             /* Режим фазы адреса, одно из XSPI_ADDR_MODE* */

    uint32_t addr_size;             /* Размер адреса, одно из XSPI_ADDR_SIZE* */

    uint32_t addr_dtr_en;           /* Состояние DTR фазы адреса, одно из XSPI_ADDR_DTR* */

    uint32_t addr;                  /* Адресное значение */

    uint32_t alt_byte_mode;         /* Режим фазы альтернативных данных, одно из XSPI_ALT_BYTE_MODE* */

    uint32_t alt_byte_size;         /* Размер альтернативных данных, одно из XSPI_ALT_BYTE_SIZE* */

    uint32_t alt_byte_dtr_en;       /* Состояние DTR фазы альтернативных данных, одно из XSPI_ALT_BYTE_DTR* */

    uint32_t alt_byte;              /* Альтернативные данные */

    uint32_t data_mode;             /* Режим фазы данных, одно из XSPI_DATA_MODE* */

    uint32_t data_size;             /* Размер данных, байт */

    uint32_t data_dtr_en;           /* Состояние DTR фазы данных, одно из XSPI_DATA_DTR* */

    void * data;                    /* Указатель на буфер данных */

    uint32_t dqs_en;                /* Состояние DQS, одно из XSPI_DQS* */

    uint32_t dummy_cycles;          /* Количество фиктивных тактов, диапазон значений: 0-31 */

    uint32_t dhqc_en;               /* Состояние задержки на четверть такта/периода, одно из XSPI_DHQC* */
} xspi_command_t;


/* Структура обработчика XSPI */
typedef struct {
    xspi_t * instance;      /* Указатель на структуру XSPI */
} xspi_handle_t;

/* Function prototypes ----------------------------------------------------- */

hal_status_t hal_xspi_init(xspi_handle_t * handle, const xspi_config_t * config);

hal_status_t hal_xspi_execute_command(xspi_handle_t * handle, const xspi_command_t * command, uint32_t timeout_ms);

hal_status_t hal_xspi_setup_memory_mapped_mode(xspi_handle_t * handle, const xspi_command_t * command, uint32_t timeout_ms);

/* ------------------------------------------------------------------------- */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* STM32H7RSXX_HAL_XSPI_H */
