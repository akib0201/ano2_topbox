#ifndef __LOGGER_H
#define __LOGGER_H
#include "date_time.h"

typedef __packed struct
{
	float oxygen;
	float chamberPressure;
	float temperature;
	float humidity;
	uint16_t outputRelayStatus;
	uint16_t inputSwStatus;
	dateTime_t timestamp;
	uint16_t checksum;
	uint32_t reserved;		// will be always 0xAAAA pattern byte
}loggingMemory_t;

#define LOG_MEMORY_START_SECTOR				5	
#define LOG_MEMORY_END_SECTOR				504
#define SECTOR_SIZE							4096

#define LOG_DATA_SIZE_BYTES					sizeof(loggingMemory_t)
#define USER_SECTOR_END_ADD_DATA			0xAA
#define USER_LOG_END_ADD_DATA				USER_SECTOR_END_ADD_DATA
#define LAST_BYTE_LOCATION_LOGPACKET		(LOG_DATA_SIZE_BYTES - 1)

void InitLogger(void);
void Logger(void);
uint32_t GetTotalNumberOfLogs(void);
loggingMemory_t* GetLog(uint32_t logIndex);
void ClearAllLogs(void);
void EnableLogger(void);
void DisableLogger(void);


#endif