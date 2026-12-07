#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

#define MAX_ID 32
#define TOKEN_TEXT 64
#define MAX_TOKENS 16
#define STORE_CAPACITY 2048

typedef struct {
    char id[MAX_ID + 1];
    int duration_ms;
    int quality;
    int cuts;
    int cut_ms;
    int transition_ms;
    int boost;
    int edits;
} Item;

typedef struct {
    Item **items;
    size_t count;
    size_t capacity;
} Store;

typedef struct {
    char op[8];
    char id[MAX_ID + 1];
    bool has_previous;
    Item previous;
} Snapshot;

typedef struct {
    Snapshot *stack;
    size_t count;
    size_t capacity;
} History;

typedef struct {
    char words[MAX_TOKENS][TOKEN_TEXT];
    int count;
} Tokens;

typedef struct {
    int count;
    int edited;
    int sum;
    int avg;
    int median;
    int min_score;
    int max_score;
    char top[MAX_ID + 1];
} Stats;

void split_line(const char *line, Tokens *tokens);
int parse_int(const char *token, int low, int high, int *out);
int valid_id(const char *token);
int token_arity(const Tokens *tokens, int expected);

void store_init(Store *store);
void store_free(Store *store);
Item make_item(const char *id, int duration_ms, int quality, int cuts);
int store_insert(Store *store, const Item *item);
int store_contains(const Store *store, const char *id);
Item *store_find(Store *store, const char *id);
int store_replace(Store *store, const Item *item);
int store_remove(Store *store, const char *id);
int clamp_int(int value, int low, int high);

void history_init(History *history);
void history_free(History *history);
void history_push(History *history, const char *op, const char *id,
                  const Item *previous);
int history_pop(History *history, Snapshot *out);

int score_of(const Item *item);
int ranked_clips(const Store *store, int wanted, Item *out, int out_cap);

void add_clip(Store *store, History *history, const char *id, int duration_ms,
              int quality, int cuts, char *out, size_t out_cap);
void edit_clip(Store *store, History *history, const char *id, int cut_ms,
               int transition_ms, int boost, char *out, size_t out_cap);
void delete_clip(Store *store, History *history, const char *id, char *out,
                 size_t out_cap);
void undo_clip(Store *store, History *history, char *out, size_t out_cap);

int list_clips(const Store *store, int min_score, Item *out, int out_cap);
void clip_row(const Item *item, char *out, size_t out_cap);

void build_stats(const Store *store, Stats *stats);
void format_stats(const Stats *stats, char *out, size_t out_cap);

#endif
