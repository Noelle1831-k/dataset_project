#include "common.h"

static int parse_category(const char *name)
{
    return dom_category_from_name(name);
}

StatusCode ops_register(Registry *reg, Journal *jrn,
                        char tokens[][LEX_TOKEN_MAX], int n,
                        char *out, size_t cap)
{
    if (n != 6) {
        return ST_SYNTAX;
    }
    const char *id = tokens[1];
    const char *target = tokens[2];
    int64_t risk = 0;
    int64_t size_kb = 0;
    if (!lex_valid_id(id)) {
        return ST_BAD_ID;
    }
    if (!lex_valid_target(target)) {
        return ST_BAD_TARGET;
    }
    if (!lex_parse_int(tokens[3], 0, 1000, &risk)) {
        return ST_BAD_RISK;
    }
    int category = parse_category(tokens[4]);
    if (category < 0) {
        return ST_BAD_CATEGORY;
    }
    if (!lex_parse_int(tokens[5], 0, 1048576, &size_kb)) {
        return ST_BAD_SIZE;
    }
    if (reg_index(reg, id) >= 0) {
        return ST_DUP;
    }
    Entity entity = dom_new_entity(id, target, risk, category, size_kb,
                                   SC_OPEN);
    if (!reg_add(reg, &entity)) {
        return ST_DUP;
    }
    jrn_record_register(jrn, id);
    snprintf(out, cap, "OK REGISTER %s risk=%" PRId64 " threat=%" PRId64
             " severity=%s", id, risk, dom_threat(risk, category),
             dom_severity(risk));
    return ST_OK;
}

StatusCode ops_update(Registry *reg, Journal *jrn,
                      char tokens[][LEX_TOKEN_MAX], int n,
                      char *out, size_t cap)
{
    if (n < 3) {
        return ST_SYNTAX;
    }
    const char *id = tokens[1];
    if (!lex_valid_id(id)) {
        return ST_BAD_ID;
    }
    int index = reg_index(reg, id);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    Entity entity;
    dom_clone(&entity, reg_at(reg, index));
    int has_risk = 0;
    int has_status = 0;
    int64_t risk = entity.risk;
    int status = entity.status;
    char risk_raw[LEX_TOKEN_MAX] = "";
    char status_raw[LEX_TOKEN_MAX] = "";
    for (int i = 2; i < n; i += 1) {
        char key[LEX_TOKEN_MAX];
        char value[LEX_TOKEN_MAX];
        if (!lex_split_kv(tokens[i], key, sizeof key, value, sizeof value)) {
            return ST_BAD_ARG;
        }
        if (strcmp(key, "risk") == 0 && !has_risk) {
            has_risk = 1;
            memcpy(risk_raw, value, sizeof risk_raw);
        } else if (strcmp(key, "status") == 0 && !has_status) {
            has_status = 1;
            memcpy(status_raw, value, sizeof status_raw);
        } else {
            return ST_BAD_FIELD;
        }
    }
    if (has_risk && !lex_parse_int(risk_raw, 0, 1000, &risk)) {
        return ST_BAD_RISK;
    }
    if (has_status) {
        status = dom_status_from_name(status_raw);
        if (status < 0) {
            return ST_BAD_STATUS;
        }
    }
    if (status == SC_QUARANTINED && risk < 600) {
        return ST_POLICY;
    }
    if (entity.status == SC_CLEARED && status != SC_CLEARED) {
        return ST_POLICY;
    }
    Entity updated = dom_new_entity(entity.id, entity.target, risk,
                                    entity.category, entity.size_kb, status);
    reg_replace(reg, index, &updated);
    jrn_record_update(jrn, id, entity.risk, entity.status);
    snprintf(out, cap, "OK UPDATE %s risk=%" PRId64 " status=%s"
             " threat=%" PRId64, id, risk, dom_status_name(status),
             dom_threat(risk, entity.category));
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *jrn,
                      char tokens[][LEX_TOKEN_MAX], int n,
                      char *out, size_t cap)
{
    if (n != 2) {
        return ST_SYNTAX;
    }
    const char *id = tokens[1];
    if (!lex_valid_id(id)) {
        return ST_BAD_ID;
    }
    Entity removed;
    if (!reg_remove(reg, id, &removed)) {
        return ST_NOT_FOUND;
    }
    jrn_record_remove(jrn, &removed);
    snprintf(out, cap, "OK REMOVE %s total=%d", id, reg_count(reg));
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *jrn,
                        char tokens[][LEX_TOKEN_MAX], int n,
                        char *out, size_t cap)
{
    if (n > 2) {
        return ST_SYNTAX;
    }
    int64_t count = 1;
    if (n == 2 && !lex_parse_int(tokens[1], 1, 100000, &count)) {
        return ST_BAD_ARG;
    }
    if (count > jrn_depth(jrn)) {
        return ST_RANGE;
    }
    int64_t restored = 0;
    jrn_rollback(jrn, reg, count, &restored);
    snprintf(out, cap, "ROLLBACK n=%" PRId64 " restored=%" PRId64
             " remaining=%" PRId64, count, restored, jrn_depth(jrn));
    return ST_OK;
}
