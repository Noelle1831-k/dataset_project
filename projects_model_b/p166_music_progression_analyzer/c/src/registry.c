#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

int reg_find(const Registry *reg, const char *ident) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->tracks[i].ident, ident) == 0) {
            return i;
        }
    }
    return -1;
}

StatusCode reg_insert(Registry *reg, const Track *track) {
    if (reg_find(reg, track->ident) >= 0) {
        return ST_DUPLICATE;
    }
    if (reg->count >= MAX_TRACKS) {
        return ST_BAD_ARG;
    }
    reg->tracks[reg->count] = *track;
    reg->count += 1;
    return ST_OK;
}

StatusCode reg_replace(Registry *reg, const Track *track) {
    int index = reg_find(reg, track->ident);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    reg->tracks[index] = *track;
    return ST_OK;
}

StatusCode reg_remove(Registry *reg, const char *ident) {
    int index = reg_find(reg, ident);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    if (index + 1 < reg->count) {
        memmove(&reg->tracks[index], &reg->tracks[index + 1],
                (size_t)(reg->count - index - 1) * sizeof(Track));
    }
    reg->count -= 1;
    return ST_OK;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

int64_t reg_version(const Registry *reg) {
    return reg->version;
}

void reg_bump(Registry *reg) {
    reg->version += 1;
}

void reg_counters(const Registry *reg, int *major, int *minor) {
    *major = 0;
    *minor = 0;
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->tracks[i].mode, "major") == 0) {
            *major += 1;
        } else {
            *minor += 1;
        }
    }
}
