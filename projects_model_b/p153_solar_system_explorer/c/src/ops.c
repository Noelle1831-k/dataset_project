#include "common.h"

static const char *REGISTER_KEYS[] = {"id", "name", "kind", "parent",
                                     "orbit_km", "radius_km", "period_days"};
static const char *UPDATE_KEYS[] = {"id", "field", "value"};
static const char *REMOVE_KEYS[] = {"id"};
static const char *INSPECT_KEYS[] = {"id"};
static const char *ROLLBACK_KEYS[] = {"steps"};

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal) {
    engine->registry = registry;
    engine->journal = journal;
}

static StatusCode ops_check_parent(OperationEngine *engine, const Entity *entity,
                                   const char *previous_parent) {
    if (strcmp(entity->kind, "star") == 0) {
        return strcmp(entity->parent, "-") == 0 ? ST_OK : ST_CONSTRAINT;
    }
    if (strcmp(entity->parent, "-") == 0 || !reg_contains(engine->registry, entity->parent)) {
        return ST_CONSTRAINT;
    }
    if (strcmp(entity->parent, entity->id) == 0) {
        return ST_CONSTRAINT;
    }
    if (previous_parent != NULL && strcmp(entity->parent, previous_parent) != 0
        && reg_is_descendant(engine->registry, entity->parent, entity->id)) {
        return ST_CONSTRAINT;
    }
    return ST_OK;
}

StatusCode ops_register(OperationEngine *engine, const Args *args, char *out, size_t cap) {
    StatusCode status = lex_reject_unknown(args, REGISTER_KEYS,
        (int)(sizeof(REGISTER_KEYS) / sizeof(REGISTER_KEYS[0])));
    if (status != ST_OK) {
        return status;
    }
    Entity entity;
    status = dom_make_entity(args, 0, &entity);
    if (status != ST_OK) {
        return status;
    }
    if (reg_contains(engine->registry, entity.id)) {
        return ST_EXISTS;
    }
    status = ops_check_parent(engine, &entity, NULL);
    if (status != ST_OK) {
        return status;
    }
    reg_add(engine->registry, &entity);
    jrn_record_add(engine->journal, &entity);
    snprintf(out, cap, "OK REGISTER id=%s", entity.id);
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const Args *args, char *out, size_t cap) {
    StatusCode status = lex_reject_unknown(args, UPDATE_KEYS,
        (int)(sizeof(UPDATE_KEYS) / sizeof(UPDATE_KEYS[0])));
    if (status != ST_OK) {
        return status;
    }
    const char *id = NULL;
    const char *field = NULL;
    const char *value = NULL;
    if (lex_require(args, "id", &id) != ST_OK
        || lex_require(args, "field", &field) != ST_OK
        || lex_require(args, "value", &value) != ST_OK) {
        return ST_BAD_ARG;
    }
    Entity *before = reg_find(engine->registry, id);
    if (before == NULL) {
        return ST_NOT_FOUND;
    }
    Entity after = *before;
    status = dom_apply_field(&after, field, value);
    if (status != ST_OK) {
        return status;
    }
    status = ops_check_parent(engine, &after, before->parent);
    if (status != ST_OK) {
        return status;
    }
    jrn_record_update(engine->journal, before, &after);
    reg_replace(engine->registry, &after);
    snprintf(out, cap, "OK UPDATE id=%s field=%s value=%s", id, field, value);
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const Args *args, char *out, size_t cap) {
    StatusCode status = lex_reject_unknown(args, REMOVE_KEYS,
        (int)(sizeof(REMOVE_KEYS) / sizeof(REMOVE_KEYS[0])));
    if (status != ST_OK) {
        return status;
    }
    const char *id = NULL;
    if (lex_require(args, "id", &id) != ST_OK) {
        return ST_BAD_ARG;
    }
    const Entity *entity = reg_find_const(engine->registry, id);
    if (entity == NULL) {
        return ST_NOT_FOUND;
    }
    if (reg_child_count(engine->registry, id) > 0) {
        return ST_CONSTRAINT;
    }
    jrn_record_remove(engine->journal, entity);
    reg_remove(engine->registry, id);
    snprintf(out, cap, "OK REMOVE id=%s", id);
    return ST_OK;
}

StatusCode ops_inspect(OperationEngine *engine, const Args *args, char *out, size_t cap) {
    StatusCode status = lex_reject_unknown(args, INSPECT_KEYS,
        (int)(sizeof(INSPECT_KEYS) / sizeof(INSPECT_KEYS[0])));
    if (status != ST_OK) {
        return status;
    }
    const char *id = NULL;
    if (lex_require(args, "id", &id) != ST_OK) {
        return ST_BAD_ARG;
    }
    const Entity *entity = reg_find_const(engine->registry, id);
    if (entity == NULL) {
        return ST_NOT_FOUND;
    }
    met_entity_line(entity, reg_child_count(engine->registry, id), "ENTITY", out, cap);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const Args *args, char *out, size_t cap) {
    StatusCode status = lex_reject_unknown(args, ROLLBACK_KEYS,
        (int)(sizeof(ROLLBACK_KEYS) / sizeof(ROLLBACK_KEYS[0])));
    if (status != ST_OK) {
        return status;
    }
    const char *text = NULL;
    int64_t parsed = 0;
    if (lex_require(args, "steps", &text) != ST_OK
        || lex_parse_i64(text, 1, 1024, &parsed) != ST_OK) {
        return ST_BAD_ARG;
    }
    if ((int)parsed > jrn_size(engine->journal)) {
        return ST_RANGE;
    }
    int restored = jrn_rollback(engine->registry, engine->journal, (int)parsed);
    snprintf(out, cap, "OK ROLLBACK steps=%d restored=%d", (int)parsed, restored);
    return ST_OK;
}
