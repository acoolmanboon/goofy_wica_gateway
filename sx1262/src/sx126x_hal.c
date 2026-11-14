#include <sx126x_hal.h>
#include "sx126x.h"

#include "../../GoofyHAL_STM32F1XX/include.h"
#include "../../Main/main.h"


int sx126x_get_busy(void)
{
	return READ_IO_PORT(LCC68_BUSY_PORT,LCC68_BUSY_PIN);
}


sx126x_hal_status_t sx126x_hal_write(const void *context, const uint8_t *command, const uint16_t command_length,const uint8_t *data, const uint16_t data_length)
{
      while(sx126x_get_busy());   
	  CLEAR_IO_PORT(LCC68_NSS_PORT, LCC68_NSS_PIN);
      if(command_length > 0)
      {
    	  SPI_WRITE_BYTES((uint8_t *)command, command_length);
      }

      while(sx126x_get_busy());   
      
      if(data_length > 0)
      {
    	  SPI_WRITE_BYTES((uint8_t *)data,data_length);
      }
	  WRITE_IO_PORT(LCC68_NSS_PORT, LCC68_NSS_PIN);
	  return SX126X_HAL_STATUS_OK;
}

sx126x_hal_status_t sx126x_hal_read(const void *context, const uint8_t *command, const uint16_t command_length,uint8_t *data, const uint16_t data_length)
{          
      while(sx126x_get_busy());   
      CLEAR_IO_PORT(LCC68_NSS_PORT, LCC68_NSS_PIN);
      
      if(command_length > 0)
      {
        SPI_WRITE_BYTES((uint8_t *)command, command_length);
      }
      while(sx126x_get_busy());   
      
      if(data_length > 0)
      {
	    SPI_READ_BYTES((uint8_t *)data, data_length);
      }
      WRITE_IO_PORT(LCC68_NSS_PORT, LCC68_NSS_PIN);
	  return SX126X_HAL_STATUS_OK;
}

sx126x_hal_status_t sx126x_hal_reset(const void *context)
{
    while(sx126x_get_busy());   
    SYSTICK_DELAY_MS(20);
	CLEAR_IO_PORT(LCC68_NRST_PORT, LCC68_NRST_PIN);
	SYSTICK_DELAY_MS(50);
    WRITE_IO_PORT(LCC68_NRST_PORT, LCC68_NRST_PIN);
    SYSTICK_DELAY_MS(20);
    while(sx126x_get_busy());

	return SX126X_HAL_STATUS_OK;
}

sx126x_hal_status_t sx126x_hal_wakeup(const void* context)
{
      while(sx126x_get_busy());   
      uint8_t data[] = {0xc0,0x00};
      CLEAR_IO_PORT(LCC68_NSS_PORT, LCC68_NSS_PIN);
      SPI_WRITE_BYTES(data,2);
      WRITE_IO_PORT(LCC68_NSS_PORT, LCC68_NSS_PIN);
	  return SX126X_HAL_STATUS_OK;
}
