#include "VEML7700.h"


//global parameters
static const uint16_t timeout = 500;
static const uint16_t deviceaddres = 0x10;

//Initialization variables
const static uint16_t InitDataSize = 2 ;
const static uint16_t InitMeMAdress = 0x00;
const static uint16_t InitMemAddSize = 1;

/*
*@brief This function is responsible to check if sensor is working and send it's calibration
*@param i2c Pointer to the I2C handle.
*@param data is an pointer to VEML7700_HandleTypeDef handle
*@return HAL_OK       -> operation successful
*         HAL_ERROR    -> operation failed
*         HAL_BUSY     -> I2C peripheral busy (another transfer in progress)
*         HAL_TIMEOUT  -> operation did not complete within the timeout
*/
HAL_StatusTypeDef VEML7700_InitSensor(I2C_HandleTypeDef *hi2c,VEML7700_HandleTypeDef *data){

	HAL_StatusTypeDef status;
	uint8_t buffor[1];

	buffor[0] = data->ALS_CONF_0;


	status = HAL_I2C_Mem_Write(hi2c, deviceaddres, InitMeMAdress, InitMemAddSize, buffor, InitDataSize, timeout);


	return status;
}








