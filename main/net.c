// Lucky Little Lottery: Wi-Fi and the Stratum v1 pool connection.
#include "net.h"
#include "miner.h"
#include "mine.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"
#include "freertos/event_groups.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_timer.h"
#include "nvs_flash.h"
#include "nvs.h"
#include "lwip/sockets.h"
#include "lwip/netdb.h"
#include "cJSON.h"

#ifdef NET_DEBUG
#define DBG(...) printf(__VA_ARGS__)
#else
#define DBG(...)
#endif
#define AGENT  "POOM-Miner/1.0"
#define WORKER ".poom"

const char *POOL_NAME[NPOOLS]={"NMMiner Solo","NMMiner AU","NerdMiner.io","FindMyBlock"};
const char *POOL_HOST[NPOOLS]={"solobtc.nmminer.com:3333","au.solobtc.nmminer.com:3333","pool.nerdminer.io:3333","eu.findmyblock.xyz:3335"};
const double POOL_FLOOR[NPOOLS]={0.001,0.01,1,0};

// ---------------------------------------------------------------- Wi-Fi
static EventGroupHandle_t s_ev;
#define EV_UP BIT0
#define EV_FAIL BIT1
static volatile bool s_scanning,s_want_up;static SemaphoreHandle_t s_wmx;   // one scan or join at a time
static void on_wifi(void *a,esp_event_base_t base,int32_t id,void *data){
    if(base==WIFI_EVENT&&id==WIFI_EVENT_STA_DISCONNECTED){xEventGroupClearBits(s_ev,EV_UP);xEventGroupSetBits(s_ev,EV_FAIL);if(s_want_up&&!s_scanning)esp_wifi_connect();}
    else if(base==IP_EVENT&&id==IP_EVENT_STA_GOT_IP){xEventGroupClearBits(s_ev,EV_FAIL);xEventGroupSetBits(s_ev,EV_UP);}
}
void net_init(void){
    s_ev=xEventGroupCreate();s_wmx=xSemaphoreCreateMutex();
    esp_netif_init();esp_event_loop_create_default();esp_netif_create_default_wifi_sta();
    wifi_init_config_t c=WIFI_INIT_CONFIG_DEFAULT();esp_wifi_init(&c);
    esp_wifi_set_storage(WIFI_STORAGE_RAM);
    esp_event_handler_register(WIFI_EVENT,ESP_EVENT_ANY_ID,on_wifi,NULL);
    esp_event_handler_register(IP_EVENT,IP_EVENT_STA_GOT_IP,on_wifi,NULL);
    esp_wifi_set_mode(WIFI_MODE_STA);esp_wifi_start();
    esp_wifi_set_ps(WIFI_PS_MIN_MODEM);   // mining sends very little, so let the radio rest between messages
}
static int cmp_rssi(const void *a,const void *b){return ((ap_t*)b)->rssi-((ap_t*)a)->rssi;}
int wifi_scan(ap_t *out,int max){
    xSemaphoreTake(s_wmx,portMAX_DELAY);s_scanning=true;esp_wifi_disconnect();
    wifi_scan_config_t sc={0};int n=0;
    if(esp_wifi_scan_start(&sc,true)==ESP_OK){
        uint16_t cnt=24;wifi_ap_record_t *r=calloc(cnt,sizeof *r);
        if(r&&esp_wifi_scan_get_ap_records(&cnt,r)==ESP_OK){
            for(int i=0;i<cnt&&n<max;i++){
                if(!r[i].ssid[0])continue;bool dup=false;for(int k=0;k<n;k++)if(!strcmp(out[k].ssid,(char*)r[i].ssid)){dup=true;if(r[i].rssi>out[k].rssi)out[k].rssi=r[i].rssi;}
                if(dup)continue;strncpy(out[n].ssid,(char*)r[i].ssid,32);out[n].ssid[32]=0;out[n].rssi=r[i].rssi;out[n].open=r[i].authmode==WIFI_AUTH_OPEN;n++;
            }
        }
        free(r);
    }
    s_scanning=false;xSemaphoreGive(s_wmx);qsort(out,n,sizeof *out,cmp_rssi);return n;
}
bool wifi_join(const char *ssid,const char *pass,int timeout_ms){
    xSemaphoreTake(s_wmx,portMAX_DELAY);bool ok=false;
    s_want_up=false;esp_wifi_disconnect();vTaskDelay(pdMS_TO_TICKS(100));
    wifi_config_t c={0};{size_t l=strnlen(ssid,32);memcpy(c.sta.ssid,ssid,l);}if(pass){size_t l=strnlen(pass,64);memcpy(c.sta.password,pass,l);}   // same as before: up to 32 and 64 characters
    c.sta.threshold.authmode=(pass&&*pass)?WIFI_AUTH_WPA_PSK:WIFI_AUTH_OPEN;c.sta.pmf_cfg.capable=true;c.sta.sae_pwe_h2e=WPA3_SAE_PWE_BOTH;
    esp_wifi_set_config(WIFI_IF_STA,&c);
    xEventGroupClearBits(s_ev,EV_UP|EV_FAIL);s_want_up=true;esp_wifi_connect();
    int64_t end=esp_timer_get_time()+timeout_ms*1000LL;int tries=0;
    while(esp_timer_get_time()<end){EventBits_t b=xEventGroupWaitBits(s_ev,EV_UP|EV_FAIL,pdTRUE,pdFALSE,pdMS_TO_TICKS(500));
        if(b&EV_UP){xEventGroupSetBits(s_ev,EV_UP);ok=true;break;}if(b&EV_FAIL&&++tries>=4)break;}
    if(!ok){s_want_up=false;esp_wifi_disconnect();}
    xSemaphoreGive(s_wmx);return ok;
}
bool wifi_up(void){return s_ev&&(xEventGroupGetBits(s_ev)&EV_UP);}
int wifi_rssi(void){wifi_ap_record_t ap;if(!wifi_up()||esp_wifi_sta_get_ap_info(&ap)!=ESP_OK)return 0;return ap.rssi;}

