#include "app.h"

int match_op(long long value, const char *op, long long target) {
    if (strcmp(op, "eq") == 0) {
        return value == target;
    }
    if (strcmp(op, "ne") == 0) {
        return value != target;
    }
    if (strcmp(op, "lt") == 0) {
        return value < target;
    }
    if (strcmp(op, "le") == 0) {
        return value <= target;
    }
    if (strcmp(op, "gt") == 0) {
        return value > target;
    }
    if (strcmp(op, "ge") == 0) {
        return value >= target;
    }
    return 0;
}

void print_row(const Row *row, int ncols) {
    printf("ROW %lld", row->id);
    for (int i = 0; i < ncols; i += 1) {
        printf(" %lld", row->vals[i]);
    }
    printf("\n");
}

void handle_filter(Store *store, History *hist, char *args[], int nargs) {
    (void)hist;
    if (nargs != 4) {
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
    const char *op = args[2];
    if (strcmp(op, "eq") != 0 && strcmp(op, "ne") != 0 && strcmp(op, "lt") != 0 &&
        strcmp(op, "le") != 0 && strcmp(op, "gt") != 0 && strcmp(op, "ge") != 0) {
        fail(ERR_BAD_OP);
        return;
    }
    long long target = 0;
    if (!parse_int(args[3], &target)) {
        fail(ERR_BAD_INT);
        return;
    }
    long long count = 0;
    for (int i = 0; i < table->nrows; i += 1) {
        long long value = table->rows[i].vals[idx];
        if (match_op(value, op, target)) {
            print_row(&table->rows[i], table->ncols);
            count += 1;
        }
    }
    printf("END %lld\n", count);
}

void handle_sort(Store *store, History *hist, char *args[], int nargs) {
    (void)hist;
    if (nargs != 4) {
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
    const char *mode = args[2];
    int descending = strcmp(mode, "desc") == 0;
    if (!descending && strcmp(mode, "asc") != 0) {
        fail(ERR_BAD_ARG);
        return;
    }
    long long limit = 0;
    if (!parse_int(args[3], &limit) || limit < 0) {
        fail(ERR_BAD_ARG);
        return;
    }
    int total = 0;
    long long *ids = ranked_ids(table, idx, descending, &total);
    long long printed = 0;
    for (int i = 0; i < total; i += 1) {
        if (printed >= limit) {
            break;
        }
        Row *row = table_find_row(table, ids[i]);
        if (row != NULL) {
            print_row(row, table->ncols);
            printed += 1;
        }
    }
    printf("END %lld\n", printed);
    free(ids);
}

void handle_tables(Store *store, History *hist, char *args[], int nargs) {
    (void)hist;
    (void)args;
    if (nargs != 0) {
        fail(ERR_SYNTAX);
        return;
    }
    int order[MAX_TABLES];
    for (int i = 0; i < store->ntables; i += 1) {
        order[i] = i;
    }
    for (int i = 1; i < store->ntables; i += 1) {
        int current = order[i];
        int j = i - 1;
        while (j >= 0 && strcmp(store->tables[order[j]].name, store->tables[current].name) > 0) {
            order[j + 1] = order[j];
            j -= 1;
        }
        order[j + 1] = current;
    }
    for (int i = 0; i < store->ntables; i += 1) {
        Table *table = &store->tables[order[i]];
        printf("TABLE %s %lld %d\n", table->name, table_row_count(table), table->ncols);
    }
    printf("END %d\n", store->ntables);
}
