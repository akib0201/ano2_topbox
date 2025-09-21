#ifndef _HDC1080_H
#define _HDC1080_H

#include "HDC1080_port.h"

#define  REG_Temperature   0x00
#define  REG_Humidity   0x01
#define  REG_Config   0x02
#define  REG_SER_1   0xfb
#define  REG_SER_2   0xfc
#define  REG_SER_3   0xfd
#define  REG_ManufactureID   0xfe //0x5449
#define  REG_DeviceID   0xff //0x1050

#define HUMIDITY_INVALID_VAL      (0xff)
#define TEMPERATURE_INVALID_VAL   (-1)


typedef enum
{
  HDC_1080_SUCCESS,
  HDC_1080_FAILED
}hdc1080Status_t;

hdc1080Status_t InitHDC1080(void);

hdc1080Status_t GetHumidity(float *humidResult);
hdc1080Status_t GetTemperature(float *temperature);
hdc1080Status_t GetTemperatureAndHumdity(float *temperature,float *humidResult);
hdc1080Status_t GetDeviceId(uint16_t *deviceID);
hdc1080Status_t GetSerialNumber(uint16_t *serialNum);
hdc1080Status_t GetManufacuturerId(uint16_t *manID);

#endif