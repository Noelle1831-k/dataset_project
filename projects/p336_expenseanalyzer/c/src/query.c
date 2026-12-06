#include "app.h"

void query_totals(const Store *st, const char *category, int *count, int *total) {
    int matches = 0;
    int sum = 0;
    for (int i = 0; i < st->rows.count; i += 1) {
        const Entry *item = &st->rows.items[i];
        if (category != NULL && strcmp(item->category, category) != 0) {
            continue;
        }
        matches += 1;
        sum += item->amount;
    }
    *count = matches;
    *total = sum;
}

static int compare_entry_id(const void *left, const void *right) {
    const Entry *a = *(const Entry *const *)left;
    const Entry *b = *(const Entry *const *)right;
    return a->eid - b->eid;
}

void query_list(Store *st, const char *category) {
    if (st->rows.count == 0) {
        printf("END 0 0\n");
        return;
    }
    const Entry **rows = (const Entry **)malloc((size_t)st->rows.count * sizeof(const Entry *));
    if (rows == NULL) {
        printf("END 0 0\n");
        return;
    }
    int used = 0;
    for (int i = 0; i < st->rows.count; i += 1) {
        const Entry *item = &st->rows.items[i];
        if (category != NULL && strcmp(item->category, category) != 0) {
            continue;
        }
        rows[used] = item;
        used += 1;
    }
    qsort(rows, (size_t)used, sizeof(const Entry *), compare_entry_id);
    for (int i = 0; i < used; i += 1) {
        const Entry *item = rows[i];
        const char *note = item->has_note ? item->note : "-";
        printf("E %d %s %s %d %s\n", item->eid, item->kind, item->category, item->amount, note);
    }
    int matched = 0;
    int total = 0;
    query_totals(st, category, &matched, &total);
    printf("END %d %d\n", matched, total);
    free(rows);
}
