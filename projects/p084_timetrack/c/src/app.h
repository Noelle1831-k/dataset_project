#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MINUTES 1440
#define MAX_ID_LEN 24
#define MAX_ENTRIES 4096
#define MAX_HISTORY 4096
#define MAX_TOP 100
#define MAX_OFFSET 1000000
#define MAX_LIMIT 10000
#define MAX_TOKEN 32
#define MAX_TOKENS 8

typedef struct {
    char entry_id[MAX_TOKEN];
    char category[MAX_TOKEN];
    int minutes;
} Entry;

typedef struct {
    Entry items[MAX_ENTRIES];
    int count;
} Store;

typedef struct {
    char entry_id[MAX_TOKEN];
    char prev_category[MAX_TOKEN];
    int prev_minutes;
    int had_prev;
} HistoryRecord;

typedef struct {
    HistoryRecord records[MAX_HISTORY];
    int count;
} History;

typedef struct {
    int count;
    int total;
    int avg;
    int max_value;
    int min_value;
    int median;
    int cats;
} Stats;

typedef struct {
    char category[MAX_TOKEN];
    int count;
    int total;
    int avg;
    int share;
} CategorySummary;

void copy_text(char *dst, const char *src, int capacity);
int tokenize(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
int parse_integer(const char *text, int *out);
int parse_bounded(const char *text, int low, int high, int *out);
int valid_name(const char *text, int limit);
int valid_id(const char *text);
int valid_category(const char *text);

void store_init(Store *store);
Entry *store_find(Store *store, const char *entry_id);
int store_contains(Store *store, const char *entry_id);
int store_count(Store *store);
int store_put(Store *store, const char *entry_id, const char *category, int minutes);
int store_remove(Store *store, const char *entry_id);
int store_entries_by_id(Store *store, Entry *out);
int store_distinct_categories(Store *store);
int store_total_minutes(Store *store);

void history_init(History *history);
void history_record(History *history, const char *entry_id, const char *prev_category,
                    int prev_minutes, int had_prev);
int history_pop(History *history, HistoryRecord *out);
const char *undo_last(Store *store, History *history, char *entry_id_out);

void mutation_add(Store *store, History *history, const char *entry_id, const char *category,
                  int minutes, char *out, int out_size);
void mutation_update(Store *store, History *history, const char *entry_id, const char *category,
                     int minutes, char *out, int out_size);
void mutation_delete(Store *store, History *history, const char *entry_id, char *out,
                     int out_size);

int query_filter(const char *text, char *category, int *has_filter);
int query_list(Store *store, const char *category, int has_filter, int offset, int limit,
               Entry *out);

int ranking_top(Store *store, int limit, const char *category, int has_filter, Entry *out);

void compute_stats(Store *store, Stats *stats);
void format_stats(const Stats *stats, char *out, int out_size);
int category_summary(Store *store, const char *category, CategorySummary *summary);
void format_category(const CategorySummary *summary, char *out, int out_size);

#endif
