#include "common.h"

static const char *field_value(const Fields *fields, const char *key) {
    int index = 0;
    for (index = 0; index < fields->count; index += 1) {
        if (strcmp(fields->items[index].key, key) == 0) {
            return fields->items[index].value;
        }
    }
    return NULL;
}

static StatusCode decode_bound(const Fields *fields, const char *key, int64_t low, int64_t high,
                               int64_t *out) {
    StatusCode code = lex_decode_int(field_value(fields, key), out);
    if (code != ST_OK) {
        return code;
    }
    if (*out < low || *out > high) {
        return ST_RANGE;
    }
    return ST_OK;
}

void ops_enroll(Registry *reg, Journal *journal, int64_t *seq, const Fields *fields) {
    static const char *allowed[] = {"id", "type", "posture"};
    char dev_id[DOM_MAX_ID + 1];
    int64_t posture = 0;
    StatusCode code;
    Device device;
    code = lex_check_shape(fields, allowed, 3, allowed, 3);
    if (code != ST_OK) {
        out_err(code);
        return;
    }
    code = lex_decode_id(field_value(fields, "id"), dev_id);
    if (code != ST_OK) {
        out_err(code);
        return;
    }
    if (reg_has(reg, dev_id)) {
        out_err(ST_DUP);
        return;
    }
    code = decode_bound(fields, "posture", 0, 100, &posture);
    if (code != ST_OK) {
        out_err(code);
        return;
    }
    if (!dom_is_type(field_value(fields, "type"))) {
        out_err(ST_BAD_ARG);
        return;
    }
    *seq += 1;
    jrn_record(journal, dev_id, NULL, false);
    device = dom_create(dev_id, field_value(fields, "type"), posture, *seq);
    reg_add(reg, &device);
    printf("OK ENROLL id=%s risk=%" PRId64 "\n", dev_id, device.risk);
}

void ops_update(Registry *reg, Journal *journal, int64_t *seq, const Fields *fields) {
    static const char *allowed[] = {"id", "posture"};
    char dev_id[DOM_MAX_ID + 1];
    int64_t posture = 0;
    StatusCode code;
    Device *device = NULL;
    code = lex_check_shape(fields, allowed, 2, allowed, 2);
    if (code != ST_OK) {
        out_err(code);
        return;
    }
    code = lex_decode_id(field_value(fields, "id"), dev_id);
    if (code != ST_OK) {
        out_err(code);
        return;
    }
    device = reg_get(reg, dev_id);
    if (device == NULL) {
        out_err(ST_NOT_FOUND);
        return;
    }
    code = decode_bound(fields, "posture", 0, 100, &posture);
    if (code != ST_OK) {
        out_err(code);
        return;
    }
    jrn_record(journal, dev_id, device, true);
    *seq += 1;
    dom_apply_posture(device, posture, *seq);
    printf("OK UPDATE id=%s risk=%" PRId64 "\n", dev_id, device->risk);
}

void ops_threat(Registry *reg, Journal *journal, int64_t *seq, const Fields *fields) {
    static const char *allowed[] = {"id", "sev"};
    char dev_id[DOM_MAX_ID + 1];
    int64_t sev = 0;
    StatusCode code;
    Device *device = NULL;
    code = lex_check_shape(fields, allowed, 2, allowed, 2);
    if (code != ST_OK) {
        out_err(code);
        return;
    }
    code = lex_decode_id(field_value(fields, "id"), dev_id);
    if (code != ST_OK) {
        out_err(code);
        return;
    }
    device = reg_get(reg, dev_id);
    if (device == NULL) {
        out_err(ST_NOT_FOUND);
        return;
    }
    code = decode_bound(fields, "sev", 1, 5, &sev);
    if (code != ST_OK) {
        out_err(code);
        return;
    }
    jrn_record(journal, dev_id, device, true);
    *seq += 1;
    dom_apply_threat(device, sev, *seq);
    printf("OK THREAT id=%s risk=%" PRId64 " blocked=%" PRId64 "\n", dev_id, device->risk,
           device->blocked);
}

void ops_scan(Registry *reg, const Fields *fields) {
    static const char *allowed[] = {"id", "depth"};
    char dev_id[DOM_MAX_ID + 1];
    int64_t depth = 0;
    StatusCode code;
    Device *device = NULL;
    ScanProfile profile;
    code = lex_check_shape(fields, allowed, 2, allowed, 2);
    if (code != ST_OK) {
        out_err(code);
        return;
    }
    code = lex_decode_id(field_value(fields, "id"), dev_id);
    if (code != ST_OK) {
        out_err(code);
        return;
    }
    device = reg_get(reg, dev_id);
    if (device == NULL) {
        out_err(ST_NOT_FOUND);
        return;
    }
    code = decode_bound(fields, "depth", 1, 3, &depth);
    if (code != ST_OK) {
        out_err(code);
        return;
    }
    met_scan_profile(device, depth, &profile);
    printf("SCAN id=%s exposure=%" PRId64 " verdict=%s coverage=%" PRId64 "\n", dev_id,
           profile.exposure, profile.verdict, profile.coverage);
}
