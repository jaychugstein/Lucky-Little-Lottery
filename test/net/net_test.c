// Runs the pool half of main/net.c, exactly as it is in the app, against pretend pools on this computer (1.0.4).
//   ./run.sh
// Checks: only shares the pool says yes to are counted, the ones it turns down are counted apart, a backup takes over
// when your pool is down, and your pool gets another try after a while even though the backup is working fine.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <unistd.h>
#include <errno.h>
#include <pthread.h>
#include <signal.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <netdb.h>
#include "../../main/miner.h"
#include "../../main/mine.h"
#include "../../main/net.h"
#include "../../main/cJSON.h"
// ---- a small stand-in for FreeRTOS
typedef pthread_mutex_t *SemaphoreHandle_t;typedef void *TaskHandle_t;
typedef struct{unsigned char d[16][256];int n,sz;pthread_mutex_t m;}Q;typedef Q *QueueHandle_t;
#define portMAX_DELAY 0
#define pdTRUE 1
#define pdMS_TO_TICKS(x) (x)
#define xSemaphoreCreateMutex() ({pthread_mutex_t*m_=malloc(sizeof *m_);pthread_mutex_init(m_,0);m_;})
#define xSemaphoreTake(m,t) pthread_mutex_lock(m)
#define xSemaphoreGive(m) pthread_mutex_unlock(m)
static Q *xQueueCreate(int n,int sz){Q*q=calloc(1,sizeof *q);q->sz=sz;pthread_mutex_init(&q->m,0);return q;}
static int xQueueSend(Q*q,const void*p,int t){pthread_mutex_lock(&q->m);int ok=q->n<16;if(ok)memcpy(q->d[q->n++],p,q->sz);pthread_mutex_unlock(&q->m);return ok;}
static int xQueueReceive(Q*q,void*p,int t){pthread_mutex_lock(&q->m);int ok=q->n>0;if(ok){memcpy(p,q->d[0],q->sz);q->n--;memmove(q->d[0],q->d[1],(size_t)q->n*256);}pthread_mutex_unlock(&q->m);return ok;}
static void xQueueReset(Q*q){pthread_mutex_lock(&q->m);q->n=0;pthread_mutex_unlock(&q->m);}
static void vTaskDelay(int ms){usleep(ms*100);}       // waits run 10 times faster here
static int64_t esp_timer_get_time(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec*1000000LL+t.tv_nsec/1000;}
struct ta{void(*f)(void*);void*a;};static void*tr(void*p){struct ta t=*(struct ta*)p;t.f(t.a);return 0;}
static int xTaskCreate(void(*f)(void*),const char*n,int s,void*a,int p,TaskHandle_t*h){pthread_t t;struct ta*x=malloc(sizeof *x);x->f=f;x->a=a;pthread_create(&t,0,tr,x);if(h)*h=(void*)1;return 1;}
bool wifi_up(void){return true;}
#define AGENT  "POOM-Miner/1.0"
#define WORKER ".poom"
#define DBG(...)
#define BACKUP_US 3000000LL                             // 3 seconds here, 10 minutes in the app
const char *POOL_NAME[NPOOLS]={"Yours","Backup","C","D"};
const char *POOL_HOST[NPOOLS]={"127.0.0.1:43331","127.0.0.1:43332","127.0.0.1:43333","127.0.0.1:43334"};
#include "pool_part.inc"
static int fails;
#define CHECK(c,...) do{printf((c)?"ok   ":"FAIL ");if(!(c))fails++;printf(__VA_ARGS__);printf("\n");}while(0)
static bool until(bool(*f)(void),int ms){for(int i=0;i<ms/20;i++){if(f())return true;usleep(20000);}return f();}
static bool live0(void){return pool_state()==POOL_LIVE&&!pool_on_backup();}
static bool live1(void){return pool_state()==POOL_LIVE&&pool_on_backup();}
static uint32_t want_all;static bool answered(void){return pool_accepted()+pool_rejected()==want_all;}
static void send_n(int n){work_t w;for(int i=0;i<n;i++){net_get_work(&w);net_submit(w.job_id,w.en2hex,0x65000000,i);usleep(30000);}}
static void pool(const char*c){char b[80];snprintf(b,sizeof b,"%s",c);FILE*f=fopen("/tmp/mockpool.ctl","w");fputs(b,f);fclose(f);}
int main(void){
    signal(SIGPIPE,SIG_IGN);setvbuf(stdout,0,_IONBF,0);
    pool("up");pool_start(0,"","bc1qtest");
    CHECK(until(live0,8000),"connects to your pool");
    want_all=12;send_n(12);until(answered,3000);
    CHECK(pool_accepted()==8&&pool_rejected()==4,"12 shares sent, the pool took 8 and turned down 4: counted %u and %u",(unsigned)pool_accepted(),(unsigned)pool_rejected());
    pool("down");
    CHECK(until(live1,20000),"your pool goes down: a backup takes over (%s)",pool_name_now());
    uint32_t a=pool_accepted();want_all=pool_accepted()+pool_rejected()+3;send_n(3);until(answered,3000);
    CHECK(pool_accepted()==a+3,"shares the backup takes still count");
    sleep(5);CHECK(until(live1,8000),"your pool is still down: back on a backup after one quick try");
    pool("up");int64_t t=esp_timer_get_time();
    CHECK(until(live0,12000),"your pool comes back: the app returns to it by itself, though the backup was fine (%.1f s here)",(esp_timer_get_time()-t)/1e6);
    a=pool_accepted();uint32_t r=pool_rejected();sleep(4);CHECK(live0(),"and stays there");
    CHECK(pool_accepted()==a&&pool_rejected()==r,"no stray shares from the old connection were sent to the new one");
    printf(fails?"\n%d FAILED\n":"\nall passed\n",fails);return fails!=0;}
