#include "common.h"

int64_t dom_util_bps(const Envelope *env) {
    if (env->limit <= 0) {
        return 0;
    }
    return (env->spent * FULL_BPS) / env->limit;
}

const char *dom_status(const Envelope *env) {
    if (env->spent > env->limit) {
        return "OVER";
    }
    if (dom_util_bps(env) >= NEAR_BPS) {
        return "NEAR";
    }
    return "OK";
}

int64_t dom_remaining(const Envelope *env) {
    return env->limit - env->spent;
}

bool dom_matches(const Envelope *env, const char *mode) {
    if (strcmp(mode, "ALL") == 0) {
        return true;
    }
    return strcmp(dom_status(env), mode) == 0;
}

bool dom_is_mode(const char *token) {
    return strcmp(token, "ALL") == 0 || strcmp(token, "OK") == 0 ||
           strcmp(token, "NEAR") == 0 || strcmp(token, "OVER") == 0;
}

void dom_snapshot(const Registry *reg, int64_t alerts, Snapshot *out) {
    out->count = reg->count;
    out->alerts = alerts;
    if (reg->count > 0) {
        memcpy(out->items, reg->items, reg->count * sizeof(Envelope));
    }
}

void dom_restore(Registry *reg, const Snapshot *snap, int64_t *alerts) {
    reg->count = snap->count;
    if (snap->count > 0) {
        memcpy(reg->items, snap->items, snap->count * sizeof(Envelope));
    }
    *alerts = snap->alerts;
}
