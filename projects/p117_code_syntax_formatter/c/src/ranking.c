#include "app.h"

int valid_key(const char *key) {
    return strcmp(key, "id") == 0 || strcmp(key, "lines") == 0 ||
           strcmp(key, "chars") == 0 || strcmp(key, "issues") == 0;
}

long long metric(const Row *row, const char *key) {
    if (strcmp(key, "lines") == 0) {
        return row->lines;
    }
    if (strcmp(key, "chars") == 0) {
        return row->chars;
    }
    if (strcmp(key, "issues") == 0) {
        return row->issues;
    }
    return 0;
}

static int row_before(const Row *a, const Row *b, const char *key) {
    long long left = 0;
    long long right = 0;
    int cmp = 0;
    if (strcmp(key, "id") == 0) {
        return strcmp(a->buf->bid, b->buf->bid) < 0;
    }
    left = metric(a, key);
    right = metric(b, key);
    if (left != right) {
        return left > right;
    }
    cmp = strcmp(a->buf->bid, b->buf->bid);
    return cmp < 0;
}

void rank_rows(Row *rows, int count, const char *key) {
    int i = 1;
    int j = 0;
    while (i < count) {
        Row held = rows[i];
        j = i - 1;
        while (j >= 0 && row_before(&held, &rows[j], key)) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = held;
        i += 1;
    }
}

void top_rows(Row *rows, int *count, const char *key, long long k) {
    int keep = 0;
    rank_rows(rows, *count, key);
    if (k < (long long)*count) {
        keep = (int)k;
        *count = keep;
    }
}
