#include "common.h"

static const char *KIND_NAMES[] = {"standard", "deluxe", "suite"};

bool dom_kind_from_name(const char *name, RoomKind *out) {
    for (int i = 0; i < 3; ++i) {
        if (strcmp(name, KIND_NAMES[i]) == 0) {
            *out = (RoomKind)i;
            return true;
        }
    }
    return false;
}

const char *dom_kind_name(RoomKind kind) {
    if (kind < KIND_STANDARD || kind > KIND_SUITE) {
        return "unknown";
    }
    return KIND_NAMES[kind];
}

int dom_capacity(RoomKind kind) {
    if (kind == KIND_STANDARD) {
        return 2;
    }
    if (kind == KIND_DELUXE) {
        return 3;
    }
    return 4;
}

int dom_inventory(int rooms, RoomKind kind) {
    int standard = rooms / 2;
    int deluxe = rooms / 3;
    if (kind == KIND_STANDARD) {
        return standard;
    }
    if (kind == KIND_DELUXE) {
        return deluxe;
    }
    return rooms - standard - deluxe;
}

int64_t dom_clamp_rating(int64_t value) {
    if (value < 0) {
        return 0;
    }
    if (value > 10000) {
        return 10000;
    }
    return value;
}

StatusCode dom_build(const char *id, RoomKind kind, int nights, int guests,
                     int64_t rate, Booking *out) {
    if (guests < 1 || guests > dom_capacity(kind)) {
        return ST_BAD_ARG;
    }
    if (nights < 1 || nights > 30) {
        return ST_BAD_ARG;
    }
    if (rate < 1 || rate > 1000000) {
        return ST_BAD_ARG;
    }
    memset(out, 0, sizeof(*out));
    memcpy(out->id, id, strlen(id) + 1);
    out->kind = kind;
    out->nights = nights;
    out->remaining = nights;
    out->guests = guests;
    out->rate = rate;
    out->status = BOOK_ACTIVE;
    return ST_OK;
}
