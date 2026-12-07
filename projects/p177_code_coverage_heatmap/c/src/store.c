#include "app.h"

Record *store_find(Store *store, const char *file_id) {
    for (int i = 0; i < store->count; ++i) {
        if (strcmp(store->items[i].file_id, file_id) == 0) {
            return &store->items[i];
        }
    }
    return NULL;
}

int store_insert(Store *store, const Record *rec) {
    if (store->count >= MAX_FILES) {
        return 0;
    }
    if (store_find(store, rec->file_id) != NULL) {
        return 0;
    }
    store->items[store->count] = *rec;
    store->count += 1;
    return 1;
}

int store_remove(Store *store, const char *file_id, Record *out) {
    for (int i = 0; i < store->count; ++i) {
        if (strcmp(store->items[i].file_id, file_id) == 0) {
            if (out != NULL) {
                *out = store->items[i];
            }
            for (int j = i; j + 1 < store->count; ++j) {
                store->items[j] = store->items[j + 1];
            }
            store->count -= 1;
            return 1;
        }
    }
    return 0;
}

int compare_id(const void *left, const void *right) {
    const Record *a = *(const Record *const *)left;
    const Record *b = *(const Record *const *)right;
    return strcmp(a->file_id, b->file_id);
}

int compare_bp_id(const void *left, const void *right) {
    const Record *a = *(const Record *const *)left;
    const Record *b = *(const Record *const *)right;
    long long ba = record_bp(a);
    long long bb = record_bp(b);
    if (ba < bb) {
        return -1;
    }
    if (ba > bb) {
        return 1;
    }
    return strcmp(a->file_id, b->file_id);
}

int collect_records(Store *store, const char *module, Record **out, int capacity) {
    int count = 0;
    for (int i = 0; i < store->count; ++i) {
        if (count >= capacity) {
            break;
        }
        if (strcmp(module, "*") != 0 && strcmp(store->items[i].module, module) != 0) {
            continue;
        }
        out[count] = &store->items[i];
        count += 1;
    }
    return count;
}

long long coverage_bp(long long total, long long covered) {
    if (total <= 0) {
        return 0;
    }
    return (covered * 10000LL) / total;
}

long long record_bp(const Record *rec) {
    return coverage_bp(rec->total, rec->covered);
}

const char *band_for(long long bp) {
    if (bp <= 0) {
        return "X";
    }
    if (bp < 2500) {
        return "L";
    }
    if (bp < 5000) {
        return "M";
    }
    if (bp < 7500) {
        return "H";
    }
    if (bp < 10000) {
        return "V";
    }
    return "F";
}
