#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "budlock.h"

static char heard[7];
static bool rnd(uint32_t *o) { *o = 123456; return true; }
static bool speak(const char *c) { strcpy(heard, c); return true; }
static bool sw(const uint8_t *id) { (void)id; return true; }

int main(void) {
    bl_hal h = {rnd, speak, sw};
    uint8_t a[6] = {1}, b[6] = {2};
    bl_ctx c;

    bl_init(&c, h);
    assert(bl_request(&c, a, false, 0) == BL_INSECURE);
    assert(bl_request(&c, a, true, 0) == BL_OK);
    assert(bl_request(&c, b, true, 1) == BL_BUSY);
    assert(bl_submit(&c, b, heard, true, 1) == BL_NO_REQUEST);   /* stolen code */
    assert(bl_submit(&c, a, heard, true, 2) == BL_OK);
    assert(bl_submit(&c, a, "123456", true, 3) == BL_NO_REQUEST); /* no replay */

    bl_init(&c, h);
    bl_request(&c, a, true, 0);
    assert(bl_submit(&c, a, "123456", true, BL_TTL_MS) == BL_EXPIRED);

    bl_init(&c, h);
    bl_request(&c, a, true, 0);
    assert(bl_submit(&c, a, "000000", true, 1) == BL_WRONG);
    assert(bl_submit(&c, a, "1", true, 1) == BL_WRONG);
    assert(bl_submit(&c, a, "000000", true, 1) == BL_BLOCKED);
    assert(bl_request(&c, a, true, 2) == BL_BLOCKED);

    bl_init(&c, h);
    bl_request(&c, a, true, 0);
    for (int i = 0; i < 10; i++) /* phone B never asked: ignored, A is unaffected */
        assert(bl_submit(&c, b, "000000", true, 1) == BL_NO_REQUEST);
    assert(bl_submit(&c, a, "123456", true, 2) == BL_OK);

    bl_init(&c, h);
    bl_request(&c, b, true, 0);
    bl_reject(&c, 1);
    assert(bl_request(&c, b, true, 2) == BL_BLOCKED);

    bl_init(&c, h);
    for (int i = 0; i < BL_MAX_REQUESTS; i++) {
        uint8_t id[6] = {(uint8_t)(10 + i)};
        assert(bl_request(&c, id, true, i * (uint64_t)BL_TTL_MS) == BL_OK);
    }
    assert(bl_request(&c, a, true, 200000) == BL_RATE_LIMITED);
    assert(bl_request(&c, a, true, BL_WINDOW_MS) == BL_OK);
    puts("All tests passed");
    return 0;
}
