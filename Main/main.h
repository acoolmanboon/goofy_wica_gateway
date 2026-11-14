#ifndef __MAIN_H
#define __MAIN_H

// radio parameters
#define RADIO_TX_DBM 5
#define RADIO_FREQ 922500000

#define RADIO_BANDWIDTH SX126X_LORA_BW_500
#define RADIO_SPREADING_FACTOR SX126X_LORA_SF5
#define RADIO_CODING_RATE SX126X_LORA_CR_4_5
#define RADIO_LDRO 0x00
#define RADIO_CRC 0
#define RADIO_HEADER SX126X_LORA_PKT_EXPLICIT
#define RADIO_PREAMBLE 6

// pinout
#define IDK_PORT IO_PORT_B // this is because the devboard has the KEY and LED both on the same port
#define LED_PIN 11
#define KEY_PIN 12

#define USART_PORT IO_PORT_A
#define USART_TX_PIN 9
#define USART_RX_PIN 10

#define LCC68_NSS_PORT   IO_PORT_A
#define LCC68_NSS_PIN    4

#define LCC68_SCK_PORT   IO_PORT_A
#define LCC68_SCK_PIN    5

#define LCC68_MOSI_PORT  IO_PORT_A
#define LCC68_MOSI_PIN   7

#define LCC68_MISO_PORT  IO_PORT_A
#define LCC68_MISO_PIN   6


#define LCC68_NRST_PORT IO_PORT_A
#define LCC68_NRST_PIN  3

#define LCC68_BUSY_PORT IO_PORT_A
#define LCC68_BUSY_PIN  2

#define LCC68_DIO1_PORT IO_PORT_C
#define LCC68_DIO1_PIN  15

#define LCC68_RXEN_PORT IO_PORT_A
#define LCC68_RXEN_PIN  1

#define LCC68_TXEN_PORT IO_PORT_A
#define LCC68_TXEN_PIN  0

#endif
