#ifndef GOOFYHAL_SX1262_SX1262_H
#define GOOFYHAL_SX1262_SX1262_H

#include <stddef.h>
#include <stdint.h>
#include "../config.h"

typedef enum {
    SX1262_OPCODE_SET_SLEEP                  = 0x84,
    SX1262_OPCODE_SET_STANDBY                = 0x80,
    SX1262_OPCODE_SET_FS                     = 0xC1,
    SX1262_OPCODE_SET_TX                     = 0x83,
    SX1262_OPCODE_SET_RX                     = 0x82,
    SX1262_OPCODE_STOP_TIMER_ON_PREAMBLE     = 0x9F,
    SX1262_OPCODE_SET_RX_DUTY_CYCLE          = 0x94,
    SX1262_OPCODE_SET_CAD                    = 0xC5,
    SX1262_OPCODE_SET_TX_CONTINUOUS_WAVE     = 0xD1,
    SX1262_OPCODE_SET_TX_INFINITE_PREAMBLE   = 0xD2,
    SX1262_OPCODE_SET_REGULATOR_MODE         = 0x96,
    SX1262_OPCODE_CALIBRATE                  = 0x89,
    SX1262_OPCODE_CALIBRATE_IMAGE            = 0x98,
    SX1262_OPCODE_SET_PA_CONFIG              = 0x95,
    SX1262_OPCODE_SET_RX_TX_FALLBACK_MODE    = 0x93,
    SX1262_OPCODE_WRITE_REGISTER             = 0x0D,
    SX1262_OPCODE_READ_REGISTER              = 0x1D,
    SX1262_OPCODE_WRITE_BUFFER               = 0x0E,
    SX1262_OPCODE_READ_BUFFER                = 0x1E,
    SX1262_OPCODE_SET_DIO_IRQ_PARAMS         = 0x08,
    SX1262_OPCODE_GET_IRQ_STATUS             = 0x12,
    SX1262_OPCODE_CLEAR_IRQ_STATUS           = 0x02,
    SX1262_OPCODE_SET_DIO2_AS_RF_SWITCH_CTRL = 0x9D,
    SX1262_OPCODE_SET_DIO3_AS_TCXO_CTRL      = 0x97,
    SX1262_OPCODE_SET_RF_FREQUENCY           = 0x86,
    SX1262_OPCODE_SET_PACKET_TYPE            = 0x8A,
    SX1262_OPCODE_GET_PACKET_TYPE            = 0x11,
    SX1262_OPCODE_SET_TX_PARAMS              = 0x8E,
    SX1262_OPCODE_SET_MODULATION_PARAMS      = 0x8B,
    SX1262_OPCODE_SET_PACKET_PARAMS          = 0x8C,
    SX1262_OPCODE_SET_CAD_PARAMS             = 0x88,
    SX1262_OPCODE_SET_BUFFER_BASE_ADDRESS    = 0x8F,
    SX1262_OPCODE_SET_LORA_SYMB_NUM_TIMEOUT  = 0xA0,
    SX1262_OPCODE_GET_STATUS                 = 0xC0,
    SX1262_OPCODE_GET_RX_BUFFER_STATUS       = 0x13,
    SX1262_OPCODE_GET_PACKET_STATUS          = 0x14,
    SX1262_OPCODE_GET_RSSI_INST              = 0x15,
    SX1262_OPCODE_GET_STATS                  = 0x10,
    SX1262_OPCODE_RESET_STATS                = 0x00,
    SX1262_OPCODE_GET_DEVICE_ERRORS          = 0x17,
    SX1262_OPCODE_CLEAR_DEVICE_ERRORS        = 0x07
} SX1262_OPCODE;

typedef enum {
    SX1262_DISABLE = 0,
    SX1262_ENABLE = 1
} SX1262_SWITCH;

typedef enum {
    SX1262_SLEEP_COLD = 0x00,
    SX1262_SLEEP_WARM = 0x04
} SX1262_SLEEP_START;

typedef enum {
    SX1262_SLEEP_RTC_OFF = 0x00,
    SX1262_SLEEP_RTC_ON = 0x01
} SX1262_SLEEP_RTC;

typedef enum {
    SX1262_STANDBY_RC = 0x00,
    SX1262_STANDBY_XOSC = 0x01
} SX1262_STANDBY_MODE;

typedef enum {
    SX1262_STOP_ON_SYNC_OR_HEADER = 0x00,
    SX1262_STOP_ON_PREAMBLE = 0x01
} SX1262_STOP_TIMER_MODE;

typedef enum {
    SX1262_REGULATOR_LDO = 0x00,
    SX1262_REGULATOR_DCDC = 0x01
} SX1262_REGULATOR_MODE;

