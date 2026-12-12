#ifndef BUDLOCK_H
#define BUDLOCK_H
#include <stdbool.h>
#include <stdint.h>

#define BL_ID_LEN 6
#define BL_CODE_LEN 6
#define BL_TTL_MS 30000u
#define BL_MAX_TRIES 3
#define BL_BLOCK_MS 600000u
#define BL_WINDOW_MS 600000u
#define BL_MAX_REQUESTS 5   /* new codes per window, all phones together */
#define BL_BLOCK_SLOTS 8

typedef enum { BL_OK, BL_WRONG, BL_BLOCKED, BL_BUSY, BL_EXPIRED,
               BL_INSECURE, BL_RATE_LIMITED, BL_ERROR,
               BL_NO_REQUEST /* this phone has no code request open: ignored, changes nothing */ } bl_result;

/* Each earbud port supplies these. */
typedef struct {
    bool (*random32)(uint32_t *out);                /* hardware RNG */
    bool (*speak_code)(const char *code);           /* buds audio only */
    bool (*switch_to)(const uint8_t id[BL_ID_LEN]); /* keep old link on failure */
} bl_hal;

typedef struct {
    bl_hal hal;
    bool pending;
    uint8_t who[BL_ID_LEN];
    char code[BL_CODE_LEN + 1];
    uint64_t expires;
    int tries;
    uint64_t window_start;
    int requests;
    struct { uint8_t id[BL_ID_LEN]; uint64_t until; } blocked[BL_BLOCK_SLOTS];
} bl_ctx;

/* now = monotonic milliseconds. Call from one thread only. */
void bl_init(bl_ctx *c, bl_hal hal);
bl_result bl_request(bl_ctx *c, const uint8_t id[BL_ID_LEN], bool encrypted, uint64_t now);
bl_result bl_submit(bl_ctx *c, const uint8_t id[BL_ID_LEN], const char *code, bool encrypted, uint64_t now);
void bl_reject(bl_ctx *c, uint64_t now); /* touch gesture */
#endif
