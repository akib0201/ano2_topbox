#include "co2_sensor_port.h"

UART_HandleTypeDef huart1;

extern void Co2ReceiveCharIsr(uint8_t receiveChar);
uint8_t co2TxCount = 0;
uint8_t *co2TxBuffPtr = NULL;
uint8_t receiveBuff[1];
void O2ReceiveCharIsr(uint8_t receiveChar);

void HAL_UART_MspInit(UART_HandleTypeDef* huart)
{

  GPIO_InitTypeDef GPIO_InitStruct;
  if(huart->Instance==USART1)
  {
  /* USER CODE BEGIN USART1_MspInit 0 */

  /* USER CODE END USART1_MspInit 0 */
    /* Peripheral clock enable */
    __USART1_CLK_ENABLE();
  
    /**USART1 GPIO Configuration    
    PB6     ------> USART1_TX
    PB7     ------> USART1_RX 
    */
    GPIO_InitStruct.Pin = GPIO_PIN_6|GPIO_PIN_7;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART1;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* Peripheral interrupt init*/
    HAL_NVIC_SetPriority(USART1_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(USART1_IRQn);
  /* USER CODE BEGIN USART1_MspInit 1 */

  /* USER CODE END USART1_MspInit 1 */
  }

  if(huart->Instance==UART4)
  {
  /* USER CODE BEGIN UART4_MspInit 0 */

  /* USER CODE END UART4_MspInit 0 */
    /* Peripheral clock enable */
    __UART4_CLK_ENABLE();
  
    /**UART4 GPIO Configuration    
    PC10     ------> UART4_TX
    PC11     ------> UART4_RX 
    */
    GPIO_InitStruct.Pin = GPIO_PIN_10|GPIO_PIN_11;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF8_UART4;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /* Peripheral interrupt init*/
    HAL_NVIC_SetPriority(UART4_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(UART4_IRQn);
  /* USER CODE BEGIN UART4_MspInit 1 */

  /* USER CODE END UART4_MspInit 1 */
  }

}

void HAL_UART_MspDeInit(UART_HandleTypeDef* huart)
{

  if(huart->Instance==USART1)
  {
  /* USER CODE BEGIN USART1_MspDeInit 0 */

  /* USER CODE END USART1_MspDeInit 0 */
    /* Peripheral clock disable */
    __USART1_CLK_DISABLE();
  
    /**USART1 GPIO Configuration    
    PB6     ------> USART1_TX
    PB7     ------> USART1_RX 
    */
    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_6|GPIO_PIN_7);

    /* Peripheral interrupt DeInit*/
    HAL_NVIC_DisableIRQ(USART1_IRQn);

  }

    if(huart->Instance==UART4)
  {
  /* USER CODE BEGIN UART4_MspDeInit 0 */

  /* USER CODE END UART4_MspDeInit 0 */
    /* Peripheral clock disable */
    __UART4_CLK_DISABLE();
  
    /**UART4 GPIO Configuration    
    PC10     ------> UART4_TX
    PC11     ------> UART4_RX 
    */
    HAL_GPIO_DeInit(GPIOC, GPIO_PIN_10|GPIO_PIN_11);

    /* Peripheral interrupt DeInit*/
    HAL_NVIC_DisableIRQ(UART4_IRQn);

  }
  /* USER CODE BEGIN USART1_MspDeInit 1 */

  /* USER CODE END USART1_MspDeInit 1 */

}


void InitCo2SensorPort(void)
{
	// initialise the usart1

	/* GPIO Ports Clock Enable */
	__GPIOH_CLK_ENABLE();
	__GPIOB_CLK_ENABLE();
	
	huart1.Instance = USART1;
	huart1.Init.BaudRate = 9600;
	huart1.Init.WordLength = UART_WORDLENGTH_8B;
	huart1.Init.StopBits = UART_STOPBITS_1;
	huart1.Init.Parity = UART_PARITY_NONE;
	huart1.Init.Mode = UART_MODE_TX_RX;
	huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	huart1.Init.OverSampling = UART_OVERSAMPLING_16;
	HAL_UART_Init(&huart1);
	HAL_UART_Receive_IT(&huart1,receiveBuff,1);
}
extern UART_HandleTypeDef huart4;
uint8_t rxBuffer[38];
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if(huart->Instance == USART1)
	{
		Co2ReceiveCharIsr(USART1->DR);
	}  
        	if(huart->Instance == UART4)
	{
		O2ReceiveCharIsr(UART4->DR);
	}  
        
}

