#include "memorydriver.h"
#include "memoryport.h"

void EraseAndWrite(uint32_t sec,uint8_t* SndbufPt,uint32_t NByte)
{
  uint32_t writeAddr;
  EraseSector(sec,sec);
  writeAddr = SEC_SIZE * sec;
  WriteMemory(writeAddr,SndbufPt,NByte);
}

uint8_t ReadJedecID(uint32_t* RcvIDbufPt)
{
	uint32_t temp = 0;
  MEMORY_CS_LOW();
	SpiWriteByte(0x9F);
	temp = (temp | SpiReadByte()) << 8;  /* ???? */
	temp = (temp | SpiReadByte()) << 8;
	temp = (temp | SpiReadByte()); 	  
        
          SSTF016B_SPI_FLASH_CS_LOW();
         SpiWriteByte(0x05);							    /* ?????????????????	*/
//	temp = Flash_ReadWriteByte(0xFF);					    /* ?????????????????*/
	SSTF016B_SPI_FLASH_CS_HIGH();
        
        SSTF016B_SPI_FLASH_CS_LOW();
	SpiWriteByte(0x06);							    /* ????????????? */
	SSTF016B_SPI_FLASH_CS_HIGH();
//	SSTF016B_SPI_FLASH_CS_LOW();
//	SpiWriteByte(0x50);							    /* ???????????????	*/
//	SSTF016B_SPI_FLASH_CS_HIGH();
//
//	SSTF016B_SPI_FLASH_CS_LOW();
//	SpiWriteByte(0x01);							    /* ?????????????????? */
//	SpiWriteByte(0);								    /* ??0BPx????Flash?????????? */
//	SSTF016B_SPI_FLASH_CS_HIGH();

//        SSTF016B_SPI_FLASH_CS_LOW();
//	SpiWriteByte(0x06);							    /* ????????????? */
//	SSTF016B_SPI_FLASH_CS_HIGH();
//
//	SSTF016B_SPI_FLASH_CS_LOW();
//	SpiWriteByte(0x50);							    /* ???????????????	*/
//	SSTF016B_SPI_FLASH_CS_HIGH();

//	SSTF016B_SPI_FLASH_CS_LOW();
//	SpiWriteByte(0x01);							    /* ?????????????????? */
//	//Flash_ReadWriteByte(temp);						     	/* ???????????????????? */
//	SSTF016B_SPI_FLASH_CS_HIGH();

        
  MEMORY_CS_HIGH();  
	*RcvIDbufPt = temp;
	return 1;
}

/*******************************************************************************/
uint8_t WriteMemory(uint32_t Dst, uint8_t* SndbufPt,uint32_t NByte)
{
	uint8_t StatRgVal = 0;
	uint32_t i = 0;
//	if (( (Dst+NByte-1 > MAX_ADDR)||(NByte == 0) ))
//	{
//		return (ERROR);	 /*	???????????? */
//	}

//	SSTF016B_SPI_FLASH_CS_LOW();
//	SpiWriteByte(0x05);							    /* ?????????????????	*/
////	temp = Flash_ReadWriteByte(0xFF);					    /* ?????????????????*/
//	SSTF016B_SPI_FLASH_CS_HIGH();
//
//	SSTF016B_SPI_FLASH_CS_LOW();
//	SpiWriteByte(0x50);							    /* ???????????????	*/
//	SSTF016B_SPI_FLASH_CS_HIGH();
//
//	SSTF016B_SPI_FLASH_CS_LOW();
//	SpiWriteByte(0x01);							    /* ?????????????????? */
//	SpiWriteByte(0);								    /* ??0BPx????Flash?????????? */
//	SSTF016B_SPI_FLASH_CS_HIGH();

	for(i = 0; i < NByte; i++)
	{
		SSTF016B_SPI_FLASH_CS_LOW();
		SpiWriteByte(0x06);						    /* ????????????? */
		SSTF016B_SPI_FLASH_CS_HIGH();

		SSTF016B_SPI_FLASH_CS_LOW();
		SpiWriteByte(0x02); 						    /* ???????????????????	*/
		SpiWriteByte((((Dst+i) & 0xFFFFFF) >> 16));  /* ???3????????????? */
		SpiWriteByte((((Dst+i) & 0xFFFF) >> 8));
		SpiWriteByte((Dst+i) & 0xFF);
		SpiWriteByte(SndbufPt[i]);					/* ?????????????	*/
		SSTF016B_SPI_FLASH_CS_HIGH();

		do
		{
		  	SSTF016B_SPI_FLASH_CS_LOW();
			SpiWriteByte(0x05);					    /* ????????????????? */
			StatRgVal = SpiReadByte();			/* ?????????????????*/
			SSTF016B_SPI_FLASH_CS_HIGH();
  		}
		while (StatRgVal == 0x03);					          /* ?????????????????	*/
	}

//	SSTF016B_SPI_FLASH_CS_LOW();
//	SpiWriteByte(0x06);							    /* ????????????? */
//	SSTF016B_SPI_FLASH_CS_HIGH();
//
//	SSTF016B_SPI_FLASH_CS_LOW();
//	SpiWriteByte(0x50);							    /* ???????????????	*/
//	SSTF016B_SPI_FLASH_CS_HIGH();

//	SSTF016B_SPI_FLASH_CS_LOW();
//	SpiWriteByte(0x01);							    /* ?????????????????? */
//	//Flash_ReadWriteByte(temp);						     	/* ???????????????????? */
//	SSTF016B_SPI_FLASH_CS_HIGH();

	return 1;
}

