/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "i2c.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "EINK_WaveShare4_1.h"
#include "sht45.h"
#include "imgae_test.h"
#include "BMP280.h"
#include "VEML7700.h"
#include "stdio.h"
#include "string.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/

/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
//Wind measurment contorl

volatile int IR_sensor_triggers;
volatile uint8_t Start_wind_measurmenr;
volatile uint8_t Wind_measurment_timer;
volatile uint8_t Wind_measurment_timeout;
volatile uint8_t Wind_measurment_timeout_timer;
volatile uint8_t Calc_wind_speed;

//Sensor control
volatile uint8_t TIME_OF_TIM4;
volatile uint8_t Measure = 0;
volatile uint8_t ReadMeasurment = 0;

//Uart control
volatile HAL_StatusTypeDef status;
volatile uint8_t UART_TX_Complete = 1;
uint16_t MESSAGE_LENGHT;
uint8_t MESSAGE[64];

// Sensor Structures
HAL_StatusTypeDef TEST;
BMP280_HandleTypeDef BMP280_SENSOR;
VEML7700_HandleTypeDef VEML7700_SENSOR;

//Sensor functions status
HAL_StatusTypeDef SHT45_INNIT_STATUS;
HAL_StatusTypeDef BMP280_INNIT_STATUS;
HAL_StatusTypeDef VEML7700_INNIT_STATUS;

HAL_StatusTypeDef SHT45_SND_STATUS;
HAL_StatusTypeDef BMP280_SND_STATUS;

HAL_StatusTypeDef SHT45_RCV_STATUS;
HAL_StatusTypeDef BMP280_RCV_STATUS;
HAL_StatusTypeDef VEML7700_RCV_STATUS;

//SHT45 CONTORL
uint8_t SHT45_DATA_BUFFER[6];
uint8_t SHT45_COMMAND = 0xFD;

//Calculated data
float TEMPERTURE;
float HUMIDITY;
float PREASSURE;
float LUX;
float WIND_SPEED;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void SEND_UART(void);
float CalculateWindSpeed(int TriggersPerMinute);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();
  MX_SPI2_Init();
  MX_TIM4_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */

  //WRITE CONFIGURATION INTO DATA HANDLES
  VEML7700_SENSOR.ALS_CONF_0 = 0x800;
  VEML7700_SENSOR.resolution = 0.0336;
  BMP280_SENSOR.config = 0x00;
  BMP280_SENSOR.ctrl_meas = 0x25;


  //lOAD CONFIG AND CHECK SENSORS

  SHT45_INNIT_STATUS = SHT45_InitSensor(&hi2c1);
  BMP280_INNIT_STATUS = BMP280_InitSensor(&hi2c1, &BMP280_SENSOR);
  VEML7700_INNIT_STATUS = VEML7700_InitSensor(&hi2c1, &VEML7700_SENSOR);


  HAL_TIM_Base_Start_IT(&htim4);



  /* USER CODE END 2 */

  /* Initialize leds */
  BSP_LED_Init(LED_GREEN);

  /* Initialize USER push-button, will be used to trigger an interrupt each time it's pressed.*/
  BSP_PB_Init(BUTTON_USER, BUTTON_MODE_EXTI);

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {


    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */



	 if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0) == 0){

		 HAL_GPIO_WritePin(LED2_GPIO_PORT, LED2_PIN, 1);

	 }else{
		 HAL_GPIO_WritePin(LED2_GPIO_PORT, LED2_PIN, 0);
	 }

	  //Send measurment command to Sensor
	  if(Measure) {

		  SHT45_SND_STATUS  = SHT45_SND_Command(&hi2c1, SHT45_COMMAND);
		  BMP280_SND_STATUS = BMP280_SND_Register(&hi2c1, &BMP280_SENSOR);

		  // RESET  FLAG
		  Measure = 0;

	  }

	  //READ SENSOR MEASURMENTS and calc
	  if(ReadMeasurment) {

		  SHT45_RCV_STATUS = SHT45_RCV_Data(&hi2c1, SHT45_DATA_BUFFER);
		  BMP280_RCV_STATUS = BMP280_RCV_Register(&hi2c1, &BMP280_SENSOR);
		  VEML7700_RCV_STATUS = VEML7700_RCV_Register(&hi2c1, &VEML7700_SENSOR);



		 // if(SHT45_RCV_STATUS == HAL_OK){

			  TEMPERTURE = SHT45_CalcT(&SHT45_DATA_BUFFER[0]);
			  HUMIDITY 	 = SHT45_CalcRh(&SHT45_DATA_BUFFER[3]);

		 // }

		 // if(BMP280_RCV_STATUS == HAL_OK){

			  BMP280_CalcT(&BMP280_SENSOR);
			  PREASSURE = BMP280_CalcPa(&BMP280_SENSOR);

		//  }

		 // if(VEML7700_RCV_STATUS == HAL_OK){

			  LUX = VEML7700_CalcLux(&VEML7700_SENSOR);

		// }
		  SEND_UART();

		  // RESET  FLAG
		  ReadMeasurment =0;

	  }


	  if (Calc_wind_speed == 1 || Wind_measurment_timeout == 1) {

		  WIND_SPEED = CalculateWindSpeed(IR_sensor_triggers);
		  IR_sensor_triggers = 0;
		  Calc_wind_speed = 0;
		  Wind_measurment_timeout =0;
	  }





  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 1;
  RCC_OscInitStruct.PLL.PLLN = 10;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV7;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

