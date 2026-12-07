#include "common.h"

Booking *reg_find(Registry *reg, const char *id) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, id) == 0) {
            return &reg->items[i];
        }
    }
    return NULL;
}

bool reg_contains(Registry *reg, const char *id) {
    return reg_find(reg, id) != NULL;
}

StatusCode reg_append(Registry *reg, const Booking *booking) {
    if (reg->count >= REG_MAX) {
        return ST_FULL;
    }
    reg->items[reg->count] = *booking;
    ++reg->count;
    return ST_OK;
}

int reg_used_rooms(Registry *reg, RoomKind kind) {
    int used = 0;
    for (int i = 0; i < reg->count; ++i) {
        if (reg->items[i].status == BOOK_ACTIVE && reg->items[i].kind == kind) {
            ++used;
        }
    }
    return used;
}

int reg_active_count(Registry *reg) {
    int count = 0;
    for (int i = 0; i < reg->count; ++i) {
        if (reg->items[i].status == BOOK_ACTIVE) {
            ++count;
        }
    }
    return count;
}

int reg_status_count(const Registry *reg, BookingState status) {
    int count = 0;
    for (int i = 0; i < reg->count; ++i) {
        if (reg->items[i].status == status) {
            ++count;
        }
    }
    return count;
}
