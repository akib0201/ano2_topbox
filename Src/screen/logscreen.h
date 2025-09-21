#ifndef __LOG_SCREEN_H
#define __LOG_SCREEN_H
#include "windowmanager.h"

extern window_t logScreenWindow;
void ShowLoggingStatus(uint8_t *msg);
void ShowLoggingProgressBar(uint32_t currentLog,uint32_t totalNumLogs);
#endif