typedef enum {
    SX1262_CAL_RC64K = 1 << 0,
    SX1262_CAL_RC13M = 1 << 1,
    SX1262_CAL_PLL = 1 << 2,
    SX1262_CAL_ADC_PULSE = 1 << 3,
    SX1262_CAL_ADC_BULK_N = 1 << 4,
    SX1262_CAL_ADC_BULK_P = 1 << 5,
    SX1262_CAL_IMAGE = 1 << 6,
    SX1262_CAL_ALL = 0x7F
} SX1262_CALIBRATION;

typedef enum {
    SX1262_FALLBACK_FS = 0x40,
    SX1262_FALLBACK_STANDBY_XOSC = 0x30,
    SX1262_FALLBACK_STANDBY_RC = 0x20
} SX1262_FALLBACK_MODE;

typedef enum {
    SX1262_IRQ_TX_DONE = 1 << 0,
    SX1262_IRQ_RX_DONE = 1 << 1,
    SX1262_IRQ_PREAMBLE_DETECTED = 1 << 2,
    SX1262_IRQ_SYNC_WORD_VALID = 1 << 3,
    SX1262_IRQ_HEADER_VALID = 1 << 4,
    SX1262_IRQ_HEADER_ERROR = 1 << 5,
    SX1262_IRQ_CRC_ERROR = 1 << 6,
    SX1262_IRQ_CAD_DONE = 1 << 7,
    SX1262_IRQ_CAD_DETECTED = 1 << 8,
    SX1262_IRQ_TIMEOUT = 1 << 9,
    SX1262_IRQ_ALL = 0x03FF
} SX1262_IRQ;

typedef enum {
    SX1262_TCXO_1_6V = 0x00,
    SX1262_TCXO_1_7V = 0x01,
    SX1262_TCXO_1_8V = 0x02,
    SX1262_TCXO_2_2V = 0x03,
    SX1262_TCXO_2_4V = 0x04,
    SX1262_TCXO_2_7V = 0x05,
    SX1262_TCXO_3_0V = 0x06,
    SX1262_TCXO_3_3V = 0x07
} SX1262_TCXO_VOLTAGE;

typedef enum {
    SX1262_PACKET_GFSK = 0x00,
    SX1262_PACKET_LORA = 0x01
} SX1262_PACKET_TYPE;

typedef enum {
    SX1262_RAMP_10_US = 0x00,
    SX1262_RAMP_20_US = 0x01,
    SX1262_RAMP_40_US = 0x02,
    SX1262_RAMP_80_US = 0x03,
    SX1262_RAMP_200_US = 0x04,
    SX1262_RAMP_800_US = 0x05,
    SX1262_RAMP_1700_US = 0x06,
    SX1262_RAMP_3400_US = 0x07
} SX1262_RAMP_TIME;

typedef enum {
    SX1262_GFSK_SHAPE_NONE = 0x00,
    SX1262_GFSK_SHAPE_BT_0_3 = 0x08,
    SX1262_GFSK_SHAPE_BT_0_5 = 0x09,
    SX1262_GFSK_SHAPE_BT_0_7 = 0x0A,
    SX1262_GFSK_SHAPE_BT_1_0 = 0x0B
} SX1262_GFSK_SHAPE;

typedef enum {
    SX1262_GFSK_BW_4800 = 0x1F,
    SX1262_GFSK_BW_5800 = 0x17,
    SX1262_GFSK_BW_7300 = 0x0F,
    SX1262_GFSK_BW_9700 = 0x1E,
    SX1262_GFSK_BW_11700 = 0x16,
    SX1262_GFSK_BW_14600 = 0x0E,
    SX1262_GFSK_BW_19500 = 0x1D,
    SX1262_GFSK_BW_23400 = 0x15,
    SX1262_GFSK_BW_29300 = 0x0D,
    SX1262_GFSK_BW_39000 = 0x1C,
    SX1262_GFSK_BW_46900 = 0x14,
    SX1262_GFSK_BW_58600 = 0x0C,
    SX1262_GFSK_BW_78200 = 0x1B,
    SX1262_GFSK_BW_93800 = 0x13,
    SX1262_GFSK_BW_117300 = 0x0B,
    SX1262_GFSK_BW_156200 = 0x1A,
    SX1262_GFSK_BW_187200 = 0x12,
    SX1262_GFSK_BW_234300 = 0x0A,
    SX1262_GFSK_BW_312000 = 0x19,
    SX1262_GFSK_BW_373600 = 0x11,
    SX1262_GFSK_BW_467000 = 0x09
} SX1262_GFSK_BANDWIDTH;

typedef enum {
    SX1262_LORA_SF5 = 0x05,
    SX1262_LORA_SF6 = 0x06,
    SX1262_LORA_SF7 = 0x07,
    SX1262_LORA_SF8 = 0x08,
    SX1262_LORA_SF9 = 0x09,
    SX1262_LORA_SF10 = 0x0A,
    SX1262_LORA_SF11 = 0x0B,
    SX1262_LORA_SF12 = 0x0C
} SX1262_LORA_SF;

