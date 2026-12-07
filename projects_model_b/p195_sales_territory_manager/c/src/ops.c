#include "common.h"

static void copy_territory(Territory *target, const Territory *source) {
    *target = *source;
    target->used = true;
}

StatusCode ops_register(Registry *reg, const char *rep_id, const char *name,
                        const char *region, const char *quota_text,
                        char *out, size_t cap) {
    int64_t quota = 0;
    if (!lex_parse_uint(quota_text, &quota)) {
        return ST_BAD_ARG;
    }
    Representative rep;
    if (!dom_make_rep(rep_id, name, region, quota, &rep)) {
        return ST_BAD_ARG;
    }
    if (!reg_add_rep(reg, &rep)) {
        return ST_DUPLICATE;
    }
    snprintf(out, cap, "OK REGISTERED %s %s %" PRId64,
             rep.rep_id, rep.region, rep.quota);
    return ST_OK;
}

StatusCode ops_assign(Registry *reg, Journal *journal, const char *territory_id,
                      const char *rep_id, const char *region,
                      const char *potential_text, const char *target_text,
                      char *out, size_t cap) {
    int64_t potential = 0;
    int64_t target = 0;
    if (!lex_parse_uint(potential_text, &potential) ||
        !lex_parse_uint(target_text, &target) || target < 1) {
        return ST_BAD_ARG;
    }
    if (reg_find_rep(reg, rep_id) == NULL) {
        return ST_NOT_FOUND;
    }
    Territory *current = reg_find_territory(reg, territory_id);
    int64_t actual = current == NULL ? 0 : current->actual;
    Territory territory;
    if (!dom_make_territory(territory_id, rep_id, region, potential, target,
                            actual, &territory)) {
        return ST_BAD_ARG;
    }
    bool updating = current != NULL;
    Territory before;
    memset(&before, 0, sizeof(before));
    if (updating) {
        copy_territory(&before, current);
    }
    if (!jrn_record(journal, updating ? "update" : "create", territory_id,
                    updating ? &before : NULL)) {
        return ST_CAPACITY;
    }
    if (!reg_put_territory(reg, &territory)) {
        return ST_CAPACITY;
    }
    snprintf(out, cap, "OK %s %s %s %s %" PRId64 " %" PRId64 " %" PRId64,
             updating ? "REASSIGNED" : "ASSIGNED", territory_id, territory.rep_id,
             territory.region, potential, target, actual);
    return ST_OK;
}

StatusCode ops_update(Registry *reg, Journal *journal, const char *territory_id,
                      const Change *changes, int count, char *out, size_t cap) {
    Territory *current = reg_find_territory(reg, territory_id);
    if (current == NULL) {
        return ST_NOT_FOUND;
    }
    Territory candidate;
    copy_territory(&candidate, current);
    for (int index = 0; index < count; index++) {
        const char *key = changes[index].key;
        const char *value = changes[index].value;
        if (strcmp(key, "region") == 0) {
            char region[9];
            if (!lex_normalize_region(value, region, sizeof(region))) {
                return ST_BAD_ARG;
            }
            snprintf(candidate.region, sizeof(candidate.region), "%s", region);
        } else if (strcmp(key, "rep") == 0) {
            if (reg_find_rep(reg, value) == NULL) {
                return ST_NOT_FOUND;
            }
            snprintf(candidate.rep_id, sizeof(candidate.rep_id), "%s", value);
        } else if (strcmp(key, "potential") == 0 || strcmp(key, "target") == 0 ||
                   strcmp(key, "actual") == 0) {
            int64_t number = 0;
            if (!lex_parse_uint(value, &number) ||
                (strcmp(key, "target") == 0 && number < 1)) {
                return ST_BAD_ARG;
            }
            if (strcmp(key, "potential") == 0) {
                candidate.potential = number;
            } else if (strcmp(key, "target") == 0) {
                candidate.target = number;
            } else {
                candidate.actual = number;
            }
        } else if (strcmp(key, "status") == 0) {
            const char *allowed[] = {"active", "inactive"};
            char status[9];
            if (!lex_parse_enum(value, allowed, 2, status, sizeof(status))) {
                return ST_BAD_ARG;
            }
            snprintf(candidate.status, sizeof(candidate.status), "%s", status);
        } else {
            return ST_BAD_ARG;
        }
    }
    if (!jrn_record(journal, "update", territory_id, current)) {
        return ST_CAPACITY;
    }
    if (!reg_put_territory(reg, &candidate)) {
        return ST_CAPACITY;
    }
    snprintf(out, cap,
             "OK UPDATED %s %s %s %" PRId64 " %" PRId64 " %" PRId64 " %s",
             candidate.territory_id, candidate.rep_id, candidate.region,
             candidate.potential, candidate.target, candidate.actual,
             candidate.status);
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *journal, const char *territory_id,
                      char *out, size_t cap) {
    Territory *current = reg_find_territory(reg, territory_id);
    if (current == NULL) {
        return ST_NOT_FOUND;
    }
    Territory before;
    copy_territory(&before, current);
    if (!jrn_record(journal, "delete", territory_id, &before)) {
        return ST_CAPACITY;
    }
    reg_remove_territory(reg, territory_id);
    snprintf(out, cap, "OK REMOVED %s", territory_id);
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *journal, int64_t steps,
                        char *out, size_t cap) {
    if (steps < 0 || (size_t)steps > jrn_available(journal)) {
        return ST_EMPTY;
    }
    for (int64_t index = 0; index < steps; index++) {
        JournalEntry entry;
        if (!jrn_pop(journal, &entry)) {
            break;
        }
        if (strcmp(entry.kind, "create") == 0) {
            reg_remove_territory(reg, entry.territory_id);
        } else if (entry.has_before) {
            reg_put_territory(reg, &entry.before);
        }
    }
    snprintf(out, cap, "OK ROLLBACK %" PRId64 " %zu", steps, jrn_available(journal));
    return ST_OK;
}
