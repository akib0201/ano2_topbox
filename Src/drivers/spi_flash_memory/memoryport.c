#include "memoryport.h"

SPI_HandleTypeDef hspi1;

void InitialiseMemorySPIPorts(void)
{
	//RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1, ENABLE);
       // __HAL_RCC_SPI1_CLK_ENABLE();
        
        hspi1.Instance = SPI1;
	hspi1.Init.Mode = SPI_MODE_MASTER;
	hspi1.Init.Direction = SPI_DIRECTION_2LINES;
	hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
	hspi1.Init.CLKPolarity = SPI_POLARITY_LOW; //low
	hspi1.Init.CLKPhase = SPI_PHASE_1EDGE; //1edge
	hspi1.Init.NSS = SPI_NSS_SOFT;
	hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_64; //64
	hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
	hspi1.Init.TIMode = SPI_TIMODE_DISABLED;
	hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLED;
	hspi1.Init.CRCPolynomial = 10; //10
	HAL_SPI_Init(&hspi1);
        
       // __HAL_SPI_ENABLE(&hspi1);
}

void SpiWriteArray(uint8_t *pData, uint16_t Size)
{
	HAL_SPI_Transmit(&hspi1,pData,Size, 200);
}

void SpiReadArray(uint8_t *pData, uint16_t Size)
{
	HAL_SPI_Receive(&hspi1,pData,Size, 200);
}


void SpiWriteByte(uint8_t pData)
{
	HAL_SPI_Transmit(&hspi1,&pData,1, 200);
}

uint8_t SpiReadByte(void)
{
	uint8_t pData;
	HAL_SPI_Receive(&hspi1,&pData,1, 200);
	return pData;
}

