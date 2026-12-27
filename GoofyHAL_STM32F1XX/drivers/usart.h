/*
 * usart.h
 *
 *  Created on: Nov 7, 2026
 *      Author: User
 */

#ifndef GOOFYHAL_STM32F1XX_DRIVERS_USART_H_
#define GOOFYHAL_STM32F1XX_DRIVERS_USART_H_

#include "../includes/stm32f103xb.h"
#include "../config.h"
#include <stdint.h>

static inline void POWER_ON_USART1(void) {
	RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
}

static inline void POWER_OFF_USART1(void) {
	RCC->APB2ENR &= ~RCC_APB2ENR_USART1EN;
}

static inline void ENABLE_USART1(void) {
	USART1->CR1 |= USART_CR1_UE;
}

static inline void DISABLE_USART1(void) {
	USART1->CR1 &= ~USART_CR1_UE;
}

static inline void SET_USART1_BAUD_RATE_RAW(uint32_t raw) {
	// I'm not a lazy coder that was too lazy to actually program a way to derive the value from a number, alright baka?!
	// It's not like I used Table 192 in the STM32F103 reference manual to just get these values, it's faster to precalculate it, baka!!!
	USART1->BRR = raw;
}

static inline void ENABLE_USART1_RECEIVER(void) {
	USART1->CR1 |= USART_CR1_RE;
}

static inline void DISABLE_USART1_RECEIVER(void) {
	USART1->CR1 &= ~USART_CR1_RE;
}

static inline void ENABLE_USART1_TRANSMITTER(void) {
	USART1->CR1 |= USART_CR1_TE;
}

static inline void DISABLE_USART1TRANSMITTER(void) {
	USART1->CR1 &= ~USART_CR1_TE;
}


#endif /* GOOFYHAL_STM32F1XX_DRIVERS_USART_H_ */
