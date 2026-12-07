#include "app.h"

int compare_entries(const void *left, const void *right) {
    const Entry *a = (const Entry *)left;
    const Entry *b = (const Entry *)right;
    if (a->size != b->size) {
        return a->size > b->size ? -1 : 1;
    }
    int name_cmp = strcmp(a->name, b->name);
    if (name_cmp != 0) {
        return name_cmp;
    }
    if (a->eid == b->eid) {
        return 0;
    }
    return a->eid < b->eid ? -1 : 1;
}

int sort_entries(Entry *rows, int n) {
    if (n > 1) {
        qsort(rows, (size_t)n, sizeof(Entry), compare_entries);
    }
    return n;
}

int top_entries(const Store *store, int k, Entry *out, int max_rows) {
    Entry rows[CAPACITY];
    int total = store_live(store, rows, CAPACITY);
    sort_entries(rows, total);
    int picked = total;
    if (k < picked) {
        picked = k;
    }
    if (picked > max_rows) {
        picked = max_rows;
    }
    for (int i = 0; i < picked; ++i) {
        out[i] = rows[i];
    }
    return picked;
}

int top_rows(const Store *store, int k, char out[][LINE_MAX], int max_lines) {
    Entry picked[CAPACITY];
    int count = top_entries(store, k, picked, CAPACITY);
    if (max_lines < 1) {
        return 0;
    }
    snprintf(out[0], LINE_MAX, "OK %d", count);
    int lines = 1;
    for (int i = 0; i < count && lines < max_lines; ++i) {
        snprintf(out[lines], LINE_MAX, "%d %d %s %lld %s", i + 1, picked[i].eid,
                 picked[i].name, picked[i].size, picked[i].folder);
        lines += 1;
    }
    return lines;
}
