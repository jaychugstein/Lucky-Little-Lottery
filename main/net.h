// Lucky Little Lottery: Wi-Fi and the pool connection
#pragma once
#include <stdint.h>
#include <stdbool.h>

typedef struct { char ssid[33]; int rssi; bool open; } ap_t;

void net_init(void);
int  wifi_scan(ap_t *out, int max);                   // blocking, strongest first, no duplicates
bool wifi_join(const char *ssid, const char *pass, int timeout_ms);
bool wifi_up(void);
int  wifi_rssi(void);                                  // dBm, 0 if not connected
bool shared_wifi_get(char ssid[33], char pass[65]);    // the network saved in the POOM's own settings
void shared_wifi_set(const char *ssid, const char *pass);

#define NPOOLS 4
extern const char *POOL_NAME[NPOOLS], *POOL_HOST[NPOOLS];
extern const double POOL_FLOOR[NPOOLS];
// start or restart mining at pool index (NPOOLS = custom "host:port") paying to addr
void pool_start(int idx, const char *custom, const char *addr);
void pool_stop(void);
enum { POOL_OFF, POOL_CONNECTING, POOL_LIVE };
int  pool_state(void);
const char *pool_name_now(void);    // the pool actually in use (can be a backup)
double pool_share_diff(void);       // 0 until the pool says
double pool_net_diff(void);         // from the current job, 0 until the first job
uint32_t pool_accepted(void);       // shares the pool said yes to, since the app opened
uint32_t pool_rejected(void);       // shares it said no to
bool pool_on_backup(void);          // true while a backup is standing in for the pool you picked
