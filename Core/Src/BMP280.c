#include "BMP280.h"



const static uint32_t Timouet = 500;
const static uint16_t CalibrationDataSize = 26 ;
const static uint16_t calib00Adress = 0x88;
const static uint16_t InitMemAddSize = 1;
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


	uint8_t buffer[26]; // data buffer
	HAL_StatusTypeDef status; // Status of operation


	status = HAL_I2C_Mem_Read(hi2c, 0x77 << 1, calib00Adress, InitMemAddSize, buffer,CalibrationDataSize, Timouet);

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

	}

	return status;
}
