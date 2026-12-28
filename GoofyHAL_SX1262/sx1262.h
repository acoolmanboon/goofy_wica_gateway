#ifndef GOOFYHAL_SX1262_SX1262_H
#define GOOFYHAL_SX1262_SX1262_H

#include <stddef.h>
#include <stdint.h>
#include "config.h"
#include "definitions.h"

static inline SX1262_COMMAND_STATUS SX1262_DecodeCommandStatus(uint8_t status) {
    return (SX1262_COMMAND_STATUS)((status >> 1) & 0x07U);
}

static inline SX1262_CHIP_MODE SX1262_DecodeChipMode(uint8_t status) {
    return (SX1262_CHIP_MODE)((status >> 4) & 0x07U);
}

static inline void SX1262_SetSleep(uint8_t *debug_buffer, SX1262_SLEEP_RTC sleep_rtc, SX1262_SLEEP_START sleep_start) {
    SX1262_WRITE_U8(SX1262_OPCODE_SET_STANDBY, (uint8_t)(sleep_rtc | sleep_start), debug_buffer);
    SX1262_DELAY_US(500);
}

static inline void SX1262_SetStandby(uint8_t *debug_buffer, SX1262_STANDBY_MODE standby_mode) {
    SX1262_WRITE_U8(SX1262_OPCODE_SET_STANDBY, (uint8_t)standby_mode, debug_buffer);
}

static inline void SX1262_SetFs(void) {
    SX1262_SEND_OPCODE(SX1262_OPCODE_SET_FS);
}

static inline void SX1262_SetTx(uint8_t *debug_buffer, uint32_t timeout) {
    SX1262_WRITE_U24(SX1262_OPCODE_SET_TX, timeout, debug_buffer);
}

static inline void SX1262_SetRx(uint8_t *debug_buffer, uint32_t timeout) {
    SX1262_WRITE_U24(SX1262_OPCODE_SET_RX, timeout, debug_buffer);
}

static inline void SX1262_StopTimerOnPreamble(uint8_t *debug_buffer, SX1262_STOP_TIMER_MODE mode) {
    SX1262_WRITE_U8(SX1262_OPCODE_STOP_TIMER_ON_PREAMBLE, (uint8_t)mode, debug_buffer);
}

static inline void SX1262_SetRxDutyCycle(uint8_t *debug_buffer, uint32_t rx_period, uint32_t sleep_period) {
    SX1262_WRITE_U24_2(SX1262_OPCODE_SET_RX_DUTY_CYCLE, rx_period, sleep_period, debug_buffer);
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

static inline void SX1262_SetRegulatorMode(uint8_t *debug_buffer, SX1262_REGULATOR_MODE mode) {
    SX1262_WRITE_U8(SX1262_OPCODE_SET_REGULATOR_MODE, (uint8_t)mode, debug_buffer);
}

static inline void SX1262_Calibrate(uint8_t *debug_buffer, uint8_t calibration_mask) {
    SX1262_WRITE_U8(SX1262_OPCODE_CALIBRATE, calibration_mask, debug_buffer);
}

static inline void SX1262_CalibrateImage(uint8_t *debug_buffer, uint8_t freq1, uint8_t freq2) {
    uint8_t params[] = {freq1, freq2};
    SX1262_WRITE_COMMAND(SX1262_OPCODE_CALIBRATE_IMAGE, params, debug_buffer, sizeof(params));
}

static inline svoid SX1262_SetPaConfig(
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
