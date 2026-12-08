#include "common.h"

#define REG_KEYS "id pri start dur done"
#define REG_REQUIRED "id pri start dur"

StatusCode ops_init(OpEngine *engine) {
    reg_init(&engine->reg);
    return jrn_init(&engine->jrn, &engine->reg);
}

StatusCode ops_register(OpEngine *engine, const Line *line, char *out, size_t cap, const char **err) {
    Task task;
    if (lex_ensure(line, REG_KEYS, REG_REQUIRED, err) != ST_OK) return ST_BAD_ARG;
    if (dom_build(line, NULL, &task, err) != ST_OK) return ST_BAD_ARG;
    if (reg_find_conflict(&engine->reg, &task, "") != NULL) { *err = "OVERLAP"; return ST_BAD_ARG; }
    if (reg_add(&engine->reg, &task, err) != ST_OK) return ST_BAD_ARG;
    jrn_record(&engine->jrn, &engine->reg, "register");
    snprintf(out, cap, "OK REGISTER id=%s score=%d", task.id, dom_score(&task));
    return ST_OK;
}

StatusCode ops_update(OpEngine *engine, const Line *line, char *out, size_t cap, const char **err) {
    Task candidate;
    Task *current;
    const char *id_value;
    char id[MAX_ID + 1];
    if (lex_ensure(line, REG_KEYS, "id", err) != ST_OK) return ST_BAD_ARG;
    if (strcmp(lex_find(line, "id"), "") == 0) { *err = "SYNTAX"; return ST_BAD_ARG; }
    if (lex_find(line, "pri") == NULL && lex_find(line, "start") == NULL &&
        lex_find(line, "dur") == NULL && lex_find(line, "done") == NULL) {
        *err = "SYNTAX";
        return ST_BAD_ARG;
    }
    id_value = lex_find(line, "id");
    if (lex_id(id_value, id, err) != ST_OK) return ST_BAD_ARG;
    current = reg_get(&engine->reg, id);
    if (current == NULL) { *err = "NOT_FOUND"; return ST_NOT_FOUND; }
    if (dom_build(line, current, &candidate, err) != ST_OK) return ST_BAD_ARG;
    if (reg_find_conflict(&engine->reg, &candidate, id) != NULL) { *err = "OVERLAP"; return ST_BAD_ARG; }
    *current = candidate;
    jrn_record(&engine->jrn, &engine->reg, "update");
    snprintf(out, cap, "OK UPDATE id=%s score=%d", id, dom_score(&candidate));
    return ST_OK;
}

StatusCode ops_remove(OpEngine *engine, const Line *line, char *out, size_t cap, const char **err) {
    Task removed;
    char id[MAX_ID + 1];
    if (lex_ensure(line, "id", "id", err) != ST_OK) return ST_BAD_ARG;
    if (lex_id(lex_find(line, "id"), id, err) != ST_OK) return ST_BAD_ARG;
    if (reg_remove(&engine->reg, id, &removed, err) != ST_OK) return ST_BAD_ARG;
    jrn_record(&engine->jrn, &engine->reg, "remove");
    snprintf(out, cap, "OK REMOVE id=%s", removed.id);
    return ST_OK;
}

StatusCode ops_rollback(OpEngine *engine, int steps, char *out, size_t cap, const char **err) {
    if (jrn_rollback(&engine->jrn, steps, &engine->reg, err) != ST_OK) return ST_BAD_ARG;
    snprintf(out, cap, "OK ROLLBACK steps=%d count=%d", steps, engine->reg.count);
    return ST_OK;
}
