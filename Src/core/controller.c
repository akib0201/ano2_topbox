#include "stm32f4xx_hal.h"
#include "controller.h"
#include "analogsensors.h"
#include "outputcontrol.h"
#include "mapping.h"
#include "sensorconfig.h"
#include "colors.h"
#include <string.h>
#include "SSD1963.h"
#include "system_default_params.h"
#include "timespent.h"
#include "date_time.h"
#include "logger.h"
#include "crc.h"
#include "HDC1080.h"
#include "co2_sensor.h"
#include "memoryapi.h"

float GetCO2Pressure(void);
// private static global variables
#define REFRESH_PARAMS_TIME_MS		1000
#define INTERLOCK_PURGE_TIME_MS   35000
#define MAIN_PURGE_TIME_MS        (20*60*1000)
#define DISPLAY_UPDATE_TIME_MS    1000

#define CO2_SENSOR_INVALID_VAL    -10

static outputState_t bulb1 = OFF_STATE;
static outputState_t bulb2 = OFF_STATE;
static outputState_t socket = OFF_STATE;

static outputState_t heater = OFF_STATE;
static outputState_t o2Cylinder = OFF_STATE;
static outputState_t n2Cylinder = OFF_STATE;
static outputState_t pressureRelease = OFF_STATE;
static outputState_t interlockPurge =  OFF_STATE;
static outputState_t mainPurge = OFF_STATE;
static outputState_t n2PrsrCylinder = OFF_STATE;

static uint32_t o2ValveOnTimeInMs = O2_VALVE_MIN_ON_TIME_MS;
static uint32_t n2ValveOnTimeInMs = N2_VALVE_MIN_ON_TIME_MS;
static uint32_t pressureRelValveOnTimeInMs = PRSR_REL_VALVE_MIN_ON_TIME_MS;
static uint32_t n2PrsrValveOnTimeInMs = PRSR_N2_VALVE_MIN_ON_TIME_MS;

static uint32_t o2ValveOffTimeInMs = O2_VALVE_OFF_TIME_MS;
static uint32_t n2ValveOffTimeInMs = N2_VALVE_OFF_TIME_MS;
static uint32_t pressureRelValveOffTimeInMs = PRSR_REL_VALVE_OFF_TIME_MS;
static uint32_t n2PrsrValveOffTimeInMs = PRSR_N2_VALVE_OFF_TIME_MS;

static outputState_t co2State = OFF_STATE;
static uint32_t co2ValveOffStartTick = 0;
static uint32_t co2ValveOnStartTick = 0;
static uint32_t co2ValveOffTimeInMs = CO2_VALVE_OFF_TIME_MS;
static uint32_t co2ValveOnTimeInMs = CO2_VALVE_MIN_ON_TIME_MS;

// to control o2 cylinder 
static uint32_t o2ValveOffStartTick = 0;
static uint32_t o2ValveOnStartTick = 0;

// to control n2 cylinder
static uint32_t n2ValveOffStartTick = 0;
static uint32_t n2ValveOnStartTick = 0;

// to control release valve
static uint32_t relValveOffStartTick = 0;
static uint32_t relValveOnStartTick = 0;

// to control the chamber pressure
static uint32_t n2PrsrValOnStartTick = 0;
static uint32_t n2PrsrValOffStartTick = 0;

static uint32_t displayUpdateStartTick = 0;


static uint32_t interlockPurgeStartTick = 0;
static uint32_t mainPurgeStartTick = 0;

static uint8_t currentHumidity = 60;
static uint8_t statusMsg[25];
static float currentOxygen=11.5;
static float currentPressure=0.56;
static float currentTemperature=25.5;
static float currentCo2 = 0.0;
static float currentO2CylinderPrsr = 0;
static float currentN2CylinderPrsr = 0;
static float currentCo2CylinderPrsr = 0;
static float oxygenSetpoint = 0;
static float pressureSetpoint = 0.15;
static float temperatureSetpoint = 27.5;
static uint8_t humiditySetpoint = HUMIDITY_SET_POINT;
static float co2SetPoint = 2.0;


static float temperature; // temperature [°C]
static float humidity; // relative humidity [%RH]
static uint32_t timerTickStart;

