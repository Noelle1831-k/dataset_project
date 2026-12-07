#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_MAX 9
#define TOKEN_MAX 64
#define WORD_MAX 16
#define UNDO_LIMIT 64
#define TEXT_MAX 512

typedef struct Snapshot {
    int board[BOARD_MAX][BOARD_MAX];
    int score;
    int moves;
    int target;
    int level;
    int cleared;
    int moves_used;
    unsigned long long refill_state;
    int last_combo;
    int game_over;
} Snapshot;

typedef struct History {
    Snapshot items[UNDO_LIMIT];
    int count;
} History;

typedef struct Game {
    int n;
    int colors;
    int board[BOARD_MAX][BOARD_MAX];
    int score;
    int moves;
    int target;
    int level;
    int cleared;
    int moves_used;
    unsigned long long refill_state;
    int last_combo;
    int game_over;
    History history;
} Game;

typedef struct MoveInfo {
    int combo;
    int blocks;
    int points;
    int level_up;
} MoveInfo;

typedef struct Candidate {
    int gain;
    int r1;
    int c1;
    int r2;
    int c2;
} Candidate;

int split_words(const char *line, char words[WORD_MAX][TOKEN_MAX]);
int parse_int_strict(const char *text, int *value);
int parse_ints(char words[WORD_MAX][TOKEN_MAX], int start, int available,
               int expected, int *values);
int in_range(int value, int low, int high);
int parse_best(char words[WORD_MAX][TOKEN_MAX], int start, int available,
               int *limit);

int in_bounds(const Game *game, int row, int col);
void create_game(Game *game, int n, int colors, int moves, int target);
Snapshot snapshot_game(const Game *game);
void restore_game(Game *game, const Snapshot *saved);

int find_matches(const int board[BOARD_MAX][BOARD_MAX], int n,
                 int mark[BOARD_MAX][BOARD_MAX]);
int apply_move(Game *game, int r1, int c1, int r2, int c2, MoveInfo *info,
               char *err);

void history_record(Game *game, const Snapshot *saved);
int history_undo(Game *game, Snapshot *restored);
int can_undo(const Game *game);

int query_row(const Game *game, int row, char *line, size_t cap);
int query_col(const Game *game, int col, char *line, size_t cap);
int query_cell(const Game *game, int row, int col, char *line, size_t cap);
int count_color(const Game *game, int color);
int find_color(const Game *game, int color, int *rows, int *cols, int cap);

int immediate_gain(const Game *game, int r1, int c1, int r2, int c2);
int candidate_swaps(const Game *game, Candidate *out, int cap);
int best_moves(const Game *game, int limit,
               char lines[][TEXT_MAX], int max_lines);

int color_counts(const Game *game, int counts[6]);
int mean_color(const Game *game, const int counts[6], int total);
int report_stats(const Game *game, char lines[][TEXT_MAX], int max_lines);

#endif
