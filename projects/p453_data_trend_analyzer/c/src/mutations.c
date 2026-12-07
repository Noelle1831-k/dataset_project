#include "app.h"

int mutation_create(Store *store, int id, const char *name, const int *values,
                    size_t count, char *error) {
    if (store_find(store, id) != NULL) {
        strcpy(error, "DUPLICATE");
        return 0;
    }
    if (store->len >= MAX_SERIES) {
        strcpy(error, "LIMIT");
        return 0;
    }
    if (store_create(store, id, name, values, count) == NULL) {
        strcpy(error, "INTERNAL");
        return 0;
    }
    return 1;
}

bool mutation_set(Store *store, int id, int pos, int value, SetInfo *info,
                  char *error) {
    Series *series = store_find(store, id);
    if (series == NULL) {
        strcpy(error, "NOT_FOUND");
        return false;
    }
    if (pos < 0 || (size_t)pos > series->len) {
        strcpy(error, "RANGE");
        return false;
    }
    if ((size_t)pos == series->len && series->len >= MAX_POINTS) {
        strcpy(error, "LIMIT");
        return false;
    }
    info->pos = pos;
    info->old_len = series->len;
    info->old_value = 0;
    if ((size_t)pos == series->len) {
        if (series->len == series->cap) {
            size_t next_cap = series->cap * 2;
            int *grown = (int *)realloc(series->values, sizeof(int) * next_cap);
            if (grown == NULL) {
                strcpy(error, "INTERNAL");
                return false;
            }
            series->values = grown;
            series->cap = next_cap;
        }
        series->values[series->len] = value;
        series->len += 1;
    } else {
        info->old_value = series->values[pos];
        series->values[pos] = value;
    }
    return true;
}

Series *mutation_delete(Store *store, int id, char *error) {
    Series *series = store_find(store, id);
    if (series == NULL) {
        strcpy(error, "NOT_FOUND");
        return NULL;
    }
    return store_detach(store, id);
}
