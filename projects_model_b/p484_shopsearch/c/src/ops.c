#include "common.h"

void ops_init(OperationEngine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

static void ops_copy_pid(const char *source, char *pid, size_t cap) {
    size_t length = strlen(source);
    if (length + 1 > cap) {
        length = cap - 1;
    }
    memcpy(pid, source, length);
    pid[length] = '\0';
}

StatusCode ops_register(OperationEngine *engine, const Tokens *tokens, size_t start,
                        char *pid, size_t cap) {
    Product product;
    StatusCode status = dom_build_product(tokens, start, &product);
    if (status != ST_OK) return status;
    if (reg_get(&engine->registry, product.pid) != NULL) {
        return ST_EXISTS;
    }
    jrn_capture(&engine->journal, &engine->registry);
    status = reg_add(&engine->registry, &product);
    if (status == ST_OK) {
        ops_copy_pid(product.pid, pid, cap);
    }
    return status;
}

StatusCode ops_update(OperationEngine *engine, const Tokens *tokens, size_t start,
                      char *pid, size_t cap) {
    if (start >= tokens->count) {
        return ST_SYNTAX;
    }
    char parsed_id[17];
    StatusCode status = lex_parse_word(tokens->items[start], 16, parsed_id, sizeof(parsed_id));
    if (status != ST_OK) return status;
    Product *current = reg_get(&engine->registry, parsed_id);
    if (current == NULL) {
        return ST_NOT_FOUND;
    }
    NumericFields fields;
    status = dom_numeric_fields(tokens, start + 1, &fields);
    if (status != ST_OK) return status;
    Product updated = *current;
    updated.price = fields.price;
    updated.stock = fields.stock;
    updated.rating = fields.rating;
    jrn_capture(&engine->journal, &engine->registry);
    status = reg_put(&engine->registry, &updated);
    if (status == ST_OK) {
        ops_copy_pid(parsed_id, pid, cap);
    }
    return status;
}

StatusCode ops_remove(OperationEngine *engine, const Tokens *tokens, size_t start,
                      char *pid, size_t cap) {
    if (tokens->count - start != 1) {
        return ST_SYNTAX;
    }
    char parsed_id[17];
    StatusCode status = lex_parse_word(tokens->items[start], 16, parsed_id, sizeof(parsed_id));
    if (status != ST_OK) return status;
    if (reg_get(&engine->registry, parsed_id) == NULL) {
        return ST_NOT_FOUND;
    }
    jrn_capture(&engine->journal, &engine->registry);
    status = reg_remove(&engine->registry, parsed_id);
    if (status == ST_OK) {
        ops_copy_pid(parsed_id, pid, cap);
    }
    return status;
}

StatusCode ops_rollback(OperationEngine *engine, const Tokens *tokens, size_t start,
                        int64_t *undone, int64_t *remaining) {
    if (tokens->count - start > 1) {
        return ST_SYNTAX;
    }
    int64_t steps = 1;
    if (tokens->count - start == 1) {
        StatusCode status = lex_parse_int(tokens->items[start], 1, 100, &steps);
        if (status != ST_OK) return status;
    }
    return jrn_undo(&engine->journal, &engine->registry, steps, undone, remaining);
}
