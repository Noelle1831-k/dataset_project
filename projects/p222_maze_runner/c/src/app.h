#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DIM 60
#define UNREACHABLE (-1)
#define MAX_HISTORY 8192
#define MAX_TOKENS 64
#define MAX_TOKEN_LEN 128
#define OUT_CAP 8192

#define CELL_OPEN 0
#define CELL_WALL 1
#define CELL_STAR 2
#define CELL_EXIT 3

typedef struct {
    bool inited;
    int level;
    int rows;
    int cols;
    int pr;
    int pc;
    int score;
    int ticks;
    int moves;
    int blocked;
    int tot_ticks;
    int tot_moves;
    int tot_blocked;
    int tot_stars;
    int stars;
    bool completed;
    int *grid;
} Game;

typedef struct {
    int pr;
    int pc;
    int score;
    int ticks;
    int moves;
    int blocked;
    bool completed;
    int stars;
    int tot_ticks;
    int tot_moves;
    int tot_blocked;
    int tot_stars;
    int cr;
    int cc;
    int ct;
} Entry;

typedef struct {
    Entry *entries;
    int count;
} History;

typedef struct {
    int dist;
    int r;
    int c;
} StarHit;

typedef struct {
    int count;
    char items[MAX_TOKENS][MAX_TOKEN_LEN];
} Tokens;

void out_clear(char *out);
void out_append(char *out, const char *text);
void out_append_int(char *out, int value);
void split_line(const char *line, Tokens *tokens);
int parse_int_token(const char *token, int *value);
int parse_pair(const Tokens *tokens, int *a, int *b);
int parse_dir(const char *token, int *dr, int *dc);
int parse_cell_type(const char *token);

void game_init(Game *game);
void game_free(Game *game);
int game_index(const Game *game, int r, int c);
bool game_in_bounds(const Game *game, int r, int c);
int game_cell(const Game *game, int r, int c);
void game_put(Game *game, int r, int c, int kind);
void game_reset_level(Game *game, int rows, int cols);
int game_count_stars(const Game *game);
int *game_distances(const Game *game);

void history_init(History *history);
void history_free(History *history);
void history_clear(History *history);
void history_record(History *history, const Game *game, int cr, int cc, int ct);
bool history_undo(History *history, Game *game, char *out);

void cmd_init(Game *game, History *history, const Tokens *tokens, char *out);
void cmd_set(Game *game, const Tokens *tokens, char *out);
void cmd_move(Game *game, History *history, const Tokens *tokens, char *out);
void cmd_next(Game *game, History *history, const Tokens *tokens, char *out);

void cmd_state(const Game *game, const Tokens *tokens, char *out);
void cmd_path(const Game *game, const Tokens *tokens, char *out);
int reachable_stars(const Game *game, StarHit *hits, int limit);

int compare_hits(const void *left, const void *right);
void cmd_nearest(const Game *game, const Tokens *tokens, char *out);

int average_ticks(const Game *game);
void cmd_stats(const Game *game, const Tokens *tokens, char *out);

#endif
