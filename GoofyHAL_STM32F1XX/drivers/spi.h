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
		    SPI1->CR1 = cfg1;
		    SPI1->CR2 = cfg2;
		    SPI1->CR1 |= SPI_CR1_SPE;
			break;
		case(SPI_SETTING_SPI1_REMAP):
			RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;
			SETUP_IO_PORT(IO_PORT_A, 15, IO_PORT_MODE_OUTPUT_50MHZ, IO_PORT_CONFIG_OUTPUT_PUSH_PULL);
			WRITE_IO_PORT(IO_PORT_A, 15);
			SETUP_IO_PORT(IO_PORT_B, 3, IO_PORT_MODE_OUTPUT_50MHZ, IO_PORT_CONFIG_OUTPUT_ALTERNATE_PUSH_PULL);
			SETUP_IO_PORT(IO_PORT_B, 4, IO_PORT_MODE_INPUT, IO_PORT_CONFIG_INPUT_FLOATING);
			SETUP_IO_PORT(IO_PORT_B, 5, IO_PORT_MODE_OUTPUT_50MHZ, IO_PORT_CONFIG_OUTPUT_ALTERNATE_PUSH_PULL);

		    SPI1->CR1 = cfg1;
		    SPI1->CR2 = cfg2;
		    SPI1->CR1 |= SPI_CR1_SPE;
			break;
		case(SPI_SETTING_SPI2_DEFAULT):
			RCC->APB1ENR |= RCC_APB1ENR_SPI2EN;
			SETUP_IO_PORT(IO_PORT_B, 12, IO_PORT_MODE_OUTPUT_50MHZ, IO_PORT_CONFIG_OUTPUT_PUSH_PULL);
			WRITE_IO_PORT(IO_PORT_B, 12);
			SETUP_IO_PORT(IO_PORT_B, 13, IO_PORT_MODE_OUTPUT_50MHZ, IO_PORT_CONFIG_OUTPUT_ALTERNATE_PUSH_PULL);
			SETUP_IO_PORT(IO_PORT_B, 14, IO_PORT_MODE_INPUT, IO_PORT_CONFIG_INPUT_FLOATING);
			SETUP_IO_PORT(IO_PORT_B, 15, IO_PORT_MODE_OUTPUT_50MHZ, IO_PORT_CONFIG_OUTPUT_ALTERNATE_PUSH_PULL);

		    SPI2->CR1 = cfg1;
		    SPI2->CR2 = cfg2;
		    SPI2->CR1 |= SPI_CR1_SPE;
			break;
	}
}

// transmit a bunch of bytes and does nothing with the received bytes
static inline void SPI_WRITE_BYTES(uint8_t *data, uint16_t size) {
    while (size--) {
        while (!(SPI1->SR & SPI_SR_TXE));
        // why
        *(volatile uint8_t *)&SPI1->DR = *data++;
        while (!(SPI1->SR & SPI_SR_RXNE));
        (void)*(volatile uint8_t *)&SPI1->DR;
    }

    while (SPI1->SR & SPI_SR_BSY);
}

// send a single byte then return the received byte
static inline uint8_t SPI_RW_BYTE(uint8_t data) {
    while (!(SPI1->SR & SPI_SR_TXE));
    *(volatile uint8_t *)&SPI1->DR = data;
    while (!(SPI1->SR & SPI_SR_RXNE));
    return *(volatile uint8_t *)&SPI1->DR;
}

// only read
static inline void SPI_READ_BYTES(uint8_t *data, uint16_t size) {
    while (size--)
        *data++ = SPI_RW_BYTE(0xFF);
}

// basically RWonebyte but  multiple bytes
static inline void SPI_TRANSFER_BYTES(uint8_t *tx, uint8_t *rx, uint16_t size) {
    while (size--)
        *rx++ = SPI_RW_BYTE(*tx++);

    while (SPI1->SR & SPI_SR_BSY);
}

#endif /* GOOFYHAL_STM32F1XX_DRIVERS_SPI_H_ */
