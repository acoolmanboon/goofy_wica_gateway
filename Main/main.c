#include <stdio.h>

#include "main.h"

#include "../GoofyHAL_STM32F1XX/include.h"
#include "../sx1262/src/sx126x.h"

#define SX1262_WAIT_BUSY() while(!READ_IO_PORT(LCC68_BUSY_PORT, LCC68_BUSY_PIN)) {}

void USART1_Write(char ch) {
    while (!(USART1->SR & USART_SR_TXE));
    USART1->DR = (ch & 0xFF);
}

void USART1_SendString(char *str) {
    while (*str) {
        USART1_Write(*str++);
    }
}

void USART1_IRQHandler(void) {
    if (USART1->SR & USART_SR_RXNE) {
        uint8_t received_data = USART1->DR;
        USART1_Write(received_data);
    }
}

void ENABLE_TX(void) {
	CLEAR_IO_PORT(LCC68_RXEN_PORT, LCC68_RXEN_PIN);
	WRITE_IO_PORT(LCC68_TXEN_PORT, LCC68_TXEN_PIN);
}

void ENABLE_RX(void) {
	CLEAR_IO_PORT(LCC68_TXEN_PORT, LCC68_TXEN_PIN);
	WRITE_IO_PORT(LCC68_RXEN_PORT, LCC68_RXEN_PIN);
}

