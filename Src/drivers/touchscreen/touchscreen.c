#include "touchscreen.h"

#include "SSD1963_api.h"
#include "colors.h"
#include "SSD1963.h"
#define	CHX 	0x90
#define	CHY 	0xD0

#define Delay(x) HAL_Delay(x)

uint16_t x,y;

SPI_HandleTypeDef hspi2;
/* SPI2 init function */
void InitialiseTouchscreen(void)
{

  hspi2.Instance = SPI2;
  hspi2.Init.Mode = SPI_MODE_MASTER;
  hspi2.Init.Direction = SPI_DIRECTION_2LINES;
  hspi2.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi2.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi2.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi2.Init.NSS = SPI_NSS_HARD_OUTPUT;
  hspi2.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_64;
  hspi2.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi2.Init.TIMode = SPI_TIMODE_DISABLED;
  hspi2.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLED;
  hspi2.Init.CRCPolynomial = 10;
  HAL_SPI_Init(&hspi2);

}

static void WR_CMD(uint8_t *cmd)  
{ 
  /* Wait for SPI3 Tx buffer empty */ 
// while (SPI_I2S_GetFlagStatus(SPI3, SPI_I2S_FLAG_TXE) == RESET); 
  /* Send SPI3 data */ 
  uint8_t result[2];
  HAL_SPI_TransmitReceive(&hspi2,cmd,result,1,10000);
} 

static uint16_t RD_AD(void)  
{ 
  uint8_t tx[2];
  uint8_t rx[2];
  uint16_t result = 0;
  HAL_SPI_TransmitReceive(&hspi2,tx,rx,2,10000);
  result = rx[0] << 8;
  result |= rx[1];
  result >>= 3;
  result &= 0xfff;
  return result;
}

uint16_t Read_X(void)  
{  
  uint16_t curr_X;
  uint8_t buff[1];
  Delay(1);
  buff[0] = CHX;
  WR_CMD(buff); 
  Delay(1); 
  curr_X=RD_AD(); 
  return curr_X;    
} 


uint16_t Read_Y(void)  
{  
  uint16_t curr_Y; 
  uint8_t buff[1];
  Delay(1); 
  buff[0] = CHY;
  WR_CMD(buff); 
  Delay(1); 
  curr_Y=RD_AD(); 
  return curr_Y;     
} 
volatile uint16_t adx,ady; 
volatile uint16_t newX,newY;
void XPT2046_GetAdXY(uint16_t *x,uint16_t *y)  
{ 
  adx=Read_X(); 
  Delay(1); 
  ady=Read_Y(); 
  *x=adx; 
  *y=4095 - ady;
  
} 
Matrix        matrix={3.536E+4,1.77122E+6,-3.3562638E+8,1.208266E+6,3.3616E+4,-5.34232138E+8,8.483723E+6};
//Matrix        matrix={2.156E+4,-1.97142E+6,1.7924038E+8,-1.243792E+6,0.0,2.24716096E+8,-9.725672E+6};
Coordinate    display;
Coordinate    ScreenSample[3];
//Coordinate    DisplaySample[3] = { {60, 48}, {720, 48}, {400, 430} };
Coordinate    DisplaySample[3] = { {60, 430}, {720, 430}, {400, 48} };
#define THRESHOLD 2

static uint16_t read_IRQ(void)
{
  return HAL_GPIO_ReadPin(TP_PEN_38_GPIO_Port, TP_PEN_38_Pin);
}

Coordinate *Read_XPT2046(void)
{
  static Coordinate  screen;
  static int m0,m1,m2,TP_X[1],TP_Y[1],temp[3];
  uint8_t count=0;
  int buffer[2][9]={{0},{0}};
  
  do
  {		   
    XPT2046_GetAdXY((uint16_t *)TP_X,(uint16_t *)TP_Y);  
	  buffer[0][count]=TP_X[0];  
	  buffer[1][count]=TP_Y[0];
	  count++;  
  }
  while(!read_IRQ()&& count<9);  /* TP_INT_IN  */
  if(count==9)   /* Average X Y  */ 
  {
	/* Average X  */
  temp[0]=(buffer[0][0]+buffer[0][1]+buffer[0][2])/3;
	temp[1]=(buffer[0][3]+buffer[0][4]+buffer[0][5])/3;
	temp[2]=(buffer[0][6]+buffer[0][7]+buffer[0][8])/3;

	m0=temp[0]-temp[1];
	m1=temp[1]-temp[2];
	m2=temp[2]-temp[0];

	m0=m0>0?m0:(-m0);
  m1=m1>0?m1:(-m1);
	m2=m2>0?m2:(-m2);

//	if( m0>THRESHOLD  &&  m1>THRESHOLD  &&  m2>THRESHOLD ) return 0;

	if(m0<m1)
	{
	  if(m2<m0) 
	    screen.x=(temp[0]+temp[2])/2;
	  else 
	    screen.x=(temp[0]+temp[1])/2;	
	}
	else if(m2<m1) 
	  screen.x=(temp[0]+temp[2])/2;
	else 
	  screen.x=(temp[1]+temp[2])/2;

	/* Average Y  */
  temp[0]=(buffer[1][0]+buffer[1][1]+buffer[1][2])/3;
	temp[1]=(buffer[1][3]+buffer[1][4]+buffer[1][5])/3;
	temp[2]=(buffer[1][6]+buffer[1][7]+buffer[1][8])/3;
	m0=temp[0]-temp[1];
	m1=temp[1]-temp[2];
	m2=temp[2]-temp[0];
	m0=m0>0?m0:(-m0);
	m1=m1>0?m1:(-m1);
	m2=m2>0?m2:(-m2);
//	if(m0>THRESHOLD&&m1>THRESHOLD&&m2>THRESHOLD) return 0;

	if(m0<m1)
	{
	  if(m2<m0) 
	    screen.y=(temp[0]+temp[2])/2;
	  else 
	    screen.y=(temp[0]+temp[1])/2;	
    }
	else if(m2<m1) 
	   screen.y=(temp[0]+temp[2])/2;
	else
	   screen.y=(temp[1]+temp[2])/2;

	return &screen;
  }  
  return 0; 
}


