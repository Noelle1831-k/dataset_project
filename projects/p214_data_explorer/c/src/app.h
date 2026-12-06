#ifndef P214_APP_H
#define P214_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLS 8
#define MAX_NAME 16
#define MAX_TABLES 64
#define MAX_TOKENS 16
#define MAX_HISTORY 100
#define INT_LIMIT 1000000000LL

#define ERR_SYNTAX "SYNTAX"
#define ERR_BAD_NAME "BAD_NAME"
#define ERR_DUP_COL "DUP_COL"
#define ERR_ARITY "ARITY"
#define ERR_TOO_MANY "TOO_MANY_COLS"
#define ERR_BAD_INT "BAD_INT"
#define ERR_BAD_OP "BAD_OP"
#define ERR_BAD_ARG "BAD_ARG"
#define ERR_BAD_AGG "BAD_AGG"
#define ERR_TABLE_LIMIT "TABLE_LIMIT"
#define ERR_NO_TABLE "NO_TABLE"
#define ERR_TABLE_EXISTS "TABLE_EXISTS"
#define ERR_NO_ROW "NO_ROW"
#define ERR_ROW_EXISTS "ROW_EXISTS"
#define ERR_NO_COL "NO_COL"
#define ERR_NO_HISTORY "NO_HISTORY"
#define ERR_UNKNOWN_CMD "UNKNOWN_CMD"
#define ERR_MEMORY "MEMORY"

typedef struct Row {
    long long id;
    long long *vals;
} Row;

typedef struct Table {
    char name[MAX_NAME];
    int ncols;
    char cols[MAX_COLS][MAX_NAME];
    int nrows;
    int cap;
    Row *rows;
} Table;

typedef struct Store {
    int ntables;
    int cap;
    Table *tables;
} Store;

typedef struct HistoryEntry {
    Store *snapshot;
    char label[40];
} HistoryEntry;

typedef struct History {
    int len;
    int cap;
    HistoryEntry *items;
} History;

/* parser.c */
void fail(const char *code);
int tokenize(char *line, char *tokens[], int max_tokens);
int valid_name(const char *tok);
int parse_int(const char *tok, long long *out);
const char *parse_cols(const char *tok, char cols[][MAX_NAME], int *ncols);

/* store.c */
void store_init(Store *store);
void store_clear(Store *store);
int store_count(const Store *store);
Table *store_find(Store *store, const char *name);
Table *store_add(Store *store, const char *name, char cols[][MAX_NAME], int ncols);
Store *store_clone(const Store *src);
void store_restore(Store *dst, const Store *src);
void store_free(Store *store);
int table_col_index(const Table *table, const char *col);
Row *table_find_row(Table *table, long long id);
Row *table_find_row_const(const Table *table, long long id);
int table_insert_row(Table *table, long long id, const long long *vals);
int table_remove_row(Table *table, long long id);
long long table_row_count(const Table *table);

/* history.c */
void history_init(History *hist);
void history_free(History *hist);
void history_record(History *hist, const Store *store, const char *label);
int history_trim(History *hist);
int history_undo(History *hist, Store *store, char *label_out, size_t label_size);
int history_depth(const History *hist);

/* mutations.c */
void handle_create(Store *store, History *hist, char *args[], int nargs);
void handle_insert(Store *store, History *hist, char *args[], int nargs);
void handle_update(Store *store, History *hist, char *args[], int nargs);
void handle_delete(Store *store, History *hist, char *args[], int nargs);

/* query.c */
int match_op(long long value, const char *op, long long target);
void print_row(const Row *row, int ncols);
void handle_filter(Store *store, History *hist, char *args[], int nargs);
void handle_sort(Store *store, History *hist, char *args[], int nargs);
void handle_tables(Store *store, History *hist, char *args[], int nargs);

/* ranking.c */
long long value_at(const Table *table, long long id, int idx);
long long *ranked_ids(const Table *table, int idx, int descending, int *count_out);
void handle_top(Store *store, History *hist, char *args[], int nargs);

/* analytics.c */
long long trunc_div(long long total, long long count);
void column_stats(const Table *table, int idx, long long out[5]);
long long select_agg(const Table *table, long long key, int gidx, int vidx, const char *agg);
int group_rows(const Table *table, int gidx, int vidx, const char *agg, long long *keys, long long *values);
void handle_stats(Store *store, History *hist, char *args[], int nargs);
void handle_group(Store *store, History *hist, char *args[], int nargs);

#endif
