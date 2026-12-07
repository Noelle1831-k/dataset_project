#include "common.h"

static StatusCode fail(StatusCode status, char *line, size_t cap) {
    snprintf(line, cap, "ERR %s", lex_status_code(status));
    return status;
}

static bool keys_allowed(const Args *args, const char *const *allowed, int count) {
    for (int index = 0; index < args->count; index++) {
        bool known = false;
        for (int key = 0; key < count; key++) {
            if (strcmp(args->keys[index], allowed[key]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) return false;
    }
    return true;
}

static bool keys_required(const Args *args, const char *const *required, int count) {
    for (int index = 0; index < count; index++) {
        if (!args_has(args, required[index])) return false;
    }
    return true;
}

void ops_init(OperationEngine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

StatusCode ops_register(OperationEngine *engine, const Args *args, char *line, size_t cap) {
    static const char *const allowed[] = {"id", "name", "values", "sensitivity"};
    static const char *const required[] = {"id", "name", "values"};
    if (!keys_allowed(args, allowed, 4)) return fail(ST_BAD_ARG, line, cap);
    if (!keys_required(args, required, 3)) return fail(ST_BAD_ARG, line, cap);
    char ident[MAX_ID];
    char name[MAX_NAME];
    int64_t values[MAX_POINTS];
    int count = 0;
    int64_t sensitivity = 50;
    if (lex_decode_id(args_get(args, "id"), ident) != ST_OK) return fail(ST_BAD_ARG, line, cap);
    if (lex_decode_id(args_get(args, "name"), name) != ST_OK) return fail(ST_BAD_ARG, line, cap);
    if (lex_decode_values(args_get(args, "values"), values, &count) != ST_OK) {
        return fail(ST_BAD_ARG, line, cap);
    }
    const char *sensitivity_text = args_get(args, "sensitivity");
    if (sensitivity_text != NULL &&
        lex_decode_int(sensitivity_text, 1, 100, &sensitivity) != ST_OK) {
        return fail(ST_BAD_ARG, line, cap);
    }
    if (reg_contains(&engine->registry, ident)) return fail(ST_DUPLICATE, line, cap);
    Dataset dataset;
    if (dom_build(&dataset, ident, name, values, count, (int)sensitivity) != ST_OK) {
        return fail(ST_BAD_ARG, line, cap);
    }
    StatusCode stored = reg_put(&engine->registry, &dataset);
    if (stored != ST_OK) return fail(ST_BAD_ARG, line, cap);
    jrn_record_create(&engine->journal, ident);
    snprintf(line, cap, "OK REGISTER id=%s n=%d", ident, count);
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const Args *args, char *line, size_t cap) {
    static const char *const allowed[] = {"id", "add"};
    static const char *const required[] = {"id", "add"};
    if (!keys_allowed(args, allowed, 2)) return fail(ST_BAD_ARG, line, cap);
    if (!keys_required(args, required, 2)) return fail(ST_BAD_ARG, line, cap);
    char ident[MAX_ID];
    int64_t value = 0;
    if (lex_decode_id(args_get(args, "id"), ident) != ST_OK) return fail(ST_BAD_ARG, line, cap);
    if (lex_decode_int(args_get(args, "add"), 0, 1000000, &value) != ST_OK) {
        return fail(ST_BAD_ARG, line, cap);
    }
    Dataset *dataset = reg_find(&engine->registry, ident);
    if (dataset == NULL) return fail(ST_NOT_FOUND, line, cap);
    if (dataset->n >= MAX_POINTS) return fail(ST_BAD_ARG, line, cap);
    jrn_record_update(&engine->journal, dataset);
    dataset->values[dataset->n++] = value;
    snprintf(line, cap, "OK UPDATE id=%s n=%d", ident, dataset->n);
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const Args *args, char *line, size_t cap) {
    static const char *const allowed[] = {"id"};
    static const char *const required[] = {"id"};
    if (!keys_allowed(args, allowed, 1)) return fail(ST_BAD_ARG, line, cap);
    if (!keys_required(args, required, 1)) return fail(ST_BAD_ARG, line, cap);
    char ident[MAX_ID];
    if (lex_decode_id(args_get(args, "id"), ident) != ST_OK) return fail(ST_BAD_ARG, line, cap);
    Dataset *dataset = reg_find(&engine->registry, ident);
    if (dataset == NULL) return fail(ST_NOT_FOUND, line, cap);
    jrn_record_remove(&engine->journal, dataset);
    reg_remove(&engine->registry, ident);
    snprintf(line, cap, "OK REMOVE id=%s", ident);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const Args *args, char *line, size_t cap) {
    static const char *const allowed[] = {"steps"};
    static const char *const required[] = {"steps"};
    int64_t steps = 0;
    if (!keys_allowed(args, allowed, 1)) return fail(ST_BAD_ARG, line, cap);
    if (!keys_required(args, required, 1)) return fail(ST_BAD_ARG, line, cap);
    if (lex_decode_int(args_get(args, "steps"), 1, 64, &steps) != ST_OK) {
        return fail(ST_BAD_ARG, line, cap);
    }
    if ((int)steps > jrn_count(&engine->journal)) return fail(ST_EMPTY, line, cap);
    int restored = jrn_rollback(&engine->journal, &engine->registry, (int)steps);
    snprintf(line, cap, "OK ROLLBACK steps=%d restored=%d", (int)steps, restored);
    return ST_OK;
}