/*******************************************************************************/
uint8_t ReadMemory(uint32_t Dst, uint8_t* RcvBufPt ,uint32_t NByte)
{
	uint32_t i = 0;
        
        Dst = Dst;

        SSTF016B_SPI_FLASH_CS_LOW();
	SpiWriteByte(0x03); //or 0x0b fast						/* ????? */
	SpiWriteByte(((Dst & 0xFFFFFF) >> 16));	/* ??????:????3?????	*/
	SpiWriteByte(((Dst & 0xFFFF) >> 8));
	SpiWriteByte(Dst & 0xFF);
//	Flash_ReadWriteByte(0xFF);//dummy must be with 0x0b
	for (i = 0; i < NByte; i++)
	{
          RcvBufPt[i] = SpiReadByte();
	}
        SSTF016B_SPI_FLASH_CS_HIGH();
	return 1;
}
uint8_t writeInProgress=0;
uint8_t EraseSector(uint32_t sec1, uint32_t sec2)
{
	uint8_t  StatRgVal = 0;
        uint32_t SecnHdAddr = 0;
	//uint32_t no_SecsToEr = 0;				   			    /* ??????????????? */
	//uint32_t CurSecToEr = 0;	  						    /* ??????????????? */

	/*  ???????????? */
	if ((sec1 > SEC_MAX)||(sec2 > SEC_MAX))
	{
		return (ERROR);
	}

//   	SSTF016B_SPI_FLASH_CS_LOW();
//	SpiWriteByte(0x05);								/* ?????????????????	*/
//	//temp1 = Flash_ReadWriteByte(0x00);						/* ?????????????????*/
//	SSTF016B_SPI_FLASH_CS_HIGH();
//
//	SSTF016B_SPI_FLASH_CS_LOW();
//	SpiWriteByte(0x50);								/* ???????????????	*/
//	SSTF016B_SPI_FLASH_CS_HIGH();
//        
//	SSTF016B_SPI_FLASH_CS_LOW();
//	SpiWriteByte(0x06);								/* ????????????? */
//	SSTF016B_SPI_FLASH_CS_HIGH();
//        
//	SSTF016B_SPI_FLASH_CS_LOW();
//	SpiWriteByte(0x01);								/* ??????????????????	*/
//	SpiWriteByte(0);									/* ??0BPx????Flash?????????? */
//	SSTF016B_SPI_FLASH_CS_HIGH();
        
//	SSTF016B_SPI_FLASH_CS_LOW();
//	SpiWriteByte(0x06);								/* ????????????? */
//	SSTF016B_SPI_FLASH_CS_HIGH();
//        
//	SSTF016B_SPI_FLASH_CS_LOW();
//	SpiWriteByte(0xd7);								/* ??????????????????	*/									/* ??0BPx????Flash?????????? */
//	SSTF016B_SPI_FLASH_CS_HIGH();


//	/* ???????????????????????????????????????????????????? */
//	if (sec1 > sec2)
//	{
//	   temp2 = sec1;
//	   sec1  = sec2;
//	   sec2  = temp2;
//	}
//	/* ???????????????????????????? */
	if (sec1 == sec2)
	{
         	  SecnHdAddr = SEC_SIZE * sec1;				          /* ????????????????*/
//                  SSTF016B_SPI_FLASH_CS_LOW();
//                  SpiWriteByte(0x06);								/* ????????????? */
//                  SSTF016B_SPI_FLASH_CS_HIGH();

//                  SSTF016B_SPI_FLASH_CS_LOW();
//                  SpiWriteByte(0x26);    
//                  SpiWriteByte(((SecnHdAddr & 0xFFFFFF) >> 16)); /* ???3????????????? */
//                  SpiWriteByte(((SecnHdAddr & 0xFFFF) >> 8));
//                  SpiWriteByte(SecnHdAddr & 0xFF);
//                  SSTF016B_SPI_FLASH_CS_HIGH();

		SSTF016B_SPI_FLASH_CS_LOW();
		SpiWriteByte(0x06);						    /* ????????????? */
		SSTF016B_SPI_FLASH_CS_HIGH();
                /*Added for 128mb*/
//                SSTF016B_SPI_FLASH_CS_LOW();
//		SpiWriteByte(0xD7);						    /* ????????????? */
//		SSTF016B_SPI_FLASH_CS_HIGH();
//                do
//		{
//		  	SSTF016B_SPI_FLASH_CS_LOW();
//			SpiWriteByte(0x05);						  /* ????????????????? */
//			writeInProgress = SpiReadByte();			  /* ?????????????????*/
//			SSTF016B_SPI_FLASH_CS_HIGH();
//  		}
//		while (writeInProgress == 0x03);
                /****/

	    SSTF016B_SPI_FLASH_CS_LOW();
            //SpiWriteByte(0x20);						  /* ??????????????? */
            SpiWriteByte(0xd7);    
            SpiWriteByte(((SecnHdAddr & 0xFFFFFF) >> 16)); /* ???3????????????? */
            SpiWriteByte(((SecnHdAddr & 0xFFFF) >> 8));
            SpiWriteByte(SecnHdAddr & 0xFF);
  		SSTF016B_SPI_FLASH_CS_HIGH();
		do
		{
		  	SSTF016B_SPI_FLASH_CS_LOW();
			SpiWriteByte(0x05);						  /* ????????????????? */
			writeInProgress = SpiReadByte();			  /* ?????????????????*/
			SSTF016B_SPI_FLASH_CS_HIGH();
  		}
		while (writeInProgress == 0x03);				              /* ?????????????????	*/
		return (ENABLE);
	}

//    /* ??????????????????????????????????????????? */
//
//	if (sec2 - sec1 == SEC_MAX)
//	{
//		SSTF016B_SPI_FLASH_CS_LOW();
//		Flash_ReadWriteByte(0x60);							  /* ??????????????(60h or C7h) */
//		SSTF016B_SPI_FLASH_CS_HIGH();
//		do
//		{
//		  	SSTF016B_SPI_FLASH_CS_LOW();
//			Flash_ReadWriteByte(0x05);						  /* ????????????????? */
//			StatRgVal = Flash_ReadWriteByte(0x00);			  /* ?????????????????*/
//			SSTF016B_SPI_FLASH_CS_HIGH();
//  		}
//		while (StatRgVal == 0x03);					          /* ?????????????????	*/
//   		return (ENABLE);
//	}
//
//	no_SecsToEr = sec2 - sec1 +1;					          /* ?????????????????? */
//	CurSecToEr  = sec1;								          /* ??????????????????	*/
//
//	/* ????????????????????????????8??????????? */
//	while (no_SecsToEr >= 8)
//	{
//		SSTF016B_SPI_FLASH_CS_LOW();
//		Flash_ReadWriteByte(0x06);						    /* ????????????? */
//		SSTF016B_SPI_FLASH_CS_HIGH();
//
//	    SecnHdAddr = SEC_SIZE * CurSecToEr;			          /* ????????????????*/
//	    SSTF016B_SPI_FLASH_CS_LOW();
//	    Flash_ReadWriteByte(0x52);							  /* ???32KB???????? */
//	    Flash_ReadWriteByte(((SecnHdAddr & 0xFFFFFF) >> 16)); /* ???3????????????? */
//   		Flash_ReadWriteByte(((SecnHdAddr & 0xFFFF) >> 8));
//   		Flash_ReadWriteByte(SecnHdAddr & 0xFF);
//  		SSTF016B_SPI_FLASH_CS_HIGH();
//		do
//		{
//		  	SSTF016B_SPI_FLASH_CS_LOW();
//			Flash_ReadWriteByte(0x05);						  /* ????????????????? */
//			StatRgVal = Flash_ReadWriteByte(0x00);			  /* ?????????????????*/
//			SSTF016B_SPI_FLASH_CS_HIGH();
//  		}
//		while (StatRgVal == 0x03);					          /* ?????????????????	*/
//		CurSecToEr  += 8;
//		no_SecsToEr -=  8;
//	}
//	/* ???????????????????????????? */
//	while (no_SecsToEr >= 1)
//	{
//		SSTF016B_SPI_FLASH_CS_LOW();
//		Flash_ReadWriteByte(0x06);						    /* ????????????? */
//		SSTF016B_SPI_FLASH_CS_HIGH();
//
//	    SecnHdAddr = SEC_SIZE * CurSecToEr;			          /* ????????????????*/
//	    SSTF016B_SPI_FLASH_CS_LOW();
//    	Flash_ReadWriteByte(0x20);							  /* ??????????????? */
//	    Flash_ReadWriteByte(((SecnHdAddr & 0xFFFFFF) >> 16)); /* ???3????????????? */
//   		Flash_ReadWriteByte(((SecnHdAddr & 0xFFFF) >> 8));
//   		Flash_ReadWriteByte(SecnHdAddr & 0xFF);
//  		SSTF016B_SPI_FLASH_CS_HIGH();
//		do
//		{
//		  	SSTF016B_SPI_FLASH_CS_LOW();
//			Flash_ReadWriteByte(0x05);						  /* ????????????????? */
//			StatRgVal = Flash_ReadWriteByte(0x00);			  /* ?????????????????*/
//			SSTF016B_SPI_FLASH_CS_HIGH();
//  		}
//		while (StatRgVal == 0x03);					          /* ????????????????? */
//		CurSecToEr  += 1;
//		no_SecsToEr -=  1;
//	}
    /* ????????,???????????????? */
	SSTF016B_SPI_FLASH_CS_LOW();
	SpiWriteByte(0x06);								  /* ????????????? */
	SSTF016B_SPI_FLASH_CS_HIGH();
////
////	SSTF016B_SPI_FLASH_CS_LOW();
////	SpiWriteByte(0x50);								  /* ??????????????? */
////	SSTF016B_SPI_FLASH_CS_HIGH();
//	SSTF016B_SPI_FLASH_CS_LOW();
//	SpiWriteByte(0x01);								  /* ?????????????????? */
//	//Flash_ReadWriteByte(temp1);								  /* ???????????????????? */
//	SSTF016B_SPI_FLASH_CS_HIGH();
	return (ENABLE);
}

