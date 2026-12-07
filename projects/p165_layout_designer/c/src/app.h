#ifndef LAYOUT_APP_H
#define LAYOUT_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SHAPES 512
#define UNDO_MAX 64
#define COORD_MAX 100000
#define LAYOUT_SIZE_MAX 100000
#define GRID_MAX 4096
#define LAYER_MAX 9
#define LAYER_SLOTS 10
#define MAX_TOKEN_LEN 9
#define ID_MAX_LEN 16
#define TOKEN_MAX 64
#define TOKEN_CAP 32
#define NAME_MAX 16

#define OK_STATUS 0
#define SYNTAX_STATUS 1
#define RANGE_STATUS 2

typedef struct {
    char id[ID_MAX_LEN + 1];
    int x;
    int y;
    int w;
    int h;
    int layer;
} Shape;

typedef struct {
    char name[NAME_MAX];
    int grid;
    int count;
    Shape shapes[MAX_SHAPES];
} Snapshot;

typedef struct {
    int grid;
    int count;
    Shape shapes[MAX_SHAPES];
    int undo_count;
    int undo_head;
    Snapshot undo[UNDO_MAX];
} State;

void store_init(State *state);
int find_index(const State *state, const char *target);
long long area_of(const Shape *item);
bool bbox_contains(const Shape *item, int x, int y, int w, int h);
bool boxes_overlap(const Shape *first, const Shape *second);

int tokenize(const char *line, char tokens[][TOKEN_MAX], int cap);
void command_name(char tokens[][TOKEN_MAX], int count, char *out);
int parse_int(const char *tok, int lo, int hi, int *value);
bool valid_id(const char *tok);
const char *int_error(int status);

void history_push(State *state, const char *name);
int history_undo(State *state, char *name_out);
int history_depth(const State *state);

void apply_grid(State *state, char tokens[][TOKEN_MAX], int count);
void apply_define(State *state, char tokens[][TOKEN_MAX], int count);
void apply_move(State *state, char tokens[][TOKEN_MAX], int count);
void apply_resize(State *state, char tokens[][TOKEN_MAX], int count);
void apply_align(State *state, char tokens[][TOKEN_MAX], int count);

int select_ids(const State *state, int x, int y, int w, int h, char ids[][ID_MAX_LEN + 1]);
void print_select(char ids[][ID_MAX_LEN + 1], int count);
void apply_select(State *state, char tokens[][TOKEN_MAX], int count);
void apply_export(State *state, char tokens[][TOKEN_MAX], int count);

int rank_compare(const void *first, const void *second);
void apply_top(State *state, char tokens[][TOKEN_MAX], int count);

long long total_area(const State *state);
const char *extremum(const State *state, bool want_max);
int overlap_count(const State *state);
void format_layer_histogram(const State *state, char *buffer, size_t size);
void apply_stats(State *state, char tokens[][TOKEN_MAX], int count);

#endif
