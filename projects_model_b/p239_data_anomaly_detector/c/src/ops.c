#include "common.h"

static void push_error(Result *result, StatusCode status) {
    snprintf(result->text[result->count], RESULT_WIDTH, "ERR %s", lex_status_text(status));
    result->count += 1;
}

static int pair_slot(const Pairs *pairs, const char *key) {
    for (int i = 0; i < pairs->n; ++i) {
        if (strcmp(pairs->keys[i], key) == 0) return i;
    }
    return -1;
}

static bool take_snapshot(Engine *engine, const char *operation) {
    Registry *copy = reg_clone(engine->reg);
    if (copy == NULL) return false;
    if (jrn_record(&engine->journal, operation, copy) != ST_OK) {
        reg_free(copy);
        return false;
    }
    return true;
}

static void do_register(Engine *engine, const Pairs *pairs, Result *result) {
    static const char *const required[] = {"id", "name", "baseline", "threshold"};
    StatusCode status = lex_require_keys(pairs, required, 4);
    if (status != ST_OK) {
        push_error(result, status);
        return;
    }
    status = lex_decode_id(pairs->vals[pair_slot(pairs, "id")]);
    if (status == ST_OK) status = lex_decode_name(pairs->vals[pair_slot(pairs, "name")]);
    int64_t baseline = 0, threshold = 0;
    if (status == ST_OK) status = lex_decode_int(pairs->vals[pair_slot(pairs, "baseline")], -1000000, 1000000, &baseline);
    if (status == ST_OK) status = lex_decode_int(pairs->vals[pair_slot(pairs, "threshold")], 1, 1000000, &threshold);
    if (status != ST_OK) {
        push_error(result, status);
        return;
    }
    const char *ident = pairs->vals[pair_slot(pairs, "id")];
    if (reg_has(engine->reg, ident)) {
        push_error(result, ST_DUPLICATE);
        return;
    }
    if (reg_size(engine->reg) >= MAX_SERIES) {
        push_error(result, ST_LIMIT);
        return;
    }
    if (!take_snapshot(engine, "REGISTER")) {
        push_error(result, ST_LIMIT);
        return;
    }
    reg_create_series(engine->reg, ident, pairs->vals[pair_slot(pairs, "name")], baseline, threshold);
    snprintf(result->text[result->count], RESULT_WIDTH, "OK REGISTERED %s", ident);
    result->count += 1;
}

static void do_add(Engine *engine, const Pairs *pairs, Result *result) {
    static const char *const required[] = {"id", "value"};
    StatusCode status = lex_require_keys(pairs, required, 2);
    if (status != ST_OK) {
        push_error(result, status);
        return;
    }
    status = lex_decode_id(pairs->vals[pair_slot(pairs, "id")]);
    int64_t value = 0;
    if (status == ST_OK) status = lex_decode_int(pairs->vals[pair_slot(pairs, "value")], -1000000, 1000000, &value);
    if (status != ST_OK) {
        push_error(result, status);
        return;
    }
    const char *ident = pairs->vals[pair_slot(pairs, "id")];
    Entity *entity = reg_get(engine->reg, ident);
    if (entity == NULL) {
        push_error(result, ST_NOT_FOUND);
        return;
    }
    if (entity->npoints >= MAX_POINTS) {
        push_error(result, ST_LIMIT);
        return;
    }
    if (!take_snapshot(engine, "ADD")) {
        push_error(result, ST_LIMIT);
        return;
    }
    dom_add_point(entity, value);
    reg_mark_mutation(engine->reg);
    snprintf(result->text[result->count], RESULT_WIDTH, "OK APPENDED %s points=%d", ident, entity->npoints);
    result->count += 1;
}

