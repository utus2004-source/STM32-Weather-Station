#include "EINK_WaveShare4_1.h"

//Pin configuration
/* E-PAPER DISPLAY */
static GPIO_TypeDef * const EINK_CS_PORT= GPIOA;
static const uint16_t EINK_CS_PIN = GPIO_PIN_11;

static GPIO_TypeDef * const EINK_DC_PORT = GPIOA;
static const uint16_t EINK_DC_PIN = GPIO_PIN_12;

static GPIO_TypeDef * const EINK_BUSY_PORT = GPIOA;
static const uint16_t EINK_BUSY_PIN = GPIO_PIN_9;

static GPIO_TypeDef * const EINK_RES_PORT = GPIOA;
static const uint16_t EINK_RES_PIN = GPIO_PIN_9;


// Function configuration
static const uint32_t timeout = 500;
static const uint8_t buffer_COMMAND_size = 1;// size of the message we send 1 byte
static const uint16_t bsy_timout = 16000; // 14s timeout max refresh rate in E-ink display

/**
 * @brief Sends command to E-INK display.
 * @param hspi Pointer to the SPI handle.
 * @param command is the command that we want send to display
 * @return HAL_OK       -> operation successful
 *         HAL_BUSY     -> SPI peripheral busy (another transfer in progress)
 *         HAL_TIMEOUT  -> operation did not complete within the timeout
 */
HAL_StatusTypeDef SND_Command(SPI_HandleTypeDef *hspi,const uint8_t *command){


	return HAL_SPI_Transmit(hspi, command, buffer_COMMAND_size, timeout);

	}
/**
 * @brief Sends data to E-INK display.
 * @param hspi Pointer to the SPI handle.
 * @param data is the data that we want send to display
 * @return HAL_OK       -> operation successful
 *         HAL_BUSY     -> SPI peripheral busy (another transfer in progress)
 *         HAL_TIMEOUT  -> operation did not complete within the timeout
 */
HAL_StatusTypeDef SND_Data(SPI_HandleTypeDef *hspi,const uint8_t *data,const uint16_t data_size ){

	return HAL_SPI_Transmit(hspi, data, data_size, timeout);

}

/**
 * @brief send Data and command to E-ink display.
 * @param hspi Pointer to the SPI handle.
 * @param data is the value that we want send to display
 * @param mode is for choosing if  we want to send command or data
 * 			'D' ->	data
 * 			'C' -> command
 * @param data_size is the size of data that we want to send for command write 1
 * @return HAL_OK       -> operation successful
 *         HAL_BUSY     -> SPI peripheral busy (another transfer in progress)
 *         HAL_TIMEOUT  -> operation did not complete within the timeout
 *         HAL_ERROR    -> Wrong mode selected
 */
HAL_StatusTypeDef Data_Transfer(SPI_HandleTypeDef /* USER CODE BEGIN 4 */
*hspi,const uint8_t *data,char mode,const uint16_t data_size){

	HAL_StatusTypeDef status;

	// Selection of mode
	switch(mode) {

	case 'C':

		HAL_GPIO_WritePin(EINK_CS_PORT, EINK_CS_PIN, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(EINK_DC_PORT, EINK_DC_PIN, GPIO_PIN_RESET);
		status = SND_Command(hspi, data);
		HAL_GPIO_WritePin(EINK_CS_PORT, EINK_CS_PIN, GPIO_PIN_SET);

		break ;

	case 'D':
		HAL_GPIO_WritePin(EINK_CS_PORT, EINK_CS_PIN, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(EINK_DC_PORT, EINK_DC_PIN, GPIO_PIN_SET);
		status = SND_Data(hspi, data,data_size);
		HAL_GPIO_WritePin(EINK_CS_PORT, EINK_CS_PIN, GPIO_PIN_SET);
		break ;

	 default:

		 status = HAL_ERROR;
		 break;
	}
	//Status of function
	return status;
}

/**
 * @brief check if E-ink display ended it's job.
 * @return HAL_OK       -> operation successful
 *         HAL_TIMEOUT  -> operation did not complete within the timeout
 */
HAL_StatusTypeDef Wait_BSY (){

	uint32_t bsy_timeout = 0;
	uint32_t tick = HAL_GetTick();


	while(HAL_GPIO_ReadPin(EINK_BUSY_PORT, EINK_BUSY_PIN) == GPIO_PIN_SET){

		bsy_timeout = (HAL_GetTick() -tick);

		if (bsy_timeout  >= bsy_timout ) {

			return HAL_TIMEOUT;
		}
	}

	return HAL_OK;
}




