#include "analogsensors.h"
#include <stdint.h>
#include "stm32f4xx_hal.h"
#include "mapping.h"
#include "sensorconfig.h"
#include "calibrationval.h"

#define ADC_VREF			(3.3F)
#define ADC_FULLSCALE_VAL	(4096)
#define NUM_AVG_SAMPLES		10
#define NUM_ADC_CHANNELS  5

#define OXYGEN_ADC_CHN		0
#define CHAMBER_ADC_CHN		3
#define O2_PRSR_ADC_CHN			1
#define N2_PRSR_ADC_CHN			2
#define TANK_LVL_CHN		4


uint16_t adcResult[6] = {0,0,0,0,0,0};
uint16_t averagedADCResult[6] = {0,0,0,0,0,0};


#define O2_MOVING_AVG_WINDOW_SIZE       20
uint8_t o2MovingAverageFlagStart = 0;
uint16_t o2MovingAverageWindow[O2_MOVING_AVG_WINDOW_SIZE];
uint8_t o2MovingAvgIndex = 0;
uint16_t o2MovingAvgResult = 0;

uint32_t adcResultSum[6] = {0,0,0,0,0,0};
uint8_t numberOfSamples = 0;
uint8_t flagFirstTime=0;
ADC_HandleTypeDef hadc1;

void InitialiseAnalogSensors(void)
{
	ADC_ChannelConfTypeDef sConfig;

    /**Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion) 
    */
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCKPRESCALER_PCLK_DIV2;
  hadc1.Init.Resolution = ADC_RESOLUTION12b;
  hadc1.Init.ScanConvMode = ENABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.NbrOfConversion = 5;
  hadc1.Init.DMAContinuousRequests = ENABLE;
  hadc1.Init.EOCSelection = EOC_SINGLE_CONV;
  HAL_ADC_Init(&hadc1);

    /**Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time. 
    */
  sConfig.Channel = ADC_CHANNEL_0;
  sConfig.Rank = 1;
  sConfig.SamplingTime = ADC_SAMPLETIME_480CYCLES;
  HAL_ADC_ConfigChannel(&hadc1, &sConfig);

    /**Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time. 
    */
  sConfig.Channel = ADC_CHANNEL_1;
  sConfig.Rank = 2;
  HAL_ADC_ConfigChannel(&hadc1, &sConfig);

    /**Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time. 
    */
  sConfig.Channel = ADC_CHANNEL_2;
  sConfig.Rank = 3;
  HAL_ADC_ConfigChannel(&hadc1, &sConfig);

    /**Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time. 
    */
  sConfig.Channel = ADC_CHANNEL_3;
  sConfig.Rank = 4;
  HAL_ADC_ConfigChannel(&hadc1, &sConfig);

    /**Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time. 
    */
  sConfig.Channel = ADC_CHANNEL_6;
  sConfig.Rank = 5;
  HAL_ADC_ConfigChannel(&hadc1, &sConfig);
}


uint16_t AverageOf(uint16_t *avgBuff,uint16_t numSamplesToAvg)
{
    uint16_t i;
    uint32_t result = 0;
    if(numSamplesToAvg == 0)
    {
        return 0;
    }
    
    for(i = 0; i < numSamplesToAvg; i++)
    {
        result += avgBuff[i];
    }
    return ((uint16_t)(result/numSamplesToAvg));
}

void MovingAverageO2(void)
{
    o2MovingAverageWindow[o2MovingAvgIndex] = averagedADCResult[OXYGEN_ADC_CHN];
    o2MovingAvgIndex++;
    if(o2MovingAvgIndex == O2_MOVING_AVG_WINDOW_SIZE)
    {
        o2MovingAvgIndex = 0;
        o2MovingAverageFlagStart = 1;
    }
    
    if(o2MovingAverageFlagStart == 0)
    {
        o2MovingAvgResult = AverageOf(o2MovingAverageWindow,o2MovingAvgIndex);
    }
    else
    {
        o2MovingAvgResult = AverageOf(o2MovingAverageWindow,O2_MOVING_AVG_WINDOW_SIZE);
    }
}

