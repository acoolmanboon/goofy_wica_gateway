/*
 * spi.h
 *
 *  Created on: Nov 14, 2026
 *      Author: User
 */

#ifndef GOOFYHAL_STM32F1XX_DRIVERS_SPI_H_
#define GOOFYHAL_STM32F1XX_DRIVERS_SPI_H_

#include "../includes/stm32f103xb.h"
#include "../config.h"
#include "gpio.h"

// unused
//#define SPI_INITIALIZE_PINS 0x00
//#define SPI_DONT_INITIALIZE_PINS 0x01

typedef enum {
	SPI_SETTING_SPI1_DEFAULT = 0x00,
	SPI_SETTING_SPI1_REMAP = 0x02,
	SPI_SETTING_SPI2_DEFAULT = 0x04,
} SPI_SETTING;

typedef enum {
	SPI_BAUD_RATE_DIV2 = 0x00,
	SPI_BAUD_RATE_DIV4 = 0x08,
	SPI_BAUD_RATE_DIV8 = 0x10,
	SPI_BAUD_RATE_DIV16 = 0x18,
	SPI_BAUD_RATE_DIV32 = 0x20,
	SPI_BAUD_RATE_DIV64 = 0x28,
	SPI_BAUD_RATE_DIV128 = 0x30,
	SPI_BAUD_RATE_DIV256 = 0x38,
} SPI_BAUD_RATE;

static inline void SPI_INITIALIZE(SPI_SETTING setting, uint32_t cfg1, uint32_t cfg2) {
	switch(setting) {
		case(SPI_SETTING_SPI1_DEFAULT):
			RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;
			SETUP_IO_PORT(IO_PORT_A, 4, IO_PORT_MODE_OUTPUT_50MHZ, IO_PORT_CONFIG_OUTPUT_PUSH_PULL);
			WRITE_IO_PORT(IO_PORT_A, 4);
			SETUP_IO_PORT(IO_PORT_A, 5, IO_PORT_MODE_OUTPUT_50MHZ, IO_PORT_CONFIG_OUTPUT_ALTERNATE_PUSH_PULL);
			SETUP_IO_PORT(IO_PORT_A, 6, IO_PORT_MODE_INPUT, IO_PORT_CONFIG_INPUT_FLOATING);
			SETUP_IO_PORT(IO_PORT_A, 7, IO_PORT_MODE_OUTPUT_50MHZ, IO_PORT_CONFIG_OUTPUT_ALTERNATE_PUSH_PULL);

			//SPI_CR1_MSTR | SPI_CR1_SSM | SPI_CR1_SSI | SPI_CR1_BR_0
			SPI1->CR1 = cfg1 & ~SPI_CR1_SPE;
			SPI1->CR2 = cfg2;
			SPI1->CR1 |= SPI_CR1_SPE;
			break;
		case SPI_SETTING_SPI1_REMAP:
		    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN | RCC_APB2ENR_SPI1EN;

		    AFIO->MAPR = AFIO_MAPR_SWJ_CFG_JTAGDISABLE | AFIO_MAPR_SPI1_REMAP;

		    SETUP_IO_PORT(IO_PORT_A, 15, IO_PORT_MODE_OUTPUT_50MHZ, IO_PORT_CONFIG_OUTPUT_PUSH_PULL);
		    WRITE_IO_PORT(IO_PORT_A, 15);

		    SETUP_IO_PORT(IO_PORT_B, 3, IO_PORT_MODE_OUTPUT_50MHZ, IO_PORT_CONFIG_OUTPUT_ALTERNATE_PUSH_PULL);

		    SETUP_IO_PORT(IO_PORT_B, 4, IO_PORT_MODE_INPUT, IO_PORT_CONFIG_INPUT_FLOATING);

		    SETUP_IO_PORT(IO_PORT_B, 5, IO_PORT_MODE_OUTPUT_50MHZ, IO_PORT_CONFIG_OUTPUT_ALTERNATE_PUSH_PULL);

		    SPI1->CR1 = cfg1 & ~SPI_CR1_SPE;
		    SPI1->CR2 = cfg2;
		    SPI1->CR1 |= SPI_CR1_SPE;
		    break;
			break;
		case(SPI_SETTING_SPI2_DEFAULT):
			RCC->APB1ENR |= RCC_APB1ENR_SPI2EN;
			SETUP_IO_PORT(IO_PORT_B, 12, IO_PORT_MODE_OUTPUT_50MHZ, IO_PORT_CONFIG_OUTPUT_PUSH_PULL);
			WRITE_IO_PORT(IO_PORT_B, 12);
			SETUP_IO_PORT(IO_PORT_B, 13, IO_PORT_MODE_OUTPUT_50MHZ, IO_PORT_CONFIG_OUTPUT_ALTERNATE_PUSH_PULL);
			SETUP_IO_PORT(IO_PORT_B, 14, IO_PORT_MODE_INPUT, IO_PORT_CONFIG_INPUT_FLOATING);
			SETUP_IO_PORT(IO_PORT_B, 15, IO_PORT_MODE_OUTPUT_50MHZ, IO_PORT_CONFIG_OUTPUT_ALTERNATE_PUSH_PULL);

			SPI1->CR1 = cfg1 & ~SPI_CR1_SPE;
			SPI1->CR2 = cfg2;
			SPI1->CR1 |= SPI_CR1_SPE;
			break;
		default:
			return;
	}
}

static inline void SPI_ENABLE(SPI_SETTING setting) {
	switch(setting) {
		case(SPI_SETTING_SPI1_DEFAULT):
			SPI1->CR1 |= SPI_CR1_SPE;
			break;
		case(SPI_SETTING_SPI1_REMAP):
			SPI1->CR1 |= SPI_CR1_SPE;
			break;
		case(SPI_SETTING_SPI2_DEFAULT):
			SPI2->CR1 |= SPI_CR1_SPE;
			break;
		default:
			return;
	}
}

static inline void SPI_DISABLE(SPI_SETTING setting) {
	switch(setting) {
		case(SPI_SETTING_SPI1_DEFAULT):
			SPI1->CR1 &= !SPI_CR1_SPE;
			break;
		case(SPI_SETTING_SPI1_REMAP):
			SPI1->CR1 &= !SPI_CR1_SPE;
			break;
		case(SPI_SETTING_SPI2_DEFAULT):
			SPI2->CR1 &= !SPI_CR1_SPE;
			break;
		default:
			return;
	}
}
static inline uint8_t SPI_TRANSFER_BYTE(uint8_t byte) {
    while (!(SPI1->SR & SPI_SR_TXE)) {}
    SPI1->DR = byte;
    while (!(SPI1->SR & SPI_SR_RXNE)) {}
    uint8_t received = (uint8_t)SPI1->DR;
    while (SPI1->SR & SPI_SR_BSY) {}
    return received;
}

static inline void SPI_TRANSFER_DATA(uint32_t len, const uint8_t *send, uint8_t *receive) {
    for (uint32_t i = 0; i < len; i++) {
        receive[i] = SPI_TRANSFER_BYTE(send[i]);
    }
}

static inline void SPI_TRANSMIT_DATA(uint32_t len, const uint8_t *send) {
    for (uint32_t i = 0; i < len; i++) {
        (void)SPI_TRANSFER_BYTE(send[i]);
    }
}

static inline void SPI_RECEIVE_DATA(uint32_t len, uint8_t *receive, uint8_t dummy) {
    for (uint32_t i = 0; i < len; i++) {
        receive[i] = SPI_TRANSFER_BYTE(dummy);
    }
}
#endif /* GOOFYHAL_STM32F1XX_DRIVERS_SPI_H_ */
