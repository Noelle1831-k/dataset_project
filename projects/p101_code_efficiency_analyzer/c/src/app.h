#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 4096
#define MAX_HISTORY 4096
#define MAX_ID 16
#define MAX_NAME 20
#define MAX_TOKEN_LEN 64
#define MAX_TOKENS 8

#define MAX_N 1000000LL
#define MAX_OPS 100000000LL
#define MAX_SPACE 100000000LL
#define INT_CEIL 1000000000000000LL
#define FULL_POINTS 10000LL

#define KIND_ADD 0
#define KIND_UPDATE 1
#define KIND_DEL 2

typedef struct {
    char rid[MAX_ID + 1];
    char name[MAX_NAME + 1];
    int64_t n;
    int64_t ops;
    int64_t space;
} Record;

typedef struct {
    int kind;
    char rid[MAX_ID + 1];
    char field[8];
    int64_t old_value;
    Record record;
    bool has_record;
} Entry;

typedef struct {
    Record items[MAX_RECORDS];
    int count;
} Store;

typedef struct {
    Entry entries[MAX_HISTORY];
    int depth;
} History;

typedef struct {
    char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
    int count;
} Tokens;

int tokenize(const char *line, Tokens *out);
bool parse_int(const char *token, int64_t *out);
bool valid_id(const char *token);
bool valid_name(const char *token);
const char *field_of(const char *token);
bool in_metric_bounds(const char *field, int64_t value);

void store_init(Store *store);
int store_count(const Store *store);
int store_find_index(const Store *store, const char *rid);
Record *store_find(Store *store, const char *rid);
bool store_insert(Store *store, const Record *record);
bool store_remove_at(Store *store, int index, Record *out);
bool store_restore(Store *store, const Record *record);
int store_ordered_indices(const Store *store, int *indices);

void history_init(History *history);
bool history_push(History *history, const Entry *entry);
bool history_pop(History *history, Entry *out);
Entry make_add_entry(const char *rid);
Entry make_update_entry(const char *rid, const char *field, int64_t old_value);
Entry make_delete_entry(const Record *record);

int64_t work_per_element(const Record *record);
int64_t space_per_element(const Record *record);
int64_t time_points(const Record *record);
int64_t space_points(const Record *record);
int64_t score_of(const Record *record);
const char *grade_of(const Record *record);
const char *band_of(const Record *record);
int64_t metric_value(const Record *record, const char *field);

void cmd_add(Store *store, History *history, const Tokens *tokens);
void cmd_update(Store *store, History *history, const Tokens *tokens);
void cmd_del(Store *store, History *history, const Tokens *tokens);
void cmd_undo(Store *store, History *history, const Tokens *tokens);
void cmd_query(Store *store, const Tokens *tokens);
void cmd_rank(Store *store, const Tokens *tokens);
void cmd_stats(Store *store, const Tokens *tokens);

void format_row(const Record *record, char *buffer, size_t size);

#endif
