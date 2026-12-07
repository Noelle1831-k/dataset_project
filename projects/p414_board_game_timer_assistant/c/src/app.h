#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

#define MAX_PLAYERS 12
#define MAX_ARGS 8
#define TOKEN_MAX 32
#define PLAYER_NAME_MAX 20
#define HISTORY_LIMIT 128

typedef struct {
    char name[PLAYER_NAME_MAX];
    long long remaining;
    long long used;
    int turns;
} Player;

typedef struct {
    char name[PLAYER_NAME_MAX];
    long long remaining;
    long long used;
    int turns;
} PlayerSnapshot;

typedef struct {
    bool initialized;
    int count;
    long long base_ms;
    long long inc_ms;
    long long alert_ms;
    int active;
    bool paused;
    long long alerts;
    PlayerSnapshot players[MAX_PLAYERS];
} Snapshot;

typedef struct {
    bool initialized;
    int count;
    long long base_ms;
    long long inc_ms;
    long long alert_ms;
    int active;
    bool paused;
    long long alerts;
    Player players[MAX_PLAYERS];
} GameState;

typedef struct {
    char label[16];
    Snapshot snapshot;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[HISTORY_LIMIT];
    int depth;
} History;

typedef struct {
    bool valid;
    char command[16];
    int argc;
    char args[MAX_ARGS][TOKEN_MAX];
} ParsedCommand;

typedef struct {
    int index;
    long long remaining;
    long long used;
    int turns;
} RankRow;

bool parse_integer(const char *text, long long *value);
bool in_range(long long value, long long low, long long high);
bool valid_player_id(long long value, int count);
bool valid_name(const char *text);
bool parse_command(const char *line, ParsedCommand *command);

void game_state_init(GameState *state);
void state_reset(GameState *state, int count, long long base_ms, long long inc_ms, long long alert_ms);
Player *active_player(GameState *state);
Snapshot state_snapshot(const GameState *state);
void state_restore(GameState *state, const Snapshot *snapshot);

void history_clear(History *history);
void history_push(History *history, const char *label, const Snapshot *snapshot);
bool history_undo(GameState *state, History *history, char *label, size_t cap);

void cmd_init(GameState *state, History *history, const ParsedCommand *command, char *out, size_t cap);
void cmd_name(GameState *state, History *history, const ParsedCommand *command, char *out, size_t cap);
void cmd_tick(GameState *state, History *history, const ParsedCommand *command, char *out, size_t cap);
void cmd_pause(GameState *state, History *history, const ParsedCommand *command, char *out, size_t cap);
void cmd_resume(GameState *state, History *history, const ParsedCommand *command, char *out, size_t cap);
void cmd_next(GameState *state, History *history, const ParsedCommand *command, char *out, size_t cap);
void cmd_undo(GameState *state, History *history, const ParsedCommand *command, char *out, size_t cap);

const Player *player_at(const GameState *state, int player_id);
void cmd_status(const GameState *state, const History *history, char *out, size_t cap);

int rank_compare(const void *left, const void *right);
int ranked_players(const GameState *state, RankRow *rows);
void cmd_rank(const GameState *state, char *out, size_t cap);
int best_player(const GameState *state);

long long median_remaining(const GameState *state);
void cmd_stats(const GameState *state, char *out, size_t cap);

#endif
