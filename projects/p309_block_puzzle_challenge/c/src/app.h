#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GRID_MIN 6
#define GRID_MAX 10
#define MAX_HISTORY 1024
#define MAX_LEADERBOARD 4096
#define MAX_ABS_INT 1000000000
#define PIECE_TOTAL 9
#define TOKEN_MAX 64
#define ARG_MAX 20

typedef struct {
    int game;
    int score;
    int steps;
} ScoreEntry;

typedef struct {
    int size;
    int cells[GRID_MAX * GRID_MAX];
    int score;
    int steps;
    int seq_pos;
    int active;
    int lb_len;
} HistoryEntry;

typedef struct {
    int size;
    int grid[GRID_MAX][GRID_MAX];
    int score;
    int steps;
    int seq_pos;
    int game_id;
    int game_counter;
    bool active;
    bool has_game;
    int offset;
    HistoryEntry history[MAX_HISTORY];
    int history_count;
    ScoreEntry leaderboard[MAX_LEADERBOARD];
    int leaderboard_count;
} State;

typedef struct {
    char name[TOKEN_MAX];
    char args[ARG_MAX][TOKEN_MAX];
    int argc;
    bool empty;
} Command;

typedef struct {
    int rows[GRID_MAX];
    int cols[GRID_MAX];
    int row_count;
    int col_count;
    int removed;
} ClearResult;

extern const char *PIECE_NAMES[PIECE_TOTAL];
extern const int PIECE_LENGTHS[PIECE_TOTAL];
extern const int PIECE_CELLS[PIECE_TOTAL][4][2];

int split_tokens(const char *line, char tokens[][TOKEN_MAX], int max_tokens);
bool parse_int(const char *token, int *value);
Command read_command(const char *line);
void new_state(State *state);
void begin_game(State *state, int size);
int offer_index(const State *state, int slot);
int count_filled(const State *state);
const char *piece_name(int index);
void piece_span(int index, int *height, int *width);
void finish_game(State *state);
void cmd_init(State *state, const Command *command);
void cmd_offer(State *state, const Command *command);
ClearResult clear_lines(State *state);
void cmd_place(State *state, const Command *command);
void take_snapshot(State *state);
void restore(State *state, const HistoryEntry *entry);
void cmd_undo(State *state, const Command *command);
void mask_line(const State *state, int row, char *mask);
void cmd_state(State *state, const Command *command);
void cmd_cell(State *state, const Command *command);
int ranked_entries(const State *state, ScoreEntry *ordered);
void cmd_scores(State *state, const Command *command);
void cmd_stats(State *state, const Command *command);

#endif
