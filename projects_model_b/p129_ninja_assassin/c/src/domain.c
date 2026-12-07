#include "common.h"

int dom_check(const Target *target, Err *err) {
    if (target->threat < 0 || target->threat > 1000) { err_set(err, "RANGE"); return 0; }
    if (target->stealth < 0 || target->stealth > 1000) { err_set(err, "RANGE"); return 0; }
    if (target->bounty < 1 || target->bounty > 999999) { err_set(err, "RANGE"); return 0; }
    if (strcmp(target->status, "ACTIVE") != 0 && strcmp(target->status, "NEUTRALIZED") != 0 &&
        strcmp(target->status, "EVADED") != 0) { err_set(err, "ARG"); return 0; }
    return 1;
}

int dom_make(const char *id, const char *zone, int64_t threat, int64_t stealth,
             int64_t bounty, const char *status, Target *out, Err *err) {
    memset(out, 0, sizeof(*out));
    snprintf(out->id, sizeof(out->id), "%s", id);
    snprintf(out->zone, sizeof(out->zone), "%s", zone);
    out->threat = threat;
    out->stealth = stealth;
    out->bounty = bounty;
    snprintf(out->status, sizeof(out->status), "%s", status);
    lex_upper(out->status);
    return dom_check(out, err);
}

int dom_patch(const Target *before, int64_t dt, int64_t ds, int64_t db,
              const char *status, Target *out, Err *err) {
    *out = *before;
    out->threat += dt;
    out->stealth += ds;
    out->bounty += db;
    if (status != NULL) snprintf(out->status, sizeof(out->status), "%s", status);
    return dom_check(out, err);
}

void dom_canonical(const Target *target, char out[256]) {
    snprintf(out, 256, "TARGET id=%s zone=%s threat=%lld stealth=%lld bounty=%lld status=%s",
        target->id, target->zone, (long long)target->threat, (long long)target->stealth,
        (long long)target->bounty, target->status);
}
