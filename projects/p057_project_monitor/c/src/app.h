#ifndef PM_APP_H
#define PM_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PM_INT_LIMIT 1000000000
#define PM_ID_MAX_LEN 16
#define PM_MAX_PROJECTS 200
#define PM_MAX_HISTORY 256
#define PM_PROGRESS_MAX 1000
#define PM_PROGRESS_PER_UNIT 3
#define PM_SPEND_PER_UNIT 2
#define PM_MAX_TOKENS 12
#define PM_TOKEN_LEN 32
#define PM_LINE_LEN 8192

#define PM_STATUS_ACTIVE 0
#define PM_STATUS_DONE 1
#define PM_STATUS_LATE 2

typedef struct {
    char id[PM_ID_MAX_LEN + 1];
    int cost;
    int deadline;
    int priority;
    int units;
    int progress;
    int spent;
    int status;
    int active;
} Project;

typedef struct {
    Project projects[PM_MAX_PROJECTS];
    int project_count;
    int tick;
    int budget_used;
} Snapshot;

typedef struct {
    int org_budget;
    int tick;
    int budget_used;
    int initialized;
    int project_count;
    Project projects[PM_MAX_PROJECTS];
    Snapshot history[PM_MAX_HISTORY];
    int history_count;
} State;

void state_init(State *state);
void state_reset(State *state, int budget);
Project *state_find(State *state, const char *id);
int state_live_count(const State *state);
int state_slots_free(const State *state);
void make_project(Project *project, const char *id, int cost, int deadline, int priority);

int tokenize_line(const char *line, char tokens[][PM_TOKEN_LEN]);
int parse_int(const char *token, int *out);
int parse_range(const char *token, int low, int high, int *out);
int valid_id(const char *token);
int pm_arity(int count, int expected);

void history_push(State *state);
int history_undo(State *state);

int status_of(const Project *project, int tick);
const char *status_name(int code);
void status_counts(const State *state, int *active, int *done, int *late);
int progress_total(const State *state);
int spent_total(const State *state);
int budget_left(const State *state);

const char *add_project(State *state, const char *id, int cost, int deadline, int priority);
const char *alloc_project(State *state, const char *id, int units);
const char *drop_project(State *state, const char *id);
void advance_ticks(State *state, int steps);

int score_of(const Project *project);
int build_ranked(State *state, Project **out, int cap);
int top_k(State *state, int limit, Project **out, int cap);

int average_progress(const State *state);
void stats_line(const State *state, char *buffer, size_t cap);
void project_line(const Project *project, char *buffer, size_t cap);

int dispatch(State *state, char tokens[][PM_TOKEN_LEN], int count);

#endif