typedef enum {
    SX1262_LORA_BW_007 = 0x00,
    SX1262_LORA_BW_010 = 0x08,
    SX1262_LORA_BW_015 = 0x01,
    SX1262_LORA_BW_020 = 0x09,
    SX1262_LORA_BW_031 = 0x02,
    SX1262_LORA_BW_041 = 0x0A,
    SX1262_LORA_BW_062 = 0x03,
    SX1262_LORA_BW_125 = 0x04,
    SX1262_LORA_BW_250 = 0x05,
    SX1262_LORA_BW_500 = 0x06
} SX1262_LORA_BANDWIDTH;

typedef enum {
    SX1262_LORA_CR_4_5 = 0x01,
    SX1262_LORA_CR_4_6 = 0x02,
    SX1262_LORA_CR_4_7 = 0x03,
    SX1262_LORA_CR_4_8 = 0x04
} SX1262_LORA_CODING_RATE;

typedef enum {
    SX1262_GFSK_PREAMBLE_OFF = 0x00,
    SX1262_GFSK_PREAMBLE_8_BITS = 0x04,
    SX1262_GFSK_PREAMBLE_16_BITS = 0x05,
    SX1262_GFSK_PREAMBLE_24_BITS = 0x06,
    SX1262_GFSK_PREAMBLE_32_BITS = 0x07
} SX1262_GFSK_PREAMBLE_DETECTOR;

typedef enum {
    SX1262_GFSK_ADDRESS_OFF = 0x00,
    SX1262_GFSK_ADDRESS_NODE = 0x01,
    SX1262_GFSK_ADDRESS_NODE_BROADCAST = 0x02
} SX1262_GFSK_ADDRESS_FILTER;

typedef enum {
    SX1262_GFSK_PACKET_FIXED = 0x00,
    SX1262_GFSK_PACKET_VARIABLE = 0x01
} SX1262_GFSK_PACKET_FORMAT;

typedef enum {
    SX1262_GFSK_CRC_1_BYTE = 0x00,
    SX1262_GFSK_CRC_OFF = 0x01,
    SX1262_GFSK_CRC_2_BYTES = 0x02,
    SX1262_GFSK_CRC_1_BYTE_INVERTED = 0x04,
    SX1262_GFSK_CRC_2_BYTES_INVERTED = 0x06
} SX1262_GFSK_CRC;

typedef enum {
    SX1262_LORA_HEADER_EXPLICIT = 0x00,
    SX1262_LORA_HEADER_IMPLICIT = 0x01
} SX1262_LORA_HEADER;

typedef enum {
    SX1262_LORA_IQ_STANDARD = 0x00,
    SX1262_LORA_IQ_INVERTED = 0x01
} SX1262_LORA_IQ;

typedef enum {
    SX1262_CAD_1_SYMBOL = 0x00,
    SX1262_CAD_2_SYMBOLS = 0x01,
    SX1262_CAD_4_SYMBOLS = 0x02,
    SX1262_CAD_8_SYMBOLS = 0x03,
    SX1262_CAD_16_SYMBOLS = 0x04
} SX1262_CAD_SYMBOLS;

typedef enum {
    SX1262_TIMEOUT_NONE = 0x000000,
    SX1262_RX_TIMEOUT_CONTINUOUS = 0xFFFFFF
} SX1262_TIMEOUT;

typedef enum {
    SX1262_CAD_ONLY = 0x00,
    SX1262_CAD_RX = 0x01
} SX1262_CAD_EXIT_MODE;

typedef enum {
    SX1262_ERROR_RC64K_CAL = 1 << 0,
    SX1262_ERROR_RC13M_CAL = 1 << 1,
    SX1262_ERROR_PLL_CAL = 1 << 2,
    SX1262_ERROR_ADC_CAL = 1 << 3,
    SX1262_ERROR_IMAGE_CAL = 1 << 4,
    SX1262_ERROR_XOSC_START = 1 << 5,
    SX1262_ERROR_PLL_LOCK = 1 << 6,
    SX1262_ERROR_PA_RAMP = 1 << 8
} SX1262_DEVICE_ERROR;

// the comments below are the description from sx1262 datasheet
typedef enum {
	SX1262_COMMAND_STATUS_RESERVED = 0x0,

	SX1262_COMMAND_STATUS_DATA_AVAILABLE_TO_HOST = 0x2,
	// A packet has been successfully received and data can be retrieved
	SX1262_COMMAND_STATUS_TIMEOUT = 0x3,
	// A transaction from host took too long to complete and triggered an internal watchdog. The watchdog mechanism can be disabled by host; it is meant to ensure all outcomes are flagged to the host MCU.
	SX1262_COMMAND_STATUS_PROCESSING_ERROR = 0x0,
	// Processor was unable to process command either because of an invalid opcode or because an incorrect number of parameters has been provided.
	SX1262_COMMAND_STATUS_FAILED_TO_EXECUTE = 0x0,
	// The command was successfully processed, however the chip could not execute the command; for instance it was unable to enter the specified device mode or send the requested data
	SX1262_COMMAND_STATUS_TX_DONE
	// The transmission of the current packet has been terminated
} SX1262_COMMAND_STATUS;

