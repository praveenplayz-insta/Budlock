#include "budlock.h"
#include <string.h>

static void clear(bl_ctx *c) {
    volatile char *p = c->code;
    for (int i = 0; i <= BL_CODE_LEN; i++) p[i] = 0;
    c->pending = false;
}

static bool is_blocked(const bl_ctx *c, const uint8_t id[BL_ID_LEN], uint64_t now) {
    for (int i = 0; i < BL_BLOCK_SLOTS; i++)
        if (c->blocked[i].until > now && !memcmp(c->blocked[i].id, id, BL_ID_LEN)) return true;
    return false;
}

static void block(bl_ctx *c, const uint8_t id[BL_ID_LEN], uint64_t now) {
    int slot = 0; /* reuse the entry that ends soonest */
    for (int i = 1; i < BL_BLOCK_SLOTS; i++)
        if (c->blocked[i].until < c->blocked[slot].until) slot = i;
    memcpy(c->blocked[slot].id, id, BL_ID_LEN);
    c->blocked[slot].until = now + BL_BLOCK_MS;
}

static bool make_code(bl_ctx *c) {
    const uint32_t limit = UINT32_MAX - UINT32_MAX % 1000000u; /* no modulo bias */
    uint32_t r;
    for (int n = 0; n < 16; n++) {
        if (!c->hal.random32(&r)) return false;
        if (r >= limit) continue;
        r %= 1000000u;
        for (int i = BL_CODE_LEN - 1; i >= 0; i--, r /= 10) c->code[i] = (char)('0' + r % 10);
        c->code[BL_CODE_LEN] = 0;
        return true;
    }
    return false;
}

void bl_init(bl_ctx *c, bl_hal hal) { memset(c, 0, sizeof *c); c->hal = hal; }

bl_result bl_request(bl_ctx *c, const uint8_t id[BL_ID_LEN], bool encrypted, uint64_t now) {
    if (!encrypted) return BL_INSECURE;
    if (is_blocked(c, id, now)) return BL_BLOCKED;
    if (c->pending && now < c->expires) return BL_BUSY;
    clear(c);
    if (now - c->window_start >= BL_WINDOW_MS) { c->window_start = now; c->requests = 0; }
    if (c->requests >= BL_MAX_REQUESTS) return BL_RATE_LIMITED;
    c->requests++;
    if (!make_code(c) || !c->hal.speak_code(c->code)) { clear(c); return BL_ERROR; }
    memcpy(c->who, id, BL_ID_LEN);
    c->expires = now + BL_TTL_MS;
    c->tries = 0;
    c->pending = true;
    return BL_OK;
}

bl_result bl_submit(bl_ctx *c, const uint8_t id[BL_ID_LEN], const char *code, bool encrypted, uint64_t now) {
    if (!encrypted) return BL_INSECURE;
    if (is_blocked(c, id, now)) return BL_BLOCKED;
    if (!c->pending || memcmp(c->who, id, BL_ID_LEN)) return BL_NO_REQUEST; /* no state changes */
    if (now >= c->expires) { clear(c); return BL_EXPIRED; }
    unsigned diff = 1;
    if (code && strlen(code) == BL_CODE_LEN) { /* constant-time compare */
        diff = 0;
        for (int i = 0; i < BL_CODE_LEN; i++) diff |= (unsigned char)(code[i] ^ c->code[i]);
    }
    if (diff) {
        if (++c->tries < BL_MAX_TRIES) return BL_WRONG;
        block(c, id, now);
        clear(c);
        return BL_BLOCKED;
    }
    clear(c); /* one use only */
    return c->hal.switch_to(id) ? BL_OK : BL_ERROR;
}

void bl_reject(bl_ctx *c, uint64_t now) {
    if (!c->pending) return;
    block(c, c->who, now);
    clear(c);
}
