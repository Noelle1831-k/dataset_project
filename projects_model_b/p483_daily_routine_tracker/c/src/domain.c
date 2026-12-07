#include "common.h"

StatusCode dom_build_routine(const char *id, const char *name, int64_t target,
                             int64_t priority, int64_t days_mask, Routine *out) {
    if (target < 1 || target > 1440) {
        return ST_BAD_ARG;
    }
    if (priority < 1 || priority > 5) {
        return ST_BAD_ARG;
    }
    if (days_mask <= 0 || days_mask >= 128) {
        return ST_BAD_ARG;
    }
    memset(out, 0, sizeof(*out));
    snprintf(out->id, sizeof(out->id), "%s", id);
    snprintf(out->name, sizeof(out->name), "%s", name);
    out->target = target;
    out->priority = priority;
    out->days_mask = days_mask;
    for (int slot = 0; slot < SLOTS; ++slot) {
        out->logs[slot] = -1;
    }
    return ST_OK;
}

bool dom_is_scheduled(int64_t days_mask, int slot) {
    int64_t bit = (int64_t)1 << (slot % 7);
    return (days_mask & bit) != 0;
}

int64_t dom_scheduled_count(int64_t days_mask) {
    int64_t count = 0;
    int64_t bits = days_mask;
    while (bits > 0) {
        count += bits & 1;
        bits >>= 1;
    }
    return count * 4;
}

void dom_days_label(int64_t days_mask, char *out) {
    const char *names[7] = {"MON", "TUE", "WED", "THU", "FRI", "SAT", "SUN"};
    size_t used = 0;
    out[0] = '\0';
    for (int index = 0; index < 7; ++index) {
        int64_t bit = (int64_t)1 << index;
        if ((days_mask & bit) == 0) {
            continue;
        }
        if (used > 0) {
            out[used++] = ',';
        }
        size_t length = strlen(names[index]);
        memcpy(out + used, names[index], length);
        used += length;
        out[used] = '\0';
    }
}

const char *dom_status_for(int64_t logged, int64_t adherence) {
    if (logged == 0) {
        return "NO_DATA";
    }
    if (adherence >= 7000) {
        return "ON_TRACK";
    }
    if (adherence >= 4000) {
        return "AT_RISK";
    }
    return "OFF_TRACK";
}
