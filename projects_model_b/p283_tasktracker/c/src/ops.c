#include "common.h"

static void set_out(char *out, size_t out_size, const char *prefix,
                    const char *value) {
    snprintf(out, out_size, "%s%s", prefix, value);
}

static bool conflict(const Registry *registry, const Task *candidate,
                     const char *ignored) {
    size_t index;
    for (index = 0; index < registry->len; ++index) {
        const Task *other = &registry->items[index];
        if (ignored != NULL && strcmp(other->id, ignored) == 0) {
            continue;
        }
        if (dom_overlap(candidate, other)) {
            return true;
        }
    }
    return false;
}

StatusCode ops_register(Ops *ops, char *words[], size_t count, char *out,
                        size_t out_size) {
    const char *id;
    const char *title;
    int64_t priority = 0;
    int64_t duration = 0;
    int64_t start = 0;
    StatusCode status;
    Task task;
    if (count != 5) {
        return ST_BAD_ARG;
    }
    id = words[0];
    title = words[1];
    status = lex_parse_uint(words[2], MIN_PRIORITY, MAX_PRIORITY, &priority);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_uint(words[3], MIN_DURATION, MAX_DURATION, &duration);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_uint(words[4], MIN_START, MAX_MINUTE, &start);
    if (status != ST_OK) {
        return status;
    }
    if (!dom_valid_atom(id, 16) || !dom_valid_atom(title, 24)) {
        return ST_BAD_ARG;
    }
    if (start + duration > MAX_MINUTE) {
        return ST_BAD_RANGE;
    }
    dom_make_task(&task, id, title, priority, duration, start);
    if (reg_get(ops->registry, id) != NULL) {
        return ST_DUPLICATE;
    }
    if (conflict(ops->registry, &task, NULL)) {
        return ST_CONFLICT;
    }
    jrn_push(ops->journal, ops->registry);
    reg_add(ops->registry, &task);
    set_out(out, out_size, "OK REGISTERED ", id);
    return ST_OK;
}

static bool seen_key(char *seen[], size_t seen_count, const char *key) {
    size_t index;
    for (index = 0; index < seen_count; ++index) {
        if (strcmp(seen[index], key) == 0) {
            return true;
        }
    }
    return false;
}

StatusCode ops_update(Ops *ops, const char *id, char *pairs[], size_t count,
                      char *out, size_t out_size) {
    Task *current;
    Task candidate;
    char *seen[TOKEN_LIMIT];
    size_t seen_count = 0;
    size_t index;
    if (count == 0) {
        return ST_BAD_ARG;
    }
    current = reg_get(ops->registry, id);
    if (current == NULL) {
        return ST_NOT_FOUND;
    }
    candidate = *current;
    for (index = 0; index < count; ++index) {
        char *key;
        char *raw;
        int64_t value = 0;
        StatusCode status;
        if (!lex_parse_pair(pairs[index], &key, &raw)) {
            return ST_BAD_ARG;
        }
        if (seen_key(seen, seen_count, key)) {
            return ST_BAD_ARG;
        }
        seen[seen_count++] = key;
        if (strcmp(key, "progress") == 0) {
            status = lex_parse_uint(raw, MIN_PROGRESS, MAX_PROGRESS, &value);
            if (status == ST_OK) {
                candidate.progress = value;
            }
        } else if (strcmp(key, "priority") == 0) {
            status = lex_parse_uint(raw, MIN_PRIORITY, MAX_PRIORITY, &value);
            if (status == ST_OK) {
                candidate.priority = value;
            }
        } else if (strcmp(key, "duration") == 0) {
            status = lex_parse_uint(raw, MIN_DURATION, MAX_DURATION, &value);
            if (status == ST_OK) {
                candidate.duration = value;
            }
        } else if (strcmp(key, "start") == 0) {
            status = lex_parse_uint(raw, MIN_START, MAX_MINUTE, &value);
            if (status == ST_OK) {
                candidate.start = value;
            }
        } else {
            return ST_BAD_FIELD;
        }
        if (status != ST_OK) {
            return status;
        }
    }
    if (dom_validate(&candidate) != ST_OK) {
        return dom_validate(&candidate);
    }
    if (conflict(ops->registry, &candidate, id)) {
        return ST_CONFLICT;
    }
    jrn_push(ops->journal, ops->registry);
    reg_replace(ops->registry, &candidate);
    set_out(out, out_size, "OK UPDATED ", id);
    return ST_OK;
}

StatusCode ops_remove(Ops *ops, const char *id, char *out, size_t out_size) {
    if (!reg_valid_ident(id)) {
        return ST_BAD_ARG;
    }
    if (reg_get(ops->registry, id) == NULL) {
        return ST_NOT_FOUND;
    }
    jrn_push(ops->journal, ops->registry);
    reg_remove(ops->registry, id);
    set_out(out, out_size, "OK REMOVED ", id);
    return ST_OK;
}

StatusCode ops_rollback(Ops *ops, int64_t amount, char *out, size_t out_size) {
    Snapshot state = {NULL, 0};
    if (amount < 1 || amount > 1000) {
        return ST_BAD_RANGE;
    }
    if (!jrn_rollback(ops->journal, amount, &state)) {
        return ST_EMPTY;
    }
    reg_restore(ops->registry, &state);
    snap_free(&state);
    snprintf(out, out_size, "OK ROLLEDBACK %" PRId64, amount);
    return ST_OK;
}
