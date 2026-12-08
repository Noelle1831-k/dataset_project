#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
    reg->len = 0;
}

Track *reg_find(Registry *reg, const char *id) {
    int index = 0;
    for (index = 0; index < reg->len; ++index) {
        if (strcmp(reg->items[index].id, id) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

bool reg_add(Registry *reg, const Track *track) {
    if (reg->len >= MAX_TRACKS || reg_find(reg, track->id) != NULL) {
        return false;
    }
    reg->items[reg->len] = *track;
    reg->len += 1;
    return true;
}

void reg_free(Registry *reg) {
    int index = 0;
    for (index = 0; index < reg->len; ++index) {
        dom_free_track(&reg->items[index]);
    }
    reg->len = 0;
}
