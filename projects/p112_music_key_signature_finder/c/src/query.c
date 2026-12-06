#include "app.h"

Session **collect_sessions(const Store *store, int *count_out) {
    Session **ordered;
    int index;
    *count_out = store->count;
    if (store->count == 0) {
        return NULL;
    }
    ordered = (Session **)malloc((size_t)store->count * sizeof(Session *));
    if (ordered == NULL) {
        *count_out = 0;
        return NULL;
    }
    for (index = 0; index < store->count; index += 1) {
        ordered[index] = store->items[index];
    }
    return ordered;
}

Session *query_lookup(Store *store, int ident) {
    if (ident <= 0) {
        return NULL;
    }
    return store_get(store, ident);
}

int note_count(const Session *session) {
    if (session == NULL) {
        return 0;
    }
    return session->length;
}

int distinct_count(const int *notes, int length) {
    bool seen[12];
    int total = 0;
    int index;
    for (index = 0; index < 12; index += 1) {
        seen[index] = false;
    }
    if (length == 0) {
        return 0;
    }
    for (index = 0; index < length; index += 1) {
        int pitch = notes[index];
        if (pitch < 0 || pitch > 11) {
            continue;
        }
        if (!seen[pitch]) {
            seen[pitch] = true;
            total += 1;
        }
    }
    return total;
}

int occurrences(const int *notes, int length, int pitch) {
    int total = 0;
    int index;
    for (index = 0; index < length; index += 1) {
        if (notes[index] == pitch) {
            total += 1;
        }
    }
    return total;
}
