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
typedef struct{const char *pcTaskName;uint32_t ulRunTimeCounter;}TaskStatus_t;typedef unsigned UBaseType_t;
static inline UBaseType_t uxTaskGetSystemState(TaskStatus_t *t,UBaseType_t n,uint32_t *tot){static uint32_t k;k+=5000000;t[0].pcTaskName="main";t[0].ulRunTimeCounter=k/125;t[1].pcTaskName="miner";t[1].ulRunTimeCounter=k-k/125;*tot=k;return 2;}
