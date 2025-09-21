#include "outputcontrol.h"

void InitialiseOutputPorts(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	
	/*Configure GPIO pins : OUTPUT_1_1_Pin OUTPUT_1_2_Pin */
	GPIO_InitStruct.Pin = OUTPUT_1_1_Pin|OUTPUT_1_2_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_LOW;
	HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

	/*Configure GPIO pins : OUTPUT_1_3_Pin OUTPUT_1_4_Pin OUTPUT_1_5_Pin OUTPUT_1_6_Pin */
	GPIO_InitStruct.Pin = OUTPUT_1_3_Pin|OUTPUT_1_4_Pin|OUTPUT_1_5_Pin|OUTPUT_1_6_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_LOW;
	HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

	/*Configure GPIO pins : OUTPUT_1_7_Pin OUTPUT_1_8_Pin OUTPUT_2_1_Pin OUTPUT_2_2_Pin 
						   OUTPUT_2_3_Pin */
	GPIO_InitStruct.Pin = OUTPUT_1_7_Pin|OUTPUT_1_8_Pin|OUTPUT_2_1_Pin|OUTPUT_2_2_Pin 
						  |OUTPUT_2_3_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_LOW;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

	/*Configure GPIO pins : OUTPUT_2_4_Pin OUTPUT_2_5_Pin OUTPUT_2_7_Pin OUTPUT_2_8_Pin */
	GPIO_InitStruct.Pin = OUTPUT_2_4_Pin|OUTPUT_2_5_Pin|OUTPUT_2_7_Pin|OUTPUT_2_8_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_LOW;
	HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

	GPIO_InitStruct.Pin = OUTPUT_2_6_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_LOW;
	HAL_GPIO_Init(OUTPUT_2_6_GPIO_Port, &GPIO_InitStruct);
  
  // set all the output to 0
  HAL_GPIO_WritePin(OUTPUT_1_1_GPIO_Port, OUTPUT_1_1_Pin,GPIO_PIN_SET);
  HAL_GPIO_WritePin(OUTPUT_1_2_GPIO_Port, OUTPUT_1_2_Pin,GPIO_PIN_SET);
  HAL_GPIO_WritePin(OUTPUT_1_3_GPIO_Port, OUTPUT_1_3_Pin,GPIO_PIN_SET);
  HAL_GPIO_WritePin(OUTPUT_1_4_GPIO_Port, OUTPUT_1_4_Pin,GPIO_PIN_SET);
  HAL_GPIO_WritePin(OUTPUT_1_5_GPIO_Port, OUTPUT_1_5_Pin,GPIO_PIN_SET);
  HAL_GPIO_WritePin(OUTPUT_1_6_GPIO_Port, OUTPUT_1_6_Pin,GPIO_PIN_SET);
  HAL_GPIO_WritePin(OUTPUT_1_7_GPIO_Port, OUTPUT_1_7_Pin,GPIO_PIN_SET);
  HAL_GPIO_WritePin(OUTPUT_1_8_GPIO_Port, OUTPUT_1_8_Pin,GPIO_PIN_SET);
  HAL_GPIO_WritePin(OUTPUT_2_1_GPIO_Port, OUTPUT_2_1_Pin,GPIO_PIN_SET);
  HAL_GPIO_WritePin(OUTPUT_2_2_GPIO_Port, OUTPUT_2_2_Pin,GPIO_PIN_SET);
  HAL_GPIO_WritePin(OUTPUT_2_3_GPIO_Port, OUTPUT_2_3_Pin,GPIO_PIN_SET);
  HAL_GPIO_WritePin(OUTPUT_2_4_GPIO_Port, OUTPUT_2_4_Pin,GPIO_PIN_SET);
  HAL_GPIO_WritePin(OUTPUT_2_5_GPIO_Port, OUTPUT_2_5_Pin,GPIO_PIN_SET);
  HAL_GPIO_WritePin(OUTPUT_2_6_GPIO_Port, OUTPUT_2_6_Pin,GPIO_PIN_SET);
  HAL_GPIO_WritePin(OUTPUT_2_7_GPIO_Port, OUTPUT_2_7_Pin,GPIO_PIN_SET);
  HAL_GPIO_WritePin(OUTPUT_2_8_GPIO_Port, OUTPUT_2_8_Pin,GPIO_PIN_SET); 
}

outputState_t GetO2CylinderState(void)
{
  if(OUTPUT_1_2_GPIO_Port->ODR & OUTPUT_1_2_Pin == 0)
  {
    return OFF_STATE;
  }
  else
  {
    return ON_STATE;
  }
}

outputState_t GetN2CylinderState(void)
{
  if(OUTPUT_1_3_GPIO_Port->ODR & OUTPUT_1_3_GPIO_Port == 0)
  {
    return OFF_STATE;
  }
  else
  {
    return ON_STATE;
  }
}