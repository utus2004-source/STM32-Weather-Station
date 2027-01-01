#include "VEML7700.h"


//global parameters
static const uint16_t timeout = 500;
static const uint16_t deviceaddres = 0x10 << 1;

//Initialization variables
const static uint16_t InitDataSize = 2 ;
const static uint16_t InitMeMAdress = 0x00;
const static uint16_t InitMemAddSize = 1;

//Receive ALS variables
const static uint16_t RCVAlsDataSize = 2 ;
const static uint16_t RCVAlsMeMAdress = 0x04;
const static uint16_t RTCAlsVMemAddSize = 1;

//Receive WHITE variables
const static uint16_t RCVWHDataSize = 2 ;
const static uint16_t RCVWHMeMAdress = 0x05;
const static uint16_t RTCWHVMemAddSize = 1;

//SND WHITE variables
const static uint16_t SNDDataSize = 2 ;
const static uint16_t SNDVMemAddSize = 1;
/*
*@brief This function is responsible to send configuration to sensor
*@param i2c Pointer to the I2C handle.
*@param data is an pointer to VEML7700_HandleTypeDef handle
*@return HAL_OK       -> operation successful
*         HAL_ERROR    -> operation failed
*         HAL_BUSY     -> I2C peripheral busy (another transfer in progress)
*         HAL_TIMEOUT  -> operation did not complete within the timeout
*/
HAL_StatusTypeDef VEML7700_InitSensor(I2C_HandleTypeDef *hi2c,VEML7700_HandleTypeDef *data){

	HAL_StatusTypeDef status;
	uint8_t buffor[2];

	if(hi2c == NULL ||data == NULL ){

		return HAL_ERROR;

	}
	// change uint16_t configuration to uint8_t
	buffor[0] = (uint8_t)(data->ALS_CONF_0 & 0x0FF);
	buffor[1] = (uint8_t)(data->ALS_CONF_0 >> 8);

	status = HAL_I2C_Mem_Write(hi2c, deviceaddres, InitMeMAdress, InitMemAddSize, buffor, InitDataSize, timeout);


	return status;
}
/*
*@brief This function is responsible to read data from sensor
*@param i2c Pointer to the I2C handle.
*@param data is an pointer to VEML7700_HandleTypeDef handle
*@return HAL_OK       -> operation successful
*         HAL_ERROR    -> operation failed
*         HAL_BUSY     -> I2C peripheral busy (another transfer in progress)
*         HAL_TIMEOUT  -> operation did not complete within the timeout
*/
HAL_StatusTypeDef VEML7700_RCV_Register(I2C_HandleTypeDef *hi2c ,VEML7700_HandleTypeDef *data){

	HAL_StatusTypeDef status;
	uint8_t buffor[2];

	if(hi2c == NULL ||data == NULL ){

		return HAL_ERROR;

	}

	status = HAL_I2C_Mem_Read(hi2c, deviceaddres, RCVAlsMeMAdress, RTCAlsVMemAddSize, buffor, RCVAlsDataSize, timeout);

	if (status != HAL_OK){

		return status;

	}

	if(status == HAL_OK){

		data->ALS = ((uint16_t)buffor[1] << 8) | buffor[0];

	}

	 buffor[0] = 0x00;
	 buffor[1] = 0x00;

	status = HAL_I2C_Mem_Read(hi2c, deviceaddres, RCVWHMeMAdress, RTCWHVMemAddSize, buffor, RCVWHDataSize, timeout);


	if(status == HAL_OK){

		data->WHITE = ((uint16_t)buffor[1] << 8) | buffor[0];

	}

	return status;
}
/*
*@brief This function is responsible to send data from sensor
*@param i2c Pointer to the I2C handle.
*@param DataToSend is an data tha we want to send to the sensor
*@param RegisterAdress is the register address tha we want to send the data
*@return HAL_OK       -> operation successful
*         HAL_ERROR    -> operation failed
*         HAL_BUSY     -> I2C peripheral busy (another transfer in progress)
*         HAL_TIMEOUT  -> operation did not complete within the timeout
*/
HAL_StatusTypeDef VEML7700_SND_Register(I2C_HandleTypeDef *hi2c ,uint16_t DataToSend,uint16_t RegisterAdress){

	HAL_StatusTypeDef status;
	uint8_t buffor[2];

	if(hi2c == NULL ){

		return HAL_ERROR;

	}
	// change uint16_t  to uint8_t
	buffor[0] = (uint8_t)(DataToSend & 0x0FF);
	buffor[1] = (uint8_t)(DataToSend >> 8);

	status = HAL_I2C_Mem_Write(hi2c, deviceaddres, RegisterAdress, SNDVMemAddSize, buffor,SNDDataSize,timeout);

	return status;
}
/*
*@brief This function calculates the lux. important you need t configurate teh resolution
*@param data is an pointer to VEML7700_HandleTypeDef handle
*@return calculated lux
*/
float VEML7700_CalcLux( VEML7700_HandleTypeDef *data){

	if(data == NULL ){

		return 0;

	}


	if (data->resolution <= 0.0f ) {

	    return 0;

	}

	float lux = (float)data->ALS  * data->resolution;




	return lux;
}


