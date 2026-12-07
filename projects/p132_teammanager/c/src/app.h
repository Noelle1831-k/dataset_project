#ifndef TEAMMANAGER_APP_H
#define TEAMMANAGER_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 30
#define MAX_DEPTH 100
#define MAX_ID 16
#define TOKEN_LEN 32
#define TOKEN_MAX 8
#define OUT_LINES 40
#define OUT_LEN 256

typedef struct {
    char id[MAX_ID + 1];
    char role[4];
    int skill;
    int fatigue;
    int salary;
} Player;

typedef struct {
    int budget;
    int roster_limit;
    int tick;
    int points;
    int wins;
    int draws;
    int losses;
    int matches;
    Player players[MAX_PLAYERS];
    int player_count;
} Snapshot;

typedef struct {
    int budget;
    int roster_limit;
    int tick;
    int points;
    int wins;
    int draws;
    int losses;
    int matches;
    Player players[MAX_PLAYERS];
    int player_count;
    Snapshot undo_stack[MAX_DEPTH];
    int undo_count;
} TeamState;

typedef struct {
    char lines[OUT_LINES][OUT_LEN];
    int count;
} Out;

/* parser.c */
int tokenize(const char *line, char tokens[][TOKEN_LEN], int max_tokens);
int parse_int_arg(const char *text, int low, int high, int *out);
int parse_role(const char *text, char *out);
int valid_id(const char *text);
int arity(int count, int want);
void out_reset(Out *out);
void out_push(Out *out, const char *text);
void out_pushf(Out *out, const char *fmt, ...);

/* store.c */
void new_state(TeamState *state, int budget, int roster_limit);
Player *find_player(TeamState *state, const char *pid);
const Player *find_player_const(const TeamState *state, const char *pid);
void make_player(Player *out, const char *pid, const char *role, int skill, int salary);
int role_weight(const char *role);
int player_power(const Player *player);
int team_power(const TeamState *state);
int role_count(const TeamState *state, const char *role);
void clone_state(const TeamState *state, Snapshot *snap);

/* history.c */
void history_reset(TeamState *state);
void history_push(TeamState *state);
int history_pop(TeamState *state, Snapshot *out);
int history_restore(TeamState *state, const Snapshot *snap);
int history_depth(const TeamState *state);

/* mutations.c */
void cmd_init(TeamState *state, char tokens[][TOKEN_LEN], int count, Out *out);
void cmd_sign(TeamState *state, char tokens[][TOKEN_LEN], int count, Out *out);
void cmd_train(TeamState *state, char tokens[][TOKEN_LEN], int count, Out *out);
void cmd_release(TeamState *state, char tokens[][TOKEN_LEN], int count, Out *out);
void cmd_match(TeamState *state, char tokens[][TOKEN_LEN], int count, Out *out);
void cmd_undo(TeamState *state, char tokens[][TOKEN_LEN], int count, Out *out);

/* query.c */
void render_player(const Player *player, char *buffer, size_t size);
void listing(const TeamState *state, Out *out);
void cmd_query(TeamState *state, char tokens[][TOKEN_LEN], int count, Out *out);
void cmd_state(TeamState *state, char tokens[][TOKEN_LEN], int count, Out *out);

/* ranking.c */
int better(const Player *left, const Player *right);
int select_top(const Player *players, int player_count, int limit, Player *picked);
void ranking_view(const TeamState *state, int limit, Out *out);

/* analytics.c */
void cmd_stats(TeamState *state, char tokens[][TOKEN_LEN], int count, Out *out);

#endif
