/*
 * config.h  (was oldconfig.h)
 *
 *  Created on: Dec 26, 2026
 *      Author: User
 */

/*
 * This file is the user-configurable part of GoofyHAL_SX1262. You need to write
 * your own SPI interface in config.c. Since this is meant for flexibility.
 */

#ifndef GOOFYHAL_SX1262_CONFIG_H_
#define GOOFYHAL_SX1262_CONFIG_H_

#include <stdint.h>
#include "definitions.h"

// Delays the processor for a specified period in microseconds
void SX1262_DELAY_US(uint32_t period);

// Returns the status of the BUSY pin. 1 is HIGH 0 is LOW.
uint32_t SX1262_READ_BUSY(void);

void SX1262_CS_HIGH(void);
void SX1262_CS_LOW(void);

// Reset (active low)
void SX1262_RESET_ON(void);
void SX1262_RESET_OFF(void);

/**
 * @brief Writes a single byte through SPI and returns what is sent back
 * @param byte The byte to send
 * @return The received byte
 */
uint8_t SX1262_TRANSFER_BYTE(uint8_t byte);

/**
 * @brief Writes a buffer to SPI and returns the response
 * @param len The size of send and receive buffer
 * @param send The buffer to send through SPI
 * @param receive The buffer to put the receive in.
 */
void SX1262_TRANSFER_DATA(uint32_t len, uint8_t *send, uint8_t *receive);

/**
 * @brief Writes data, but discards received data
 * @param len The size of send buffer
 * @param send The buffer to send through SPI
 */
void SX1262_TRANSMIT_DATA(uint32_t len, uint8_t *send);

/**
 * @brief Writes the dummy data repeatedly and returns the received data for
 *        each transmitted byte
 * @param len The size of send buffer
 * @param receive The buffer to put receive data in
 * @param dummy The dummy data to send
 */
void SX1262_RECEIVE_DATA(uint32_t len, uint8_t *receive, uint8_t dummy);

// This is for optimizing stuff (in this example the REV instruction is used to save space and time)

void SX1262_WAIT_READY(void);
void SX1262_RESET(void);
void SX1262_WAKE(void);

void SX1262_SEND_OPCODE(SX1262_OPCODE opcode);

void SX1262_WRITE_COMMAND(
    SX1262_OPCODE opcode,
    const uint8_t *params,
    uint8_t *debug_buffer,
    uint32_t length
);

voi SX1262_READ_COMMAND(
    SX1262_OPCODE opcode,
    uint8_t *buffer,
	 uint8_t *debug_buffer,
    uint32_t length
);

void SX1262_WRITE_U8(
    SX1262_OPCODE opcode,
    uint8_t value,
    uint8_t *debug_buffer
);

#define SX1262_COMMAND_START() do { SX1262_WAIT_READY(); SX1262_CS_LOW(); } while (0)
#define SX1262_COMMAND_END()   do { SX1262_CS_HIGH(); SX1262_DELAY_US(1); } while (0)

#endif /* GOOFYHAL_SX1262_CONFIG_H_ */
