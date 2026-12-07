#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID_LEN 16
#define MAX_NAME_LEN 24
#define MAX_MODULES 256
#define HISTORY_LIMIT 256
#define MAX_TOKEN 64
#define MAX_TOKENS 16
#define FIELD_LEN 16
#define SCORE_SPAN 10000

enum ActionKind { ACT_ADD = 1, ACT_UPDATE = 2, ACT_DEL = 3 };

typedef struct {
    char ident[MAX_ID_LEN + 1];
    char name[MAX_NAME_LEN + 1];
    int loc;
    int cx;
    int dup;
    int cov;
    int style;
} Item;

typedef struct {
    char tok[MAX_TOKENS][MAX_TOKEN];
    int count;
} Tokens;

typedef struct {
    Item items[MAX_MODULES];
    int count;
} Store;

typedef struct {
    int action;
    char ident[MAX_ID_LEN + 1];
    char field[FIELD_LEN];
    Item snapshot;
    int old_value;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[HISTORY_LIMIT];
    int count;
} History;

typedef struct {
    char action[FIELD_LEN];
    int gain;
} Tip;

typedef struct {
    int count;
    int total;
    int mean;
    int median;
    int low;
    int high;
} Summary;

void split_fields(const char *line, Tokens *out);
bool is_blank(const char *line);
void upper_copy(const char *source, char *dest);
bool parse_int_token(const char *token, int *out);
bool parse_bounded(const char *token, int low, int high, int *out);
bool valid_token(const char *token, size_t max_len);
bool valid_ident(const char *token);
const char *normalize_field(const char *token);
bool field_value(const char *field, const char *token, int *out);
bool numeric_field(const char *field);

int complexity_points(int cx);
int duplication_points(int dup);
int coverage_points(int cov);
int style_points(int style);
int calc_score(const Item *item);
const char *grade_of(int score);
void flags_text(const Item *item, char *out, size_t cap);
int metric_value(const Item *item, const char *field);
Summary summarize(const Item *items[], int count, const char *field);
void format_stats(const char *field, const Item *items[], int count, char *out, size_t cap);
void format_report(const Item *items[], int count, char *out, size_t cap);

int store_all(const Store *store, const Item *out[], int max);
void store_init(Store *store);
bool store_has(const Store *store, const char *ident);
bool store_full(const Store *store);
Item *store_get(Store *store, const char *ident);
const Item *store_find(const Store *store, const char *ident);
bool store_insert(Store *store, const Item *item);
bool store_erase(Store *store, const char *ident, Item *out);

void history_init(History *history);
void history_record_add(History *history, const char *ident);
void history_record_update(History *history, const char *ident, const char *field, int old_value);
void history_record_delete(History *history, const Item *item);
bool history_undo(History *history, Store *store, int *action, char *ident);

void do_add(Store *store, History *history, const Tokens *args, char *out, size_t cap);
void do_update(Store *store, History *history, const Tokens *args, char *out, size_t cap);
void do_delete(Store *store, History *history, const Tokens *args, char *out, size_t cap);
void do_undo(Store *store, History *history, const Tokens *args, char *out, size_t cap);

void format_mod(const Item *item, char *out, size_t cap);
int filter_by_score(const Item *items[], int count, int min_score, const Item *kept[], int max);
int scan_range(const Item *items[], int count, const char *field, int low, int high,
               const Item *selected[], int max);

int rank_items(const Item *items[], int count, int limit);
void rank_line(int position, const Item *item, char *out, size_t cap);
int recommendations(const Item *item, Tip *tips, int max);

void print_list(const Store *store, const Tokens *args);
void print_rank(const Store *store, const Tokens *args);
void print_stats(const Store *store, const Tokens *args);
void print_scan(const Store *store, const Tokens *args);
void print_recommend(const Store *store, const Tokens *args);
void print_report(const Store *store, const Tokens *args);

#endif
