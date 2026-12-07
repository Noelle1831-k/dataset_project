#include "common.h"

static int commit(Engine *engine) {
    return jrn_record(&engine->journal, &engine->registry);
}

int ops_init(Engine *engine) {
    memset(engine, 0, sizeof(*engine));
    reg_init(&engine->registry);
    return jrn_init(&engine->journal, &engine->registry);
}

void ops_free(Engine *engine) {
    reg_free(&engine->registry);
    jrn_free(&engine->journal);
}

const char *ops_tier(int64_t score) {
    if (score >= 9000) {
        return "landmark";
    }
    if (score >= 7000) {
        return "featured";
    }
    return "emerging";
}

StatusCode ops_register(Engine *engine, const FieldMap *fields, char *message, size_t capacity) {
    CultureItem item;
    StatusCode status = dom_build(fields, &item);
    if (status != ST_OK) {
        return status;
    }
    if (reg_find(&engine->registry, item.ident) != NULL) {
        return ST_CONFLICT;
    }
    if (!reg_add(&engine->registry, &item)) {
        return ST_EMPTY;
    }
    int version = commit(engine);
    snprintf(message, capacity, "OK REGISTER id=%s version=%d tier=%s",
             item.ident, version, ops_tier(item.score));
    return ST_OK;
}

StatusCode ops_update(Engine *engine, const FieldMap *fields, char *message, size_t capacity) {
    const char *raw_id = lex_get(fields, "id");
    char ident[17];
    if (raw_id == NULL || !lex_slug(raw_id, 16, ident, sizeof(ident))) {
        return ST_BAD_ARG;
    }
    const CultureItem *old = reg_find(&engine->registry, ident);
    if (old == NULL) {
        return ST_NOT_FOUND;
    }
    CultureItem revised;
    StatusCode status = dom_revise(old, fields, &revised);
    if (status != ST_OK) {
        return status;
    }
    if (!reg_replace(&engine->registry, &revised)) {
        return ST_NOT_FOUND;
    }
    int version = commit(engine);
    snprintf(message, capacity, "OK UPDATE id=%s version=%d tier=%s",
             revised.ident, version, ops_tier(revised.score));
    return ST_OK;
}

StatusCode ops_remove(Engine *engine, const FieldMap *fields, char *message, size_t capacity) {
    if (fields->count != 1 || strcmp(fields->keys[0], "id") != 0) {
        return ST_BAD_ARG;
    }
    char ident[17];
    if (!lex_slug(fields->values[0], 16, ident, sizeof(ident))) {
        return ST_BAD_ARG;
    }
    if (!reg_remove(&engine->registry, ident)) {
        return ST_NOT_FOUND;
    }
    int version = commit(engine);
    snprintf(message, capacity, "OK REMOVE id=%s version=%d", ident, version);
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const FieldMap *fields, char *message, size_t capacity) {
    if (fields->count != 1 || strcmp(fields->keys[0], "version") != 0) {
        return ST_BAD_ARG;
    }
    int64_t target = 0;
    if (!lex_int(fields->values[0], 0, INT64_MAX, &target)) {
        return ST_BAD_ARG;
    }
    int previous = jrn_current(&engine->journal);
    if (!jrn_contains(&engine->journal, target)) {
        return ST_RANGE;
    }
    const Registry *snapshot = jrn_get(&engine->journal, (int)target);
    if (snapshot == NULL) {
        return ST_RANGE;
    }
    reg_restore(&engine->registry, snapshot);
    int version = commit(engine);
    snprintf(message, capacity, "OK ROLLBACK from=%d target=%" PRId64 " version=%d",
             previous, target, version);
    return ST_OK;
}
