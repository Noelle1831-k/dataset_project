#include "app.h"

typedef struct SortItem {
    long long id;
    long long primary;
} SortItem;

static int item_less(const SortItem *a, const SortItem *b) {
    if (a->primary != b->primary) {
        return a->primary < b->primary;
    }
    return a->id < b->id;
}

long long value_at(const Table *table, long long id, int idx) {
    Row *row = table_find_row_const(table, id);
    if (row == NULL) {
        return 0;
    }
    return row->vals[idx];
}

long long *ranked_ids(const Table *table, int idx, int descending, int *count_out) {
    int n = table->nrows;
    *count_out = n;
    if (n == 0) {
        return NULL;
    }
    SortItem *items = (SortItem *)malloc(sizeof(SortItem) * (size_t)n);
    if (items == NULL) {
        fail(ERR_MEMORY);
        exit(1);
    }
    for (int i = 0; i < n; i += 1) {
        long long value = table->rows[i].vals[idx];
        items[i].id = table->rows[i].id;
        items[i].primary = descending ? -value : value;
    }
    for (int i = 1; i < n; i += 1) {
        SortItem current = items[i];
        int j = i - 1;
        while (j >= 0 && !item_less(&items[j], &current)) {
            items[j + 1] = items[j];
            j -= 1;
        }
        items[j + 1] = current;
    }
    long long *ids = (long long *)malloc(sizeof(long long) * (size_t)n);
    if (ids == NULL) {
        free(items);
        fail(ERR_MEMORY);
        exit(1);
    }
    for (int i = 0; i < n; i += 1) {
        ids[i] = items[i].id;
    }
    free(items);
    return ids;
}

void handle_top(Store *store, History *hist, char *args[], int nargs) {
    (void)hist;
    if (nargs != 3) {
        fail(ERR_SYNTAX);
        return;
    }
    Table *table = store_find(store, args[0]);
    if (table == NULL) {
        fail(ERR_NO_TABLE);
        return;
    }
    int idx = table_col_index(table, args[1]);
    if (idx < 0) {
        fail(ERR_NO_COL);
        return;
    }
    long long k = 0;
    if (!parse_int(args[2], &k) || k < 0) {
        fail(ERR_BAD_ARG);
        return;
    }
    int total = 0;
    long long *ids = ranked_ids(table, idx, 1, &total);
    long long printed = 0;
    for (int i = 0; i < total; i += 1) {
        if (printed >= k) {
            break;
        }
        printf("TOP %lld %lld\n", ids[i], value_at(table, ids[i], idx));
        printed += 1;
    }
    printf("END %lld\n", printed);
    free(ids);
}