#define CONVERT_STR_BUFF_SIZE		10
uint8_t temperatureStr[CONVERT_STR_BUFF_SIZE];
uint8_t oxygenStr[CONVERT_STR_BUFF_SIZE];
uint8_t pressureStr[CONVERT_STR_BUFF_SIZE];
uint8_t humidityStr[CONVERT_STR_BUFF_SIZE];
uint8_t co2Str[CONVERT_STR_BUFF_SIZE];
uint8_t tempBuff[CONVERT_STR_BUFF_SIZE];
waterLevel_t currentWaterLevel = WATER_LEVEL_EMPTY;

volatile drawCB_t tempDrawCb = NULL;
volatile drawCB_t humidDrawCb = NULL;
volatile drawCB_t oxygenDrawCb = NULL;
volatile drawCB_t prsrDrawCb = NULL;
volatile drawCB_t co2DrawCb = NULL;
volatile drawCB_t statusMsgDrawCb = NULL;
volatile cylinderLvlCb_t o2CylinderDrawCb = NULL;
volatile cylinderLvlCb_t n2CylinderDrawCb = NULL;
volatile cylinderLvlCb_t co2CylinderDrawCb = NULL;
volatile btnDrawCb_t bulb1DrawCb = NULL;
volatile btnDrawCb_t bulb2DrawCb = NULL;
volatile btnDrawCb_t socketDrawCb = NULL;
volatile btnDrawCb_t interlockDrawCb = NULL;
volatile btnDrawCb_t mainPurgeDrawCb = NULL;
void (*waterLevelDrawCb)(waterLevel_t level);

// public global variables
extern uint8_t flagAnoxic;
// private functions

// public functions
// this function should be called in continuous loop 

void Controller(void);
void LoadSensorVal(void);

// function implementation starts here

void SetTemperatureDrawCb(drawCB_t fnPtr)
{
	tempDrawCb = fnPtr;
}

void SetHumidityDrawCb(drawCB_t fnPtr)
{
	humidDrawCb = fnPtr;
}

void SetOxygenDrawCb(drawCB_t fnPtr)
{
	oxygenDrawCb = fnPtr;
}

void SetPressureDrawCb(drawCB_t fnPtr)
{
	prsrDrawCb = fnPtr;
}

void SetCo2DrawCb(drawCB_t fnPtr)
{
  co2DrawCb = fnPtr;
}

void SetO2CylinderLevelDrawCb(cylinderLvlCb_t fnPtr)
{
	o2CylinderDrawCb = fnPtr;
}

void SetN2CylinderLevelDrawCb(cylinderLvlCb_t fnPtr)
{
	n2CylinderDrawCb = fnPtr;
}

void SetCO2CylinderLevelDrawCb(cylinderLvlCb_t fnPtr)
{
	co2CylinderDrawCb = fnPtr;
}

void SetBulb1DrawCb(btnDrawCb_t fnPtr)
{
	bulb1DrawCb = fnPtr;
}

void SetBulb2DrawCb(btnDrawCb_t fnPtr)
{
	bulb2DrawCb = fnPtr;
}

void SetSocketDrawCb(btnDrawCb_t fnPtr)
{
	socketDrawCb = fnPtr;
}

void SetInterlockPurgeDrawCb(btnDrawCb_t fnPtr)
{
	interlockDrawCb = fnPtr;
}

void SetMainPurgeDrawCb(btnDrawCb_t fnPtr)
{
	mainPurgeDrawCb = fnPtr;
}

void SetWaterLevelDrawCb(void (*fnPtr)(waterLevel_t level))
{
  waterLevelDrawCb = fnPtr;
}
void SetOxygenSetPoint(float oxygenSet)
{
        if(flagAnoxic == 1)
        {
            oxygenSetpoint = 0;
        }
        else
        {
          oxygenSetpoint = oxygenSet;
        }
	
}

void SetTemperatureSetPoint(float temperatureSet)
{
	temperatureSetpoint = temperatureSet;
}

void SetPressureSetPoint(float prsrSet)
{
	pressureSetpoint = prsrSet;
}

void SetHumiditySetPoint(uint8_t humSet)
{
  humiditySetpoint = humSet;
}

void SetCo2SetPoint(float co2Set)
{
  co2SetPoint = co2Set;
}

void SetStatusMsgDrawCb(drawCB_t fnPtr)
{
	statusMsgDrawCb = fnPtr;
}

float GetOxygenSetPoint(void)
{
	return oxygenSetpoint;
}