// the POOM keeps one saved network for all its apps: partition "poom_nvs", namespace "poom_sec"
static bool shared_open(nvs_handle_t *h,nvs_open_mode_t m){
    static bool init;if(!init){nvs_flash_init_partition("poom_nvs");init=true;}
    return nvs_open_from_partition("poom_nvs","poom_sec",m,h)==ESP_OK;
}
bool shared_wifi_get(char ssid[33],char pass[65]){
    nvs_handle_t h;if(!shared_open(&h,NVS_READONLY))return false;
    size_t a=33,b=65;bool ok=nvs_get_str(h,"wifi_ssid",ssid,&a)==ESP_OK&&ssid[0];
    if(ok&&nvs_get_str(h,"wifi_pass",pass,&b)!=ESP_OK)pass[0]=0;
    nvs_close(h);return ok;
}
void shared_wifi_set(const char *ssid,const char *pass){
    nvs_handle_t h;if(!shared_open(&h,NVS_READWRITE))return;
    nvs_set_str(h,"wifi_ssid",ssid);nvs_set_str(h,"wifi_pass",pass?pass:"");nvs_commit(h);nvs_close(h);
}

// ---------------------------------------------------------------- pool
static SemaphoreHandle_t s_mx;static QueueHandle_t s_subq;
static job_t s_job;static bool s_have_job;static uint32_t s_gen;
static uint8_t s_en1[16];static int s_en1n,s_en2n=4;static uint64_t s_en2;
static volatile double s_sdiff,s_ndiff;static volatile uint32_t s_acc,s_rej;static volatile int s_state;
static char s_user[100];static int s_pool;static char s_custom[64];static volatile int s_restart;static volatile int s_using;static TaskHandle_t s_task;
typedef struct{char id[64],en2[20];uint32_t ntime,nonce;}sub_t;

int pool_state(void){return s_state;}
double pool_share_diff(void){return s_sdiff;}
double pool_net_diff(void){return s_ndiff;}
uint32_t pool_accepted(void){return s_acc;}
uint32_t pool_rejected(void){return s_rej;}
bool pool_on_backup(void){return s_pool>=0&&s_using!=s_pool;}
const char *pool_name_now(void){return s_using<NPOOLS?POOL_NAME[s_using]:"Your pool";}
uint32_t net_work_gen(void){return s_gen;}
bool net_get_work(work_t *w){
    if(!s_mx)return false;xSemaphoreTake(s_mx,portMAX_DELAY);
    bool ok=s_have_job&&s_state==POOL_LIVE&&s_sdiff>0;
    if(ok){uint8_t en2[8]={0};uint64_t v=s_en2++;for(int i=s_en2n-1;i>=0;i--){en2[i]=v&255;v>>=8;}
        job_header(&s_job,s_en1,s_en1n,en2,s_en2n,w->hdr);bin2hex(en2,s_en2n,w->en2hex);
        strcpy(w->job_id,s_job.id);w->share_diff=s_sdiff;w->net_diff=s_ndiff;w->gen=s_gen;}
    xSemaphoreGive(s_mx);return ok;
}
void net_submit(const char *job_id,const char *en2hex,uint32_t ntime,uint32_t nonce){
    sub_t s;strncpy(s.id,job_id,63);s.id[63]=0;strncpy(s.en2,en2hex,19);s.en2[19]=0;s.ntime=ntime;s.nonce=nonce;
    if(s_subq)xQueueSend(s_subq,&s,0);
}

