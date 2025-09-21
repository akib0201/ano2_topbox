#ifndef __MEMORYPORT_H
#define __MEMORYPORT_H
#include "stm32f4xx_hal.h"

#define MEMORY_CS_LOW()   HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,GPIO_PIN_RESET)
#define MEMORY_CS_HIGH()  HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,GPIO_PIN_SET);

#define SSTF016B_SPI_FLASH_CS_LOW()     HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,GPIO_PIN_RESET)
#define SSTF016B_SPI_FLASH_CS_HIGH()    HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,GPIO_PIN_SET);

void InitialiseMemorySPIPorts(void);
void SpiWriteArray(uint8_t *pData, uint16_t Size);
void SpiReadArray(uint8_t *pData, uint16_t Size);
void SpiWriteByte(uint8_t pData);
uint8_t SpiReadByte(void);

#endif