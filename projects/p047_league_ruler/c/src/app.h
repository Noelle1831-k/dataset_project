#ifndef LEAGUE_RULER_APP_H
#define LEAGUE_RULER_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LR_MAX_INT 1000000000LL
#define LR_MAX_TEAMS 64
#define LR_MAX_PLAYERS 512
#define LR_MAX_OPS 2048
#define LR_NAME_MAX 20
#define LR_TOKEN_MAX 64
#define LR_MAX_TOKENS 16

typedef struct {
    int team_id;
    char name[LR_NAME_MAX + 1];
    int market;
    long long fanbase;
    int played;
    int won;
    int drawn;
    int lost;
    int gf;
    int ga;
    int points;
} Team;

typedef struct {
    int player_id;
    int team_id;
    char name[LR_NAME_MAX + 1];
    char role[5];
    int rating;
    long long salary;
} Player;

typedef struct {
    long long budget;
    long long base_budget;
    long long wage_cap;
    long long wage_bill;
    long long revenue;
    int goals;
    int matches;
    int initialized;
    Team teams[LR_MAX_TEAMS];
    int team_count;
    Player players[LR_MAX_PLAYERS];
    int player_count;
} State;

typedef struct {
    char kind[12];
    int p1;
    int p2;
    int p3;
    int p4;
    char name[LR_NAME_MAX + 1];
    char role[5];
    long long amount;
} Operation;

typedef struct {
    Operation items[LR_MAX_OPS];
    int count;
} History;

int split_tokens(const char *line, char tokens[LR_MAX_TOKENS][LR_TOKEN_MAX]);
bool parse_uint(const char *token, long long limit, long long *value);
bool valid_name(const char *token);
bool valid_role(const char *token);

Team *find_team(State *state, int team_id);
const Team *find_team_const(const State *state, int team_id);
Player *find_player(State *state, int player_id);
void state_reset(State *state);

int team_goal_diff(const Team *team);
int rank_teams(const State *state, Team *out);
int rank_players(const State *state, Player *out, int limit);
const Team *leader(const State *state);

const char *create_team(State *state, int team_id, const char *name, int market);
const char *sign_player(State *state, int player_id, int team_id, const char *name,
                        const char *role, int rating, long long salary);
const char *record_match(State *state, int home_id, int away_id,
                         int home_goals, int away_goals);
const char *update_player(State *state, int player_id, int rating, long long salary);
const char *release_player(State *state, int player_id);
const char *apply_operation(State *state, const Operation *op);

void history_record(History *history, const Operation *op);
const char *history_replay(State *state, const History *history);
const char *history_undo(State *state, History *history, int count);

int query_team(const State *state, int team_id);
void query_players(const State *state, int team_id, const char *role);
void query_standings(const State *state);
void query_top(const State *state, int limit);
void print_stats(const State *state);

#endif
