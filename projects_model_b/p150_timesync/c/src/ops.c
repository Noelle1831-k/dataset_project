#include "common.h"

static bool parse_range(const char *text, int low, int high, int *out) {
    int64_t value = 0;
    if (!lex_parse_int64(text, &value) || value < low || value > high) {
        return false;
    }
    *out = (int)value;
    return true;
}

StatusCode ops_register(Registry *reg, Journal *journal, const TokenList *tokens,
                        char *line, size_t cap) {
    if (tokens->count != 6) {
        return ST_SYNTAX;
    }
    char id[ID_CAP];
    if (!lex_canonical_id(tokens->items[1], id, sizeof(id)) ||
        !lex_valid_title(tokens->items[2])) {
        return ST_BAD_ARG;
    }
    int priority = 0, duration = 0, start = 0;
    if (!parse_range(tokens->items[3], MIN_PRIORITY, MAX_PRIORITY, &priority) ||
        !parse_range(tokens->items[4], MIN_DURATION, MAX_DURATION, &duration) ||
        !parse_range(tokens->items[5], 0, DAY_MINUTES - 1, &start)) {
        return ST_BAD_ARG;
    }
    Task task;
    if (!dom_make_task(id, tokens->items[2], priority, duration, start, &task)) {
        return ST_BAD_ARG;
    }
    if (reg_find(reg, id) != NULL) {
        return ST_EXISTS;
    }
    if (!jrn_capture(journal, reg)) {
        return ST_INTERNAL;
    }
    reg_add(reg, &task);
    snprintf(line, cap, "OK REGISTER %s", id);
    return ST_OK;
}

StatusCode ops_update(Registry *reg, Journal *journal, const TokenList *tokens,
                      char *line, size_t cap) {
    if (tokens->count < 3) {
        return ST_SYNTAX;
    }
    char id[ID_CAP];
    if (!lex_canonical_id(tokens->items[1], id, sizeof(id))) {
        return ST_BAD_ARG;
    }
    Task *task = reg_find(reg, id);
    if (task == NULL) {
        return ST_NOT_FOUND;
    }
    Task pending = *task;
    for (size_t index = 2; index < tokens->count; ++index) {
        char key[32], value[TOKEN_LEN];
        if (!lex_split_pair(tokens->items[index], key, sizeof(key),
                            value, sizeof(value))) {
            return ST_BAD_ARG;
        }
        if (strcmp(key, "title") == 0) {
            if (!lex_valid_title(value)) return ST_BAD_ARG;
            snprintf(pending.title, sizeof(pending.title), "%s", value);
        } else if (strcmp(key, "priority") == 0) {
            if (!parse_range(value, MIN_PRIORITY, MAX_PRIORITY,
                             &pending.priority)) return ST_BAD_ARG;
        } else if (strcmp(key, "duration") == 0) {
            if (!parse_range(value, MIN_DURATION, MAX_DURATION,
                             &pending.duration)) return ST_BAD_ARG;
        } else if (strcmp(key, "start") == 0) {
            if (!parse_range(value, 0, DAY_MINUTES - 1,
                             &pending.start)) return ST_BAD_ARG;
        } else if (strcmp(key, "progress") == 0) {
            if (!parse_range(value, 0, 100, &pending.progress)) return ST_BAD_ARG;
        } else if (strcmp(key, "status") == 0) {
            if (!dom_parse_status(value, &pending.status)) return ST_BAD_ARG;
        } else {
            return ST_BAD_ARG;
        }
    }
    if (!dom_valid_slot(pending.duration, pending.start)) {
        return ST_BAD_ARG;
    }
    if (pending.status == 1) {
        pending.progress = 100;
    }
    if (!jrn_capture(journal, reg)) {
        return ST_INTERNAL;
    }
    *task = pending;
    snprintf(line, cap, "OK UPDATE %s", id);
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *journal, const TokenList *tokens,
                      char *line, size_t cap) {
    if (tokens->count != 2) {
        return ST_SYNTAX;
    }
    char id[ID_CAP];
    if (!lex_canonical_id(tokens->items[1], id, sizeof(id))) {
        return ST_BAD_ARG;
    }
    if (reg_find(reg, id) == NULL) {
        return ST_NOT_FOUND;
    }
    if (!jrn_capture(journal, reg)) {
        return ST_INTERNAL;
    }
    reg_remove(reg, id);
    snprintf(line, cap, "OK REMOVE %s", id);
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *journal, const TokenList *tokens,
                        char *line, size_t cap) {
    if (tokens->count != 2) {
        return ST_SYNTAX;
    }
    int64_t count = 0;
    if (!lex_parse_int64(tokens->items[1], &count) || count < 0) {
        return ST_BAD_ARG;
    }
    if (count > (int64_t)jrn_size(journal)) {
        return ST_RANGE;
    }
    jrn_rollback(journal, reg, count);
    snprintf(line, cap, "OK ROLLBACK n=%" PRId64, count);
    return ST_OK;
}
