#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WEIGHT 10000
#define MAX_ID_LEN 32
#define MAX_LABEL_LEN 16
#define MAX_TAGS 8
#define MAX_HISTORY 40
#define MAX_TOKENS 16
#define MAX_TOKEN_LEN 256

typedef struct {
    char asset_id[MAX_ID_LEN + 1];
    char category[MAX_LABEL_LEN + 1];
    int weight;
    char tags[MAX_TAGS][MAX_LABEL_LEN + 1];
    int tag_count;
} Asset;

typedef struct {
    Asset *items;
    int count;
    int capacity;
} Store;

typedef struct {
    Asset *items;
    int count;
} Snapshot;

typedef struct {
    Snapshot *items;
    int count;
    int capacity;
} History;

typedef struct {
    char items[MAX_TOKENS][MAX_TOKEN_LEN];
    int count;
    int overflow;
} TokenList;

typedef struct {
    int ok;
    char error[16];
    char asset_id[MAX_ID_LEN + 1];
    char category[MAX_LABEL_LEN + 1];
    int weight;
    char tags[MAX_TAGS][MAX_LABEL_LEN + 1];
    int tag_count;
} AssetFields;

typedef struct {
    int ok;
    char message[256];
} Result;

typedef struct {
    char tag[MAX_LABEL_LEN + 1];
    int count;
} TagCount;

typedef struct {
    int count;
    int total;
    int mean;
    int minimum;
    int maximum;
    TagCount *tags;
    int tag_count;
    int tag_capacity;
} StatsReport;

void tokenize(const char *line, TokenList *tokens);
int parse_integer(const char *token, long long *value);
int valid_identifier(const char *token, int limit);
int parse_tags(const char *raw, char tags[][MAX_LABEL_LEN + 1],
               int *tag_count, char *error);
void parse_asset_fields(const TokenList *tokens, int weight_index,
                        AssetFields *fields);

void store_init(Store *store);
void store_free(Store *store);
int store_count(const Store *store);
Asset *store_get(Store *store, const char *asset_id);
int store_insert(Store *store, const Asset *asset);
int store_remove(Store *store, const char *asset_id);
Snapshot store_snapshot(const Store *store);
void snapshot_free(Snapshot *snapshot);
void store_restore(Store *store, const Snapshot *snapshot);

Result add_asset(Store *store, const AssetFields *fields);
Result update_asset(Store *store, const AssetFields *fields);
Result attach_tag(Store *store, const char *asset_id, const char *tag);
Result remove_asset(Store *store, const char *asset_id);

void history_init(History *history);
void history_free(History *history);
int history_push(History *history, Snapshot snapshot);
int history_can_undo(const History *history);
Result history_undo(Store *store, History *history);

int asset_matches(const Asset *asset, const char *category, const char *tag);
Asset **filter_assets(const Store *store, const char *category,
                      const char *tag, int *count);
int compare_asset_id(const void *left, const void *right);

int compare_rank(const void *left, const void *right);
Asset **rank_assets(const Store *store, const char *tag, int limit,
                    int *count);

void summarize(const Store *store, const char *category, StatsReport *report);
void stats_free(StatsReport *report);
void print_stats(const Store *store, const char *category);

int execute_line(Store *store, History *history, const char *line);

#endif
