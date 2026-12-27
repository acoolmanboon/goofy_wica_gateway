#ifndef __MAIN_H
#define __MAIN_H

// radio parameters
#define RADIO_FREQ             922500000UL  // Example only; choose a legal frequency
#define RADIO_BANDWIDTH        SX1262_LORA_BW_031
#define RADIO_SPREADING_FACTOR SX1262_LORA_SF10
#define RADIO_CODING_RATE      SX1262_LORA_CR_4_6
#define RADIO_LDRO             SX1262_ENABLE
#define RADIO_CRC              SX1262_ENABLE
#define RADIO_HEADER           SX1262_LORA_HEADER_EXPLICIT
#define RADIO_PREAMBLE         6
#define RADIO_RAMP_TIME 	   SX126X_RAMP_3400_US

#define RADIO_TX_DBM           17 // implement a hal or smth

#define RADIO_RX_TIMEOUT       0xFFFFFF
#define RADIO_TX_TIMEOUT       0xFFFFFF

#define RADIO_MAX_PAYLOAD      255

// pinout
#define IDK_PORT IO_PORT_B // this is because the devboard has the KEY and LED both on the same port
#define LED_PIN 11
#define KEY_PIN 12

#define USART_PORT IO_PORT_A
#define USART_TX_PIN 9
#define USART_RX_PIN 10

#define RADIO_NSS_PORT  IO_PORT_A
#define RADIO_NSS_PIN   4

#define RADIO_NRESET_PORT IO_PORT_A
#define RADIO_NRESET_PIN  3

#define RADIO_BUSY_PORT IO_PORT_A
#define RADIO_BUSY_PIN  2

#define RADIO_DIO1_PORT IO_PORT_C
#define RADIO_DIO1_PIN  15

#define RADIO_RXEN_PORT IO_PORT_A
#define RADIO_RXEN_PIN  1

#define RADIO_TXEN_PORT IO_PORT_A
#define RADIO_TXEN_PIN  0

#endif
