#include "common.h"

static const char *DEFINE_ALLOWED[] = {
    "id", "category", "from", "to", "factor", "offset"
};
static const char *DEFINE_REQUIRED[] = {
    "id", "category", "from", "to", "factor", "offset"
};
static const char *UPDATE_ALLOWED[] = {"id", "factor", "offset"};
static const char *UPDATE_OPTIONAL[] = {"factor", "offset"};

StatusCode ops_define(OperationEngine *engine, const TokenVec *tokens,
                      OutBuf *out)
{
    PairSet pairs;
    StatusCode status = lex_pairs(tokens, 1, DEFINE_ALLOWED, 6, &pairs);
    if (status != ST_OK) {
        return status;
    }
    status = lex_required(&pairs, DEFINE_REQUIRED, 6, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    char id[MAX_NAME], category[MAX_NAME], from[MAX_NAME], to[MAX_NAME];
    if (lex_name(kv_get(&pairs, "id"), id) != ST_OK ||
        lex_name(kv_get(&pairs, "category"), category) != ST_OK ||
        lex_name(kv_get(&pairs, "from"), from) != ST_OK ||
        lex_name(kv_get(&pairs, "to"), to) != ST_OK) {
        return ST_BAD_NAME;
    }
    int64_t factor = 0, offset = 0;
    if (lex_int(kv_get(&pairs, "factor"), 1, MAX_INT, &factor) != ST_OK ||
        lex_int(kv_get(&pairs, "offset"), -MAX_INT, MAX_INT, &offset) != ST_OK) {
        return ST_BAD_INT;
    }
    if (reg_find(engine->registry, id) != NULL) {
        return ST_DUPLICATE;
    }
    Record record;
    status = dom_create(&record, id, category, from, to, factor, offset);
    if (status != ST_OK) {
        return status;
    }
    jrn_capture(engine->journal, engine->registry, "DEFINE");
    status = reg_add(engine->registry, &record);
    if (status != ST_OK) {
        return status;
    }
    char line[MAX_OUT_LEN];
    snprintf(line, sizeof(line), "OK DEFINED id=%s", id);
    out_push(out, line);
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const TokenVec *tokens,
                      OutBuf *out)
{
    PairSet pairs;
    StatusCode status = lex_pairs(tokens, 1, UPDATE_ALLOWED, 3, &pairs);
    if (status != ST_OK) {
        return status;
    }
    status = lex_required(&pairs, UPDATE_ALLOWED, 1, UPDATE_OPTIONAL, 2);
    if (status != ST_OK) {
        return status;
    }
    bool has_factor = kv_has(&pairs, "factor");
    bool has_offset = kv_has(&pairs, "offset");
    if (!has_factor && !has_offset) {
        return ST_BAD_SYNTAX;
    }
    char id[MAX_NAME];
    if (lex_name(kv_get(&pairs, "id"), id) != ST_OK) {
        return ST_BAD_NAME;
    }
    int64_t factor = 0, offset = 0;
    if ((has_factor && lex_int(kv_get(&pairs, "factor"), 1, MAX_INT,
                               &factor) != ST_OK) ||
        (has_offset && lex_int(kv_get(&pairs, "offset"), -MAX_INT, MAX_INT,
                               &offset) != ST_OK)) {
        return ST_BAD_INT;
    }
    Record *record = reg_find(engine->registry, id);
    if (record == NULL) {
        return ST_NOT_FOUND;
    }
    Record candidate = *record;
    status = dom_update(&candidate, has_factor, factor, has_offset, offset);
    if (status != ST_OK) {
        return status;
    }
    jrn_capture(engine->journal, engine->registry, "UPDATE");
    dom_update(record, has_factor, factor, has_offset, offset);
    char line[MAX_OUT_LEN];
    snprintf(line, sizeof(line),
             "OK UPDATED id=%s factor=%" PRId64 " offset=%" PRId64,
             id, record->factor, record->offset);
    out_push(out, line);
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const TokenVec *tokens,
                      OutBuf *out)
{
    static const char *allowed[] = {"id"};
    PairSet pairs;
    StatusCode status = lex_pairs(tokens, 1, allowed, 1, &pairs);
    if (status != ST_OK) {
        return status;
    }
    status = lex_required(&pairs, allowed, 1, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    char id[MAX_NAME];
    if (lex_name(kv_get(&pairs, "id"), id) != ST_OK) {
        return ST_BAD_NAME;
    }
    if (reg_find(engine->registry, id) == NULL) {
        return ST_NOT_FOUND;
    }
    jrn_capture(engine->journal, engine->registry, "REMOVE");
    reg_remove(engine->registry, id);
    char line[MAX_OUT_LEN];
    snprintf(line, sizeof(line), "OK REMOVED id=%s", id);
    out_push(out, line);
    return ST_OK;
}

StatusCode ops_convert(OperationEngine *engine, const TokenVec *tokens,
                       OutBuf *out)
{
    static const char *allowed[] = {"id", "value"};
    PairSet pairs;
    StatusCode status = lex_pairs(tokens, 1, allowed, 2, &pairs);
    if (status != ST_OK) {
        return status;
    }
    status = lex_required(&pairs, allowed, 2, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    char id[MAX_NAME];
    if (lex_name(kv_get(&pairs, "id"), id) != ST_OK) {
        return ST_BAD_NAME;
    }
    int64_t value = 0;
    if (lex_quantity(kv_get(&pairs, "value"), &value) != ST_OK) {
        return ST_BAD_INT;
    }
    Record *record = reg_find(engine->registry, id);
    if (record == NULL) {
        return ST_NOT_FOUND;
    }
    int64_t result = dom_convert(record, value);
    jrn_capture(engine->journal, engine->registry, "CONVERT");
    ++record->uses;
    char line[MAX_OUT_LEN];
    snprintf(line, sizeof(line),
             "RESULT id=%s value=%" PRId64 " out=%" PRId64
             " from=%s to=%s",
             id, value, result, record->from, record->to);
    out_push(out, line);
    return ST_OK;
}