float GetCo2SetPoint(void)
{
  return co2SetPoint;
}

float GetTemperatureSetPoint(void)
{
	return temperatureSetpoint;
}

uint8_t GetHumiditySetPoint(void)
{
  return humiditySetpoint;
}


float GetPressureSetPoint(void)
{
	return pressureSetpoint;
}

void ClearSensorString(void)
{
	memset(oxygenStr,0,sizeof(oxygenStr));
	memset(temperatureStr,0,sizeof(temperatureStr));
	memset(pressureStr,0,sizeof(pressureStr));
	memset(humidityStr,0,sizeof(humidityStr));
	memset(statusMsg,0,sizeof(statusMsg));
    memset(co2Str,0,sizeof(co2Str));
}
  extern calibrationMemory_t *calibMem;
extern volatile float o2SensorValue;
void LoadSensorVal(void)
{
   if(GetTemperatureAndHumdity(&temperature, &humidity) == HDC_1080_SUCCESS)
    {
      currentHumidity =(uint8_t) humidity;
      currentTemperature = temperature;
      
      currentTemperature= ((currentTemperature) * calibMem->temperature);         //24March2021 changes
      currentHumidity= ((currentHumidity) * calibMem->humidity);
    }
    else
    {
      currentHumidity = HUMIDITY_INVALID_VAL;
      currentTemperature = TEMPERATURE_INVALID_VAL;
    }

    // get oxygen 
    //currentOxygen = GetOxygen();
   currentOxygen = o2SensorValue;
    
    // get chamber pressure
    currentPressure = GetChamberPressure();
    
    // get co2 Level
    if(GetCo2SensorVal(&currentCo2) != CO2_SENSOR_SUCCESS)
    {
      currentCo2 = CO2_SENSOR_INVALID_VAL;
    }
	
    //get O2 pressure
    if(o2Cylinder == OFF_STATE)
    {
		currentO2CylinderPrsr = GetO2Pressure();
    }
	
    //get N2 pressure
    if(n2Cylinder == OFF_STATE)
    {
		currentN2CylinderPrsr = GetN2Pressure();
    }
    
    if(co2State == OFF_STATE)
    {
        currentCo2CylinderPrsr = GetCO2Pressure();
    }
}

// should be called for the first time when the timer is to be started
static void StartTaskTimer(void)
{
	timerTickStart = HAL_GetTick();
}

void ControlMainPurge(void)
{
	// start the interlock relay
  if(mainPurge == OFF_STATE)
  {
    mainPurge = ON_STATE;
    mainPurgeStartTick = HAL_GetTick();
  }
  else
  {
    mainPurge = OFF_STATE;
    mainPurgeStartTick = 0;
  }
  mainPurgeDrawCb(mainPurge);
}

void ControlInterlockPurge(void)
{
	// start the interlock relay
  if(interlockPurge == OFF_STATE)
  {
    interlockPurge = ON_STATE;
    INTERLOCK_PURGING_ON();
    interlockPurgeStartTick = HAL_GetTick();
  }
  else
  {
    interlockPurge = OFF_STATE;
    INTERLOCK_PURGING_OFF();
    interlockPurgeStartTick = 0;
  }
  interlockDrawCb(interlockPurge);
}

void ControlBulb1Btn(void)
{
    if(bulb1 == OFF_STATE)
    {
        BULB1_ON();
        bulb1 = ON_STATE;
    }
    else
    {
        BULB1_OFF();
        bulb1 = OFF_STATE;
    }
    bulb1DrawCb(bulb1);
}

void ControlBulb2Btn(void)
{
	if(bulb2 == OFF_STATE)
    {
        BULB2_ON();
        bulb2 = ON_STATE;
    }
    else
    {
        BULB2_OFF();
        bulb2 = OFF_STATE;
    }
    bulb2DrawCb(bulb2);
}

void ControlSocketBtn(void)
{
	if(socket == OFF_STATE)
    {
        SOCKET_ON();
        socket = ON_STATE;
    }
    else
    {
        SOCKET_OFF();
        socket = OFF_STATE;
    }
    socketDrawCb(socket);
}

void DrawAllBtn(void)
{
	bulb1DrawCb(bulb1);
	bulb2DrawCb(bulb2);
	socketDrawCb(socket);
	mainPurgeDrawCb(mainPurge);
	interlockDrawCb(interlockPurge);
}

