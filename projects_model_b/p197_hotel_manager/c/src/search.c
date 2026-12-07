#include "common.h"

int64_t srch_used_rooms(const CoreState *state, RoomKind kind) {
    return (int64_t)reg_used_rooms((Registry *)&state->registry, kind);
}

int srch_active_rates(Registry *reg, int64_t *rates, int cap) {
    int count = 0;
    for (int i = 0; i < reg->count && count < cap; ++i) {
        if (reg->items[i].status == BOOK_ACTIVE) {
            rates[count++] = reg->items[i].rate;
        }
    }
    return count;
}

static int ranked_compare(const void *left_ptr, const void *right_ptr) {
    const Booking *left = *(const Booking *const *)left_ptr;
    const Booking *right = *(const Booking *const *)right_ptr;
    if (left->rate != right->rate) {
        return left->rate > right->rate ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

int srch_ranked(Registry *reg, const Booking **out, int cap) {
    const Booking *selected[REG_MAX];
    int count = 0;
    for (int i = 0; i < reg->count && count < REG_MAX; ++i) {
        if (reg->items[i].status == BOOK_ACTIVE) {
            selected[count++] = &reg->items[i];
        }
    }
    qsort(selected, (size_t)count, sizeof(selected[0]), ranked_compare);
    int emitted = 0;
    for (int i = 0; i < count && emitted < cap; ++i) {
        out[emitted++] = selected[i];
    }
    return emitted;
}

const char *srch_top_booking(Registry *reg) {
    const Booking *ranked[1];
    if (srch_ranked(reg, ranked, 1) == 0) {
        return "none";
    }
    return ranked[0]->id;
}
