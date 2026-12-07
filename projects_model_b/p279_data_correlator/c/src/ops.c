#include "common.h"

static bool record_state(Registry *registry, Journal *journal, Error *error) {
    RegSnapshot snapshot;
    reg_snapshot(registry, &snapshot);
    if (!jrn_record(journal, &snapshot)) {
        err_set(error, "HISTORY");
        return false;
    }
    return true;
}

bool ops_register(Registry *registry, Journal *journal,
                  const char *ident, const char *name, const char *group,
                  char *out, size_t cap, Error *error) {
    Series series;
    if (reg_contains(registry, ident)) {
        err_set(error, "DUP_ID");
        return false;
    }
    if (registry->count >= DC_MAX_SERIES) {
        err_set(error, "LIMIT");
        return false;
    }
    if (!dom_build_series(ident, name, group, &series, error)) {
        return false;
    }
    if (!record_state(registry, journal, error)) {
        return false;
    }
    if (!reg_add(registry, &series, error)) {
        return false;
    }
    snprintf(out, cap, "OK REGISTER id=%s n=0 rev=%" PRId64,
             ident, reg_revision(registry));
    return true;
}

bool ops_append(Registry *registry, Journal *journal,
                const char *ident, int64_t value,
                char *out, size_t cap, Error *error) {
    Series *series = reg_find(registry, ident);
    int64_t total = 0;
    int index;
    if (series == NULL) {
        err_set(error, "NOT_FOUND");
        return false;
    }
    if (series->sample_count >= DC_MAX_SAMPLES) {
        err_set(error, "LIMIT");
        return false;
    }
    if (!record_state(registry, journal, error)) {
        return false;
    }
    series->samples[series->sample_count] = value;
    series->sample_count += 1;
    reg_commit(registry);
    for (index = 0; index < series->sample_count; index += 1) {
        total += series->samples[index];
    }
    snprintf(out, cap, "OK APPEND id=%s n=%d sum=%" PRId64,
             ident, series->sample_count, total);
    return true;
}

bool ops_update(Registry *registry, Journal *journal,
                const char *ident, int64_t index, int64_t value,
                char *out, size_t cap, Error *error) {
    Series *series = reg_find(registry, ident);
    if (series == NULL) {
        err_set(error, "NOT_FOUND");
        return false;
    }
    if (index < 0 || index >= series->sample_count) {
        err_set(error, "INDEX");
        return false;
    }
    if (!record_state(registry, journal, error)) {
        return false;
    }
    series->samples[index] = value;
    reg_commit(registry);
    snprintf(out, cap, "OK UPDATE id=%s index=%" PRId64 " value=%" PRId64 " n=%d",
             ident, index, value, series->sample_count);
    return true;
}

bool ops_remove(Registry *registry, Journal *journal, const char *ident,
                char *out, size_t cap, Error *error) {
    if (!reg_contains(registry, ident)) {
        err_set(error, "NOT_FOUND");
        return false;
    }
    if (!record_state(registry, journal, error)) {
        return false;
    }
    if (!reg_remove(registry, ident, error)) {
        return false;
    }
    snprintf(out, cap, "OK REMOVE id=%s rev=%" PRId64,
             ident, reg_revision(registry));
    return true;
}

bool ops_rollback(Registry *registry, Journal *journal, int64_t requested,
                  char *out, size_t cap, Error *error) {
    int64_t applied;
    if (jrn_depth(journal) == 0) {
        err_set(error, "NO_HISTORY");
        return false;
    }
    applied = jrn_undo(journal, registry, requested);
    snprintf(out, cap,
             "OK ROLLBACK steps=%" PRId64 " applied=%" PRId64 " rev=%" PRId64,
             requested, applied, reg_revision(registry));
    return true;
}
