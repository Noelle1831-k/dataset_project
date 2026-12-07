#include "app.h"

int compare_rank(const void *left, const void *right) {
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

int rank_rows(const Store *store, int limit, Record *out) {
    int count = store_all(store, out);
    int valid = 0;
    for (int i = 0; i < count; i += 1) {
        if (out[i].score >= 0) {
            out[valid] = out[i];
            valid += 1;
        }
    }
    qsort(out, (size_t)valid, sizeof(Record), compare_rank);
    if (limit < valid) {
        return limit;
    }
    return valid;
}

bool parse_limit(const char *text, int *out) {
    long long value = 0;
    if (!parse_integer(text, &value) || value < 0 || value > MAX_LIMIT) {
        return false;
    }
    *out = (int)value;
    return true;
}
