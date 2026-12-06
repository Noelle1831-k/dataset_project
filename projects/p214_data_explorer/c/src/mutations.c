#include "app.h"

void handle_create(Store *store, History *hist, char *args[], int nargs) {
    if (nargs != 2) {
        fail(ERR_SYNTAX);
        return;
    }
    if (!valid_name(args[0])) {
        fail(ERR_BAD_NAME);
        return;
    }
    char cols[MAX_COLS][MAX_NAME];
    int ncols = 0;
    const char *col_err = parse_cols(args[1], cols, &ncols);
    if (col_err != NULL) {
        fail(col_err);
        return;
    }
    if (store_find(store, args[0]) != NULL) {
        fail(ERR_TABLE_EXISTS);
        return;
    }
    if (store_count(store) >= MAX_TABLES) {
        fail(ERR_TABLE_LIMIT);
        return;
    }
    char label[40];
    snprintf(label, sizeof(label), "CREATE %s", args[0]);
    history_record(hist, store, label);
    Table *table = store_add(store, args[0], cols, ncols);
    if (table == NULL) {
        fail(ERR_TABLE_LIMIT);
        return;
    }
    printf("OK CREATED %s %d\n", args[0], ncols);
}

void handle_insert(Store *store, History *hist, char *args[], int nargs) {
    if (nargs != 3) {
        fail(ERR_SYNTAX);
        return;
    }
    Table *table = store_find(store, args[0]);
    if (table == NULL) {
        fail(ERR_NO_TABLE);
        return;
    }
    long long rid = 0;
    if (!parse_int(args[1], &rid) || rid < 0) {
        fail(ERR_BAD_INT);
        return;
    }
    char packed[256];
    size_t length = strlen(args[2]);
    if (length >= sizeof(packed)) {
        fail(ERR_ARITY);
        return;
    }
    memcpy(packed, args[2], length + 1);
    int count = 1;
    for (size_t i = 0; i < length; i += 1) {
        if (packed[i] == ',') {
            count += 1;
        }
    }
    if (count != table->ncols) {
        fail(ERR_ARITY);
        return;
    }
    long long values[MAX_COLS];
    char *start = packed;
    char *cursor = packed;
    int filled = 0;
    while (1) {
        int at_end = *cursor == '\0';
        if (*cursor == ',' || at_end) {
            *cursor = '\0';
            if (!parse_int(start, &values[filled])) {
                fail(ERR_BAD_INT);
                return;
            }
            filled += 1;
            if (at_end) {
                break;
            }
            start = cursor + 1;
        }
        cursor += 1;
    }
    if (table_find_row(table, rid) != NULL) {
        fail(ERR_ROW_EXISTS);
        return;
    }
    char label[40];
    snprintf(label, sizeof(label), "INSERT %s", table->name);
    history_record(hist, store, label);
    table_insert_row(table, rid, values);
    printf("OK INSERTED %s %lld\n", table->name, rid);
}

void handle_update(Store *store, History *hist, char *args[], int nargs) {
    if (nargs != 4) {
        fail(ERR_SYNTAX);
        return;
    }
    Table *table = store_find(store, args[0]);
    if (table == NULL) {
        fail(ERR_NO_TABLE);
        return;
    }
    long long rid = 0;
    if (!parse_int(args[1], &rid) || rid < 0) {
        fail(ERR_BAD_INT);
        return;
    }
    Row *row = table_find_row(table, rid);
    if (row == NULL) {
        fail(ERR_NO_ROW);
        return;
    }
    int idx = table_col_index(table, args[2]);
    if (idx < 0) {
        fail(ERR_NO_COL);
        return;
    }
    long long value = 0;
    if (!parse_int(args[3], &value)) {
        fail(ERR_BAD_INT);
        return;
    }
    char label[40];
    snprintf(label, sizeof(label), "UPDATE %s", table->name);
    history_record(hist, store, label);
    row->vals[idx] = value;
    printf("OK UPDATED %s %lld\n", table->name, rid);
}

void handle_delete(Store *store, History *hist, char *args[], int nargs) {
    if (nargs != 2) {
        fail(ERR_SYNTAX);
        return;
    }
    Table *table = store_find(store, args[0]);
    if (table == NULL) {
        fail(ERR_NO_TABLE);
        return;
    }
    long long rid = 0;
    if (!parse_int(args[1], &rid) || rid < 0) {
        fail(ERR_BAD_INT);
        return;
    }
    if (table_find_row(table, rid) == NULL) {
        fail(ERR_NO_ROW);
        return;
    }
    char label[40];
    snprintf(label, sizeof(label), "DELETE %s", table->name);
    history_record(hist, store, label);
    table_remove_row(table, rid);
    printf("OK DELETED %s %lld\n", table->name, rid);
}
