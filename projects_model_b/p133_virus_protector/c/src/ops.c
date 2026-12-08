#include "common.h"

#define MAX_RISK 10000
#define RELEASE_LIMIT 7000

static StatusCode fail(StatusCode code, const char *message, char *out,
                       size_t cap) {
    snprintf(out, cap, "%s", message);
    return code;
}

static void upper_copy(const char *source, char *target, size_t cap) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < cap) {
        target[index] = (char)toupper((unsigned char)source[index]);
        ++index;
    }
    target[index] = '\0';
}

StatusCode ops_register(Registry *reg, Journal *journal,
                        char tokens[][MAX_TOKEN], int count,
                        char *out, size_t cap) {
    if (count != 4) return fail(ST_BAD_ARG, "ERR ARG", out, cap);
    const char *id = tokens[1];
    const char *zone = tokens[2];
    if (!valid_id(id) || !valid_zone(zone)) {
        return fail(ST_BAD_ARG, "ERR ARG", out, cap);
    }
    int64_t risk = 0;
    if (!parse_i64(tokens[3], 0, MAX_RISK, &risk)) {
        return fail(ST_BAD_ARG, "ERR ARG", out, cap);
    }
    if (reg_find(reg, id) != NULL) return fail(ST_EXISTS, "ERR EXISTS", out, cap);
    Threat item = dom_make(id, zone, risk);
    if (!reg_add(reg, &item)) return fail(ST_EXISTS, "ERR EXISTS", out, cap);
    Snapshot none = dom_capture(NULL);
    jrn_push(journal, "REGISTER", id, none);
    snprintf(out, cap, "OK REGISTER %s zone=%s risk=%" PRId64,
             id, zone, risk);
    return ST_OK;
}

StatusCode ops_scan(Registry *reg, Journal *journal,
                    char tokens[][MAX_TOKEN], int count,
                    char *out, size_t cap) {
    if (count != 3 || !valid_id(tokens[1])) {
        return fail(ST_BAD_ARG, "ERR ARG", out, cap);
    }
    const char *id = tokens[1];
    Threat *item = reg_find(reg, id);
    if (item == NULL) return fail(ST_NOT_FOUND, "ERR NOT_FOUND", out, cap);
    int64_t delta = 0;
    if (!parse_i64(tokens[2], 1, 5000, &delta)) {
        return fail(ST_BAD_ARG, "ERR ARG", out, cap);
    }
    Snapshot before = dom_capture(item);
    int64_t next = item->risk + delta;
    item->risk = next > MAX_RISK ? MAX_RISK : next;
    item->threats += delta / 500;
    item->scans += 1;
    if (dom_qtrigger(item->risk)) item->quarantined = 1;
    jrn_push(journal, "SCAN", id, before);
    int alert = dom_alert(item->risk) ? 1 : 0;
    snprintf(out, cap,
             "OK SCAN %s risk=%" PRId64 " threats=%" PRId64
             " scans=%" PRId64 " status=%s alert=%d",
             id, item->risk, item->threats, item->scans,
             dom_status(item), alert);
    return ST_OK;
}

StatusCode ops_quarantine(Registry *reg, Journal *journal,
                          char tokens[][MAX_TOKEN], int count,
                          char *out, size_t cap) {
    if (count != 3 || !valid_id(tokens[1]) || strlen(tokens[2]) > 3) {
        return fail(ST_BAD_ARG, "ERR ARG", out, cap);
    }
    const char *id = tokens[1];
    char mode[4];
    upper_copy(tokens[2], mode, sizeof(mode));
    if (strcmp(mode, "ON") != 0 && strcmp(mode, "OFF") != 0) {
        return fail(ST_BAD_ARG, "ERR ARG", out, cap);
    }
    Threat *item = reg_find(reg, id);
    if (item == NULL) return fail(ST_NOT_FOUND, "ERR NOT_FOUND", out, cap);
    if ((strcmp(mode, "ON") == 0 && item->quarantined) ||
        (strcmp(mode, "OFF") == 0 && !item->quarantined)) {
        return fail(ST_STATE, "ERR STATE", out, cap);
    }
    if (strcmp(mode, "OFF") == 0 && item->risk > RELEASE_LIMIT) {
        return fail(ST_POLICY, "ERR POLICY", out, cap);
    }
    Snapshot before = dom_capture(item);
    item->quarantined = strcmp(mode, "ON") == 0;
    jrn_push(journal, "QUARANTINE", id, before);
    snprintf(out, cap, "OK QUARANTINE %s state=%s risk=%" PRId64,
             id, mode, item->risk);
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *journal,
                        char tokens[][MAX_TOKEN], int count,
                        char *out, size_t cap) {
    if (count != 2) return fail(ST_BAD_ARG, "ERR ARG", out, cap);
    int64_t requested = 0;
    if (!parse_i64(tokens[1], 1, 50, &requested)) {
        return fail(ST_BAD_ARG, "ERR ARG", out, cap);
    }
    if (jrn_depth(journal) == 0) return fail(ST_EMPTY, "ERR EMPTY", out, cap);
    int applied = jrn_rollback(journal, reg, (int)requested);
    snprintf(out, cap, "OK ROLLBACK applied=%d remaining=%d",
             applied, jrn_depth(journal));
    return ST_OK;
}
