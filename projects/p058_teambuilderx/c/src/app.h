#ifndef TEAMBUILDERX_APP_H
#define TEAMBUILDERX_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEAMS 256
#define MAX_PLAYERS 2048
#define MAX_ROSTER 12
#define MAX_HISTORY 1024
#define MAX_TOKENS 16
#define ID_LEN 32
#define NAME_LEN 48
#define SPORT_LEN 24
#define POSITION_LEN 8

typedef struct {
    char id[ID_LEN];
    char name[NAME_LEN];
    char sport[SPORT_LEN];
    long long budget;
    int wins;
    int draws;
    int losses;
    int gf;
    int ga;
    int player_count;
} Team;

typedef struct {
    char id[ID_LEN];
    char name[NAME_LEN];
    char team_id[ID_LEN];
    char position[POSITION_LEN];
    long long salary;
    int rating;
    int training;
    int apps;
    bool active;
} Player;

typedef struct {
    Team teams[MAX_TEAMS];
    int team_count;
    Player players[MAX_PLAYERS];
    int player_count;
} State;

typedef struct {
    int kind;
    char team_a_id[ID_LEN];
    char team_b_id[ID_LEN];
    char player_id[ID_LEN];
    Team team_a;
    Team team_b;
    Player player;
} Action;

typedef struct {
    Action actions[MAX_HISTORY];
    int count;
} History;

typedef struct {
    int position;
    const Team *team;
    int points;
    long long power;
} RankRow;

typedef struct {
    int players;
    long long payroll;
    int average;
    int median;
    int maximum;
    long long goals_for;
    long long goals_against;
    int win_bp;
    long long power;
    int points;
} TeamStats;

int tokenize_line(char *line, char **tokens, int max_tokens);
bool parse_long(const char *token, long long *value);
bool valid_token(const char *value, size_t limit);
bool valid_id(const char *value);
bool valid_name(const char *value);
bool valid_sport(const char *value);
bool valid_position(const char *value);
int position_bonus(const char *value);
void copy_text(char *target, size_t capacity, const char *source);
void to_upper(char *value);
void print_error(const char *code);

void init_state(State *state);
Team *find_team(State *state, const char *team_id);
Player *find_player(State *state, const char *player_id);
Player *find_player_any(State *state, const char *player_id);
int active_count(State *state, const Team *team);
long long team_power(State *state, const Team *team);
int team_points(const Team *team);
Team create_team(const char *id, const char *name, const char *sport,
                 long long budget);
Player create_player(const char *id, const char *name, const char *team_id,
                     const char *position, long long salary, int rating);
bool remove_team(State *state, const char *team_id);

void cmd_init(State *state, History *history, int argc, char **argv);
void cmd_sign(State *state, History *history, int argc, char **argv);
void cmd_train(State *state, History *history, int argc, char **argv);
void cmd_release(State *state, History *history, int argc, char **argv);
void cmd_match(State *state, History *history, int argc, char **argv);

void init_history(History *history);
void record_action(History *history, const Action *action);
void restore_team(State *state, const Team *snapshot);
void restore_player(State *state, const Player *snapshot, bool active);
bool undo_one(State *state, History *history);
void cmd_undo(State *state, History *history, const char *raw_steps);

int ranking_rows(State *state, const char *sport, int limit, RankRow *rows);

long long total_payroll(State *state, const Team *team);
int average_rating(const int *values, int count);
int median_rating(const int *values, int count);
int maximum_rating(const int *values, int count);
int win_percent_bp(const Team *team);
TeamStats team_stats(State *state, const Team *team);

void cmd_query(State *state, int argc, char **argv);

#endif
