#include "logger.h"
#include "memorydriver.h"
#include "memoryport.h"
#include "controller.h"
#include "timespent.h"
#include "logscreen.h"

#define LOGGER_UPDATE_INTERVAL_MS		(30*1000)
uint8_t flagLoggerEnable = 0;
uint32_t loggerStartTick = 0;
static uint32_t currentSectorStartAddress=0;
static uint32_t currentSectorEndAddress=0;
static uint32_t currentAddress=0;
static uint32_t startAddress=0;
static uint32_t currentSector = 0;
static uint32_t logUpdateInterval;
loggingMemory_t	log;

void InitLogger(void)
{
	/*Find the Start address and End address*/ 
	uint8_t memDataPtr;
	uint32_t i=0;
	uint32_t readMemAddress=0;

	//Find current sector where last log written
	for(i=LOG_MEMORY_START_SECTOR;i<=LOG_MEMORY_END_SECTOR;i++)
	{
		readMemAddress=i*SECTOR_SIZE + (SECTOR_SIZE - 1);
		ReadMemory(readMemAddress,&memDataPtr,1);
		if(memDataPtr != USER_SECTOR_END_ADD_DATA)
		{
			currentSector=i;
			break;
		}
	}
	
	//TODO if the current sector is not found in the above iterations
	// then use timestamp to find the current sector
	

	//Find End address from current sector
	currentSectorStartAddress=currentSector*SECTOR_SIZE+LAST_BYTE_LOCATION_LOGPACKET;
	currentSectorEndAddress=(currentSector+1)*SECTOR_SIZE-LOG_DATA_SIZE_BYTES;

	for(i=currentSectorStartAddress;i<currentSectorEndAddress; i+=LOG_DATA_SIZE_BYTES)
	{
		readMemAddress=i;
		ReadMemory(readMemAddress,&memDataPtr,1);
		if(memDataPtr!=USER_LOG_END_ADD_DATA)
		{
			currentAddress=i-LAST_BYTE_LOCATION_LOGPACKET;
			break;
		}
	}
	
	//Default condition 
	if(currentSector<LOG_MEMORY_START_SECTOR || currentSector>LOG_MEMORY_END_SECTOR || currentAddress<(LOG_MEMORY_START_SECTOR*SECTOR_SIZE) || currentAddress>((LOG_MEMORY_END_SECTOR+1)*SECTOR_SIZE))
	{
		currentSector=LOG_MEMORY_START_SECTOR;
		currentAddress=LOG_MEMORY_START_SECTOR*SECTOR_SIZE;
	}
	
	//Find Start Adderss from current sector
	if(currentSector != LOG_MEMORY_END_SECTOR)
	{
		readMemAddress=(currentSector+2)*SECTOR_SIZE-1;
		ReadMemory(readMemAddress,&memDataPtr,1);
		if(memDataPtr==USER_LOG_END_ADD_DATA)
		{
			startAddress=(currentSector+1)*SECTOR_SIZE;
		}
    else
    {
        startAddress=LOG_MEMORY_START_SECTOR*SECTOR_SIZE;
    }
	}
	else
	{
		startAddress=LOG_MEMORY_START_SECTOR*SECTOR_SIZE;
	}
	
	logUpdateInterval = LOGGER_UPDATE_INTERVAL_MS;
}

