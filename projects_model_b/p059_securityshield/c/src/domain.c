#include "common.h"

static bool kind_member(const char *token) {
    const char *kinds[] = {"camera", "sensor", "gateway", "hub", "thermostat"};
    for (size_t index = 0; index < 5; index++) {
        if (strcmp(token, kinds[index]) == 0) {
            return true;
        }
    }
    return false;
}

static bool status_member(const char *token) {
    const char *statuses[] = {"active", "quarantined", "offline"};
    for (size_t index = 0; index < 3; index++) {
        if (strcmp(token, statuses[index]) == 0) {
            return true;
        }
    }
    return false;
}

const char *dom_validate_id(const char *token) {
    size_t length = strlen(token);
    if (length < 1 || length > 16) {
        return "BAD_ID";
    }
    for (size_t index = 0; index < length; index++) {
        const char ch = token[index];
        const bool lower = ch >= 'a' && ch <= 'z';
        const bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_' && ch != '-') {
            return "BAD_ID";
        }
    }
    return NULL;
}

const char *dom_validate_kind(const char *token) {
    return kind_member(token) ? NULL : "BAD_KIND";
}

const char *dom_validate_status(const char *token) {
    return status_member(token) ? NULL : "BAD_STATUS";
}

const char *dom_parse_score(const char *token, int64_t *out) {
    return lex_parse_int(token, 0, MAX_SCORE, out) == ST_OK ? NULL : "BAD_SCORE";
}

Device dom_build(const char *id, const char *kind, int64_t score) {
    Device device;
    memset(&device, 0, sizeof(device));
    snprintf(device.id, sizeof(device.id), "%s", id);
    snprintf(device.kind, sizeof(device.kind), "%s", kind);
    snprintf(device.status, sizeof(device.status), "%s", "active");
    device.score = score;
    device.risk = 0;
    device.scans = 0;
    return device;
}
