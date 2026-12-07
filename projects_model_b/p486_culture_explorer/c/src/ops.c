#include "common.h"

StatusCode ops_register(Registry *registry, Journal *journal, char **args, int count) {
    if (count != 6 || !lex_valid_id(args[0])) {
        return ST_BAD_ARG;
    }
    DomItem item;
    if (!dom_parse_entity(args, count, &item)) {
        return ST_BAD_ARG;
    }
    if (reg_get(registry, item.id) != NULL) {
        return ST_DUP;
    }
    jrn_record(journal, registry);
    reg_add(registry, &item);
    return ST_OK;
}

StatusCode ops_update(Registry *registry, Journal *journal, char **args, int count) {
    if (count != 3 || !lex_valid_id(args[0])) {
        return ST_BAD_ARG;
    }
    DomItem *item = reg_get(registry, args[0]);
    if (item == NULL) {
        return ST_NOT_FOUND;
    }
    int64_t score = 0;
    int64_t year = 0;
    if (!lex_parse_i64(args[1], 0, 100, &score) ||
        !lex_parse_i64(args[2], 1000, 2100, &year)) {
        return ST_BAD_ARG;
    }
    jrn_record(journal, registry);
    item->score = score;
    item->year = year;
    return ST_OK;
}

StatusCode ops_remove(Registry *registry, Journal *journal, char **args, int count) {
    if (count != 1 || !lex_valid_id(args[0])) {
        return ST_BAD_ARG;
    }
    if (reg_get(registry, args[0]) == NULL) {
        return ST_NOT_FOUND;
    }
    jrn_record(journal, registry);
    reg_remove(registry, args[0]);
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal, char **args, int count) {
    int64_t amount = 0;
    if (count != 1 || !lex_parse_i64(args[0], 1, 1000, &amount)) {
        return ST_BAD_ARG;
    }
    if (!jrn_undo(journal, registry, amount)) {
        return ST_EMPTY;
    }
    return ST_OK;
}