typedef enum {
	SX1262_CHIP_MODE_UNUSED = 0x0,

	SX1262_CHIP_MODE_STDBY_RC = 0x10,
	// Standby mode, using the RC oscillator.
	SX1262_CHIP_MODE_STDBY_XOSC = 0x18,
	// Standby mode, using the external crystal oscillator
	SX1262_CHIP_MODE_FS = 0x20,
	// Radio is in frequency synthesis mode.
	SX1262_CHIP_MODE_RX = 0x28,
	// Radio is in receive mode.
	SX1262_CHIP_MODE_TX = 0x30,
	// Radio is in transmitting mode.
} SX1262_CHIP_MODE;

static inline SX1262_COMMAND_STATUS SX1262_DecodeCommandStatus(uint8_t status) {
    return (SX1262_COMMAND_STATUS)((status >> 1) & 0x07U);
}

static inline SX1262_CHIP_MODE SX1262_DecodeChipMode(uint8_t status) {
    return (SX1262_CHIP_MODE)((status >> 4) & 0x07U);
}

static inline void SX1262_WAIT_READY(void) {
    while (SX1262_READ_BUSY()) {}
}

static inline void SX1262_RESET(void) {
	SX1262_RESET_ON();
	SX1262_DELAY_US(500);
	SX1262_RESET_OFF();
}

static inline void SX1262_WAKE(void) {
    SX1262_CS_LOW();
    SX1262_DELAY_US(100);
    SX1262_WAIT_READY();
    SX1262_CS_HIGH();
    SX1262_DELAY_US(1);
}

static inline void SX1262_SEND_OPCODE(SX1262_OPCODE opcode) {
    SX1262_WAIT_READY();
    SX1262_CS_LOW();
    (void)SX1262_TRANSFER_BYTE((uint8_t)opcode);
    SX1262_CS_HIGH();
    SX1262_DELAY_US(1);
}

static inline void SX1262_WRITE_COMMAND(
    SX1262_OPCODE opcode,
    const uint8_t *params,
    uint8_t *debug_buffer,
    uint32_t length
) {
#ifndef SX1262_DEBUG
    (void)debug_buffer;
#endif

    SX1262_WAIT_READY();
    SX1262_CS_LOW();
    (void)SX1262_TRANSFER_BYTE((uint8_t)opcode);

    for (uint32_t i = 0; i < length; i++) {
        uint8_t received = SX1262_TRANSFER_BYTE(params[i]);

#ifdef SX1262_DEBUG
        if (debug_buffer != NULL) {
            debug_buffer[i] = received;
        }
#else
        (void)received;
#endif
    }

    SX1262_CS_HIGH();
    SX1262_DELAY_US(1);
}

static inline uint8_t SX1262_READ_COMMAND(
    SX1262_OPCODE opcode,
    uint8_t *buffer,
    uint32_t length
) {
    SX1262_WAIT_READY();
    SX1262_CS_LOW();
    (void)SX1262_TRANSFER_BYTE((uint8_t)opcode);

    uint8_t status = SX1262_TRANSFER_BYTE(0x00);

    for (uint32_t i = 0; i < length; i++) {
        buffer[i] = SX1262_TRANSFER_BYTE(0x00);
    }

    SX1262_CS_HIGH();
    SX1262_DELAY_US(1);
    return status;
}

static inline void SX1262_WRITE_U8(
    SX1262_OPCODE opcode,
    uint8_t value,
    uint8_t *debug_buffer
) {
    SX1262_WRITE_COMMAND(opcode, &value, debug_buffer, 1);
}

static inline void SX1262_WRITE_U16(
    SX1262_OPCODE opcode,
    uint16_t value,
    uint8_t *debug_buffer
) {
    uint8_t params[] = {
        (uint8_t)(value >> 8),
        (uint8_t)value
    };

    SX1262_WRITE_COMMAND(opcode, params, debug_buffer, sizeof(params));
}

static inline void SX1262_WRITE_U24(
    SX1262_OPCODE opcode,
    uint32_t value,
    uint8_t *debug_buffer
) {
    uint8_t params[] = {
        (uint8_t)(value >> 16),
        (uint8_t)(value >> 8),
        (uint8_t)value
    };

    SX1262_WRITE_COMMAND(opcode, params, debug_buffer, sizeof(params));
}

static inline void SX1262_SetSleep(
    uint8_t *debug_buffer,
    SX1262_SLEEP_RTC sleep_rtc,
    SX1262_SLEEP_START sleep_start
) {
    uint8_t params = (uint8_t)((uint8_t)sleep_rtc |
                               (uint8_t)sleep_start);

    SX1262_WRITE_COMMAND(
        SX1262_OPCODE_SET_SLEEP,
        &params,
        debug_buffer,
        1
    );

    SX1262_DELAY_US(500);
}

