#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef APP_H
#define APP_H

#define MAX_SKILLS 200
#define MAX_RANK 5
#define MAX_HISTORY 100
#define MAX_TOKENS 12
#define MAX_TOKEN 80

enum Action {
    ACTION_NONE = 0,
    ACTION_ADD = 1,
    ACTION_PLAN = 2
};

typedef struct {
    int id;
    char name[32];
    int cost;
    int power;
    int tier;
    int req_level;
    int rank;
} Skill;

typedef struct {
    int level;
    int xp;
    int skill_points;
    Skill skills[MAX_SKILLS];
    int count;
} PlannerState;

typedef struct {
    int action;
    PlannerState state;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[MAX_HISTORY];
    int count;
} History;

typedef struct {
    int learned;
    int ranks;
    int invested;
    int power;
    int tier_bonus;
    int synergy;
    int total;
    int efficiency;
    int best;
} BuildStats;

int split_words(const char *line, char words[][MAX_TOKEN], int max_words);
bool parse_int(const char *token, int low, int high, int *out);
bool parse_name(const char *token, char *out);

void state_init(PlannerState *state);
void state_reset(PlannerState *state, int level, int xp, int points);
Skill *state_find(PlannerState *state, int id);
bool state_add(PlannerState *state, const Skill *skill);
int skill_score(const Skill *skill);

void history_clear(History *history);
void history_record(History *history, const PlannerState *state, int action);
bool history_undo(History *history, PlannerState *state, int *action);
const char *history_label(int action);

void cmd_init(PlannerState *state, History *history,
              char words[][MAX_TOKEN], int count);
void cmd_add(PlannerState *state, History *history,
             char words[][MAX_TOKEN], int count);
void cmd_plan(PlannerState *state, History *history,
              char words[][MAX_TOKEN], int count);
void cmd_list(const PlannerState *state,
              char words[][MAX_TOKEN], int count);
void cmd_top(const PlannerState *state,
             char words[][MAX_TOKEN], int count);

BuildStats compute_stats(const PlannerState *state);
void cmd_stats(const PlannerState *state,
               char words[][MAX_TOKEN], int count);

#endif
