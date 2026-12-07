#ifndef QUEST_COMPANION_APP_H
#define QUEST_COMPANION_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID 999999
#define MAX_TITLE 64
#define MAX_CATEGORY 32
#define MAX_DESC 80
#define MAX_QUESTS 100
#define MAX_OBJECTIVES 12
#define MAX_HISTORY 4096
#define MAX_TOKEN 128
#define MAX_TOKENS 16

typedef struct {
    int weight;
    int done;
    char desc[MAX_DESC + 1];
} Objective;

typedef struct {
    int id;
    char title[MAX_TITLE + 1];
    char category[MAX_CATEGORY + 1];
    int difficulty;
    int reward;
    int objective_count;
    Objective objectives[MAX_OBJECTIVES];
} Quest;

typedef struct {
    char kind[8];
    int id;
    int index;
} Action;

typedef struct {
    Quest quests[MAX_QUESTS];
    int quest_count;
    Action history[MAX_HISTORY];
    int history_count;
} State;

typedef struct {
    int quests;
    int open;
    int done;
    int objectives;
    int done_objectives;
    int reward_total;
    int progress_average;
    int categories;
} Stats;

void state_init(State *state);
void state_reset(State *state);
Quest *find_quest(State *state, int quest_id);
int add_quest(State *state, const Quest *quest);
int remove_quest(State *state, int quest_id);
int add_objective(Quest *quest, int weight, const char *desc);
int remove_objective(Quest *quest);
Objective *find_objective(Quest *quest, int index);
int progress_bp(const Quest *quest);
const char *quest_status(const Quest *quest);
void objective_counts(const Quest *quest, int *done, int *total);
int collect_quests(State *state, Quest **items);

int tokenize_line(const char *line, char tokens[][MAX_TOKEN]);
int parse_int_token(const char *token, int low, int high, int *out);
int valid_text(const char *token, int limit);

void record_action(State *state, const char *kind, int quest_id, int index);
int undo_action(State *state, Action *entry);

const char *create_quest(State *state, int quest_id, const char *title,
                         const char *category, int difficulty, int reward);
const char *attach_objective(State *state, int quest_id, int weight, const char *desc);
const char *complete_objective(State *state, int quest_id, int index);
void mutation_result(State *state, int quest_id, int *progress, const char **status);

void print_query_list(State *state, const char *mode, const char *category);
int print_detail(State *state, int quest_id);
void print_rank(State *state, int limit);
void print_stats(State *state);

#endif
