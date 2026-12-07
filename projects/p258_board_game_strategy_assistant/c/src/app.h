#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BOARD_SIZE 24
#define MAX_PLAYERS 6
#define MAX_HISTORY 1200
#define MAX_TOKENS 8

typedef struct {
    int pid;
    int pos;
    int energy;
    int score;
    int laps;
    int moves;
} Player;

typedef struct {
    bool initialized;
    int target;
    Player players[MAX_PLAYERS];
    int count;
} GameState;

typedef struct {
    int from;
    int to;
    int gain;
    int lap;
    int energy;
    int score;
    int steps;
    int invest;
} MovePlan;

typedef struct {
    bool ok;
    const char *error;
    MovePlan plan;
    int pid;
} MutationResult;

typedef struct {
    char action[8];
    bool initialized;
    int target;
    Player players[MAX_PLAYERS];
    int count;
} Snapshot;

typedef struct {
    int steps;
    int invest;
    int score;
    int energy;
    char code[8];
} StrategyTip;

typedef struct {
    int count;
    int target;
    int leader;
    int best;
    int sum;
    int avg;
    int median;
    int energy;
    int completed;
} Stats;

typedef struct {
    char command[16];
    char args[MAX_TOKENS][32];
    int argc;
} ParsedLine;

int parse_line(const char *line, ParsedLine *out);
bool parse_int(const char *token, int low, int high, int *value);
bool parse_single(const ParsedLine *parsed, int low, int high, int *value);
bool parse_pair(const ParsedLine *parsed, int la, int ha, int lb, int hb,
                int *first, int *second);

int board_score(int index);
int board_energy(int index);
void player_init(Player *player, int pid);
void state_reset(GameState *state, int player_count, int target);
Player *state_find(GameState *state, int pid);
bool state_remove(GameState *state, int pid);
int state_count(const GameState *state);

bool simulate_move(const Player *player, int steps, int invest, MovePlan *plan);
MutationResult apply_move(GameState *state, int pid, int steps, int invest);
MutationResult drop_player(GameState *state, int pid);

Snapshot capture_state(const GameState *state, const char *action);
void push_history(Snapshot *history, int *depth, const Snapshot *snapshot);
void restore_state(GameState *state, const Snapshot *snapshot);
bool undo_history(Snapshot *history, int *depth, GameState *state, char *action);
void clear_history(int *depth);

void sort_players(Player *players, int count);
bool compare_plans(const MovePlan *left, const MovePlan *right, int target);
bool choose_strategy(const GameState *state, int pid, StrategyTip *tip);

void query_all(const GameState *state, Player *out, int *count);
void query_score(const GameState *state, int minimum, Player *out, int *count);
void query_top(const GameState *state, int amount, Player *out, int *count);
void format_row(const Player *player, char *buffer, size_t size);

int integer_average(int total, int count);
Stats compute_stats(const GameState *state);
void format_stats(const Stats *stats, char *buffer, size_t size);

#endif
