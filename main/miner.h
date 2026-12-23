// Lucky Little Lottery: the hashing task
#pragma once
#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint8_t hdr[80];
    double share_diff, net_diff;
    char job_id[64], en2hex[20];
    uint32_t gen;            // changes when the pool sends new work
} work_t;

// provided by net.c
bool net_get_work(work_t *w);                      // fresh header with the next extranonce2; false if no job yet
uint32_t net_work_gen(void);
void net_submit(const char *job_id, const char *en2hex, uint32_t ntime, uint32_t nonce);

// speed test: checks the hardware hashing circuit against software, then measures speed for about ms milliseconds
// returns guesses per second; sets miner_uses_hw()
double miner_speed_test(int ms);
bool miner_uses_hw(void);
const char *miner_method(void);   // the way of hashing the speed test picked, for the log and the Speed page
double miner_test_rate(void);     // what the speed test measured for it, guesses per second
double miner_block_us(void);      // how long the circuit takes for one block, in microseconds
void miner_start(void);

extern volatile bool g_mine_on;      // app wants mining (stats screen and stop question)
extern volatile float g_duty;        // 0..1 from the heat guard
extern volatile double g_rate;       // guesses per second, smoothed
extern volatile double g_best;       // best this session (difficulty)
extern volatile uint32_t g_shares;   // found and sent this session (the screen counts the ones the pool accepted)
extern volatile uint64_t g_guesses;
// events for the UI, set by the miner, cleared by the UI
extern volatile bool ev_best, ev_share, ev_block;
extern volatile double g_life_best;  // lifetime best, owned by the UI but read here to spot a new record
