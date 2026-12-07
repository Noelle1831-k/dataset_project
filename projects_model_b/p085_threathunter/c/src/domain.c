#include "common.h"

static const char *const DOM_STATUSES[] = {
    "OPEN", "INVESTIGATING", "MITIGATED", "CLOSED", NULL
};

StatusCode dom_validate_status(const char *raw, char out[16]) {
    if (raw == NULL) {
        return ST_BAD_ARG;
    }
    for (int index = 0; DOM_STATUSES[index] != NULL; ++index) {
        if (strcmp(raw, DOM_STATUSES[index]) == 0) {
            size_t length = strlen(raw);
            if (length >= 16) {
                return ST_BAD_ARG;
            }
            memcpy(out, raw, length + 1);
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

int dom_severity(int value) {
    return value;
}

int dom_confidence(int value) {
    return value;
}

int64_t dom_risk(const Threat *threat) {
    return (int64_t)threat->severity * 200 + threat->confidence;
}

StatusCode dom_make_record(const Args *args, Threat *record) {
    const char *raw = NULL;
    int64_t value = 0;
    memset(record, 0, sizeof(*record));
    raw = arg_require(args, "id");
    StatusCode status = lex_store_id(raw, record->id);
    if (status != ST_OK) {
        return status;
    }
    raw = arg_require(args, "severity");
    status = lex_decode_int(raw, &value);
    if (status != ST_OK) {
        return status;
    }
    status = lex_bounded(value, 1, 5, &value);
    if (status != ST_OK) {
        return status;
    }
    record->severity = dom_severity((int)value);
    raw = arg_require(args, "confidence");
    status = lex_decode_int(raw, &value);
    if (status != ST_OK) {
        return status;
    }
    status = lex_bounded(value, 0, 100, &value);
    if (status != ST_OK) {
        return status;
    }
    record->confidence = dom_confidence((int)value);
    raw = arg_get(args, "status");
    if (raw == NULL) {
        raw = "OPEN";
    }
    status = dom_validate_status(raw, record->status);
    if (status != ST_OK) {
        return status;
    }
    raw = arg_require(args, "source");
    status = lex_store_text(raw, record->source);
    if (status != ST_OK) {
        return status;
    }
    raw = arg_require(args, "host");
    return lex_store_text(raw, record->host);
}

StatusCode dom_apply_update(Threat *record, const Args *args) {
    Threat updated = *record;
    for (int index = 0; index < args->count; ++index) {
        const char *key = args->keys[index];
        const char *raw = args->values[index];
        int64_t value = 0;
        StatusCode status = ST_OK;
        if (strcmp(key, "id") == 0) {
            continue;
        } else if (strcmp(key, "severity") == 0) {
            status = lex_decode_int(raw, &value);
            if (status == ST_OK) {
                status = lex_bounded(value, 1, 5, &value);
            }
            updated.severity = (int)value;
        } else if (strcmp(key, "confidence") == 0) {
            status = lex_decode_int(raw, &value);
            if (status == ST_OK) {
                status = lex_bounded(value, 0, 100, &value);
            }
            updated.confidence = (int)value;
        } else if (strcmp(key, "status") == 0) {
            status = dom_validate_status(raw, updated.status);
        } else if (strcmp(key, "source") == 0) {
            status = lex_store_text(raw, updated.source);
        } else if (strcmp(key, "host") == 0) {
            status = lex_store_text(raw, updated.host);
        } else {
            return ST_BAD_ARG;
        }
        if (status != ST_OK) {
            return status;
        }
    }
    *record = updated;
    return ST_OK;
}

int dom_id_cmp(const char *left, const char *right) {
    int result = strcmp(left, right);
    if (result < 0) {
        return -1;
    }
    if (result > 0) {
        return 1;
    }
    return 0;
}
