#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SHAPES 2048
#define MAX_HISTORY 1000

typedef struct {
    long long id;
    long long layer;
    long long x;
    long long y;
    long long w;
    long long h;
    long long color;
    long long opacity;
} Shape;

typedef enum {
    HIST_ADD,
    HIST_UPDATE,
    HIST_DELETE
} HistoryKind;

typedef struct {
    HistoryKind kind;
    long long id;
    size_t index;
    Shape before;
} HistoryEntry;

typedef struct {
    Shape shapes[MAX_SHAPES];
    size_t count;
    HistoryEntry history[MAX_HISTORY];
    size_t history_count;
} State;

bool parse_integer(const char *text, long long *out);
int tokenize(char *line, char **tokens, int max_tokens);
void uppercase(char *text);
bool parse_args(char **args, int count, long long values[], int expected);
bool in_range(long long value, long long low, long long high);

void store_init(State *state);
Shape shape_make(long long id, long long layer, long long x, long long y, long long w, long long h, long long color, long long opacity);
long long shape_area(const Shape *shape);
int store_find(const State *state, long long id);
Shape *store_get(State *state, long long id);
bool store_insert(State *state, size_t index, const Shape *shape);
bool store_remove(State *state, size_t index);

void record_add(State *state, long long id);
void record_update(State *state, const Shape *before);
void record_delete(State *state, size_t index, const Shape *before);
void history_undo(State *state);

void mutation_add(State *state, char **args, int count);
void mutation_set(State *state, char **args, int count);
void mutation_del(State *state, char **args, int count);

void query_list(State *state, char **args, int count);

void ranking_top(State *state, char **args, int count);

void analytics_stats(State *state, char **args, int count);

#endif
