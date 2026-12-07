#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_W 10
#define MAX_H 10
#define MAX_CELLS 100
#define MAX_HISTORY 1000
#define MAX_TOKENS 16
#define TOKEN_LEN 32
#define MAX_CANDIDATES 200

typedef struct {
    char items[MAX_TOKENS][TOKEN_LEN];
    int count;
} TokenList;

typedef struct {
    int board[MAX_CELLS];
    int seed;
    int moves;
    int score;
    int cleared;
    int combo;
    int max_combo;
    int status;
} Snapshot;

typedef struct {
    bool active;
    int w;
    int h;
    int colors;
    int seed;
    int moves_left;
    int target;
    int score;
    int cleared;
    int combo;
    int max_combo;
    int status;
    int board[MAX_CELLS];
    Snapshot history[MAX_HISTORY];
    int history_count;
} Game;

typedef struct {
    int r1;
    int c1;
    int r2;
    int c2;
    int matches;
} Candidate;

typedef struct {
    const char *code;
    int removed;
    int gained;
    int chain;
    int score;
    int moves;
    int status;
    bool ok;
} SwapResult;

void tokenize_line(const char *line, TokenList *tokens);
bool parse_int_token(const char *token, int *value);
int parse_many_int_tokens(const TokenList *tokens, int *values, int capacity);
void upper_text(char *text);

void reset_game(Game *game, int w, int h, int colors, int seed, int moves, int target);
int cell_index(const Game *game, int r, int c);
bool in_bounds(const Game *game, int r, int c);
int get_cell(const Game *game, int r, int c);
void put_cell(Game *game, int r, int c, int value);
int next_color(Game *game);
Snapshot snapshot_game(const Game *game);
void restore_game(Game *game, const Snapshot *snap);
void color_counts(const Game *game, int *counts);

void push_snapshot(Game *game, const Snapshot *snap);
void record_snapshot(Game *game);
int history_depth(const Game *game);
bool has_undo(const Game *game);
const char *undo_game(Game *game);

int mark_matches(const int *board, int w, int h, int *indices);
int count_matches(const int *board, int w, int h);
int available_swaps(const Game *game, Candidate *candidates, int capacity);

Candidate best_swap(const Candidate *candidates, int count);
int rank_colors(const int *counts, int count, int *order);
int top_color(const int *counts, int count);

void update_status(Game *game);
void resolve_cascades(Game *game, int *removed, int *gained, int *chain);
const char *attempt_swap(Game *game, int r1, int c1, int r2, int c2, SwapResult *result);
const char *paint_cell(Game *game, int r, int c, int color);

const char *status_name(int code);
void format_state_header(const Game *game, char *buffer, size_t capacity);
void format_row(const Game *game, int r, char *buffer, size_t capacity);
void format_stats_header(const Game *game, char *buffer, size_t capacity);
void format_colors_line(const Game *game, char *buffer, size_t capacity);
void format_scan_line(const Candidate *candidates, int count, char *buffer, size_t capacity);

#endif
