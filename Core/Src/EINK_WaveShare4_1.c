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
static const uint16_t EINK_RES_PIN = GPIO_PIN_10;

//static uint8_t Image_Buffer[15000]; //15000 is the number of bytes

// Function configuration
static const uint32_t timeout = 500;
static const uint8_t buffer_COMMAND_size = 1;// size of the message we send 1 byte
static const uint16_t bsy_timout = 16000; // 16s timeout max refresh rate in E-ink display is 14s
static uint8_t SEQUENCE = 0; // sequence of reset
static uint8_t LOAD_SEQUENCE = 0; // sequence of load and update image

// configuration commands
static const uint8_t SoftwareReset = 0x12;
static const uint8_t SetrDisplaySize = 0x01;
static const uint8_t RamDataEntry = 0x11;
static const uint8_t SetRamXadress = 0x44;
static const uint8_t SetRamYadress= 0x45;
static const uint8_t SetBorder = 0x3C;

//Load image and update commands
static const uint8_t SetRamXaddressCounter = 0x4E;
static const uint8_t SetRamYaddressCounter = 0x4F;
static const uint8_t WriteDataB_W = 0x24;
static const uint8_t DisplayUpdate = 0x22;
static const uint8_t MasterActivation = 0x20;
static const uint8_t WriteRED = 0x26;

// configuration data
static const uint8_t DisplaySize[] = {0x2B, 0x01, 0x00};
static const uint8_t RamEntryMode[] = {0x01};
static const uint8_t RamXAddress[] = {0x00, 0x31};
static const uint8_t RamYAddress[] = {0x2B, 0x01, 0x00, 0x00};
static const uint8_t Border[] = {0x01};


//Load image and update commands
static const uint8_t RamXaddressCounter[] = {0x00};
static const uint8_t RamYaddressCounter[] ={0x2B, 0x00};
static const uint8_t configurationData[] = {0xF6};

