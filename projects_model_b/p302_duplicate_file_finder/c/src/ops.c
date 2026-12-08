#include "common.h"

static const char *index_keys[] = {"id", "name", "size", "hash", "path"};
static const char *update_keys[] = {"id", "name", "size", "hash", "path"};
static const char *remove_keys[] = {"id"};
static const char *rollback_keys[] = {"steps"};

StatusCode ops_index(const Parsed *parsed, Registry *reg, Journal *journal) {
    FileRecord record;
    StatusCode status;
    status = lex_require_only(parsed, index_keys, 5);
    if (status != ST_OK) return status;
    status = dom_create(parsed, &record);
    if (status != ST_OK) return status;
    if (reg_find(reg, record.id) != NULL) return ST_DUPLICATE;
    if (reg->count >= MAX_ACTIVE) return ST_RANGE;
    status = reg_add(reg, &record);
    if (status != ST_OK) return status;
    jrn_push(journal, J_INDEX, &record);
    printf("OK INDEX id=%s active=%d\n", record.id, reg->count);
    return ST_OK;
}

StatusCode ops_update(const Parsed *parsed, Registry *reg, Journal *journal) {
    const char *id;
    FileRecord *current;
    FileRecord replacement;
    StatusCode status = lex_require_only(parsed, update_keys, 5);
    if (status != ST_OK) return status;
    id = lex_get(parsed, "id");
    if (id == NULL) return ST_BAD_ARG;
    status = dom_valid_id(id);
    if (status != ST_OK) return status;
    if (lex_get(parsed, "name") == NULL && lex_get(parsed, "size") == NULL &&
        lex_get(parsed, "hash") == NULL && lex_get(parsed, "path") == NULL) return ST_BAD_ARG;
    current = reg_find(reg, id);
    if (current == NULL) return ST_NOT_FOUND;
    status = dom_update(current, parsed, &replacement);
    if (status != ST_OK) return status;
    jrn_push(journal, J_UPDATE, current);
    reg_put(reg, &replacement);
    printf("OK UPDATE id=%s active=%d\n", id, reg->count);
    return ST_OK;
}

StatusCode ops_remove(const Parsed *parsed, Registry *reg, Journal *journal) {
    const char *id;
    FileRecord *current;
    StatusCode status = lex_require_only(parsed, remove_keys, 1);
    if (status != ST_OK) return status;
    id = lex_get(parsed, "id");
    if (id == NULL) return ST_BAD_ARG;
    status = dom_valid_id(id);
    if (status != ST_OK) return status;
    current = reg_find(reg, id);
    if (current == NULL) return ST_NOT_FOUND;
    jrn_push(journal, J_REMOVE, current);
    reg_remove(reg, id);
    printf("OK REMOVE id=%s active=%d\n", id, reg->count);
    return ST_OK;
}

StatusCode ops_rollback(const Parsed *parsed, Registry *reg, Journal *journal) {
    const char *raw;
    int64_t steps;
    int applied;
    StatusCode status = lex_require_only(parsed, rollback_keys, 1);
    if (status != ST_OK) return status;
    raw = lex_get(parsed, "steps");
    if (raw == NULL) return ST_BAD_ARG;
    status = lex_parse_uint(raw, 0, 1000, &steps);
    if (status != ST_OK) return status;
    if (steps > 0 && jrn_empty(journal)) return ST_EMPTY;
    applied = jrn_rollback(journal, reg, (int)steps);
    printf("OK ROLLBACK applied=%d active=%d history=%d\n", applied, reg->count, jrn_size(journal));
    return ST_OK;
}
