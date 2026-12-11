/*
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 bare-metal-bear
 */

#ifndef STM32H7RSXX_HAL_GPIO_H
#define STM32H7RSXX_HAL_GPIO_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Includes ---------------------------------------------------------------- */

#include "stm32h7rsxx_hal_def.h"

/* Macros ------------------------------------------------------------------ */

/* Включение тактирования GPIOA */
#define HAL_GPIOA_CLK_ENABLE() \
    do { RCC->AHB4ENR |= RCC_AHB4ENR_GPIOAEN_Msk; } while (0)

/* Включение тактирования GPIOB */
#define HAL_GPIOB_CLK_ENABLE() \
    do { RCC->AHB4ENR |= RCC_AHB4ENR_GPIOBEN_Msk; } while (0)

/* Включение тактирования GPIOC */
#define HAL_GPIOC_CLK_ENABLE() \
    do { RCC->AHB4ENR |= RCC_AHB4ENR_GPIOCEN_Msk; } while (0)

/* Включение тактирования GPIOD */
#define HAL_GPIOD_CLK_ENABLE() \
    do { RCC->AHB4ENR |= RCC_AHB4ENR_GPIODEN_Msk; } while (0)

/* Включение тактирования GPIOE */
#define HAL_GPIOE_CLK_ENABLE() \
    do { RCC->AHB4ENR |= RCC_AHB4ENR_GPIOEEN_Msk; } while (0)

/* Включение тактирования GPIOF */
#define HAL_GPIOF_CLK_ENABLE() \
    do { RCC->AHB4ENR |= RCC_AHB4ENR_GPIOFEN_Msk; } while (0)

/* Включение тактирования GPIOG */
#define HAL_GPIOG_CLK_ENABLE() \
    do { RCC->AHB4ENR |= RCC_AHB4ENR_GPIOGEN_Msk; } while (0)

/* Включение тактирования GPIOH */
#define HAL_GPIOH_CLK_ENABLE() \
    do { RCC->AHB4ENR |= RCC_AHB4ENR_GPIOHEN_Msk; } while (0)

/* Включение тактирования GPIOM */
#define HAL_GPIOM_CLK_ENABLE() \
    do { RCC->AHB4ENR |= RCC_AHB4ENR_GPIOMEN_Msk; } while (0)

/* Включение тактирования GPION */
#define HAL_GPION_CLK_ENABLE() \
    do { RCC->AHB4ENR |= RCC_AHB4ENR_GPIONEN_Msk; } while (0)

/* Включение тактирования GPIOO */
#define HAL_GPIOO_CLK_ENABLE() \
    do { RCC->AHB4ENR |= RCC_AHB4ENR_GPIOOEN_Msk; } while (0)

/* Включение тактирования GPIOP */
#define HAL_GPIOP_CLK_ENABLE() \
    do { RCC->AHB4ENR |= RCC_AHB4ENR_GPIOPEN_Msk; } while (0)

/* Constants --------------------------------------------------------------- */

/* Номер вывода GPIO */
#define GPIO_PIN0               (0x00000000UL)
#define GPIO_PIN1               (0x00000001UL)
#define GPIO_PIN2               (0x00000002UL)
#define GPIO_PIN3               (0x00000003UL)
#define GPIO_PIN4               (0x00000004UL)
#define GPIO_PIN5               (0x00000005UL)
#define GPIO_PIN6               (0x00000006UL)
#define GPIO_PIN7               (0x00000007UL)
#define GPIO_PIN8               (0x00000008UL)
#define GPIO_PIN9               (0x00000009UL)
#define GPIO_PIN10              (0x0000000AUL)
#define GPIO_PIN11              (0x0000000BUL)
#define GPIO_PIN12              (0x0000000CUL)
#define GPIO_PIN13              (0x0000000DUL)
#define GPIO_PIN14              (0x0000000EUL)
#define GPIO_PIN15              (0x0000000FUL)

/* Состояние вывода GPIO */
#define GPIO_RESET              (0x00000000UL)
#define GPIO_SET                (0x00000001UL)

/* Режим работы вывода GPIO */
#define GPIO_MODE_INPUT         (0x00000000UL)
#define GPIO_MODE_OUTPUT        (0x00000001UL)
#define GPIO_MODE_AF            (0x00000002UL)
#define GPIO_MODE_ANALOG        (0x00000003UL)

/* Тип вывода GPIO */
#define GPIO_OTYPE_PUSH_PULL    (0x00000000UL)
#define GPIO_OTYPE_OPEN_DRAIN   (0x00000001UL)

/* Скорость переключения вывода GPIO */
#define GPIO_OSPEED_LOW         (0x00000000UL)
#define GPIO_OSPEED_MEDIUM      (0x00000001UL)
#define GPIO_OSPEED_HIGH        (0x00000002UL)
#define GPIO_OSPEED_VERY_HIGH   (0x00000003UL)

/* Тип подтяжки вывода GPIO */
#define GPIO_PUPD_NO            (0x00000000UL)
#define GPIO_PUPD_PULL_UP       (0x00000001UL)
#define GPIO_PUPD_PULL_DOWN     (0x00000002UL)

/* Types ------------------------------------------------------------------- */

/* Структура регистров GPIO */
typedef GPIO_TypeDef gpio_t;


/* Конфигурационная структура вывода GPIO  */
typedef struct {
    uint32_t mode;          /* Режим работы, одно из GPIO_MODE* */

    uint32_t otype;         /* Тип вывода, одно из GPIO_OTYPE* */

    uint32_t ospeed;        /* Скорость переключения, одно из GPIO_OSPEED* */

    uint32_t pupd;          /* Тип подтяжки, одно из GPIO_PUPD* */

    uint32_t af;            /* Номер альтернативной функции, диапазон значений: 0-15 */
} gpio_config_t;


/* Структура обработчика вывода GPIO */
typedef struct {
    gpio_t * instance;      /* Указатель на структуру GPIO */

    uint32_t pin;           /* Номер вывода GPIO, одно из GPIO_PIN* */
} gpio_handle_t;

/* Function prototypes ----------------------------------------------------- */

hal_status_t hal_gpio_init(gpio_handle_t * handle, const gpio_config_t * config);

void hal_gpio_set(gpio_handle_t * handle);

void hal_gpio_reset(gpio_handle_t * handle);

void hal_gpio_write_pin(gpio_handle_t * handle, uint32_t state);

uint32_t hal_gpio_read_pin(gpio_handle_t * handle);

void hal_gpio_toggle_pin(gpio_handle_t * handle);

/* ------------------------------------------------------------------------- */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* STM32H7RSXX_HAL_GPIO_H */
