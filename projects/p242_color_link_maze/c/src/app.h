#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DIM 20
#define MAX_COLOR 9
#define MAX_PATH 400
#define MAX_ANCHORS 64
#define MAX_TOKEN 64
#define MAX_TOKENS 1024
#define KIND_NODE 0
#define KIND_LINK 1

typedef struct {
    int r;
    int c;
} Coord;

typedef struct {
    int color;
    int r;
    int c;
} Anchor;

typedef struct {
    int kind;
    int color;
    int count;
    Coord cells[MAX_PATH];
    int prev[MAX_PATH];
} HistoryEntry;

typedef struct {
    int rows;
    int cols;
    bool inited;
    int cells[MAX_DIM * MAX_DIM];
    Anchor anchors[MAX_ANCHORS];
    int anchor_count;
    Coord links[MAX_COLOR + 1][MAX_PATH];
    int link_len[MAX_COLOR + 1];
    HistoryEntry history[MAX_PATH];
    int history_count;
} Store;

int tokenize(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
bool parse_int(const char *tok, long long *out);
bool parse_args(char tokens[][MAX_TOKEN], int n, int start, int count,
                long long out[]);
bool in_range(long long value, long long low, long long high);
bool dim_ok(long long value);
bool color_ok(long long value);
bool cell_ok(int rows, int cols, long long r, long long c);
bool parse_path(char tokens[][MAX_TOKEN], int n, int start, int need,
                Coord out[], int *count);

void store_init(Store *store);
void store_reset(Store *store, int rows, int cols);
int store_index(const Store *store, int r, int c);
int store_get(const Store *store, int r, int c);
void store_put(Store *store, int r, int c, int color);
int store_anchor_count(const Store *store, int color);
bool store_add_anchor(Store *store, int color, int r, int c);
bool store_remove_anchor(Store *store, int color, int r, int c);
int store_anchors_of(const Store *store, int color, Coord out[]);
bool store_has_link(const Store *store, int color);
void store_set_link(Store *store, int color, const Coord path[], int count);
void store_clear_link(Store *store, int color);
int store_link_len(const Store *store, int color);
int store_covered(const Store *store);
int store_color_cells(const Store *store, int color, Coord out[]);
void store_push_history(Store *store, const HistoryEntry *entry);
bool store_pop_history(Store *store, HistoryEntry *entry);

bool same_cell(const Coord *a, const Coord *b);
bool duplicate_cell(const Coord coords[], int count);
bool gap_cell(const Coord coords[], int count);
void apply_node(Store *store, long long color, long long r, long long c);
void apply_link(Store *store, long long color, const Coord coords[], int count);

void history_push_node(Store *store, int color, int r, int c);
void history_push_link(Store *store, int color, const Coord cells[],
                       const int prev[], int count);
bool history_undo(Store *store, char out[], size_t cap);

void handle_query(Store *store, char tokens[][MAX_TOKEN], int n);

int rank_colors(const Store *store, int top_k, int out[]);
void format_top(const Store *store, int top_k, char out[], size_t cap);

int pending_count(const Store *store);
int link_component(const Store *store);
int compute_score(const Store *store);
void format_stats(const Store *store, char out[], size_t cap);

void dispatch(Store *store, char tokens[][MAX_TOKEN], int n);
int main(void);

#endif
