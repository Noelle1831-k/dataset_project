#include "common.h"

StatusCode ops_register(Registry *reg, Journal *journal, const Book *book, char *reply, size_t cap) {
    if (reg_count(reg) >= BOOK_CAPACITY) {
        return ST_RANGE;
    }
    StatusCode code = reg_add(reg, book);
    if (code != ST_OK) {
        return code;
    }
    jrn_record(journal, "REGISTER", book->bid, NULL);
    snprintf(reply, cap, "OK %s", book->bid);
    return ST_OK;
}

StatusCode ops_update(Registry *reg, Journal *journal, const char *bid, TokenList *tokens,
                      char *reply, size_t cap) {
    Book before;
    StatusCode code = reg_require(reg, bid, &before);
    if (code != ST_OK) {
        return code;
    }
    Book next = before;
    code = dom_apply_patch(&next, tokens);
    if (code != ST_OK) {
        return code;
    }
    code = reg_replace(reg, &next);
    if (code != ST_OK) {
        return code;
    }
    jrn_record(journal, "UPDATE", bid, &before);
    snprintf(reply, cap, "OK %s", bid);
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *journal, const char *bid, char *reply, size_t cap) {
    Book before;
    StatusCode code = reg_remove(reg, bid, &before);
    if (code != ST_OK) {
        return code;
    }
    jrn_record(journal, "REMOVE", bid, &before);
    snprintf(reply, cap, "OK %s", bid);
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *journal, int64_t steps, LineBuf *out) {
    int64_t applied = 0;
    StatusCode code = jrn_replay(journal, reg, steps, &applied, out);
    if (code != ST_OK) {
        return code;
    }
    LineBuf merged;
    lines_init(&merged);
    lines_pushf(&merged, "OK %" PRIi64, applied);
    for (size_t i = 0; i < out->len; i++) {
        lines_push(&merged, out->lines[i]);
    }
    lines_free(out);
    *out = merged;
    return ST_OK;
}