static inline void SX1262_SetStandby(
    uint8_t *debug_buffer,
    SX1262_STANDBY_MODE standby_mode
) {
    SX1262_WRITE_U8(
        SX1262_OPCODE_SET_STANDBY,
        (uint8_t)standby_mode,
        debug_buffer
    );
}

static inline void SX1262_SetFs(void) {
    SX1262_SEND_OPCODE(SX1262_OPCODE_SET_FS);
}

static inline void SX1262_SetTx(
    uint8_t *debug_buffer,
    uint32_t timeout
) {
    SX1262_WRITE_U24(SX1262_OPCODE_SET_TX, timeout, debug_buffer);
}

static inline void SX1262_SetRx(
    uint8_t *debug_buffer,
    uint32_t timeout
) {
    SX1262_WRITE_U24(SX1262_OPCODE_SET_RX, timeout, debug_buffer);
}

static inline void SX1262_StopTimerOnPreamble(
    uint8_t *debug_buffer,
    SX1262_STOP_TIMER_MODE mode
) {
    SX1262_WRITE_U8(
        SX1262_OPCODE_STOP_TIMER_ON_PREAMBLE,
        (uint8_t)mode,
        debug_buffer
    );
}

static inline void SX1262_SetRxDutyCycle(
    uint8_t *debug_buffer,
    uint32_t rx_period,
    uint32_t sleep_period
) {
    uint8_t params[] = {
        (uint8_t)(rx_period >> 16),
        (uint8_t)(rx_period >> 8),
        (uint8_t)rx_period,
        (uint8_t)(sleep_period >> 16),
        (uint8_t)(sleep_period >> 8),
        (uint8_t)sleep_period
    };

    SX1262_WRITE_COMMAND(
        SX1262_OPCODE_SET_RX_DUTY_CYCLE,
        params,
        debug_buffer,
        sizeof(params)
    );
}

static inline void SX1262_SetCad(void) {
    SX1262_SEND_OPCODE(SX1262_OPCODE_SET_CAD);
}

static inline void SX1262_SetTxContinuousWave(void) {
    SX1262_SEND_OPCODE(SX1262_OPCODE_SET_TX_CONTINUOUS_WAVE);
}

static inline void SX1262_SetTxInfinitePreamble(void) {
    SX1262_SEND_OPCODE(SX1262_OPCODE_SET_TX_INFINITE_PREAMBLE);
}

static inline void SX1262_SetRegulatorMode(
    uint8_t *debug_buffer,
    SX1262_REGULATOR_MODE mode
) {
    SX1262_WRITE_U8(
        SX1262_OPCODE_SET_REGULATOR_MODE,
        (uint8_t)mode,
        debug_buffer
    );
}

static inline void SX1262_Calibrate(
    uint8_t *debug_buffer,
    uint8_t calibration_mask
) {
    SX1262_WRITE_U8(
        SX1262_OPCODE_CALIBRATE,
        calibration_mask,
        debug_buffer
    );
}

static inline void SX1262_CalibrateImage(
    uint8_t *debug_buffer,
    uint8_t freq1,
    uint8_t freq2
) {
    uint8_t params[] = { freq1, freq2 };

    SX1262_WRITE_COMMAND(
        SX1262_OPCODE_CALIBRATE_IMAGE,
        params,
        debug_buffer,
        sizeof(params)
    );
}

static inline void SX1262_SetPaConfig(
    uint8_t *debug_buffer,
    uint8_t pa_duty_cycle,
    uint8_t hp_max
) {
    uint8_t params[] = {
        pa_duty_cycle,
        hp_max,
        0x00,
        0x01
    };

    SX1262_WRITE_COMMAND(
        SX1262_OPCODE_SET_PA_CONFIG,
        params,
        debug_buffer,
        sizeof(params)
    );
}

static inline void SX1262_SetRxTxFallbackMode(
    uint8_t *debug_buffer,
    SX1262_FALLBACK_MODE mode
) {
    SX1262_WRITE_U8(
        SX1262_OPCODE_SET_RX_TX_FALLBACK_MODE,
        (uint8_t)mode,
        debug_buffer
    );
}

static inline void SX1262_WriteRegister(
    uint8_t *debug_buffer,
    uint16_t address,
    const uint8_t *data,
    uint32_t length
) {
#ifndef SX1262_DEBUG
    (void)debug_buffer;
#endif

    SX1262_WAIT_READY();
    SX1262_CS_LOW();
    (void)SX1262_TRANSFER_BYTE(SX1262_OPCODE_WRITE_REGISTER);

    uint8_t received = SX1262_TRANSFER_BYTE((uint8_t)(address >> 8));

#ifdef SX1262_DEBUG
    if (debug_buffer != NULL) {
        debug_buffer[0] = received;
    }
#else
    (void)received;
#endif

    received = SX1262_TRANSFER_BYTE((uint8_t)address);

#ifdef SX1262_DEBUG
    if (debug_buffer != NULL) {
        debug_buffer[1] = received;
    }
#else
    (void)received;
#endif

    for (uint32_t i = 0; i < length; i++) {
        received = SX1262_TRANSFER_BYTE(data[i]);

#ifdef SX1262_DEBUG
        if (debug_buffer != NULL) {
            debug_buffer[i + 2U] = received;
        }
#else
        (void)received;
#endif
    }

    SX1262_CS_HIGH();
    SX1262_DELAY_US(1);
}

