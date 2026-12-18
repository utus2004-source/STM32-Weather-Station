#ifndef EINK_WaveShare4_1 // include guard
#define EINK_WaveShare4_1
#include "stm32l4xx_hal.h"

//Drive for E-INK display

//STATE MACHINE STRUCTURE FOR SENDIG DATA AND COMMAND
typedef struct {

	HAL_StatusTypeDef status;
	uint8_t sequence;

}SEQW_STATUS;

HAL_StatusTypeDef SND_Command(SPI_HandleTypeDef *hspi,const uint8_t *command);
HAL_StatusTypeDef SND_Data(SPI_HandleTypeDef *hspi,const uint8_t *data,const uint16_t data_size);
HAL_StatusTypeDef Data_Transfer(SPI_HandleTypeDef *hspi,
		const uint8_t *data,
		char mode,
		const uint16_t data_size);
HAL_StatusTypeDef Wait_BSY(void);
HAL_StatusTypeDef Res_EINK(void);
SEQW_STATUS Load_CFG (SPI_HandleTypeDef *hspi);
SEQW_STATUS Load_IM_AND_UP (SPI_HandleTypeDef *hspi ,const uint8_t *Displaybuffer, uint16_t data_size );
#endif