void SendCo2Data(void)
{
	if( co2TxCount != 0 )
	{
		USART1->DR = *co2TxBuffPtr;
		co2TxBuffPtr++;  /* next byte in sendbuffer. */
		co2TxCount--;
	}
	else
	{
		__HAL_UART_DISABLE_IT(&huart1, UART_IT_TXE);
    __HAL_UART_ENABLE_IT(&huart1, UART_IT_RXNE);
	}
}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
  if(huart->Instance == USART1)
  {
    SendCo2Data();
  }
}

void Co2SensorSendUart(uint8_t *sendArray,uint8_t sendCount)
{
	co2TxCount = sendCount;
	co2TxBuffPtr = sendArray;
	__HAL_UART_DISABLE_IT(&huart1, UART_IT_RXNE);
	// now enable the transmit buffer empty interrupt
	__HAL_UART_ENABLE_IT(&huart1, UART_IT_TXE);
}

/******************************************************************************/
/* STM32F4xx Peripheral Interrupt Handlers                                    */
/* Add here the Interrupt Handlers for the used peripherals.                  */
/* For the available peripheral interrupt handler names,                      */
/* please refer to the startup file (startup_stm32f4xx.s).                    */
/******************************************************************************/

/**
* @brief This function handles USART1 global interrupt.
*/
void USART1_IRQHandler(void)
{
  /* USER CODE BEGIN USART1_IRQn 0 */
if(__HAL_UART_GET_IT_SOURCE(&huart1, UART_IT_RXNE)!= RESET)
  {
   // __HAL_UART_DISABLE_IT(&huart1, UART_IT_RXNE);
    HAL_UART_RxCpltCallback(&huart1);
  }
  else if(__HAL_UART_GET_IT_SOURCE(&huart1, UART_IT_TXE)!= RESET)
  {
    __HAL_UART_ENABLE_IT(&huart1, UART_IT_TXE);
    HAL_UART_TxCpltCallback(&huart1);
  }
  else
  {
    if(__HAL_UART_GET_FLAG(&huart1, UART_FLAG_ORE)!= RESET) {
    __HAL_UART_CLEAR_OREFLAG(&huart1);
    }
    if(__HAL_UART_GET_FLAG(&huart1, UART_FLAG_PE)!= RESET) {
      __HAL_UART_CLEAR_PEFLAG(&huart1);
    }
    if(__HAL_UART_GET_FLAG(&huart1, UART_FLAG_FE)!= RESET) {
       __HAL_UART_CLEAR_FEFLAG(&huart1);
    }
    if(__HAL_UART_GET_FLAG(&huart1, UART_FLAG_NE)!= RESET) {
      __HAL_UART_CLEAR_NEFLAG(&huart1);
    }
  }
  /* USER CODE END USART1_IRQn 0 */
 // HAL_UART_IRQHandler(&huart1);
  /* USER CODE BEGIN USART1_IRQn 1 */

  /* USER CODE END USART1_IRQn 1 */
}

void UART4_IRQHandler(void)
{
  /* USER CODE BEGIN USART1_IRQn 0 */
if(__HAL_UART_GET_IT_SOURCE(&huart4, UART_IT_RXNE)!= RESET)
  {
   // __HAL_UART_DISABLE_IT(&huart1, UART_IT_RXNE);
    HAL_UART_RxCpltCallback(&huart4);
  }
  else if(__HAL_UART_GET_IT_SOURCE(&huart4, UART_IT_TXE)!= RESET)
  {
    __HAL_UART_ENABLE_IT(&huart4, UART_IT_TXE);
    HAL_UART_TxCpltCallback(&huart4);
  }
  else
  {
    if(__HAL_UART_GET_FLAG(&huart4, UART_FLAG_ORE)!= RESET) {
    __HAL_UART_CLEAR_OREFLAG(&huart4);
    }
    if(__HAL_UART_GET_FLAG(&huart4, UART_FLAG_PE)!= RESET) {
      __HAL_UART_CLEAR_PEFLAG(&huart4);
    }
    if(__HAL_UART_GET_FLAG(&huart4, UART_FLAG_FE)!= RESET) {
       __HAL_UART_CLEAR_FEFLAG(&huart4);
    }
    if(__HAL_UART_GET_FLAG(&huart4, UART_FLAG_NE)!= RESET) {
      __HAL_UART_CLEAR_NEFLAG(&huart4);
    }
  }
  /* USER CODE END USART1_IRQn 0 */
 // HAL_UART_IRQHandler(&huart1);
  /* USER CODE BEGIN USART1_IRQn 1 */

  /* USER CODE END USART1_IRQn 1 */
}

