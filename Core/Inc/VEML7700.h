#ifndef VEML7700_H // include guard
#define VEML7700_H
#include "stm32l4xx_hal.h"

// sensor structure
typedef struct VEML7700_Handle {

	//command
	//uint8_t command_code;

	//configuration of ALS gain, integration time, interrupt, and shutdown
	uint16_t ALS_CONF_0;

	//ALS  threshold window setting
	uint16_t ALS_WH;  //  HIGH
	uint16_t ALS_WL;  // LOW

	//merged bit values
	uint16_t ALS;
	uint16_t WHITE;

	//Calculated value
	float CalculatedLUX;

	//configurated values
	uint8_t als_gain;
	uint16_t als_it;
	float resolution; // calculated resolution



}VEML7700_HandleTypeDef;

HAL_StatusTypeDef VEML7700_InitSensor(I2C_HandleTypeDef *hi2c,VEML7700_HandleTypeDef *data);
HAL_StatusTypeDef VEML7700_RCV_Register(I2C_HandleTypeDef *hi2c ,VEML7700_HandleTypeDef *data);
HAL_StatusTypeDef VEML7700_SND_Register(I2C_HandleTypeDef *hi2c ,uint16_t DataToSend,uint16_t RegisterAdress);
float VEML7700_CalcLux( VEML7700_HandleTypeDef *data);


#endif
