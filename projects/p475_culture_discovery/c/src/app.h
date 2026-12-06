#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define HISTORY_INITIAL 64

typedef struct {
    char id[21];
    char title[41];
    char region[21];
    char kind[12];
    long long quality;
    long long popularity;
    long long visits;
} Entry;

typedef struct {
    Entry items[MAX_ENTRIES];
    int count;
} Store;

typedef struct {
    char action[8];
    char id[21];
    int has_before;
    Entry before;
} Action;

typedef struct {
    Action *items;
    int count;
    int capacity;
} History;

typedef struct {
    bool ok;
    long long value;
    const char *code;
} IntResult;

typedef struct {
    long long count;
    long long total_quality;
    long long avg_quality;
    long long median_quality;
    long long max_quality;
    long long total_visits;
    long long avg_visits;
    long long median_visits;
    long long regions;
} Stats;

void copy_text(char *dest, size_t capacity, const char *source);
int tokenize_line(char *line, char **parts, int max_parts);
bool valid_id(const char *text);
bool valid_title(const char *text);
bool valid_region(const char *text);
bool is_kind(const char *text);
bool is_field(const char *text);
bool parse_integer(const char *text, long long *value);
IntResult parse_quality(const char *text);
IntResult parse_visits(const char *text);
IntResult parse_count(const char *text, long long upper);
void to_upper(char *text);

Store *new_store(void);
void free_store(Store *store);
Entry *store_get(Store *store, const char *id);
bool store_exists(const Store *store, const char *id);
int store_count(const Store *store);
bool store_full(const Store *store);
bool store_insert(Store *store, const Entry *entry);
bool store_remove(Store *store, const char *id, Entry *removed);
int store_snapshot(const Store *store, Entry *out, int capacity);
int distinct_regions(const Entry *entries, int count);

History *new_history(void);
void free_history(History *history);
void record_action(History *history, const char *action, const char *id,
                   const Entry *before, bool has_before);
bool undo_last(Store *store, History *history, Action *record);

const char *add_entry(Store *store, History *history, const char *id,
                      const char *title, const char *region, const char *kind,
                      long long quality, long long popularity,
                      long long visits);
const char *update_entry(Store *store, History *history, const char *id,
                        const char *field, const char *value);
const char *delete_entry(Store *store, History *history, const char *id);
bool undo_entry(Store *store, History *history, Action *record);

bool matches_entry(const Entry *entry, const char *region, const char *kind,
                   long long min_quality);
int select_entries(const Store *store, const char *region, const char *kind,
                   long long min_quality, long long limit, Entry *out,
                   int capacity);
long long score_entry(const Entry *entry);
void listing_row(const Entry *entry, char *out, size_t capacity);

int rank_entries(const Store *store, long long limit, const char *region,
                 const char *kind, Entry *out, int capacity);
void rank_row(long long position, const Entry *entry, char *out,
              size_t capacity);

long long lower_median(long long *values, int count);
int collect_subset(const Store *store, const char *region, const char *kind,
                   Entry *out, int capacity);
Stats compute_stats(const Store *store, const char *region, const char *kind);
void stats_line(const Stats *stats, char *out, size_t capacity);

#endif
