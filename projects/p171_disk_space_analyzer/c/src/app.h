#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAPACITY 500
#define HISTORY_LIMIT 2000
#define MAX_SIZE 1000000000LL
#define MAX_TOP 100000
#define MAX_UNDO 10000
#define MAX_NAME_LEN 32
#define MAX_DIR_LEN 24
#define TOKEN_MAX 64
#define TOKEN_MAX_COUNT 8
#define LINE_MAX 128

typedef struct {
    int eid;
    long long size;
    char name[MAX_NAME_LEN + 1];
    char folder[MAX_DIR_LEN + 1];
} Entry;

typedef struct {
    char kind[4];
    int eid;
    long long size;
    char name[MAX_NAME_LEN + 1];
    char folder[MAX_DIR_LEN + 1];
} HistoryRecord;

typedef struct {
    Entry *entries;
    int count;
    int next_id;
    long long touched;
} Store;

typedef struct {
    HistoryRecord *records;
    int count;
    long long ops_total;
} History;

typedef struct {
    char folder[MAX_DIR_LEN + 1];
    int count;
    long long total;
    long long avg;
} DirRow;

void store_init(Store *store);
void store_free(Store *store);
int store_count(const Store *store);
bool store_is_full(const Store *store);
int store_find(const Store *store, int eid);
bool store_has_key(const Store *store, const char *name, const char *folder);
int store_allocate(Store *store);
bool store_insert(Store *store, const Entry *entry);
int store_create(Store *store, const char *name, long long size, const char *folder);
bool store_remove(Store *store, int eid);
bool store_restore(Store *store, const Entry *entry);
bool store_set_size(Store *store, int eid, long long size);
void store_reclaim(Store *store, int eid);
int store_live(const Store *store, Entry *out, int max_rows);

void history_init(History *history);
void history_free(History *history);
void history_push(History *history, const HistoryRecord *record);
int history_depth(const History *history);
int history_undo(History *history, Store *store, int count);

int tokenize(const char *line, char tokens[][TOKEN_MAX], int max_tokens);
bool valid_label(const char *text, size_t limit);
bool parse_uint(const char *token, long long *out);
bool parse_count(const char *token, long long limit, int *out);
int classify(const char *line, char *verb, char args[][TOKEN_MAX], int *argc);

char *op_add(Store *store, History *history, const char *name, long long size,
             const char *folder, char *out);
char *op_update(Store *store, History *history, int eid, long long size, char *out);
char *op_delete(Store *store, History *history, int eid, char *out);
char *op_undo(Store *store, History *history, int count, char *out);

bool entry_matches(const Entry *entry, const char *folder, long long min_kb);
int query_scan(const Store *store, const char *folder, long long min_kb, Entry *out, int max_rows);
int list_rows(const Store *store, const char *folder, long long min_kb,
              char out[][LINE_MAX], int max_lines);

int compare_entries(const void *left, const void *right);
int sort_entries(Entry *rows, int n);
int top_entries(const Store *store, int k, Entry *out, int max_rows);
int top_rows(const Store *store, int k, char out[][LINE_MAX], int max_lines);

long long median_size(long long *sizes, int n);
int stats_line(const Store *store, char *out);
int group_dirs(const Store *store, DirRow *out, int max_rows);
int dirs_lines(const Store *store, char out[][LINE_MAX], int max_lines);

int dispatch(const char *verb, char args[][TOKEN_MAX], int argc, Store *store, History *history,
             char out[][LINE_MAX], int max_lines);
int run(FILE *input);

#endif
