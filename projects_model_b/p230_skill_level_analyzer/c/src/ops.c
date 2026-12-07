#include "common.h"

StatusCode ops_register(OperationEngine *engine, const LexedLine *line,
                        char *message, size_t capacity) {
    DecodedSkill fields = {0};
    if (!lex_decode_skill(line, true, &fields)) {
        return ST_BAD_ARG;
    }
    if (reg_exists(engine->registry, fields.id)) {
        return ST_CONFLICT;
    }
    if (reg_count(engine->registry) >= MAX_SKILLS) {
        return ST_BAD_ARG;
    }
    Skill record;
    if (!dom_build(fields.id, fields.attr, fields.complexity,
                   fields.progression, &record)) {
        return ST_BAD_ARG;
    }
    jrn_record(engine->journal, engine->registry, "REGISTER");
    reg_add(engine->registry, &record);
    int64_t score = dom_score_skill(&record);
    snprintf(message, capacity, "OK REGISTER %s score=%" PRId64 " status=%s",
             record.id, score, dom_band(score));
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const LexedLine *line,
                      char *message, size_t capacity) {
    DecodedSkill fields = {0};
    if (!lex_decode_skill(line, false, &fields)) {
        return ST_BAD_ARG;
    }
    const Skill *current = reg_find(engine->registry, fields.id);
    if (current == NULL) {
        return ST_NOT_FOUND;
    }
    Skill changed;
    dom_apply(current, &fields, &changed);
    jrn_record(engine->journal, engine->registry, "UPDATE");
    reg_put(engine->registry, &changed);
    int64_t score = dom_score_skill(&changed);
    snprintf(message, capacity, "OK UPDATE %s score=%" PRId64 " status=%s",
             changed.id, score, dom_band(score));
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const LexedLine *line,
                      char *message, size_t capacity) {
    static const char *allowed[] = {"skill"};
    if (!lex_only_keys(line, allowed, 1)) {
        return ST_BAD_ARG;
    }
    const char *raw_id = lex_value(line, "skill");
    char id[MAX_ID];
    if (raw_id == NULL || !lex_parse_slug(raw_id, id, sizeof(id))) {
        return ST_BAD_ARG;
    }
    if (!reg_exists(engine->registry, id)) {
        return ST_NOT_FOUND;
    }
    jrn_record(engine->journal, engine->registry, "REMOVE");
    reg_remove(engine->registry, id);
    snprintf(message, capacity, "OK REMOVE %s remaining=%d",
             id, reg_count(engine->registry));
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const LexedLine *line,
                        char *message, size_t capacity) {
    static const char *allowed[] = {"steps"};
    if (!lex_only_keys(line, allowed, 1)) {
        return ST_BAD_ARG;
    }
    const char *raw_steps = lex_value(line, "steps");
    int64_t steps = 0;
    if (raw_steps == NULL || !lex_parse_int(raw_steps, 1, 100, &steps)) {
        return ST_BAD_ARG;
    }
    if (!jrn_rollback(engine->journal, engine->registry, steps)) {
        return ST_NO_HISTORY;
    }
    snprintf(message, capacity, "OK ROLLBACK steps=%" PRId64 " skills=%d",
             steps, reg_count(engine->registry));
    return ST_OK;
}
