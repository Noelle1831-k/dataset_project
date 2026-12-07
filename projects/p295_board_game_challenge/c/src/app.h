#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MIN_DIM 2
#define MAX_ROWS 20
#define MAX_COLS 20
#define MIN_VALUE 1
#define MAX_VALUE 99
#define HISTORY_CAP 256
#define INF_COST (1 << 30)
#define SCENARIO_MIN 1
#define SCENARIO_MAX 5
#define MAX_TOKEN 16
#define REPLY_CAP 8192

typedef struct {
    int rows;
    int cols;
    int scenario;
    int cost[MAX_ROWS][MAX_COLS];
    int tok[MAX_ROWS][MAX_COLS];
    int vis[MAX_ROWS][MAX_COLS];
    int pr;
    int pc;
    int energy;
    int turn;
    int score;
    int placed;
    int collected;
    int undos;
} Board;

typedef struct {
    Board *frames;
    int top;
} History;

/* parser */
int tokenize(const char *line, char (*tokens)[MAX_TOKEN], int max_tokens);
bool parse_int(const char *text, int *out);
int parse_args(char (*tokens)[MAX_TOKEN], int count, int expected, int *out);
void verb_of(char (*tokens)[MAX_TOKEN], int count, char *out, size_t cap);
bool in_board(int rows, int cols, int r, int c);
int clamp_int(int value, int low, int high);
bool valid_dimension(int value, int maximum);
bool valid_value(int value);

/* store */
int cell_cost(int r, int c, int scenario);
int start_energy(int scenario);
int cell_count(const Board *board);
void init_board(Board *board, int scenario, int rows, int cols);
int visited_count(const Board *board);
int total_cost(const Board *board);
int max_cost(const Board *board);
void copy_state(Board *dst, const Board *src);

/* history */
bool history_init(History *hist);
void history_free(History *hist);
void history_clear(History *hist);
int history_depth(const History *hist);
bool history_push(History *hist, const Board *board);
bool history_pop(History *hist, Board *out);
void history_undo(History *hist, Board *board, char *out, size_t cap);

/* mutations */
void init_command(Board *board, History *hist, int scenario, int rows,
                  int cols, char *out, size_t cap);
const char *validate_place(const Board *board, int r, int c, int value);
void do_place(Board *board, History *hist, int r, int c, int value,
              char *out, size_t cap);
const char *validate_move(const Board *board, int dr, int dc);
int collect_token(Board *board, int r, int c);
void do_move(Board *board, History *hist, int dr, int dc,
             char *out, size_t cap);
bool mission_complete(const Board *board);

/* query */
void range_query(const Board *board, int r1, int c1, int r2, int c2,
                 char *out, size_t cap);
void shortest_path(const Board *board, int tr, int tc,
                   char *out, size_t cap);

/* ranking */
int compare_cells(int lr, int lc, int lcost, int rr, int rc, int rcost);
int clamp_rank(int k, int total);
void rank_query(const Board *board, int k, char *out, size_t cap);

/* analytics */
int progress_percent(const Board *board);
int average_cost(const Board *board);
const char *status_of(const Board *board);
void stats_line(const Board *board, char *out, size_t cap);

#endif
