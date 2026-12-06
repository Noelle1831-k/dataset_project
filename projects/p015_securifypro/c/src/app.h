#ifndef SECURIFY_APP_H
#define SECURIFY_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CATEGORY_COUNT 4
#define SOURCE_LIMIT 32

extern const char *CATEGORY_NAMES[CATEGORY_COUNT];

typedef struct {
    int id;
    int severity;
    char category[16];
    char source[SOURCE_LIMIT + 1];
} Record;

typedef struct {
    Record *items;
    int size;
    int capacity;
} Store;

typedef struct {
    char kind[8];
    int id;
    bool has_before;
    bool has_after;
    Record before;
    Record after;
} Snapshot;

typedef struct {
    Snapshot *items;
    int size;
    int capacity;
} History;

typedef struct {
    char source[SOURCE_LIMIT + 1];
    int count;
} SourceCount;

typedef struct {
    SourceCount *items;
    int size;
    int capacity;
} SourceCounts;

typedef struct {
    bool ok;
    const char *error;
    Record record;
} RecordParse;

typedef struct {
    bool ok;
    const char *error;
    int value;
} IdParse;

typedef struct {
    bool ok;
    const char *error;
    char category[16];
    int low;
    int high;
} ListParse;

typedef struct {
    bool ok;
    const char *error;
    int value;
} NumberParse;

typedef struct {
    Record record;
    int score;
} Ranked;

typedef struct {
    int value;
    int cost;
    int *chosen;
    int chosen_count;
} Plan;

typedef struct {
    int count;
    int total;
    int mean;
    int median;
    int maximum;
    int minimum;
    int undo;
    int categories[CATEGORY_COUNT];
} Stats;

void copy_text(char *target, size_t capacity, const char *source);
bool parse_integer(const char *text, long long *value);
void uppercase_copy(const char *text, char *target, size_t capacity);
bool parse_category(const char *text, bool allow_all, char *target, size_t capacity);
bool valid_source(const char *text);
RecordParse parse_record(char **args, int count);
IdParse parse_id(char **args, int count);
ListParse parse_list(char **args, int count);
NumberParse parse_limit(char **args, int count, int maximum);
NumberParse parse_capacity(char **args, int count);
int category_weight(const char *category);

void store_init(Store *store);
void store_free(Store *store);
int store_find(const Store *store, int record_id);
bool store_exists(const Store *store, int record_id);
bool store_get(const Store *store, int record_id, Record *out);
bool store_add(Store *store, const Record *record);
bool store_update(Store *store, const Record *record);
bool store_remove(Store *store, int record_id);
int store_all(const Store *store, Record **out);
int store_count(const Store *store);

void history_init(History *history);
void history_free(History *history);
bool history_push(History *history, const char *kind, int record_id,
                  const Record *before, const Record *after);
bool history_pop(History *history, Snapshot *out);
int history_depth(const History *history);

const char *add_record(Store *store, History *history, const Record *record);
const char *update_record(Store *store, History *history, const Record *record);
const char *delete_record(Store *store, History *history, int record_id);
const char *undo_last(Store *store, History *history, char *kind_out, size_t capacity);
int churn(Store *store, History *history, const Record *additions, int addition_count,
          const int *deletions, int deletion_count);

bool query_predicate(const Record *record, const char *category, int low, int high);
int query_filter(const Store *store, const char *category, int low, int high, Record **out);
int query_scan_sources(const Store *store, const char *fragment, Record **out);
int query_category_scan(const Store *store, const char *category, int **out);

int risk_score(const Record *record, const SourceCounts *occurrences);
int ranked_records(const Record *records, int count, const SourceCounts *occurrences,
                   int limit, Ranked **out);
Plan plan_response(const Record *records, int count, const SourceCounts *occurrences,
                   int capacity);

void source_counts_init(SourceCounts *counts);
void source_counts_free(SourceCounts *counts);
void source_occurrences(const Record *records, int count, SourceCounts *counts);
int source_count_get(const SourceCounts *counts, const char *source);
int median_severity(const int *values, int count);
Stats build_stats(const Record *records, int count, int undo_depth);

#endif