static inline uint8_t SX1262_ReadRegister(
    uint16_t address,
    uint8_t *data,
    uint32_t length
) {
    SX1262_WAIT_READY();
    SX1262_CS_LOW();

    (void)SX1262_TRANSFER_BYTE(SX1262_OPCODE_READ_REGISTER);
    (void)SX1262_TRANSFER_BYTE((uint8_t)(address >> 8));
    (void)SX1262_TRANSFER_BYTE((uint8_t)address);

    uint8_t status = SX1262_TRANSFER_BYTE(0x00);

    for (uint32_t i = 0; i < length; i++) {
        data[i] = SX1262_TRANSFER_BYTE(0x00);
    }

    SX1262_CS_HIGH();
    SX1262_DELAY_US(1);
    return status;
}

static inline void SX1262_WriteBuffer(
    uint8_t *debug_buffer,
    uint8_t offset,
    const uint8_t *data,
    uint32_t length
) {
#ifndef SX1262_DEBUG
    (void)debug_buffer;
#endif

    SX1262_WAIT_READY();
    SX1262_CS_LOW();

    (void)SX1262_TRANSFER_BYTE(SX1262_OPCODE_WRITE_BUFFER);
    uint8_t received = SX1262_TRANSFER_BYTE(offset);

#ifdef SX1262_DEBUG
    if (debug_buffer != NULL) {
        debug_buffer[0] = received;
    }
#else
    (void)received;
#endif

    for (uint32_t i = 0; i < length; i++) {
        received = SX1262_TRANSFER_BYTE(data[i]);

#ifdef SX1262_DEBUG
        if (debug_buffer != NULL) {
            debug_buffer[i + 1U] = received;
        }
#else
        (void)received;
#endif
    }

    SX1262_CS_HIGH();
    SX1262_DELAY_US(1);
}

static inline uint8_t SX1262_ReadBuffer(
    uint8_t offset,
    uint8_t *data,
    uint32_t length
) {
    SX1262_WAIT_READY();
    SX1262_CS_LOW();

    (void)SX1262_TRANSFER_BYTE(SX1262_OPCODE_READ_BUFFER);
    (void)SX1262_TRANSFER_BYTE(offset);

    uint8_t status = SX1262_TRANSFER_BYTE(0x00);

    for (uint32_t i = 0; i < length; i++) {
        data[i] = SX1262_TRANSFER_BYTE(0x00);
    }

    SX1262_CS_HIGH();
    SX1262_DELAY_US(1);
    return status;
}

static inline void SX1262_SetDioIrqParams(
    uint8_t *debug_buffer,
    uint16_t irq_mask,
    uint16_t dio1_mask,
    uint16_t dio2_mask,
    uint16_t dio3_mask
) {
    uint8_t params[] = {
        (uint8_t)(irq_mask >> 8),  (uint8_t)irq_mask,
        (uint8_t)(dio1_mask >> 8), (uint8_t)dio1_mask,
        (uint8_t)(dio2_mask >> 8), (uint8_t)dio2_mask,
        (uint8_t)(dio3_mask >> 8), (uint8_t)dio3_mask
    };

    SX1262_WRITE_COMMAND(
        SX1262_OPCODE_SET_DIO_IRQ_PARAMS,
        params,
        debug_buffer,
        sizeof(params)
    );
}

static inline uint8_t SX1262_GetIrqStatus(uint16_t *irq_status) {
    uint8_t data[2];

    uint8_t status = SX1262_READ_COMMAND(
        SX1262_OPCODE_GET_IRQ_STATUS,
        data,
        sizeof(data)
    );

    *irq_status = (uint16_t)(((uint16_t)data[0] << 8) | data[1]);
    return status;
}

static inline void SX1262_ClearIrqStatus(
    uint8_t *debug_buffer,
    uint16_t irq_mask
) {
    SX1262_WRITE_U16(
        SX1262_OPCODE_CLEAR_IRQ_STATUS,
        irq_mask,
        debug_buffer
    );
}

static inline void SX1262_SetDio2AsRfSwitchCtrl(
    uint8_t *debug_buffer,
    SX1262_SWITCH enable
) {
    SX1262_WRITE_U8(
        SX1262_OPCODE_SET_DIO2_AS_RF_SWITCH_CTRL,
        (uint8_t)enable,
        debug_buffer
    );
}

