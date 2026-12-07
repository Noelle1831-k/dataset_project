#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAPACITY 32
#define MAX_BUDGET 1000000
#define MAX_HISTORY 64
#define MATCH_CAP 1024
#define LOG_CAP 1024
#define TRAIN_FEE 2
#define MAX_UNITS 20
#define MAX_SKILL 100
#define MAX_TOKENS 8
#define NAME_CAP 17
#define ROLE_CAP 4
#define CMD_CAP 8
#define ARG_CAP 24

typedef struct {
    int id;
    char name[NAME_CAP];
    char role[ROLE_CAP];
    int cost;
    int skill;
    int matches;
} Athlete;

typedef struct {
    int tick;
    int power;
    int defense;
    int ours;
    int theirs;
    char result[5];
    int points;
} MatchEntry;

typedef struct {
    int seq;
    int tick;
    char cmd[CMD_CAP];
    char arg[ARG_CAP];
} LogEntry;

typedef struct {
    int budget;
    int tick;
    Athlete roster[CAPACITY];
    int roster_count;
    int match_count;
    int log_len;
    char cmd[CMD_CAP];
    char arg[ARG_CAP];
} Snapshot;

typedef struct {
    int budget;
    int tick;
    Athlete roster[CAPACITY];
    int roster_count;
    MatchEntry matches[MATCH_CAP];
    int match_count;
    LogEntry log[LOG_CAP];
    int log_count;
    Snapshot history[MAX_HISTORY];
    int history_count;
} State;

void out_append(char *out, int cap, const char *fmt, ...);

bool is_role(const char *tok);
bool is_name(const char *tok);
int clamp_int(int value, int lo, int hi);
int tokenize_line(char *line, char **tokens, int max_tokens);
bool parse_bounded(const char *tok, int lo, int hi, int *out);

void state_init(State *state);
void state_reset(State *state, int budget);
int find_athlete(State *state, int aid);
bool add_athlete(State *state, const Athlete *athlete);
bool remove_athlete(State *state, int aid);
int total_skill(const State *state);
int total_spent(const State *state);
void copy_roster(const State *state, Athlete *dst, int *count);

void history_begin(State *state, const char *cmd, const char *arg);
void history_commit(State *state);
bool history_undo(State *state, char *cmd_out, char *arg_out);
void history_lines(const State *state, char *out, int cap);

void athlete_line(const Athlete *athlete, char *out, int cap);
void list_lines(const State *state, char **args, int argc, char *out, int cap);
void show_lines(const State *state, char **args, int argc, char *out, int cap);

int group_mean(const State *state, const char *role_a, const char *role_b);
int attack_rating(const State *state);
int defense_rating(const State *state);
int athlete_rating(const Athlete *athlete);
void rank_lines(const State *state, int limit, char *out, int cap);
int top_rating(const State *state);

int median_skill(const State *state);
int peak_skill(const State *state);
void stats_line(const State *state, char *out, int cap);

void cmd_scout(State *state, char **args, int argc, char *out, int cap);
int train_gain(int skill);
void cmd_train(State *state, char **args, int argc, char *out, int cap);
void cmd_cut(State *state, char **args, int argc, char *out, int cap);
void cmd_match(State *state, char **args, int argc, char *out, int cap);

#endif
