#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SHAPES 1000
#define MAX_HISTORY 2000
#define MAX_TOKENS 16
#define MAX_TOKEN_LEN 64
#define MAX_ID_LEN 24
#define MAX_INT 1000000000LL

typedef struct {
    char id[32];
    char kind[8];
    long long x;
    long long y;
    long long w;
    long long h;
    int rot;
    int skew;
    long long area;
} Shape;

typedef struct {
    char type[8];
    Shape shape;
} HistoryRec;

typedef struct {
    long long cw;
    long long ch;
    Shape shapes[MAX_SHAPES];
    int count;
    HistoryRec history[MAX_HISTORY];
    int hcount;
} State;

typedef struct {
    long long count;
    long long total;
    long long average;
    long long maximum;
    long long minimum;
    long long rect;
    long long circle;
    long long tri;
    long long rotated;
    long long skewed;
    long long undo;
} Stats;

int tokenize_line(const char *line, char toks[][MAX_TOKEN_LEN], int max_tokens);
int parse_integer(const char *text, long long *value);
int valid_id(const char *text);
int valid_kind(const char *text);
int valid_op(const char *text);
int in_range(long long value, long long low, long long high);

void state_init(State *state, long long width, long long height);
int find_index(const State *state, const char *id);
long long shape_area(const Shape *shape);
void refresh_area(Shape *shape);
int add_shape(State *state, const Shape *shape);
int remove_at(State *state, int index, Shape *removed);
int count_kind(const State *state, const char *kind);
int kind_index(const char *kind);

int cmd_canvas(State *state, char toks[][MAX_TOKEN_LEN], int n);
int cmd_def(State *state, char toks[][MAX_TOKEN_LEN], int n);
int cmd_apply(State *state, char toks[][MAX_TOKEN_LEN], int n);
int cmd_delete(State *state, char toks[][MAX_TOKEN_LEN], int n);

void record(State *state, const char *action, const Shape *shape);
int undo(State *state, HistoryRec *rec);
int cmd_undo(State *state, char toks[][MAX_TOKEN_LEN], int n);

int by_id(State *state, Shape *rows[], int cap);
void print_shape(const Shape *shape);
int cmd_list(State *state, char toks[][MAX_TOKEN_LEN], int n);
int cmd_find(State *state, char toks[][MAX_TOKEN_LEN], int n);
int cmd_intersect(State *state, char toks[][MAX_TOKEN_LEN], int n);
int dispatch_query(State *state, char toks[][MAX_TOKEN_LEN], int n);

int ordered(State *state, const char *kind, Shape *rows[], int cap);
int cmd_rank(State *state, char toks[][MAX_TOKEN_LEN], int n);

void summarize(const State *state, Stats *stats);
int cmd_stats(State *state, char toks[][MAX_TOKEN_LEN], int n);
int dispatch(State *state, char toks[][MAX_TOKEN_LEN], int n);
int run(FILE *input);

#endif
