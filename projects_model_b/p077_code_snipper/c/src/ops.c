#include "common.h"

static void copy_changes(const Fields *source, Fields *target) {
    memset(target, 0, sizeof(*target));
    for (int index = 0; index < source->count; ++index) {
        if (strcmp(source->items[index].key, "id") != 0) {
            memcpy(&target->items[target->count], &source->items[index], sizeof(Field));
            target->count += 1;
        }
    }
}

StatusCode ops_register(Registry *registry, Journal *journal, const Fields *fields,
                        char *out, size_t cap) {
    static const char *const allowed[] = {"id", "lang", "title", "tags", "lines", "quality"};
    static const char *const required[] = {"id", "lang", "title", "tags", "lines", "quality"};
    StatusCode status = lex_reject_unknown(fields, allowed, 6);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require(fields, required, 6);
    if (status != ST_OK) {
        return status;
    }
    int64_t id = 0;
    status = lex_must_int(fields, "id", 1, MAX_ID, &id);
    if (status != ST_OK) {
        return status;
    }
    if (reg_contains(registry, id)) {
        return ST_DUP_ID;
    }
    Snippet snippet;
    status = dom_build(fields, id, &snippet);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_record(journal, id, false, NULL);
    if (status != ST_OK) {
        return status;
    }
    status = reg_insert(registry, &snippet);
    if (status != ST_OK) {
        journal->length -= 1;
        return status;
    }
    snprintf(out, cap, "REGISTERED id=%" PRId64 " quality=%d", id, snippet.quality);
    return ST_OK;
}

StatusCode ops_update(Registry *registry, Journal *journal, const Fields *fields,
                      char *out, size_t cap) {
    static const char *const required[] = {"id"};
    StatusCode status = lex_require(fields, required, 1);
    if (status != ST_OK) {
        return status;
    }
    int64_t id = 0;
    status = lex_must_int(fields, "id", 1, MAX_ID, &id);
    if (status != ST_OK) {
        return status;
    }
    const int index = reg_find(registry, id);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    const Snippet old = registry->items[index];
    Fields changes;
    copy_changes(fields, &changes);
    if (changes.count == 0) {
        return ST_BAD_ARG;
    }
    Snippet fresh;
    status = dom_apply_update(&old, &changes, &fresh);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_record(journal, id, true, &old);
    if (status != ST_OK) {
        return status;
    }
    status = reg_replace(registry, index, &fresh);
    if (status != ST_OK) {
        journal->length -= 1;
        return status;
    }
    snprintf(out, cap, "UPDATED id=%" PRId64 " quality=%d", id, fresh.quality);
    return ST_OK;
}

StatusCode ops_remove(Registry *registry, Journal *journal, const Fields *fields,
                      char *out, size_t cap) {
    static const char *const allowed[] = {"id"};
    static const char *const required[] = {"id"};
    StatusCode status = lex_reject_unknown(fields, allowed, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require(fields, required, 1);
    if (status != ST_OK) {
        return status;
    }
    int64_t id = 0;
    status = lex_must_int(fields, "id", 1, MAX_ID, &id);
    if (status != ST_OK) {
        return status;
    }
    const int index = reg_find(registry, id);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    const Snippet old = registry->items[index];
    status = jrn_record(journal, id, true, &old);
    if (status != ST_OK) {
        return status;
    }
    reg_remove(registry, id);
    snprintf(out, cap, "REMOVED id=%" PRId64, id);
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal, const Fields *fields,
                        char *out, size_t cap) {
    static const char *const allowed[] = {"steps"};
    static const char *const required[] = {"steps"};
    StatusCode status = lex_reject_unknown(fields, allowed, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require(fields, required, 1);
    if (status != ST_OK) {
        return status;
    }
    int64_t steps = 0;
    status = lex_must_int(fields, "steps", 0, JOURNAL_CAP, &steps);
    if (status != ST_OK) {
        return status;
    }
    const size_t allocation = (size_t)(steps > 0 ? steps : 1);
    Snapshot *entries = malloc(allocation * sizeof(Snapshot));
    if (entries == NULL) {
        return ST_CAPACITY;
    }
    int count = 0;
    if (!jrn_take(journal, steps, entries, &count)) {
        free(entries);
        return ST_EMPTY;
    }
    for (int index = 0; index < count; ++index) {
        reg_restore(registry, entries[index].ident, entries[index].existed, &entries[index].snippet);
    }
    free(entries);
    snprintf(out, cap, "ROLLBACK restored=%d", count);
    return ST_OK;
}
