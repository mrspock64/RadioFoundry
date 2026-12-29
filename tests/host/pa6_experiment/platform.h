// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Lars-Erik Karlsson
#include <stdint.h>
#include <stddef.h>
typedef struct { uint32_t MODER, OTYPER, OSPEEDR, PUPDR, IDR, BSRR, AFR[2]; } GPIO_TypeDef;
extern GPIO_TypeDef mock_a,mock_d,mock_e;
#define GPIOA (&mock_a)
#define GPIOD (&mock_d)
#define GPIOE (&mock_e)
#define GPIO_PIN_0 1u
#define GPIO_PIN_1 2u
#define GPIO_PIN_14 (1u<<14)
#define GPIO_PIN_15 (1u<<15)
#define STM32_FSMC_D0_D3 (GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_14|GPIO_PIN_15)
#define STM32_FSMC_D4_D7 (15u<<7)
#define GPIO_PULLDOWN 2u
static inline uint32_t __get_PRIMASK(void){return 0;}
static inline void __disable_irq(void){}
static inline void __set_PRIMASK(uint32_t x){(void)x;}
static inline void stm32_pin_in(GPIO_TypeDef *p,uint16_t pin,uint32_t pull){(void)p;(void)pin;(void)pull;}
