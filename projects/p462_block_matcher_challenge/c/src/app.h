#ifndef APP_H
#define APP_H

#include <ctype.h>
#include <limits.h>
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define COLOR_COUNT 5
#define MAX_DIM 12
#define MAX_CASCADES 64
#define MAX_SNAPSHOTS 1000
#define MAX_RECORDS 64000
#define MAX_TOKENS 12
#define TOKEN_LEN 64
#define OUT_SIZE 8192

typedef struct {
    char words[MAX_TOKENS][TOKEN_LEN];
    int count;
} TokenList;

typedef struct {
    int move;
    int combo;
    int cleared;
    int gain;
} CascadeRecord;

typedef struct {
    int board[MAX_DIM][MAX_DIM];
    int score;
    int moves;
    int total_cleared;
    int max_combo;
    char status[8];
    int valid_swaps;
    int invalid_swaps;
    int color_counts[COLOR_COUNT];
    int fill_id;
    int cascade_len;
} Snapshot;

typedef struct {
    int rows;
    int cols;
    int moves;
    int level;
    int seed;
    int target;
    int board[MAX_DIM][MAX_DIM];
    int score;
    int total_cleared;
    int max_combo;
    char status[8];
    int valid_swaps;
    int invalid_swaps;
    int color_counts[COLOR_COUNT];
    int fill_id;
    Snapshot snapshots[MAX_SNAPSHOTS];
    int snapshot_count;
    CascadeRecord cascades[MAX_RECORDS];
    int cascade_count;
} Game;

typedef struct {
    int gain;
    int score;
    int moves;
    int combo;
    int cleared;
} SwapData;

typedef struct {
    const char *code;
    SwapData data;
    int ok;
} SwapResult;

typedef struct {
    int gain;
    int removed;
    int combo;
} ResolveResult;

int split_line(char *line, TokenList *tokens);
int parse_int_token(const char *text, long long *value);
int parse_ints(const TokenList *tokens, int expected, long long out[8]);
const char *token_error(const TokenList *tokens, int expected);
int valid_init(long long rows, long long cols, long long moves,
    long long level, long long seed);
int valid_rank(long long k);

void game_init(Game *game, int rows, int cols, int moves, int level, int seed);
int in_bounds(const Game *game, int r, int c);
int get_cell(const Game *game, int r, int c);
void set_cell(Game *game, int r, int c, int color);
int is_active(const Game *game);
const char *status_text(const Game *game);

void push_snapshot(Game *game);
void discard_last(Game *game);
int undo(Game *game);
void record_cascade(Game *game, int move_no, int combo, int cleared, int gain);

int adjacent(int r1, int c1, int r2, int c2);
int detect_matches(const Game *game, int marks[MAX_DIM][MAX_DIM]);
int remove_marked(Game *game, int marks[MAX_DIM][MAX_DIM], int count);
void collapse_and_fill(Game *game);
ResolveResult resolve_cascades(Game *game, int move_no);
SwapResult apply_swap(Game *game, int r1, int c1, int r2, int c2);

const char *bounds_error(const Game *game, int r, int c);
void cell_query(const Game *game, int r, int c, char *out, size_t cap);
void state_query(const Game *game, char *out, size_t cap);

void rank_query(const Game *game, int limit, char *out, size_t cap);

void stats_text(const Game *game, char *out, size_t cap);

void dispatch(Game *game, int *has_game, const TokenList *tokens,
    char *out, size_t cap, int *stop);

#endif
