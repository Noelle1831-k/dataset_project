#include "app.h"

typedef struct {
    const char *name;
    const char *dim;
    long long factor;
    long long offset;
} SeedRow;

static const SeedRow SEEDS[15] = {
    {"metre", "length", 10000LL, 0LL},
    {"kilometre", "length", 10000000LL, 0LL},
    {"centimetre", "length", 100LL, 0LL},
    {"inch", "length", 2540LL, 0LL},
    {"foot", "length", 3048LL, 0LL},
    {"gram", "mass", 10000LL, 0LL},
    {"kilogram", "mass", 10000000LL, 0LL},
    {"pound", "mass", 45360LL, 0LL},
    {"litre", "volume", 10000LL, 0LL},
    {"gallon", "volume", 37850LL, 0LL},
    {"celsius", "temp", 10000LL, 0LL},
    {"fahrenheit", "temp", 5556LL, 0LL},
    {"second", "time", 10000LL, 0LL},
    {"minute", "time", 600000LL, 0LL},
    {"hour", "time", 36000000LL, 0LL},
};

void store_init(Store *store) {
    int i = 0;
    store->count = 0;
    while (i < 15 && store->count < UNIT_CAP) {
        store_insert(store, SEEDS[i].name, SEEDS[i].dim, SEEDS[i].factor,
                     SEEDS[i].offset, true);
        i += 1;
    }
}

Unit *store_get(Store *store, const char *name) {
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->units[i].name, name) == 0) {
            return &store->units[i];
        }
        i += 1;
    }
    return NULL;
}

bool store_exists(Store *store, const char *name) {
    return store_get(store, name) != NULL;
}

bool store_is_builtin(Store *store, const char *name) {
    Unit *rec = store_get(store, name);
    if (rec == NULL) {
        return false;
    }
    return rec->builtin;
}

bool store_insert(Store *store, const char *name, const char *dim, long long factor,
                  long long offset, bool builtin) {
    if (store->count >= UNIT_CAP) {
        return false;
    }
    Unit *rec = &store->units[store->count];
    strncpy(rec->name, name, TOK_LEN - 1);
    rec->name[TOK_LEN - 1] = '\0';
    strncpy(rec->dim, dim, TOK_LEN - 1);
    rec->dim[TOK_LEN - 1] = '\0';
    rec->factor = factor;
    rec->offset = offset;
    rec->builtin = builtin;
    store->count += 1;
    return true;
}

bool store_remove(Store *store, const char *name, Unit *removed) {
    int pos = -1;
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->units[i].name, name) == 0) {
            pos = i;
            break;
        }
        i += 1;
    }
    if (pos < 0) {
        return false;
    }
    if (removed != NULL) {
        *removed = store->units[pos];
    }
    int j = pos;
    while (j + 1 < store->count) {
        store->units[j] = store->units[j + 1];
        j += 1;
    }
    store->count -= 1;
    return true;
}

int store_dim_count(Store *store) {
    int total = 0;
    int d = 0;
    while (d < 5) {
        int i = 0;
        bool hit = false;
        while (i < store->count) {
            if (strcmp(store->units[i].dim, DIM_TABLE[d]) == 0) {
                hit = true;
                break;
            }
            i += 1;
        }
        if (hit) {
            total += 1;
        }
        d += 1;
    }
    return total;
}
