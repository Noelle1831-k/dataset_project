#ifndef APP_H
#define APP_H

#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 10
#define MAX_CELLS 100
#define MAX_HISTORY 512
#define MAX_TOKENS 8
#define MAX_CANDIDATES 5000

typedef struct Snapshot {
    int rows;
    int cols;
    int board[MAX_SIZE][MAX_SIZE];
    int score;
    int moves;
    int adds;
    int links;
} Snapshot;

typedef struct Game {
    int rows;
    int cols;
    int initialized;
    int board[MAX_SIZE][MAX_SIZE];
    int score;
    int moves;
    int adds;
    int links;
    int history_count;
    Snapshot history[MAX_HISTORY];
} Game;

typedef struct Candidate {
    int r1;
    int c1;
    int r2;
    int c2;
    int color;
    int steps;
    int gain;
} Candidate;

int split_tokens(char *line, char **tokens, int max_tokens);
int parse_int_token(const char *token, int *value);
int parse_numbers(char **tokens, int count, int *values);
int has_args(int argc, int expected);
int is_color(int value);
void to_upper_text(char *text);
void print_error(const char *code);

void game_init_empty(Game *game);
void game_reset(Game *game, int rows, int cols);
int game_inside(const Game *game, int row, int col);
int game_get(const Game *game, int row, int col);
void game_set(Game *game, int row, int col, int value);
int game_filled(const Game *game);
int game_empty(const Game *game);
int game_color_count(const Game *game, int color);
int game_color_distinct(const Game *game);
void game_snapshot(const Game *game, Snapshot *snap);
void game_restore(Game *game, const Snapshot *snap);

void history_record(Game *game);
void history_undo(Game *game, int argc);

void command_init(Game *game, char **tokens, int argc);
void command_add(Game *game, char **tokens, int argc);
int shortest_path(const Game *game, int r1, int c1, int r2, int c2);
void command_link(Game *game, char **tokens, int argc);

void command_query(Game *game, char **tokens, int argc);
void command_rank(Game *game, char **tokens, int argc);
void command_stats(Game *game, char **tokens, int argc);

#endif
