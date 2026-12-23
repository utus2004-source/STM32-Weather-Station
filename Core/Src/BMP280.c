#include "BMP280.h"

//Functions global configuration
const static uint32_t timouet = 500;
const static uint16_t DeviceAdress = 0x77 << 1;

//Initialization variables
const static uint16_t CalibrationDataSize = 26 ;
const static uint16_t calibMeMAdress = 0x88; //Start address
const static uint16_t InitMemAddSize = 1;

//RCV Variables
const static uint16_t RCVDataSize = 6 ;
const static uint16_t RCVMeMAdress = 0xF7; //Start address
const static uint16_t RCVtMemAddSize = 1;


//SND Variables
const static uint16_t SNDDataSize = 1 ;
const static uint16_t SNDMeMAdressConfig = 0xF5;
const static uint16_t SNDMeMAdressCtrlMeas = 0xF4;
const static uint16_t SNDtMemAddSize = 1;

/*
*@brief This function is responsible to check if sensor is working and get it's calibration
*@param i2c Pointer to the I2C handle.
*@param data is an pointer to BMP280_HandleTypeDef handle
 * @return HAL_OK       -> operation successful
 *         HAL_ERROR    -> operation failed
 *         HAL_BUSY     -> I2C peripheral busy (another transfer in progress)
 *         HAL_TIMEOUT  -> operation did not complete within the timeout
*/
HAL_StatusTypeDef BMP280_InitSensor(I2C_HandleTypeDef *hi2c,BMP280_HandleTypeDef *data){


	//TODO : add chip_id if there will be another sensor

	//check if nothing is NULL
	if (hi2c == NULL || data == NULL) {

	       return HAL_ERROR;

	   }
	uint8_t buffer[26]; // data buffer
	HAL_StatusTypeDef status; // Status of operation


	status = HAL_I2C_Mem_Read(hi2c, DeviceAdress, calibMeMAdress, InitMemAddSize, buffer,CalibrationDataSize, timouet);



	//Sample trimming values
	if (status == HAL_OK) {

		//LSB / MSB first comes LSB than MSB

		data->dig_T1 = ((uint16_t)buffer[1] << 8) | buffer[0];
		data->dig_T2 = ((int16_t)buffer[3] << 8) | buffer[2];
		data->dig_T3 = ((int16_t)buffer[5] << 8) | buffer[4];


		data->dig_P1 = ((uint16_t)buffer[7] << 8) | buffer[6];
		data->dig_P2 = ((int16_t)buffer[9] 	<< 8) | buffer[8];
		data->dig_P3 = ((int16_t)buffer[11] << 8) | buffer[10];
		data->dig_P4 = ((int16_t)buffer[13] << 8) | buffer[12];
		data->dig_P5 = ((int16_t)buffer[15] << 8) | buffer[14];
		data->dig_P6 = ((int16_t)buffer[17] << 8) | buffer[16];
		data->dig_P7 = ((int16_t)buffer[19] << 8) | buffer[18];
		data->dig_P8 = ((int16_t)buffer[21] << 8) | buffer[20];
		data->dig_P9 = ((int16_t)buffer[23] << 8) | buffer[22];


		// for buffer[24].....buffer[25] are reserved


		data->InitdataValid = 1;

	}else {

		data->InitdataValid = 0;

	}

	if ((data->dig_T1 == 0 || data->dig_P1 == 0) && status == HAL_OK ){

		data->InitdataValid = 0;
		return HAL_ERROR;

	}


	return status;
}

