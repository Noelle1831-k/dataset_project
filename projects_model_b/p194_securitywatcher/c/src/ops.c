#include "common.h"

static const char *const kStatuses[] = {"active", "quarantined", "removed"};

StatusCode ops_register(OperationEngine *engine, const FieldList *fields,
                        char *line, size_t capacity, const char **error) {
    const char *id = lex_field(fields, "id");
    const char *name = lex_field(fields, "name");
    const char *kind = lex_field(fields, "kind");
    const char *risk_text = lex_field(fields, "risk");
    int risk = 0;
    int seq;
    Entity entity;
    if (id == NULL || name == NULL || kind == NULL || risk_text == NULL) {
        *error = "MISSING_FIELD";
        return ST_BAD_ARG;
    }
    if (lex_parse_integer(risk_text, 0, 100, &risk, error) != ST_OK) {
        return ST_BAD_ARG;
    }
    seq = reg_take_seq(engine->registry);
    if (dom_make_entity(id, name, kind, risk, seq, &entity, error) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (!reg_add(engine->registry, &entity)) {
        *error = "DUPLICATE_ID";
        return ST_BAD_ARG;
    }
    if (!jrn_record_register(engine->journal, entity.id)) {
        *error = "JOURNAL_FULL";
        return ST_BAD_ARG;
    }
    snprintf(line, capacity, "OK REGISTER id=%s risk=%d status=active",
             entity.id, entity.risk);
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const FieldList *fields,
                      char *line, size_t capacity, const char **error) {
    const char *id = lex_field(fields, "id");
    Entity *current;
    Entity candidate;
    int value = 0;
    if (id == NULL) {
        *error = "MISSING_FIELD";
        return ST_BAD_ARG;
    }
    current = reg_get(engine->registry, id);
    if (current == NULL) {
        *error = "NOT_FOUND";
        return ST_BAD_ARG;
    }
    if (fields->count == 1) {
        *error = "NO_CHANGES";
        return ST_BAD_ARG;
    }
    dom_clone_entity(&candidate, current);
    if (lex_field(fields, "risk") != NULL) {
        if (lex_parse_integer(lex_field(fields, "risk"), 0, 100, &value,
                              error) != ST_OK) {
            return ST_BAD_ARG;
        }
        candidate.risk = value;
    }
    if (lex_field(fields, "status") != NULL) {
        if (lex_parse_choice(lex_field(fields, "status"), kStatuses, 3,
                             error) != ST_OK) {
            *error = "BAD_STATUS";
            return ST_BAD_ARG;
        }
        strcpy(candidate.status, lex_field(fields, "status"));
    }
    if (lex_field(fields, "name") != NULL) {
        if (!dom_valid_token(lex_field(fields, "name"), SW_MAX_NAME)) {
            *error = "BAD_NAME";
            return ST_BAD_ARG;
        }
        strcpy(candidate.name, lex_field(fields, "name"));
    }
    if (!jrn_record_mutation(engine->journal, current)) {
        *error = "JOURNAL_FULL";
        return ST_BAD_ARG;
    }
    reg_put(engine->registry, &candidate);
    snprintf(line, capacity, "OK UPDATE id=%s risk=%d status=%s",
             candidate.id, candidate.risk, candidate.status);
    return ST_OK;
}

StatusCode ops_quarantine(OperationEngine *engine, const FieldList *fields,
                          char *line, size_t capacity, const char **error) {
    const char *id = lex_field(fields, "id");
    Entity *current;
    Entity candidate;
    if (id == NULL) {
        *error = "MISSING_FIELD";
        return ST_BAD_ARG;
    }
    current = reg_get(engine->registry, id);
    if (current == NULL) {
        *error = "NOT_FOUND";
        return ST_BAD_ARG;
    }
    if (strcmp(current->status, "removed") == 0) {
        *error = "INVALID_STATE";
        return ST_BAD_ARG;
    }
    if (strcmp(current->status, "quarantined") == 0) {
        *error = "ALREADY_QUARANTINED";
        return ST_BAD_ARG;
    }
    if (!jrn_record_mutation(engine->journal, current)) {
        *error = "JOURNAL_FULL";
        return ST_BAD_ARG;
    }
    dom_clone_entity(&candidate, current);
    strcpy(candidate.status, "quarantined");
    reg_put(engine->registry, &candidate);
    snprintf(line, capacity, "OK QUARANTINE id=%s status=quarantined",
             candidate.id);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const FieldList *fields,
                        char *line, size_t capacity, const char **error) {
    const char *count_text = lex_field(fields, "count");
    int count = 0;
    int restored = 0;
    if (count_text == NULL) {
        *error = "MISSING_FIELD";
        return ST_BAD_ARG;
    }
    if (lex_parse_integer(count_text, 1, 1000, &count, error) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (jrn_replay(engine->journal, engine->registry, count, &restored,
                   error) != ST_OK) {
        return ST_BAD_ARG;
    }
    snprintf(line, capacity, "OK ROLLBACK restored=%d remaining=%d",
             restored, jrn_size(engine->journal));
    return ST_OK;
}
