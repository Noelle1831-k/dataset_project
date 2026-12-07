#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 16
#define MAX_EVENTS 256
#define MAX_ROSTER 5
#define MAX_NAME_LEN 12
#define NAME_CAP 16
#define SIDE_CAP 8
#define TOKEN_CAP 40
#define TOKEN_MAX 24
#define LINE_CAP 256
#define TEXT_CAP 96
#define HISTORY_CAP 64
#define ACTION_CAP 12

typedef struct {
    char team[SIDE_CAP];
    char name[NAME_CAP];
    int attack;
    int defense;
    int stamina;
    int points;
} Player;

typedef struct {
    int tick;
    char text[TEXT_CAP];
} Event;

typedef struct {
    bool ready;
    char sport[10];
    char home[NAME_CAP];
    char away[NAME_CAP];
    char venue[10];
    char weather[10];
    int total_ticks;
    int tick;
    int home_score;
    int away_score;
    int momentum;
    Player players[MAX_PLAYERS];
    int player_count;
    Event events[MAX_EVENTS];
    int event_count;
    long long rng;
    bool finished;
} MatchState;

typedef struct {
    char items[TOKEN_MAX][TOKEN_CAP];
    int count;
} Tokens;

typedef struct {
    MatchState *items[HISTORY_CAP];
    int count;
} History;

MatchState state_new(void);
void state_assign(MatchState *dst, const MatchState *src);

int split_line(const char *line, Tokens *tokens);
int parse_int(const char *token, int low, int high, int *out);
bool name_valid(const char *token);
void upper_copy(const char *src, char *dst, size_t cap);
void copy_text(char *dst, size_t cap, const char *src);
bool list_contains(const char *const *items, int count, const char *key);
int clamp_int(int value, int low, int high);

const char *team_side(const MatchState *state, const char *name);
const char *side_name(const MatchState *state, const char *side);
const char *opponent(const char *side);
int roster_indices(MatchState *state, const char *side, int *out, int cap);
int find_player_index(MatchState *state, const char *name);
int effective_power(int value, int stamina);
int team_attack(MatchState *state, const char *side);
int team_defense(MatchState *state, const char *side);
int scoring_player_index(MatchState *state, const char *side, int index);
int sport_points(const char *sport, int roll);

const char *init_match(MatchState *state, const Tokens *args);
const char *sign_player(MatchState *state, const Tokens *args);
const char *act_tick(MatchState *state, const Tokens *args, History *history);
int drift_momentum(int value);
void drain_squad(MatchState *state, const char *side, int cost);

void history_init(History *history);
void history_reset(History *history);
void history_push(History *history, const MatchState *state);
const char *history_undo(History *history, MatchState *state);
int history_count(const History *history);
bool history_available(const History *history);
void history_dispose(History *history);

void print_player(const Player *player);
void print_state(const MatchState *state);
void query_command(MatchState *state, const Tokens *args);

int compare_players(const Player *left, const Player *right);
void build_rank_order(MatchState *state, int *order, int *count);
void rank_command(MatchState *state, const Tokens *args);

int mean_of(const int *values, int count);
int lower_median(const int *values, int count);
int margin_of(const MatchState *state);
const char *leader_of(const MatchState *state);
const char *best_scorer(MatchState *state);
void stats_command(MatchState *state, const Tokens *args);

void dispatch_line(MatchState *state, History *history, const char *line);

#endif