void DrawSensorVal(void)
{
  uint8_t lvl;
  uint8_t emptyN2Cylinder  =0;
  uint8_t emptyO2Cylinder  =0;
  lvl = (uint8_t)GetMappedVal(currentO2CylinderPrsr,MIN_LINE_PRESSURE_O2_KPA,MAX_LINE_PRESSURE_O2_KPA,0,CYLINDER_LVL_H);
  if(lvl == 0)
  {
	 emptyO2Cylinder = 1;
  }
  if(o2CylinderDrawCb != NULL)
  {
	  o2CylinderDrawCb(lvl,LIGHTGREEN);
  }
  
  lvl = (uint8_t)GetMappedVal(currentN2CylinderPrsr,MIN_LINE_PRESSURE_N2_KPA,MAX_LINE_PRESSURE_N2_KPA,0,CYLINDER_LVL_H);
  if(lvl == 0)
  {
	 emptyN2Cylinder = 1;
  }
  if(n2CylinderDrawCb != NULL)
  {
	  n2CylinderDrawCb(lvl,LIGHTGREEN);
  }
    /*16Dec 2023 added co2 cylinder values*/
  lvl = (uint8_t)GetMappedVal(currentCo2CylinderPrsr,MIN_LINE_PRESSURE_N2_KPA,MAX_LINE_PRESSURE_N2_KPA,0,CYLINDER_LVL_H);
  if(co2CylinderDrawCb != NULL)
  {
	  co2CylinderDrawCb(lvl,LIGHTGREEN);
  }
  
  
  if(emptyN2Cylinder == 1 && emptyO2Cylinder == 1)
  {
	  strcpy((char *)tempBuff,"N2 & O2 empty");
  }
  else if(emptyN2Cylinder == 1)
  {
	  strcpy((char *)tempBuff,"N2 empty");
  }
  else if(emptyO2Cylinder == 1)
  {
	  strcpy((char *)tempBuff,"O2 empty");
  }
  else{
	  memset(tempBuff,0,sizeof(tempBuff));
  }
  if(strcmp((const char *)tempBuff,(const char *)statusMsg) != 0)
  {
      strcpy((char *)statusMsg,(const char *)tempBuff);
      if(statusMsgDrawCb != NULL)
      {
        statusMsgDrawCb(statusMsg);  
      }
      
  }
  
  
  // check whether line pressure is less than 
  
  // check and draw humidity
  if(currentHumidity != HUMIDITY_INVALID_VAL)
  {
    snprintf((char *)tempBuff,sizeof(tempBuff),HUMIDITY_STRING_FORMAT,currentHumidity);
  }
  else
  {
    strcpy((char *)tempBuff,(const char *)"NA");
  }
  
  if(strcmp((const char *)tempBuff,(const char *)humidityStr) != 0)
  {
	  // there is change in temperature value so draw function to be called
	  strcpy((char *)humidityStr,(const char *)tempBuff);
	  if(humidDrawCb != NULL)
	  {
		humidDrawCb(humidityStr);  
	  }
//          if(co2DrawCb != NULL)       //15Oct2024
//	  {
//		co2DrawCb(humidityStr);  
//	  }
  }
  extern uint16_t o2MovingAvgResult;
  //check and draw oxygen
  snprintf((char *)tempBuff,sizeof(tempBuff),OXYGEN_STRING_FORMAT,currentOxygen); /*to do: revert */
  //snprintf((char *)tempBuff,sizeof(tempBuff),"%04d",o2MovingAvgResult);
  if(strcmp((const char *)tempBuff,(const char *)oxygenStr) != 0)     /*to do: revert */             
  {
	  // there is change in temperature value so draw function to be called
	  strcpy((char *)oxygenStr,(const char *)tempBuff);
	  if(oxygenDrawCb != NULL)
	  {
		oxygenDrawCb(oxygenStr);
	  }
  }
  
  
  
  if(currentCo2 != CO2_SENSOR_INVALID_VAL)
  {
    snprintf((char *)tempBuff,sizeof(tempBuff),CO2_STRING_FORMAT,currentCo2);
  }
  else
  {
    strcpy((char *)tempBuff,(const char *)"NA");
  }
  if(strcmp((const char *)tempBuff,(const char *)co2Str) != 0)
  {
	  // there is change in temperature value so draw function to be called
	  strcpy((char *)co2Str,(const char *)tempBuff);
	  if(co2DrawCb != NULL)
	  {
      co2DrawCb(co2Str);  
	  }
  }
  
  
  //check and draw pressure
  snprintf((char *)tempBuff,sizeof(tempBuff),PRESSURE_STRING_FORMAT,currentPressure);
  if(strcmp((const char *)tempBuff,(const char *)pressureStr) != 0)
  {
	  // there is change in temperature value so draw function to be called
	  strcpy((char *)pressureStr,(const char *)tempBuff);
	  if(prsrDrawCb != NULL)
	  {
		prsrDrawCb(pressureStr);  
	  }
  }
  
  //check and draw temperature
  
  if(currentTemperature != TEMPERATURE_INVALID_VAL)
  {
    snprintf((char *)tempBuff,sizeof(tempBuff),TEMPERATURE_STRING_FORMAT,currentTemperature);
  }
  else
  {
    strcpy((char *)tempBuff,(const char *)"NA");
  }
  
  if(strcmp((const char *)tempBuff,(const char *)temperatureStr) != 0)
  {
	  // there is change in temperature value so draw function to be called
	  strcpy((char *)temperatureStr,(const char *)tempBuff);
	  if(tempDrawCb != NULL)
	  {
		tempDrawCb(temperatureStr);  
	  }
  }

}


