#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 64
#define MAX_TOKEN_LEN 64
#define HISTORY_CAP 32

typedef enum {
    SHAPE_RECT = 0,
    SHAPE_CIRCLE = 1,
    SHAPE_TRI = 2,
    SHAPE_POLY = 3
} ShapeKind;

typedef struct {
    long long id;
    ShapeKind kind;
    long long x;
    long long y;
    long long w;
    long long h;
    long long color;
    long long group;
    long long seq;
} Shape;

typedef struct {
    char items[MAX_TOKENS][MAX_TOKEN_LEN];
    int count;
} TokenList;

typedef struct {
    Shape *items;
    int count;
    int cap;
} ShapeTable;

typedef struct {
    Shape *items;
    int count;
} Frame;

typedef struct {
    ShapeTable table;
    long long sequence;
    Frame frames[HISTORY_CAP];
    int depth;
} State;

typedef struct {
    int count;
    long long total;
    long long mean;
    long long minimum;
    long long maximum;
    long long bx0;
    long long by0;
    long long bx1;
    long long by1;
} Stats;

int tokenize_line(const char *line, TokenList *out);
void tokens_slice(const TokenList *src, int start, TokenList *dst);
int parse_int(const char *tok, long long *out);
bool valid_id(long long value);
bool valid_group(long long value);
bool valid_coord(long long value);
bool valid_size(long long value);
bool valid_color(long long value);
int parse_type(const char *tok, ShapeKind *kind);
char parse_axis(const char *tok);
const char *check_shape_args(long long sid, long long x, long long y, long long w,
                             long long h, long long color);
size_t append_text(char *out, size_t cap, size_t used, const char *text);

const char *kind_name(ShapeKind kind);
long long shape_area(const Shape *shape);
void state_init(State *st);
void state_free(State *st);
int table_reserve(ShapeTable *table, int need);
int table_add(ShapeTable *table, const Shape *shape);
int table_assign(ShapeTable *table, const Shape *source, int count);
void table_clear(ShapeTable *table);
Shape *table_find(ShapeTable *table, long long id);
int table_remove(ShapeTable *table, long long id);
void collect_shapes(State *st, long long group, Shape **out, int *count);

void history_push(State *st);
long long history_undo(State *st);

void op_add(State *st, const TokenList *args, char *out, size_t cap);
void op_del(State *st, const TokenList *args, char *out, size_t cap);
void op_move(State *st, const TokenList *args, char *out, size_t cap);
void op_style(State *st, const TokenList *args, char *out, size_t cap);
void op_group(State *st, const TokenList *args, char *out, size_t cap);
void op_align(State *st, const TokenList *args, char *out, size_t cap);

bool query_matches(const Shape *shape, long long group);
const char *parse_group_arg(const TokenList *args, long long *group);
void cmd_list(State *st, const TokenList *args, char *out, size_t cap);

int rank_compare(const void *a, const void *b);
void cmd_rank(State *st, const TokenList *args, char *out, size_t cap);

Stats analytics_compute(Shape **items, int count);
void cmd_stats(State *st, const TokenList *args, char *out, size_t cap);

#endif
