#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STOPS 256
#define MAX_HISTORY 128
#define SID_CAP 32

typedef struct {
    char sid[SID_CAP];
    int pos;
    int r;
    int g;
    int b;
    int a;
} Stop;

typedef struct {
    Stop items[MAX_STOPS];
    int count;
} Store;

typedef struct {
    Store frames[MAX_HISTORY];
    int count;
} History;

typedef struct {
    long long score;
    int pos;
    char sid[SID_CAP];
} RankRow;

void store_init(Store *store);
void store_copy(const Store *source, Store *target);
int store_find(const Store *store, const char *sid);
bool store_add(Store *store, const Stop *stop);
bool store_remove(Store *store, const char *sid);
void store_ordered(const Store *store, Stop *result, int *count);

void history_init(History *history);
void history_push(History *history, const Store *store);
int history_undo(History *history, Store *store);
int history_depth(const History *history);

int tokenize_line(char *line, char *tokens[], int max_tokens);
const char *validate_id(const char *token);
const char *parse_int(const char *token, int low, int high, int *value);

const char *add_stop(Store *store, char *tokens[], int count,
                     char *output, size_t capacity);
const char *set_stop(Store *store, char *tokens[], int count,
                     char *output, size_t capacity);
const char *delete_stop(Store *store, char *tokens[], int count,
                        char *output, size_t capacity);
const char *apply_mutation(Store *store, char *tokens[], int count,
                           char *output, size_t capacity);

const char *undo_last(Store *store, History *history,
                      char *output, size_t capacity);

bool blend_color(const Store *store, int pos, int color[4]);
void print_listing(const Store *store);

long long color_score(const Stop *stop);
void ranked_stops(const Store *store, RankRow *rows, int *count);
const char *format_top(const Store *store, int count,
                       char *output, size_t capacity);

const char *format_stats(const Store *store, char *output, size_t capacity);

#endif
