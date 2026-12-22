#include "BMP280.h"



const static uint32_t timouet = 500;
const static uint16_t DeviceAdress = 0x77 << 1;

//Initialization variables
const static uint16_t CalibrationDataSize = 26 ;
const static uint16_t calib00Adress = 0x88;
const static uint16_t InitMemAddSize = 1;

//RCV Variables
const static uint16_t RCVDataSize = 6 ;
const static uint16_t RCVAdress = 0xF7;
const static uint16_t RCVtMemAddSize = 1;


//SND Variables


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


	status = HAL_I2C_Mem_Read(hi2c, DeviceAdress, calib00Adress, InitMemAddSize, buffer,CalibrationDataSize, timouet);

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

	}

	return status;
}

/*
*@brief Read the measured temperature and pressure
*@param i2c Pointer to the I2C handle.5
*@param data is an pointer to BMP280_HandleTypeDef handle
 * @return HAL_OK       -> operation successful
 *         HAL_ERROR    -> operation failed
 *         HAL_BUSY     -> I2C peripheral busy (another transfer in progress)
 *         HAL_TIMEOUT  -> operation did not complete within the timeout
*/
HAL_StatusTypeDef BMP280_RDY_Register(I2C_HandleTypeDef *hi2c ,BMP280_HandleTypeDef *data){

	uint8_t buffer[6]; // data buffer
	HAL_StatusTypeDef status; // Status of operation

	status = HAL_I2C_Mem_Read(hi2c, DeviceAdress,RCVAdress,RCVtMemAddSize,buffer,RCVDataSize, timouet);

	if (status == HAL_OK){

		data->press_msb = buffer[0];
		data->press_lsb = buffer[1];
		data->press_xlsb = buffer[2];

		data->temp_msb = buffer[3];
		data->temp_lsb = buffer[4];
		data->temp_xlsb = buffer[5];

	}

	return status;
}
/*
*@brief
*@param i2c Pointer to the I2C handle.5
*@param data is an pointer to BMP280_HandleTypeDef handle
 * @return HAL_OK       -> operation successful
 *         HAL_ERROR    -> operation failed
 *         HAL_BUSY     -> I2C peripheral busy (another transfer in progress)
 *         HAL_TIMEOUT  -> operation did not complete within the timeout
*/
HAL_StatusTypeDef BMP280_SND_Register(I2C_HandleTypeDef *hi2c ,BMP280_HandleTypeDef *data){

	HAL_StatusTypeDef status;

	status = HAL_I2C_Mem_Write(hi2c, DeviceAdress, MemAddress, MemAddSize, pData, Size, timeout);


}



