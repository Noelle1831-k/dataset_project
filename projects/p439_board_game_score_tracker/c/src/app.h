#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 8
#define MAX_HISTORY 1024
#define MAX_NAME 17
#define MAX_GAME 21
#define MAX_TOKENS 20
#define ACT_SCORE 0
#define ACT_RULE 1

enum {
    E_OK = 0,
    E_ARG,
    E_UNKNOWN_COMMAND,
    E_NOT_INITIALIZED,
    E_UNKNOWN_PLAYER,
    E_DUPLICATE_PLAYER,
    E_NO_HISTORY,
    E_TOO_MANY_PLAYERS
};

typedef struct Player {
    char name[MAX_NAME];
    int total;
    int plays;
    int best;
    int last;
} Player;

typedef struct Action {
    int kind;
    int index;
    int prev_total;
    int prev_plays;
    int prev_best;
    int prev_last;
    bool prev_enabled;
    int prev_threshold;
    int prev_bonus;
    int prev_turn;
} Action;

typedef struct State {
    char game[MAX_GAME];
    Player players[MAX_PLAYERS];
    int player_count;
    bool initialized;
    bool rule_enabled;
    int threshold;
    int bonus;
    int turn;
    Action history[MAX_HISTORY];
    int history_count;
} State;

int parser_tokenize(char *line, char **tokens, int max_tokens);
int parser_int(const char *token, int low, int high, int *out);
int parser_name(const char *token, int limit);

int store_find_player(const State *state, const char *name);
int store_total_score(const State *state);
void store_reset(State *state, const char *game, char **names, int count);

Action history_score_action(int index, const Player *player, int turn);
Action history_rule_action(const State *state);
void history_push(State *state, Action action);
int history_undo(State *state, int count);

int mutations_init(State *state, const char *game, char **names, int count);
int mutations_score(State *state, const char *name, int raw);
int mutations_set_rule(State *state, int threshold, int bonus);
int mutations_clear_rule(State *state);

int ranking_build(const State *state, int *order);
int ranking_rank_of(const State *state, int index);
int ranking_leader(const State *state);

int query_player(const State *state, const char *name, char *out, size_t cap);
void query_leaderboard(const State *state, int limit, char *out, size_t cap);

int analytics_trunc_div(int numerator, int denominator);
int analytics_lower_median(const int *values, int count);
void analytics_stats(const State *state, char *out, size_t cap);

#endif
