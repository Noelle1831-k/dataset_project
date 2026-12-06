#include "app.h"

static int ensure_stars(Store *store, int need) {
    if (need <= store->cap) {
        return 1;
    }
    int cap = store->cap == 0 ? 8 : store->cap;
    while (cap < need) {
        cap = cap * 2;
    }
    Star *grown = (Star *)realloc(store->stars, sizeof(Star) * (size_t)cap);
    if (grown == NULL) {
        return 0;
    }
    store->stars = grown;
    store->cap = cap;
    return 1;
}

static int ensure_journal(Store *store, int need) {
    if (need <= store->jcap) {
        return 1;
    }
    int cap = store->jcap == 0 ? 8 : store->jcap;
    while (cap < need) {
        cap = cap * 2;
    }
    Action *grown = (Action *)realloc(store->journal, sizeof(Action) * (size_t)cap);
    if (grown == NULL) {
        return 0;
    }
    store->journal = grown;
    store->jcap = cap;
    return 1;
}

void store_init(Store *store) {
    store->stars = NULL;
    store->count = 0;
    store->cap = 0;
    store->journal = NULL;
    store->jcount = 0;
    store->jcap = 0;
}

void store_free(Store *store) {
    if (store->stars != NULL) {
        free(store->stars);
    }
    if (store->journal != NULL) {
        free(store->journal);
    }
    store->stars = NULL;
    store->journal = NULL;
    store->count = 0;
    store->jcount = 0;
}

int store_find(Store *store, const char *sid) {
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->stars[i].sid, sid) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

int store_add(Store *store, const Star *star) {
    if (!ensure_stars(store, store->count + 1)) {
        return -1;
    }
    store->stars[store->count] = *star;
    store->count += 1;
    return store->count - 1;
}

int store_remove(Store *store, const char *sid) {
    int index = store_find(store, sid);
    if (index < 0) {
        return 0;
    }
    int tail = index + 1;
    while (tail < store->count) {
        store->stars[tail - 1] = store->stars[tail];
        tail += 1;
    }
    store->count -= 1;
    return 1;
}

long long store_size(Store *store) {
    return (long long)store->count;
}

long long store_cons_count(Store *store, const char *cons) {
    long long total = 0;
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->stars[i].cons, cons) == 0) {
            total += 1;
        }
        i += 1;
    }
    return total;
}

int journal_push(Store *store, int kind, const Star *star, const Star *previous) {
    if (!ensure_journal(store, store->jcount + 1)) {
        return 0;
    }
    Action *action = &store->journal[store->jcount];
    action->kind = kind;
    action->star = *star;
    if (previous != NULL) {
        action->previous = *previous;
    }
    store->jcount += 1;
    return 1;
}
