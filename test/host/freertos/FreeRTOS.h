#pragma once
#include <stdint.h>
#include <stdbool.h>
typedef uint32_t TickType_t;typedef void* TaskHandle_t;typedef void* SemaphoreHandle_t;typedef int BaseType_t;
#define pdMS_TO_TICKS(x) (x)
#define portMAX_DELAY 0xffffffff
#define pdTRUE 1
#define pdFALSE 0
#define M_PI 3.14159265358979323846
