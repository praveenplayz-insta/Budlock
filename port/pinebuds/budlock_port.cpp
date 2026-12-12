// BudLock port for OpenPineBuds. Compiles, but NOT wired to Bluetooth or touch, never run on buds.
extern "C" {
#include "budlock.h"
}
#include "app_media_player.h"
#include "resources.h"

static bool speak_code(const char *code) {
    static const AUD_ID_ENUM digit[10] = {
        AUD_ID_NUM_0, AUD_ID_NUM_1, AUD_ID_NUM_2, AUD_ID_NUM_3, AUD_ID_NUM_4,
        AUD_ID_NUM_5, AUD_ID_NUM_6, AUD_ID_NUM_7, AUD_ID_NUM_8, AUD_ID_NUM_9};
    for (int i = 0; i < BL_CODE_LEN; i++) media_PlayAudio(digit[code[i] - '0'], 0);
    return true; // TODO: confirm on hardware that all six digits queue and play
}

// TODO: needs a verified secure random source. Until then, fail closed: no codes.
static bool random32(uint32_t *out) { (void)out; return false; }
// TODO: phone switching. Fails closed.
static bool switch_to(const uint8_t id[BL_ID_LEN]) { (void)id; return false; }

extern "C" void budlock_port_init(bl_ctx *ctx) {
    bl_init(ctx, bl_hal{random32, speak_code, switch_to});
}
