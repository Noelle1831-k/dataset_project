#ifndef APP_H
#define APP_H

#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEMBERS 64
#define MAX_QUESTS 64
#define MAX_TEAM 6
#define MAX_HISTORY 32
#define MAX_ID 1000000
#define MAX_POWER 1000
#define MAX_DIFFICULTY 100
#define MAX_DEADLINE 1000000
#define MAX_TICKS 1000
#define INT_LIMIT 1000000000L
#define NAME_CAP 32
#define TAG_CAP 24
#define MAX_TOKENS 16

#define STATUS_OPEN 0
#define STATUS_DONE 1
#define STATUS_OVERDUE 2

typedef struct {
    int id;
    char name[NAME_CAP];
    char role[8];
    int power;
    int quest;
} Member;

typedef struct {
    int id;
    char name[NAME_CAP];
    int diff;
    int deadline;
    char tag[TAG_CAP];
    int status;
    int work;
    int team[MAX_TEAM];
    int team_n;
    int warned;
    int done_tick;
} Quest;

typedef struct {
    int tick;
    int alerts;
    int nm;
    int nq;
    Member members[MAX_MEMBERS];
    Quest quests[MAX_QUESTS];
} State;

typedef struct {
    State snap[MAX_HISTORY];
    int top;
} History;

typedef struct {
    int score;
    int power;
    int roles;
    int need;
    const char *hint;
} EvalInfo;

extern const char *ROLE_NAMES[4];

int tokenize(char *line, char *tok[], int max_tokens);
int parse_int(const char *text, long *out);
int valid_name(const char *text);
int valid_tag(const char *text);
int role_index(const char *text);
int in_range(long value, long low, long high);
const char *role_name(int index);
const char *status_name(int status);

void state_init(State *st);
Member *member_find(State *st, int id);
Quest *quest_find(State *st, int id);
int team_power(const State *st, const Quest *quest);
int role_coverage(const State *st, const Quest *quest);
void release_team(State *st, Quest *quest);

void history_clear(History *hist);
void history_push(History *hist, const State *st);
int history_undo(History *hist, State *st);

void cmd_member(State *st, History *hist, char *tok[], int n);
void cmd_quest(State *st, History *hist, char *tok[], int n);
void cmd_assign(State *st, History *hist, char *tok[], int n);
void cmd_tick(State *st, History *hist, char *tok[], int n);
void cmd_undo(State *st, History *hist, char *tok[], int n);
void cmd_list(State *st, History *hist, char *tok[], int n);

EvalInfo eval_quest(const State *st, const Quest *quest);
void cmd_eval(State *st, History *hist, char *tok[], int n);
void cmd_rank(State *st, History *hist, char *tok[], int n);
void cmd_stats(State *st, History *hist, char *tok[], int n);

#endif
