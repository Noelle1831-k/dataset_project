#include "common.h"

static bool only_key(const TokenList *tokens, const char *key) {
    return tokens->count == 1 && strcmp(tokens->items[0].key, key) == 0;
}

StatusCode ops_register(Registry *registry, Journal *journal, const TokenList *tokens,
                        char *message, size_t cap) {
    Receipt receipt;
    StatusCode status = dom_build(tokens, &receipt);
    if (status != ST_OK) {
        return status;
    }
    if (reg_find(registry, receipt.id) != NULL) {
        return ST_EXISTS;
    }
    status = jrn_record(journal, registry);
    if (status != ST_OK) {
        return status;
    }
    status = reg_add(registry, &receipt);
    if (status != ST_OK) {
        return status;
    }
    snprintf(message, cap, "OK REGISTER %s", receipt.id);
    return ST_OK;
}

StatusCode ops_update(Registry *registry, Journal *journal, const TokenList *tokens,
                      char *message, size_t cap) {
    const char *raw_id = lex_get(tokens, "id");
    char identifier[MAX_ID + 1];
    const Receipt *base;
    Receipt updated;
    StatusCode status;
    if (raw_id == NULL) {
        return ST_BAD_ARG;
    }
    status = lex_validate_id(raw_id, identifier, sizeof(identifier));
    if (status != ST_OK) {
        return status;
    }
    base = reg_find(registry, identifier);
    if (base == NULL) {
        return ST_NOT_FOUND;
    }
    status = dom_update(base, tokens, &updated);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_record(journal, registry);
    if (status != ST_OK) {
        return status;
    }
    status = reg_replace(registry, &updated);
    if (status != ST_OK) {
        return status;
    }
    snprintf(message, cap, "OK UPDATE %s", identifier);
    return ST_OK;
}

StatusCode ops_remove(Registry *registry, Journal *journal, const TokenList *tokens,
                      char *message, size_t cap) {
    const char *raw_id;
    char identifier[MAX_ID + 1];
    StatusCode status;
    if (!only_key(tokens, "id")) {
        return ST_BAD_ARG;
    }
    raw_id = tokens->items[0].value;
    status = lex_validate_id(raw_id, identifier, sizeof(identifier));
    if (status != ST_OK) {
        return status;
    }
    if (reg_find(registry, identifier) == NULL) {
        return ST_NOT_FOUND;
    }
    status = jrn_record(journal, registry);
    if (status != ST_OK) {
        return status;
    }
    status = reg_remove(registry, identifier);
    if (status != ST_OK) {
        return status;
    }
    snprintf(message, cap, "OK REMOVE %s", identifier);
    return ST_OK;
}

StatusCode ops_inspect(const Registry *registry, const TokenList *tokens, Receipt *out) {
    const char *raw_id;
    char identifier[MAX_ID + 1];
    const Receipt *receipt;
    StatusCode status;
    if (!only_key(tokens, "id")) {
        return ST_BAD_ARG;
    }
    raw_id = tokens->items[0].value;
    status = lex_validate_id(raw_id, identifier, sizeof(identifier));
    if (status != ST_OK) {
        return status;
    }
    receipt = reg_find(registry, identifier);
    if (receipt == NULL) {
        return ST_NOT_FOUND;
    }
    *out = *receipt;
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal, const TokenList *tokens,
                        char *message, size_t cap) {
    int64_t steps;
    StatusCode status;
    if (!only_key(tokens, "steps")) {
        return ST_BAD_ARG;
    }
    status = lex_parse_i64(tokens->items[0].value, 0, INT64_C(10000), &steps);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_rollback(journal, registry, (int)steps);
    if (status != ST_OK) {
        return status;
    }
    snprintf(message, cap, "OK ROLLBACK %" PRId64, steps);
    return ST_OK;
}
