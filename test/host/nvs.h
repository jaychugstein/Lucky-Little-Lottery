#pragma once
#include <stddef.h>
#include <stdint.h>
typedef int nvs_handle_t;typedef int nvs_open_mode_t;
#define NVS_READONLY 0
#define NVS_READWRITE 1
int nvs_open(const char*ns,nvs_open_mode_t m,nvs_handle_t*h);
int nvs_get_blob(nvs_handle_t h,const char*k,void*o,size_t*n);
int nvs_set_blob(nvs_handle_t h,const char*k,const void*v,size_t n);
int nvs_erase_key(nvs_handle_t h,const char*k);
static inline int nvs_commit(nvs_handle_t h){return 0;}
static inline void nvs_close(nvs_handle_t h){}