//void sFLASH_WritePage(uint8_t* pBuffer, uint32_t WriteAddr, uint16_t NumByteToWrite)
//{
//  /*!< Enable the write access to the FLASH */
//  sFLASH_WriteEnable();
//
//  /*!< Select the FLASH: Chip Select low */
//  MEMORY_CS_LOW();
//  /*!< Send "Write to Memory " instruction */
//  SpiWriteByte(sFLASH_CMD_WRITE);
//  /*!< Send WriteAddr high nibble address byte to write to */
//  SpiWriteByte((WriteAddr & 0xFF0000) >> 16);
//  /*!< Send WriteAddr medium nibble address byte to write to */
//  SpiWriteByte((WriteAddr & 0xFF00) >> 8);
//  /*!< Send WriteAddr low nibble address byte to write to */
//  SpiWriteByte(WriteAddr & 0xFF);
//
//  /*!< while there is data to be written on the FLASH */
//  while (NumByteToWrite--)
//  {
//    /*!< Send the current byte */
//    SpiWriteByte(*pBuffer);
//    /*!< Point on the next byte to be written */
//    pBuffer++;
//  }
//
//  /*!< Deselect the FLASH: Chip Select high */
//  MEMORY_CS_HIGH();
//
//  /*!< Wait the end of Flash writing */
// // sFLASH_WaitForWriteEnd();
//}
//
//void sFLASH_WriteEnable(void)
//{
//  /*!< Select the FLASH: Chip Select low */
//  MEMORY_CS_LOW();
//
//  /*!< Send "Write Enable" instruction */
//  SpiWriteByte(sFLASH_CMD_WREN);
//
//  /*!< Deselect the FLASH: Chip Select high */
//  MEMORY_CS_HIGH();
//}