/*
*@brief Read the measured temperature and pressure
*@param i2c Pointer to the I2C handle
*@param data is an pointer to BMP280_HandleTypeDef handle
 * @return HAL_OK       -> operation successful
 *         HAL_ERROR    -> operation failed
 *         HAL_BUSY     -> I2C peripheral busy (another transfer in progress)
 *         HAL_TIMEOUT  -> operation did not complete within the timeout
*/
HAL_StatusTypeDef BMP280_RDY_Register(I2C_HandleTypeDef *hi2c ,BMP280_HandleTypeDef *data){

	uint8_t buffer[6]; // data buffer
	HAL_StatusTypeDef status; // Status of operation

	//check if nothing is NULL
	if (hi2c == NULL || data == NULL) {

	       return HAL_ERROR;

	   }

	status = HAL_I2C_Mem_Read(hi2c, DeviceAdress,RCVMeMAdress,RCVtMemAddSize,buffer,RCVDataSize, timouet);

	if (status == HAL_OK){

		data->press_msb = buffer[0];
		data->press_lsb = buffer[1];
		data->press_xlsb = buffer[2];

		data->temp_msb = buffer[3];
		data->temp_lsb = buffer[4];
		data->temp_xlsb = buffer[5];

		data->RCVdataValid = 1;

	}else {

		data->RCVdataValid = 0;

	}

	return status;
}
/*
*@brief Sending configuration data and measurement command to the sensor
*@param i2c Pointer to the I2C handle
*@param data is an pointer to BMP280_HandleTypeDef handle
 * @return HAL_OK       -> operation successful
 *         HAL_ERROR    -> operation failed
 *         HAL_BUSY     -> I2C peripheral busy (another transfer in progress)
 *         HAL_TIMEOUT  -> operation did not complete within the timeout
*/
HAL_StatusTypeDef BMP280_SND_Register(I2C_HandleTypeDef *hi2c,BMP280_HandleTypeDef *data){

	uint8_t buffer[1]; // data buffer
	HAL_StatusTypeDef status; // Status of operation

	//check if nothing is NULL
	if (hi2c == NULL || data == NULL ) {

	       return HAL_ERROR;

	   }

	// Reset data valid
	data->RCVdataValid = 0;


	buffer[0] =	data->config; // config


	status = HAL_I2C_Mem_Write(hi2c, DeviceAdress,SNDMeMAdressConfig,SNDtMemAddSize , buffer, SNDDataSize, timouet);

	if (status != HAL_OK){

		return status;
	}


	buffer[0] = data->ctrl_meas; // CTRL_MEAS

	status = HAL_I2C_Mem_Write(hi2c, DeviceAdress,SNDMeMAdressCtrlMeas,SNDtMemAddSize , buffer, SNDDataSize, timouet);


	return status;
}
/*
*@brief Calculating Temperature received from sensor
*@param data is an pointer to BMP280_HandleTypeDef handle
* @return Temperature in °C ,if hPa 0 and °C  check valid flags.
*/
float BMP280_CalcT( BMP280_HandleTypeDef *data){



	//check if nothing is NULL or received data is wrong
	if ( data == NULL || data->RCVdataValid == 0 || data->InitdataValid == 0) {

		return 0.0f;

	}
	//Raw value from sensor
	data->adc_T = (((int32_t)data->temp_msb << 16) | ((int32_t)data->temp_lsb << 8) | (int32_t)data->temp_xlsb) >> 4;


	//Calculating t_fine

	int64_t var1 = ((((data->adc_T >> 3) - ((int32_t)data->dig_T1 << 1))) * ((int32_t)data->dig_T2)) >> 11;
	int64_t var2 = (((((data->adc_T >> 4) - ((int32_t)data->dig_T1)) *((data->adc_T >> 4) - ((int32_t)data->dig_T1))) >> 12)
				 * ((int32_t)data->dig_T3)) >> 14;

	data->t_fine = var1 + var2;
	int32_t T = (data->t_fine * 5 + 128) >> 8;



	return (float)T /100.0f;
}
/*
*@brief Calculation of pressure
*@param data is an pointer to BMP280_HandleTypeDef handle
* @return Pressure in hPa
*/
float BMP280_CalcPa( BMP280_HandleTypeDef *data){



	//check if nothing is NULL or received data is wrong
	if ( data == NULL || data->RCVdataValid == 0 || data->InitdataValid == 0) {

	       return 0.0f;

	}

	//Raw value from sensor
	data->adc_P = (((int32_t)data->press_msb << 16) | ((int32_t)data->press_lsb << 8) | (int32_t)data->press_xlsb) >> 4;


	int64_t var1 = ((int64_t)data->t_fine) - 128000; // checks how temp differs from 25°C -> '128000' is 25°C
	int64_t var2 = var1 * var1 * (int64_t)data->dig_P6;
	var2 = var2 + ((var1*(int64_t)data->dig_P5)<<17);
	var2 = var2 + (((int64_t)data->dig_P4) << 35);
	var1 = ((var1 *var1 * (int64_t)data->dig_P3) >> 8) + ((var1 * (int64_t)data->dig_P2) << 12);
	var1 = (((((int64_t)1) << 47)+var1)) * ((int64_t)data->dig_P1) >> 33;

	if (var1 == 0){

		return 0; // avoiding dividing by zero

	}

	int64_t p =	1048576 - data->adc_P;
	p = (((p<<31)-var2)*3125)/var1;
	var1 = (((int64_t)data->dig_P9) * (p>>13) * (p>>13)) >> 25;
	var2 = (((int64_t)data->dig_P8) * p) >> 19;
	p = ((p + var1 + var2) >> 8) + (((int64_t)data->dig_P7)<<4);


	return ((float)p / 256) / 100.0f;

}


