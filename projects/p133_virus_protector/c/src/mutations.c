#include "app.h"

void mutations_init(Mutations *mutations, Store *store, History *history) {
    mutations->store = store;
    mutations->history = history;
}

void mutations_scan(Mutations *mutations, const char *ident, const char *name, int severity,
                    long long size, char *out, size_t capacity) {
    if (store_contains(mutations->store, ident)) {
        snprintf(out, capacity, "ERR EXISTS");
        return;
    }
    store_add(mutations->store, ident, name, severity, size);
    history_record_create(mutations->history, ident);
    snprintf(out, capacity, "OK SCAN %s", ident);
}

void mutations_update(Mutations *mutations, const char *ident, int severity, long long size,
                      char *out, size_t capacity) {
    Threat *threat = store_find(mutations->store, ident);
    if (threat == NULL) {
        snprintf(out, capacity, "ERR NOT_FOUND");
        return;
    }
    if (threat->status == STATUS_REMOVED) {
        snprintf(out, capacity, "ERR TRANSITION");
        return;
    }
    history_record_change(mutations->history, threat);
    threat->severity = severity;
    threat->size = size;
    snprintf(out, capacity, "OK UPDATE %s %d %lld", ident, severity, size);
}

void mutations_isolate(Mutations *mutations, const char *ident, char *out, size_t capacity) {
    Threat *threat = store_find(mutations->store, ident);
    if (threat == NULL) {
        snprintf(out, capacity, "ERR NOT_FOUND");
        return;
    }
    if (threat->status != STATUS_DETECTED) {
        snprintf(out, capacity, "ERR TRANSITION");
        return;
    }
    history_record_change(mutations->history, threat);
    threat->status = STATUS_QUARANTINED;
    snprintf(out, capacity, "OK ISOLATE %s", ident);
}

void mutations_purge(Mutations *mutations, const char *ident, char *out, size_t capacity) {
    Threat *threat = store_find(mutations->store, ident);
    if (threat == NULL) {
        snprintf(out, capacity, "ERR NOT_FOUND");
        return;
    }
    if (threat->status == STATUS_REMOVED) {
        snprintf(out, capacity, "ERR TRANSITION");
        return;
    }
    history_record_change(mutations->history, threat);
    threat->status = STATUS_REMOVED;
    snprintf(out, capacity, "OK PURGE %s", ident);
}

void mutations_undo(Mutations *mutations, int count, char *out, size_t capacity) {
    if (!history_can_undo(mutations->history, count)) {
        snprintf(out, capacity, "ERR UNDO_RANGE");
        return;
    }
    history_undo(mutations->history, mutations->store, count);
    snprintf(out, capacity, "OK UNDO %d", count);
}