int main(void)
{    
	// Setup HSE to be used as PLL to set a 72MHz clock
	ENABLE_OSCILLATOR(CLOCK_OSCILLATOR_OFFSET_HSE);

	PLL_CONFIGURE(
			APB_PRESCALER_2,
			APB_PRESCALER_1,
			AHB_PRESCALER_1,
			PLL_MULTIPLIER_9,
			PLL_CLOCK_SOURCE_HSE,
			PLL_HSE_DIVIDER_1
	);

	SET_FLASH_ACCESS_CONFIG(FLASH_ACCESS_CONFIG_TWO_WAIT_STATES_PREFETCH_ON);

	ENABLE_OSCILLATOR(CLOCK_OSCILLATOR_OFFSET_PLL);
	SWITCH_SYSTEM_CLOCK(CLOCK_OSCILLATOR_PLL);

	// setup systick 4 delays
	SYSTICK_INIT(72000000UL);

	// enable the debugging ports
	ENABLE_IO_PORT(IDK_PORT); // ENABLE GPIOB
	SETUP_IO_PORT(IDK_PORT, LED_PIN, IO_PORT_MODE_OUTPUT_2MHZ, IO_PORT_CONFIG_OUTPUT_PUSH_PULL);
	SETUP_IO_PORT(IDK_PORT, KEY_PIN, IO_PORT_MODE_INPUT, IO_PORT_CONFIG_INPUT_PULL_UP);

	WRITE_IO_PORT(IDK_PORT, LED_PIN);

	// setup USART and send text
	ENABLE_IO_PORT(USART_PORT);
	SETUP_IO_PORT(USART_PORT, USART_TX_PIN, IO_PORT_MODE_OUTPUT_50MHZ, IO_PORT_CONFIG_OUTPUT_ALTERNATE_PUSH_PULL);
	SETUP_IO_PORT(USART_PORT, USART_RX_PIN, IO_PORT_MODE_INPUT, IO_PORT_CONFIG_INPUT_FLOATING);

	POWER_ON_USART();
	SET_USART_BAUD_RATE_RAW(0x271); // 115200 baud

	ENABLE_USART();
	ENABLE_USART_TRANSMITTER();
	ENABLE_USART_RECEIVER();

	USART1->CR1 |= USART_CR1_RXNEIE; // enable interrupt
	NVIC_EnableIRQ(USART1_IRQn);

	USART1_SendString("Hello, senpai.. HUH?! WHAT? Me- Liking YOU?! HMPH! Seriously? You really think I would like a BAKA like you? W-What? O-Okay.. Fine.. Maybe I do like you a little bit, baka. BUT NOT THAT MUCH!! \n\r");

	// time for pain LORAA!!!!
	// honestly on making it so that you can setup a bunch of pins at once but this is already overkill
	// maybe when i actually transmit something
	SETUP_IO_PORT(LCC68_BUSY_PORT, LCC68_BUSY_PIN, IO_PORT_MODE_INPUT, IO_PORT_CONFIG_INPUT_PULL_UP);
	SX1262_WAIT_BUSY()
	SETUP_IO_PORT(LCC68_NRST_PORT, LCC68_NRST_PIN, IO_PORT_MODE_OUTPUT_50MHZ, IO_PORT_CONFIG_OUTPUT_PUSH_PULL);
	SETUP_IO_PORT(LCC68_RXEN_PORT, LCC68_RXEN_PIN, IO_PORT_MODE_OUTPUT_50MHZ, IO_PORT_CONFIG_OUTPUT_PUSH_PULL);
	SETUP_IO_PORT(LCC68_TXEN_PORT, LCC68_TXEN_PIN, IO_PORT_MODE_OUTPUT_50MHZ, IO_PORT_CONFIG_OUTPUT_PUSH_PULL);

	WRITE_IO_PORT(LCC68_NRST_PORT, LCC68_NRST_PIN);
	WRITE_IO_PORT(LCC68_RXEN_PORT, LCC68_RXEN_PIN);
	WRITE_IO_PORT(LCC68_TXEN_PORT, LCC68_TXEN_PIN);
	SYSTICK_DELAY_MS(20);

    sx126x_reset(NULL);
    sx126x_wakeup(NULL);

    sx126x_set_standby(NULL, SX126X_STANDBY_CFG_RC);
    sx126x_set_standby(NULL, SX126X_STANDBY_CFG_XOSC);

    sx126x_set_reg_mode(NULL, SX126X_REG_MODE_DCDC);

    sx126x_set_buffer_base_address(NULL,0x00,0x00);

	sx126x_set_pkt_type(NULL, SX126X_PKT_TYPE_LR_FHSS);
	sx126x_set_trimming_capacitor_values(NULL,0x4,0x2f);

    sx126x_mod_params_lora_t params = {
    		.bw = RADIO_BANDWIDTH,
			.sf = RADIO_SPREADING_FACTOR,
			.cr = RADIO_CODING_RATE,
			.ldro = RADIO_LDRO
    };
    sx126x_set_lora_mod_params(NULL, &params);


    sx126x_pkt_params_lora_t params2 = {
    		.crc_is_on = RADIO_CRC,
			.header_type = RADIO_HEADER,
			.invert_iq_is_on = 0,
			.pld_len_in_bytes = 0xFF,
			.preamble_len_in_symb = RADIO_PREAMBLE
    };
    sx126x_set_lora_pkt_params(NULL, &params2);

    sx126x_pa_cfg_params_t params3 = {
    		.device_sel = 0x00,
			.hp_max = 0x07,
			.pa_duty_cycle = 0x04,
			.pa_lut = 0x01
    };
    sx126x_set_pa_cfg(NULL, &params3);

    sx126x_set_dio_irq_params(NULL, SX126X_IRQ_RX_DONE | SX126X_IRQ_TX_DONE,SX126X_IRQ_RX_DONE | SX126X_IRQ_TX_DONE, SX126X_IRQ_NONE, SX126X_IRQ_NONE);
    sx126x_clear_irq_status(NULL, SX126X_IRQ_ALL);

	sx126x_set_tx_params(NULL, RADIO_TX_DBM, SX126X_RAMP_200_US);
	sx126x_set_rf_freq(NULL, RADIO_FREQ);

	sx126x_set_rx(NULL, 2);
	sx1262SetOperatingMode(MODE_RX);
	ENABLE_RX();

	SYSTICK_DELAY_MS(250);

	USART1_SendString("IT WORKS! \n\r");
	// test function : turn a LED on when you press the key
	while (1) {
		if (READ_IO_PORT(IDK_PORT, KEY_PIN)) {
			CLEAR_IO_PORT(IDK_PORT, LED_PIN);
		} else {
			WRITE_IO_PORT(IDK_PORT, LED_PIN);
		}
	}
}
