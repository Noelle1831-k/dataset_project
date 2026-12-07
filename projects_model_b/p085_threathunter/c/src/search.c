#include "common.h"

static const char *const SRCH_FILTER_KEYS[] = {
    "severity_min", "severity_max", "confidence_min", "confidence_max",
    "status", "source", "host", "sort", "limit", NULL
};
static const char *const SRCH_TOP_KEYS[] = {"top", NULL};

static StatusCode srch_optional_int(const Args *args, const char *key,
                                    int low, int high, bool *present,
                                    int *target) {
    const char *raw = arg_get(args, key);
    if (raw == NULL) {
        *present = false;
        return ST_OK;
    }
    int64_t value = 0;
    StatusCode status = lex_decode_int(raw, &value);
    if (status != ST_OK) {
        return status;
    }
    status = lex_bounded(value, low, high, &value);
    if (status != ST_OK) {
        return status;
    }
    *present = true;
    *target = (int)value;
    return ST_OK;
}

StatusCode srch_parse_filter(const TokenList *tokens, int start, FilterSpec *spec) {
    Args args;
    StatusCode status = lex_parse_args(tokens, start, &args);
    if (status != ST_OK) {
        return status;
    }
    status = arg_ensure_known(&args, SRCH_FILTER_KEYS);
    if (status != ST_OK) {
        return status;
    }
    memset(spec, 0, sizeof(*spec));
    spec->limit = 100;
    strcpy(spec->sort, "id_asc");
    status = srch_optional_int(&args, "severity_min", 1, 5,
                               &spec->has_severity_min, &spec->severity_min);
    if (status == ST_OK) {
        status = srch_optional_int(&args, "severity_max", 1, 5,
                                   &spec->has_severity_max, &spec->severity_max);
    }
    if (status == ST_OK) {
        status = srch_optional_int(&args, "confidence_min", 0, 100,
                                   &spec->has_confidence_min, &spec->confidence_min);
    }
    if (status == ST_OK) {
        status = srch_optional_int(&args, "confidence_max", 0, 100,
                                   &spec->has_confidence_max, &spec->confidence_max);
    }
    if (status != ST_OK) {
        return status;
    }
    const char *raw = arg_get(&args, "status");
    if (raw != NULL) {
        spec->has_status = true;
        status = dom_validate_status(raw, spec->status);
        if (status != ST_OK) {
            return status;
        }
    }
    raw = arg_get(&args, "source");
    if (raw != NULL) {
        spec->has_source = true;
        status = lex_store_text(raw, spec->source);
        if (status != ST_OK) {
            return status;
        }
    }
    raw = arg_get(&args, "host");
    if (raw != NULL) {
        spec->has_host = true;
        status = lex_store_text(raw, spec->host);
        if (status != ST_OK) {
            return status;
        }
    }
    raw = arg_get(&args, "sort");
    if (raw != NULL) {
        if (strlen(raw) >= sizeof(spec->sort)) {
            return ST_BAD_ARG;
        }
        strcpy(spec->sort, raw);
    }
    int64_t limit = 100;
    raw = arg_get(&args, "limit");
    if (raw != NULL) {
        status = lex_decode_int(raw, &limit);
        if (status != ST_OK) {
            return status;
        }
        status = lex_bounded(limit, 0, 1000, &limit);
        if (status != ST_OK) {
            return status;
        }
    }
    spec->limit = (int)limit;
    const char *const sorts[] = {
        "id_asc", "id_desc", "risk_asc", "risk_desc", "confidence_asc",
        "confidence_desc", "severity_asc", "severity_desc", NULL
    };
    bool valid_sort = false;
    for (int index = 0; sorts[index] != NULL; ++index) {
        if (strcmp(spec->sort, sorts[index]) == 0) {
            valid_sort = true;
            break;
        }
    }
    return valid_sort ? ST_OK : ST_BAD_ARG;
}

