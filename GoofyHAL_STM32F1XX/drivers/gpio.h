/*
 * gpio.h
 *
 *  Created on: Nov 4, 2026
 *      Author: acoolmanboon
 */

#ifndef GOOFYHAL_STM32F1XX_DRIVERS_GPIO_H_
#define GOOFYHAL_STM32F1XX_DRIVERS_GPIO_H_

#include "../includes/stm32f103xb.h"
#include "../config.h"

typedef enum {
	IO_PORT_A = 2,
	IO_PORT_B = 3,
	IO_PORT_C = 4,
	IO_PORT_D = 5,
	IO_PORT_E = 6,
	IO_PORT_F = 7,
	IO_PORT_G = 8,
} IO_PORT;

typedef enum {
	IO_PORT_MODE_INPUT = 0x00,
	IO_PORT_MODE_OUTPUT_10MHZ = 0x01,
	IO_PORT_MODE_OUTPUT_2MHZ = 0x02,
	IO_PORT_MODE_OUTPUT_50MHZ = 0x03,
} IO_PORT_MODE;

typedef enum {
	IO_PORT_CONFIG_INPUT_ANALOG = 0x00,
	IO_PORT_CONFIG_INPUT_FLOATING = 0x04,
	IO_PORT_CONFIG_INPUT_PULL_DOWN = 0x08,
	IO_PORT_CONFIG_INPUT_PULL_UP = 0x08,

	IO_PORT_CONFIG_OUTPUT_PUSH_PULL = 0x00,
	IO_PORT_CONFIG_OUTPUT_OPEN_DRAIN = 0x04,
	IO_PORT_CONFIG_OUTPUT_ALTERNATE_PUSH_PULL = 0x08,
	IO_PORT_CONFIG_OUTPUT_ALTERNATE_OPEN_DRAIN = 0x0C,
} IO_PORT_CONFIG;

static inline void ENABLE_IO_PORT(IO_PORT port) {
	RCC->APB2ENR |= (1U << port);
}

static inline void DISABLE_IO_PORT(IO_PORT port) {
	RCC->APB2ENR &= ~(1U << port);
}

static inline void SETUP_IO_PORT(IO_PORT port, uint8_t pin, IO_PORT_MODE mode, IO_PORT_CONFIG config) {
	GPIO_TypeDef* gpioRegister = (GPIO_TypeDef*)(0x40010000UL + (0x400UL * port));

	uint32_t shift = ((uint32_t)pin & 7U) * 4U;
	uint32_t mask = UINT32_C(0x0F) << shift;
	uint32_t value = ((uint32_t)mode | (uint32_t)config) << shift;

	if (pin < 8) {
	    gpioRegister->CRL = (gpioRegister->CRL & ~mask) | value;
	} else {
	    gpioRegister->CRH = (gpioRegister->CRH & ~mask) | value;
	}
	if (config == IO_PORT_CONFIG_INPUT_PULL_UP)
		gpioRegister->BSRR = (1U << pin);

}

static inline void CLEAR_IO_PORT(IO_PORT port, uint8_t pin) {
	GPIO_TypeDef* gpioRegister = (GPIO_TypeDef*)(0x40010000UL + (0x400UL * port));
	gpioRegister->BSRR = (1U << (16U + pin));
}

static inline void WRITE_IO_PORT(IO_PORT port, uint8_t pin) {
	GPIO_TypeDef* gpioRegister = (GPIO_TypeDef*)(0x40010000UL + (0x400UL * port));
	gpioRegister->BSRR = (1U << pin);
}

static inline unsigned int READ_IO_PORT(IO_PORT port, uint8_t pin) {
	GPIO_TypeDef* gpioRegister = (GPIO_TypeDef*)(0x40010000UL + (0x400UL * port));
	return (gpioRegister->IDR & (1U << pin)) != 0;
}

#endif