FunctionalState setCalibrationMatrix( Coordinate * displayPtr,
                          Coordinate * screenPtr,
                          Matrix * matrixPtr)
{

  FunctionalState retTHRESHOLD = ENABLE ;
  /* K£½(X0£­X2) (Y1£­Y2)£­(X1£­X2) (Y0£­Y2) */
  matrixPtr->Divider = ((screenPtr[0].x - screenPtr[2].x) * (screenPtr[1].y - screenPtr[2].y)) - 
                       ((screenPtr[1].x - screenPtr[2].x) * (screenPtr[0].y - screenPtr[2].y)) ;
  if( matrixPtr->Divider == 0 )
  {
    retTHRESHOLD = DISABLE;
  }
  else
  {
    /* A£½((XD0£­XD2) (Y1£­Y2)£­(XD1£­XD2) (Y0£­Y2))£¯K	*/
    matrixPtr->An = ((displayPtr[0].x - displayPtr[2].x) * (screenPtr[1].y - screenPtr[2].y)) - 
                    ((displayPtr[1].x - displayPtr[2].x) * (screenPtr[0].y - screenPtr[2].y)) ;
	/* B£½((X0£­X2) (XD1£­XD2)£­(XD0£­XD2) (X1£­X2))£¯K	*/
    matrixPtr->Bn = ((screenPtr[0].x - screenPtr[2].x) * (displayPtr[1].x - displayPtr[2].x)) - 
                    ((displayPtr[0].x - displayPtr[2].x) * (screenPtr[1].x - screenPtr[2].x)) ;
    /* C£½(Y0(X2XD1£­X1XD2)+Y1(X0XD2£­X2XD0)+Y2(X1XD0£­X0XD1))£¯K */
    matrixPtr->Cn = (screenPtr[2].x * displayPtr[1].x - screenPtr[1].x * displayPtr[2].x) * screenPtr[0].y +
                    (screenPtr[0].x * displayPtr[2].x - screenPtr[2].x * displayPtr[0].x) * screenPtr[1].y +
                    (screenPtr[1].x * displayPtr[0].x - screenPtr[0].x * displayPtr[1].x) * screenPtr[2].y ;
    /* D£½((YD0£­YD2) (Y1£­Y2)£­(YD1£­YD2) (Y0£­Y2))£¯K	*/
    matrixPtr->Dn = ((displayPtr[0].y - displayPtr[2].y) * (screenPtr[1].y - screenPtr[2].y)) - 
                    ((displayPtr[1].y - displayPtr[2].y) * (screenPtr[0].y - screenPtr[2].y)) ;
    /* E£½((X0£­X2) (YD1£­YD2)£­(YD0£­YD2) (X1£­X2))£¯K	*/
    matrixPtr->En = ((screenPtr[0].x - screenPtr[2].x) * (displayPtr[1].y - displayPtr[2].y)) - 
                    ((displayPtr[0].y - displayPtr[2].y) * (screenPtr[1].x - screenPtr[2].x)) ;
    /* F£½(Y0(X2YD1£­X1YD2)+Y1(X0YD2£­X2YD0)+Y2(X1YD0£­X0YD1))£¯K */
    matrixPtr->Fn = (screenPtr[2].x * displayPtr[1].y - screenPtr[1].x * displayPtr[2].y) * screenPtr[0].y +
                    (screenPtr[0].x * displayPtr[2].y - screenPtr[2].x * displayPtr[0].y) * screenPtr[1].y +
                    (screenPtr[1].x * displayPtr[0].y - screenPtr[0].x * displayPtr[1].y) * screenPtr[2].y ;
  }
  return( retTHRESHOLD ) ;
}

FunctionalState getDisplayPoint(Coordinate * displayPtr,
                     Coordinate * screenPtr)
{
  FunctionalState retTHRESHOLD =ENABLE ;

  if( matrix.Divider != 0 )
  {
    /* XD = AX+BY+C */        
    displayPtr->x = ( (matrix.An * screenPtr->x) + 
                      (matrix.Bn * screenPtr->y) + 
                       matrix.Cn 
                    ) / matrix.Divider ;
	/* YD = DX+EY+F */        
    displayPtr->y = ( (matrix.Dn * screenPtr->x) + 
                      (matrix.En * screenPtr->y) + 
                       matrix.Fn 
                    ) / matrix.Divider ;
  }
  else
  {
    retTHRESHOLD = DISABLE;
  }
  return(retTHRESHOLD);
} 

void TouchPanel_Calibrate(void)
{
  unsigned char i;
  Coordinate * Ptr;

  for(i=0;i<3;i++)
  {
    LCD_Clear(0xffff);
    SetFont(&arial_24ptFontInfo);
    SetColor(0xffff,0x0000);
    DrawString(200,200,"Touch to calibrate");
    LCD_Circle(DisplaySample[i].x,DisplaySample[i].y,2,MAGENTA,1); 
   
   do
   {
     Ptr = Read_XPT2046();
   }
   while( Ptr == (void*)0 );
   ScreenSample[i].x= Ptr->x; ScreenSample[i].y= Ptr->y;
   while(read_IRQ() == 0);
   HAL_Delay(50);
  }
  setCalibrationMatrix( &DisplaySample[0],&ScreenSample[0],&matrix );
  LCD_Clear(0xffff);
}