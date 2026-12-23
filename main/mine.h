// Lucky Little Lottery: mining core (no ESP-IDF needed, so it can be tested on a computer)
#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

// ---------- SHA-256 ----------
typedef struct { uint32_t h[8]; } sha_state;
void sha256_init(sha_state *s);
void sha256_block(sha_state *s, const uint8_t blk[64]);          // one 64-byte block
void sha256(const uint8_t *data, size_t len, uint8_t out[32]);
void sha256d(const uint8_t *data, size_t len, uint8_t out[32]);  // double SHA-256
void sha256_out(const sha_state *s, uint8_t out[32]);

// ---------- one guess, software path ----------
// mid = state after the first 64 header bytes, tail = header bytes 64..75, nonce = header bytes 76..79 (little endian)
void sw_hash_nonce(const sha_state *mid, const uint8_t tail[12], uint32_t nonce, uint8_t out[32]);

// ---------- difficulty ----------
double hash_diff(const uint8_t hash[32]);   // pool-style: 0xFFFF*2^208 / hash (hash read as little endian)
double nbits_diff(uint32_t nbits);         // network difficulty from the header's bits

// ---------- stratum job ----------
#define MAX_BRANCH 24
#define MAX_CB 1024
typedef struct {
    char id[64];
    uint8_t prev[32];          // as it goes into the header
    uint8_t cb1[MAX_CB]; int cb1n;
    uint8_t cb2[MAX_CB]; int cb2n;
    uint8_t br[MAX_BRANCH][32]; int nbr;
    uint32_t version, nbits, ntime;
    bool clean;
} job_t;

int hex2bin(const char *hex, uint8_t *out, int max);   // returns bytes written, -1 on bad hex
void bin2hex(const uint8_t *in, int n, char *out);
// fills a job from mining.notify fields, returns false if anything is malformed
bool job_from_notify(job_t *j, const char *id, const char *prevhash, const char *cb1, const char *cb2,
                     const char **branches, int nbr, const char *version, const char *nbits, const char *ntime, bool clean);
// header for this job with the given extranonces; nonce left as 0
void job_header(const job_t *j, const uint8_t *en1, int en1n, const uint8_t *en2, int en2n, uint8_t hdr[80]);

// ---------- addresses ----------
// bc1q (bech32, witness v0, 20-byte program) and bc1p (bech32m, witness v1, 32-byte program)
bool addr_ok_bech32(const char *full);   // full address, e.g. "bc1q..." or "bc1p..."
bool addr_ok_base58(const char *full);   // addresses starting with 1 or 3
