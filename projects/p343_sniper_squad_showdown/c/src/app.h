#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SNIPERS 24
#define MAX_TARGETS 32
#define MAX_HISTORY 64
#define ALERT_LIMIT 12
#define MAX_TOKENS 12
#define TOKEN_MAX 64
#define MAX_OUT 512
#define OUT_LINE 128

struct Sniper {
    char id[13];
    char rifle[5];
    char target[13];
    char approach[9];
    char status[8];
    int skill;
    int x;
    int y;
    int ammo;
    int kills;
    int misses;
    int score;
    int prep;
    int prep0;
    bool planned;
};
typedef struct Sniper Sniper;

struct Target {
    char id[13];
    char state[11];
    int x;
    int y;
    int value;
    int armor;
};
typedef struct Target Target;

struct State {
    char mission[17];
    char status[12];
    int difficulty;
    int tick_limit;
    int tick;
    int alert;
    Sniper snipers[MAX_SNIPERS];
    int sniper_count;
    Target targets[MAX_TARGETS];
    int target_count;
};
typedef struct State State;

struct Out {
    char lines[MAX_OUT][OUT_LINE];
    int count;
};
typedef struct Out Out;

void out_add(Out *out, const char *line);
int parser_tokenize(const char *line, char toks[MAX_TOKENS][TOKEN_MAX], int max_tokens);
bool parser_parse_int(const char *text, long long *value);
bool parser_parse_range(const char *text, int low, int high, int *value);
bool parser_is_ident(const char *text);
bool parser_is_mission(const char *text);
bool parser_in_set(const char *text, const char *const *allowed, int count);

void store_new_state(State *state);
void store_make_sniper(Sniper *out, const char *sid, int skill, const char *rifle, int x, int y);
void store_make_target(Target *out, const char *tid, int x, int y, int value, int armor);
Sniper *store_find_sniper(State *state, const char *sid);
Target *store_find_target(State *state, const char *tid);
bool store_add_sniper(State *state, const Sniper *record);
bool store_add_target(State *state, const Target *record);
int store_count_targets(const State *state, const char *wanted);
int store_rifle_prep(const char *rifle);
int store_rifle_acc(const char *rifle);
void store_clone_state(State *dst, const State *src);

void mutations_cmd_init(State *state, char toks[MAX_TOKENS][TOKEN_MAX], int count, Out *out);
void mutations_cmd_recruit(State *state, char toks[MAX_TOKENS][TOKEN_MAX], int count, Out *out);
void mutations_cmd_target(State *state, char toks[MAX_TOKENS][TOKEN_MAX], int count, Out *out);
void mutations_cmd_plan(State *state, char toks[MAX_TOKENS][TOKEN_MAX], int count, Out *out);
void mutations_cmd_step(State *state, char toks[MAX_TOKENS][TOKEN_MAX], int count, Out *out);
int mutations_distance(const Sniper *sniper, const Target *target);
int mutations_prep(const Sniper *sniper, const Target *target, const char *approach);
void mutations_clear_plans(State *state);

void history_push(State *state, State *stack, int *depth);
int history_undo(State *state, State *stack, int *depth, int count);
void history_cmd_undo(State *state, char toks[MAX_TOKENS][TOKEN_MAX], int count,
                      State *stack, int *depth, Out *out);
bool history_is_mutating(const char *command);

void query_dispatch(State *state, char toks[MAX_TOKENS][TOKEN_MAX], int count, Out *out);
void query_snipers(const State *state, Out *out);
void query_targets(const State *state, Out *out);
void query_find(State *state, char toks[MAX_TOKENS][TOKEN_MAX], int count, Out *out);
void query_state(const State *state, Out *out);

void ranking_rank(State *state, char toks[MAX_TOKENS][TOKEN_MAX], int count, Out *out);
const char *ranking_leader(const State *state);

void analytics_stats(const State *state, Out *out);

#endif
