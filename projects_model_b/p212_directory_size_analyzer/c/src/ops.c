#include "common.h"

void ops_init(Engine *engine, CliError *err) {
    (void)err;
    reg_init(&engine->reg);
    jrn_init(&engine->journal);
}

void ops_free(Engine *engine) {
    reg_free(&engine->reg);
    jrn_free(&engine->journal);
}

const char *ops_pressure(int64_t total) {
    if (total >= 100000000000LL) {
        return "critical";
    }
    if (total >= 1000000000LL) {
        return "watch";
    }
    return "ok";
}

bool ops_register(Engine *engine, const Args *args, char *out, size_t cap, CliError *err) {
    Entity entity;
    if (!dom_build(args, &entity, err)) {
        return false;
    }
    if (reg_find(&engine->reg, entity.id) != NULL) {
        err_set(err, ST_EXISTS, "duplicate id");
        return false;
    }
    if (reg_count(&engine->reg) >= MAX_ENTITIES) {
        err_set(err, ST_LIMIT, "registry is full");
        return false;
    }
    if (!jrn_push(&engine->journal, "REGISTER", &engine->reg, err)) {
        return false;
    }
    if (!reg_add(&engine->reg, &entity, err)) {
        return false;
    }
    snprintf(out, cap, "OK REGISTER id=%s count=%zu total=%" PRId64,
             entity.id, reg_count(&engine->reg), reg_total(&engine->reg));
    return true;
}

bool ops_update(Engine *engine, const Args *args, char *out, size_t cap, CliError *err) {
    const char *raw = args_get(args, "id");
    char id[LEX_ID_MAX + 1];
    Entity *base = NULL;
    Entity entity;
    if (raw == NULL) {
        err_set(err, ST_ARG_REQUIRED, "missing id");
        return false;
    }
    if (!lex_id(raw, id, err)) {
        return false;
    }
    if (!reg_require(&engine->reg, id, &base, err)) {
        return false;
    }
    if (!dom_update(base, args, &entity, err)) {
        return false;
    }
    if (!jrn_push(&engine->journal, "UPDATE", &engine->reg, err)) {
        return false;
    }
    if (!reg_replace(&engine->reg, &entity, err)) {
        return false;
    }
    snprintf(out, cap,
             "OK UPDATE id=%s bytes=%" PRId64 " files=%" PRId64
             " depth=%" PRId64 " tier=%s status=%s",
             entity.id, entity.bytes, entity.files, entity.depth,
             entity.tier, entity.status);
    return true;
}

bool ops_remove(Engine *engine, const Args *args, char *out, size_t cap, CliError *err) {
    const char *raw = args_get(args, "id");
    char id[LEX_ID_MAX + 1];
    Entity *slot = NULL;
    Entity removed;
    if (raw == NULL) {
        err_set(err, ST_ARG_REQUIRED, "missing id");
        return false;
    }
    if (!lex_id(raw, id, err)) {
        return false;
    }
    if (!reg_require(&engine->reg, id, &slot, err)) {
        return false;
    }
    if (!jrn_push(&engine->journal, "REMOVE", &engine->reg, err)) {
        return false;
    }
    if (!reg_remove(&engine->reg, id, &removed, err)) {
        return false;
    }
    snprintf(out, cap, "OK REMOVE id=%s removed=%" PRId64 " count=%zu total=%" PRId64,
             removed.id, removed.bytes, reg_count(&engine->reg), reg_total(&engine->reg));
    return true;
}

bool ops_rollback(Engine *engine, const Args *args, char *out, size_t cap, CliError *err) {
    const char *raw = args_get(args, "steps");
    int64_t steps = 1;
    char label[16];
    if (raw != NULL && !lex_int(raw, "steps", 1, 32, &steps, err)) {
        return false;
    }
    if (!jrn_rollback(&engine->journal, &engine->reg, steps, label, sizeof label, err)) {
        return false;
    }
    snprintf(out, cap,
             "OK ROLLBACK steps=%" PRId64 " undone=%s count=%zu total=%" PRId64
             " depth=%zu",
             steps, label, reg_count(&engine->reg), reg_total(&engine->reg),
             jrn_depth(&engine->journal));
    return true;
}
