/*
 * config.h
 *
 *  Created on: Dec 26, 2026
 *      Author: User
 */

/*
 * This file is the user-configurable part of GoofyHAL_SX1262. You need to write your own SPI interface in here. Since this is meant for flexibility.
 */

#ifndef GOOFYHAL_SX1262_CONFIG_H_
#define GOOFYHAL_SX1262_CONFIG_H_

#include "../Main/main.h"
#include "../GoofyHAL_STM32F1XX/includes/stm32f103xb.h"


#include "definitions.h"

// Delays the processor (or whatever core is sending the commands) for specified microsecond period.
static inline void SX1262_DELAY_US(uint32_t period) {
	SYSTICK_DELAY_US(period);
}

// Returns the status of busy. Busy HIGH is 1, low is 0.
static inline uint32_t SX1262_READ_BUSY(void) {
	return READ_IO_PORT(RADIO_BUSY_PORT, RADIO_BUSY_PIN);
}

// Pull CS high
static inline void SX1262_CS_HIGH(void) {
	WRITE_IO_PORT(RADIO_NSS_PORT, RADIO_NSS_PIN);
}

// Pull CS low
static inline void SX1262_CS_LOW(void) {
	CLEAR_IO_PORT(RADIO_NSS_PORT, RADIO_NSS_PIN);
}

// Reset on active LOW
static inline void SX1262_RESET_ON(void) {
	CLEAR_IO_PORT(RADIO_NRESET_PORT, RADIO_NRESET_PIN);
}

// Reset
static inline void SX1262_RESET_OFF(void) {
	WRITE_IO_PORT(RADIO_NRESET_PORT, RADIO_NRESET_PIN);
}

/**
 * @brief Writes a single bit through SPI and returns what is sent back
 * @param byte The byte to send
 * @return The received byte
 */
static inline uint8_t SX1262_TRANSFER_BYTE(uint8_t byte) {
	return SPI_TRANSFER_BYTE(byte);
}

// its actually not that hard
/**
 * @brief Writes a buffer to SPI and returns the response
 * @param len The size of send and receive buffer
 * @param send The buffer to send through SPI
 * @param receive The buffer to put the receive in.
 */
static inline void SX1262_TRANSFER_DATA(uint32_t len, uint8_t* send, uint8_t* receive) {
	SPI_TRANSFER_DATA(len, send, receive);
}

/**
 * @brief Writes data, but discards received data
 * @param len The size of send buffer
 * @param send The buffer to send through SPI
 */
static inline void SX1262_TRANSMIT_DATA(uint32_t len, uint8_t* send) {
	SPI_TRANSMIT_DATA(len, send);
}

/**
 * @brief Writes the dummy data repeatedly and returns the received data for each transmitted byte
 * @param len The size of send buffer
 * @param receive The buffer to put receive data in
 * @param dummy The dummy data to send
 */
static inline void SX1262_RECEIVE_DATA(uint32_t len, uint8_t* receive, uint8_t dummy) {
	SPI_RECEIVE_DATA(len, receive, dummy);
}

// These functions do not have to be changed but you can optimize it further if allowed


static inline void SX1262_WAIT_READY(void) {
    while (SX1262_READ_BUSY()) {}
}

static inline void SX1262_RESET(void) {
	SX1262_RESET_ON();
	SX1262_DELAY_US(500);
	SX1262_RESET_OFF();
}

#define SX1262_COMMAND_START() SX1262_WAIT_READY(); SX1262_CS_LOW()
#define SX1262_COMMAND_END() SX1262_CS_HIGH(); SX1262_DELAY_US(1)

static inline void SX1262_WAKE(void) {
	SX1262_COMMAND_START();
    SX1262_WAIT_READY();
    SX1262_CS_HIGH();
    SX1262_DELAY_US(1);
}

static inline void SX1262_SEND_OPCODE(SX1262_OPCODE opcode) {
	SX1262_COMMAND_START();
    SX1262_TRANSFER_BYTE((uint8_t)opcode);
    SX1262_COMMAND_END();
}

static inline void SX1262_WRITE_COMMAND(SX1262_OPCODE opcode, const uint8_t *params, uint8_t *debug_buffer, uint32_t length) {

    SX1262_COMMAND_START();
    SX1262_TRANSFER_BYTE((uint8_t)opcode);

    for (uint32_t i = 0; i < length; i++) {
    	if (debug_buffer) {
    		debug_buffer[i] = SX1262_TRANSFER_BYTE(params[i]);
    	} else {
    		SX1262_TRANSFER_BYTE(params[i]);
    	}
    }

    SX1262_COMMAND_END();
}

static inline uint8_t SX1262_READ_COMMAND(SX1262_OPCODE opcode, uint8_t *buffer, uint32_t length) {
	SX1262_COMMAND_START();
    SX1262_TRANSFER_BYTE((uint8_t)opcode);

    uint8_t status = SX1262_TRANSFER_BYTE(0x00);

    for (uint32_t i = 0; i < length; i++) {
        buffer[i] = SX1262_TRANSFER_BYTE(0x00);
    }

    SX1262_COMMAND_END();
    return status;
}

static inline void SX1262_WRITE_U8(SX1262_OPCODE opcode, uint8_t value, uint8_t *debug_buffer) {
    uint8_t params = value;
    SX1262_WRITE_COMMAND(opcode, &params, debug_buffer, 1);
}

// this takes advantage of the arm cortex REV instruction to send MSB first easily
static inline void SX1262_WRITE_U16(SX1262_OPCODE opcode, uint16_t value, uint8_t *debug_buffer) {
    uint32_t params = __REV16(value);

    SX1262_WRITE_COMMAND(opcode, (uint8_t*)&params, debug_buffer, 2);
}

static inline void SX1262_WRITE_U16_4(SX1262_OPCODE opcode, uint16_t value1, uint16_t value2, uint16_t value3, uint16_t value4, uint8_t *debug_buffer) {
	// An IQ too low?!
	uint32_t params[] = {
		__REV16((uint32_t)((value2 << 16) | value1)),
		__REV16((uint32_t)((value4 << 16) | value3))
	};

	SX1262_WRITE_COMMAND(
		SX1262_OPCODE_SET_DIO_IRQ_PARAMS,
		(uint8_t*)params,
		debug_buffer,
		8
	);
}

// why would it be MSB first?!?!?!?!?!??!?!?!?!?!?!?
static inline void SX1262_WRITE_U24(SX1262_OPCODE opcode, uint32_t value, uint8_t *debug_buffer) {
    uint32_t params = __REV(value) >> 8;

    SX1262_WRITE_COMMAND(opcode, (uint8_t*)&params, debug_buffer, 3);
}

static inline void SX1262_WRITE_U24_2(SX1262_OPCODE opcode, uint32_t value1, uint32_t value2, uint8_t *debug_buffer) {
    uint32_t params[2] = {
    		(__REV(value1) >> 8) | ((value2 & 0x00FF0000) << 8),
			__REV(value2) >> 16};

    SX1262_WRITE_COMMAND(opcode, (uint8_t*)&params, debug_buffer, 6);
}
#endif /* GOOFYHAL_SX1262_CONFIG_H_ */