static void do_update(Engine *engine, const Pairs *pairs, Result *result) {
    static const char *const required[] = {"id"};
    static const char *const optional[] = {"name", "baseline", "threshold"};
    StatusCode status = lex_allow_keys(pairs, required, 1, optional, 3);
    if (status != ST_OK) {
        push_error(result, status);
        return;
    }
    status = lex_decode_id(pairs->vals[pair_slot(pairs, "id")]);
    if (status != ST_OK) {
        push_error(result, status);
        return;
    }
    Entity *entity = reg_get(engine->reg, pairs->vals[pair_slot(pairs, "id")]);
    if (entity == NULL) {
        push_error(result, ST_NOT_FOUND);
        return;
    }
    if (pairs->n == 1) {
        push_error(result, ST_BAD_ARG);
        return;
    }
    char name[MAX_NAME + 1];
    strcpy(name, entity->name);
    int64_t baseline = entity->baseline;
    int64_t threshold = entity->threshold;
    int slot = pair_slot(pairs, "name");
    if (slot >= 0) {
        status = lex_decode_name(pairs->vals[slot]);
        if (status != ST_OK) {
            push_error(result, status);
            return;
        }
        strcpy(name, pairs->vals[slot]);
    }
    slot = pair_slot(pairs, "baseline");
    if (slot >= 0) {
        status = lex_decode_int(pairs->vals[slot], -1000000, 1000000, &baseline);
        if (status != ST_OK) {
            push_error(result, status);
            return;
        }
    }
    slot = pair_slot(pairs, "threshold");
    if (slot >= 0) {
        status = lex_decode_int(pairs->vals[slot], 1, 1000000, &threshold);
        if (status != ST_OK) {
            push_error(result, status);
            return;
        }
    }
    if (!take_snapshot(engine, "UPDATE")) {
        push_error(result, ST_LIMIT);
        return;
    }
    strcpy(entity->name, name);
    entity->baseline = baseline;
    entity->threshold = threshold;
    entity->revision += 1;
    reg_mark_mutation(engine->reg);
    snprintf(result->text[result->count], RESULT_WIDTH, "OK UPDATED %s", entity->id);
    result->count += 1;
}

static void do_remove(Engine *engine, const Pairs *pairs, Result *result) {
    static const char *const required[] = {"id"};
    StatusCode status = lex_require_keys(pairs, required, 1);
    if (status != ST_OK) {
        push_error(result, status);
        return;
    }
    status = lex_decode_id(pairs->vals[0]);
    if (status != ST_OK) {
        push_error(result, status);
        return;
    }
    const char *ident = pairs->vals[0];
    if (!reg_has(engine->reg, ident)) {
        push_error(result, ST_NOT_FOUND);
        return;
    }
    if (!take_snapshot(engine, "REMOVE")) {
        push_error(result, ST_LIMIT);
        return;
    }
    reg_remove(engine->reg, ident);
    snprintf(result->text[result->count], RESULT_WIDTH, "OK REMOVED %s", ident);
    result->count += 1;
}

static void do_rollback(Engine *engine, const Pairs *pairs, Result *result) {
    if (pairs->n != 0) {
        push_error(result, ST_BAD_ARG);
        return;
    }
    char operation[16];
    Registry *snapshot = NULL;
    StatusCode status = jrn_rollback(&engine->journal, operation, sizeof(operation), &snapshot);
    if (status != ST_OK) {
        push_error(result, status);
        return;
    }
    reg_free(engine->reg);
    engine->reg = snapshot;
    snprintf(result->text[result->count], RESULT_WIDTH, "OK ROLLBACK %s depth=%d",
             operation, jrn_depth(&engine->journal));
    result->count += 1;
}

static void do_analyze(Engine *engine, const Pairs *pairs, Result *result) {
    static const char *const required[] = {"id"};
    StatusCode status = lex_require_keys(pairs, required, 1);
    if (status != ST_OK) {
        push_error(result, status);
        return;
    }
    status = lex_decode_id(pairs->vals[0]);
    if (status != ST_OK) {
        push_error(result, status);
        return;
    }
    Entity *entity = reg_get(engine->reg, pairs->vals[0]);
    if (entity == NULL) {
        push_error(result, ST_NOT_FOUND);
        return;
    }
    met_render_analysis(entity, result->text[result->count], RESULT_WIDTH);
    result->count += 1;
}

void ops_init(Engine *engine) {
    memset(engine, 0, sizeof(*engine));
    engine->reg = (Registry *)malloc(sizeof(Registry));
    if (engine->reg != NULL) reg_init(engine->reg);
}

void ops_free(Engine *engine) {
    reg_free(engine->reg);
    engine->reg = NULL;
    jrn_free(&engine->journal);
}

void ops_execute(Engine *engine, const char *command, const Pairs *pairs, Result *result) {
    result->count = 0;
    result->stop = 0;
    if (strcmp(command, "REGISTER") == 0) do_register(engine, pairs, result);
    else if (strcmp(command, "ADD") == 0) do_add(engine, pairs, result);
    else if (strcmp(command, "UPDATE") == 0) do_update(engine, pairs, result);
    else if (strcmp(command, "REMOVE") == 0) do_remove(engine, pairs, result);
    else if (strcmp(command, "ROLLBACK") == 0) do_rollback(engine, pairs, result);
    else if (strcmp(command, "ANALYZE") == 0) do_analyze(engine, pairs, result);
    else if (strcmp(command, "LIST") == 0) srch_list(engine->reg, pairs, result);
    else push_error(result, ST_SYNTAX);
}
