#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

#define MAX_ITEMS 4096
#define MAX_HISTORY 4096
#define MAX_FIELDS 16
#define TOKEN_CAP 64
#define ID_CAP 32
#define LABEL_CAP 64
#define LAYER_CAP 1000

typedef struct Item {
    char id[ID_CAP];
    long long x;
    long long y;
    long long w;
    long long h;
    long long layer;
    char label[LABEL_CAP];
} Item;

typedef struct Store {
    Item items[MAX_ITEMS];
    int count;
} Store;

typedef struct HistoryEntry {
    char op[8];
    char id[ID_CAP];
    Item before;
    int has_before;
} HistoryEntry;

typedef struct History {
    HistoryEntry entries[MAX_HISTORY];
    int count;
} History;

typedef struct RankRow {
    int rank;
    char id[ID_CAP];
    long long area;
} RankRow;

typedef struct Stats {
    long long count;
    long long total;
    long long mean;
    long long minx;
    long long miny;
    long long maxx;
    long long maxy;
    int layer_count;
    long long layers[LAYER_CAP];
    long long layer_counts[LAYER_CAP];
} Stats;

typedef struct Overlap {
    long long pairs;
    long long total;
    long long maximum;
    int has_best;
    char first[ID_CAP];
    char second[ID_CAP];
} Overlap;

int split_fields(const char *line, char fields[MAX_FIELDS][TOKEN_CAP]);
int parse_int(const char *token, long long low, long long high, long long *value);
int valid_id(const char *token);
int valid_label(const char *token);
const char *parse_element(char fields[MAX_FIELDS][TOKEN_CAP], int count, Item *item);
const char *parse_layer(char fields[MAX_FIELDS][TOKEN_CAP], int count, long long *layer);
const char *parse_rank(char fields[MAX_FIELDS][TOKEN_CAP], int count, long long *limit);
void copy_text(char *dest, size_t capacity, const char *source);

int store_has(const Store *store, const char *ident);
Item *store_get(Store *store, const char *ident);
int store_put(Store *store, const Item *item);
void store_remove(Store *store, const char *ident);
int store_count(const Store *store);
int store_ordered(const Store *store, Item *out, int capacity);
int store_layers(const Store *store, long long *layers, long long *counts, int capacity);

const char *add_element(Store *store, History *history, const Item *item);
const char *update_element(Store *store, History *history, const Item *item);
const char *delete_element(Store *store, History *history, const char *ident);

void history_record_add(History *history, const char *ident);
void history_record_update(History *history, const Item *item);
void history_record_delete(History *history, const Item *item);
int history_empty(const History *history);
const char *history_undo(Store *store, History *history, char *op, char *ident);

int filter_layer(const Item *items, int count, long long layer, Item *out, int capacity);
int list_items(const Store *store, long long layer, Item *out, int capacity);
int count_layer(const Store *store, long long layer);
int contains_label(const Store *store, const char *label);

long long element_area(const Item *item);
int rank_summary(const Store *store, long long limit, RankRow *rows, int capacity);

void compute_stats(const Store *store, Stats *summary);
long long intersection_area(const Item *first, const Item *second);
void compute_overlap(const Store *store, Overlap *result);

#endif
