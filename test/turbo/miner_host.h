// A pretend ESP32-C5 SHA circuit, so main/miner.c can be tested on a computer.
// LATCH=1: the circuit copies its message words when a block starts (writing during a block is safe).
// LATCH=0: it reads them at the end of the block (writing during a block spoils the answer, like a circuit that
//          reads its words as it goes). Either way the busy flag stays up for BUSYREADS reads.
#pragma once
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#define IRAM_ATTR
#define DRAM_ATTR
#define LOGW(...) (printf("  [miner] " __VA_ARGS__),printf("\n"))
#define pdMS_TO_TICKS(x) (x)
typedef int esp_sha_type;
#define SHA2_256 2
enum{SHA_M_MEM=0x1000,SHA_H_MEM=0x2000,SHA_CONTINUE_REG=0x3000,SHA_START_REG=0x3004,SHA_BUSY_REG=0x3008};
extern int LATCH,BUSYREADS;extern long n_writes,n_reads,n_spoiled;
void REG_WRITE(uint32_t a,uint32_t v);uint32_t REG_READ(uint32_t a);
static inline void sha_ll_set_mode(int m){(void)m;}
static inline void sha_ll_fill_text_block(const void *p,int n){for(int i=0;i<n;i++)REG_WRITE(SHA_M_MEM+i*4,((const uint32_t*)p)[i]);}
static inline void sha_ll_start_block(int m){(void)m;REG_WRITE(SHA_START_REG,1);}
static inline void sha_ll_continue_block(int m){(void)m;REG_WRITE(SHA_CONTINUE_REG,1);}
static inline bool sha_ll_busy(void){return REG_READ(SHA_BUSY_REG);}
static inline void sha_ll_read_digest(int m,void *p,int n){(void)m;for(int i=0;i<n;i++)((uint32_t*)p)[i]=REG_READ(SHA_H_MEM+i*4);}
static inline void sha_ll_write_digest(int m,const void *p,int n){(void)m;for(int i=0;i<n;i++)REG_WRITE(SHA_H_MEM+i*4,((const uint32_t*)p)[i]);}
static inline void esp_sha_acquire_hardware(void){}
static inline void esp_sha_release_hardware(void){}
static inline int64_t esp_timer_get_time(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec*1000000LL+t.tv_nsec/1000;}
static inline void esp_task_wdt_reset(void){}
static inline void esp_task_wdt_add(void*p){(void)p;}
static inline void vTaskDelay(int t){(void)t;}
static inline void taskYIELD(void){}
static inline void xTaskCreate(void(*f)(void*),const char*n,int s,void*a,int p,void*h){(void)f;(void)n;(void)s;(void)a;(void)p;(void)h;}
