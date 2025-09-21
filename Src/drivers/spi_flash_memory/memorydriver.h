#ifndef __MEMORY_DRIVER_H
#define __MEMORY_DRIVER_H
#include "stm32f4xx_hal.h"


/* M25P SPI Flash supported commands */  
#define sFLASH_CMD_WRITE          0x02  /* Write to Memory instruction */
#define sFLASH_CMD_WRSR           0x01  /* Write Status Register instruction */
#define sFLASH_CMD_WREN           0x06  /* Write enable instruction */
#define sFLASH_CMD_READ           0x03  /* Read from Memory instruction */
#define sFLASH_CMD_RDSR           0x05  /* Read Status Register instruction  */
#define sFLASH_CMD_RDID           0x9F  /* Read identification */
#define sFLASH_CMD_SE             0xD8  /* Sector Erase instruction */
#define sFLASH_CMD_BE             0xC7  /* Bulk Erase instruction */

#define sFLASH_WIP_FLAG           0x01  /* Write In Progress (WIP) flag */

#define sFLASH_DUMMY_BYTE         0xA5
#define sFLASH_SPI_PAGESIZE       0x100

/* Private define ------------------------------------------------------------*/
#define MAX_ADDR        0x7FFFFF	/* ?????????? */
#define	SEC_MAX     	2047         /* ??????? */
#define SEC_SIZE        0x1000      /* ????	*/
#define MAX_ADDR_FREE   0x7fefff   //last sector is reserved for touch display calib
#define	SEC_MAX_FREE    2046


uint8_t ReadJedecID(uint32_t* RcvIDbufPt);
uint8_t WriteMemory(uint32_t Dst, uint8_t* SndbufPt,uint32_t NByte);
void sFLASH_WriteEnable(void);
uint8_t ReadMemory(uint32_t Dst, uint8_t* RcvBufPt ,uint32_t NByte);
uint8_t EraseSector(uint32_t sec1, uint32_t sec2);
void EraseAndWrite(uint32_t sec,uint8_t* SndbufPt,uint32_t NByte);

#endif