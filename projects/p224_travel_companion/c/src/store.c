#include "app.h"

int store_find(Store *st, const char *id) {
    int i = 0;
    for (i = 0; i < st->count; i += 1) {
        if (strcmp(st->routes[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

Leg *store_need(Store *st, const char *id) {
    int idx = store_find(st, id);
    if (idx < 0) {
        app_error_code("NOENT");
        return NULL;
    }
    return &st->routes[idx];
}

int store_insert(Store *st, const Leg *leg) {
    Leg copy = *leg;
    int pos = 0;
    int i = 0;
    if (st->count >= MAX_ROUTES) {
        return app_error_code("CAP");
    }
    if (copy.seq < 0) {
        st->sequence += 1;
        copy.seq = st->sequence;
    }
    while (pos < st->count && strcmp(st->routes[pos].id, copy.id) < 0) {
        pos += 1;
    }
    for (i = st->count; i > pos; i -= 1) {
        st->routes[i] = st->routes[i - 1];
    }
    st->routes[pos] = copy;
    st->count += 1;
    return 1;
}

int store_remove(Store *st, const char *id) {
    int idx = store_find(st, id);
    int i = 0;
    if (idx < 0) {
        return app_error_code("NOENT");
    }
    for (i = idx; i + 1 < st->count; i += 1) {
        st->routes[i] = st->routes[i + 1];
    }
    st->count -= 1;
    return 1;
}

void store_record(Store *st, const HistoryEntry *entry) {
    int i = 0;
    if (st->hist_count >= HISTORY_LIMIT) {
        for (i = 0; i + 1 < st->hist_count; i += 1) {
            st->history[i] = st->history[i + 1];
        }
        st->hist_count = HISTORY_LIMIT - 1;
    }
    st->history[st->hist_count] = *entry;
    st->hist_count += 1;
}

int store_count(Store *st) {
    return st->count;
}