bool srch_matches(const Threat *threat, const FilterSpec *spec) {
    if (spec->has_severity_min && threat->severity < spec->severity_min) return false;
    if (spec->has_severity_max && threat->severity > spec->severity_max) return false;
    if (spec->has_confidence_min && threat->confidence < spec->confidence_min) return false;
    if (spec->has_confidence_max && threat->confidence > spec->confidence_max) return false;
    if (spec->has_status && strcmp(threat->status, spec->status) != 0) return false;
    if (spec->has_source && strcmp(threat->source, spec->source) != 0) return false;
    if (spec->has_host && strcmp(threat->host, spec->host) != 0) return false;
    return true;
}

static bool srch_less(const Threat *left, const Threat *right, const char *mode) {
    int64_t left_risk = dom_risk(left);
    int64_t right_risk = dom_risk(right);
    if (strcmp(mode, "id_asc") == 0) return dom_id_cmp(left->id, right->id) < 0;
    if (strcmp(mode, "id_desc") == 0) return dom_id_cmp(left->id, right->id) > 0;
    if (strcmp(mode, "risk_asc") == 0) {
        if (left_risk != right_risk) return left_risk < right_risk;
    } else if (strcmp(mode, "risk_desc") == 0) {
        if (left_risk != right_risk) return left_risk > right_risk;
    } else if (strcmp(mode, "confidence_asc") == 0) {
        if (left->confidence != right->confidence) return left->confidence < right->confidence;
    } else if (strcmp(mode, "confidence_desc") == 0) {
        if (left->confidence != right->confidence) return left->confidence > right->confidence;
    } else if (strcmp(mode, "severity_asc") == 0) {
        if (left->severity != right->severity) return left->severity < right->severity;
    } else if (strcmp(mode, "severity_desc") == 0) {
        if (left->severity != right->severity) return left->severity > right->severity;
    }
    return dom_id_cmp(left->id, right->id) < 0;
}

void srch_sort(RecordList *records, const char *mode) {
    for (int index = 1; index < records->count; ++index) {
        Threat key = records->items[index];
        int position = index - 1;
        while (position >= 0 && srch_less(&key, &records->items[position], mode)) {
            records->items[position + 1] = records->items[position];
            position -= 1;
        }
        records->items[position + 1] = key;
    }
}

StatusCode srch_filter(Registry *registry, const FilterSpec *spec, RecordList *out) {
    RecordList all;
    StatusCode status = reg_values(registry, &all);
    if (status != ST_OK) {
        return status;
    }
    out->count = 0;
    for (int index = 0; index < all.count; ++index) {
        if (srch_matches(&all.items[index], spec)) {
            out->items[out->count] = all.items[index];
            out->count += 1;
        }
    }
    srch_sort(out, spec->sort);
    if (out->count > spec->limit) {
        out->count = spec->limit;
    }
    return ST_OK;
}

StatusCode srch_parse_leaderboard(const TokenList *tokens, int start, int *top) {
    Args args;
    StatusCode status = lex_parse_args(tokens, start, &args);
    if (status != ST_OK) {
        return status;
    }
    status = arg_ensure_known(&args, SRCH_TOP_KEYS);
    if (status != ST_OK) {
        return status;
    }
    const char *raw = arg_get(&args, "top");
    if (raw == NULL) {
        raw = "3";
    }
    int64_t value = 0;
    status = lex_decode_int(raw, &value);
    if (status != ST_OK) {
        return status;
    }
    status = lex_bounded(value, 1, 20, &value);
    if (status != ST_OK) {
        return status;
    }
    *top = (int)value;
    return ST_OK;
}

StatusCode srch_rank(Registry *registry, int top, RecordList *out) {
    StatusCode status = reg_values(registry, out);
    if (status != ST_OK) {
        return status;
    }
    srch_sort(out, "risk_desc");
    if (out->count > top) {
        out->count = top;
    }
    return ST_OK;
}
