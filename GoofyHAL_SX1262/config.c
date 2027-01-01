/*
 * config.c
 *
 *  Created on: Jan 2, 2027
 *      Author: User
 */

#include "config.h"

#include "../Main/main.h"
#include "../GoofyHAL_STM32F1XX/includes/stm32f103xb.h"

void SX1262_DELAY_US(uint32_t period) {
    SYSTICK_DELAY_US(period);
}

uint32_t SX1262_READ_BUSY(void) {
    return READ_IO_PORT(RADIO_BUSY_PORT, RADIO_BUSY_PIN);
}

void SX1262_CS_HIGH(void) {
    WRITE_IO_PORT(RADIO_NSS_PORT, RADIO_NSS_PIN);
}

void SX1262_CS_LOW(void) {
    CLEAR_IO_PORT(RADIO_NSS_PORT, RADIO_NSS_PIN);
}

void SX1262_RESET_ON(void) {
    CLEAR_IO_PORT(RADIO_NRESET_PORT, RADIO_NRESET_PIN);
}

void SX1262_RESET_OFF(void) {
    WRITE_IO_PORT(RADIO_NRESET_PORT, RADIO_NRESET_PIN);
}

uint8_t SX1262_TRANSFER_BYTE(uint8_t byte) {
    return SPI_TRANSFER_BYTE(byte);
}

void SX1262_TRANSFER_DATA(uint32_t len, uint8_t *send, uint8_t *receive) {
    SPI_TRANSFER_DATA(len, send, receive);
}

void SX1262_TRANSMIT_DATA(uint32_t len, uint8_t *send) {
    SPI_TRANSMIT_DATA(len, send);
}

void SX1262_RECEIVE_DATA(uint32_t len, uint8_t *receive, uint8_t dummy) {
    SPI_RECEIVE_DATA(len, receive, dummy);
}

void SX1262_WAIT_READY(void) {
    while (SX1262_READ_BUSY()) {}
}

void SX1262_RESET(void) {
    SX1262_RESET_ON();
    SX1262_DELAY_US(500);
    SX1262_RESET_OFF();
}

void SX1262_WAKE(void) {
    SX1262_COMMAND_START();
    SX1262_WAIT_READY();
    SX1262_CS_HIGH();
    SX1262_DELAY_US(1);
}

void SX1262_SEND_OPCODE(SX1262_OPCODE opcode) {
    SX1262_COMMAND_START();
    SX1262_TRANSFER_BYTE((uint8_t)opcode);
    SX1262_COMMAND_END();
}

void SX1262_WRITE_COMMAND(
    SX1262_OPCODE opcode,
    const uint8_t *params,
    uint8_t *debug_buffer,
    uint32_t length
) {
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

void SX1262_READ_COMMAND(SX1262_OPCODE opcode, uint8_t *buffer, uint32_t length) {
    SX1262_COMMAND_START();
    SX1262_TRANSFER_BYTE((uint8_t)opcode);

    uint8_t received = SX1262_TRANSFER_BYTE(0x00);
    if (debug_buffer) debug_buffer[0] = received;
    for (uint32_t i = 0; i < length; i++) {
        buffer[i] = SX1262_TRANSFER_BYTE(0x00);
    }

    SX1262_COMMAND_END();
}

void SX1262_WRITE_U8(SX1262_OPCODE opcode, uint8_t value, uint8_t *debug_buffer) {
    SX1262_COMMAND_START();
    SX1262_TRANSFER_BYTE((uint8_t)opcode);
    uint8_t result = SX1262_TRANSFER_BYTE(value);
    if (debug_buffer) debug_buffer[0] = result;
    SX1262_COMMAND_END();
}