void O2ValveStateMachine(void)
{
	float error;
	switch(o2Cylinder)
	{
		case OFF_STATE:
			// wait for the off time and start
			if(TimeSpent(o2ValveOffStartTick,o2ValveOffTimeInMs))
			{
				if(currentOxygen < (oxygenSetpoint - OXYGEN_CONTROL_THRESHOLD))
				{
					O2_CYLINDER_ON();
					o2Cylinder = ON_STATE;
					o2ValveOnStartTick = GetStartTime();
					//TODO decide the ON time here
					error = oxygenSetpoint - currentOxygen;
					o2ValveOnTimeInMs = (uint32_t)(O2_TIME_P_FACTOR*error);
					if(o2ValveOnTimeInMs < O2_VALVE_MIN_ON_TIME_MS)
					{
						o2ValveOnTimeInMs = O2_VALVE_MIN_ON_TIME_MS;
					}
					else if(o2ValveOnTimeInMs > O2_VALVE_MAX_ON_TIME_MS)
					{
						o2ValveOnTimeInMs = O2_VALVE_MAX_ON_TIME_MS;
					}
				}
				else
				{
					O2_CYLINDER_OFF();
					o2Cylinder = OFF_STATE;
				}
			}
		break;

		case ON_STATE:
			if(TimeSpent(o2ValveOnStartTick,o2ValveOnTimeInMs))
			{
				O2_CYLINDER_OFF();
				o2Cylinder = OFF_STATE;
				o2ValveOffStartTick = GetStartTime();
			}
		break;
	}
}

void N2ValveStateMachine(void)
{
	float error;
	switch(n2Cylinder)
	{
		case OFF_STATE:
			if(TimeSpent(n2ValveOffStartTick,n2ValveOffTimeInMs))
			{
				// switch ON The valve if oxygen is greater than oxygen setpoint 
				if(currentOxygen > (oxygenSetpoint + OXYGEN_CONTROL_THRESHOLD))
				{
					N2_CYLINDER_ON();
					n2Cylinder = ON_STATE;
					n2ValveOnStartTick = GetStartTime();
					//TODO decide the ON time here
					error = currentOxygen - oxygenSetpoint;
					n2ValveOnTimeInMs = (uint32_t)(N2_TIME_P_FACTOR*error);
					if(n2ValveOnTimeInMs < N2_VALVE_MIN_ON_TIME_MS)
					{
						n2ValveOnTimeInMs = N2_VALVE_MIN_ON_TIME_MS;
					}
					else if(n2ValveOnTimeInMs > N2_VALVE_MAX_ON_TIME_MS)
					{
						n2ValveOnTimeInMs = N2_VALVE_MAX_ON_TIME_MS;
					}
				}
                else if(currentCo2 > (co2SetPoint + CO2_CONTROL_THRESHOLD))
                {
                    N2_CYLINDER_ON();
					n2Cylinder = ON_STATE;
					n2ValveOnStartTick = GetStartTime();
					//TODO decide the ON time here
					error = currentCo2 - co2SetPoint;
					n2ValveOnTimeInMs = (uint32_t)(N2_TIME_P_FACTOR*error);
					if(n2ValveOnTimeInMs < N2_VALVE_MIN_ON_TIME_MS)
					{
						n2ValveOnTimeInMs = N2_VALVE_MIN_ON_TIME_MS;
					}
					else if(n2ValveOnTimeInMs > N2_VALVE_MAX_ON_TIME_MS)
					{
						n2ValveOnTimeInMs = N2_VALVE_MAX_ON_TIME_MS;
					}
                }
				else
				{
					N2_CYLINDER_OFF();
					n2Cylinder = OFF_STATE;
				}
			}
		break;

		case ON_STATE:
			// switch off after ON time
			if(TimeSpent(n2ValveOnStartTick,n2ValveOnTimeInMs))
			{
				N2_CYLINDER_OFF();
				n2Cylinder = OFF_STATE;
				n2ValveOffStartTick = GetStartTime();
			}
		break;
	}
}

