#include "common.h"

static bool key_allowed(const char *key, const char *const *allowed, int allowed_count)
{
    int index;
    for (index = 0; index < allowed_count; index += 1) {
        if (strcmp(allowed[index], key) == 0) {
            return true;
        }
    }
    return false;
}

static StatusCode enforce_keys(const Pairs *pairs, const char *const *required,
                               int required_count, const char *const *optional,
                               int optional_count)
{
    int index;
    for (index = 0; index < pairs->count; index += 1) {
        const char *key = pairs->items[index].key;
        if (!key_allowed(key, required, required_count) &&
            !key_allowed(key, optional, optional_count)) {
            return ST_SYNTAX;
        }
    }
    if (pairs_missing(pairs, required, required_count)) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

static bool assign_text(char *target, size_t capacity, const char *source)
{
    size_t length = strlen(source);
    if (length >= capacity) {
        return false;
    }
    memcpy(target, source, length + 1);
    return true;
}

static StatusCode decode_field(const char *raw, int64_t *value)
{
    return lex_decode_int(raw, value);
}

StatusCode ops_register(Registry *registry, Journal *journal, const Pairs *pairs,
                        char *line, size_t capacity)
{
    static const char *const required[] = {"id", "kind", "name", "amount", "day", "cycle"};
    static const char *const optional[] = {"month", "status"};
    const char *entry_id;
    const char *kind;
    const char *name;
    const char *cycle;
    const char *status;
    Entry candidate;
    Entry built;
    Registry snapshot;
    StatusCode code;
    int64_t value = 0;
    code = enforce_keys(pairs, required, 6, optional, 2);
    if (code != ST_OK) {
        return code;
    }
    entry_id = pairs_get(pairs, "id");
    name = pairs_get(pairs, "name");
    kind = pairs_get(pairs, "kind");
    cycle = pairs_get(pairs, "cycle");
    if (!lex_valid_id(entry_id) || !lex_valid_name(name)) {
        return ST_SYNTAX;
    }
    if (!assign_text(candidate.id, DOM_ID_MAX + 1, entry_id) ||
        !assign_text(candidate.name, DOM_NAME_MAX + 1, name)) {
        return ST_BAD_ARG;
    }
    candidate.amount = 0;
    candidate.day = 0;
    candidate.month = 0;
    code = decode_field(pairs_get(pairs, "amount"), &value);
    if (code != ST_OK) {
        return code;
    }
    candidate.amount = value;
    code = decode_field(pairs_get(pairs, "day"), &value);
    if (code != ST_OK) {
        return code;
    }
    candidate.day = (int)value;
    if (pairs_has(pairs, "month")) {
        code = decode_field(pairs_get(pairs, "month"), &value);
        if (code != ST_OK) {
            return code;
        }
        candidate.month = (int)value;
    }
    status = pairs_get(pairs, "status");
    if (!assign_text(candidate.kind, DOM_KIND_MAX, kind) ||
        !assign_text(candidate.cycle, DOM_CYCLE_MAX, cycle) ||
        !assign_text(candidate.status, DOM_STATUS_MAX, status == NULL ? "active" : status)) {
        return ST_BAD_ARG;
    }
    code = dom_build_entry(&candidate, &built);
    if (code != ST_OK) {
        return code;
    }
    reg_snapshot(registry, &snapshot);
    code = reg_add(registry, &built);
    if (code != ST_OK) {
        return code;
    }
    code = jrn_record(journal, &snapshot, "REGISTER", entry_id);
    if (code != ST_OK) {
        return code;
    }
    snprintf(line, capacity, "OK REGISTER id=%s total=%d", entry_id, reg_count(registry));
    return ST_OK;
}

StatusCode ops_update(Registry *registry, Journal *journal, const Pairs *pairs,
                      char *line, size_t capacity)
{
    static const char *const required[] = {"id", "field", "value"};
    const char *entry_id;
    const char *field;
    const char *raw;
    const Entry *entry;
    Entry patched;
    Registry snapshot;
    StatusCode code;
    code = enforce_keys(pairs, required, 3, NULL, 0);
    if (code != ST_OK) {
        return code;
    }
    entry_id = pairs_get(pairs, "id");
    if (!lex_valid_id(entry_id)) {
        return ST_SYNTAX;
    }
    entry = reg_find(registry, entry_id);
    if (entry == NULL) {
        return ST_NOT_FOUND;
    }
    field = pairs_get(pairs, "field");
    raw = pairs_get(pairs, "value");
    code = dom_apply_patch(entry, field, raw, &patched);
    if (code != ST_OK) {
        return code;
    }
    reg_snapshot(registry, &snapshot);
    code = reg_replace(registry, &patched);
    if (code != ST_OK) {
        return code;
    }
    code = jrn_record(journal, &snapshot, "UPDATE", entry_id);
    if (code != ST_OK) {
        return code;
    }
    snprintf(line, capacity, "OK UPDATE id=%s field=%s value=%s", entry_id, field, raw);
    return ST_OK;
}

StatusCode ops_remove(Registry *registry, Journal *journal, const Pairs *pairs,
                      char *line, size_t capacity)
{
    static const char *const required[] = {"id"};
    const char *entry_id;
    Registry snapshot;
    StatusCode code = enforce_keys(pairs, required, 1, NULL, 0);
    if (code != ST_OK) {
        return code;
    }
    entry_id = pairs_get(pairs, "id");
    if (!lex_valid_id(entry_id)) {
        return ST_SYNTAX;
    }
    if (reg_find(registry, entry_id) == NULL) {
        return ST_NOT_FOUND;
    }
    reg_snapshot(registry, &snapshot);
    reg_remove(registry, entry_id);
    code = jrn_record(journal, &snapshot, "REMOVE", entry_id);
    if (code != ST_OK) {
        return code;
    }
    snprintf(line, capacity, "OK REMOVE id=%s total=%d", entry_id, reg_count(registry));
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal, const Pairs *pairs,
                        char *line, size_t capacity)
{
    static const char *const required[] = {"n"};
    Registry snapshot;
    StatusCode code;
    int64_t steps = 0;
    code = enforce_keys(pairs, required, 1, NULL, 0);
    if (code != ST_OK) {
        return code;
    }
    code = lex_decode_int(pairs_get(pairs, "n"), &steps);
    if (code != ST_OK) {
        return code;
    }
    if (steps < 1) {
        return ST_RANGE;
    }
    if (jrn_depth(journal) == 0) {
        return ST_EMPTY;
    }
    code = jrn_target(journal, steps, &snapshot);
    if (code != ST_OK) {
        return code;
    }
    reg_restore(registry, &snapshot);
    snprintf(line, capacity, "OK ROLLBACK steps=%" PRId64 " total=%d", steps,
             reg_count(registry));
    return ST_OK;
}