static inline void SX1262_SetDio3AsTcxoCtrl(
    uint8_t *debug_buffer,
    SX1262_TCXO_VOLTAGE voltage,
    uint32_t delay
) {
    uint8_t params[] = {
        (uint8_t)voltage,
        (uint8_t)(delay >> 16),
        (uint8_t)(delay >> 8),
        (uint8_t)delay
    };

    SX1262_WRITE_COMMAND(
        SX1262_OPCODE_SET_DIO3_AS_TCXO_CTRL,
        params,
        debug_buffer,
        sizeof(params)
    );
}

static inline void SX1262_SetRfFrequency(
    uint8_t *debug_buffer,
    uint32_t frequency_hz
) {
    uint32_t value = (uint32_t)(
        ((uint64_t)frequency_hz << 25) / UINT64_C(32000000)
    );

    uint8_t params[] = {
        (uint8_t)(value >> 24),
        (uint8_t)(value >> 16),
        (uint8_t)(value >> 8),
        (uint8_t)value
    };

    SX1262_WRITE_COMMAND(
        SX1262_OPCODE_SET_RF_FREQUENCY,
        params,
        debug_buffer,
        sizeof(params)
    );
}

static inline void SX1262_SetPacketType(
    uint8_t *debug_buffer,
    SX1262_PACKET_TYPE packet_type
) {
    SX1262_WRITE_U8(
        SX1262_OPCODE_SET_PACKET_TYPE,
        (uint8_t)packet_type,
        debug_buffer
    );
}

static inline uint8_t SX1262_GetPacketType(
    SX1262_PACKET_TYPE *packet_type
) {
    uint8_t data;

    uint8_t status = SX1262_READ_COMMAND(
        SX1262_OPCODE_GET_PACKET_TYPE,
        &data,
        1
    );

    *packet_type = (SX1262_PACKET_TYPE)data;
    return status;
}

static inline void SX1262_SetTxParams(
    uint8_t *debug_buffer,
    int8_t power_dbm,
    SX1262_RAMP_TIME ramp_time
) {
    uint8_t params[] = {
        (uint8_t)power_dbm,
        (uint8_t)ramp_time
    };

    SX1262_WRITE_COMMAND(
        SX1262_OPCODE_SET_TX_PARAMS,
        params,
        debug_buffer,
        sizeof(params)
    );
}

static inline void SX1262_SetGfskModulationParams(
    uint8_t *debug_buffer,
    uint32_t bitrate_bps,
    SX1262_GFSK_SHAPE shape,
    SX1262_GFSK_BANDWIDTH bandwidth,
    uint32_t deviation_hz
) {
    if (bitrate_bps == 0U) {
        return;
    }

    uint32_t bitrate = (uint32_t)(
        (UINT64_C(32) * UINT64_C(32000000)) / bitrate_bps
    );

    uint32_t deviation = (uint32_t)(
        ((uint64_t)deviation_hz << 25) / UINT64_C(32000000)
    );

    uint8_t params[] = {
        (uint8_t)(bitrate >> 16),
        (uint8_t)(bitrate >> 8),
        (uint8_t)bitrate,
        (uint8_t)shape,
        (uint8_t)bandwidth,
        (uint8_t)(deviation >> 16),
        (uint8_t)(deviation >> 8),
        (uint8_t)deviation
    };

    SX1262_WRITE_COMMAND(
        SX1262_OPCODE_SET_MODULATION_PARAMS,
        params,
        debug_buffer,
        sizeof(params)
    );
}

static inline void SX1262_SetLoraModulationParams(
    uint8_t *debug_buffer,
    SX1262_LORA_SF sf,
    SX1262_LORA_BANDWIDTH bandwidth,
    SX1262_LORA_CODING_RATE coding_rate,
    SX1262_SWITCH low_data_rate_optimize
) {
    uint8_t params[] = {
        (uint8_t)sf,
        (uint8_t)bandwidth,
        (uint8_t)coding_rate,
        (uint8_t)low_data_rate_optimize
    };

    SX1262_WRITE_COMMAND(
        SX1262_OPCODE_SET_MODULATION_PARAMS,
        params,
        debug_buffer,
        sizeof(params)
    );
}

static inline void SX1262_SetGfskPacketParams(
    uint8_t *debug_buffer,
    uint16_t preamble_length,
    SX1262_GFSK_PREAMBLE_DETECTOR preamble_detector,
    uint8_t sync_word_length,
    SX1262_GFSK_ADDRESS_FILTER address_filter,
    SX1262_GFSK_PACKET_FORMAT packet_format,
    uint8_t payload_length,
    SX1262_GFSK_CRC crc,
    SX1262_SWITCH whitening
) {
    uint8_t params[] = {
        (uint8_t)(preamble_length >> 8),
        (uint8_t)preamble_length,
        (uint8_t)preamble_detector,
        sync_word_length,
        (uint8_t)address_filter,
        (uint8_t)packet_format,
        payload_length,
        (uint8_t)crc,
        (uint8_t)whitening
    };

    SX1262_WRITE_COMMAND(
        SX1262_OPCODE_SET_PACKET_PARAMS,
        params,
        debug_buffer,
        sizeof(params)
    );
}