void ChamberPressureValveStateMachine(void)
{
  float error;
  switch(n2PrsrCylinder)
  {
      case OFF_STATE:
      if(TimeSpent(n2PrsrValOffStartTick,n2PrsrValveOffTimeInMs))
      {
        //if((currentPressure < (pressureSetpoint - PRESSURE_CONTROL_THRESHOLD)) && n2Cylinder == OFF_STATE)
        if((currentPressure < (pressureSetpoint - PRESSURE_CONTROL_THRESHOLD)))
				{
					N2_PRSR_CYLINDER_ON();
					n2PrsrCylinder = ON_STATE;
          
					n2PrsrValOnStartTick = GetStartTime();
          
					//TODO decide the ON time here
					error = pressureSetpoint - currentPressure;
					n2PrsrValveOnTimeInMs =(uint32_t)( N2_TIME_PRESSURE_FACTOR*error);
					if(n2PrsrValveOnTimeInMs < PRSR_N2_VALVE_MIN_ON_TIME_MS)
					{
						n2PrsrValveOnTimeInMs = PRSR_N2_VALVE_MIN_ON_TIME_MS;
					}
					else if(n2PrsrValveOnTimeInMs > PRSR_N2_VALVE_MAX_ON_TIME_MS)
					{
						n2PrsrValveOnTimeInMs = PRSR_N2_VALVE_MAX_ON_TIME_MS;
					}
          
          PRESSURE_RELEASE_OFF();
					pressureRelease = OFF_STATE;
          relValveOffStartTick = GetStartTime();
				}
        else
        {
          N2_PRSR_CYLINDER_OFF();
					n2PrsrCylinder = OFF_STATE;
        }
      }
      break;
      
      case ON_STATE:
        if(TimeSpent(n2PrsrValOnStartTick,n2PrsrValveOnTimeInMs))
        {
          N2_PRSR_CYLINDER_OFF();
          n2PrsrCylinder = OFF_STATE;
          n2PrsrValOffStartTick = GetStartTime();
        }
      break;
  }
}

void PressureRelValveStateMachine(void)
{
	float error;
	switch(pressureRelease)
	{
		case OFF_STATE:
			if(TimeSpent(relValveOffStartTick,pressureRelValveOffTimeInMs))
			{
				if(currentPressure > (pressureSetpoint + PRESSURE_CONTROL_THRESHOLD))
				{
					PRESSURE_RELEASE_ON();
					pressureRelease = ON_STATE;
					relValveOnStartTick = GetStartTime();
					//TODO decide the ON time here
					error = currentPressure -  pressureSetpoint;
					pressureRelValveOnTimeInMs = (uint32_t) (PRSR_TIME_P_FACTOR*error);
					if(pressureRelValveOnTimeInMs < PRSR_REL_VALVE_MIN_ON_TIME_MS)
					{
						pressureRelValveOnTimeInMs = PRSR_REL_VALVE_MIN_ON_TIME_MS;
					}
					else if(pressureRelValveOnTimeInMs > PRSR_REL_VALVE_MAX_ON_TIME_MS)
					{
						pressureRelValveOnTimeInMs = PRSR_REL_VALVE_MAX_ON_TIME_MS;
					}
				}
				else
				{
					PRESSURE_RELEASE_OFF();
					pressureRelease = OFF_STATE;
				}
			}
		break;

		case ON_STATE:
			if(TimeSpent(relValveOnStartTick,pressureRelValveOnTimeInMs))
			{
				PRESSURE_RELEASE_OFF();
				pressureRelease = OFF_STATE;
				relValveOffStartTick = GetStartTime();
			}
		break;
	}
}