//
///**
//  * @brief  Reads a block of data from the FLASH.
//  * @param  pBuffer: pointer to the buffer that receives the data read from the FLASH.
//  * @param  ReadAddr: FLASH's internal address to read from.
//  * @param  NumByteToRead: number of bytes to read from the FLASH.
//  * @retval None
//  */
//void sFLASH_ReadBuffer(uint8_t* pBuffer, uint32_t ReadAddr, uint16_t NumByteToRead)
//{
//  /*!< Select the FLASH: Chip Select low */
//  MEMORY_CS_LOW();
//
//  /*!< Send "Read from Memory " instruction */
//  SpiWriteByte(sFLASH_CMD_READ);
//
//  /*!< Send ReadAddr high nibble address byte to read from */
//  SpiWriteByte((ReadAddr & 0xFF0000) >> 16);
//  /*!< Send ReadAddr medium nibble address byte to read from */
//  SpiWriteByte((ReadAddr& 0xFF00) >> 8);
//  /*!< Send ReadAddr low nibble address byte to read from */
//  SpiWriteByte(ReadAddr & 0xFF);
//
//  while (NumByteToRead--) /*!< while there is data to be read */
//  {
//    /*!< Read a byte from the FLASH */
//    *pBuffer = SpiReadByte();
//    /*!< Point to the next location where the byte read will be saved */
//    pBuffer++;
//  }
//   MEMORY_CS_HIGH();
//  /*!< Deselect the FLASH: Chip Select high */
//  
//}

