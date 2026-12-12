#include <stdio.h>
#include <string.h>
#include <time.h>
#include "budlock.h"

static bool rnd(uint32_t *o) {
    FILE *f = fopen("/dev/urandom", "rb");
    if (!f) return false;
    bool ok = fread(o, sizeof *o, 1, f) == 1;
    fclose(f);
    return ok;
}
static bool speak(const char *c) { printf("[buds say] %s\n", c); return true; }
static bool sw(const uint8_t *id) { printf("[buds] now connected to phone %c\n", id[0]); return true; }

int main(void) {
    static const char *names[] = {"OK", "WRONG", "BLOCKED", "BUSY", "EXPIRED", "INSECURE", "RATE_LIMITED", "ERROR", "NO_REQUEST"};
    bl_ctx c;
    bl_init(&c, (bl_hal){rnd, speak, sw});
    puts("Commands: request B | code B 123456 | reject | quit");
    char line[64];
    while (fgets(line, sizeof line, stdin)) {
        char cmd[16] = "", who = 0, code[16] = "";
        sscanf(line, "%15s %c %15s", cmd, &who, code);
        uint8_t id[BL_ID_LEN] = {(uint8_t)who};
        uint64_t now = (uint64_t)time(NULL) * 1000u;
        if (!strcmp(cmd, "quit")) break;
        else if (!strcmp(cmd, "request") && who) puts(names[bl_request(&c, id, true, now)]);
        else if (!strcmp(cmd, "code") && who) puts(names[bl_submit(&c, id, code, true, now)]);
        else if (!strcmp(cmd, "reject")) bl_reject(&c, now);
        else puts("Unknown command");
    }
    return 0;
}