uint8_t CheckO2IsNearAchieved(void)
{
    float error;
    if(currentOxygen > oxygenSetpoint)
    {
        error = currentOxygen - oxygenSetpoint;
        if(error < O2_NEAR_ACHIEVE_DIFFERENCE)
        {
            return 1;
        }
        else
        {
            return 0;
        }
    }
    else
    {
        error = oxygenSetpoint - currentOxygen;
        if(error < O2_NEAR_ACHIEVE_DIFFERENCE)
        {
            return 1;
        }
        else
        {
            return 0;
        }
    }
}

void Co2ControlStateMachine(void)
{
	float error;
	switch(co2State)
	{
		case OFF_STATE:
			
				// CHECK WHEHTER O2 is nearby achieved value
                if(CheckO2IsNearAchieved())
                {
                    if(TimeSpent(co2ValveOffStartTick,co2ValveOffTimeInMs))
                    {
                        if(currentCo2 < (co2SetPoint - CO2_CONTROL_THRESHOLD))
                        {
                            CO2_VALVE_ON();
                            co2State = ON_STATE;
                            co2ValveOnStartTick = GetStartTime();
                            //TODO decide the ON time here
                            error = co2SetPoint - currentCo2;
                            co2ValveOnTimeInMs = (uint32_t) (CO2_TIME_P_FACTOR*error);
                            if(co2ValveOnTimeInMs < CO2_VALVE_MIN_ON_TIME_MS)
                            {
                                co2ValveOnTimeInMs = CO2_VALVE_MIN_ON_TIME_MS;
                            }
                            else if(co2ValveOnTimeInMs > CO2_VALVE_MAX_ON_TIME_MS)
                            {
                                co2ValveOnTimeInMs = CO2_VALVE_MAX_ON_TIME_MS;
                            }
                        }
                        else
                        {
                            CO2_VALVE_OFF();
                            co2State = OFF_STATE;
                        }
                    }
                }
		break;

		case ON_STATE:
			if(TimeSpent(co2ValveOnStartTick,co2ValveOnTimeInMs))
			{
				CO2_VALVE_OFF();
				co2State = OFF_STATE;
				co2ValveOffStartTick = GetStartTime();
			}
		break;
	}
}



void ControlTemperature(void)
{
  // control temperature
    if(currentTemperature < (temperatureSetpoint - TEMP_CONTROL_THRESHOLD))
    {
      HEATER_ON();
      heater = ON_STATE;
    }
    else if(currentTemperature > temperatureSetpoint)
    {
      HEATER_OFF();
      heater = OFF_STATE;
    }
}

void ControlHumidity(void)
{
    if(currentHumidity > (humiditySetpoint + HUMIDITY_CONTROL_THRESHOLD))
    {
      HUMIDITY_ON();
    }
    else if(currentHumidity < (humiditySetpoint - HUMIDITY_CONTROL_THRESHOLD))
    {
      HUMIDITY_OFF();
    }
}
/*
void CheckWaterLevel(void)
{
  waterLevel_t waterLvl;
    //check and draw water level
  waterLvl = GetWaterLevel();
  if(currentWaterLevel != waterLvl)
  {
    currentWaterLevel = waterLvl;
    waterLevelDrawCb(currentWaterLevel);
  }
  
  // take actions here if ther is no water then indicate or flash
  
}
*/
void UpdateAllDrawables(void)
{
	ClearSensorString();
	LoadSensorVal();
	DrawSensorVal();
	DrawAllBtn();
 // CheckWaterLevel();
}

void StopController(void)
{
	n2ValveOffStartTick = 0;
	o2ValveOffStartTick = 0;
	relValveOffStartTick = 0;
	n2PrsrValOffStartTick = 0;
  
	// switch OFF all the valve
	N2_CYLINDER_OFF();
	n2Cylinder = OFF_STATE;
	
	O2_CYLINDER_OFF();
	o2Cylinder = OFF_STATE;
	
	PRESSURE_RELEASE_OFF();
	pressureRelease = OFF_STATE;
	
	HEATER_OFF();
	heater = OFF_STATE;
  
  N2_PRSR_CYLINDER_OFF();
  n2PrsrCylinder = OFF_STATE;
  
  interlockPurge = OFF_STATE;
  INTERLOCK_PURGING_OFF();
  
  HUMIDITY_OFF();
  
  CO2_VALVE_OFF();
  co2State = OFF_STATE;
  
  DisableLogger();
}

