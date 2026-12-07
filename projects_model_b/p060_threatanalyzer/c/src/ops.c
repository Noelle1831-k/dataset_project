#include "common.h"

static const char *field_at(char **keys, char **values, int count, const char *key) {
    for (int index = 0; index < count; index++) if (strcmp(keys[index], key) == 0) return values[index];
    return NULL;
}

static bool allowed_key(const char *key) {
    static const char *const allowed[] = {"id", "severity", "confidence", "source", "category", "status"};
    for (size_t index = 0; index < 6; index++) if (strcmp(key, allowed[index]) == 0) return true;
    return false;
}

void ops_init(Engine *engine) {
    reg_init(&engine->reg);
    jrn_init(&engine->jrn);
}

StatusCode ops_register(Engine *engine, char **keys, char **values, int count) {
    for (int index = 0; index < count; index++) if (!allowed_key(keys[index])) return ST_SYNTAX;
    DomThreat threat;
    StatusCode status = dom_make(&threat, keys, values, count);
    if (status != ST_OK) return status;
    if (engine->jrn.count >= JRN_MAX) return ST_RANGE;
    status = reg_add(&engine->reg, &threat);
    if (status != ST_OK) return status;
    jrn_record(&engine->jrn, J_ADD, NULL, &threat);
    printf("OK register id=%s risk=%" PRId64 "\n", threat.id, dom_risk(&threat));
    return ST_OK;
}

StatusCode ops_update(Engine *engine, char **keys, char **values, int count) {
    const char *id = field_at(keys, values, count, "id");
    if (id == NULL) return ST_BAD_ARG;
    DomThreat *current = reg_find(&engine->reg, id);
    if (current == NULL) return ST_NOT_FOUND;
    if (strcmp(current->status, "closed") == 0) return ST_LOCKED;
    bool changed = false;
    for (int index = 0; index < count; index++) if (strcmp(keys[index], "id") != 0) changed = true;
    if (!changed) return ST_BAD_ARG;
    DomThreat updated = *current;
    for (int index = 0; index < count; index++) {
        if (strcmp(keys[index], "id") == 0) continue;
        StatusCode status = dom_apply(&updated, keys[index], values[index]);
        if (status != ST_OK) return status;
    }
    if (!dom_same(&updated, current) && jrn_record(&engine->jrn, J_UPDATE, current, &updated) != ST_OK) return ST_RANGE;
    reg_put(&engine->reg, &updated);
    printf("OK update id=%s risk=%" PRId64 "\n", updated.id, dom_risk(&updated));
    return ST_OK;
}

StatusCode ops_remove(Engine *engine, char **keys, char **values, int count) {
    if (count != 1 || strcmp(keys[0], "id") != 0) return ST_BAD_ARG;
    DomThreat *current = reg_find(&engine->reg, values[0]);
    if (current == NULL) return ST_NOT_FOUND;
    DomThreat snapshot = *current;
    StatusCode status = jrn_record(&engine->jrn, J_REMOVE, &snapshot, NULL);
    if (status != ST_OK) return status;
    reg_remove(&engine->reg, snapshot.id);
    printf("OK remove id=%s\n", snapshot.id);
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, char **keys, char **values, int count) {
    if (count != 1 || strcmp(keys[0], "steps") != 0) return ST_BAD_ARG;
    int64_t steps = 0;
    StatusCode status = lex_parse_i64(values[0], 1, 100000, &steps);
    if (status != ST_OK) return status;
    if (engine->jrn.count == 0) return ST_EMPTY;
    if (steps > engine->jrn.count) return ST_RANGE;
    for (int64_t index = 0; index < steps; index++) {
        JEntry entry;
        jrn_pop(&engine->jrn, &entry);
        if (entry.kind == J_ADD) reg_remove(&engine->reg, entry.after.id);
        else reg_put(&engine->reg, &entry.before);
    }
    printf("OK rollback undone=%" PRId64 " threats=%d journal=%d\n", steps, engine->reg.count, engine->jrn.count);
    return ST_OK;
}
