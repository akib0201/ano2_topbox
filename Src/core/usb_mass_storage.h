#ifndef __USB_MASS_STORAGE_H
#define __USB_MASS_STORAGE_H
/* FatFs includes component */
#include "ff_gen_drv.h"
#include "usbh_diskio.h"

void InitUSBMassStorage(void);
void USBHostBackGroundTask(void);

#endif