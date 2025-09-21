#include "usb_mass_storage.h"
#include "logscreen.h"
#include "logger.h"
#include "crc.h"
FATFS USBDISKFatFs;           /* File system object for USB disk logical drive */
FIL MyFile;                   /* File object */
char USBDISKPath[4];          /* USB Host logical drive path */
USBH_HandleTypeDef hUSB_Host; /* USB Host handle */

typedef enum {
  APPLICATION_IDLE = 0,  
  APPLICATION_START,    
  APPLICATION_RUNNING,
}MSC_ApplicationTypeDef;

MSC_ApplicationTypeDef Appli_state = APPLICATION_IDLE;

/* Private function prototypes -----------------------------------------------*/ 
static void USBH_UserProcess(USBH_HandleTypeDef *phost, uint8_t id);
static void MSC_Application(void);

void InitUSBMassStorage(void)
{
	/*##-1- Link the USB Host disk I/O driver ##################################*/
  if(FATFS_LinkDriver(&USBH_Driver, USBDISKPath) == 0)
  {
    /*##-2- Init Host Library ################################################*/
    USBH_Init(&hUSB_Host, USBH_UserProcess, 0);
    
    /*##-3- Add Supported Class ##############################################*/
    USBH_RegisterClass(&hUSB_Host, USBH_MSC_CLASS);
    
    /*##-4- Start Host Process ###############################################*/
    USBH_Start(&hUSB_Host);
    
    /*##-5- Run Application (Blocking mode) ##################################*/
  }
}

void USBHostBackGroundTask(void)
{
	/* USB Host Background task */
    USBH_Process(&hUSB_Host);
      switch(Appli_state)
      {
      case APPLICATION_START:
        MSC_Application();
        Appli_state = APPLICATION_IDLE;
        break;
        
      case APPLICATION_IDLE:
      default:
        break;      
      }
}


/**
  * @brief  Main routine for Mass Storage Class
  * @param  None
  * @retval None
  */
  
uint8_t wtext[500];
static void MSC_Application(void)
{
  loggingMemory_t* logData;
  FRESULT res;                                          /* FatFs function common result code */
  uint32_t byteswritten;
  uint32_t numLogs;
  uint32_t i;
  uint16_t checksum;
  /* Register the file system object to the FatFs module */
	if(f_mount(&USBDISKFatFs, (TCHAR const*)USBDISKPath, 0) != FR_OK)
	{
		/* FatFs Initialization Error */
		ShowLoggingStatus("Filesystem Initialization error");
	}
	else
	{
		/* Create and Open a new text file object with write access */
		if(f_open(&MyFile, "hypoxic.csv", FA_CREATE_ALWAYS | FA_WRITE) != FR_OK) 
		{
			/* 'STM32.TXT' file Open for write Error */
			ShowLoggingStatus("Error creating log file");
		}
		else
		{
			/* Write data to the text file */
			ShowLoggingStatus("Writing logs, Do not remove USB drive");
			strcpy((char *)wtext,"Date Time,Oxygen,Chamber Pressure,Temperature,Humidity\n");
			res = f_write(&MyFile, (const char *)wtext, strlen((const char *)wtext), (void *)&byteswritten);
			numLogs = GetTotalNumberOfLogs();
			for(i = 0; i < numLogs; i++)
			{
				logData = GetLog(i);
        checksum = GetCRC((uint8_t *)logData,26);
        if(checksum == logData->checksum)
        {
          snprintf((char *)wtext,sizeof(wtext),"%02u/%02u/%02u %02u:%02u:%02u,%6.2f,%6.2f,%6.2f,%6.2f\n",logData->timestamp.date,
          logData->timestamp.month,logData->timestamp.year,logData->timestamp.hours,logData->timestamp.mins,logData->timestamp.secs,logData->oxygen,logData->chamberPressure,logData->temperature,logData->humidity);
          res = f_write(&MyFile, wtext, strlen((const char *)wtext), (void *)&byteswritten);
          if((byteswritten == 0) || (res != FR_OK))
          {
            /* 'STM32.TXT' file Write or EOF Error */
            //ShowLoggingStatus("Error writing data to log file");
            break;
          }
          else
          {
            ShowLoggingProgressBar((i+1),numLogs);
          }
        }
			}
			/* Close the open text file */
			f_close(&MyFile);
      
      if(i == numLogs)
      {
        ShowLoggingStatus("Log file stored, Please remove USB drive");
      }
      else
      {
        ShowLoggingStatus("Error writing data, Please remove USB drive");
      }
		}
	}
  
  /* Unlink the USB disk I/O driver */
	//FATFS_UnLinkDriver(USBDISKPath);
}

/**
  * @brief  User Process
  * @param  phost: Host handle
  * @param  id: Host Library user message ID
  * @retval None
  */
static void USBH_UserProcess(USBH_HandleTypeDef *phost, uint8_t id)
{  
  switch(id)
  { 
  case HOST_USER_SELECT_CONFIGURATION:
    break;
    
  case HOST_USER_DISCONNECTION:
    Appli_state = APPLICATION_IDLE;
    f_mount(NULL, (TCHAR const*)"", 0);          
    break;
    
  case HOST_USER_CLASS_ACTIVE:
    Appli_state = APPLICATION_START;
	ShowLoggingStatus("USB device detected");
    break;
    
  default:
    break; 
  }
}

#if 0
/* Open the text file object with read access */
        if(f_open(&MyFile, "chamber_log.csv", FA_READ) != FR_OK)
        {
          /* 'STM32.TXT' file Open for read Error */
          Error_Handler();
        }
        else
        {
          /* Read data from the text file */
          res = f_read(&MyFile, rtext, sizeof(rtext), (void *)&bytesread);
          
          if((bytesread == 0) || (res != FR_OK))
          {
            /* 'STM32.TXT' file Read or EOF Error */
            Error_Handler();
          }
          else
          {
            /* Close the open text file */
            f_close(&MyFile);
            
            /* Compare read data with the expected data */
            if((bytesread != byteswritten))
            {                
              /* Read data is different from the expected data */
              Error_Handler();
            }
            else
            {
          /* Success of the demo: no error occurrence */
              BSP_LED_On(LED4);
            }
          }
        }
#endif