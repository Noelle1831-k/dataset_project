#ifndef MAZE_APP_H
#define MAZE_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LEVEL_COUNT 5
#define HISTORY_CAPACITY 2048
#define RUN_CAPACITY 512
#define MAX_RANK 100
#define TOKEN_LEN 96
#define TOKEN_CAPACITY 32
#define MAP_LINE_LEN 128
#define MAP_CAPACITY 32

typedef struct {
    int run_id;
    int level;
    int ticks;
    int moves;
} Run;

typedef struct {
    int level;
    int rows;
    int cols;
    char grid[27][27];
    int start_row;
    int start_col;
    int exit_row;
    int exit_col;
} Maze;

typedef struct {
    int level;
    int row;
    int col;
    int ticks;
    int moves;
    int completed;
    int active;
    int run_count;
} Snapshot;

typedef struct {
    int level;
    int row;
    int col;
    int ticks;
    int moves;
    int completed;
    int active;
    Maze levels[LEVEL_COUNT];
    Run runs[RUN_CAPACITY];
    int run_count;
    Snapshot history[HISTORY_CAPACITY];
    int history_count;
} Game;

int split_line(char *line, char tokens[][TOKEN_LEN], int capacity);
int parse_integer(const char *token, long long *value);
int parse_command(char tokens[][TOKEN_LEN], int count, char *name, char *error);
int parse_level(const char *token, int *level);
int parse_direction(const char *token, char *direction);
int parse_positive(const char *token, int maximum, int *value);

Run make_run(int id, int level, int ticks, int moves);
void init_maze(Maze *maze, int level);
void init_game(Game *game);
const Maze *current_maze(const Game *game);
char cell_char(const Game *game, int row, int col);

Snapshot make_snapshot(const Game *game);
void restore_snapshot(Game *game, const Snapshot *saved);
void history_push(Game *game);
int history_depth(const Game *game);
int history_undo(Game *game);
void history_clear(Game *game);

void start_level(Game *game, const char *token, char *output, size_t size);
void move_player(Game *game, const char *token, char *output, size_t size);
void state_line(const Game *game, char *output, size_t size);
int map_region(Game *game, char tokens[][TOKEN_LEN], int count,
               char lines[][MAP_LINE_LEN], int capacity);
int rank_lines(Game *game, const char *token, char lines[][MAP_LINE_LEN], int capacity);
void stats_line(const Game *game, char *output, size_t size);

#endif
