#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIDE 8
#define MAX_CELLS 36
#define MAX_PUZZLES 256
#define MAX_HISTORY 2048
#define MAX_ID 20
#define MAX_CATEGORY 16
#define INT_LIMIT 2000000000
#define LCG_MOD 2147483647
#define LCG_MULT 48271
#define HIST_SWAP 1
#define HIST_ROTATE 2

typedef struct {
    int kind;
    int first;
    int second;
    int degrees;
} Action;

typedef struct {
    char id[MAX_ID + 1];
    char category[MAX_CATEGORY + 1];
    int rows;
    int cols;
    int n;
    int slots[MAX_CELLS];
    int rotations[MAX_CELLS];
    int history_length;
    Action history[MAX_HISTORY];
} Puzzle;

typedef struct {
    Puzzle items[MAX_PUZZLES];
    int count;
} Store;

int parser_split(char *line, char *tokens[], int max_tokens);
int parser_int(const char *token, int *value);
int parser_in_range(int value, int low, int high);
int parser_valid_id(const char *token);
int parser_valid_category(const char *token);

void store_init(Store *store);
Puzzle *store_find(Store *store, const char *puzzle_id);
Puzzle *store_add(Store *store, const char *puzzle_id, const char *category,
                  int rows, int cols, int seed);
int store_category_count(Store *store);

int analytics_piece_points(Puzzle *puzzle, int piece, int slot);
int analytics_slot_points(Puzzle *puzzle, int slot);
int analytics_puzzle_points(Puzzle *puzzle);
int analytics_completion_pct(Puzzle *puzzle);
int analytics_count_fixed(Puzzle *puzzle);
void analytics_stats(Store *store, int *puzzle_count, int *category_count,
                     int *piece_count, int *solved_count, int *mean, int *median);

void history_record(Puzzle *puzzle, int kind, int first, int second, int degrees);
int history_normalize(int angle);
int history_undo(Puzzle *puzzle, int steps);

int mutations_swap(Puzzle *puzzle, int first, int second);
int mutations_rotate(Puzzle *puzzle, int slot, int degrees);
void mutations_hint(Puzzle *puzzle, int *kind, int *first, int *second, int *gain);
int mutations_solve(Puzzle *puzzle);

void ranking_sort(Puzzle *items[], int count);

void query_print_list(Store *store, const char *category, int has_limit, int limit);

#endif