void StartController(void)
{
	// before starting reset all the values to original state
	StopController();
	StartTaskTimer();
	LoadSensorVal();
	EnableLogger();
}

uint32_t displaySensorValWithoutControlTick = 0;
void DisplaySensorValWithoutControl(void)
{	
	if(TimeSpent(displaySensorValWithoutControlTick,DISPLAY_UPDATE_TIME_MS))
	{
		displaySensorValWithoutControlTick = GetStartTime(); 
		LoadSensorVal();	
		DrawSensorVal();
	}
}

void Controller(void)
{
	// read all the values every one second and take control action accordingly
	if((HAL_GetTick() - timerTickStart) >= REFRESH_PARAMS_TIME_MS)
    {
		// restart the timer again
		StartTaskTimer();
		//update oxygen, pressure, temperature
		LoadSensorVal();	
		// control this at every one second
		ControlHumidity();
		ControlTemperature();
	}
  
  if(TimeSpent(displayUpdateStartTick,DISPLAY_UPDATE_TIME_MS))
  {
      displayUpdateStartTick = GetStartTime(); 
      DrawSensorVal();
  }
  
    O2ValveStateMachine();
    N2ValveStateMachine();
    PressureRelValveStateMachine();
    Co2ControlStateMachine();
    ChamberPressureValveStateMachine();
  //CheckWaterLevel();
  
  if(mainPurge == ON_STATE)
  {
    if((HAL_GetTick() - mainPurgeStartTick) >= MAIN_PURGE_TIME_MS)
    {
      mainPurge = OFF_STATE;
      mainPurgeDrawCb(mainPurge);
    }
    else
    {
      o2ValveOffTimeInMs = MAIN_PURGE_O2_VALVE_OFF_TIME_MS;
      n2ValveOffTimeInMs = MAIN_PURGE_N2_VALVE_OFF_TIME_MS;
      pressureRelValveOffTimeInMs = MAIN_PURGE_PRSR_REL_VALVE_OFF_TIME_MS;
      n2PrsrValveOffTimeInMs =MAIN_PURGE_PRSR_N2_VALVE_OFF_TIME_MS;
      co2ValveOffTimeInMs = MAIN_PURGE_CO2_VALVE_OFF_TIME_MS;
    }
  }
  else
  {
    o2ValveOffTimeInMs = O2_VALVE_OFF_TIME_MS;
    n2ValveOffTimeInMs = N2_VALVE_OFF_TIME_MS;
    pressureRelValveOffTimeInMs = PRSR_REL_VALVE_OFF_TIME_MS;
    n2PrsrValveOffTimeInMs = PRSR_N2_VALVE_OFF_TIME_MS;
    co2ValveOffTimeInMs = CO2_VALVE_OFF_TIME_MS;
  }
  
  if(interlockPurge == ON_STATE)
  {
    if((HAL_GetTick() - interlockPurgeStartTick) >= INTERLOCK_PURGE_TIME_MS)
    {
      interlockPurge = OFF_STATE;
      INTERLOCK_PURGING_OFF();
      interlockDrawCb(interlockPurge);
    }
  }
}

void UpdateLogData(loggingMemory_t *currentLog)
{
        if(currentOxygen < 0.1)
        {
          currentLog->oxygen=0.00;              
        }       
        else
        {
          currentLog->oxygen=currentOxygen;             
        }
  //currentLog->oxygen=currentOxygen;
	currentLog->chamberPressure=currentPressure;
	currentLog->temperature=currentTemperature;
	currentLog->humidity=currentHumidity;
	currentLog->outputRelayStatus=0xabcd;
	currentLog->inputSwStatus=0xabcd;
	LoadDateTime(&currentLog->timestamp);
	currentLog->checksum=GetCRC((uint8_t *)currentLog,26);
  //currentLog->checksum=0xFFFF;
	currentLog->reserved=0xAAAAAAAA;
}