// table of zeros to clear red ink
static const uint8_t red_zero[15000] = {0x00};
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

	static HAL_StatusTypeDef status;

	// Selection of mode
	switch(mode) {

	case 'C'://Load image and update commands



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
HAL_StatusTypeDef Wait_BSY (void){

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
/**
 * @brief reseting the pins
 * @return HAL_OK       -> reset done
 */
HAL_StatusTypeDef Res_EINK (void){

	HAL_Delay(15); //wait time from power up
	HAL_GPIO_WritePin(EINK_RES_PORT, EINK_RES_PIN, GPIO_PIN_RESET);
	HAL_Delay(1);
	HAL_GPIO_WritePin(EINK_RES_PORT, EINK_RES_PIN, GPIO_PIN_SET);
	HAL_Delay(1);

	return HAL_OK;

}
/**
 * @brief load config after power up
 * @param connect hspi handle
 * @return HAL_OK       -> operation successful
 *         HAL_BUSY     -> SPI peripheral busy (another transfer in progress)
 *         HAL_TIMEOUT  -> operation did not complete within the timeout
 *         HAL_ERROR    -> Wrong mode selected
 *@return sequence number where error occured
 */
SEQW_STATUS Load_CFG (SPI_HandleTypeDef *hspi){

	static SEQW_STATUS STATE;


	// Machine state
	switch(SEQUENCE){

		case 0: // Hardware reset

			STATE.status = Res_EINK();

	         if(STATE.status == HAL_OK)
	         {
	             SEQUENCE = 1;
	             break;

	         }else{

	          STATE.sequence = SEQUENCE;
	          SEQUENCE = 17;
	          break;

	         }

		case 1: // Wait busy

			STATE.status = Wait_BSY();

            if(STATE.status == HAL_OK)
            {
                SEQUENCE = 2;
                break;
            }else if(STATE.status != HAL_OK){
            	STATE.sequence = SEQUENCE;
            	SEQUENCE = 17;
            	break;
            }


		case 2:// Send Reset command

			STATE.status = Data_Transfer(hspi, &SoftwareReset, 'C', 1);

            if(STATE.status == HAL_OK)
            {
                SEQUENCE = 3;
                break;
            }else if(STATE.status != HAL_OK){
            	STATE.sequence = SEQUENCE;
            	SEQUENCE = 17;
            	break;
            }


		case 3: // wait busy

			STATE.status = Wait_BSY();

            if(STATE.status == HAL_OK)
            {
                SEQUENCE = 4;
                break;
            }else if(STATE.status != HAL_OK){
            	STATE.sequence = SEQUENCE;
            	SEQUENCE = 17;
            	break;
            }


		case 4: // Set Display CFG

			STATE.status = Data_Transfer(hspi,&SetrDisplaySize, 'C', 1);

            if(STATE.status == HAL_OK)
            {
                SEQUENCE = 5;
                break;
            }else if(STATE.status != HAL_OK){
            	STATE.sequence = SEQUENCE;
            	SEQUENCE = 17;
            	break;
            }


		case 5: // Send Display Size Data

			STATE.status = Data_Transfer(hspi, DisplaySize, 'D', 3);

            if(STATE.status == HAL_OK)
            {
                SEQUENCE = 6;
                break;
            }else if(STATE.status != HAL_OK){
            	STATE.sequence = SEQUENCE;
            	SEQUENCE = 17;
            	break;
            }

		case 6: //Send Ram Command

			STATE.status = Data_Transfer(hspi, &RamDataEntry, 'C', 1);

            if(STATE.status == HAL_OK)
            {
                SEQUENCE = 7;
                break;
            }else if(STATE.status != HAL_OK){
            	STATE.sequence = SEQUENCE;
            	SEQUENCE = 17;
            	break;
            }


		case 7:// Send Ram data

			STATE.status = Data_Transfer(hspi, RamEntryMode, 'D', 1);

            if(STATE.status == HAL_OK)
            {
                SEQUENCE = 8;
                break;
            }else if(STATE.status != HAL_OK){
            	STATE.sequence = SEQUENCE;
            	SEQUENCE = 17;
            	break;
            }


		case 8: // Send Ram X address

			STATE.status = Data_Transfer(hspi,&SetRamXadress , 'C', 1);

            if(STATE.status == HAL_OK)
            {
                SEQUENCE = 9;
                break;
            }else if(STATE.status != HAL_OK){
            	STATE.sequence = SEQUENCE;
            	SEQUENCE = 17;
            	break;
            }


		case 9://Send Ram X data

			STATE.status = Data_Transfer(hspi, RamXAddress, 'D', 2);

            if(STATE.status == HAL_OK)
            {
                SEQUENCE = 10;
                break;
            }else if(STATE.status != HAL_OK){
            	STATE.sequence = SEQUENCE;
            	SEQUENCE = 17;
            	break;
            }


		case 10: // Send Ram Y address command

			STATE.status = Data_Transfer(hspi, &SetRamYadress, 'C', 1);

            if(STATE.status == HAL_OK)
            {
                SEQUENCE = 11;
                break;
            }else if(STATE.status != HAL_OK){
            	STATE.sequence = SEQUENCE;
            	SEQUENCE = 17;
            	break;
            }
            break;

		case 11: // Send Ram Y data

			STATE.status = Data_Transfer(hspi, RamYAddress, 'D', 4);

            if(STATE.status == HAL_OK)
            {
                SEQUENCE = 12;
                break;
            }else if(STATE.status != HAL_OK){
            	STATE.sequence = SEQUENCE;
            	SEQUENCE = 17;
            	break;
            }


		case 12:// Send set border command

			STATE.status = Data_Transfer(hspi, &SetBorder, 'C', 1);


            if(STATE.status == HAL_OK)
            {
                SEQUENCE = 13;
                break;
            }else if(STATE.status != HAL_OK){
            	STATE.sequence = SEQUENCE;
            	SEQUENCE = 17;
            	break;
            }


		case 13: // Send set border data

			STATE.status = Data_Transfer(hspi, Border, 'D', 1);


            if(STATE.status == HAL_OK)
            {
                SEQUENCE = 17;
                break;

            }else if(STATE.status != HAL_OK){
            	STATE.sequence = SEQUENCE;
            	SEQUENCE = 17;
            	break;
            }
		case 17:

			return STATE;
			break;

		default:

			 STATE.status = HAL_ERROR;\
			 return STATE;
			 break;


	}



return STATE;

}

/**
 * @brief load image into and update
 * @param connect hspi handle
 * @return HAL_OK       -> operation successful
 *         HAL_BUSY     -> SPI peripheral busy (another transfer in progress)
 *         HAL_TIMEOUT  -> operation did not complete within the timeout
 *         HAL_ERROR    -> Wrong mode selected
 *@return sequence number where error occured
 */
SEQW_STATUS Load_IM_AND_UP (SPI_HandleTypeDef *hspi, const uint8_t *Displaybuffer, uint16_t data_size ){


	static SEQW_STATUS LOAD_STATE;


	switch(LOAD_SEQUENCE) {

		case 0: //Send X address command

			LOAD_STATE.status = Data_Transfer(hspi, &SetRamXaddressCounter, 'C', 1);

	         if(LOAD_STATE.status == HAL_OK)
	         {
	        	 LOAD_SEQUENCE = 1;
	             break;

	         }else{

	        	 LOAD_STATE.sequence = LOAD_SEQUENCE;
	        	 LOAD_SEQUENCE = 17;
	          break;

	         }

		case 1: //Send X address data

			LOAD_STATE.status = Data_Transfer(hspi, RamXaddressCounter, 'D', 1);

	         if(LOAD_STATE.status == HAL_OK)
	         {
	        	 LOAD_SEQUENCE = 2;
	             break;

	         }else{

	        	 LOAD_STATE.sequence = LOAD_SEQUENCE;
	        	 LOAD_SEQUENCE = 17;
	          break;

	         }

		case 2://Send Y address command

			LOAD_STATE.status =  Data_Transfer(hspi, &SetRamYaddressCounter, 'C', 1);

	         if(LOAD_STATE.status == HAL_OK)
	         {
	        	 LOAD_SEQUENCE = 3;
	             break;

	         }else{

	        	 LOAD_STATE.sequence = LOAD_SEQUENCE;
	        	 LOAD_SEQUENCE = 17;
	          break;

	         }

		case 3://Send Y address data

			LOAD_STATE.status = Data_Transfer(hspi,RamYaddressCounter , 'D', 2);

	         if(LOAD_STATE.status == HAL_OK)
	         {
	        	 LOAD_SEQUENCE = 4;
	             break;

	         }else{

	        	 LOAD_STATE.sequence = LOAD_SEQUENCE;
	        	 LOAD_SEQUENCE = 17;
	          break;

	         }

		case 4: // send command to write W/B data

			LOAD_STATE.status = Data_Transfer(hspi,&WriteDataB_W, 'C', 1);

	         if(LOAD_STATE.status == HAL_OK)
	         {
	        	 LOAD_SEQUENCE = 5;
	             break;

	         }else{

	        	 LOAD_STATE.sequence = LOAD_SEQUENCE;
	        	 LOAD_SEQUENCE = 17;
	          break;

	         }

		case 5: // Send data into E-INK

			LOAD_STATE.status = Data_Transfer(hspi,Displaybuffer , 'D',data_size );

	         if(LOAD_STATE.status == HAL_OK)
	         {
	        	 LOAD_SEQUENCE = 6;
	             break;

	         }else{

	        	 LOAD_STATE.sequence = LOAD_SEQUENCE;
	        	 LOAD_SEQUENCE = 17;
	          break;

	         }


		case 6: // Send red data dots

			LOAD_STATE.status = Data_Transfer(hspi,&WriteRED, 'C', 1);

			         if(LOAD_STATE.status == HAL_OK)
			         {
			        	 LOAD_SEQUENCE = 7;
			             break;

			         }else{

			        	 LOAD_STATE.sequence = LOAD_SEQUENCE;
			        	 LOAD_SEQUENCE = 17;
			          break;

			         }

		case 7://Send red data dots

			LOAD_STATE.status = Data_Transfer(hspi,red_zero , 'D',15000 );

	         if(LOAD_STATE.status == HAL_OK)
	         {
	        	 LOAD_SEQUENCE = 8;
	             break;

	         }else{

	        	 LOAD_STATE.sequence = LOAD_SEQUENCE;
	        	 LOAD_SEQUENCE = 17;
	          break;

	         }


		case 8:
			LOAD_STATE.status = Data_Transfer(hspi,&DisplayUpdate , 'C',1 );

	         if(LOAD_STATE.status == HAL_OK)
	         {
	        	 LOAD_SEQUENCE = 9;
	             break;

	         }else{

	        	 LOAD_STATE.sequence = LOAD_SEQUENCE;
	        	 LOAD_SEQUENCE = 17;
	          break;

	         }

		case 9:

			LOAD_STATE.status = Data_Transfer(hspi,configurationData , 'D',1 );

	         if(LOAD_STATE.status == HAL_OK)
	         {
	        	 LOAD_SEQUENCE = 10;
	             break;

	         }else{

	        	 LOAD_STATE.sequence = LOAD_SEQUENCE;
	        	 LOAD_SEQUENCE = 17;
	          break;

	         }

		case 10:

			LOAD_STATE.status = Data_Transfer(hspi,&MasterActivation , 'C',1 );

	         if( LOAD_STATE.status == HAL_OK)
	         {
	        	 LOAD_SEQUENCE = 11;
	             break;

	         }else{

	        	 LOAD_STATE.sequence = LOAD_SEQUENCE;
	        	 LOAD_SEQUENCE = 17;
	          break;

	         }

		case 11:

			LOAD_STATE.status = Wait_BSY();

	         if(LOAD_STATE.status == HAL_OK)
	         {
	        	 return LOAD_STATE ;
	             break;

	         }else{

	        	 LOAD_STATE.sequence = LOAD_SEQUENCE;
	        	 LOAD_SEQUENCE = 17;
	          break;

	         }


		case 17:

			return LOAD_STATE;
			break;

		default:

			LOAD_STATE.sequence = 17;
			LOAD_STATE .status = HAL_ERROR;
			return LOAD_STATE;

	}

	return LOAD_STATE;
}





