#include "common.h"

static const char *const OPS_REG_KEYS[] = {
    "id", "severity", "confidence", "status", "source", "host", NULL
};
static const char *const OPS_ID_KEYS[] = {"id", NULL};
static const char *const OPS_STEP_KEYS[] = {"steps", NULL};

StatusCode ops_register(Registry *registry, Journal *journal,
                        const TokenList *tokens, int start,
                        char *out, size_t cap) {
    Args args;
    StatusCode status = lex_parse_args(tokens, start, &args);
    if (status != ST_OK) {
        return status;
    }
    status = arg_ensure_known(&args, OPS_REG_KEYS);
    if (status != ST_OK) {
        return status;
    }
    Threat record;
    status = dom_make_record(&args, &record);
    if (status != ST_OK) {
        return status;
    }
    status = reg_add(registry, &record);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_push(journal, record.id, NULL);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, cap, "OK REGISTER id=%s risk=%lld status=%s total=%d",
             record.id, (long long)dom_risk(&record), record.status, reg_size(registry));
    return ST_OK;
}

StatusCode ops_update(Registry *registry, Journal *journal,
                      const TokenList *tokens, int start,
                      char *out, size_t cap) {
    Args args;
    StatusCode status = lex_parse_args(tokens, start, &args);
    if (status != ST_OK) {
        return status;
    }
    status = arg_ensure_known(&args, OPS_REG_KEYS);
    if (status != ST_OK) {
        return status;
    }
    char id[25];
    status = lex_store_id(arg_require(&args, "id"), id);
    if (status != ST_OK) {
        return status;
    }
    Threat *record = reg_get(registry, id);
    if (record == NULL) {
        return ST_NOT_FOUND;
    }
    if (args.count == 1) {
        return ST_BAD_ARG;
    }
    Threat updated = *record;
    status = dom_apply_update(&updated, &args);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_push(journal, id, record);
    if (status != ST_OK) {
        return status;
    }
    status = reg_put(registry, &updated);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, cap, "OK UPDATE id=%s risk=%lld status=%s total=%d",
             id, (long long)dom_risk(&updated), updated.status, reg_size(registry));
    return ST_OK;
}

StatusCode ops_remove(Registry *registry, Journal *journal,
                      const TokenList *tokens, int start,
                      char *out, size_t cap) {
    Args args;
    StatusCode status = lex_parse_args(tokens, start, &args);
    if (status != ST_OK) {
        return status;
    }
    status = arg_ensure_known(&args, OPS_ID_KEYS);
    if (status != ST_OK) {
        return status;
    }
    char id[25];
    status = lex_store_id(arg_require(&args, "id"), id);
    if (status != ST_OK) {
        return status;
    }
    Threat *record = reg_get(registry, id);
    if (record == NULL) {
        return ST_NOT_FOUND;
    }
    status = jrn_push(journal, id, record);
    if (status != ST_OK) {
        return status;
    }
    status = reg_remove(registry, id);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, cap, "OK REMOVE id=%s total=%d", id, reg_size(registry));
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal,
                        const TokenList *tokens, int start,
                        char *out, size_t cap) {
    Args args;
    StatusCode status = lex_parse_args(tokens, start, &args);
    if (status != ST_OK) {
        return status;
    }
    status = arg_ensure_known(&args, OPS_STEP_KEYS);
    if (status != ST_OK) {
        return status;
    }
    const char *raw = arg_get(&args, "steps");
    if (raw == NULL) {
        raw = "1";
    }
    int64_t value = 0;
    status = lex_decode_int(raw, &value);
    if (status != ST_OK) {
        return status;
    }
    status = lex_bounded(value, 1, 100, &value);
    if (status != ST_OK) {
        return status;
    }
    if (jrn_empty(journal) || value > jrn_size(journal)) {
        return ST_EMPTY;
    }
    status = jrn_rollback(journal, registry, (int)value);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, cap, "OK ROLLBACK steps=%lld total=%d",
             (long long)value, reg_size(registry));
    return ST_OK;
}
