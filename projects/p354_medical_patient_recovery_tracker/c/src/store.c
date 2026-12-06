#include "app.h"

void store_init(Store *store) {
    store->items = NULL;
    store->count = 0;
    store->cap = 0;
}

void store_free(Store *store) {
    if (store->items != NULL) {
        free(store->items);
    }
    store->items = NULL;
    store->count = 0;
    store->cap = 0;
}

static int store_reserve(Store *store, int needed) {
    if (store->cap >= needed) {
        return 1;
    }
    int cap = store->cap > 0 ? store->cap : 4;
    while (cap < needed) {
        cap = cap * 2;
    }
    Patient *grown = (Patient *)realloc(store->items, (size_t)cap * sizeof(Patient));
    if (grown == NULL) {
        return 0;
    }
    store->items = grown;
    store->cap = cap;
    return 1;
}

long long score_of(const Patient *record) {
    long long total = record->adh * 4 + record->phy * 3 + record->fol * 3;
    return total / 10;
}

char tier_of(long long score) {
    if (score >= 9000) {
        return 'A';
    }
    if (score >= 7500) {
        return 'B';
    }
    if (score >= 6000) {
        return 'C';
    }
    return 'D';
}

long long field_value(const Patient *record, const char *field) {
    if (strcmp(field, "score") == 0) {
        return score_of(record);
    }
    if (strcmp(field, "age") == 0) {
        return record->age;
    }
    if (strcmp(field, "adh") == 0) {
        return record->adh;
    }
    if (strcmp(field, "phy") == 0) {
        return record->phy;
    }
    return record->fol;
}

int store_has(Store *store, const char *pid) {
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->items[i].id, pid) == 0) {
            return 1;
        }
        i += 1;
    }
    return 0;
}

Patient *store_get(Store *store, const char *pid) {
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->items[i].id, pid) == 0) {
            return &store->items[i];
        }
        i += 1;
    }
    return NULL;
}

void store_sort_ids(Store *store) {
    int i = 1;
    while (i < store->count) {
        Patient key = store->items[i];
        int j = i - 1;
        while (j >= 0 && strcmp(store->items[j].id, key.id) > 0) {
            store->items[j + 1] = store->items[j];
            j -= 1;
        }
        store->items[j + 1] = key;
        i += 1;
    }
}

int store_insert(Store *store, const Patient *record) {
    if (store_has(store, record->id)) {
        return 0;
    }
    if (!store_reserve(store, store->count + 1)) {
        return 0;
    }
    store->items[store->count] = *record;
    store->count += 1;
    store_sort_ids(store);
    return 1;
}

int store_remove(Store *store, const char *pid, Patient *out) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->items[index].id, pid) == 0) {
            break;
        }
        index += 1;
    }
    if (index >= store->count) {
        return 0;
    }
    if (out != NULL) {
        *out = store->items[index];
    }
    int tail = store->count - index - 1;
    if (tail > 0) {
        memmove(&store->items[index], &store->items[index + 1],
                (size_t)tail * sizeof(Patient));
    }
    store->count -= 1;
    return 1;
}

Patient *store_records(Store *store) {
    return store->items;
}

int store_filter_plan(Store *store, const char *plan, Patient *out, int cap) {
    int picked = 0;
    int i = 0;
    while (i < store->count && picked < cap) {
        if (strcmp(plan, "*") == 0 || strcmp(store->items[i].plan, plan) == 0) {
            out[picked] = store->items[i];
            picked += 1;
        }
        i += 1;
    }
    return picked;
}
