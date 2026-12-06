#include "app.h"

void set_text(char *dst, size_t cap, const char *src) {
    if (cap == 0) {
        return;
    }
    size_t len = strlen(src);
    if (len >= cap) {
        len = cap - 1;
    }
    memcpy(dst, src, len);
    dst[len] = '\0';
}

static int compare_sid(const void *left, const void *right) {
    const Session *a = (const Session *)left;
    const Session *b = (const Session *)right;
    return strcmp(a->sid, b->sid);
}

static int compare_int(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

void store_init(Store *store) {
    store->count = 0;
}

int store_has(const Store *store, const char *sid) {
    for (int i = 0; i < store->count; ++i) {
        if (strcmp(store->items[i].sid, sid) == 0) {
            return 1;
        }
    }
    return 0;
}

Session *store_get(Store *store, const char *sid) {
    for (int i = 0; i < store->count; ++i) {
        if (strcmp(store->items[i].sid, sid) == 0) {
            return &store->items[i];
        }
    }
    return NULL;
}

int store_put(Store *store, const Session *session) {
    Session *slot = store_get(store, session->sid);
    if (slot != NULL) {
        *slot = *session;
        return 1;
    }
    if (store->count >= MAX_SESSIONS) {
        return 0;
    }
    store->items[store->count] = *session;
    store->count += 1;
    return 1;
}

void store_drop(Store *store, const char *sid) {
    for (int i = 0; i < store->count; ++i) {
        if (strcmp(store->items[i].sid, sid) == 0) {
            for (int j = i; j + 1 < store->count; ++j) {
                store->items[j] = store->items[j + 1];
            }
            store->count -= 1;
            return;
        }
    }
}

int store_count(const Store *store) {
    return store->count;
}

int store_ordered(const Store *store, Session *out) {
    for (int i = 0; i < store->count; ++i) {
        out[i] = store->items[i];
    }
    qsort(out, (size_t)store->count, sizeof(Session), compare_sid);
    return store->count;
}

int store_for_skill(const Store *store, const char *skill, Session *out) {
    int found = 0;
    for (int i = 0; i < store->count; ++i) {
        if (strcmp(store->items[i].skill, skill) == 0) {
            out[found] = store->items[i];
            found += 1;
        }
    }
    return found;
}

int store_target_total(const Store *store) {
    int total = 0;
    for (int i = 0; i < store->count; ++i) {
        total += store->items[i].minutes;
    }
    return total;
}

int store_logged_total(const Store *store) {
    int total = 0;
    for (int i = 0; i < store->count; ++i) {
        total += store->items[i].logged;
    }
    return total;
}

int store_priority_total(const Store *store) {
    int total = 0;
    for (int i = 0; i < store->count; ++i) {
        total += store->items[i].priority;
    }
    return total;
}

int store_histogram(const Store *store, int *out) {
    for (int i = 0; i < store->count; ++i) {
        out[i] = store->items[i].minutes;
    }
    qsort(out, (size_t)store->count, sizeof(int), compare_int);
    return store->count;
}

void out_init(Out *out) {
    out->count = 0;
}

void out_add(Out *out, const char *text) {
    if (out->count >= MAX_OUT_LINES) {
        return;
    }
    set_text(out->lines[out->count], MAX_LINE_LEN, text);
    out->count += 1;
}
