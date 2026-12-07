#include "common.h"

static Quest ops_dynamic(const Quest *current, int64_t enemy, int64_t skills,
                         int64_t minutes) {
    Quest updated = *current;
    updated.enemy = enemy;
    updated.skills = skills;
    updated.minutes = minutes;
    return updated;
}

void ops_init(OperationEngine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

StatusCode ops_register(OperationEngine *engine, const Lexed *line, Quest *created) {
    int64_t base;
    int64_t enemy;
    int64_t skills;
    int64_t minutes;
    int64_t risk;
    Quest quest;
    if (!lex_arity(line, 6)) {
        return ST_SYNTAX;
    }
    if (!lex_identifier(line->fields[0])) {
        return ST_BAD_ID;
    }
    if (!lex_bounded_int(line->fields[1], 1, 100, &base) ||
        !lex_bounded_int(line->fields[2], 0, 1000, &enemy) ||
        !lex_bounded_int(line->fields[3], 0, 10, &skills) ||
        !lex_bounded_int(line->fields[4], 1, 1440, &minutes) ||
        !lex_bounded_int(line->fields[5], 0, 100, &risk)) {
        return ST_BAD_ARG;
    }
    if (reg_find(&engine->registry, line->fields[0]) != NULL) {
        return ST_DUPLICATE;
    }
    if (!dom_build_quest(line->fields[0], base, enemy, skills, minutes, risk, &quest)) {
        return ST_BAD_ARG;
    }
    if (!reg_put(&engine->registry, &quest)) {
        return ST_BAD_ARG;
    }
    (void)jrn_record(&engine->journal, JRN_REGISTER, NULL, &quest);
    *created = quest;
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const Lexed *line, Quest *updated) {
    int64_t enemy;
    int64_t skills;
    int64_t minutes;
    const Quest *current;
    Quest before;
    if (!lex_arity(line, 4)) {
        return ST_SYNTAX;
    }
    if (!lex_identifier(line->fields[0])) {
        return ST_BAD_ID;
    }
    if (!lex_bounded_int(line->fields[1], 0, 1000, &enemy) ||
        !lex_bounded_int(line->fields[2], 0, 10, &skills) ||
        !lex_bounded_int(line->fields[3], 1, 1440, &minutes)) {
        return ST_BAD_ARG;
    }
    current = reg_find_const(&engine->registry, line->fields[0]);
    if (current == NULL) {
        return ST_NOT_FOUND;
    }
    before = *current;
    *updated = ops_dynamic(&before, enemy, skills, minutes);
    if (!reg_put(&engine->registry, updated)) {
        return ST_BAD_ARG;
    }
    (void)jrn_record(&engine->journal, JRN_UPDATE, &before, updated);
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const Lexed *line, Quest *removed) {
    const Quest *current;
    if (!lex_arity(line, 1)) {
        return ST_SYNTAX;
    }
    if (!lex_identifier(line->fields[0])) {
        return ST_BAD_ID;
    }
    current = reg_find_const(&engine->registry, line->fields[0]);
    if (current == NULL) {
        return ST_NOT_FOUND;
    }
    *removed = *current;
    if (!reg_remove(&engine->registry, line->fields[0])) {
        return ST_NOT_FOUND;
    }
    (void)jrn_record(&engine->journal, JRN_REMOVE, removed, NULL);
    return ST_OK;
}

StatusCode ops_evaluate(OperationEngine *engine, const Lexed *line, Quest *quest,
                        bool *alert) {
    const Quest *current;
    if (!lex_arity(line, 1)) {
        return ST_SYNTAX;
    }
    if (!lex_identifier(line->fields[0])) {
        return ST_BAD_ID;
    }
    current = reg_find_const(&engine->registry, line->fields[0]);
    if (current == NULL) {
        return ST_NOT_FOUND;
    }
    *quest = *current;
    *alert = dom_score(quest) >= 4500;
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const Lexed *line, int64_t *undone) {
    int64_t step;
    int64_t index;
    if (!lex_arity(line, 1)) {
        return ST_SYNTAX;
    }
    if (!lex_bounded_int(line->fields[0], 1, 64, &step)) {
        return ST_BAD_ARG;
    }
    if ((size_t)step > jrn_available(&engine->journal)) {
        return ST_NO_HISTORY;
    }
    for (index = 0; index < step; ++index) {
        (void)jrn_undo(&engine->journal, &engine->registry);
    }
    *undone = step;
    return ST_OK;
}
