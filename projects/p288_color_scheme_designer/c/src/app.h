#ifndef P288_APP_H
#define P288_APP_H

#include <ctype.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 64
#define MAX_HISTORY 256
#define ID_MAX 16
#define NAME_MAX 12
#define TOKEN_MAX 64
#define MAX_TOKENS 12
#define OUT_MAX 160

typedef struct {
    char id[ID_MAX + 1];
    int hue;
    int sat;
    int bri;
    char name[NAME_MAX + 1];
} Item;

typedef struct {
    char op[4];
    char id[ID_MAX + 1];
    int has_prev;
    Item prev;
} HistoryRecord;

typedef struct {
    Item items[MAX_ITEMS];
    int count;
    HistoryRecord history[MAX_HISTORY];
    int hist_count;
} Store;

typedef struct {
    char tok[MAX_TOKENS][TOKEN_MAX];
    int count;
} Args;

typedef struct {
    char lines[OUT_MAX][128];
    int count;
} Output;

int split_line(const char *line, Args *args);
int parse_int_strict(const char *token, long long *out);
int in_range(long long value, long long low, long long high);
int parse_id(const char *token, char *out);
int parse_name(const char *token, char *out);
int parse_field(const char *token, char *out);
void str_upper(char *text);

void out_init(Output *out);
void out_push(Output *out, const char *fmt, ...);

void store_init(Store *store);
int store_count(const Store *store);
int store_has(const Store *store, const char *id);
Item *store_get(Store *store, const char *id);
int store_insert(Store *store, const Item *item);
int store_remove(Store *store, const char *id, Item *removed);
int push_history(Store *store, const HistoryRecord *record);
int pop_history(Store *store, HistoryRecord *out);
int can_add(const Store *store);
int sorted_ids(const Store *store, char ids[][ID_MAX + 1]);

int color_distance(int hue);
int score_of(const Item *item);
int validate_limit(const char *token, int *out);
void rank_items(Store *store, int limit, Output *out);

void add_item(Store *store, const Args *args, Output *out);
void set_item(Store *store, const Args *args, Output *out);
void del_item(Store *store, const Args *args, Output *out);

int verify_record(const HistoryRecord *record);
const char *apply_inverse(Store *store, const HistoryRecord *record);
void undo(Store *store, Output *out);

int matches_item(const Item *item, int low, int high, int min_sat);
int validate_range(long long low, long long high, long long min_sat,
                   int *out_low, int *out_high, int *out_sat);
void run_query(Store *store, int low, int high, int min_sat, Output *out);

void collect_stats(Store *store, Output *out);

#endif