static inline void SX1262_SetLoraPacketParams(
    uint8_t *debug_buffer,
    uint16_t preamble_length,
    SX1262_LORA_HEADER header,
    uint8_t payload_length,
    SX1262_SWITCH crc,
    SX1262_LORA_IQ iq
) {
    uint8_t params[] = {
        (uint8_t)(preamble_length >> 8),
        (uint8_t)preamble_length,
        (uint8_t)header,
        payload_length,
        (uint8_t)crc,
        (uint8_t)iq
    };

    SX1262_WRITE_COMMAND(
        SX1262_OPCODE_SET_PACKET_PARAMS,
        params,
        debug_buffer,
        sizeof(params)
    );
}

static inline void SX1262_SetCadParams(
    uint8_t *debug_buffer,
    SX1262_CAD_SYMBOLS symbols,
    uint8_t detection_peak,
    uint8_t detection_min,
    SX1262_CAD_EXIT_MODE exit_mode,
    uint32_t timeout
) {
    uint8_t params[] = {
        (uint8_t)symbols,
        detection_peak,
        detection_min,
        (uint8_t)exit_mode,
        (uint8_t)(timeout >> 16),
        (uint8_t)(timeout >> 8),
        (uint8_t)timeout
    };

    SX1262_WRITE_COMMAND(
        SX1262_OPCODE_SET_CAD_PARAMS,
        params,
        debug_buffer,
        sizeof(params)
    );
}

static inline void SX1262_SetBufferBaseAddress(
    uint8_t *debug_buffer,
    uint8_t tx_base,
    uint8_t rx_base
) {
    uint8_t params[] = { tx_base, rx_base };

    SX1262_WRITE_COMMAND(
        SX1262_OPCODE_SET_BUFFER_BASE_ADDRESS,
        params,
        debug_buffer,
        sizeof(params)
    );
}

static inline void SX1262_SetLoraSymbNumTimeout(
    uint8_t *debug_buffer,
    uint8_t symbols
) {
    SX1262_WRITE_U8(
        SX1262_OPCODE_SET_LORA_SYMB_NUM_TIMEOUT,
        symbols,
        debug_buffer
    );
}

static inline uint8_t SX1262_GetStatus(void) {
    return SX1262_READ_COMMAND(SX1262_OPCODE_GET_STATUS, NULL, 0);
}

static inline uint8_t SX1262_GetRxBufferStatus(
    uint8_t *payload_length,
    uint8_t *start_pointer
) {
    uint8_t data[2];

    uint8_t status = SX1262_READ_COMMAND(
        SX1262_OPCODE_GET_RX_BUFFER_STATUS,
        data,
        sizeof(data)
    );

    *payload_length = data[0];
    *start_pointer = data[1];
    return status;
}

static inline uint8_t SX1262_GetPacketStatus(uint8_t data[3]) {
    return SX1262_READ_COMMAND(
        SX1262_OPCODE_GET_PACKET_STATUS,
        data,
        3
    );
}

static inline uint8_t SX1262_GetRssiInst(uint8_t *rssi) {
    return SX1262_READ_COMMAND(
        SX1262_OPCODE_GET_RSSI_INST,
        rssi,
        1
    );
}

static inline uint8_t SX1262_GetStats(
    uint16_t *received,
    uint16_t *crc_errors,
    uint16_t *length_or_header_errors
) {
    uint8_t data[6];

    uint8_t status = SX1262_READ_COMMAND(
        SX1262_OPCODE_GET_STATS,
        data,
        sizeof(data)
    );

    *received = (uint16_t)(((uint16_t)data[0] << 8) | data[1]);
    *crc_errors = (uint16_t)(((uint16_t)data[2] << 8) | data[3]);
    *length_or_header_errors =
        (uint16_t)(((uint16_t)data[4] << 8) | data[5]);

    return status;
}

static inline void SX1262_ResetStats(uint8_t *debug_buffer) {
    uint8_t params[6] = { 0 };

    SX1262_WRITE_COMMAND(
        SX1262_OPCODE_RESET_STATS,
        params,
        debug_buffer,
        sizeof(params)
    );
}

static inline uint8_t SX1262_GetDeviceErrors(uint16_t *errors) {
    uint8_t data[2];

    uint8_t status = SX1262_READ_COMMAND(
        SX1262_OPCODE_GET_DEVICE_ERRORS,
        data,
        sizeof(data)
    );

    *errors = (uint16_t)(((uint16_t)data[0] << 8) | data[1]);
    return status;
}

static inline void SX1262_ClearDeviceErrors(uint8_t *debug_buffer) {
    SX1262_WRITE_U16(
        SX1262_OPCODE_CLEAR_DEVICE_ERRORS,
        0,
        debug_buffer
    );
}

#endif
