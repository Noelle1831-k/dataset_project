#include "app.h"

int hero_total(const Hero *hero) {
    return hero->atk + hero->dfn + hero->util;
}

void store_reset(Store *store) {
    store->count = 0;
    clear_formation(store);
}

void clear_formation(Store *store) {
    store->formationCount = 0;
    store->formationScore = 0;
    store->hasFormation = 0;
}

Hero *store_find(Store *store, const char *hid) {
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->heroes[i].hid, hid) == 0) {
            return &store->heroes[i];
        }
        i += 1;
    }
    return NULL;
}

bool store_add(Store *store, const Hero *hero) {
    if (store->count >= MAX_HEROES) {
        return false;
    }
    if (store_find(store, hero->hid) != NULL) {
        return false;
    }
    store->heroes[store->count] = *hero;
    store->count += 1;
    clear_formation(store);
    return true;
}

bool store_remove(Store *store, const char *hid) {
    int pos = -1;
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->heroes[i].hid, hid) == 0) {
            pos = i;
            break;
        }
    }
    if (pos < 0) {
        return false;
    }
    for (int i = pos; i + 1 < store->count; i += 1) {
        store->heroes[i] = store->heroes[i + 1];
    }
    store->count -= 1;
    clear_formation(store);
    return true;
}

int store_sorted(const Store *store, Hero *out) {
    int n = store->count;
    for (int i = 0; i < n; i += 1) {
        out[i] = store->heroes[i];
    }
    for (int i = 1; i < n; i += 1) {
        Hero key = out[i];
        int j = i - 1;
        while (j >= 0 && strcmp(out[j].hid, key.hid) > 0) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = key;
    }
    return n;
}

void role_counts(const Store *store, int *counts) {
    for (int r = 0; r < ROLE_COUNT; r += 1) {
        counts[r] = 0;
    }
    for (int r = 0; r < ROLE_COUNT; r += 1) {
        for (int i = 0; i < store->count; i += 1) {
            if (strcmp(store->heroes[i].role, ROLE_NAMES[r]) == 0) {
                counts[r] += 1;
            }
        }
    }
}
