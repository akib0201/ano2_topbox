#include "HDC1080.h"

#define HDC_RESPONSE_TIMEOUT  50

uint8_t hdc1080deviceId[2];
uint8_t hdc1080Humidity[2];
uint8_t hdc1080TempHumidity[4];
uint8_t hdc1080Temperature[2];

hdc1080Status_t InitHDC1080(void)
{
	InitHdcI2c();
        SHT2x_SetResolution(RES_14_12);
  return HDC_1080_SUCCESS;
}

hdc1080Status_t GetHumidity(float *humidResult)
{
   *humidResult = SHT2x_GetRelativeHumidity(1);
    return HDC_1080_SUCCESS;
//  if(HdcI2cReadRegister(REG_Humidity,hdc1080Humidity,2,HDC_RESPONSE_TIMEOUT) == HDC_I2C_SUCCESS)
//  {
//      *humidResult=((hdc1080Humidity[0]&0x00ff)<<8) | hdc1080Humidity[1];
//      *humidResult=(((float)*humidResult/65536.0)*100);
//      return HDC_1080_SUCCESS;
//  }
//  else 
//  {
//    *humidResult = HUMIDITY_INVALID_VAL;
//    return HDC_1080_FAILED;
//  }
  
  
}
hdc1080Status_t GetTemperature(float *temperature)
{
  *temperature = SHT2x_GetTemperature(1);
   return HDC_1080_SUCCESS;
//  if(HdcI2cReadRegister(REG_Temperature,hdc1080Temperature,2,HDC_RESPONSE_TIMEOUT) ==HDC_I2C_SUCCESS )
//  {
//     *temperature=((hdc1080Temperature[0]&0x00ff)<<8) | hdc1080Temperature[1];
//    *temperature= ((((float)*temperature)/65536.0)*165.0)-40.0;
//    return HDC_1080_SUCCESS;
//  }
//  else 
//  {
//    *temperature = TEMPERATURE_INVALID_VAL;
//    return HDC_1080_FAILED;
//  }
}

hdc1080Status_t GetDeviceId(uint16_t *deviceID)
{
  if(HdcI2cReadRegister(REG_DeviceID,hdc1080deviceId,2,100)== HDC_I2C_SUCCESS)
  {
    *deviceID=((hdc1080deviceId[0]&0x00ff)<<8) | hdc1080deviceId[1];
    return HDC_1080_SUCCESS;
  }
  else 
  {
    return HDC_1080_FAILED;
  }
}

hdc1080Status_t GetTemperatureAndHumdity(float *temperature,float *humidResult)
{
  *temperature = SHT2x_GetTemperature(1);
   *humidResult = SHT2x_GetRelativeHumidity(1);
    return HDC_1080_SUCCESS;
//  if(HdcI2cReadRegister(REG_Temperature,hdc1080TempHumidity,4,HDC_RESPONSE_TIMEOUT) == HDC_I2C_SUCCESS)
//  {
//    *temperature=((hdc1080TempHumidity[0]&0x00ff)<<8) | hdc1080TempHumidity[1];
//    *temperature= ((((float)*temperature)/65536.0)*165.0)-40.0;
//    
//    *humidResult=((hdc1080TempHumidity[2]&0x00ff)<<8) | hdc1080TempHumidity[3];
//    *humidResult=(((float)*humidResult/65536.0)*100);
//    
//    return HDC_1080_SUCCESS;
//  }
//  else 
//  {
//    *temperature = TEMPERATURE_INVALID_VAL;
//    *humidResult = HUMIDITY_INVALID_VAL;
//    return HDC_1080_FAILED;
//  }
}