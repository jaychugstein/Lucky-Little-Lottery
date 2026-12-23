#pragma once
#include "FreeRTOS.h"
static inline SemaphoreHandle_t xSemaphoreCreateMutex(void){return (void*)1;}
static inline int xSemaphoreTake(void*s,uint32_t t){return 1;}
static inline int xSemaphoreGive(void*s){return 1;}
