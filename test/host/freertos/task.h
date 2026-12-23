#pragma once
#include "FreeRTOS.h"
#include <string.h>
static inline BaseType_t xTaskCreate(void(*f)(void*),const char*n,int s,void*a,int p,TaskHandle_t*h){if(h)*h=(void*)1;if(!strcmp(n,"speed"))f(a);return 1;}
static inline void vTaskDelete(void*h){}
void vTaskDelay(TickType_t t);
void vTaskDelayUntil(TickType_t *w,TickType_t t);
static inline TickType_t xTaskGetTickCount(void){return 0;}
static inline void xTaskNotifyGive(void*h){}
static inline uint32_t ulTaskNotifyTake(int a,uint32_t t){return 0;}