/**
  * @brief  Polls the status of the Write In Progress (WIP) flag in the FLASH's
  *         status register and loop until write opertaion has completed.
  * @param  None
  * @retval None
  */
//void sFLASH_WaitForWriteEnd(void)
//{
//  uint8_t flashstatus = 0;
//
//  /*!< Select the FLASH: Chip Select low */
//  MEMORY_CS_LOW();
//
//  /*!< Send "Read Status Register" instruction */
//  SpiWriteByte(sFLASH_CMD_RDSR);
//
//  /*!< Loop as long as the memory is busy with a write cycle */
//  do
//  {
//    /*!< Send a dummy byte to generate the clock needed by the FLASH
//    and put the value of the status register in FLASH_Status variable */
//    flashstatus = SpiWriteByte(sFLASH_DUMMY_BYTE);
//
//  }
//  while ((flashstatus & sFLASH_WIP_FLAG) == SET); /* Write in progress */
//
//  /*!< Deselect the FLASH: Chip Select high */
//  MEMORY_CS_HIGH();
//}
//uint32_t sFLASH_ReadID(void)
//{
//  uint32_t Temp = 0, Temp0 = 0, Temp1 = 0, Temp2 = 0;
//
//  /*!< Select the FLASH: Chip Select low */
//  MEMORY_CS_LOW();
//
//  /*!< Send "RDID " instruction */
//  SpiWriteByte(0x9F);
//
//  /*!< Read a byte from the FLASH */
//  while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET);
//  SpiWriteByte(sFLASH_DUMMY_BYTE);
// while (SPI_I2S_GetFlagStatus(sFLASH_SPI, SPI_I2S_FLAG_RXNE) == RESET);
//  Temp0 = SpiReadByte();
//
//  /*!< Read a byte from the FLASH */
//  while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET);
//  SpiWriteByte(sFLASH_DUMMY_BYTE);
//   while (SPI_I2S_GetFlagStatus(sFLASH_SPI, SPI_I2S_FLAG_RXNE) == RESET);
//  Temp1 = SpiReadByte();
//
//  /*!< Read a byte from the FLASH */
//  while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET);
//  SpiWriteByte(sFLASH_DUMMY_BYTE);
//   while (SPI_I2S_GetFlagStatus(sFLASH_SPI, SPI_I2S_FLAG_RXNE) == RESET);
//  Temp2 = SpiReadByte();
//
//  /*!< Deselect the FLASH: Chip Select high */
//  MEMORY_CS_HIGH(); 
//
//  Temp = (Temp0 << 16) | (Temp1 << 8) | Temp2;
//
//  return Temp;
//}