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

// im too damn lazy to implement this
//#define SX1262_DEBUG // turn this on if you want debugging

#include "../GoofyHAL_STM32F1XX/include.h"
#include "../Main/main.h"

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

#endif /* GOOFYHAL_SX1262_CONFIG_H_ */
