#ifndef GOOFYHAL_SX1262_SX1262_H
#define GOOFYHAL_SX1262_SX1262_H

#include <config.h>
#include <stddef.h>
#include <stdint.h>
#include "definitions.h"

SX1262_COMMAND_STATUS SX1262_DecodeCommandStatus(uint8_t status);
SX1262_CHIP_MODE SX1262_DecodeChipMode(uint8_t status);

// state machine
void SX1262_SetSleep(uint8_t *debug_buffer, SX1262_SLEEP_RTC sleep_rtc, SX1262_SLEEP_START sleep_start);
void SX1262_SetStandby(uint8_t *debug_buffer, SX1262_STANDBY_MODE standby_mode);
void SX1262_SetFs(void);
void SX1262_SetTx(uint8_t *debug_buffer, uint32_t timeout);
void SX1262_SetRx(uint8_t *debug_buffer, uint32_t timeout);
void SX1262_StopTimerOnPreamble(uint8_t *debug_buffer, SX1262_STOP_TIMER_MODE mode);
void SX1262_SetRxDutyCycle(uint8_t *debug_buffer, uint32_t rx_period, uint32_t sleep_period);
void SX1262_SetCad(void);
void SX1262_SetTxContinuousWave(void);
void SX1262_SetTxInfinitePreamble(void);
void SX1262_SetRegulatorMode(uint8_t *debug_buffer, SX1262_REGULATOR_MODE mode);
void SX1262_Calibrate(uint8_t *debug_buffer, uint8_t calibration_mask);
void SX1262_CalibrateImage(uint8_t *debug_buffer, uint8_t freq1, uint8_t freq2);
void SX1262_SetPaConfig(uint8_t *debug_buffer, uint8_t pa_duty_cycle, uint8_t hp_max);
void SX1262_SetRxTxFallbackMode(uint8_t *debug_buffer, SX1262_FALLBACK_MODE mode);

// register logic
void    SX1262_WriteRegister(uint8_t *debug_buffer, uint16_t address, const uint8_t *data, uint32_t length);
uint8_t SX1262_ReadRegister(uint16_t address, uint8_t *data, uint32_t length);
void    SX1262_WriteBuffer(uint8_t *debug_buffer, uint8_t offset, const uint8_t *data, uint32_t length);
uint8_t SX1262_ReadBuffer(uint8_t offset, uint8_t *data, uint32_t length);

// IRQ / DIO interrupts
void    SX1262_SetDioIrqParams(uint8_t *debug_buffer, uint16_t irq_mask, uint16_t dio1_mask, uint16_t dio2_mask, uint16_t dio3_mask);
uint8_t SX1262_GetIrqStatus(uint16_t *irq_status);
void    SX1262_ClearIrqStatus(uint8_t *debug_buffer, uint16_t irq_mask);
void    SX1262_SetDio2AsRfSwitchCtrl(uint8_t *debug_buffer, SX1262_SWITCH enable);
void    SX1262_SetDio3AsTcxoCtrl(uint8_t *debug_buffer, SX1262_TCXO_VOLTAGE voltage, uint32_t delay);

// chip config
void    SX1262_SetRfFrequency(uint8_t *debug_buffer, uint32_t frequency_hz);
void    SX1262_SetPacketType(uint8_t *debug_buffer, SX1262_PACKET_TYPE packet_type);
uint8_t SX1262_GetPacketType(SX1262_PACKET_TYPE *packet_type);
void    SX1262_SetTxParams(uint8_t *debug_buffer, int8_t power_dbm, SX1262_RAMP_TIME ramp_time);

void SX1262_SetGfskModulationParams(uint8_t *debug_buffer, uint32_t bitrate_bps, SX1262_GFSK_SHAPE shape, SX1262_GFSK_BANDWIDTH bandwidth, uint32_t deviation_hz);
void SX1262_SetLoraModulationParams(uint8_t *debug_buffer, SX1262_LORA_SF sf, SX1262_LORA_BANDWIDTH bandwidth, SX1262_LORA_CODING_RATE coding_rate, SX1262_SWITCH low_data_rate_optimize);

void SX1262_SetGfskPacketParams(uint8_t *debug_buffer, uint16_t preamble_length, SX1262_GFSK_PREAMBLE_DETECTOR preamble_detector, uint8_t sync_word_length, SX1262_GFSK_ADDRESS_FILTER address_filter, SX1262_GFSK_PACKET_FORMAT packet_format, uint8_t payload_length, SX1262_GFSK_CRC crc, SX1262_SWITCH whitening);
void SX1262_SetLoraPacketParams(uint8_t *debug_buffer, uint16_t preamble_length, SX1262_LORA_HEADER header, uint8_t payload_length, SX1262_SWITCH crc, SX1262_LORA_IQ iq);

void SX1262_SetCadParams(uint8_t *debug_buffer, SX1262_CAD_SYMBOLS symbols, uint8_t detection_peak, uint8_t detection_min, SX1262_CAD_EXIT_MODE exit_mode, uint32_t timeout);
void SX1262_SetBufferBaseAddress(uint8_t *debug_buffer, uint8_t tx_base, uint8_t rx_base);
void SX1262_SetLoraSymbNumTimeout(uint8_t *debug_buffer, uint8_t symbols);

// debug stuff
uint8_t SX1262_GetStatus(void);
uint8_t SX1262_GetRxBufferStatus(uint8_t *payload_length, uint8_t *start_pointer);
uint8_t SX1262_GetPacketStatus(uint8_t data[3]);
uint8_t SX1262_GetRssiInst(uint8_t *rssi);
uint8_t SX1262_GetStats(uint16_t *received, uint16_t *crc_errors, uint16_t *length_or_header_errors);
void    SX1262_ResetStats(uint8_t *debug_buffer);
uint8_t SX1262_GetDeviceErrors(uint16_t *errors);
void    SX1262_ClearDeviceErrors(uint8_t *debug_buffer);


#endif
