#include "app.h"

static Outcome fail_outcome(const char *code) {
    Outcome outcome;
    outcome.ok = false;
    strncpy(outcome.payload, code, MAX_ID_LEN);
    outcome.payload[MAX_ID_LEN] = '\0';
    return outcome;
}

static Outcome success_outcome(const char *pid) {
    Outcome outcome;
    outcome.ok = true;
    strncpy(outcome.payload, pid, MAX_ID_LEN);
    outcome.payload[MAX_ID_LEN] = '\0';
    return outcome;
}

static void build_entry(HistoryEntry *entry, const char *kind, const char *pid,
                        const char *metric, long long old_value, long long value) {
    memset(entry, 0, sizeof(HistoryEntry));
    strncpy(entry->kind, kind, 7);
    strncpy(entry->id, pid, MAX_ID_LEN);
    if (metric != NULL) {
        strncpy(entry->metric, metric, MAX_METRIC_LEN);
    }
    entry->old_value = old_value;
    entry->value = value;
}

Outcome apply_add(Store *store, History *hist, const char *pid, const char *metric,
                  const char *value_token) {
    if (!valid_ident(pid, MAX_ID_LEN) || !valid_ident(metric, MAX_METRIC_LEN)) {
        return fail_outcome("ERR ID");
    }
    long long value = 0;
    if (!parse_integer(value_token, &value) || !in_value_range(value)) {
        return fail_outcome("ERR ARG");
    }
    if (store_lookup(store, pid) != NULL) {
        return fail_outcome("ERR DUP");
    }
    if (!store_insert(store, pid, metric, value)) {
        return fail_outcome("ERR CAP");
    }
    HistoryEntry entry;
    build_entry(&entry, "ADD", pid, NULL, 0, 0);
    history_record(hist, &entry);
    return success_outcome(pid);
}

Outcome apply_upd(Store *store, History *hist, const char *pid, const char *value_token) {
    if (!valid_ident(pid, MAX_ID_LEN)) {
        return fail_outcome("ERR ID");
    }
    long long value = 0;
    if (!parse_integer(value_token, &value) || !in_value_range(value)) {
        return fail_outcome("ERR ARG");
    }
    if (store_lookup(store, pid) == NULL) {
        return fail_outcome("ERR NOTFOUND");
    }
    long long old_value = 0;
    store_overwrite(store, pid, value, &old_value);
    HistoryEntry entry;
    build_entry(&entry, "UPD", pid, NULL, old_value, value);
    history_record(hist, &entry);
    return success_outcome(pid);
}

Outcome apply_del(Store *store, History *hist, const char *pid) {
    if (!valid_ident(pid, MAX_ID_LEN)) {
        return fail_outcome("ERR ID");
    }
    const Point *item = store_lookup(store, pid);
    if (item == NULL) {
        return fail_outcome("ERR NOTFOUND");
    }
    Point removed;
    store_remove(store, pid, &removed);
    HistoryEntry entry;
    build_entry(&entry, "DEL", pid, removed.metric, 0, removed.value);
    history_record(hist, &entry);
    return success_outcome(pid);
}
