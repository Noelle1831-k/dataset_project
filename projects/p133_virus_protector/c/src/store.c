#include "app.h"

void store_init(Store *store) {
    store->count = 0;
}

bool store_contains(const Store *store, const char *ident) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->records[i].ident, ident) == 0) {
            return true;
        }
    }
    return false;
}

Threat *store_find(Store *store, const char *ident) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->records[i].ident, ident) == 0) {
            return &store->records[i];
        }
    }
    return NULL;
}

Threat *store_add(Store *store, const char *ident, const char *name, int severity, long long size) {
    if (store->count >= MAX_THREATS) {
        return NULL;
    }
    Threat *threat = &store->records[store->count];
    strncpy(threat->ident, ident, sizeof(threat->ident) - 1);
    threat->ident[sizeof(threat->ident) - 1] = '\0';
    strncpy(threat->name, name, sizeof(threat->name) - 1);
    threat->name[sizeof(threat->name) - 1] = '\0';
    threat->severity = severity;
    threat->size = size;
    threat->status = STATUS_DETECTED;
    store->count += 1;
    return threat;
}

void store_drop(Store *store, const char *ident) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->records[i].ident, ident) == 0) {
            int moving = store->count - i - 1;
            if (moving > 0) {
                memmove(&store->records[i], &store->records[i + 1],
                        sizeof(Threat) * (size_t)moving);
            }
            store->count -= 1;
            return;
        }
    }
}

void store_restore(Store *store, const Threat *threat) {
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->records[i].ident, threat->ident) == 0) {
            store->records[i] = *threat;
            return;
        }
    }
    if (store->count < MAX_THREATS) {
        store->records[store->count] = *threat;
        store->count += 1;
    }
}

int store_total(const Store *store) {
    return store->count;
}
