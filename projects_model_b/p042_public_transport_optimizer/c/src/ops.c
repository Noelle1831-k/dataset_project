#include "common.h"
static int read_identity(const TokenVec *tokens, char *id) {
    const char *value = lex_value(tokens, "id");
    if (value == NULL || lex_count_key(tokens, "id") != 1) return ST_BAD_ARG;
    return lex_id(value, id, 16);
}
int ops_register(Registry *registry, Journal *journal, const TokenVec *tokens, char *out) {
    Route route;
    int status = dom_register(tokens, &route);
    if (status != ST_OK) return status;
    status = reg_add(registry, &route);
    if (status != ST_OK) return status;
    status = jrn_commit(journal, registry);
    if (status != ST_OK) return status;
    snprintf(out, OUT_SIZE, "OK REGISTER %s score=%" PRId64, route.id, dom_score(&route));
    return ST_OK;
}
int ops_update(Registry *registry, Journal *journal, const TokenVec *tokens, char *out) {
    char id[16];
    int status = read_identity(tokens, id);
    if (status != ST_OK) return status;
    if (tokens->count == 2) return ST_BAD_ARG;
    Route *current = reg_get(registry, id);
    if (current == NULL) return ST_NOT_FOUND;
    Route next = *current;
    status = dom_update(tokens, &next);
    if (status != ST_OK) return status;
    status = reg_replace(registry, &next);
    if (status != ST_OK) return status;
    status = jrn_commit(journal, registry);
    if (status != ST_OK) return status;
    snprintf(out, OUT_SIZE, "OK UPDATE %s score=%" PRId64, id, dom_score(&next));
    return ST_OK;
}
int ops_remove(Registry *registry, Journal *journal, const TokenVec *tokens, char *out) {
    char id[16];
    int status = read_identity(tokens, id);
    if (status != ST_OK) return status;
    if (lex_count_key(tokens, "id") != 1 || tokens->count != 2) return ST_BAD_ARG;
    status = reg_remove(registry, id);
    if (status != ST_OK) return status;
    status = jrn_commit(journal, registry);
    if (status != ST_OK) return status;
    snprintf(out, OUT_SIZE, "OK REMOVE %s", id);
    return ST_OK;
}
int ops_rollback(Registry *registry, Journal *journal, const TokenVec *tokens, char *out) {
    const char *value = lex_value(tokens, "n");
    if (value == NULL || lex_count_key(tokens, "n") != 1 || tokens->count != 2) return ST_BAD_ARG;
    int64_t steps = 0;
    int status = lex_int(value, 1, 1000, &steps);
    if (status != ST_OK) return status;
    status = jrn_rollback(journal, registry, (int)steps);
    if (status != ST_OK) return status;
    snprintf(out, OUT_SIZE, "OK ROLLBACK %" PRId64 " routes=%d", steps, registry->count);
    return ST_OK;
}
