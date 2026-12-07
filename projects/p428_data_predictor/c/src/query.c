#include "app.h"

bool in_range(const Row *row, int low, int high) {
    return row->y >= low && row->y <= high;
}

static int compare_rows(const void *left, const void *right) {
    const Row *a = (const Row *)left;
    const Row *b = (const Row *)right;
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

void query_command(Store *store, int low, int high) {
    int count = 0;
    for (int pos = 0; pos < store->len; ++pos) {
        if (in_range(&store->rows[pos], low, high)) {
            count += 1;
        }
    }
    Row *matches = (Row *)malloc(sizeof(Row) * (size_t)(count > 0 ? count : 1));
    if (matches == NULL) {
        printf("ERR STATE\n");
        return;
    }
    int used = 0;
    for (int pos = 0; pos < store->len; ++pos) {
        if (in_range(&store->rows[pos], low, high)) {
            matches[used] = store->rows[pos];
            used += 1;
        }
    }
    qsort(matches, (size_t)used, sizeof(Row), compare_rows);
    printf("OK n=%d ids=", used);
    for (int pos = 0; pos < used; ++pos) {
        if (pos > 0) {
            printf(" ");
        }
        printf("%d", matches[pos].id);
    }
    printf("\n");
    free(matches);
}