void UpdateLogToMemory(void)
{
	uint32_t startSector = 0;
	UpdateLogData(&log);
	if(currentAddress < (currentSector+1)*SECTOR_SIZE)				//Check if address is in current sector if not Erase next sector and update
	{
		// update the value to memory
		WriteMemory(currentAddress,(uint8_t *)&log,LOG_DATA_SIZE_BYTES);
		currentAddress=currentAddress+LOG_DATA_SIZE_BYTES;
    if(currentAddress == (currentSector+1)*SECTOR_SIZE)
    {
        if((currentSector+1) > LOG_MEMORY_END_SECTOR)
        {
           EraseSector(LOG_MEMORY_START_SECTOR,LOG_MEMORY_START_SECTOR);
        }
        else
        {
            EraseSector((currentSector+1),(currentSector+1));
        }
    }
	}
	else
	{
		// Erase sector and update the value to memory
		currentSector=currentSector+1;
		if(currentSector > LOG_MEMORY_END_SECTOR)
		{
			currentSector = LOG_MEMORY_START_SECTOR;
		}
		currentAddress=currentSector*SECTOR_SIZE;
		
		if(startAddress == currentAddress)
		{
			startSector = currentSector + 1;
			if(startSector > LOG_MEMORY_END_SECTOR)
			{
				startSector = LOG_MEMORY_START_SECTOR;
			}
			startAddress = startSector*SECTOR_SIZE;
		}
		
		WriteMemory(currentSector,(uint8_t *)&log,LOG_DATA_SIZE_BYTES);
		currentAddress=currentAddress+LOG_DATA_SIZE_BYTES;
	}
}

void Logger(void)
{
	//
	if(flagLoggerEnable == 1)
	{
		if(TimeSpent(loggerStartTick,logUpdateInterval))
		{
			loggerStartTick = GetStartTime();
			UpdateLogToMemory();
		}
	}
}

uint32_t GetTotalNumberOfLogs(void)
{
	uint32_t numLogs = 0;
	if(startAddress == currentAddress)
	{
		return numLogs;
	}
	
	if(startAddress < currentAddress)
	{
		numLogs = (currentAddress - startAddress)/LOG_DATA_SIZE_BYTES;
	}
	else
	{
		numLogs = (((LOG_MEMORY_END_SECTOR+1)*SECTOR_SIZE) - startAddress)/LOG_DATA_SIZE_BYTES;
		
		numLogs += (currentAddress - (LOG_MEMORY_START_SECTOR*SECTOR_SIZE))/LOG_DATA_SIZE_BYTES;
	}
	
	return numLogs;
}

// will always start from 0
loggingMemory_t* GetLog(uint32_t logIndex)
{
	uint32_t numLogs; 
	uint32_t logAddr;
	uint32_t availableIndexInTop;
	numLogs = GetTotalNumberOfLogs();
	if(logIndex < numLogs)
	{
		if(startAddress < currentAddress)
		{
			logAddr = currentAddress - ((logIndex + 1)*LOG_DATA_SIZE_BYTES);
		}
		else
		{
			availableIndexInTop = (currentAddress - (LOG_MEMORY_START_SECTOR*SECTOR_SIZE))/LOG_DATA_SIZE_BYTES;
			if(logIndex < availableIndexInTop)
			{
				logAddr = currentAddress - ((logIndex + 1)*LOG_DATA_SIZE_BYTES);
			}
			else
			{
				logAddr = ((LOG_MEMORY_END_SECTOR+1)*SECTOR_SIZE) - ((logIndex - availableIndexInTop + 1)*LOG_DATA_SIZE_BYTES);
			}
		}		
		ReadMemory(logAddr,(uint8_t *)&log,LOG_DATA_SIZE_BYTES);
	}
	return (&log);
}

void ClearAllLogs(void)
{
	uint32_t i;
  for(i=LOG_MEMORY_START_SECTOR;i<=LOG_MEMORY_END_SECTOR;i++)
	{
		ShowLoggingProgressBar((i-LOG_MEMORY_START_SECTOR+1),(LOG_MEMORY_END_SECTOR - LOG_MEMORY_START_SECTOR+1));
    EraseSector(i,i);
    
	}
  currentSector = LOG_MEMORY_START_SECTOR;
  currentAddress=LOG_MEMORY_START_SECTOR*SEC_SIZE;
  startAddress=currentAddress;
}

void EnableLogger(void)
{
	flagLoggerEnable = 1;
  loggerStartTick = GetStartTime();
	UpdateLogToMemory();
}

void DisableLogger(void)
{
	flagLoggerEnable = 0;
}