#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CELL 9
#define MAX_BOARD 100
#define MAX_STEPS 3
#define MAX_RESOURCE 1000000
#define TOKEN_LEN 24
#define MAX_TOKENS 8
#define ID_LEN 17

enum {
    KIND_NONE = 0,
    KIND_SEED = 1,
    KIND_ADD = 2,
    KIND_MOVE = 3,
    KIND_ACT = 4
};

typedef struct {
    char id[ID_LEN];
    int pos;
    int res;
    int score;
} Player;

typedef struct {
    int kind;
    char id[ID_LEN];
    int pos;
    int res;
    int score;
    int cell;
    int value;
} HistoryEntry;

typedef struct {
    int n;
    int cells[MAX_BOARD];
    Player *players;
    int player_count;
    int player_cap;
    HistoryEntry *history;
    int history_count;
    int history_cap;
    int tick;
    int consumed;
    bool ready;
} GameState;

int tokenize(const char *line, char tokens[][TOKEN_LEN], int max_tokens);
bool is_identifier(const char *token);
bool parse_integer(const char *token, long long *out);
bool parse_positive(const char *token, int low, int high, int *out);
void command_of(char tokens[][TOKEN_LEN], int count, char *out);
int clamp_int(int value, int low, int high);

void new_state(GameState *state);
void free_state(GameState *state);
bool reset_state(GameState *state, int n);
bool is_ready(const GameState *state);
bool in_bounds(const GameState *state, int pos);
Player *get_player(GameState *state, const char *pid);
int player_count(const GameState *state);
bool add_player(GameState *state, const char *pid, int pos, int res);
bool remove_player(GameState *state, const char *pid);
int sorted_ids(const GameState *state, const char *ids[], int cap);
int cell_value(const GameState *state, int pos);
void set_cell(GameState *state, int pos, int value);
int collect_cell(GameState *state, int pos);
bool board_capacity_ok(int n);

void cmd_init(GameState *state, char tokens[][TOKEN_LEN], int count);
void cmd_seed(GameState *state, char tokens[][TOKEN_LEN], int count);
void cmd_add(GameState *state, char tokens[][TOKEN_LEN], int count);
void cmd_move(GameState *state, char tokens[][TOKEN_LEN], int count);
void cmd_act(GameState *state, char tokens[][TOKEN_LEN], int count);

bool history_push(GameState *state, const HistoryEntry *entry);
void cmd_undo(GameState *state, char tokens[][TOKEN_LEN], int count);

void cmd_query(GameState *state, char tokens[][TOKEN_LEN], int count);
void cmd_cells(GameState *state, char tokens[][TOKEN_LEN], int count);
void print_player_state(const Player *player);
int cell_at(const GameState *state, int pos);
int active_players(const GameState *state, Player *out, int cap);

void cmd_eval(GameState *state, char tokens[][TOKEN_LEN], int count);
void cmd_rank(GameState *state, char tokens[][TOKEN_LEN], int count);
int candidate_score(const GameState *state, const Player *player, int step, bool *feasible);

void cmd_stats(GameState *state, char tokens[][TOKEN_LEN], int count);

void dispatch(GameState *state, char tokens[][TOKEN_LEN], int count, const char *name);

#endif
