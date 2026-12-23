#ifndef BMP280_H // include guard
#define BMP280_H
#include "stm32l4xx_hal.h"

// structure for BMP280 sensor
typedef struct BMP280_Handle {

	//Temperature Compensation parameter
	uint16_t dig_T1;
	int16_t dig_T2;
	int16_t dig_T3;

	//Pressure Compensation parameter
	uint16_t dig_P1;
	int16_t dig_P2;
	int16_t dig_P3;
	int16_t dig_P4;
	int16_t dig_P5;
	int16_t dig_P6;
	int16_t dig_P7;
	int16_t dig_P8;
	int16_t dig_P9;

	// Raw temperature bits
	uint8_t temp_xlsb;
	uint8_t temp_lsb;
	uint8_t temp_msb;

	// Raw temperature bits
	uint8_t press_xlsb;
	uint8_t press_lsb;
	uint8_t press_msb;

	//sensor configuration
	uint8_t config; // in  HEX
	uint8_t ctrl_meas; // in HEX

	//status of the sensor
	uint8_t status;

	//Calculated
	int32_t t_fine;
	int32_t adc_T;
	int32_t adc_P;

	//data
	uint8_t RCVdataValid;
	uint8_t InitdataValid;

} BMP280_HandleTypeDef;


//Drives to control BMP280 sensor

HAL_StatusTypeDef BMP280_InitSensor(I2C_HandleTypeDef *hi2c,BMP280_HandleTypeDef *data);
HAL_StatusTypeDef BMP280_SND_Register(I2C_HandleTypeDef *hi2c ,BMP280_HandleTypeDef *data);
HAL_StatusTypeDef BMP280_RDY_Register(I2C_HandleTypeDef *hi2c ,BMP280_HandleTypeDef *data);
HAL_StatusTypeDef BMP280_SND_CFG(I2C_HandleTypeDef *hi2c);
float BMP280_CalcT( BMP280_HandleTypeDef *data);
float BMP280_CalcPa( BMP280_HandleTypeDef *data);


#endif
