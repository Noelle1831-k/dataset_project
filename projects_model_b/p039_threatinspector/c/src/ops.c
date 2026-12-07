#include "common.h"

static const char *const REG_ALLOWED[] = {
    "id", "name", "kind", "score", "verdict", NULL
};
static const char *const REG_REQUIRED[] = {"id", "name", "kind", "score", NULL};
static const char *const UPDATE_ALLOWED[] = {"id", "score", "verdict", NULL};
static const char *const UPDATE_REQUIRED[] = {"id", NULL};
static const char *const REMOVE_ALLOWED[] = {"id", NULL};
static const char *const REMOVE_REQUIRED[] = {"id", NULL};
static const char *const ROLLBACK_ALLOWED[] = {"n", NULL};
static const char *const NO_REQUIRED[] = {NULL};

static const char *arg_value(const ParsedLine *parsed, const char *key) {
    for (int i = 0; i < parsed->argc; i += 1) {
        if (strcmp(parsed->args[i].key, key) == 0) return parsed->args[i].value;
    }
    return NULL;
}

static bool has_arg(const ParsedLine *parsed, const char *key) {
    return arg_value(parsed, key) != NULL;
}

void ops_init(OperationEngine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

StatusCode ops_register(OperationEngine *engine, const ParsedLine *parsed,
                        char *message, size_t message_size) {
    StatusCode status = lex_require_keys(parsed, REG_ALLOWED, REG_REQUIRED);
    if (status != ST_OK) return status;
    const char *id = arg_value(parsed, "id");
    const char *name = arg_value(parsed, "name");
    if (!dom_valid_id(id)) return ST_ID;
    char kind[8];
    status = dom_normalize_enum(arg_value(parsed, "kind"), KIND_VALUES,
                                ST_KIND, kind, sizeof(kind));
    if (status != ST_OK) return status;
    int64_t score = 0;
    status = lex_optional_int(parsed, "score", 0, &score);
    if (status != ST_OK) return status;
    if (score < 0 || score > 10000) return ST_SCORE;
    char verdict[11] = "CLEAN";
    if (has_arg(parsed, "verdict")) {
        status = dom_normalize_enum(arg_value(parsed, "verdict"), VERDICT_VALUES,
                                    ST_VERDICT, verdict, sizeof(verdict));
        if (status != ST_OK) return status;
    }
    ThreatRecord record;
    status = dom_build_record(id, name, kind, score, verdict, &record);
    if (status != ST_OK) return status;
    if (reg_contains(&engine->registry, record.id)) return ST_DUPLICATE;
    if (reg_count(&engine->registry) >= MAX_RECORDS) return ST_CAPACITY;
    status = jrn_capture(&engine->journal, &engine->registry);
    if (status != ST_OK) return status;
    status = reg_insert(&engine->registry, &record);
    if (status != ST_OK) return status;
    snprintf(message, message_size,
             "OK REGISTERED id=%s kind=%s score=%" PRId64
             " verdict=%s band=%s action=%s",
             record.id, record.kind, record.score, record.verdict,
             dom_risk_band(record.score), dom_action_for(record.verdict));
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const ParsedLine *parsed,
                      char *message, size_t message_size) {
    StatusCode status = lex_require_keys(parsed, UPDATE_ALLOWED, UPDATE_REQUIRED);
    if (status != ST_OK) return status;
    if (!has_arg(parsed, "score") && !has_arg(parsed, "verdict")) {
        return ST_ARGS;
    }
    const char *id = arg_value(parsed, "id");
    if (!dom_valid_id(id)) return ST_ID;
    const ThreatRecord *current = reg_get(&engine->registry, id);
    if (current == NULL) return ST_NOT_FOUND;
    ThreatRecord record = *current;
    if (has_arg(parsed, "score")) {
        status = lex_optional_int(parsed, "score", record.score, &record.score);
        if (status != ST_OK) return status;
    }
    if (record.score < 0 || record.score > 10000) return ST_SCORE;
    if (has_arg(parsed, "verdict")) {
        status = dom_normalize_enum(arg_value(parsed, "verdict"), VERDICT_VALUES,
                                    ST_VERDICT, record.verdict,
                                    sizeof(record.verdict));
        if (status != ST_OK) return status;
    }
    status = jrn_capture(&engine->journal, &engine->registry);
    if (status != ST_OK) return status;
    status = reg_replace(&engine->registry, &record);
    if (status != ST_OK) return status;
    snprintf(message, message_size,
             "OK UPDATED id=%s score=%" PRId64
             " verdict=%s band=%s action=%s",
             record.id, record.score, record.verdict,
             dom_risk_band(record.score), dom_action_for(record.verdict));
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const ParsedLine *parsed,
                      char *message, size_t message_size) {
    StatusCode status = lex_require_keys(parsed, REMOVE_ALLOWED, REMOVE_REQUIRED);
    if (status != ST_OK) return status;
    const char *id = arg_value(parsed, "id");
    if (!dom_valid_id(id)) return ST_ID;
    if (reg_get(&engine->registry, id) == NULL) return ST_NOT_FOUND;
    status = jrn_capture(&engine->journal, &engine->registry);
    if (status != ST_OK) return status;
    status = reg_remove(&engine->registry, id);
    if (status != ST_OK) return status;
    snprintf(message, message_size, "OK REMOVED id=%s", id);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const ParsedLine *parsed,
                        char *message, size_t message_size) {
    StatusCode status = lex_require_keys(parsed, ROLLBACK_ALLOWED, NO_REQUIRED);
    if (status != ST_OK) return status;
    int64_t steps = 1;
    status = lex_optional_int(parsed, "n", 1, &steps);
    if (status != ST_OK) return status;
    if (steps < 1 || steps > 100) return ST_RANGE;
    status = jrn_rollback(&engine->journal, &engine->registry, steps);
    if (status != ST_OK) return status;
    snprintf(message, message_size,
             "OK ROLLBACK steps=%" PRId64 " restored=%" PRId64, steps, steps);
    return ST_OK;
}
