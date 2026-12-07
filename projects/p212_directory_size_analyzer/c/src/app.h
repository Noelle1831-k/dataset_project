#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BYTES 1000000000000LL
#define MAX_DIRS 512
#define MAX_HISTORY 64
#define MAX_DEPTH 32
#define MAX_NAME 32
#define MAX_OWNER 24
#define MAX_ID 1000000000LL

#define NAME_TOTAL (MAX_NAME + 1)
#define OWNER_TOTAL (MAX_OWNER + 1)
#define LINE_TOTAL 160
#define TOKEN_CAP 16

#define KIND_ADD 1
#define KIND_UPDATE 2
#define KIND_DEL 3
#define KIND_PURGE 4

typedef struct {
    long long id;
    char name[NAME_TOTAL];
    long long size;
    char owner[OWNER_TOTAL];
    int depth;
} Dir;

typedef struct {
    Dir records[MAX_DIRS];
    int count;
} Store;

typedef struct {
    int kind;
    long long id;
    long long before;
    char owner[OWNER_TOTAL];
    Dir records[MAX_DIRS];
    int count;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[MAX_HISTORY];
    int count;
    int limit;
    int dropped;
} History;

typedef struct {
    long long count;
    long long total;
    long long mean;
    long long median;
    long long maximum;
    long long minimum;
    long long outliers;
    long long maxdepth;
} Stats;

typedef struct {
    Store store;
    History journal;
} Engine;

int tokenize_line(char *line, char *tokens[], int capacity);
bool is_canonical_uint(const char *text);
bool parse_unsigned(const char *text, long long limit, long long *out);
bool parse_id(const char *text, long long *out);
bool valid_word(const char *text, int limit);
bool parse_owner(const char *text);
bool parse_bounds(const char *low_text, const char *high_text, long long *low, long long *high);

bool store_has(const Store *store, long long id);
const Dir *store_find_const(const Store *store, long long id);
Dir *store_find(Store *store, long long id);
bool store_is_full(const Store *store);
bool store_insert(Store *store, const Dir *record);
bool store_drop(Store *store, long long id);
int store_snapshot(const Store *store, Dir *out);
int store_owner_index(const Store *store, const char *owner, Dir *out);

void apply_add(Store *store, History *journal, long long id, const char *name, long long size, const char *owner,
               int depth, char *out, int cap);
void apply_update(Store *store, History *journal, long long id, long long size, char *out, int cap);
void apply_delete(Store *store, History *journal, long long id, char *out, int cap);
void apply_purge(Store *store, History *journal, const char *owner, char *out, int cap);

void history_push(History *journal, const HistoryEntry *entry);
const HistoryEntry *history_peek(const History *journal);
bool history_pop(History *journal, HistoryEntry *out);
void history_replay(Store *store, History *journal, char *out, int cap);

bool record_matches(const Dir *record, long long low, long long high, const char *owner);
int query_range(const Store *store, long long low, long long high, const char *owner, Dir *out);
void print_rows(const Dir *records, int count);

bool rank_before(const Dir *left, const Dir *right);
int top_k(const Store *store, long long k, Dir *out);
void print_ranked(const Dir *records, int count);

long long middle_value(long long *sizes, int count);
void compute_stats(const Store *store, Stats *values);
void format_stats(const Stats *values, char *out, int cap);

#endif