// UART for diagnostic purpose of the sensors
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart){

	if((huart-> Instance == USART2) && (UART_TX_Complete == 0)){

		UART_TX_Complete = 1;

		}
	}

void SEND_UART(){

	if(UART_TX_Complete == 1){

		sprintf(MESSAGE,"TEMP:%.2f;HUM:%.2f;PRESS:%.2f;LUX:%.2f \n" ,TEMPERTURE,HUMIDITY,PREASSURE,LUX);
		MESSAGE_LENGHT = strlen(MESSAGE);
		 HAL_UART_Transmit_IT(&huart2, MESSAGE, MESSAGE_LENGHT);

		if (status ==HAL_OK){
			UART_TX_Complete = 0;
		}

	}

}

// TIM4 CALLBACK

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){

	  if (htim->Instance == TIM4){



		  //Measure 60s
		  if (TIME_OF_TIM4 == 60){

			  Measure = 1;

		  //Read measurtments from  sensor every 90s
		  }else if (TIME_OF_TIM4 == 90) {

			  ReadMeasurment = 1;
			  TIME_OF_TIM4 = 0;

		  }

		  TIME_OF_TIM4 +=1;


		  // Timer logic for wind measurment
		  if (Start_wind_measurmenr){

			  Wind_measurment_timer +=1;

			  // after 60 s stop measuring
			  if (Wind_measurment_timer == 60){

				  Calc_wind_speed = 1;
				  Wind_measurment_timer = 0;

			  }


		  }else{

			  Wind_measurment_timer = 0;

		  }

		  // Timeout for wind measurment
		  if(WIND_SPEED > 0 && IR_sensor_triggers == 0 ) {

			  Wind_measurment_timeout_timer +=1;

			  //after 100s without a trig set timeout
			  if (Wind_measurment_timeout_timer == 100){


				  Wind_measurment_timeout = 1;

			  }

		  }else {

			  Wind_measurment_timeout_timer = 0;
		  }




	  }
}

float CalculateWindSpeed( volatile int TriggersPerMinute){

	WIND_SPEED = TriggersPerMinute / 6.0f;

	return WIND_SPEED;

}

// IR sensor interrupt callback
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_PIN) {

	if(GPIO_PIN == IR_SENSOR_Pin){


		IR_sensor_triggers +=1;

		if(IR_sensor_triggers >= 1) {

			Start_wind_measurmenr = 1;

		}


	}

}

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
