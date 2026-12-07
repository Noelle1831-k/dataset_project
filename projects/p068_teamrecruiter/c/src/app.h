#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKEN_LEN 64
#define MAX_POOL 2048
#define MAX_HISTORY 4096
#define MAX_ARGS 16
#define MAX_INT 1000000000LL

typedef struct {
    char id[MAX_TOKEN_LEN];
    char name[MAX_TOKEN_LEN];
    char role[MAX_TOKEN_LEN];
    long long skill;
    long long potential;
    long long cost;
    int signed_flag;
} Player;

typedef struct {
    char action[MAX_TOKEN_LEN];
    Player player;
    long long budget;
    long long skill;
} Action;

typedef struct {
    int initialized;
    long long budget;
    long long cap;
    Player players[MAX_POOL];
    int player_count;
    Action history[MAX_HISTORY];
    int history_count;
} State;

int split_line(char *line, char **tokens, int max_tokens);
bool parse_integer(const char *token, long long *value);
bool parse_nonneg(const char *token, long long *value);
bool parse_positive(const char *token, long long *value);
bool token_ok(const char *token);
bool copy_token(char *dest, const char *source);
bool has_arity(int count, int expected);
void uppercase_token(char *token);
void print_error(const char *code);

void state_reset(State *state, long long budget, long long cap);
Player *find_player(State *state, const char *pid);
int find_player_index(State *state, const char *pid);
bool add_player(State *state, const Player *player);
bool remove_at(State *state, int index);
int roster_count(const State *state);
Player clone_player(const Player *player);

void handle_init(State *state, int argc, char **argv);
void handle_add(State *state, int argc, char **argv);
void handle_sign(State *state, int argc, char **argv);
void handle_release(State *state, int argc, char **argv);
void handle_train(State *state, int argc, char **argv);

void record_action(State *state, const char *action, const Player *player,
                   long long previous_budget, long long previous_skill);
void handle_undo(State *state, int argc, char **argv);

bool matches_query(const Player *player, const char *role,
                   long long minimum_skill, long long maximum_cost);
void handle_query(State *state, int argc, char **argv);

long long score_of(const Player *player);
void handle_rank(State *state, int argc, char **argv);

void handle_stats(State *state, int argc, char **argv);

#endif