static int sock_send(int fd,const char *s){int n=strlen(s),o=0;while(o<n){int r=send(fd,s+o,n-o,0);if(r<=0)return -1;o+=r;}return 0;}
static int pool_connect(const char *hostport){
    char host[64];const char*c=strrchr(hostport,':');if(!c||c-hostport>=64)return -1;
    memcpy(host,hostport,c-hostport);host[c-hostport]=0;
    struct addrinfo hint={.ai_family=AF_INET,.ai_socktype=SOCK_STREAM},*res=NULL;
    if(getaddrinfo(host,c+1,&hint,&res)!=0||!res)return -1;
    int fd=socket(AF_INET,SOCK_STREAM,0);if(fd<0){freeaddrinfo(res);return -1;}
    struct timeval tv={.tv_sec=10};setsockopt(fd,SOL_SOCKET,SO_SNDTIMEO,&tv,sizeof tv);
    if(connect(fd,res->ai_addr,res->ai_addrlen)!=0){close(fd);freeaddrinfo(res);return -1;}
    freeaddrinfo(res);
    tv.tv_sec=0;tv.tv_usec=200000;setsockopt(fd,SOL_SOCKET,SO_RCVTIMEO,&tv,sizeof tv);
    int one=1;setsockopt(fd,IPPROTO_TCP,TCP_NODELAY,&one,sizeof one);
    return fd;
}
static const char *jstr(cJSON *a,int i){cJSON*x=cJSON_GetArrayItem(a,i);return cJSON_IsString(x)?x->valuestring:NULL;}
// handle one line from the pool; returns false if the session should end
static bool on_line(int fd,char *line,int *stage){
    cJSON *m=cJSON_Parse(line);if(!m)return true;
    cJSON *id=cJSON_GetObjectItem(m,"id"),*method=cJSON_GetObjectItem(m,"method"),*params=cJSON_GetObjectItem(m,"params"),*res=cJSON_GetObjectItem(m,"result");
    char out[160];
    if(cJSON_IsString(method)){
        const char *mt=method->valuestring;
        if(!strcmp(mt,"mining.set_difficulty")&&cJSON_IsArray(params)){cJSON*d=cJSON_GetArrayItem(params,0);if(cJSON_IsNumber(d)&&d->valuedouble>0){s_sdiff=d->valuedouble;s_gen++;}}
        else if(!strcmp(mt,"mining.notify")&&cJSON_IsArray(params)&&cJSON_GetArraySize(params)>=9){
            cJSON *brs=cJSON_GetArrayItem(params,4);int nb=cJSON_GetArraySize(brs);const char *br[MAX_BRANCH];
            if(nb<=MAX_BRANCH){for(int i=0;i<nb;i++)br[i]=jstr(brs,i);
                static job_t j;bool clean=cJSON_IsTrue(cJSON_GetArrayItem(params,8));
                bool ok=true;for(int i=0;i<nb;i++)if(!br[i])ok=false;
                if(ok&&job_from_notify(&j,jstr(params,0),jstr(params,1),jstr(params,2),jstr(params,3),br,nb,jstr(params,5),jstr(params,6),jstr(params,7),clean)){
                    xSemaphoreTake(s_mx,portMAX_DELAY);s_job=j;s_have_job=true;s_ndiff=nbits_diff(j.nbits);s_gen++;xSemaphoreGive(s_mx);
                    if(*stage>=3)s_state=POOL_LIVE;
                }
            }
        }
    }else if(cJSON_IsNumber(id)){
        int i=id->valueint;
        if(i==1&&cJSON_IsArray(res)){   // subscribe answer: extranonce1, extranonce2 size
            const char *e1=jstr(res,1);cJSON*e2=cJSON_GetArrayItem(res,2);
            if(!e1||(s_en1n=hex2bin(e1,s_en1,16))<0||!cJSON_IsNumber(e2)||e2->valueint<1||e2->valueint>8){cJSON_Delete(m);return false;}
            s_en2n=e2->valueint;s_en2=(uint64_t)esp_timer_get_time();   // different start each session
            // ask for a low share difficulty first: unknown miners otherwise start very high on some pools
            sock_send(fd,"{\"id\":3,\"method\":\"mining.suggest_difficulty\",\"params\":[0.001]}\n");
            snprintf(out,sizeof out,"{\"id\":2,\"method\":\"mining.authorize\",\"params\":[\"%s\",\"x\"]}\n",s_user);sock_send(fd,out);*stage=2;
        }else if(i==2){if(!cJSON_IsTrue(res)){cJSON_Delete(m);return false;}*stage=3;if(s_have_job&&s_sdiff>0)s_state=POOL_LIVE;}
        else if(i>=10){if(cJSON_IsTrue(res))s_acc++;else s_rej++;}   // the pool's answer to a share
    }
    cJSON_Delete(m);
    if(*stage>=3&&s_have_job&&s_sdiff>0)s_state=POOL_LIVE;
    return true;
}
// 1.0.4: a backup only stands in for so long, then your own pool gets another try, even if the backup is working fine
#ifndef BACKUP_US
#define BACKUP_US 600000000LL
#endif
static int64_t s_backup_since;
static bool backup_over(void){return s_using!=s_pool&&s_backup_since&&esp_timer_get_time()-s_backup_since>BACKUP_US;}
static bool run_session(const char *hostport){
    int fd=pool_connect(hostport);if(fd<0)return false;
    xQueueReset(s_subq);   // shares found for the last connection mean nothing to this one
    xSemaphoreTake(s_mx,portMAX_DELAY);s_have_job=false;s_sdiff=0;s_gen++;xSemaphoreGive(s_mx);
    sock_send(fd,"{\"id\":1,\"method\":\"mining.subscribe\",\"params\":[\"" AGENT "\"]}\n");
    static char buf[16384];int len=0,stage=1,sid=10;int64_t last=esp_timer_get_time();bool good=false;
    while(!s_restart&&!backup_over()){
        int r=recv(fd,buf+len,sizeof buf-1-len,0);
        if(r>0){len+=r;buf[len]=0;last=esp_timer_get_time();char *s=buf,*nl;
            while((nl=strchr(s,'\n'))){*nl=0;if(!on_line(fd,s,&stage)){DBG("  [net] line ended session: %.80s\n",s);close(fd);return good;}s=nl+1;}
            len-=s-buf;memmove(buf,s,len);if(len>=(int)sizeof buf-1)len=0;
        }else if(r==0){DBG("  [net] pool closed\n");break;}
        else if(errno!=EAGAIN&&errno!=EWOULDBLOCK){DBG("  [net] recv error %d\n",errno);break;}
        if(s_state==POOL_LIVE)good=true;
        sub_t sb;while(xQueueReceive(s_subq,&sb,0)==pdTRUE){char o[260];
            snprintf(o,sizeof o,"{\"id\":%d,\"method\":\"mining.submit\",\"params\":[\"%s\",\"%s\",\"%s\",\"%08lx\",\"%08lx\"]}\n",sid++,s_user,sb.id,sb.en2,(unsigned long)sb.ntime,(unsigned long)sb.nonce);
            if(sock_send(fd,o)<0)break;if(sid>1000000)sid=10;}
        if(esp_timer_get_time()-last>180000000LL){DBG("  [net] quiet too long\n");break;}   // nothing for 3 minutes: reconnect
    }
    close(fd);return good;
}
static void pool_task(void *a){
    int fails=0;
    for(;;){
        if(s_restart){s_restart=0;fails=0;s_using=s_pool;s_backup_since=0;}
        if(s_pool<0){s_state=POOL_OFF;vTaskDelay(pdMS_TO_TICKS(200));continue;}
        if(!wifi_up()){s_state=POOL_CONNECTING;vTaskDelay(pdMS_TO_TICKS(500));continue;}
        s_state=POOL_CONNECTING;
        // on a backup for 10 minutes: try yours again. One try is enough: if it still isn't answering, it's straight back to a backup
        if(backup_over()){s_using=s_pool;s_backup_since=0;fails=2;}
        const char *hp=s_using<NPOOLS?POOL_HOST[s_using]:s_custom;
        bool good=run_session(hp);
        s_state=POOL_CONNECTING;
        if(s_restart)continue;
        if(good){fails=0;vTaskDelay(pdMS_TO_TICKS(1000));continue;}
        if(++fails>=3){fails=0;   // your pool isn't answering: move to the next one on the list
            int nxt=s_using>=NPOOLS?0:(s_using+1)%NPOOLS;if(nxt==s_pool&&s_pool<NPOOLS)nxt=(nxt+1)%NPOOLS;
            s_using=nxt;if(!s_backup_since)s_backup_since=esp_timer_get_time();}
        vTaskDelay(pdMS_TO_TICKS(3000));
    }
}
void pool_start(int idx,const char *custom,const char *addr){
    if(!s_mx){s_mx=xSemaphoreCreateMutex();s_subq=xQueueCreate(16,sizeof(sub_t));}
    snprintf(s_user,sizeof s_user,"%s" WORKER,addr);
    strncpy(s_custom,custom?custom:"",63);s_pool=idx;s_restart=1;
    if(!s_task)xTaskCreate(pool_task,"pool",8192,NULL,4,&s_task);
}
void pool_stop(void){s_pool=-1;s_restart=1;}
