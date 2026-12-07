#include "app.h"

int collect_rows(const Empire *emp, Row *rows) {
    int count = 0;
    for (int i = 0; i < BUILDING_COUNT; i++) {
        if (emp->buildings[i] > 0) {
            strcpy(rows[count].key, BUILDING_ORDER[i]);
            rows[count].count = emp->buildings[i];
            count += 1;
        }
    }
    for (int i = 0; i < UNIT_COUNT; i++) {
        if (emp->units[i] > 0) {
            strcpy(rows[count].key, UNIT_ORDER[i]);
            rows[count].count = emp->units[i];
            count += 1;
        }
    }
    return count;
}

bool row_before(const Row *lhs, const Row *rhs) {
    if (lhs->count != rhs->count) {
        return lhs->count > rhs->count;
    }
    return strcmp(lhs->key, rhs->key) < 0;
}

void sort_rows(Row *rows, int count) {
    int i = 1;
    while (i < count) {
        int j = i;
        while (j > 0 && row_before(&rows[j], &rows[j - 1])) {
            Row hold = rows[j];
            rows[j] = rows[j - 1];
            rows[j - 1] = hold;
            j -= 1;
        }
        i += 1;
    }
}

int top_k_rows(const Empire *emp, long long k, Row *rows) {
    Row all[MAX_ROWS];
    int count = collect_rows(emp, all);
    int limit = (int)k;
    sort_rows(all, count);
    if (limit > count) {
        limit = count;
    }
    for (int i = 0; i < limit; i++) {
        rows[i] = all[i];
    }
    return limit;
}

bool strongest(const Empire *emp, Row *out) {
    Row all[MAX_ROWS];
    int count = collect_rows(emp, all);
    if (count == 0) {
        return false;
    }
    *out = all[0];
    for (int i = 1; i < count; i++) {
        if (row_before(&all[i], out)) {
            *out = all[i];
        }
    }
    return true;
}