// should be called after every fixed interval
void ReadAnalogSensors(void)
{
	uint8_t i;
	if(flagFirstTime == 0)
	{
		flagFirstTime = 1;
	}
	else
	{
		// process the samples
		for(i = 0; i < NUM_ADC_CHANNELS; i++)
		{
			adcResultSum[i] = adcResultSum[i] + adcResult[i];
		}
		numberOfSamples++;
		if(NUM_AVG_SAMPLES == numberOfSamples)
		{
			numberOfSamples = 0;
			// now calculate the average and store the result
			for(i = 0; i < NUM_ADC_CHANNELS; i++)
			{
				averagedADCResult[i] = adcResultSum[i]/NUM_AVG_SAMPLES;
				adcResultSum[i] = 0;
			}
            
            MovingAverageO2();
		}
	}
	// first read the value then 
	HAL_ADC_Start_DMA(&hadc1,(uint32_t *)adcResult,5);
	
}


/*

*/
float oxygenMinAdcVal = OXYGEN_MIN_ADC_DEFAULT_VAL;
float oxygenMaxAdcVal = OXYGEN_MAX_ADC_DEFAULT_VAL;
float oxygenMinVal = OXYGEN_MIN_DEFAULT_VAL;
float oxygenMaxVal = OXYGEN_MAX_DEFAULT_VAL;

float GetOxygenWithoutCalibration(void)
{
  return (GetMappedVal(o2MovingAvgResult,oxygenMinAdcVal,oxygenMaxAdcVal,oxygenMinVal,oxygenMaxVal));
}

void LoadOxygenMaxVal(float val)
{
  //oxygenMaxAdcVal = val; /*16Dec 2023*/
  oxygenMaxAdcVal = ((val*(OXYGEN_MAX_DEFAULT_VAL))/(OXYGEN_CAL_ATMOSPHERIC_VAL));
  
}

float GetOxygen(void)
{
  //return (GetOxygenWithoutCalibration() * GetOxygenCalibrationFactor());
    return (GetOxygenWithoutCalibration());
}

#define ZERO_PRSR_VAL     (2046)
#define MAX_DIFF_PRSR     (1595)
//#define CALIBRATION_FACTOR (1063.33)
//#define CALIBRATION_FACTOR (0.006484120)
#define PRSR_CALIBRATION_FACTOR ((double)0.0006317891)

//#define CHAMBER_PRESSURE_MIN_ADC_VAL  335 //18Aug changes 2024
#define CHAMBER_PRESSURE_MIN_ADC_VAL  250
#define CHAMBER_PRESSURE_MAX_ADC_VAL  4025
#define CHAMBER_PRESSURE_MIN_VAL      0
#define CHAMBER_PRESSURE_MAX_VAL      10.0

float GetChamberPressureWithoutCalibration(void)
{
	/*
  uint16_t difference;
  if(averagedADCResult[CHAMBER_ADC_CHN] > ZERO_PRSR_VAL)
  {
    difference = averagedADCResult[CHAMBER_ADC_CHN] - ZERO_PRSR_VAL;
  }
  else
  {
    difference = ZERO_PRSR_VAL - averagedADCResult[CHAMBER_ADC_CHN];
  }
  
  if(difference > MAX_DIFF_PRSR)
  {
    difference = MAX_DIFF_PRSR;
  }
  */
  return (GetMappedVal(averagedADCResult[CHAMBER_ADC_CHN],CHAMBER_PRESSURE_MIN_ADC_VAL,CHAMBER_PRESSURE_MAX_ADC_VAL,CHAMBER_PRESSURE_MIN_VAL,CHAMBER_PRESSURE_MAX_VAL));
  
  
}

float GetChamberPressure(void)
{
  return (GetChamberPressureWithoutCalibration()*GetChamberPressureCalibrationFactor());
}

