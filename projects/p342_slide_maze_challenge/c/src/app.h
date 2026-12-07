#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEVELS 50
#define MAX_DIM 50
#define MAX_HISTORY 100
#define ID_SIZE 33

typedef struct {
    char grid[MAX_DIM][MAX_DIM + 1];
    int px;
    int py;
    int status;
    int moves;
    int score;
    int stars;
    int traps;
} Snapshot;

typedef struct {
    char id[ID_SIZE];
    int rows;
    int cols;
    char grid[MAX_DIM][MAX_DIM + 1];
    int px;
    int py;
    int status;
    int moves;
    int score;
    int stars;
    int traps;
    Snapshot history[MAX_HISTORY];
    int hcount;
} Level;

typedef struct {
    Level levels[MAX_LEVELS];
    int count;
} Store;

int line_split(char *line, char *tokens[], int max_tokens);
int parse_int(const char *token, int low, int high);
int valid_id(const char *token);
int parse_dir(const char *token);

Store *store_new(void);
void store_free(Store *store);
Level *store_find(Store *store, const char *ident);
int store_add(Store *store, const char *ident, int rows, int cols,
              char *cells[]);
int store_delete(Store *store, const char *ident);
int store_count(Store *store);

void history_push(Level *level);
int history_undo(Level *level);
void apply_move(Level *level, char direction, int steps);

int count_cells(Level *level, char wanted);
void print_state(Level *level);

int rank_cmp(const void *left, const void *right);
Level *rank_best(Store *store);
void print_rank(Store *store, int top_k);

int trunc_div(int value, int divisor);
void print_stats(Store *store);

#endif
