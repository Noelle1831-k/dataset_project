#include "app.h"

static Session *session_new(int ident, const int *notes, int length) {
    Session *session = (Session *)malloc(sizeof(Session));
    if (session == NULL) {
        return NULL;
    }
    session->ident = ident;
    session->length = length;
    session->notes = NULL;
    if (length > 0) {
        session->notes = (int *)malloc((size_t)length * sizeof(int));
        if (session->notes == NULL) {
            free(session);
            return NULL;
        }
        memcpy(session->notes, notes, (size_t)length * sizeof(int));
    }
    return session;
}

void store_init(Store *store) {
    store->items = NULL;
    store->count = 0;
    store->capacity = 0;
}

void store_free(Store *store) {
    int index;
    for (index = 0; index < store->count; index += 1) {
        free(store->items[index]->notes);
        free(store->items[index]);
    }
    free(store->items);
    store_init(store);
}

int store_count(const Store *store) {
    return store->count;
}

int store_has(const Store *store, int ident) {
    int index;
    for (index = 0; index < store->count; index += 1) {
        if (store->items[index]->ident == ident) {
            return 1;
        }
    }
    return 0;
}

Session *store_get(Store *store, int ident) {
    int index;
    for (index = 0; index < store->count; index += 1) {
        if (store->items[index]->ident == ident) {
            return store->items[index];
        }
    }
    return NULL;
}

static int store_reserve(Store *store, int needed) {
    int capacity;
    Session **grown;
    if (needed <= store->capacity) {
        return 1;
    }
    capacity = store->capacity == 0 ? 4 : store->capacity;
    while (capacity < needed) {
        capacity *= 2;
    }
    grown = (Session **)realloc(store->items, (size_t)capacity * sizeof(Session *));
    if (grown == NULL) {
        return 0;
    }
    store->items = grown;
    store->capacity = capacity;
    return 1;
}

int store_insert(Store *store, int ident, const int *notes, int length) {
    Session *session;
    if (store_has(store, ident)) {
        return 0;
    }
    if (!store_reserve(store, store->count + 1)) {
        return 0;
    }
    session = session_new(ident, notes, length);
    if (session == NULL) {
        return 0;
    }
    store->items[store->count] = session;
    store->count += 1;
    return 1;
}

int store_update(Store *store, int ident, const int *notes, int length) {
    Session *session = store_get(store, ident);
    int *replacement = NULL;
    if (session == NULL) {
        return 0;
    }
    if (length > 0) {
        replacement = (int *)malloc((size_t)length * sizeof(int));
        if (replacement == NULL) {
            return 0;
        }
        memcpy(replacement, notes, (size_t)length * sizeof(int));
    }
    free(session->notes);
    session->notes = replacement;
    session->length = length;
    return 1;
}

int store_remove(Store *store, int ident, int *out_notes, int *out_length) {
    int index;
    int found = -1;
    int shift;
    Session *session;
    for (index = 0; index < store->count; index += 1) {
        if (store->items[index]->ident == ident) {
            found = index;
            break;
        }
    }
    if (found < 0) {
        return 0;
    }
    session = store->items[found];
    *out_length = session->length;
    if (session->length > 0) {
        memcpy(out_notes, session->notes, (size_t)session->length * sizeof(int));
    }
    free(session->notes);
    free(session);
    for (shift = found; shift + 1 < store->count; shift += 1) {
        store->items[shift] = store->items[shift + 1];
    }
    store->count -= 1;
    return 1;
}

void store_clear(Store *store) {
    store_free(store);
}