#define CONV_FACTOR_3_TO_5    (1.5165)


/*
  MPX6250 PRESSURE CALCULATION
Vout = Vs * (0.004*P - 0.040)
substituting vs = 5v and simplifying
P = (Vout +0.2)/0.2
P = 50*Vout + 10
Vout is downscaled from 5 to 3.3 
for upscaling the value
P = 50*Vout*1.5165 + 10

converting vout to adc val
P = 50*(digitalval/4096)*3.3 *1.5165 + 10

P = 0.06108948*digitalval + 10

//changed for 400kpa pressure sensor
vout =  vs*(0.002421*p - 0.00842)

P = 82.6105*(digitalVal*3.3*1.5165)/4096 + 3.4779
p = 

*/

//#define CYLINDER_PRESSURE_CAL   ((float)0.06108948)
#define CYLINDER_PRESSURE_CAL   ((float)0.1009326)

float GetO2PressureWithoutCalibration(void)
{
	//return (float)((float)(averagedADCResult[O2_PRSR_ADC_CHN]*ADC_VREF)/(float)ADC_FULLSCALE_VAL);
   //return ((float)((float)averagedADCResult[O2_PRSR_ADC_CHN] * CYLINDER_PRESSURE_CAL + 10) );
   return ((float)((float)averagedADCResult[O2_PRSR_ADC_CHN] * CYLINDER_PRESSURE_CAL + 3.4779) );
}

float GetO2Pressure(void)
{
  return (GetO2PressureWithoutCalibration() * GetO2CylinderCalFactor());
}

float GetN2PressureWithoutCalibration(void)
{
	//return (float)((float)(averagedADCResult[N2_PRSR_ADC_CHN]*ADC_VREF)/(float)ADC_FULLSCALE_VAL);
  //return ((float)((float)averagedADCResult[N2_PRSR_ADC_CHN] * CYLINDER_PRESSURE_CAL + 10));
    return ((float)((float)averagedADCResult[N2_PRSR_ADC_CHN] * CYLINDER_PRESSURE_CAL + 3.4779));
}

float GetN2Pressure(void)
{
  return (GetN2PressureWithoutCalibration() * GetN2CylinderCalibrationFactor());
}

// tank level channel is used for co2 cylinder
float GetCO2PressureWithoutCalibration(void)
{
	//return (float)((float)(averagedADCResult[N2_PRSR_ADC_CHN]*ADC_VREF)/(float)ADC_FULLSCALE_VAL);
  //return ((float)((float)averagedADCResult[N2_PRSR_ADC_CHN] * CYLINDER_PRESSURE_CAL + 10));
    //return ((float)((float)averagedADCResult[N2_PRSR_ADC_CHN] * CYLINDER_PRESSURE_CAL + 3.4779)); //15oct2024
  return ((float)((float)averagedADCResult[TANK_LVL_CHN] * CYLINDER_PRESSURE_CAL + 3.4779));
}
volatile float tempCo2val;
volatile float tempCo2valCalFactor;
float GetCO2Pressure(void)
{
  tempCo2val = GetCO2PressureWithoutCalibration();
  tempCo2valCalFactor = tempCo2val * GetO2CylinderCalFactor();
  return (tempCo2valCalFactor);
} 

waterLevel_t GetWaterLevel(void)
{
  if(averagedADCResult[TANK_LVL_CHN] > (WATER_LEVEL_FULL_ADC_VAL - WATER_LEVEL_THRESHOLD))
  {
    return WATER_LEVEL_FULL;
  }
  else if(averagedADCResult[TANK_LVL_CHN] > (WATER_LEVEL_MEDIUM_ADC_VAL - WATER_LEVEL_THRESHOLD))
  {
    return WATER_LEVEL_HALF;
  }
  else
  {
    return WATER_LEVEL_EMPTY;
  }
}

uint16_t GetOxygenAdcVal(void)
{
  return o2MovingAvgResult;
}