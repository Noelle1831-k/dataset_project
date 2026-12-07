#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXR 6
#define MAXC 6
#define MAX_ABS 1000000
#define MAX_TOK 16
#define OUT_SIZE 160
#define MAX_HIST 1024
#define KIND_SET 1
#define KIND_CLICK 2

typedef struct {
    int rows;
    int cols;
    int active;
    int cell[MAXR][MAXC];
} Board;

typedef struct {
    int kind;
    int r;
    int c;
    int prev;
} Entry;

typedef struct {
    Entry items[MAX_HIST];
    int size;
} History;

typedef struct {
    long long presses;
    long long sets;
    long long undos;
    long long solves;
} Stats;

typedef struct {
    int r;
    int c;
} Cell;

typedef struct {
    Cell items[MAXR * MAXC];
    int size;
} PressList;

int dims_ok(int rows, int cols);

void board_init(Board *b, int rows, int cols);
int board_inside(const Board *b, int r, int c);
int board_get(const Board *b, int r, int c);
void board_put(Board *b, int r, int c, int value);
void board_toggle(Board *b, int r, int c);
void board_press(Board *b, int r, int c);
int board_on_count(const Board *b);

int tokenize(char *line, char *toks[], int max_toks);
int parse_int(const char *tok, int *out);

void hist_clear(History *h);
int hist_size(const History *h);
void hist_record_set(History *h, int r, int c, int prev);
void hist_record_click(History *h, int r, int c);
int hist_undo(History *h, Board *b);

void stats_reset(Stats *s);

void do_init(Board *b, History *h, Stats *s, int rows, int cols, char *out);
void do_set(Board *b, History *h, Stats *s, int r, int c, int value, char *out);
void do_click(Board *b, History *h, Stats *s, int r, int c, char *out);
void do_undo(Board *b, History *h, Stats *s, char *out);

void query_count_report(const Board *b, char *out);
void query_render_state(const Board *b);

void apply_press(int grid[MAXR][MAXC], int rows, int cols, int r, int c);
int chase(const int grid[MAXR][MAXC], int rows, int cols, int mask, PressList *out);
int solve_board(const Board *b, PressList *out);

long long analytics_energy(const Board *b);
void analytics_eval_report(const Board *b, char *out);
void analytics_stats_report(const Board *b, const History *h, const Stats *s, char *out);

#endif
