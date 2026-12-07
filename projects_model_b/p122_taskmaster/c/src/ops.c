#include "common.h"

void ops_init(OperationEngine *engine, Registry *repo, Journal *journal) {
    engine->repo = repo;
    engine->journal = journal;
}

static StatusCode commit(OperationEngine *engine, const char *event, int64_t *revision) {
    char state[TM_TEXT];
    if (reg_encode(engine->repo, state, sizeof(state)) != ST_OK) return ST_LIMIT;
    return jrn_record(engine->journal, state, event, revision);
}

StatusCode ops_add(OperationEngine *engine, const Token *token, char *out, size_t capacity) {
    const char *allowed[] = {"title", "pri", "dur", "slot", "tag"};
    if (lex_require(token, allowed, 5, 4) != ST_OK) return ST_BAD_ARG;
    if (reg_size(engine->repo) >= TM_MAX_TASKS) return ST_LIMIT;
    Task task;
    StatusCode status = dom_build(token, engine->repo->next_id, &task);
    if (status != ST_OK) return status;
    if (reg_insert(engine->repo, &task) != ST_OK) return ST_LIMIT;
    engine->repo->next_id += 1;
    char event[64];
    snprintf(event, sizeof(event), "ADD %" PRId64, task.id);
    int64_t revision = 0;
    if (commit(engine, event, &revision) != ST_OK) return ST_LIMIT;
    int written = snprintf(out, capacity, "OK ADD id=%" PRId64 " rev=%" PRId64,
                           task.id, revision);
    return written >= 0 && (size_t)written < capacity ? ST_OK : ST_LIMIT;
}

StatusCode ops_update(OperationEngine *engine, const Token *token, char *out, size_t capacity) {
    const char *allowed[] = {"id", "title", "pri", "dur", "slot", "tag", "status"};
    if (lex_require(token, allowed, 7, 2) != ST_OK) return ST_BAD_ARG;
    int64_t task_id = 0;
    if (lex_parse_uint(lex_get(token, "id"), 1, 999999, &task_id) != ST_OK) return ST_BAD_ARG;
    Task *task = NULL;
    if (reg_get(engine->repo, task_id, &task) != ST_OK) return ST_NOT_FOUND;
    Token fields = *token;
    for (int index = 0; index < fields.count; index += 1) {
        if (strcmp(fields.pairs[index].key, "id") == 0) {
            for (int move = index; move + 1 < fields.count; move += 1) {
                fields.pairs[move] = fields.pairs[move + 1];
            }
            fields.count -= 1;
            break;
        }
    }
    if (fields.count == 0) return ST_BAD_ARG;
    int changed = 0;
    StatusCode status = dom_update(task, &fields, &changed);
    if (status != ST_OK) return status;
    char event[96];
    snprintf(event, sizeof(event), "UPDATE %" PRId64 " fields=%d", task_id, changed);
    int64_t revision = 0;
    if (commit(engine, event, &revision) != ST_OK) return ST_LIMIT;
    int written = snprintf(out, capacity, "OK UPDATE id=%" PRId64 " rev=%" PRId64,
                           task_id, revision);
    return written >= 0 && (size_t)written < capacity ? ST_OK : ST_LIMIT;
}

StatusCode ops_remove(OperationEngine *engine, const Token *token, char *out, size_t capacity) {
    const char *allowed[] = {"id"};
    if (lex_require(token, allowed, 1, 1) != ST_OK) return ST_BAD_ARG;
    int64_t task_id = 0;
    if (lex_parse_uint(lex_get(token, "id"), 1, 999999, &task_id) != ST_OK) return ST_BAD_ARG;
    if (reg_remove(engine->repo, task_id) != ST_OK) return ST_NOT_FOUND;
    char event[64];
    snprintf(event, sizeof(event), "REMOVE %" PRId64, task_id);
    int64_t revision = 0;
    if (commit(engine, event, &revision) != ST_OK) return ST_LIMIT;
    int written = snprintf(out, capacity, "OK REMOVE id=%" PRId64 " rev=%" PRId64,
                           task_id, revision);
    return written >= 0 && (size_t)written < capacity ? ST_OK : ST_LIMIT;
}

StatusCode ops_rollback(OperationEngine *engine, const Token *token, char *out, size_t capacity) {
    const char *allowed[] = {"steps"};
    if (lex_require(token, allowed, 1, 1) != ST_OK) return ST_BAD_ARG;
    int64_t steps = 0;
    if (lex_parse_uint(lex_get(token, "steps"), 1, 999999, &steps) != ST_OK) return ST_BAD_ARG;
    char *snapshot = NULL;
    int64_t revision = 0;
    StatusCode status = jrn_rollback(engine->journal, steps, &snapshot, &revision);
    if (status != ST_OK) return status;
    if (reg_restore(engine->repo, snapshot) != ST_OK) return ST_SYNTAX;
    int written = snprintf(out, capacity, "OK ROLLBACK steps=%" PRId64 " rev=%" PRId64,
                           steps, revision);
    return written >= 0 && (size_t)written < capacity ? ST_OK : ST_LIMIT;
}
