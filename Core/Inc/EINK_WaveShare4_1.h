#ifndef EINK_WaveShare4_1 // include guard
#define EINK_WaveShare4_1
#include "stm32l4xx_hal.h"

//Drive for E-INK display

HAL_StatusTypeDef SND_Command(SPI_HandleTypeDef *hspi,const uint8_t *command);
HAL_StatusTypeDef SND_Data(SPI_HandleTypeDef *hspi,const uint8_t *data,const uint16_t data_size);
HAL_StatusTypeDef Data_Transfer(SPI_HandleTypeDef *hspi,
		const uint8_t *data,
		char mode,
		const uint16_t data_size);
HAL_StatusTypeDef Wait_BSY();
#endif
