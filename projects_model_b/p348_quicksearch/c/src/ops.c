#include "common.h"

StatusCode ops_register(OpEngine *engine, const Pair *pairs, int count,
                        char *success, size_t capacity) {
    Book book;
    StatusCode status = ST_OK;
    if (!dom_build_book(pairs, count, &book, &status)) {
        return status;
    }
    if (reg_contains(engine->registry, book.id)) {
        return ST_DUPLICATE;
    }
    if (reg_count(engine->registry) >= REG_MAX_BOOKS) {
        return ST_MEMORY;
    }
    if (!jrn_record(engine->journal, engine->registry)) {
        return ST_MEMORY;
    }
    reg_add(engine->registry, &book);
    snprintf(success, capacity, "OK REGISTER %" PRId64 " %d",
             book.id, reg_count(engine->registry));
    return ST_OK;
}

StatusCode ops_update(OpEngine *engine, const Pair *pairs, int count,
                      char *success, size_t capacity) {
    int id_index = lex_pair_find(pairs, count, "id");
    const char *id_text = id_index >= 0 ? pairs[id_index].value : "";
    int64_t book_id = 0;
    StatusCode status = ST_OK;
    if (!lex_decode_int(id_text, 1, 1000000, &book_id, &status)) {
        return status;
    }
    const Book *book = reg_get(engine->registry, book_id);
    if (book == NULL) {
        return ST_NOT_FOUND;
    }
    Book changed;
    if (!dom_update_book(book, pairs, count, &changed, &status)) {
        return status;
    }
    if (!jrn_record(engine->journal, engine->registry)) {
        return ST_MEMORY;
    }
    reg_replace(engine->registry, &changed);
    snprintf(success, capacity, "OK UPDATE %" PRId64 " %d",
             book_id, reg_count(engine->registry));
    return ST_OK;
}

StatusCode ops_remove(OpEngine *engine, const Pair *pairs, int count,
                      char *success, size_t capacity) {
    if (count != 1 || strcmp(pairs[0].key, "id") != 0) {
        return ST_BAD_ARG;
    }
    int64_t book_id = 0;
    StatusCode status = ST_OK;
    if (!lex_decode_int(pairs[0].value, 1, 1000000, &book_id, &status)) {
        return status;
    }
    if (!reg_contains(engine->registry, book_id)) {
        return ST_NOT_FOUND;
    }
    if (!jrn_record(engine->journal, engine->registry)) {
        return ST_MEMORY;
    }
    reg_remove(engine->registry, book_id);
    snprintf(success, capacity, "OK REMOVE %" PRId64 " %d",
             book_id, reg_count(engine->registry));
    return ST_OK;
}

StatusCode ops_rollback(OpEngine *engine, const Pair *pairs, int count,
                        char *success, size_t capacity) {
    if (count != 1 || strcmp(pairs[0].key, "steps") != 0) {
        return ST_BAD_ARG;
    }
    int64_t steps = 0;
    StatusCode status = ST_OK;
    if (!lex_decode_int(pairs[0].value, 1, 2048, &steps, &status)) {
        return status;
    }
    if (steps > (int64_t)jrn_depth(engine->journal)) {
        return ST_RANGE;
    }
    if (!jrn_rollback(engine->journal, engine->registry, steps)) {
        return ST_RANGE;
    }
    snprintf(success, capacity, "OK ROLLBACK %" PRId64 " %d %d",
             steps, jrn_depth(engine->journal), reg_count(engine->registry));
    return ST_OK;
}
