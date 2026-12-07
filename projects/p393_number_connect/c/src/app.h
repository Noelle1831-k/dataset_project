#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DIM 20
#define MAX_CELLS 400
#define MAX_HISTORY 2048
#define MAX_TOKENS 8
#define ACTION_SET 1
#define ACTION_STEP 2

typedef struct {
    int r;
    int c;
} Pos;

typedef struct {
    int initialized;
    int rows;
    int cols;
    int target;
    int cells[MAX_DIM][MAX_DIM];
    Pos path[MAX_CELLS];
    int path_len;
} Store;

typedef struct {
    int type;
    int r;
    int c;
    int old_value;
} Action;

typedef struct {
    Action items[MAX_HISTORY];
    int len;
    int undos;
    int steps;
} History;

typedef struct {
    int rank;
    int r;
    int c;
    int value;
    int mobility;
    int distance;
} Candidate;

int tokenize_line(char *line, char *tokens[], int max_tokens);
int parse_int(const char *token, int *out);
int parse_init(char *tokens[], int count, int *rows, int *cols, int *target);
int parse_set(char *tokens[], int count, int *r, int *c, int *value);
int parse_step(char *tokens[], int count, int *r, int *c);
int parse_query(char *tokens[], int count, int *r1, int *c1, int *r2, int *c2);
int parse_top(char *tokens[], int count, int *limit);

void store_reset(Store *store, int rows, int cols, int target);
int store_in_bounds(const Store *store, int r, int c);
int store_get(const Store *store, int r, int c);
int store_put(Store *store, int r, int c, int value);
int store_path_contains(const Store *store, int r, int c);
int store_path_last(const Store *store, Pos *out);
int store_push_path(Store *store, int r, int c);
int store_pop_path(Store *store);
int store_path_sum(const Store *store);

const char *apply_set(Store *store, History *hist, int r, int c, int value);
const char *apply_step(Store *store, History *hist, int r, int c);

void history_init(History *hist);
void history_clear(History *hist);
int history_can_push(const History *hist);
int history_record_set(History *hist, int r, int c, int old_value);
int history_record_step(History *hist, int r, int c, int value);
const char *history_undo_last(Store *store, History *hist, int *kind);

int query_range_stats(const Store *store, int r1, int c1, int r2, int c2,
                      int *count, int *total, int *smallest, int *largest);
int query_next_value(const Store *store);
int query_collect_candidates(const Store *store, Candidate *out, int max_count);
int query_mobility(const Store *store, int r, int c, int following);
int query_count_occupied(const Store *store);

int rank_center_distance(const Store *store, int r, int c);
int rank_candidates(const Store *store, int limit, Candidate *out, int max_count);

int analytics_complete(const Store *store);
int analytics_score(const Store *store);
int analytics_placed(const Store *store);
int analytics_average(const Store *store);
void analytics_stats(const Store *store, const History *hist, int values[10]);

#endif
