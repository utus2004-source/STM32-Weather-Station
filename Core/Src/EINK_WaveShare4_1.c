#include "EINK_WaveShare4_1.h"

//Pin configuration
/* E-PAPER DISPLAY */
static GPIO_TypeDef * const EINK_CS_PORT= GPIOA;
static const uint16_t EINK_CS_PIN = GPIO_PIN_11;

static GPIO_TypeDef * const EINK_DC_PORT = GPIOA;
static const uint16_t EINK_DC_PIN = GPIO_PIN_12;


// Function configuration
static const uint32_t timeout = 500;
static const uint8_t buffer_COMMAND_size = 1; // size of the message we send 1 byte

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
 * @brief Sends command to E-INK display.
 * @param hspi Pointer to the SPI handle.
 * @param command is the command that we want send to display
 * @return HAL_OK       -> operation successful
 *         HAL_BUSY     -> SPI peripheral busy (another transfer in progress)
 *         HAL_TIMEOUT  -> operation did not complete within the timeout
 */
HAL_StatusTypeDef Data_Transfer(SPI_HandleTypeDef *hspi,const uint8_t *data,char mode,const uint16_t data_size){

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






