#include "common.h"

static bool only_keys(const Fields *fields, const char *const *allowed, size_t count) {
    for (size_t i = 0; i < fields->count; ++i) {
        bool found = false;
        for (size_t j = 0; j < count; ++j) {
            if (strcmp(fields->items[i].key, allowed[j]) == 0) { found = true; break; }
        }
        if (!found) return false;
    }
    return true;
}

static bool read_id(const Fields *fields, char *id, size_t size) {
    const char *raw = lex_field(fields, "id");
    return raw != NULL && lex_normalize_id(raw, id, size);
}

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal) {
    engine->registry = registry;
    engine->journal = journal;
}

StatusCode ops_register(OperationEngine *engine, const Fields *fields, StrList *out) {
    static const char *const keys[] = {"id", "kind", "palette", "complexity", "score", "status"};
    if (!only_keys(fields, keys, 6)) return ST_BAD_ARG;
    char id[ID_MAX];
    if (!read_id(fields, id, sizeof(id))) return ST_BAD_ARG;
    Asset asset;
    StatusCode code = dom_build_asset(id, fields, &asset);
    if (code != ST_OK) return code;
    if (reg_find(engine->registry, id) != NULL) return ST_CONFLICT;
    if (!jrn_record(engine->journal, id, false, NULL)) return ST_BAD_ARG;
    if (reg_add(engine->registry, &asset) != ST_OK) return ST_CONFLICT;
    engine->registry->alerts += dom_alert_weight(&asset);
    char line[128];
    snprintf(line, sizeof(line), "OK REGISTER id=%s rev=%" PRId64, id, asset.rev);
    return sl_push(out, line) ? ST_OK : ST_BAD_ARG;
}

StatusCode ops_update(OperationEngine *engine, const Fields *fields, StrList *out) {
    static const char *const keys[] = {"id", "palette", "complexity", "score", "status"};
    if (!only_keys(fields, keys, 5)) return ST_BAD_ARG;
    char id[ID_MAX];
    if (!read_id(fields, id, sizeof(id)) || fields->count == 1) return ST_BAD_ARG;
    Asset *existing = reg_find(engine->registry, id);
    if (existing == NULL) return ST_NOT_FOUND;
    Asset updated;
    StatusCode code = dom_apply_update(existing, fields, &updated);
    if (code != ST_OK) return code;
    if (!jrn_record(engine->journal, id, true, existing)) return ST_BAD_ARG;
    reg_put(engine->registry, &updated);
    engine->registry->alerts += dom_alert_weight(&updated);
    char line[128];
    snprintf(line, sizeof(line), "OK UPDATE id=%s rev=%" PRId64, id, updated.rev);
    return sl_push(out, line) ? ST_OK : ST_BAD_ARG;
}

StatusCode ops_remove(OperationEngine *engine, const Fields *fields, StrList *out) {
    static const char *const keys[] = {"id"};
    if (!only_keys(fields, keys, 1)) return ST_BAD_ARG;
    char id[ID_MAX];
    if (!read_id(fields, id, sizeof(id))) return ST_BAD_ARG;
    Asset *existing = reg_find(engine->registry, id);
    if (existing == NULL) return ST_NOT_FOUND;
    if (!jrn_record(engine->journal, id, true, existing)) return ST_BAD_ARG;
    reg_remove(engine->registry, id);
    char line[128];
    snprintf(line, sizeof(line), "OK REMOVE id=%s", id);
    return sl_push(out, line) ? ST_OK : ST_BAD_ARG;
}

StatusCode ops_rollback(OperationEngine *engine, const Fields *fields, StrList *out) {
    static const char *const keys[] = {"id", "steps"};
    if (!only_keys(fields, keys, 2)) return ST_BAD_ARG;
    char id[ID_MAX];
    if (!read_id(fields, id, sizeof(id))) return ST_BAD_ARG;
    int64_t steps = 1;
    const char *raw = lex_field(fields, "steps");
    if (raw != NULL && (!lex_decode_int(raw, &steps) || steps < 1 || steps > 8)) return ST_BAD_ARG;
    if (!jrn_rollback(engine->journal, id, steps, engine->registry)) return ST_EMPTY;
    char line[128];
    snprintf(line, sizeof(line), "OK ROLLBACK id=%s steps=%" PRId64, id, steps);
    return sl_push(out, line) ? ST_OK : ST_BAD_ARG;
}

StatusCode ops_inspect(OperationEngine *engine, const Fields *fields, Asset **result) {
    static const char *const keys[] = {"id"};
    if (!only_keys(fields, keys, 1)) return ST_BAD_ARG;
    char id[ID_MAX];
    if (!read_id(fields, id, sizeof(id))) return ST_BAD_ARG;
    Asset *asset = reg_find(engine->registry, id);
    if (asset == NULL) return ST_NOT_FOUND;
    *result = asset;
    return ST_OK;
}
